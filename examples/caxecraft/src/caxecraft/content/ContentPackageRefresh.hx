package caxecraft.content;

import caxecraft.audio.SoundCueSheet;
import caxecraft.audio.SoundCueSheet.SOUND_CUE_SHEET_PATH;
import caxecraft.audio.SoundCueSheet.SoundCueSheetResult;
import caxecraft.content.CampaignManifest.CampaignManifestReadResult;
import caxecraft.content.CampaignManifest.decodeCampaignManifest;
import caxecraft.content.CampaignManifest.writeCampaignManifest;
import caxecraft.content.ContentPackageAssetClosure.ContentPackageAssetClosureError;
import caxecraft.content.ContentPackageAssetClosure.ContentPackageAssetClosureResult;
import caxecraft.content.ContentPackageAssetClosure.verifyContentPackageAssetClosure;
import caxecraft.content.ContentJson.ContentJsonErrorKind;
import caxecraft.content.ContentPackageManifest.ContentPackageEntry;
import caxecraft.content.ContentPackageManifest.ContentPackageEntryKind;
import caxecraft.content.ContentPackageManifest.ContentPackageLoadError;
import caxecraft.content.ContentPackageManifest.ContentPackageLoadResult;
import caxecraft.content.ContentPackageManifest.ContentPackageManifestReadResult;
import caxecraft.content.ContentPackageManifest.decodeContentPackageManifest;
import caxecraft.content.ContentPackageManifest.loadContentPackage;
import caxecraft.content.ContentPackageManifest.writeContentPackageManifest;
import caxecraft.content.ContentPackageModel.ContentPackageError;
import caxecraft.content.ContentPackageModel.ContentPackageProvenance;
import caxecraft.content.ContentPackageModel.ContentPackageReadResult;
import caxecraft.content.ContentPackageModel.LoadedPackageBytes;
import caxecraft.content.ContentPackagePath.ContentPackagePathResult;
import caxecraft.content.RuntimeContentDigest.runtimeSha256Hex;
import caxecraft.content.RuntimeContentPack.RuntimeContentPackResult;
import caxecraft.content.RuntimeContentPack.RuntimeContentRegistry;
import caxecraft.content.RuntimeContentReceiptWriter.writeRuntimeContentReceipt;
import caxecraft.content.RuntimeSchema.RuntimeSchemaDiagnostic;
import caxecraft.localization.RuntimeUiCatalog;
import caxecraft.localization.RuntimeUiCatalog.RuntimeUiCatalogResult;
import caxecraft.localization.UiTypes.LocaleCursor;
import caxecraft.scenario.ScenarioDiagnostic;
import caxecraft.scenario.LostTalk.firstLostTalk;
import caxecraft.scenario.LostTalk.lostTalkMessage;
import caxecraft.scenario.ScenarioDiagnosticText.scenarioDiagnosticMessage;
import caxecraft.scenario.ScenarioCodecModel.ScenarioReadResult;
import caxecraft.scenario.ScenarioLexer;
import caxecraft.scenario.ScenarioParser;
import caxecraft.scenario.ScenarioValidator;
import caxecraft.scenario.ScenarioWriter;
import haxe.io.Bytes;

/**
 * Plans one complete metadata refresh before any file changes on disk.
 *
 * A creator edits a map. This module validates and canonicalizes that map,
 * then updates the campaign receipt, runtime receipt, and outer package
 * receipt in dependency order. Editors can pass unsaved map bytes to the same
 * operation. The command-line adapter publishes the returned files.
 */
/** One final file and the bytes that existed before this refresh. */
final class ContentRefreshFile {
	/** Package-relative file name. */
	public final logicalPath:String;

	/** Bytes that the source returned before planning. */
	public final previous:Bytes;

	/** Complete final bytes that can replace `previous`. */
	public final next:Bytes;

