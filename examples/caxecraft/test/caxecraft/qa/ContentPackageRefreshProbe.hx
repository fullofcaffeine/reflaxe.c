package caxecraft.qa;

import caxecraft.content.ContentPackageModel.ContentPackageError;
import caxecraft.content.ContentPackageModel.ContentPackageOpenResult;
import caxecraft.content.ContentPackageModel.ContentPackageProvenance;
import caxecraft.content.ContentPackageModel.ContentPackageReadResult;
import caxecraft.content.ContentPackageModel.LoadedPackageBytes;
import caxecraft.content.ContentPackageManifest.ContentPackageManifestReadResult;
import caxecraft.content.ContentPackageManifest.decodeContentPackageManifest;
import caxecraft.content.ContentPackageRefresh.ContentRefreshResult;
import caxecraft.content.ContentPackageRefresh.contentRefreshErrorText;
import caxecraft.content.ContentPackageRefresh.planContentPackageRefresh;
import caxecraft.content.ContentPackageRefresh.planLevelContentPackageRefresh;
import caxecraft.content.ContentPackageSource;
import caxecraft.content.ContentPackageStore;
import caxecraft.content.RuntimeContentDigest.runtimeSha256Hex;
import caxecraft.localization.RuntimeUiCatalog;
import caxecraft.scenario.CaxeFlow.FlowAction;
import caxecraft.scenario.LostTalk.firstLostTalk;
import caxecraft.scenario.ScenarioId;
import haxe.io.Bytes;
import caxecraft.tools.ContentRefreshMain.unlistedMaps;
import caxecraft.tools.UiCatalogUse.uiCatalogIds;
import sys.FileSystem;
import sys.io.File;

/** Replace one creator-owned file while preserving confined source provenance. */
private final class ReplacedContentSource implements ContentPackageSource {
	final source:ContentPackageSource;
	final path:String;
	final replacement:Bytes;

	/** Retain the replacement bytes used by one in-memory refresh request. */
	public function new(source:ContentPackageSource, path:String, replacement:Bytes) {
		this.source = source;
		this.path = path;
		this.replacement = replacement;
	}

	/** Return changed bytes only for the selected package-relative path. */
	public function read(logicalPath:String):ContentPackageReadResult {
		final original = source.read(logicalPath);
		if (logicalPath != path)
			return original;
		return switch original {
			case PackageBytesRejected(error): PackageBytesRejected(error);
			case PackageBytesRead(content):
				PackageBytesRead(new LoadedPackageBytes(replacement,
					new ContentPackageProvenance(content.provenance.rootLabel, content.provenance.logicalPath, replacement.length,
						content.provenance.readAttempts)));
		};
	}
}

/** Return one file once, and then only an error, as a damaged disk can do. */
private final class FailingContentSource implements ContentPackageSource {
	final source:ContentPackageSource;
	final path:String;
	final error:ContentPackageError;
	var reads:Int = 0;

	/** Every read of `path` after the first one returns `error`. */
	public function new(source:ContentPackageSource, path:String, error:ContentPackageError) {
		this.source = source;
		this.path = path;
		this.error = error;
	}

	/** Pass every other path through unchanged. */
	public function read(logicalPath:String):ContentPackageReadResult {
		if (logicalPath == path && ++reads > 1)
			return PackageBytesRejected(error);
		return source.read(logicalPath);
	}
}

