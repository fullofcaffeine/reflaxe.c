package caxecraft.app;

import caxecraft.content.ContentPackageModel.ContentPackageOpenResult;
import caxecraft.content.ContentPackageModel.ContentPackageReadResult;
import caxecraft.content.ContentPackageModel.LoadedPackageBytes;
import caxecraft.content.ContentPackageStore;

/**
	Reads one small file of the game folder.

	The bounded package reader does the work: it refuses links, paths outside of the
	folder, and files that are too large. The caller gets the owner of the bytes, or
	null when the file cannot be read.
**/
function readPackagedFile(path:String, maximumBytes:Int):Null<LoadedPackageBytes>
	return switch ContentPackageStore.open(".", "sound-files", maximumBytes) {
		case PackageStoreRejected(_): null;
		case PackageStoreOpened(store):
			switch store.read(path) {
				case PackageBytesRejected(_): null;
				case PackageBytesRead(content): content;
			}
	};