	/** Retain independent byte owners for one planned file. */
	public function new(logicalPath:String, previous:Bytes, next:Bytes) {
		this.logicalPath = logicalPath;
		this.previous = previous.sub(0, previous.length);
		this.next = next.sub(0, next.length);
	}

	/** True when publication must replace this file. */
	public inline function changed():Bool
		return previous.compare(next) != 0;
}

/** Complete ordered refresh plan. No file has changed when this value exists. */
final class ContentRefreshPlan {
	final plannedFiles:Array<ContentRefreshFile>;

	/** Take a private copy of the dependency-ordered file list. */
	public function new(files:Array<ContentRefreshFile>)
		plannedFiles = files.copy();

	/** Number of files in the complete dependency graph. */
	public inline function fileCount():Int
		return plannedFiles.length;

	/** Read one plan item in publication order. */
	public inline function fileAt(index:Int):ContentRefreshFile
		return plannedFiles[index];

	/** True when at least one planned file differs from its source bytes. */
	public function hasChanges():Bool {
		for (file in plannedFiles)
			if (file.changed())
				return true;
		return false;
	}
}

/** Exact stage that stopped a refresh before publication. */
enum ContentRefreshError {
	SourceRejected(logicalPath:String, error:ContentPackageError);
	PackageRejected(detail:String);
	CampaignRejected(logicalPath:String, detail:String);
	PackageGraphRejected(detail:String);
	ContentPackRejected(detail:String);
	LevelRejected(logicalPath:String, detail:String);

	/** A UI catalog, asset list, or sound sheet that the game would refuse. */
	ContentFileRejected(logicalPath:String, detail:String);

	/** A map that the campaign or the caller names, but the package does not list. */
	UnknownLevel(logicalPath:String);

	ReplacementNeedsLevel;
}

/** Planning returns all final bytes or one closed error. */
enum ContentRefreshResult {
	ContentRefreshReady(plan:ContentRefreshPlan);
	ContentRefreshRejected(error:ContentRefreshError);
}

/** Closed refresh intent; impossible nullable parameter pairs cannot enter planning. */
private enum RefreshLevelSelection {
	/** Canonicalize every map of the package, also one outside the campaign. */
	RefreshEveryLevel;

	/** Canonicalize one map from package bytes. */
	RefreshSelectedLevel(logicalPath:String);

	/** Canonicalize one editor-owned draft instead of its current package bytes. */
	RefreshReplacementLevel(logicalPath:String, replacement:Bytes);
}

/** Internal byte read that keeps source errors closed and located. */
private enum RefreshReadResult {
	RefreshBytesReady(bytes:Bytes);
	RefreshBytesRejected(error:ContentRefreshError);
}

/** Read final planned bytes before falling through to the original source. */
private final class RefreshOverlaySource implements ContentPackageSource {
	final source:ContentPackageSource;
	final files:Array<ContentRefreshFile>;

	/** Borrow the source and complete immutable-by-API plan for final checks. */
	public function new(source:ContentPackageSource, files:Array<ContentRefreshFile>) {
		this.source = source;
		this.files = files;
	}

	/** Return planned bytes for a changed path and source bytes for every other path. */
	public function read(logicalPath:String):ContentPackageReadResult {
		for (file in files)
			if (file.logicalPath == logicalPath)
				return loaded(logicalPath, file.next);
		return source.read(logicalPath);
	}

	/** Attach bounded in-memory provenance to one planned byte vector. */
	function loaded(logicalPath:String, bytes:Bytes):ContentPackageReadResult
		return switch ContentPackagePath.parse(logicalPath) {
			case PathRejected(error): PackageBytesRejected(InvalidLogicalPath(error));
			case PathAccepted(path): PackageBytesRead(new LoadedPackageBytes(bytes.sub(0, bytes.length),
					new ContentPackageProvenance("content-refresh-plan", path, bytes.length, 1)));
		};
}

