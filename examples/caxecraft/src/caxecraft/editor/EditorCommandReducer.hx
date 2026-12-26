package caxecraft.editor;

import caxecraft.editor.EditorTypes.EditorCommand;
import caxecraft.editor.EditorTypes.EditorCommandFamily;
import caxecraft.editor.EditorTypes.EditorError;
import caxecraft.editor.EditorTypes.EditorSettings;
import caxecraft.editor.EditorWorldGrid.EditorWorldResult;
import caxecraft.editor.EditorWorldGrid.fill as fillWorld;
import caxecraft.editor.EditorWorldGrid.paintMany as paintWorld;
import caxecraft.editor.EditorWorldGrid.paint as paintWorldVoxel;
import caxecraft.editor.EditorWorldGrid.resize as resizeWorld;
import caxecraft.editor.EditorEnvironment.copyEnvironment;
import caxecraft.editor.EditorObjectRename.renameScenarioObject;
import caxecraft.editor.EditorFlowDefinitions.flowSequenceIsReferenced;
import caxecraft.editor.EditorFlowDefinitions.flowVariableIsReferenced;
import caxecraft.editor.EditorFlowSequenceSignature.EditorFlowSignatureResult;
import caxecraft.editor.EditorFlowSequenceSignature.editFlowSequenceSignature;
import caxecraft.editor.EditorFlowIdentityRename.renameFlowSequence;
import caxecraft.editor.EditorFlowIdentityRename.renameFlowVariable;
import caxecraft.scenario.CaxeFlow.FlowRule;
import caxecraft.scenario.CaxeFlow.FlowSequence;
import caxecraft.scenario.CaxeFlow.FlowVariable;
import caxecraft.scenario.CaxeFlowCopy.copyFlowSequence;
import caxecraft.scenario.CaxeFlowCopy.copyFlowVariable;
import caxecraft.scenario.CaxeFlowCopy.copyFlowRule;
import caxecraft.scenario.ContentId;
import caxecraft.scenario.LocaleId;
import caxecraft.scenario.MessageId;
import caxecraft.scenario.Scenario;
import caxecraft.scenario.ScenarioContentRegistry;
import caxecraft.scenario.ScenarioEnvironment;
import caxecraft.scenario.ScenarioGeometry.ScenarioTransform;
import caxecraft.scenario.ScenarioGeometry.VoxelBounds;
import caxecraft.scenario.ScenarioGeometry.VoxelPoint;
import caxecraft.scenario.ScenarioGeometry.VoxelSize;
import caxecraft.scenario.ScenarioId;
import caxecraft.scenario.ScenarioId.isValidScenarioIdText;
import caxecraft.scenario.ScenarioObject;
import caxecraft.scenario.ScenarioObject.ObjectPlacement;
import caxecraft.scenario.ScenarioStory.ScenarioDialogue;
import caxecraft.scenario.ScenarioStory.ScenarioObjective;
import caxecraft.scenario.ScenarioStory.ScenarioSpeakerName;
import caxecraft.scenario.ScenarioTag;
import caxecraft.scenario.ScenarioText;
import caxecraft.scenario.ScenarioMessages;
import caxecraft.scenario.ScenarioMessages.ScenarioLocaleCatalog;
import caxecraft.scenario.ScenarioMessages.ScenarioMessage;
import caxecraft.scenario.ScenarioWorld.BlockPaletteEntry;
import caxecraft.scenario.ScenarioWorld.ScenarioFluid;

/** Internal candidate state produced before a command is committed to history. */
@:noCompletion
typedef EditorReduction = {
	final scenario:Scenario;
	final family:EditorCommandFamily;
}

/** Private image facts that make one reducer decision safe and explicit. */
@:noCompletion
typedef EditorReductionContext = {
	final settings:EditorSettings;
	final worldGridEditable:Bool;

	/** Knows which kinds of thing are companions. */
	final registry:ScenarioContentRegistry;
}

/** Internal typed result for candidate command application. */
@:noCompletion
enum EditorReductionResult {
	ReductionReady(value:EditorReduction);
	ReductionRejected(error:EditorError);
}