/** Proves the read-only package planner and the editor-owned replacement seam. */
final class ContentPackageRefreshProbe {
	/** Run current, canonical-input, changed-input, and unknown-level scenarios. */
	public static function main():Void {
		final store = switch ContentPackageStore.open(".", "content-refresh-probe", ContentPackageStore.MAXIMUM_PACKAGE_BYTES) {
			case PackageStoreRejected(error): throw new haxe.Exception('package root rejected: ${Std.string(error)}');
			case PackageStoreOpened(value): value;
		};
		final current = ready(planContentPackageRefresh(store, "caxecraft.package.json", null, null));
		require(!current.hasChanges(), "the checked-in package needs a refresh");

		final levelPath = "scenarios/first-playable/map.caxemap";
		final canonical = File.getBytes(levelPath);
		final crlf = Bytes.ofString(StringTools.replace(canonical.toString(), "\n", "\r\n"));
		final normalized = ready(planContentPackageRefresh(store, "caxecraft.package.json", levelPath, crlf));
		require(!normalized.hasChanges(), "an in-memory CRLF edit did not converge on the checked-in canonical package");

		final changedBytes = Bytes.ofString(StringTools.replace(canonical.toString(), "Caxecraft: Evergrove", "Caxecraft: Evergrove Preview"));
		final changed = ready(planContentPackageRefresh(store, "caxecraft.package.json", levelPath, changedBytes));
		require(changed.fileCount() == 4, "one runtime map edit did not plan four dependency-ordered files");
		require(changed.fileAt(0).logicalPath == levelPath, "the map was not first in refresh order");
		require(changed.fileAt(1).logicalPath == "campaigns/first-adventure/campaign.json", "the campaign was not second in refresh order");
		require(changed.fileAt(2).logicalPath == "packs/caxecraft/base/runtime-content.json", "the runtime receipt was not third in refresh order");
		require(changed.fileAt(3).logicalPath == "caxecraft.package.json", "the outer package was not last in refresh order");
		for (index in 0...changed.fileCount())
			require(changed.fileAt(index).changed(), 'planned dependency did not change: ${changed.fileAt(index).logicalPath}');

		// The author of a level reads the repair, not only a line number.
		final wrongSpeaker = Bytes.ofString(StringTools.replace(canonical.toString(), "\nend-map",
			"\nspeaker voice.friend name literal \"Far Friend\" portrait caxecraft:stranger\nend-map"));
		switch planContentPackageRefresh(store, "caxecraft.package.json", levelPath, wrongSpeaker) {
			case ContentRefreshRejected(LevelRejected(path, detail)):
				require(path == levelPath && detail.indexOf("Speaker voice.friend: the pack has no character caxecraft:stranger.") == 0,
					'a wrong speaker did not name its repair: $detail');
			case _:
				throw new haxe.Exception("a speaker with an unknown portrait produced a plausible refresh plan");
		}

		// The player is already leaving when a rule on the exit runs, so a shipped level may not talk there.
		final lateTalk = Bytes.ofString(StringTools.replace(canonical.toString(), "rule rule.broken-bridge",
			"rule rule.aaa-late priority 100 repeat\n  when campaign-exit-requested evergrove-west\n  if (always)\n  do dialogue dialogue.nia.again\nend rule\nrule rule.broken-bridge"));
		switch planContentPackageRefresh(store, "caxecraft.package.json", levelPath, lateTalk) {
			case ContentRefreshRejected(LevelRejected(_, detail)):
				require(detail.indexOf("Rule rule.aaa-late shows the talk dialogue.nia.again when the player is already leaving.") == 0,
					'a lost talk did not name its repair: $detail');
			case _:
				throw new haxe.Exception("a shipped level may talk after its exit");
		}
		lostTalkIsFoundBehindOtherActions();
		require(ready(planLevelContentPackageRefresh(store, "caxecraft.package.json", levelPath, lateTalk)).hasChanges(),
			"the editor could not save a level that talks after its exit");

		final contentPath = "packs/caxecraft/base/content.json";
		final contentBytes = File.getBytes(contentPath);
		final changedContent = Bytes.ofString("\n" + contentBytes.toString());
		// "New world" starts from a package map outside the campaign. This complete refresh
		// must also renew its receipt; one plan serves both edits, because each parses every map.
		final starterPath = "scenarios/starters/meadow.caxemap";
		final starterText = File.getContent(starterPath);
		require(starterText.indexOf('title literal "Meadow"') >= 0, "the starter map lost the title that this case edits");
		final changedStarter = Bytes.ofString(StringTools.replace(starterText, 'title literal "Meadow"', 'title literal "Meadow Preview"'));
		final contentPlan = ready(planContentPackageRefresh(new ReplacedContentSource(new ReplacedContentSource(store, starterPath, changedStarter),
			contentPath, changedContent), "caxecraft.package.json",
			null, null));
		require(file(contentPlan, starterPath).next.compare(changedStarter) == 0
			&& file(contentPlan, "caxecraft.package.json").next.toString().indexOf(runtimeSha256Hex(changedStarter)) >= 0,
			"an edited map outside the campaign kept its old receipt");
		require(!file(contentPlan, "campaigns/first-adventure/campaign.json").changed(), "the campaign changed for a map that it does not own");
		final runtimeReceipt = file(contentPlan, "packs/caxecraft/base/runtime-content.json");
		final outerPackage = file(contentPlan, "caxecraft.package.json");
		final expectedHash = runtimeSha256Hex(changedContent);
		require(runtimeReceipt.changed() && outerPackage.changed(), "a base-pack edit did not refresh both dependent receipts");
		require(runtimeReceipt.next.toString().indexOf('"byteLength": ${changedContent.length}') >= 0
			&& runtimeReceipt.next.toString().indexOf(expectedHash) >= 0,
			"the runtime receipt lost the changed base-pack receipt");
		final nextManifest = switch decodeContentPackageManifest(outerPackage.next) {
			case ContentPackageManifestRejected(diagnostic): throw new haxe.Exception('refreshed package did not decode: ${Std.string(diagnostic)}');
			case ContentPackageManifestReady(manifest): manifest;
		};
		var contentReceiptFound = false;
		for (index in 0...nextManifest.entryCount()) {
			final entry = nextManifest.entryAt(index);
			if (entry.logicalPath.text() == contentPath)
				contentReceiptFound = entry.byteLength == changedContent.length && entry.sha256 == expectedHash;
		}
		require(contentReceiptFound, "the outer package lost the changed base-pack receipt");

		final uiPath = "locales/ui.json";
		final uiBytes = File.getBytes(uiPath);
		final changedUi = Bytes.ofString(StringTools.replace(uiBytes.toString(), "E TALK", "E INTERACT"));
		final uiPlan = ready(planContentPackageRefresh(new ReplacedContentSource(store, uiPath, changedUi), "caxecraft.package.json", levelPath, null));
		final uiPackage = file(uiPlan, "caxecraft.package.json");
		final expectedUiHash = runtimeSha256Hex(changedUi);
		final nextUiManifest = switch decodeContentPackageManifest(uiPackage.next) {
			case ContentPackageManifestRejected(diagnostic): throw new haxe.Exception('UI refresh package did not decode: ${Std.string(diagnostic)}');
			case ContentPackageManifestReady(manifest): manifest;
		};
		var uiReceiptFound = false;
		for (index in 0...nextUiManifest.entryCount()) {
			final entry = nextUiManifest.entryAt(index);
			if (entry.logicalPath.text() == uiPath)
				uiReceiptFound = entry.byteLength == changedUi.length && entry.sha256 == expectedUiHash;
		}
		require(uiReceiptFound, "the outer package lost the changed UI-catalog receipt");

		final assetPath = "assets/manifest.json";
		final assetBytes = File.getBytes(assetPath);
		final changedAssets = Bytes.ofString("\n" + assetBytes.toString());
		// The same plan proves that a package without a sound sheet is complete.
		final silent = new FailingContentSource(store, "assets/sounds/cues.json", EntryMissing);
		final assetPlan = ready(planContentPackageRefresh(new ReplacedContentSource(silent, assetPath, changedAssets), "caxecraft.package.json", levelPath,
			null));
		final assetRuntime = file(assetPlan, "packs/caxecraft/base/runtime-content.json");
		final assetPackage = file(assetPlan, "caxecraft.package.json");
		final expectedAssetHash = runtimeSha256Hex(changedAssets);
		require(assetRuntime.changed() && assetPackage.changed(), "an asset-manifest edit did not refresh both dependent receipts");
		require(assetRuntime.next.toString().indexOf(expectedAssetHash) >= 0, "the runtime receipt lost the changed asset-manifest receipt");
		final nextAssetManifest = switch decodeContentPackageManifest(assetPackage.next) {
			case ContentPackageManifestRejected(diagnostic):
				throw new haxe.Exception('asset refresh package did not decode: ${Std.string(diagnostic)}');
			case ContentPackageManifestReady(manifest): manifest;
		};
		var assetReceiptFound = false;
		for (index in 0...nextAssetManifest.entryCount()) {
			final entry = nextAssetManifest.entryAt(index);
			if (entry.logicalPath.text() == assetPath)
				assetReceiptFound = entry.byteLength == changedAssets.length && entry.sha256 == expectedAssetHash;
		}
		require(assetReceiptFound, "the outer package lost the changed asset-manifest receipt");
		switch planContentPackageRefresh(new ReplacedContentSource(store, contentPath, Bytes.ofString("{")), "caxecraft.package.json", null, null) {
			case ContentRefreshRejected(ContentPackRejected(_)):
			case ContentRefreshReady(_):
				throw new haxe.Exception("a malformed base pack produced a plausible refresh plan");
			case ContentRefreshRejected(error):
				throw new haxe.Exception('a malformed base pack produced the wrong error: ${Std.string(error)}');
		}

		switch planContentPackageRefresh(store, "caxecraft.package.json", "scenarios/missing.caxemap", null) {
			case ContentRefreshReady(_):
				throw new haxe.Exception("an unknown level produced a plausible refresh plan");
			case ContentRefreshRejected(UnknownLevel(path)):
				require(path == "scenarios/missing.caxemap", "the unknown-level error lost its path");
			case ContentRefreshRejected(error):
				throw new haxe.Exception('an unknown level produced the wrong error: ${Std.string(error)}');
		}
		unlistedMapsAreNamed(store);
		refusedFilesStopTheRefresh(store);
		Sys.println("content-package-refresh: current package, map, starter-map, unlisted-map, base-pack, UI, and asset receipt cascades, canonical editor bytes, and unknown-level rejection passed");
	}