/**
	Compute a package refresh for one exact editor-owned level draft.

	The editor saves every level that can be played. A lost talk is only a hint there.
**/
function planLevelContentPackageRefresh(source:ContentPackageSource, manifestPath:String, levelPath:String, replacement:Bytes):ContentRefreshResult
	return planSelectedContentPackageRefresh(source, manifestPath, RefreshReplacementLevel(levelPath, replacement), false);

/**
	Compute one package refresh without filesystem write authority.

	This compatibility entry point serves the command-line refresh adapter. New
	callers should use a precise non-null operation such as
	`planLevelContentPackageRefresh`; the closed internal selection prevents an
	invalid nullable pair from entering package logic.

	The command guards shipped levels, so it also refuses a talk that no player can read.
**/
function planContentPackageRefresh(source:ContentPackageSource, manifestPath:String, levelPath:Null<String>, replacement:Null<Bytes>):ContentRefreshResult {
	if (replacement != null && levelPath == null)
		return ContentRefreshRejected(ReplacementNeedsLevel);
	if (levelPath == null)
		return planSelectedContentPackageRefresh(source, manifestPath, RefreshEveryLevel, true);
	if (replacement == null)
		return planSelectedContentPackageRefresh(source, manifestPath, RefreshSelectedLevel(levelPath), true);
	return planSelectedContentPackageRefresh(source, manifestPath, RefreshReplacementLevel(levelPath, replacement), true);
}

