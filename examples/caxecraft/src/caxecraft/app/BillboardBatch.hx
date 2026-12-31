package caxecraft.app;

#if c
import caxecraft.app.AtlasLayout.planeDepth;
import caxecraft.app.WaterRenderOrder.compareDepth;
import caxecraft.app.WaterSurfaceGeometry.submergedHeight;
import caxecraft.domain.WorldView;
import raylib.Camera3D;
import raylib.Color;
import raylib.Rectangle;
import raylib.Rlgl;
import raylib.Texture2D;
import raylib.Vector2;
import raylib.Vector3;
import raylib.raw.Raylib as RawRaylib;
#end

/**
 * Draw all upright sprites in a view from back to front. A transparent texel
 * must leave the actor behind it visible, so sprites cannot write solid depth.
 * Sorting one list across textures also lets an NPC walk in front of an enemy.
 */

#if c
/** Borrow the atlas handle only until this view finishes drawing. */
private typedef Billboard = {
	final texture:Texture2D;
	final source:Rectangle;
	final center:Vector3;
	final size:Vector2;
	final tint:Color;
	final depth:Float;
	final order:Int;
}

/** A reusable per-view list. The texture catalog owns it for the lifetime of the atlases. */
final class BillboardBatch {
	var pictures:Array<Billboard> = [];

	/** Alternate buffers so a split never edits the list being traversed. */
	var dry:Array<Billboard> = [];

	var forwardX:Float = 0;
	var forwardZ:Float = 0;

	/** Allocate the list once, before the first frame. */
	public function new() {}

	/** Use the same horizontal direction as the camera that turns these planes. */
	public function begin(camera:Camera3D):Void {
		final view:raylib.raw.Camera3D = camera;
		final target:Vector3 = view.target;
		final eye:Vector3 = view.position;
		forwardX = target.x.toFloat() - eye.x.toFloat();
		forwardZ = target.z.toFloat() - eye.z.toFloat();
		pictures.resize(0);
	}

	/** Record the original submission order as a stable tie-break for coplanar sprites. */
	public function add(texture:Texture2D, source:Rectangle, center:Vector3, size:Vector2, tint:Color):Void {
		pictures.push({
			texture: texture,
			source: source,
			center: center,
			size: size,
			tint: tint,
			depth: planeDepth(forwardX, forwardZ, center.x.toFloat(), center.z.toFloat()),
			order: pictures.length
		});
	}

	/**
	 * Submit only the submerged parts before the water pass. Both halves
	 * retain their original horizontal depth and order. A dry sprite never
	 * receives the color of a distant pool through its transparent corners.
	 */
	public function splitUnderwater(cells:WorldView, underwater:BillboardBatch):Void {
		dry.resize(0);
		for (picture in pictures) {
			final height = picture.size.y.toFloat();
			final bottom = picture.center.y.toFloat() - height * 0.5;
			final wet = submergedHeight(cells, picture.center.x.toFloat(), bottom, picture.center.z.toFloat(), height);
			if (wet > 0.0)
				underwater.pictures.push(wet == height ? picture : slice(picture, bottom, 0.0, wet));
			if (wet < height)
				dry.push(wet == 0.0 ? picture : slice(picture, bottom, wet, height));
		}
		final previous = pictures;
		pictures = dry;
		dry = previous;
		dry.resize(0);
	}

	/** Match a world-height interval to its source rows, which run from top to bottom. */
	private static function slice(picture:Billboard, bottom:Float, low:Float, high:Float):Billboard {
		final source:raylib.raw.Rectangle = picture.source;
		final full = picture.size.y.toFloat();
		final scale = source.height.toFloat() / full;
		final top = source.y.toFloat() + (full - high) * scale;
		return {
			texture: picture.texture,
			source: Rectangle.fromFloat(source.x.toFloat(), top, source.width.toFloat(), (high - low) * scale),
			center: Vector3.fromFloat(picture.center.x.toFloat(), bottom + (low + high) * 0.5, picture.center.z.toFloat()),
			size: Vector2.fromFloat(picture.size.x.toFloat(), high - low),
			tint: picture.tint,
			depth: picture.depth,
			order: picture.order
		};
	}

	/** Keep the depth test against the solid world. Restore depth writes before leaving 3D. */
	public function draw(camera:Camera3D):Void {
		if (pictures.length == 0)
			return;
		pictures.sort(backToFront);
		Rlgl.BeginTransparentDraw();
		for (picture in pictures)
			RawRaylib.DrawBillboardRec(camera, picture.texture, picture.source, picture.center, picture.size, picture.tint);
		Rlgl.EndTransparentDraw();
		pictures.resize(0);
	}
}

/** Resolve equal planes identically on every target. */
private function backToFront(left:Billboard, right:Billboard):Int
	return compareDepth(left.depth, left.order, right.depth, right.order);
#end