	/** An author may hide the talk in a sequence, behind a timer, or in one of several choices. */
	static function lostTalkIsFoundBehindOtherActions():Void {
		final talk = new ScenarioId("dialogue.late");
		final outer = new ScenarioId("sequence.outer");
		final inner = new ScenarioId("sequence.inner");
		final silent = RequestCampaignExit(new ScenarioId("exit.other"));
		final cases:Array<{name:String, action:FlowAction}> = [
			{name: "a called sequence", action: CallSequence(outer, [])},
			{name: "a scheduled sequence", action: Schedule(new ScenarioId("timer.late"), 5, outer, [])},
			{
				name: "the second seeded choice",
				action: ChooseSeeded(new ScenarioId("counter.seed"), [{weight: 1, actions: [silent]}, {weight: 1, actions: [ShowDialogue(talk)]}])
			}
		];
		for (value in cases) {
			final lost = firstLostTalk({
				variables: [],
				sequences: [
					// The two sequences call each other, so the search must also end.
					{id: outer, parameters: [], actions: [CallSequence(inner, [])]},
					{id: inner, parameters: [], actions: [CallSequence(outer, []), ShowDialogue(talk)]}
				],
				rules: [
					{
						id: new ScenarioId("rule.late"),
						priority: 0,
						repeat: Once,
						event: CampaignExitRequested(new ScenarioId("exit.road")),
						predicate: Always,
						actions: [silent, value.action]
					}
				]
			});
			require(lost != null && lost.dialogue == talk && lost.rule.text() == "rule.late", 'a lost talk in ${value.name} was not found');
		}
	}