/**
	Applies one closed command to an isolated draft copy.

	The reducer owns no state between calls: every dependency arrives as an
	argument and every accepted edit returns a new candidate value. Module
	functions express that data flow directly; a static-only class would only
	repeat the source module's name.

	`apply` must remain module-public so `EditorSession` can import it from
	another file. Haxe's `@:noCompletion` keeps that internal building block out
	of ordinary IDE suggestions, guiding application code toward the session
	that owns snapshot isolation and history. The metadata is only a completion
	hint: explicit imports remain type-checked normally, and haxe.c emits no
	access check or runtime behavior for it.
**/
@:noCompletion
function apply(scenario:Scenario, command:EditorCommand, context:EditorReductionContext):EditorReductionResult {
	return switch command {
		case SetTitle(title):
			setTitle(scenario, title);
		case SetEnvironment(environment):
			ready(withEnvironment(scenario, environment), DocumentMetadata);
		case ResizeWorld(size):
			switch resizeWorld(scenario.world, size) {
				case WorldRejected(error): ReductionRejected(error);
				case WorldReady(world): ready(withWorld(scenario, world), WorldShape);
			}
		case SetPaletteEntry(code, blockType):
			setPaletteEntry(scenario, code, blockType);
		case PaintVoxel(point, paletteCode):
			paintVoxel(scenario, point, paletteCode, context.settings.selectionCells, context.worldGridEditable);
		case EraseVoxel(point):
			paintVoxel(scenario, point, 0, context.settings.selectionCells, context.worldGridEditable);
		case PaintVoxels(points, paletteCode):
			paint(scenario, points, paletteCode, context.settings.selectionCells);
		case EraseVoxels(points):
			paint(scenario, points, 0, context.settings.selectionCells);
		case FillBounds(bounds, paletteCode):
			fillBounds(scenario, bounds, paletteCode);
		case PutFluid(fluid):
			ready(withFluids(scenario, putFluid(scenario.world.fluids, fluid)), Fluid);
		case RemoveFluid(id):
			removeWorldFluid(scenario, id);
		case StampPrefab(id, prefabType, tags, transform):
			stampPrefab(scenario, id, prefabType, tags, transform);
		case PutObject(object):
			putPlacedObject(scenario, object, context.registry);
		case MoveObjectBy(id, delta):
			moveObjectBy(scenario, id, delta);
		case RotateObjectBy(id, degrees):
			rotateObjectBy(scenario, id, degrees);
		case ResizeTriggerTo(id, size):
			resizeTriggerTo(scenario, id, size);
		case RenameObject(before, after):
			renamePlacedObject(scenario, before, after);
		case RemoveObject(id):
			removePlacedObject(scenario, id);
		case PutDialogue(dialogue):
			ready(withDialogues(scenario, putDialogue(scenario.story.dialogues, dialogue)), Dialogue);
		case RemoveDialogue(id):
			removeStoryDialogue(scenario, id);
		case PutObjective(objective):
			ready(withObjectives(scenario, putObjective(scenario.story.objectives, objective)), Objective);
		case RemoveObjective(id):
			removeStoryObjective(scenario, id);
		case PutRule(rule):
			ready(withRules(scenario, putRule(scenario.flow.rules, rule)), Rule);
		case RemoveRule(id):
			removeFlowRule(scenario, id);
		case PutFlowVariable(variable):
			ready(withFlowDefinitions(scenario, putFlowVariable(scenario.flow.variables, variable), scenario.flow.sequences), Rule);
		case RemoveFlowVariable(id):
			removeFlowVariableFromScenario(scenario, id);
		case RenameFlowVariable(before, after):
			renameFlowVariableInScenario(scenario, before, after);
		case PutFlowSequence(sequence):
			ready(withFlowDefinitions(scenario, scenario.flow.variables, putFlowSequence(scenario.flow.sequences, sequence)), Rule);
		case RemoveFlowSequence(id):
			removeFlowSequenceFromScenario(scenario, id);
		case RenameFlowSequence(before, after):
			renameFlowSequenceInScenario(scenario, before, after);
		case EditFlowSequenceParameter(sequence, edit):
			switch editFlowSequenceSignature(scenario, sequence, edit) {
				case FlowSignatureUpdated(variables, sequences, rules): ready(withFlow(scenario, variables, sequences, rules), Rule);
				case FlowSignatureMissingSequence(id): ReductionRejected(MissingFlowSequence(id));
				case FlowSignatureInvalidIndex(id, index): ReductionRejected(InvalidFlowSequenceParameter(id, index));
				case FlowSignatureInvalidName(id): ReductionRejected(InvalidFlowDefinitionName(id));
				case FlowSignatureDuplicateParameter(id): ReductionRejected(DuplicateFlowParameter(id));
				case FlowSignatureParameterInUse(id): ReductionRejected(FlowParameterInUse(id));
			}
		case SetDefaultLocale(locale):
			setDefaultLocale(scenario, locale);
		case PutLocale(locale):
			ready(withMessages(scenario, putLocale(scenario.messages, locale)), Localization);
		case RemoveLocale(locale):
			removeLocale(scenario, locale);
		case PutMessage(locale, message):
			putMessage(scenario, locale, message);
		case RemoveMessage(locale, message):
			removeMessage(scenario, locale, message);
		case RestoreLastPlayable:
			ReductionRejected(NoPlayableScenario);
	}
}

/** Replace the optional presentation value while retaining the complete scenario. */
private function withEnvironment(scenario:Scenario, environment:Null<ScenarioEnvironment>):Scenario {
	return {
		formatVersion: scenario.formatVersion,
		requiredFeatures: scenario.requiredFeatures.copy(),
		optionalFeatures: scenario.optionalFeatures.copy(),
		id: scenario.id,
		assetPack: scenario.assetPack,
		messages: scenario.messages,
		title: scenario.title,
		mode: scenario.mode,
		environment: environment == null ? null : copyEnvironment(environment),
		world: scenario.world,
		objects: scenario.objects,
		story: scenario.story,
		flow: scenario.flow,
		extensions: scenario.extensions.copy()
	};
}

/**
	Replace document metadata without exposing the mutable editor draft.

	An empty literal would produce a blank name in the campaign tree and native
	editor, so the command rejects it before a candidate snapshot is created.
	Message-backed titles keep their typed message identity and are validated by
	the ordinary scenario validator when the draft is prepared for play.
**/
private function setTitle(scenario:Scenario, title:ScenarioText):EditorReductionResult {
	switch title {
		case Literal(text):
			if (text.length == 0)
				return ReductionRejected(InvalidTitle);
		case Message(_):
	}
	return ready(copy(scenario, scenario.messages, title, scenario.world, scenario.objects, scenario.story.dialogues, scenario.story.objectives,
		scenario.flow.rules),
		DocumentMetadata);
}

private function setDefaultLocale(scenario:Scenario, locale:LocaleId):EditorReductionResult {
	return switch scenario.messages {
		case NoMessageCatalog: ReductionRejected(MissingLocale(locale));
		case EmbeddedMessageCatalog(catalog):
			if (!hasLocale(catalog.locales,
				locale)) ReductionRejected(MissingLocale(locale)); else ready(withMessages(scenario,
				EmbeddedMessageCatalog({defaultLocale: locale, locales: copyLocales(catalog.locales)})), Localization);
	};
}

private function removeLocale(scenario:Scenario, locale:LocaleId):EditorReductionResult {
	return switch scenario.messages {
		case NoMessageCatalog: ReductionRejected(MissingLocale(locale));
		case EmbeddedMessageCatalog(catalog):
			if (!hasLocale(catalog.locales,
				locale)) ReductionRejected(MissingLocale(locale)); else if (sameLocale(catalog.defaultLocale, locale)
				&& catalog.locales.length > 1) ReductionRejected(CannotRemoveDefaultLocale(locale)); else {
				final locales = [
					for (value in catalog.locales)
						if (!sameLocale(value.id, locale)) copyLocale(value)
				];
				final messages = locales.length == 0 ? NoMessageCatalog : EmbeddedMessageCatalog({
					defaultLocale: catalog.defaultLocale,
					locales: locales
				});
				ready(withMessages(scenario, messages), Localization);
			}
	};
}

