package caxecraft.tools;

import caxecraft.content.ContentPackageModel.ContentPackageOpenResult;
import caxecraft.content.ContentPackageRefresh.ContentRefreshPlan;
import caxecraft.content.ContentPackageRefresh.ContentRefreshResult;
import caxecraft.content.ContentPackageRefresh.contentRefreshErrorText;
import caxecraft.content.ContentPackageRefresh.planContentPackageRefresh;
import caxecraft.content.ContentRefreshPublisher.ContentRefreshPublication;
import caxecraft.content.ContentRefreshPublisher.publishContentRefresh;
import caxecraft.content.ContentPackageStore;
import caxecraft.content.ContentPackageManifest;
import caxecraft.content.ContentPackageManifest.ContentPackageManifestReadResult;
import caxecraft.content.ContentPackageManifest.decodeContentPackageManifest;
import caxecraft.content.ContentPackageModel.ContentPackageReadResult;
import caxecraft.tools.UiCatalogUse.uiCatalogUse;
import sys.FileSystem;

/**
 * Checks or refreshes Caxecraft package metadata after a content edit.
 *
 * The command opens one confined package source, asks the shared Haxe planner
 * for all final bytes, and writes changed files as one rollback-capable group.
 * It never compiles or replaces the Caxecraft executable.
 */
final class ContentRefreshMain {
	/** Parse the small command surface and return a process status. */
	public static function main():Void {
		final status = operate(Sys.args());
		if (status != 0)
			Sys.exit(status);
	}

	/** Run one check or write request. */
	static function operate(arguments:Array<String>):Int {
		var root = ".";
		var manifest = "caxecraft.package.json";
		var level:Null<String> = null;
		var checkOnly = false;
		var index = 0;
		while (index < arguments.length) {
			final argument = arguments[index];
			if (argument == "--check")
				checkOnly = true;
			else if (argument == "--package-root") {
				index++;
				if (index >= arguments.length)
					return usage("--package-root requires a directory");
				root = arguments[index];
			} else if (argument == "--manifest") {
				index++;
				if (index >= arguments.length)
					return usage("--manifest requires a package-relative path");
				manifest = arguments[index];
			} else if (argument == "--level") {
				index++;
				if (index >= arguments.length)
					return usage("--level requires a package-relative CAXEMAP path");
				level = arguments[index];
			} else
				return usage('unknown argument: $argument');
			index++;
		}

		final store = switch ContentPackageStore.open(root, "content-refresh", ContentPackageStore.MAXIMUM_PACKAGE_BYTES) {
			case PackageStoreRejected(error):
				Sys.stderr().writeString('content-refresh: cannot open package root: ${Std.string(error)}\n');
				return 2;
			case PackageStoreOpened(value): value;
		};
		showHints(store, root, manifest);
		final plan = switch planContentPackageRefresh(store, manifest, level, null) {
			case ContentRefreshRejected(error):
				Sys.stderr().writeString('content-refresh: ${contentRefreshErrorText(error)}\n');
				return 2;
			case ContentRefreshReady(value): value;
		};
		showPlan(plan);
		if (!plan.hasChanges()) {
			Sys.println("content-refresh: package metadata is current");
			return 0;
		}
		if (checkOnly) {
			Sys.stderr().writeString("content-refresh: package metadata needs a refresh\n");
			return 1;
		}
		return switch publishContentRefresh(root, plan) {
			case RefreshPublishRejected(detail):
				Sys.stderr().writeString('content-refresh: no changes published: $detail\n');
				2;
			case RefreshPublished(changed, warnings):
				for (warning in warnings)
					Sys.stderr().writeString('content-refresh: updated content, but could not remove backup $warning\n');
				Sys.println('content-refresh: updated $changed files without rebuilding Caxecraft');
				0;
		};
	}

	/**
	 * Name maps that the package does not list, and show how full the text catalog is.
	 *
	 * This runs before planning, so a refused catalog still shows its counts. An
	 * unreadable file prints nothing here, because the plan names that problem.
	 * A hint does not change the exit status: a new map can be unfinished work.
	 */
	static function showHints(store:ContentPackageStore, root:String, manifestPath:String):Void {
		final manifest = switch store.read(manifestPath) {
			case PackageBytesRejected(_): return;
			case PackageBytesRead(content):
				switch decodeContentPackageManifest(content.bytes) {
					case ContentPackageManifestRejected(_): return;
					case ContentPackageManifestReady(value): value;
				}
		};
		for (path in unlistedMaps(root, manifest))
			Sys.stderr().writeString('content-refresh: hint: the package does not list $path; the game cannot use it without an entry in $manifestPath\n');
		for (index in 0...manifest.entryCount()) {
			final entry = manifest.entryAt(index);
			switch entry.kind {
				case LocalizationCatalog:
					final path = entry.logicalPath.text();
					final uses = switch store.read(path) {
						case PackageBytesRejected(_): null;
						case PackageBytesRead(content): uiCatalogUse(content.bytes);
					};
					if (uses == null)
						continue;
					Sys.println('content-refresh: $path: ${[for (use in uses) use.text()].join(", ")}');
					for (use in uses) {
						final warning = use.warning();
						if (warning != null)
							Sys.stderr().writeString('content-refresh: warning: $path: $warning\n');
					}
				case _:
			}
		}
	}

	/** Show each changed path and its old and new byte counts. */
	static function showPlan(plan:ContentRefreshPlan):Void {
		for (index in 0...plan.fileCount()) {
			final file = plan.fileAt(index);
			if (file.changed())
				Sys.println('content-refresh: ${file.logicalPath}: ${file.previous.length} -> ${file.next.length} bytes');
		}
	}

	/** Show one usage error and the complete supported command form. */
	static function usage(error:String):Int {
		Sys.stderr().writeString('content-refresh: $error\n');
		Sys.stderr().writeString("usage: ContentRefreshMain [--check] [--package-root DIR] [--manifest PATH] [--level PATH]\n");
		return 2;
	}
}

/**
 * Find map files that lie beside the listed maps but have no entry.
 *
 * The search covers the top folders of the listed maps, for example `scenarios`, and
 * everything inside them. The planner cannot do this: it reads a package by path, and a
 * package can also be one archive without folders.
 */
function unlistedMaps(root:String, manifest:ContentPackageManifest):Array<String> {
	final listed = new Map<String, Bool>();
	final folders:Array<String> = [];
	for (index in 0...manifest.entryCount()) {
		final entry = manifest.entryAt(index);
		switch entry.kind {
			case Level:
				final path = entry.logicalPath.text();
				listed.set(path, true);
				final top = path.split("/")[0];
				if (top != path && folders.indexOf(top) < 0)
					folders.push(top);
			case _:
		}
	}
	final found:Array<String> = [];
	for (folder in folders)
		collectUnlistedMaps(root, folder, listed, found);
	found.sort((left, right) -> left < right ? -1 : left > right ? 1 : 0);
	return found;
}

/** Search one folder and the folders inside it. */
private function collectUnlistedMaps(root:String, path:String, listed:Map<String, Bool>, found:Array<String>):Void {
	final file = '$root/$path';
	if (FileSystem.exists(file) && FileSystem.isDirectory(file)) {
		for (name in FileSystem.readDirectory(file))
			collectUnlistedMaps(root, '$path/$name', listed, found);
	} else if (StringTools.endsWith(path, ".caxemap") && !listed.exists(path))
		found.push(path);
}