	/** A new map needs an entry in the package by hand, so an omission must name the map. */
	static function unlistedMapsAreNamed(store:ContentPackageSource):Void {
		// The campaign names this map, but the package lost its entry.
		final missing = "scenarios/first-adventure/ashfall.caxemap";
		final packageText = File.getContent("caxecraft.package.json");
		final shorter = ~/    \{[^{}]*"scenarios\/first-adventure\/ashfall\.caxemap"[^{}]*\},\n/.replace(packageText, "");
		require(shorter.length < packageText.length, "the entry of the campaign map was not removed");
		final detail = refusal(new ReplacedContentSource(store, "caxecraft.package.json", Bytes.ofString(shorter)));
		require(detail == 'the package does not list $missing; a new map needs an entry in the package manifest',
			'a campaign map without an entry was not named: $detail');

		// Only the folder on disk shows a map that nothing names yet.
		final manifest = switch decodeContentPackageManifest(Bytes.ofString(packageText)) {
			case ContentPackageManifestRejected(diagnostic): throw new haxe.Exception('package did not decode: ${Std.string(diagnostic)}');
			case ContentPackageManifestReady(value): value;
		};
		require(unlistedMaps(".", manifest).length == 0, "the shipped package has an unlisted map: " + unlistedMaps(".", manifest).join(" "));
		final parent = Sys.getEnv("CAXECRAFT_PROBE_TMP");
		final name = '.hxc-unlisted-maps-${Std.int(Sys.time() * 1000)}-${Std.random(1000000)}';
		final root = parent == null || parent == "" ? name : haxe.io.Path.join([parent, name]);
		final folders = [root, '$root/scenarios', '$root/scenarios/first-playable', '$root/scenarios/new'];
		final files = [
			'$root/scenarios/first-playable/map.caxemap',
			'$root/scenarios/new/README.md',
			'$root/scenarios/new/extra.caxemap'
		];
		for (folder in folders)
			FileSystem.createDirectory(folder);
		for (path in files)
			File.saveContent(path, "");
		final found = unlistedMaps(root, manifest).join(" ");
		for (path in files)
			FileSystem.deleteFile(path);
		folders.reverse();
		for (folder in folders)
			FileSystem.deleteDirectory(folder);
		require(found == "scenarios/new/extra.caxemap", 'wrong unlisted maps: $found');
	}