/** Plan one already-disambiguated refresh operation. */
private function planSelectedContentPackageRefresh(source:ContentPackageSource, manifestPath:String, selection:RefreshLevelSelection,
		refuseLostTalk:Bool):ContentRefreshResult {
	final packageBytes = switch readRefreshBytes(source, manifestPath) {
		case RefreshBytesRejected(error): return ContentRefreshRejected(error);
		case RefreshBytesReady(bytes): bytes;
	};
	final packageManifest = switch decodeContentPackageManifest(packageBytes) {
		case ContentPackageManifestRejected(diagnostic): return ContentRefreshRejected(PackageRejected(schemaDiagnosticText(diagnostic)));
		case ContentPackageManifestReady(manifest): manifest;
	};
	final campaignEntry = soleEntry(packageManifest, CampaignManifest);
	if (campaignEntry == null)
		return ContentRefreshRejected(PackageGraphRejected("the package must declare exactly one campaign manifest"));
	final contentEntry = soleEntry(packageManifest, ContentPack);
	final uiEntry = soleEntry(packageManifest, LocalizationCatalog);
	final runtimeEntry = soleEntry(packageManifest, RuntimeContent);
	final assetEntry = soleEntry(packageManifest, AssetManifest);
	if (contentEntry == null || uiEntry == null || runtimeEntry == null || assetEntry == null)
		return ContentRefreshRejected(PackageGraphRejected("the package is missing its content pack, UI catalog, runtime receipt, or asset manifest"));

	final campaignPath = campaignEntry.logicalPath.text();
	final campaignBytes = switch readRefreshBytes(source, campaignPath) {
		case RefreshBytesRejected(error): return ContentRefreshRejected(error);
		case RefreshBytesReady(bytes): bytes;
	};
	final campaign = switch decodeCampaignManifest(campaignBytes) {
		case CampaignManifestRejected(diagnostic): return ContentRefreshRejected(CampaignRejected(campaignPath, schemaDiagnosticText(diagnostic)));
		case CampaignManifestReady(manifest): manifest;
	};
	final packageMaps = packageMapPaths(packageManifest);
	for (index in 0...campaign.levelCount()) {
		final path = campaign.levelAt(index).logicalPath;
		// Without this, the refresh would write a package without a campaign map.
		if (packageMaps.indexOf(path) < 0)
			return ContentRefreshRejected(UnknownLevel(path));
	}
	final selectedMaps = switch selection {
		case RefreshEveryLevel: packageMaps;
		case RefreshSelectedLevel(levelPath) | RefreshReplacementLevel(levelPath, _):
			if (packageMaps.indexOf(levelPath) < 0)
				return ContentRefreshRejected(UnknownLevel(levelPath));
			[levelPath];
	};

	final contentBytes = switch readRefreshBytes(source, contentEntry.logicalPath.text()) {
		case RefreshBytesRejected(error): return ContentRefreshRejected(error);
		case RefreshBytesReady(bytes): bytes;
	};
	final registry = switch RuntimeContentPack.decode(contentBytes) {
		case RuntimeContentPackRejected(diagnostic): return ContentRefreshRejected(ContentPackRejected(schemaDiagnosticText(diagnostic)));
		case RuntimeContentPackReady(value): value;
	};

	final uiBytes = switch readRefreshBytes(source, uiEntry.logicalPath.text()) {
		case RefreshBytesRejected(error): return ContentRefreshRejected(error);
		case RefreshBytesReady(bytes): bytes;
	};
	// A broken catalog must not hide a map error: here it only shortens the text of
	// that error. After the maps, the same diagnostic stops the refresh.
	var catalog:Null<RuntimeUiCatalog> = null;
	var catalogProblem:Null<String> = null;
	switch RuntimeUiCatalog.decode(uiBytes) {
		case RuntimeUiCatalogReady(value):
			catalog = value;
		case RuntimeUiCatalogRejected(diagnostic):
			catalogProblem = schemaDiagnosticText(diagnostic);
	}

	final files:Array<ContentRefreshFile> = [];
	final mapReceipts:Array<ContentReceipt> = [];
	for (mapPath in selectedMaps) {
		final sourceBytes = switch readRefreshBytes(source, mapPath) {
			case RefreshBytesRejected(error): return ContentRefreshRejected(error);
			case RefreshBytesReady(bytes): bytes;
		};
		final candidate = switch selection {
			case RefreshReplacementLevel(_, replacement): replacement;
			case _: sourceBytes;
		};
		final canonical = switch canonicalLevel(candidate, registry, catalog, mapPath, refuseLostTalk) {
			case ContentRefreshRejected(error): return ContentRefreshRejected(error);
			case ContentRefreshReady(plan): plan.fileAt(0).next;
		};
		files.push(new ContentRefreshFile(mapPath, sourceBytes, canonical));
		mapReceipts.push(receipt(mapPath, canonical));
	}

	if (catalogProblem != null)
		return ContentRefreshRejected(ContentFileRejected(uiEntry.logicalPath.text(), catalogProblem));

	// The campaign takes only the receipts of its own maps; the package takes all.
	final nextCampaign = writeCampaignManifest(campaign, mapReceipts);
	files.push(new ContentRefreshFile(campaignPath, campaignBytes, nextCampaign));
	final packageUpdates = mapReceipts.copy();
	packageUpdates.push(receipt(contentEntry.logicalPath.text(), contentBytes));
	packageUpdates.push(receipt(campaignPath, nextCampaign));

	final runtimePath = runtimeEntry.logicalPath.text();
	final runtimeBytes = switch readRefreshBytes(source, runtimePath) {
		case RefreshBytesRejected(error): return ContentRefreshRejected(error);
		case RefreshBytesReady(bytes): bytes;
	};
	final runtimeMapPath = "scenarios/first-playable/map.caxemap";
	final runtimeMapBytes = switch plannedOrSource(files, source, runtimeMapPath) {
		case RefreshBytesRejected(_): return ContentRefreshRejected(PackageGraphRejected('the runtime map is missing: $runtimeMapPath'));
		case RefreshBytesReady(bytes): bytes;
	};
	// UI text is creator-owned runtime content. Its receipt must advance with
	// the runtime receipt and outer package in the same atomic refresh plan.
	packageUpdates.push(receipt(uiEntry.logicalPath.text(), uiBytes));
	final assetBytes = switch readRefreshBytes(source, assetEntry.logicalPath.text()) {
		case RefreshBytesRejected(error): return ContentRefreshRejected(error);
		case RefreshBytesReady(bytes): bytes;
	};
	final assetReceipt = receipt(assetEntry.logicalPath.text(), assetBytes);
	// The runtime receipt and outer package both authenticate the asset manifest.
	// Updating only the inner receipt leaves the final package graph impossible to
	// open after an ordinary art-manifest edit.
	packageUpdates.push(assetReceipt);
	final nextRuntime = writeRuntimeContentReceipt(registry.assetManifestId(), assetReceipt, receipt(contentEntry.logicalPath.text(), contentBytes),
		receipt(uiEntry.logicalPath.text(), uiBytes), receipt(runtimeMapPath, runtimeMapBytes));
	files.push(new ContentRefreshFile(runtimePath, runtimeBytes, nextRuntime));
	packageUpdates.push(receipt(runtimePath, nextRuntime));

	final nextPackage = writeContentPackageManifest(packageManifest, packageUpdates);
	files.push(new ContentRefreshFile(manifestPath, packageBytes, nextPackage));
	final overlay = new RefreshOverlaySource(source, files);
	switch loadContentPackage(overlay, manifestPath) {
		case ContentPackageRejected(error):
			return ContentRefreshRejected(PackageGraphRejected(packageLoadErrorText(error)));
		case ContentPackageReady(loaded):
			switch verifyContentPackageAssetClosure(loaded.manifest, assetBytes) {
				case AssetClosureRejected(error): return ContentRefreshRejected(ContentFileRejected(assetEntry.logicalPath.text(), assetErrorText(error)));
				case AssetClosureReady(_):
			}
	}
	final soundProblem = soundSheetProblem(source);
	if (soundProblem != null)
		return ContentRefreshRejected(soundProblem);
	return ContentRefreshReady(new ContentRefreshPlan(files));
}