private function putMessage(scenario:Scenario, locale:LocaleId, message:ScenarioMessage):EditorReductionResult {
	return switch scenario.messages {
		case NoMessageCatalog: ReductionRejected(MissingLocale(locale));
		case EmbeddedMessageCatalog(catalog):
			if (!hasLocale(catalog.locales, locale)) ReductionRejected(MissingLocale(locale)); else {
				final locales:Array<ScenarioLocaleCatalog> = [];
				for (value in catalog.locales)
					if (sameLocale(value.id, locale))
						locales.push({id: value.id, messages: putMessageValue(value.messages, message)});
					else
						locales.push(copyLocale(value));
				ready(withMessages(scenario, EmbeddedMessageCatalog({defaultLocale: catalog.defaultLocale, locales: locales})), Localization);
			}
	};
}

private function removeMessage(scenario:Scenario, locale:LocaleId, message:MessageId):EditorReductionResult {
	return switch scenario.messages {
		case NoMessageCatalog: ReductionRejected(MissingLocale(locale));
		case EmbeddedMessageCatalog(catalog):
			final found = findLocale(catalog.locales, locale);
			if (found == null) ReductionRejected(MissingLocale(locale)); else if (!hasMessage(found.messages,
				message)) ReductionRejected(MissingMessage(locale, message)); else {
				final locales:Array<ScenarioLocaleCatalog> = [];
				for (value in catalog.locales)
					if (sameLocale(value.id, locale))
						locales.push({
							id: value.id,
							messages: [
								for (entry in value.messages)
									if (!sameMessage(entry.id, message)) copyMessage(entry)
							]
						});
					else
						locales.push(copyLocale(value));
				ready(withMessages(scenario, EmbeddedMessageCatalog({defaultLocale: catalog.defaultLocale, locales: locales})), Localization);
			}
	};
}

private function setPaletteEntry(scenario:Scenario, code:Int, blockType:ContentId):EditorReductionResult {
	if (code < 0 || code > 255)
		return ReductionRejected(InvalidPaletteCode(code));
	return ready(withWorld(scenario, {
		size: scenario.world.size,
		palette: putPalette(scenario.world.palette, {code: code, blockType: blockType}),
		chunks: scenario.world.chunks.copy(),
		fluids: scenario.world.fluids.copy()
	}), Voxel);
}

private function fillBounds(scenario:Scenario, bounds:VoxelBounds, paletteCode:Int):EditorReductionResult {
	if (!hasPaletteCode(scenario, paletteCode))
		return ReductionRejected(UnknownPaletteCode(paletteCode));
	return switch fillWorld(scenario.world, bounds, paletteCode) {
		case WorldRejected(error): ReductionRejected(error);
		case WorldReady(world): ready(withWorld(scenario, world), Voxel);
	}
}

private function stampPrefab(scenario:Scenario, id:ScenarioId, prefabType:ContentId, tags:Array<ScenarioTag>,
		transform:ScenarioTransform):EditorReductionResult {
	if (hasObject(scenario, id))
		return ReductionRejected(DuplicateObject(id));
	final objects = scenario.objects.copy();
	objects.push({id: id, tags: tags.copy(), placement: Prefab(prefabType, copyTransform(transform))});
	return ready(withObjects(scenario, objects), Prefab);
}

/**
	Remove one object and the record of its name in the same edit.

	A name without its object makes the level invalid, and a creator cannot see that
	record in the world. A record with a portrait belongs to a speaker without an
	object, so it stays.

	The only player start also stays, because a level without it cannot be played and
	the visible tools cannot place a new one.
**/
private function removePlacedObject(scenario:Scenario, id:ScenarioId):EditorReductionResult {
	if (!hasObject(scenario, id))
		return ReductionRejected(MissingObject(id));
	if (isPlayerStart(scenario.objects, id) && !hasOtherPlayerStart(scenario.objects, id))
		return ReductionRejected(OnlyPlayerStart(id));
	final without = withObjects(scenario, removeObject(scenario.objects, id));
	final names = [
		for (speakerName in scenario.story.speakerNames)
			if (speakerName.portrait != null || !same(speakerName.speaker, id)) speakerName
	];
	return ready(withSpeakerNames(without, names), Placement);
}

/**
	Add one object, or replace the object with the same ID.

	A new player start or companion is refused while another one exists, because a level
	with two cannot be saved. One that is already in the level can still change, so a
	level with two stays repairable.
**/
private function putPlacedObject(scenario:Scenario, object:ScenarioObject, registry:ScenarioContentRegistry):EditorReductionResult {
	final makesNewStart = object.placement.match(PlayerSpawn(_)) && !isPlayerStart(scenario.objects, object.id);
	if (makesNewStart && hasOtherPlayerStart(scenario.objects, object.id))
		return ReductionRejected(SecondPlayerStart(object.id));
	if (isCompanion(object, registry)) {
		var alreadyCompanion = false;
		var otherCompanion = false;
		for (placed in scenario.objects)
			if (isCompanion(placed, registry)) {
				if (same(placed.id, object.id))
					alreadyCompanion = true;
				else
					otherCompanion = true;
			}
		if (otherCompanion && !alreadyCompanion)
			return ReductionRejected(SecondCompanion(object.id));
	}
	return ready(withObjects(scenario, putObject(scenario.objects, object)), Placement);
}

/** True for a friend that travels with the player. */
private function isCompanion(object:ScenarioObject, registry:ScenarioContentRegistry):Bool
	return switch object.placement {
		case Entity(entityType, _): registry.isCompanion(entityType);
		case _: false;
	};

