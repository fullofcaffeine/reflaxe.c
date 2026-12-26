package caxecraft.content;

import haxe.io.Bytes;
#if (c && caxecraft_posix_hosted)
import caxecraft.content.ContentPackagePath.ContentPackagePathResult;
import caxecraft.content.hosted.PosixPackageApi.createExact as createPosixFile;
import caxecraft.content.hosted.PosixPackageApi.deleteEntry as deletePosixEntry;
import caxecraft.content.hosted.PosixPackageApi.inspect as inspectPosixFile;
import caxecraft.content.hosted.PosixPackageApi.openRoot as openPosixRoot;
import caxecraft.content.hosted.PosixPackageApi.readExact as readPosixFile;
import caxecraft.content.hosted.PosixPackageApi.renameSibling as renamePosixSibling;
import caxecraft.content.hosted.PosixPackageApi.PosixRootInspection;
import caxecraft.content.hosted.PosixPackageStatus;
import caxecraft.content.hosted.PosixPackageStatus.*;
import caxecraft.content.hosted.PosixSystem;
#elseif eval
import haxe.io.Path;
import sys.FileSystem;
import sys.io.File;
#end

/**
 * Writes one file in a player's folder without ever damaging the old one.
 *
 * What: create a new file, or replace an existing one, with exact bytes.
 *
 * Why: `ContentRefreshPublisher` changes a group of files that already exist
 * and renames each old file away first. A creator world can be new, and one
 * world is one file. For one file the safest order is shorter: the old file
 * keeps its name until the operating system swaps in the complete new one.
 *
 * How: write a private stage beside the target, read it back, and then rename
 * it over the target. A rename inside one folder is atomic, which means that
 * another program sees the old file or the new file, and never a half file. A
 * full disk fails while the stage is written, before the old file is touched.
 *
 * The functions keep no state, so a module fits better than a class. File
 * names must stay directly inside the root; package folders are not created.
 */
enum PackageFileReplaceResult {
	/** The named file now contains exactly the requested bytes. */
	PackageFileReplaced;

	/** A new file was requested, but another program already used the name. */
	PackageFileNameTaken;

	/** Nothing changed under the requested name; `detail` is for the log. */
	PackageFileKept(detail:String);
}

/** Create or atomically replace one direct child of the selected root. */
function replacePackageFile(rootPath:String, name:String, next:Bytes):PackageFileReplaceResult {
	#if (c && caxecraft_posix_hosted)
	return replaceNativeFile(rootPath, name, next, false);
	#elseif eval
	return replaceEvalFile(rootPath, name, next, false);
	#else
	return PackageFileKept("file replacement is unavailable on this target");
	#end
}

/**
 * Create one direct child, and never replace a file that appeared meanwhile.
 *
 * Two open games can choose the same free name. On POSIX, an exclusive create
 * reserves the name with an empty file, so exactly one game gets it. The complete
 * file then takes the place of that own reservation. A hard link would leave no
 * empty file after a crash, but some removable disks do not support links.
 */
function createPackageFile(rootPath:String, name:String, next:Bytes):PackageFileReplaceResult {
	#if (c && caxecraft_posix_hosted)
	return replaceNativeFile(rootPath, name, next, true);
	#elseif eval
	return replaceEvalFile(rootPath, name, next, true);
	#else
	return PackageFileKept("file creation is unavailable on this target");
	#end
}

/**
 * Give one existing file another name, replacing an older file of that name.
 *
 * Callers use this to keep damaged bytes available for repair instead of
 * overwriting them. The result is false when the rename did not happen.
 */
function setPackageFileAside(rootPath:String, name:String, asideName:String):Bool {
	#if (c && caxecraft_posix_hosted)
	final target = directChild(name);
	final aside = directChild(asideName);
	if (target == null || aside == null)
		return false;
	final root = Bytes.ofString(rootPath + "\x00");
	final inspection = openPosixRoot(root);
	return inspection.status == PosixOk && renamePosixSibling(root, inspection.device, inspection.inode, target, aside) == PosixOk;
	#elseif eval
	try {
		FileSystem.rename(Path.join([rootPath, name]), Path.join([rootPath, asideName]));
		return true;
	} catch (_:haxe.Exception)
		return false;
	#else
	return false;
	#end
}