/** Canonicalize one map through the same typed parser and content registry as play. */
private function canonicalLevel(bytes:Bytes, registry:RuntimeContentRegistry, catalog:Null<RuntimeUiCatalog>, logicalPath:String,
		refuseLostTalk:Bool):ContentRefreshResult {
	final scenario = switch ScenarioLexer.read(bytes) {
		case ReadError(diagnostics): return ContentRefreshRejected(LevelRejected(logicalPath, scenarioDiagnosticText(diagnostics[0], catalog)));
		case ReadOk(records):
			switch ScenarioParser.parse(records) {
				case ReadError(diagnostics): return ContentRefreshRejected(LevelRejected(logicalPath, scenarioDiagnosticText(diagnostics[0], catalog)));
				case ReadOk(parsed):
					switch ScenarioValidator.validate(parsed, registry) {
						case ReadError(diagnostics): return ContentRefreshRejected(LevelRejected(logicalPath, scenarioDiagnosticText(diagnostics[0], catalog)));
						case ReadOk(value): value;
					}
			}
	};
	final lost = refuseLostTalk ? firstLostTalk(scenario.flow) : null;
	if (lost != null) {
		final message = lostTalkMessage(lost);
		final text = catalog == null ? "" : catalog.format(LocaleCursor.Locale0, message.message, message.arguments);
		return ContentRefreshRejected(LevelRejected(logicalPath, text != "" ? text : 'rule ${lost.rule.text()} talks after the exit'));
	}
	final canonical = ScenarioWriter.write(scenario);
	return ContentRefreshReady(new ContentRefreshPlan([new ContentRefreshFile(logicalPath, bytes, canonical)]));
}

/**
 * Return why the game would refuse the sound sheet.
 *
 * Only an absent sheet means a package without sounds. Any other read error is a
 * damaged file, and the author must see it.
 */
