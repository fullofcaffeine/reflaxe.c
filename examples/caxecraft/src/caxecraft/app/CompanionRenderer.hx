package caxecraft.app;

#if c
import caxecraft.app.CompanionPresentation.companionInView;
import caxecraft.app.CompanionPresentation.companionLook;
import caxecraft.app.CompanionPresentation.companionPosition;
import caxecraft.app.CompanionPresentation.companionText;
import caxecraft.app.CompanionPresentation.companionTextIsRequest;
import caxecraft.content.RuntimeContentPack.RuntimeContentRegistry;
import caxecraft.domain.Companion.CompanionState;
import caxecraft.domain.GameSession;
import caxecraft.input.ControlPrompts.ControlPromptDevice;
import caxecraft.input.ControlPrompts.gamepadInteractionPrompt;
import caxecraft.localization.RuntimeUiCatalog;
import caxecraft.localization.UiTypes.LocaleCursor;
import caxecraft.localization.UiTypes.UiMessage;
import caxecraft.scenario.MessageId;
import raylib.Camera3D;
import raylib.Vector3;

/**
	Draws a companion and finds its texts.

	`CompanionPresentation` decides what to show. This module joins that decision with
	the content pack and the UI catalog, and it is separate from `CaxecraftApp` so the
	game loop needs only one call for each. It changes no game state.
**/
/** Draw the companion with its feet on the ground, or nothing while it is away. */
function drawCompanion(camera:Camera3D, registry:RuntimeContentRegistry, textures:RuntimeTextureAtlasCatalog, state:Null<CompanionState>, lookX:Float,
		lookZ:Float, tickFraction:Float):Void {
	if (state == null)
		return;
	final look = companionLook(state, lookX, lookZ);
	if (look == null)
		return;
	final sprite = registry.companionSprite(state.profile.type, look.pose);
	if (sprite == null)
		return;
	final place = companionPosition(state, tickFraction);
	final centerY = place.y + sprite.size * (0.5 - sprite.emptyBelow);
	textures.drawSprite(camera, sprite.asset, sprite.cellIndex, Vector3.fromFloat(place.x, centerY, place.z), sprite.size, sprite.size, look.mirrored);
}

/**
	Return the localized companion text for this frame, or empty text.

	The UI catalog finds it by content ID: `companion.`, the ID with a dot instead of
	the colon, and the name of the text. No text or name is written in Haxe.
**/
function companionNotice(session:GameSession, catalog:RuntimeUiCatalog, locale:LocaleCursor, device:ControlPromptDevice, lookX:Float, lookZ:Float):String {
	final view = session.view();
	final state = view.companion;
	if (state == null)
		return "";
	final text = companionText(state, session.companionInteractionAvailable(lookX, lookZ), companionInView(state, view.localPlayer.body, lookX, lookZ));
	if (text.length == 0)
		return "";
	final message = catalog.format(locale, new MessageId("companion." + state.profile.type.text().split(":").join(".") + "." + text), []);
	return companionTextIsRequest(text)
		&& device == ControlPromptDevice.Gamepad ? gamepadInteractionPrompt(message, catalog.text(locale, UiMessage.InteractionControlGamepad)) : message;
}
#end