/** True when the level has a player start with this ID. */
private function isPlayerStart(objects:Array<ScenarioObject>, id:ScenarioId):Bool {
	for (object in objects)
		if (same(object.id, id) && object.placement.match(PlayerSpawn(_)))
			return true;
	return false;
}

/** True when the level has a player start with another ID. */
private function hasOtherPlayerStart(objects:Array<ScenarioObject>, id:ScenarioId):Bool {
	for (object in objects)
		if (!same(object.id, id) && object.placement.match(PlayerSpawn(_)))
			return true;
	return false;
}

/** Move one object while preserving every placement-specific payload field. */
private function moveObjectBy(scenario:Scenario, id:ScenarioId, delta:VoxelPoint):EditorReductionResult {
	final existing = findObject(scenario.objects, id);
	if (existing == null)
		return ReductionRejected(MissingObject(id));
	final placement = movePlacement(existing.placement, scenario.world.size, delta);
	if (placement == null)
		return ReductionRejected(ObjectMoveOutsideWorld(id, delta));
	return ready(withObjects(scenario, putObject(scenario.objects, {
		id: existing.id,
		tags: existing.tags.copy(),
		placement: placement
	})), Placement);
}

/** Rotate one directional placement while preserving every role-specific payload field. */
private function rotateObjectBy(scenario:Scenario, id:ScenarioId, degrees:Int):EditorReductionResult {
	final existing = findObject(scenario.objects, id);
	if (existing == null)
		return ReductionRejected(MissingObject(id));
	final placement = rotatePlacement(existing.placement, degrees);
	if (placement == null)
		return ReductionRejected(ObjectCannotRotate(id));
	return ready(withObjects(scenario, putObject(scenario.objects, {
		id: existing.id,
		tags: existing.tags.copy(),
		placement: placement
	})), Placement);
}

/** Resize one bounded trigger while preserving its origin, identity, tags, and role. */
private function resizeTriggerTo(scenario:Scenario, id:ScenarioId, size:VoxelSize):EditorReductionResult {
	final existing = findObject(scenario.objects, id);
	if (existing == null)
		return ReductionRejected(MissingObject(id));
	final bounds = switch existing.placement {
		case TriggerZone(value): value;
		case _: return ReductionRejected(ObjectCannotResize(id));
	};
	if (size.width <= 0 || size.height <= 0 || size.depth <= 0)
		return ReductionRejected(InvalidTriggerSize(id, size));
	if (!canResizeBounds(bounds, scenario.world.size, size))
		return ReductionRejected(ObjectResizeOutsideWorld(id, size));
	return ready(withObjects(scenario, putObject(scenario.objects, {
		id: existing.id,
		tags: existing.tags.copy(),
		placement: TriggerZone({origin: copyPoint(bounds.origin), size: copySize(size)})
	})), Placement);
}

/**
	Rename one object only when its new canonical identity is valid and unused.

	A dialogue speaker without an object also uses an identity. Two owners of one ID
	would become one speaker on the next rename, so the ID of such a speaker is taken.
	The name record of a removed character does not take its ID: a replacement needs
	exactly that ID to get the name and the dialogue lines back.
**/
private function renamePlacedObject(scenario:Scenario, before:ScenarioId, after:ScenarioId):EditorReductionResult {
	if (!hasObject(scenario, before))
		return ReductionRejected(MissingObject(before));
	if (!isValidScenarioIdText(after.text()))
		return ReductionRejected(InvalidObjectName(after));
	if (!same(before, after) && (hasObject(scenario, after) || hasAbsentSpeaker(scenario, after)))
		return ReductionRejected(DuplicateObject(after));
	return ready(renameScenarioObject(scenario, before, after), Placement);
}

/** Apply yaw only to placements that store an authored transform. */
private function rotatePlacement(placement:ObjectPlacement, degrees:Int):Null<ObjectPlacement> {
	return switch placement {
		case PlayerSpawn(transform): PlayerSpawn(rotatedTransform(transform, degrees));
		case Checkpoint(transform): Checkpoint(rotatedTransform(transform, degrees));
		case Item(itemType, quantity, transform): Item(itemType, quantity, rotatedTransform(transform, degrees));
		case Entity(entityType, transform): Entity(entityType, rotatedTransform(transform, degrees));
		case Npc(npcType, dialogue, transform): Npc(npcType, dialogue, rotatedTransform(transform, degrees));
		case Prefab(prefabType, transform): Prefab(prefabType, rotatedTransform(transform, degrees));
		case TriggerZone(_): null;
		case StatefulObject(objectType, initialState, transform): StatefulObject(objectType, initialState, rotatedTransform(transform, degrees));
	};
}

/** Normalize an arbitrary signed request before adding it to validated yaw. */
private function rotatedTransform(transform:ScenarioTransform, degrees:Int):ScenarioTransform {
	var yaw = transform.yawDegrees + degrees % 360;
	if (yaw < 0)
		yaw += 360;
	if (yaw >= 360)
		yaw -= 360;
	return {
		xMilli: transform.xMilli,
		yMilli: transform.yMilli,
		zMilli: transform.zMilli,
		yawDegrees: yaw
	};
}

/** Translate each closed CAXEMAP placement role by the same voxel delta. */
private function movePlacement(placement:ObjectPlacement, worldSize:VoxelSize, delta:VoxelPoint):Null<ObjectPlacement> {
	return switch placement {
		case PlayerSpawn(transform): movedTransform(transform, worldSize, delta, PlayerSpawn);
		case Checkpoint(transform): movedTransform(transform, worldSize, delta, Checkpoint);
		case Item(itemType, quantity, transform): movedTransform(transform, worldSize, delta, value -> Item(itemType, quantity, value));
		case Entity(entityType, transform): movedTransform(transform, worldSize, delta, value -> Entity(entityType, value));
		case Npc(npcType, dialogue, transform): movedTransform(transform, worldSize, delta, value -> Npc(npcType, dialogue, value));
		case Prefab(prefabType, transform): movedTransform(transform, worldSize, delta, value -> Prefab(prefabType, value));
		case TriggerZone(bounds):
			if (!canMoveBounds(bounds, worldSize, delta)) null; else TriggerZone({
				origin: {x: bounds.origin.x + delta.x, y: bounds.origin.y + delta.y, z: bounds.origin.z + delta.z},
				size: copySize(bounds.size)
			});
		case StatefulObject(objectType, initialState, transform):
			movedTransform(transform, worldSize, delta, value -> StatefulObject(objectType, initialState, value));
	};
}