	/**
	 * Every file that the game would refuse must also stop the refresh.
	 *
	 * Before, the plan ignored a refused UI catalog, asset list, or sound sheet. The
	 * check then said "current" for a package that the game could not use.
	 */
	static function refusedFilesStopTheRefresh(store:ContentPackageSource):Void {
		final failures:Array<String> = [];
		for (path in ["locales/ui.json", "assets/manifest.json"]) {
			final detail = refusal(new ReplacedContentSource(store, path, Bytes.ofString('{"broken":1}')));
			if (detail == null || detail.indexOf(path) < 0)
				failures.push('$path: ${detail == null ? "accepted" : detail}');
		}
		// Asset bytes have receipts in the asset list and in the package, so both must agree with the broken sheet.
		final sheetPath = "assets/sounds/cues.json";
		final brokenSheet = Bytes.ofString('{"broken":1}');
		final oldHash = runtimeSha256Hex(File.getBytes(sheetPath));
		final newHash = runtimeSha256Hex(brokenSheet);
		final oldLength = File.getBytes(sheetPath).length;
		final assets = StringTools.replace(File.getContent("assets/manifest.json"), oldHash, newHash);
		final packageText = StringTools.replace(StringTools.replace(File.getContent("caxecraft.package.json"), oldHash, newHash), '"byteLength": $oldLength',
			'"byteLength": ${brokenSheet.length}');
		final sheetSource = new ReplacedContentSource(new ReplacedContentSource(new ReplacedContentSource(store, sheetPath, brokenSheet),
			"assets/manifest.json", Bytes.ofString(assets)),
			"caxecraft.package.json", Bytes.ofString(packageText));
		final sheetDetail = refusal(sheetSource);
		if (sheetDetail == null || sheetDetail.indexOf(sheetPath) < 0)
			failures.push('$sheetPath: ${sheetDetail == null ? "accepted" : sheetDetail}');
		// A broken map outside the campaign would let "New world" fail later.
		final starterPath = "scenarios/starters/meadow.caxemap";
		final brokenStarter = new ReplacedContentSource(store, starterPath, Bytes.ofString(File.getContent(starterPath) + "broken\n"));
		final starterDetail = refusal(brokenStarter, starterPath);
		if (starterDetail == null || starterDetail.indexOf('$starterPath is invalid') != 0)
			failures.push('$starterPath: ${starterDetail == null ? "accepted" : starterDetail}');
		// Only an absent sheet means a package without sounds. Another read error is damage.
		final unreadable = refusal(new FailingContentSource(store, sheetPath, ReadFailed));
		if (unreadable != '$sheetPath could not be read: the read failed')
			failures.push('unreadable $sheetPath: ${unreadable == null ? "accepted" : unreadable}');
		// Two branches together can pass a limit. The message must name the count and the limit.
		// Add only what is missing for one message above the limit. With more, a grown
		// catalog would reach the limit of JSON values first and give another refusal.
		final texts = File.getContent("locales/ui.json");
		final ids = uiCatalogIds(Bytes.ofString(texts));
		if (ids == null)
			throw new haxe.Exception("locales/ui.json is not JSON");
		final manyTexts = StringTools.replace(texts, '\n  ],\n  "templates"', ',' + [
			for (index in ids.messages.length...RuntimeUiCatalog.MAXIMUM_MESSAGES + 1)
				'{"id":"zz_${1000 + index}","text":{"en":"X","es-MX":"Y"}}'
		].join(",") + '\n  ],\n  "templates"');
		final tooMany = refusal(new ReplacedContentSource(store, "locales/ui.json", Bytes.ofString(manyTexts)));
		if (tooMany == null || tooMany.indexOf('entries, but must have 1 to ${RuntimeUiCatalog.MAXIMUM_MESSAGES}') < 0)
			failures.push('too many messages: ${tooMany == null ? "accepted" : tooMany}');
		// A map mistake stays the first message, because its author can repair it.
		final levelPath = "scenarios/first-playable/map.caxemap";
		final twoMistakes = new ReplacedContentSource(new ReplacedContentSource(store, "locales/ui.json", Bytes.ofString("{")), levelPath,
			Bytes.ofString("broken"));
		final first = refusal(twoMistakes);
		if (first == null || first.indexOf(levelPath) < 0)
			failures.push('two mistakes: ${first == null ? "accepted" : first}');
		require(failures.length == 0, "refused files did not stop the refresh: " + failures.join("; "));
	}