private function soundSheetProblem(source:ContentPackageSource):Null<ContentRefreshError>
	return switch source.read(SOUND_CUE_SHEET_PATH) {
		case PackageBytesRejected(EntryMissing): null;
		case PackageBytesRejected(error): SourceRejected(SOUND_CUE_SHEET_PATH, error);
		case PackageBytesRead(value):
			switch SoundCueSheet.read(value.bytes) {
				case SoundCueSheetReady(_): null;
				case SoundCueSheetRejected(line): ContentFileRejected(SOUND_CUE_SHEET_PATH, 'sound sheet rejected at line $line');
			}
	};

/**
 * Say which file stopped the refresh, and why.
 *
 * The command line and the editor show the same sentence. Every case has its own
 * words, because `Std.string` of an enum value differs between Haxe targets.
 */
function contentRefreshErrorText(error:ContentRefreshError):String
	return switch error {
		case SourceRejected(path, reason): '$path could not be read: ${sourceErrorText(reason)}';
		case PackageRejected(detail): 'the package manifest is invalid: $detail';
		case CampaignRejected(path, detail): '$path is invalid: $detail';
		case PackageGraphRejected(detail): 'the package graph is inconsistent: $detail';
		case ContentPackRejected(detail): 'the content pack is invalid: $detail';
		case LevelRejected(path, detail) | ContentFileRejected(path, detail): '$path is invalid: $detail';
		case UnknownLevel(path): 'the package does not list $path; a new map needs an entry in the package manifest';
		case ReplacementNeedsLevel: "an in-memory replacement requires one level path";
	};

/** Give one file error in plain words. */
private function sourceErrorText(error:ContentPackageError):String
	return switch error {
		case InvalidLogicalPath(_): "the path is not a valid package path";
		case InvalidByteLimit: "the size limit is not valid";
		case RootUnavailable: "the package folder is not available";
		case RootNotDirectory: "the package root is not a folder";
		case RootChanged: "the package folder changed during the read";
		case EntryMissing: "the file is missing";
		case EntryIsSymlink: "the file is a symbolic link";
		case EntryNotFile: "the path is not a file";
		case EntryTooLarge(maximumBytes): 'the file is larger than $maximumBytes bytes';
		case EntryChangedDuringRead: "the file changed during the read";
		case ReadFailed: "the read failed";
		case CloseFailed: "the file could not be closed";
		case UnsupportedCapability: "this system cannot read packages";
	};

/** Name the asset that is wrong, so its author can find it. */
private function assetErrorText(error:ContentPackageAssetClosureError):String
	return switch error {
		case AssetInventorySchemaRejected(diagnostic): schemaDiagnosticText(diagnostic);
		case AssetManifestEntryMissing: "the package has no asset list";
		case MultipleAssetManifestEntries: "the package has more than one asset list";
		case SelectedAssetUnknown(id): 'the selected asset $id has no record';
		case SelectedAssetEntryMissing(path): 'the package does not list $path';
		case SelectedAssetReceiptMismatch(path): 'the hash of $path differs from the package';
		case UnselectedAssetEntry(path): 'the package lists $path, but the asset list does not select it';
	};

/** Name the place of a JSON problem, and the count and the limit when a file is too large. */
private function schemaDiagnosticText(diagnostic:RuntimeSchemaDiagnostic):String {
	final reason = switch diagnostic.kind {
		case SchemaListSize(path, minimum, maximum, actual): '$path has $actual entries, but must have $minimum to $maximum';
		case SchemaJsonSyntax(JsonFileTooLarge(maximum)): 'the file is larger than $maximum bytes';
		case SchemaJsonSyntax(JsonNodeLimitExceeded(maximum)): 'the file has more than $maximum values';
		case SchemaJsonSyntax(JsonCollectionLimitExceeded(maximum)): 'one list has more than $maximum entries';
		case _: "schema rejected";
	};
	return '$reason at line ${diagnostic.line}, column ${diagnostic.column}';
}