/** Move a millimeter transform only after a cell-space check makes arithmetic safe. */
private function movedTransform(transform:ScenarioTransform, worldSize:VoxelSize, delta:VoxelPoint,
		make:ScenarioTransform->ObjectPlacement):Null<ObjectPlacement> {
	final x = Std.int(transform.xMilli / 1000);
	final y = Std.int(transform.yMilli / 1000);
	final z = Std.int(transform.zMilli / 1000);
	if (!canMoveCoordinate(x, worldSize.width, delta.x)
		|| !canMoveCoordinate(y, worldSize.height, delta.y)
		|| !canMoveCoordinate(z, worldSize.depth, delta.z))
		return null;
	return make({
		xMilli: transform.xMilli + delta.x * 1000,
		yMilli: transform.yMilli + delta.y * 1000,
		zMilli: transform.zMilli + delta.z * 1000,
		yawDegrees: transform.yawDegrees
	});
}

/** Test a coordinate before adding a possibly hostile delta. */
private inline function canMoveCoordinate(current:Int, limit:Int, delta:Int):Bool
	return delta >= -current && delta < limit - current;

/** Keep the complete half-open trigger box inside the finite world. */
private inline function canMoveBounds(bounds:VoxelBounds, worldSize:VoxelSize, delta:VoxelPoint):Bool
	return delta.x >= -bounds.origin.x
		&& delta.x <= worldSize.width - bounds.size.width - bounds.origin.x
		&& delta.y >= -bounds.origin.y
		&& delta.y <= worldSize.height - bounds.size.height - bounds.origin.y
		&& delta.z >= -bounds.origin.z
		&& delta.z <= worldSize.depth - bounds.size.depth - bounds.origin.z;

/** Compare remaining axis capacity before addition so hostile sizes cannot overflow. */
private inline function canResizeBounds(bounds:VoxelBounds, worldSize:VoxelSize, size:VoxelSize):Bool
	return bounds.origin.x >= 0
		&& bounds.origin.y >= 0
		&& bounds.origin.z >= 0
		&& size.width <= worldSize.width - bounds.origin.x
		&& size.height <= worldSize.height - bounds.origin.y
		&& size.depth <= worldSize.depth - bounds.origin.z;

private function removeWorldFluid(scenario:Scenario, id:ScenarioId):EditorReductionResult {
	if (!hasFluid(scenario, id))
		return ReductionRejected(MissingFluid(id));
	return ready(withFluids(scenario, removeFluid(scenario.world.fluids, id)), Fluid);
}

private function removeStoryDialogue(scenario:Scenario, id:ScenarioId):EditorReductionResult {
	if (!hasDialogue(scenario, id))
		return ReductionRejected(MissingDialogue(id));
	return ready(withDialogues(scenario, removeDialogue(scenario.story.dialogues, id)), Dialogue);
}

private function removeStoryObjective(scenario:Scenario, id:ScenarioId):EditorReductionResult {
	if (!hasObjective(scenario, id))
		return ReductionRejected(MissingObjective(id));
	return ready(withObjectives(scenario, removeObjective(scenario.story.objectives, id)), Objective);
}

private function removeFlowRule(scenario:Scenario, id:ScenarioId):EditorReductionResult {
	if (!hasRule(scenario, id))
		return ReductionRejected(MissingRule(id));
	return ready(withRules(scenario, removeRule(scenario.flow.rules, id)), Rule);
}

/** Refuse a destructive visual delete before it can publish a broken draft. */
private function removeFlowVariableFromScenario(scenario:Scenario, id:ScenarioId):EditorReductionResult {
	if (!hasFlowVariable(scenario, id))
		return ReductionRejected(MissingFlowVariable(id));
	if (flowVariableIsReferenced(scenario, id))
		return ReductionRejected(FlowDefinitionInUse(id));
	return ready(withFlowDefinitions(scenario, removeFlowVariable(scenario.flow.variables, id), scenario.flow.sequences), Rule);
}

/** Refuse sequence deletion while a local scope, call, or schedule still names it. */
private function removeFlowSequenceFromScenario(scenario:Scenario, id:ScenarioId):EditorReductionResult {
	if (!hasFlowSequence(scenario, id))
		return ReductionRejected(MissingFlowSequence(id));
	if (flowSequenceIsReferenced(scenario, id))
		return ReductionRejected(FlowDefinitionInUse(id));
	return ready(withFlowDefinitions(scenario, scenario.flow.variables, removeFlowSequence(scenario.flow.sequences, id)), Rule);
}

/** Rename a variable only when its canonical identity remains unambiguous. */
private function renameFlowVariableInScenario(scenario:Scenario, before:ScenarioId, after:ScenarioId):EditorReductionResult {
	if (!hasFlowVariable(scenario, before))
		return ReductionRejected(MissingFlowVariable(before));
	if (!isValidScenarioIdText(after.text()))
		return ReductionRejected(InvalidFlowDefinitionName(after));
	if (!same(before, after) && (hasFlowVariable(scenario, after) || hasFlowParameter(scenario, after)))
		return ReductionRejected(DuplicateFlowDefinition(after));
	final renamed = renameFlowVariable(scenario, before, after);
	return ready(withFlow(scenario, renamed.variables, renamed.sequences, renamed.rules), Rule);
}