	/** Return the printable refusal, or null when a plan was produced. One map is enough, and faster. */
	static function refusal(source:ContentPackageSource, levelPath:String = "scenarios/first-playable/map.caxemap"):Null<String>
		return switch planContentPackageRefresh(source, "caxecraft.package.json", levelPath, null) {
			case ContentRefreshReady(_): null;
			case ContentRefreshRejected(error): contentRefreshErrorText(error);
		};

	/** Unwrap one expected complete plan. */
	static function ready(result:ContentRefreshResult):caxecraft.content.ContentPackageRefresh.ContentRefreshPlan
		return switch result {
			case ContentRefreshRejected(error): throw new haxe.Exception('refresh planning failed: ${Std.string(error)}');
			case ContentRefreshReady(plan): plan;
		};

	/** Find one exact planned path or stop before a partial assertion can pass. */
	static function file(plan:caxecraft.content.ContentPackageRefresh.ContentRefreshPlan,
			logicalPath:String):caxecraft.content.ContentPackageRefresh.ContentRefreshFile {
		for (index in 0...plan.fileCount())
			if (plan.fileAt(index).logicalPath == logicalPath)
				return plan.fileAt(index);
		throw new haxe.Exception('refresh plan omitted $logicalPath');
	}

	/** Stop with one focused assertion message. */
	static function require(condition:Bool, message:String):Void {
		if (!condition)
			throw new haxe.Exception(message);
	}
}
