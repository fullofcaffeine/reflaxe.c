package caxecraft.app;

import caxecraft.app.HudLayout.HudRectangle;
import caxecraft.content.ContentJson.ContentJsonNode;
import caxecraft.content.ContentPackageModel.ContentPackageOpenResult;
import caxecraft.content.ContentPackageModel.ContentPackageReadResult;
import caxecraft.content.ContentPackagePath.ContentPackagePathResult;
import caxecraft.content.ContentPackagePath;
import caxecraft.content.ContentPackageStore;
import caxecraft.content.RuntimeSchema.RuntimeSchemaReader;

/**
 * Reads the list of asset files that the launcher staged beside the game.
 *
 * The launcher copies each reviewed file and writes one JSON receipt with its
 * ID, kind, path, grid, sprite bounds, and SHA-256 digest. The texture catalog and the font
 * loader both need that receipt. This module is its one reader, so both see the
 * same checked records and neither repeats a file name in code.
 *
 * These are module functions because the receipt has no lifetime of its own:
 * one call reads the file and returns plain records.
 */
/** One staged asset file from the receipt. */
typedef RuntimeAssetRecord = {
	/** Stable asset ID from the asset manifest. */
	final id:String;

	/** Asset kind, for example `sprite-atlas` or `font`. */
	final kind:String;

	/** Checked path below the `assets` directory. */
	final path:String;

	/** Grid columns, or 1 for a file without a grid. */
	final columns:Int;

	/** Grid rows, or 1 for a file without a grid. */
	final rows:Int;

	/** Visible pixel bounds in grid order, empty for assets without sprite poses. */
	final frames:Array<HudRectangle>;

	/** Lowercase SHA-256 digest of the reviewed bytes. */
	final sha256:String;
}

/** Return every record of one receipt, or null when any part of it is wrong. */
function readRuntimeAssetReceipt(path:String):Null<Array<RuntimeAssetRecord>> {
	final store = switch ContentPackageStore.open(".", "runtime-assets", 1024 * 1024) {
		case PackageStoreOpened(value): value;
		case PackageStoreRejected(_): return null;
	};
	final bytes = switch store.read(path) {
		case PackageBytesRead(content): content.bytes;
		case PackageBytesRejected(_): return null;
	};
	final reader = new RuntimeSchemaReader();
	final root = reader.parse(bytes);
	if (root == null)
		return null;
	final fields = reader.object(root, "runtimeAssets", ["schemaVersion", "packId", "assets"]);
	if (fields == null)
		return null;
	final version = reader.integer(reader.field(fields, "schemaVersion"), "schemaVersion", 2, 2);
	final packId = reader.string(reader.field(fields, "packId"), "packId", 128);
	// The limit follows the asset manifest: the receipt lists every staged file.
	final values = reader.array(reader.field(fields, "assets"), "assets", 1, 128);
	if (version == null || packId == null || !RuntimeSchemaReader.validProfile(packId) || values == null)
		return null;

	final records:Array<RuntimeAssetRecord> = [];
	for (index in 0...values.length) {
		final record = readRecord(reader, values[index], index);
		if (record == null)
			return null;
		for (previous in records)
			if (previous.id == record.id)
				return null;
		records.push(record);
	}
	return records;
}

/** Decode one closed launcher receipt record. */
private function readRecord(reader:RuntimeSchemaReader, node:ContentJsonNode, index:Int):Null<RuntimeAssetRecord> {
	final path = "assets[" + index + "]";
	final fields = reader.object(node, path, ["columns", "frames", "id", "kind", "path", "rows", "sha256"]);
	if (fields == null)
		return null;
	final id = reader.string(reader.field(fields, "id"), path + ".id", 128);
	final kind = reader.string(reader.field(fields, "kind"), path + ".kind", 64);
	final logicalPath = reader.string(reader.field(fields, "path"), path + ".path", 256);
	final columns = reader.integer(reader.field(fields, "columns"), path + ".columns", 1, 64);
	final rows = reader.integer(reader.field(fields, "rows"), path + ".rows", 1, 64);
	final sha256 = reader.string(reader.field(fields, "sha256"), path + ".sha256", 64);
	if (id == null
		|| kind == null
		|| logicalPath == null
		|| columns == null
		|| rows == null
		|| sha256 == null
		|| !RuntimeSchemaReader.validProfile(id)
		|| !assetPathIsValid(logicalPath)
		|| sha256.length != 64)
		return null;
	final count = kind == "sprite-atlas" ? columns * rows : 0;
	final entries = reader.array(reader.field(fields, "frames"), path + ".frames", count, count);
	if (entries == null)
		return null;
	final frames:Array<HudRectangle> = [];
	for (entry in entries) {
		final frame = reader.object(entry, path + ".frames", ["x", "y", "width", "height"]);
		if (frame == null)
			return null;
		final x = reader.integer(reader.field(frame, "x"), "x", 0, 16383);
		final y = reader.integer(reader.field(frame, "y"), "y", 0, 16383);
		final width = reader.integer(reader.field(frame, "width"), "width", 1, 16384);
		final height = reader.integer(reader.field(frame, "height"), "height", 1, 16384);
		if (x == null || y == null || width == null || height == null)
			return null;
		frames.push({
			x: x,
			y: y,
			width: width,
			height: height
		});
	}
	return {
		frames: frames,
		id: id,
		kind: kind,
		path: logicalPath,
		columns: columns,
		rows: rows,
		sha256: sha256
	};
}

/** Check the executable-relative spelling, including its file extension. */
private function assetPathIsValid(path:String):Bool
	return switch ContentPackagePath.parse("assets/" + path) {
		case PathAccepted(_): true;
		case PathRejected(_): false;
	};