/** Rename a sequence together with every local scope, call, and schedule. */
private function renameFlowSequenceInScenario(scenario:Scenario, before:ScenarioId, after:ScenarioId):EditorReductionResult {
	if (!hasFlowSequence(scenario, before))
		return ReductionRejected(MissingFlowSequence(before));
	if (!isValidScenarioIdText(after.text()))
		return ReductionRejected(InvalidFlowDefinitionName(after));
	if (!same(before, after) && hasFlowSequence(scenario, after))
		return ReductionRejected(DuplicateFlowDefinition(after));
	final renamed = renameFlowSequence(scenario, before, after);
	return ready(withFlow(scenario, renamed.variables, renamed.sequences, renamed.rules), Rule);
}

private function paint(scenario:Scenario, points:Array<VoxelPoint>, paletteCode:Int, maximumCells:Int):EditorReductionResult {
	if (points.length > maximumCells)
		return ReductionRejected(VoxelEditTooLarge(points.length, maximumCells));
	if (!hasPaletteCode(scenario, paletteCode))
		return ReductionRejected(UnknownPaletteCode(paletteCode));
	return switch paintWorld(scenario.world, points, paletteCode) {
		case WorldRejected(error): ReductionRejected(error);
		case WorldReady(world): ready(withWorld(scenario, world), Voxel);
	}
}

/** Apply one trusted chunk-local voxel change through the shared palette gate. */
private function paintVoxel(scenario:Scenario, point:VoxelPoint, paletteCode:Int, maximumCells:Int, worldGridEditable:Bool):EditorReductionResult {
	if (maximumCells < 1)
		return ReductionRejected(VoxelEditTooLarge(1, maximumCells));
	if (!hasPaletteCode(scenario, paletteCode))
		return ReductionRejected(UnknownPaletteCode(paletteCode));
	return switch paintWorldVoxel(scenario.world, point, paletteCode, worldGridEditable) {
		case WorldRejected(error): ReductionRejected(error);
		case WorldReady(world): ready(withWorld(scenario, world), Voxel);
	}
}

private function ready(scenario:Scenario, family:EditorCommandFamily):EditorReductionResult
	return ReductionReady({scenario: scenario, family: family});

private function hasPaletteCode(scenario:Scenario, code:Int):Bool {
	for (entry in scenario.world.palette)
		if (entry.code == code)
			return true;
	return false;
}

private function hasObject(scenario:Scenario, id:ScenarioId):Bool {
	for (value in scenario.objects)
		if (same(value.id, id))
			return true;
	return false;
}

/** Return the canonical object record for one stable identity. */
private function findObject(values:Array<ScenarioObject>, id:ScenarioId):Null<ScenarioObject> {
	for (value in values)
		if (same(value.id, id))
			return value;
	return null;
}

private function hasFluid(scenario:Scenario, id:ScenarioId):Bool {
	for (value in scenario.world.fluids)
		if (same(value.id, id))
			return true;
	return false;
}

private function hasDialogue(scenario:Scenario, id:ScenarioId):Bool {
	for (value in scenario.story.dialogues)
		if (same(value.id, id))
			return true;
	return false;
}

private function hasObjective(scenario:Scenario, id:ScenarioId):Bool {
	for (value in scenario.story.objectives)
		if (same(value.id, id))
			return true;
	return false;
}

private function hasRule(scenario:Scenario, id:ScenarioId):Bool {
	for (value in scenario.flow.rules)
		if (same(value.id, id))
			return true;
	return false;
}

private function hasFlowVariable(scenario:Scenario, id:ScenarioId):Bool {
	for (value in scenario.flow.variables)
		if (same(value.id, id))
			return true;
	return false;
}

/** True when any reusable sequence already owns this parameter identity. */
private function hasFlowParameter(scenario:Scenario, id:ScenarioId):Bool {
	for (sequence in scenario.flow.sequences)
		for (parameter in sequence.parameters)
			if (same(parameter.id, id))
				return true;
	return false;
}

private function hasFlowSequence(scenario:Scenario, id:ScenarioId):Bool {
	for (value in scenario.flow.sequences)
		if (same(value.id, id))
			return true;
	return false;
}

private function putPalette(values:Array<BlockPaletteEntry>, entry:BlockPaletteEntry):Array<BlockPaletteEntry> {
	final result:Array<BlockPaletteEntry> = [];
	var replaced = false;
	for (value in values)
		if (value.code == entry.code) {
			if (!replaced)
				result.push(entry);
			replaced = true;
		} else
			result.push(value);
	if (!replaced)
		result.push(entry);
	return result;
}

private function putObject(values:Array<ScenarioObject>, replacement:ScenarioObject):Array<ScenarioObject> {
	final result:Array<ScenarioObject> = [];
	var replaced = false;
	for (value in values)
		if (same(value.id, replacement.id)) {
			if (!replaced)
				result.push(copyObject(replacement));
			replaced = true;
		} else
			result.push(value);
	if (!replaced)
		result.push(copyObject(replacement));
	return result;
}

/** Copy one placement command payload so later caller mutation cannot enter the draft. */
private function copyObject(value:ScenarioObject):ScenarioObject
	return {id: value.id, tags: value.tags.copy(), placement: copyPlacement(value.placement)};

/** Deep-copy every closed placement role while preserving its semantic payload. */
private function copyPlacement(value:ObjectPlacement):ObjectPlacement {
	return switch value {
		case PlayerSpawn(transform): PlayerSpawn(copyTransform(transform));
		case Checkpoint(transform): Checkpoint(copyTransform(transform));
		case Item(itemType, quantity, transform): Item(itemType, quantity, copyTransform(transform));
		case Entity(entityType, transform): Entity(entityType, copyTransform(transform));
		case Npc(npcType, dialogue, transform): Npc(npcType, dialogue, copyTransform(transform));
		case Prefab(prefabType, transform): Prefab(prefabType, copyTransform(transform));
		case TriggerZone(bounds): TriggerZone({origin: copyPoint(bounds.origin), size: copySize(bounds.size)});
		case StatefulObject(objectType, initialState, transform): StatefulObject(objectType, initialState, copyTransform(transform));
	};
}