/**
	Tell the author of a map what is wrong and how to repair it.

	The command line speaks the first language of the package's UI catalog, the
	same text as the editor. The short fallback covers only a package whose
	catalog cannot be read; it has no translated alternative.
**/
private function scenarioDiagnosticText(diagnostic:ScenarioDiagnostic, catalog:Null<RuntimeUiCatalog>):String {
	final message = scenarioDiagnosticMessage(diagnostic);
	final text = catalog == null ? "" : catalog.format(LocaleCursor.Locale0, message.message, message.arguments);
	return text != "" ? text : 'scenario rejected at line ${diagnostic.coordinate.line}, column ${diagnostic.coordinate.column}';
}

/** Keep package verification failures useful without target-dependent enum text. */
private function packageLoadErrorText(error:ContentPackageLoadError):String
	return switch error {
		case ContentPackageManifestSourceRejected(_): "package manifest source rejected";
		case ContentPackageManifestSchemaRejected(diagnostic): schemaDiagnosticText(diagnostic);
		case ContentPackageEntrySourceRejected(path, _): 'package entry source rejected: $path';
		case ContentPackageEntryLengthMismatch(path, expected, actual): 'package entry length changed: $path (expected $expected, found $actual)';
		case ContentPackageEntryHashMismatch(path, _): 'package entry hash changed: $path';
	};

/** Read one source file into an independent owner. */
private function readRefreshBytes(source:ContentPackageSource, logicalPath:String):RefreshReadResult
	return switch source.read(logicalPath) {
		case PackageBytesRejected(error): RefreshBytesRejected(SourceRejected(logicalPath, error));
		case PackageBytesRead(value): RefreshBytesReady(value.bytes.sub(0, value.bytes.length));
	};

/** Find exactly one entry of a required kind. */
private function soleEntry(manifest:ContentPackageManifest.ContentPackageManifest, kind:ContentPackageEntryKind):Null<ContentPackageEntry> {
	var found:Null<ContentPackageEntry> = null;
	for (index in 0...manifest.entryCount()) {
		final candidate = manifest.entryAt(index);
		if (!sameKind(candidate.kind, kind))
			continue;
		if (found != null)
			return null;
		found = candidate;
	}
	return found;
}

/** Compare closed entry kinds without relying on enum integer layout. */
private function sameKind(left:ContentPackageEntryKind, right:ContentPackageEntryKind):Bool
	return packageKindRank(left) == packageKindRank(right);

/** Give each closed entry kind a local comparison rank. */
private function packageKindRank(kind:ContentPackageEntryKind):Int
	return switch kind {
		case Asset: 0;
		case AssetManifest: 1;
		case CampaignManifest: 2;
		case ContentPack: 3;
		case Level: 4;
		case LocalizationCatalog: 5;
		case RuntimeContent: 6;
	};

/**
 * List every map of the package in file order.
 *
 * A starter map for "New world" belongs to the package and to no campaign. It needs
 * the same check and the same new receipt.
 */
private function packageMapPaths(manifest:ContentPackageManifest.ContentPackageManifest):Array<String> {
	final paths:Array<String> = [];
	for (index in 0...manifest.entryCount()) {
		final entry = manifest.entryAt(index);
		if (sameKind(entry.kind, Level))
			paths.push(entry.logicalPath.text());
	}
	return paths;
}

/** Compute one receipt with the repository-owned digest worker. */
private function receipt(logicalPath:String, bytes:Bytes):ContentReceipt
	return new ContentReceipt(logicalPath, bytes.length, runtimeSha256Hex(bytes));

/** Return final planned bytes for one path, or read its unchanged source bytes. */
private function plannedOrSource(files:Array<ContentRefreshFile>, source:ContentPackageSource, logicalPath:String):RefreshReadResult {
	for (file in files)
		if (file.logicalPath == logicalPath)
			return RefreshBytesReady(file.next);
	return readRefreshBytes(source, logicalPath);
}