#if (c && caxecraft_posix_hosted)
/** Admit one portable name that cannot leave the selected root folder. */
private function directChild(name:String):Null<ContentPackagePath> {
	return switch ContentPackagePath.parse(name) {
		case PathRejected(_): null;
		case PathAccepted(path): path.componentCount() == 1 ? path : null;
	};
}

/** Stage, verify, and rename; a new file also reserves its name before the rename. */
private function replaceNativeFile(rootPath:String, name:String, next:Bytes, mustBeNew:Bool):PackageFileReplaceResult {
	if (rootPath.length == 0 || rootPath.indexOf("\x00") >= 0)
		return PackageFileKept("the folder name is not valid");
	final target = directChild(name);
	// The process number keeps two running games from sharing one stage. A stage
	// with our own number can only be left over from a process that has ended.
	final stage = directChild(".caxecraft-save-" + PosixSystem.processId() + ".new");
	if (target == null || stage == null)
		return PackageFileKept("the file name is not valid");
	final root = Bytes.ofString(rootPath + "\x00");
	final inspection = openPosixRoot(root);
	if (inspection.status != PosixOk)
		return PackageFileKept("the folder cannot be opened");
	if (deletePosixEntry(root, inspection.device, inspection.inode, stage) != PosixOk)
		return PackageFileKept("an old private stage cannot be removed");
	final created = createPosixFile(root, inspection.device, inspection.inode, stage, next);
	if (created.status != PosixOk) {
		if (created.stageOwned)
			deletePosixEntry(root, inspection.device, inspection.inode, stage);
		return PackageFileKept("the new bytes cannot be written");
	}
	if (!stageMatches(root, inspection, stage, next)) {
		deletePosixEntry(root, inspection.device, inspection.inode, stage);
		return PackageFileKept("the written bytes differ from the draft");
	}
	if (mustBeNew) {
		final reserved = createPosixFile(root, inspection.device, inspection.inode, target, Bytes.alloc(0));
		if (reserved.status != PosixOk) {
			if (reserved.stageOwned)
				deletePosixEntry(root, inspection.device, inspection.inode, target);
			deletePosixEntry(root, inspection.device, inspection.inode, stage);
			return reserved.status == PosixEntryExists ? PackageFileNameTaken : PackageFileKept("the new name cannot be reserved");
		}
	}
	if (renamePosixSibling(root, inspection.device, inspection.inode, stage, target) != PosixOk) {
		if (mustBeNew)
			deletePosixEntry(root, inspection.device, inspection.inode, target);
		deletePosixEntry(root, inspection.device, inspection.inode, stage);
		return PackageFileKept("the new file cannot take its final name");
	}
	return PackageFileReplaced;
}

/** Read the stage back, so a lying write can never replace a good file. */
private function stageMatches(root:Bytes, inspection:PosixRootInspection, stage:ContentPackagePath, expected:Bytes):Bool {
	final facts = inspectPosixFile(root, inspection.device, inspection.inode, stage, ContentPackageStore.MAXIMUM_PACKAGE_BYTES);
	if (facts.status != PosixOk || facts.size != expected.length)
		return false;
	final actual = Bytes.alloc(facts.size);
	final read = readPosixFile(root, inspection.device, inspection.inode, stage, facts.size, facts.device, facts.inode, facts.modifiedSeconds,
		facts.modifiedNanoseconds, actual);
	return read == PosixOk && actual.compare(expected) == 0;
}

#elseif eval
/** Follow the same order on the Haxe host, which has no exclusive create. */
private function replaceEvalFile(rootPath:String, name:String, next:Bytes, mustBeNew:Bool):PackageFileReplaceResult {
	final stage = Path.join([rootPath, ".caxecraft-save.new"]);
	try {
		if (FileSystem.exists(stage))
			FileSystem.deleteFile(stage);
		File.saveBytes(stage, next);
		if (File.getBytes(stage).compare(next) != 0)
			throw new haxe.Exception("the written bytes differ from the draft");
		if (mustBeNew && FileSystem.exists(Path.join([rootPath, name]))) {
			FileSystem.deleteFile(stage);
			return PackageFileNameTaken;
		}
		FileSystem.rename(stage, Path.join([rootPath, name]));
		return PackageFileReplaced;
	} catch (error:haxe.Exception) {
		return PackageFileKept(error.message);
	}
}
#end