/** Copy one authored transform record at the editor ownership boundary. */
private inline function copyTransform(value:ScenarioTransform):ScenarioTransform
	return {
		xMilli: value.xMilli,
		yMilli: value.yMilli,
		zMilli: value.zMilli,
		yawDegrees: value.yawDegrees
	};

/** Copy one voxel coordinate record at the editor ownership boundary. */
private inline function copyPoint(value:VoxelPoint):VoxelPoint
	return {x: value.x, y: value.y, z: value.z};

/** Copy one voxel extent record at the editor ownership boundary. */
private inline function copySize(value:VoxelSize):VoxelSize
	return {width: value.width, height: value.height, depth: value.depth};

private function putFluid(values:Array<ScenarioFluid>, replacement:ScenarioFluid):Array<ScenarioFluid> {
	final result = [for (value in values) if (!same(value.id, replacement.id)) value];
	result.push(replacement);
	return result;
}

private function removeFluid(values:Array<ScenarioFluid>, id:ScenarioId):Array<ScenarioFluid>
	return [for (value in values) if (!same(value.id, id)) value];

private function removeObject(values:Array<ScenarioObject>, id:ScenarioId):Array<ScenarioObject>
	return [for (value in values) if (!same(value.id, id)) value];

private function putDialogue(values:Array<ScenarioDialogue>, replacement:ScenarioDialogue):Array<ScenarioDialogue> {
	final result = [for (value in values) if (!same(value.id, replacement.id)) value];
	result.push({id: replacement.id, lines: replacement.lines.copy()});
	return result;
}

private function removeDialogue(values:Array<ScenarioDialogue>, id:ScenarioId):Array<ScenarioDialogue>
	return [for (value in values) if (!same(value.id, id)) value];

private function putObjective(values:Array<ScenarioObjective>, replacement:ScenarioObjective):Array<ScenarioObjective> {
	final result = [for (value in values) if (!same(value.id, replacement.id)) value];
	result.push(replacement);
	return result;
}

private function removeObjective(values:Array<ScenarioObjective>, id:ScenarioId):Array<ScenarioObjective>
	return [for (value in values) if (!same(value.id, id)) value];

/**
	Replace one rule at its place, or add a new one at the end.

	The editor shows the rules of a thing in this order. A rule that moves after an
	edit would put another rule under the mouse. Talks, goals, water, and texts may
	still move to the end, because no screen shows them in the order of the draft.
**/
private function putRule(values:Array<FlowRule>, replacement:FlowRule):Array<FlowRule> {
	final result:Array<FlowRule> = [];
	var replaced = false;
	for (value in values)
		if (same(value.id, replacement.id)) {
			if (!replaced)
				result.push(copyFlowRule(replacement));
			replaced = true;
		} else
			result.push(value);
	if (!replaced)
		result.push(copyFlowRule(replacement));
	return result;
}

/** Insert or replace one copy-owned variable without changing registry order. */
private function putFlowVariable(values:Array<FlowVariable>, replacement:FlowVariable):Array<FlowVariable> {
	final result = [
		for (value in values)
			if (!same(value.id, replacement.id)) copyFlowVariable(value)
	];
	result.push(copyFlowVariable(replacement));
	return result;
}

/** Remove one variable; session validation refuses any surviving typed reference. */
private function removeFlowVariable(values:Array<FlowVariable>, id:ScenarioId):Array<FlowVariable>
	return [for (value in values) if (!same(value.id, id)) copyFlowVariable(value)];

/** Insert or replace one copy-owned sequence without retaining caller arrays. */
private function putFlowSequence(values:Array<FlowSequence>, replacement:FlowSequence):Array<FlowSequence> {
	final result = [
		for (value in values)
			if (!same(value.id, replacement.id)) copyFlowSequence(value)
	];
	result.push(copyFlowSequence(replacement));
	return result;
}

/** Remove one sequence; session validation refuses calls, schedules, or local scopes that still name it. */
private function removeFlowSequence(values:Array<FlowSequence>, id:ScenarioId):Array<FlowSequence>
	return [for (value in values) if (!same(value.id, id)) copyFlowSequence(value)];

private function removeRule(values:Array<FlowRule>, id:ScenarioId):Array<FlowRule>
	return [for (value in values) if (!same(value.id, id)) value];

private function putLocale(source:ScenarioMessages, replacement:ScenarioLocaleCatalog):ScenarioMessages {
	return switch source {
		case NoMessageCatalog:
			EmbeddedMessageCatalog({defaultLocale: replacement.id, locales: [copyLocale(replacement)]});
		case EmbeddedMessageCatalog(catalog):
			final locales = [
				for (value in catalog.locales)
					if (!sameLocale(value.id, replacement.id)) copyLocale(value)
			];
			locales.push(copyLocale(replacement));
			EmbeddedMessageCatalog({defaultLocale: catalog.defaultLocale, locales: locales});
	};
}

private function putMessageValue(values:Array<ScenarioMessage>, replacement:ScenarioMessage):Array<ScenarioMessage> {
	final result = [
		for (value in values)
			if (!sameMessage(value.id, replacement.id)) copyMessage(value)
	];
	result.push(copyMessage(replacement));
	return result;
}

private function findLocale(values:Array<ScenarioLocaleCatalog>, id:LocaleId):Null<ScenarioLocaleCatalog> {
	for (value in values)
		if (sameLocale(value.id, id))
			return value;
	return null;
}

private inline function hasLocale(values:Array<ScenarioLocaleCatalog>, id:LocaleId):Bool
	return findLocale(values, id) != null;

private function hasMessage(values:Array<ScenarioMessage>, id:MessageId):Bool {
	for (value in values)
		if (sameMessage(value.id, id))
			return true;
	return false;
}

private function copyLocales(values:Array<ScenarioLocaleCatalog>):Array<ScenarioLocaleCatalog>
	return [for (value in values) copyLocale(value)];

private function copyLocale(value:ScenarioLocaleCatalog):ScenarioLocaleCatalog
	return {id: value.id, messages: [for (message in value.messages) copyMessage(message)]};

private inline function copyMessage(value:ScenarioMessage):ScenarioMessage
	return {id: value.id, text: value.text};

private inline function sameLocale(left:LocaleId, right:LocaleId):Bool
	return left.text() == right.text();

private inline function sameMessage(left:MessageId, right:MessageId):Bool
	return left.text() == right.text();

private inline function same(left:ScenarioId, right:ScenarioId):Bool
	return left.text() == right.text();

private function withWorld(scenario:Scenario, world:caxecraft.scenario.ScenarioWorld):Scenario
	return copy(scenario, scenario.messages, scenario.title, world, scenario.objects, scenario.story.dialogues, scenario.story.objectives, scenario.flow.rules);

private function withFluids(scenario:Scenario, fluids:Array<ScenarioFluid>):Scenario
	return withWorld(scenario, {
		size: scenario.world.size,
		palette: scenario.world.palette.copy(),
		chunks: scenario.world.chunks.copy(),
		fluids: fluids
	});

private function withObjects(scenario:Scenario, objects:Array<ScenarioObject>):Scenario
	return copy(scenario, scenario.messages, scenario.title, scenario.world, objects, scenario.story.dialogues, scenario.story.objectives, scenario.flow.rules);

private function withDialogues(scenario:Scenario, dialogues:Array<ScenarioDialogue>):Scenario
	return copy(scenario, scenario.messages, scenario.title, scenario.world, scenario.objects, dialogues, scenario.story.objectives, scenario.flow.rules);

private function withObjectives(scenario:Scenario, objectives:Array<ScenarioObjective>):Scenario
	return copy(scenario, scenario.messages, scenario.title, scenario.world, scenario.objects, scenario.story.dialogues, objectives, scenario.flow.rules);

private function withRules(scenario:Scenario, rules:Array<FlowRule>):Scenario
	return copy(scenario, scenario.messages, scenario.title, scenario.world, scenario.objects, scenario.story.dialogues, scenario.story.objectives, rules);

/** Replace reusable flow definitions while retaining rules and all document data. */
private function withFlowDefinitions(scenario:Scenario, variables:Array<FlowVariable>, sequences:Array<FlowSequence>):Scenario
	return withFlow(scenario, variables, sequences, scenario.flow.rules);

/** Replace complete typed Flow arrays after one atomic cross-reference edit. */
private function withFlow(scenario:Scenario, variables:Array<FlowVariable>, sequences:Array<FlowSequence>, rules:Array<FlowRule>):Scenario
	return {
		formatVersion: scenario.formatVersion,
		requiredFeatures: scenario.requiredFeatures.copy(),
		optionalFeatures: scenario.optionalFeatures.copy(),
		id: scenario.id,
		assetPack: scenario.assetPack,
		messages: scenario.messages,
		title: scenario.title,
		mode: scenario.mode,
		environment: scenario.environment,
		world: scenario.world,
		objects: scenario.objects,
		story: scenario.story,
		flow: {
			variables: [for (variable in variables) copyFlowVariable(variable)],
			sequences: [for (sequence in sequences) copyFlowSequence(sequence)],
			rules: [for (rule in rules) copyFlowRule(rule)]
		},
		extensions: scenario.extensions.copy()
	};

/** True when a speaker with its own portrait, and thus without an object, uses this ID. */
private function hasAbsentSpeaker(scenario:Scenario, id:ScenarioId):Bool {
	for (speakerName in scenario.story.speakerNames)
		if (speakerName.portrait != null && same(speakerName.speaker, id))
			return true;
	return false;
}

/** Copy one scenario with other names of its speakers. */
private function withSpeakerNames(scenario:Scenario, names:Array<ScenarioSpeakerName>):Scenario
	return {
		formatVersion: scenario.formatVersion,
		requiredFeatures: scenario.requiredFeatures,
		optionalFeatures: scenario.optionalFeatures,
		id: scenario.id,
		assetPack: scenario.assetPack,
		messages: scenario.messages,
		title: scenario.title,
		mode: scenario.mode,
		environment: scenario.environment,
		world: scenario.world,
		objects: scenario.objects,
		story: {
			speakerNames: names,
			dialogues: scenario.story.dialogues,
			journal: scenario.story.journal,
			objectives: scenario.story.objectives,
			routes: scenario.story.routes
		},
		flow: scenario.flow,
		extensions: scenario.extensions
	};

private function withMessages(scenario:Scenario, messages:ScenarioMessages):Scenario
	return copy(scenario, messages, scenario.title, scenario.world, scenario.objects, scenario.story.dialogues, scenario.story.objectives, scenario.flow.rules);

private function copy(scenario:Scenario, messages:ScenarioMessages, title:ScenarioText, world:caxecraft.scenario.ScenarioWorld, objects:Array<ScenarioObject>,
		dialogues:Array<ScenarioDialogue>, objectives:Array<ScenarioObjective>, rules:Array<FlowRule>):Scenario {
	return {
		formatVersion: scenario.formatVersion,
		requiredFeatures: scenario.requiredFeatures.copy(),
		optionalFeatures: scenario.optionalFeatures.copy(),
		id: scenario.id,
		assetPack: scenario.assetPack,
		messages: messages,
		title: title,
		mode: scenario.mode,
		environment: scenario.environment,
		world: world,
		objects: objects,
		story: {
			speakerNames: scenario.story.speakerNames.copy(),
			dialogues: dialogues,
			journal: scenario.story.journal.copy(),
			objectives: objectives,
			routes: scenario.story.routes.copy()
		},
		flow: {
			variables: scenario.flow.variables.copy(),
			sequences: scenario.flow.sequences.copy(),
			rules: rules
		},
		extensions: scenario.extensions.copy()
	};
}
