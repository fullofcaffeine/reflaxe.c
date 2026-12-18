#include "hxc/program.h"

void hxc_compiler_constructor_caxecraft_content_RuntimeContentRegistry(struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_self, hxc_string hxc_l_packId, int32_t hxc_l_packVersion, hxc_string hxc_l_logicalPath, hxc_string hxc_l_assetManifestId, hxc_string hxc_l_airBlock, hxc_string hxc_l_defaultAquaticProfileId, struct hxc_array_ref *hxc_l_features, struct hxc_array_ref *hxc_l_blocks, struct hxc_array_ref *hxc_l_fluids, struct hxc_array_ref *hxc_l_aquaticProfiles, struct hxc_array_ref *hxc_l_items, struct hxc_array_ref *hxc_l_npcs, struct hxc_array_ref *hxc_l_enemies, struct hxc_array_ref *hxc_l_drops, struct hxc_array_ref *hxc_l_effects, struct hxc_array_ref *hxc_l_editorObjects, struct hxc_array_ref *hxc_l_statefulObjects, struct hxc_array_ref *hxc_l_states)
{
  const void *volatile hxc_l_gc_roots[14] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  hxc_l_gc_roots[1] = (const void *)hxc_l_features;
  hxc_l_gc_roots[2] = (const void *)hxc_l_blocks;
  hxc_l_gc_roots[3] = (const void *)hxc_l_fluids;
  hxc_l_gc_roots[4] = (const void *)hxc_l_aquaticProfiles;
  hxc_l_gc_roots[5] = (const void *)hxc_l_items;
  hxc_l_gc_roots[6] = (const void *)hxc_l_npcs;
  hxc_l_gc_roots[7] = (const void *)hxc_l_enemies;
  hxc_l_gc_roots[8] = (const void *)hxc_l_drops;
  hxc_l_gc_roots[9] = (const void *)hxc_l_effects;
  hxc_l_gc_roots[10] = (const void *)hxc_l_editorObjects;
  hxc_l_gc_roots[11] = (const void *)hxc_l_statefulObjects;
  hxc_l_gc_roots[12] = (const void *)hxc_l_states;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 14, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_TField_packIdValue_managed_String_initializer_owner_n19 = hxc_l_packId;
  if (hxc_string_retain(hxc_l_tmp_TField_packIdValue_managed_String_initializer_owner_n19) != HXC_STATUS_OK)
  {
    abort();
  }
  (*hxc_l_self).hxc_packIdValue = hxc_l_tmp_TField_packIdValue_managed_String_initializer_owner_n19;
  (*hxc_l_self).hxc_packVersionValue = hxc_l_packVersion;
  hxc_string hxc_l_tmp_TField_logicalPathValue_managed_String_initializer_owner_n20 = hxc_l_logicalPath;
  if (hxc_string_retain(hxc_l_tmp_TField_logicalPathValue_managed_String_initializer_owner_n20) != HXC_STATUS_OK)
  {
    abort();
  }
  (*hxc_l_self).hxc_logicalPathValue = hxc_l_tmp_TField_logicalPathValue_managed_String_initializer_owner_n20;
  hxc_string hxc_l_tmp_TField_assetManifestIdValue_managed_String_initializer_owner_n21 = hxc_l_assetManifestId;
  if (hxc_string_retain(hxc_l_tmp_TField_assetManifestIdValue_managed_String_initializer_owner_n21) != HXC_STATUS_OK)
  {
    abort();
  }
  (*hxc_l_self).hxc_assetManifestIdValue = hxc_l_tmp_TField_assetManifestIdValue_managed_String_initializer_owner_n21;
  hxc_string hxc_l_tmp_TField_airBlock_managed_String_initializer_owner_n22 = hxc_l_airBlock;
  if (hxc_string_retain(hxc_l_tmp_TField_airBlock_managed_String_initializer_owner_n22) != HXC_STATUS_OK)
  {
    abort();
  }
  (*hxc_l_self).hxc_airBlock = hxc_l_tmp_TField_airBlock_managed_String_initializer_owner_n22;
  hxc_string hxc_l_tmp_TField_defaultAquaticProfileId_managed_String_initializer_owner_n23 = hxc_l_defaultAquaticProfileId;
  if (hxc_string_retain(hxc_l_tmp_TField_defaultAquaticProfileId_managed_String_initializer_owner_n23) != HXC_STATUS_OK)
  {
    abort();
  }
  (*hxc_l_self).hxc_defaultAquaticProfileId = hxc_l_tmp_TField_defaultAquaticProfileId_managed_String_initializer_owner_n23;
  (*hxc_l_self).hxc_features = hxc_l_features;
  (*hxc_l_self).hxc_blocks = hxc_l_blocks;
  (*hxc_l_self).hxc_fluids = hxc_l_fluids;
  (*hxc_l_self).hxc_aquaticProfiles = hxc_l_aquaticProfiles;
  (*hxc_l_self).hxc_items = hxc_l_items;
  (*hxc_l_self).hxc_npcs = hxc_l_npcs;
  (*hxc_l_self).hxc_enemies = hxc_l_enemies;
  (*hxc_l_self).hxc_drops = hxc_l_drops;
  (*hxc_l_self).hxc_effects = hxc_l_effects;
  struct hxc_array_ref *hxc_l_tmp_array_copy_result_n5 = NULL;
  if (hxc_gc_allocate(&hxc_program_gc, &hxc_array_edc6d5df_descriptor, (void **)&hxc_l_tmp_array_copy_result_n5) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_array_ref_copy_in_place(hxc_l_editorObjects, hxc_l_tmp_array_copy_result_n5) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_gc_roots[13] = (const void *)hxc_l_tmp_array_copy_result_n5;
  (*hxc_l_self).hxc_editorObjects = hxc_l_tmp_array_copy_result_n5;
  (*hxc_l_self).hxc_statefulObjects = hxc_l_statefulObjects;
  (*hxc_l_self).hxc_states = hxc_l_states;
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return;
}

void hxc_compiler_constructor_caxecraft_content_RuntimePresentation(struct hxc_caxecraft_content_RuntimePresentation *hxc_l_self, hxc_string hxc_l_asset, hxc_string hxc_l_cell, int32_t hxc_l_cellIndex, struct hxc_caxecraft_content_RuntimeModelPresentation hxc_l_model)
{
  const void *volatile hxc_l_gc_roots[3] = { NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  hxc_l_gc_roots[1] = hxc_l_model.hxc_tag == hxc_caxecraft_content_RuntimeModelPresentation_RuntimeVoxelAnimation ? (const void *)hxc_l_model.hxc_payload.hxc_RuntimeVoxelAnimation.hxc_clip : NULL;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 3, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_TField_asset_managed_String_initializer_owner_n5 = hxc_l_asset;
  if (hxc_string_retain(hxc_l_tmp_TField_asset_managed_String_initializer_owner_n5) != HXC_STATUS_OK)
  {
    abort();
  }
  (*hxc_l_self).hxc_asset = hxc_l_tmp_TField_asset_managed_String_initializer_owner_n5;
  hxc_string hxc_l_tmp_TField_cell_managed_String_initializer_owner_n6 = hxc_l_cell;
  if (hxc_string_retain(hxc_l_tmp_TField_cell_managed_String_initializer_owner_n6) != HXC_STATUS_OK)
  {
    abort();
  }
  (*hxc_l_self).hxc_cell = hxc_l_tmp_TField_cell_managed_String_initializer_owner_n6;
  (*hxc_l_self).hxc_cellIndex = hxc_l_cellIndex;
  struct hxc_caxecraft_content_RuntimeModelPresentation hxc_l_tmp_TField_model_managed_field_initializer_owner_n7 = hxc_l_model;
  if (hxc_enum_ae8fe099_retain(&hxc_l_tmp_TField_model_managed_field_initializer_owner_n7) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_gc_roots[2] = hxc_l_tmp_TField_model_managed_field_initializer_owner_n7.hxc_tag == hxc_caxecraft_content_RuntimeModelPresentation_RuntimeVoxelAnimation ? (const void *)hxc_l_tmp_TField_model_managed_field_initializer_owner_n7.hxc_payload.hxc_RuntimeVoxelAnimation.hxc_clip : NULL;
  (*hxc_l_self).hxc_model = hxc_l_tmp_TField_model_managed_field_initializer_owner_n7;
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return;
}

void hxc_compiler_constructor_caxecraft_content_RuntimeVoxelClip(struct hxc_caxecraft_content_RuntimeVoxelClip *hxc_l_self, struct hxc_array_ref *hxc_l_framePaths, struct hxc_array_ref *hxc_l_frameDurations, int32_t hxc_l_cellsPerAxis)
{
  const void *volatile hxc_l_gc_roots[1] = { NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 1, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  struct hxc_array_ref *hxc_l_tmp_array_copy_result_n0 = NULL;
  if (hxc_array_ref_copy(hxc_l_framePaths, &hxc_l_tmp_array_copy_result_n0) != HXC_STATUS_OK)
  {
    abort();
  }
  (*hxc_l_self).hxc_paths = hxc_l_tmp_array_copy_result_n0;
  struct hxc_array_ref *hxc_l_tmp_array_copy_result_n1 = NULL;
  if (hxc_array_ref_copy(hxc_l_frameDurations, &hxc_l_tmp_array_copy_result_n1) != HXC_STATUS_OK)
  {
    abort();
  }
  (*hxc_l_self).hxc_durations = hxc_l_tmp_array_copy_result_n1;
  (*hxc_l_self).hxc_resolution = hxc_l_cellsPerAxis;
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return;
}

void hxc_compiler_constructor_caxecraft_content_RuntimeContentPack_RuntimeAquaticDefinition(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeAquaticDefinition *hxc_l_self, hxc_string hxc_l_id, int32_t hxc_l_line, int32_t hxc_l_column, int32_t hxc_l_maximumBreathTicks, int32_t hxc_l_breathRecoveryPerTick, int32_t hxc_l_horizontalControlMilli, int32_t hxc_l_ascentAccelerationMilli, int32_t hxc_l_descentAccelerationMilli, int32_t hxc_l_buoyancyAccelerationMilli, int32_t hxc_l_dragPerTickMilli, int32_t hxc_l_drowningIntervalTicks, bool hxc_l_underwaterMining, bool hxc_l_coldProtection)
{
  const void *volatile hxc_l_gc_roots[2] = { NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 2, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_gc_roots[1] = (const void *)&hxc_l_self->hxc_base;
  hxc_compiler_constructor_caxecraft_content_RuntimeContentPack_RuntimeLocatedId(&hxc_l_self->hxc_base, hxc_l_id, hxc_l_line, hxc_l_column);
  (*hxc_l_self).hxc_maximumBreathTicks = hxc_l_maximumBreathTicks;
  (*hxc_l_self).hxc_breathRecoveryPerTick = hxc_l_breathRecoveryPerTick;
  (*hxc_l_self).hxc_horizontalControlMilli = hxc_l_horizontalControlMilli;
  (*hxc_l_self).hxc_ascentAccelerationMilli = hxc_l_ascentAccelerationMilli;
  (*hxc_l_self).hxc_descentAccelerationMilli = hxc_l_descentAccelerationMilli;
  (*hxc_l_self).hxc_buoyancyAccelerationMilli = hxc_l_buoyancyAccelerationMilli;
  (*hxc_l_self).hxc_dragPerTickMilli = hxc_l_dragPerTickMilli;
  (*hxc_l_self).hxc_drowningIntervalTicks = hxc_l_drowningIntervalTicks;
  (*hxc_l_self).hxc_underwaterMining = hxc_l_underwaterMining;
  (*hxc_l_self).hxc_coldProtection = hxc_l_coldProtection;
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return;
}

void hxc_compiler_constructor_caxecraft_content_RuntimeContentPack_RuntimeBlockDefinition(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeBlockDefinition *hxc_l_self, hxc_string hxc_l_id, int32_t hxc_l_line, int32_t hxc_l_column, int32_t hxc_l_storageCode, bool hxc_l_passable, bool hxc_l_collectable, struct hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference hxc_l_dropItem, hxc_string hxc_l_renderProfile)
{
  const void *volatile hxc_l_gc_roots[3] = { NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  hxc_l_gc_roots[1] = hxc_l_dropItem.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference_RuntimeReferenceReady ? (const void *)hxc_l_dropItem.hxc_payload.hxc_RuntimeReferenceReady.hxc_reference : NULL;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 3, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_gc_roots[2] = (const void *)&hxc_l_self->hxc_base;
  hxc_compiler_constructor_caxecraft_content_RuntimeContentPack_RuntimeLocatedId(&hxc_l_self->hxc_base, hxc_l_id, hxc_l_line, hxc_l_column);
  (*hxc_l_self).hxc_storageCode = hxc_l_storageCode;
  (*hxc_l_self).hxc_passable = hxc_l_passable;
  (*hxc_l_self).hxc_collectable = hxc_l_collectable;
  (*hxc_l_self).hxc_dropItem = hxc_l_dropItem;
  hxc_string hxc_l_tmp_TField_renderProfile_managed_String_initializer_owner_n9 = hxc_l_renderProfile;
  if (hxc_string_retain(hxc_l_tmp_TField_renderProfile_managed_String_initializer_owner_n9) != HXC_STATUS_OK)
  {
    abort();
  }
  (*hxc_l_self).hxc_renderProfile = hxc_l_tmp_TField_renderProfile_managed_String_initializer_owner_n9;
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return;
}

void hxc_compiler_constructor_caxecraft_content_RuntimeContentPack_RuntimeDropDefinition(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeDropDefinition *hxc_l_self, hxc_string hxc_l_id, int32_t hxc_l_line, int32_t hxc_l_column, struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_item, int32_t hxc_l_quantity, int32_t hxc_l_pickupRadiusMilli, struct hxc_caxecraft_content_RuntimePresentation *hxc_l_presentation)
{
  const void *volatile hxc_l_gc_roots[4] = { NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  hxc_l_gc_roots[1] = (const void *)hxc_l_item;
  hxc_l_gc_roots[2] = (const void *)hxc_l_presentation;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 4, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_gc_roots[3] = (const void *)&hxc_l_self->hxc_base;
  hxc_compiler_constructor_caxecraft_content_RuntimeContentPack_RuntimeLocatedId(&hxc_l_self->hxc_base, hxc_l_id, hxc_l_line, hxc_l_column);
  (*hxc_l_self).hxc_item = hxc_l_item;
  (*hxc_l_self).hxc_quantity = hxc_l_quantity;
  (*hxc_l_self).hxc_pickupRadiusMilli = hxc_l_pickupRadiusMilli;
  (*hxc_l_self).hxc_presentation = hxc_l_presentation;
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return;
}

void hxc_compiler_constructor_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectDefinition(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectDefinition *hxc_l_self, hxc_string hxc_l_id, int32_t hxc_l_line, int32_t hxc_l_column, hxc_string hxc_l_labelEn, hxc_string hxc_l_labelEsMx, struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind hxc_l_recipe)
{
  const void *volatile hxc_l_gc_roots[10] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  hxc_l_gc_roots[1] = hxc_l_recipe.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeStatefulEditorObject ? (const void *)hxc_l_recipe.hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_objectType : NULL;
  hxc_l_gc_roots[2] = hxc_l_recipe.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeStatefulEditorObject ? (const void *)hxc_l_recipe.hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_initialState : NULL;
  hxc_l_gc_roots[3] = hxc_l_recipe.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_recipe.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_source.hxc_activeState : NULL;
  hxc_l_gc_roots[4] = hxc_l_recipe.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_recipe.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_source.hxc_initialState : NULL;
  hxc_l_gc_roots[5] = hxc_l_recipe.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_recipe.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_source.hxc_objectType : NULL;
  hxc_l_gc_roots[6] = hxc_l_recipe.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_recipe.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_target.hxc_activeState : NULL;
  hxc_l_gc_roots[7] = hxc_l_recipe.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_recipe.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_target.hxc_initialState : NULL;
  hxc_l_gc_roots[8] = hxc_l_recipe.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_recipe.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_target.hxc_objectType : NULL;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 10, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_gc_roots[9] = (const void *)&hxc_l_self->hxc_base;
  hxc_compiler_constructor_caxecraft_content_RuntimeContentPack_RuntimeLocatedId(&hxc_l_self->hxc_base, hxc_l_id, hxc_l_line, hxc_l_column);
  hxc_string hxc_l_tmp_TField_labelEn_managed_String_initializer_owner_n7 = hxc_l_labelEn;
  if (hxc_string_retain(hxc_l_tmp_TField_labelEn_managed_String_initializer_owner_n7) != HXC_STATUS_OK)
  {
    abort();
  }
  (*hxc_l_self).hxc_labelEn = hxc_l_tmp_TField_labelEn_managed_String_initializer_owner_n7;
  hxc_string hxc_l_tmp_TField_labelEsMx_managed_String_initializer_owner_n8 = hxc_l_labelEsMx;
  if (hxc_string_retain(hxc_l_tmp_TField_labelEsMx_managed_String_initializer_owner_n8) != HXC_STATUS_OK)
  {
    abort();
  }
  (*hxc_l_self).hxc_labelEsMx = hxc_l_tmp_TField_labelEsMx_managed_String_initializer_owner_n8;
  (*hxc_l_self).hxc_recipe = hxc_l_recipe;
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return;
}

void hxc_compiler_constructor_caxecraft_content_RuntimeContentPack_RuntimeEffectDefinition(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEffectDefinition *hxc_l_self, hxc_string hxc_l_id, int32_t hxc_l_line, int32_t hxc_l_column)
{
  const void *volatile hxc_l_gc_roots[2] = { NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 2, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_gc_roots[1] = (const void *)&hxc_l_self->hxc_base;
  hxc_compiler_constructor_caxecraft_content_RuntimeContentPack_RuntimeLocatedId(&hxc_l_self->hxc_base, hxc_l_id, hxc_l_line, hxc_l_column);
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return;
}

void hxc_compiler_constructor_caxecraft_content_RuntimeContentPack_RuntimeEnemyDefinition(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEnemyDefinition *hxc_l_self, hxc_string hxc_l_id, int32_t hxc_l_line, int32_t hxc_l_column, hxc_string hxc_l_behaviorProfile, int32_t hxc_l_maximumHealth, int32_t hxc_l_noticeRadiusMilli, int32_t hxc_l_strikeRadiusMilli, int32_t hxc_l_attackRadiusMilli, int32_t hxc_l_windupTicks, int32_t hxc_l_recoveryTicks, int32_t hxc_l_stepMilli, struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_drop, struct hxc_caxecraft_content_RuntimePresentation *hxc_l_presentation)
{
  const void *volatile hxc_l_gc_roots[4] = { NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  hxc_l_gc_roots[1] = (const void *)hxc_l_drop;
  hxc_l_gc_roots[2] = (const void *)hxc_l_presentation;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 4, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_gc_roots[3] = (const void *)&hxc_l_self->hxc_base;
  hxc_compiler_constructor_caxecraft_content_RuntimeContentPack_RuntimeLocatedId(&hxc_l_self->hxc_base, hxc_l_id, hxc_l_line, hxc_l_column);
  hxc_string hxc_l_tmp_TField_behaviorProfile_managed_String_initializer_owner_n14 = hxc_l_behaviorProfile;
  if (hxc_string_retain(hxc_l_tmp_TField_behaviorProfile_managed_String_initializer_owner_n14) != HXC_STATUS_OK)
  {
    abort();
  }
  (*hxc_l_self).hxc_behaviorProfile = hxc_l_tmp_TField_behaviorProfile_managed_String_initializer_owner_n14;
  (*hxc_l_self).hxc_maximumHealth = hxc_l_maximumHealth;
  (*hxc_l_self).hxc_noticeRadiusMilli = hxc_l_noticeRadiusMilli;
  (*hxc_l_self).hxc_strikeRadiusMilli = hxc_l_strikeRadiusMilli;
  (*hxc_l_self).hxc_attackRadiusMilli = hxc_l_attackRadiusMilli;
  (*hxc_l_self).hxc_windupTicks = hxc_l_windupTicks;
  (*hxc_l_self).hxc_recoveryTicks = hxc_l_recoveryTicks;
  (*hxc_l_self).hxc_stepMilli = hxc_l_stepMilli;
  (*hxc_l_self).hxc_drop = hxc_l_drop;
  (*hxc_l_self).hxc_presentation = hxc_l_presentation;
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return;
}

void hxc_compiler_constructor_caxecraft_content_RuntimeContentPack_RuntimeFluidDefinition(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeFluidDefinition *hxc_l_self, hxc_string hxc_l_id, int32_t hxc_l_line, int32_t hxc_l_column, struct hxc_caxecraft_content_RuntimePresentation *hxc_l_presentation)
{
  const void *volatile hxc_l_gc_roots[3] = { NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  hxc_l_gc_roots[1] = (const void *)hxc_l_presentation;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 3, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_gc_roots[2] = (const void *)&hxc_l_self->hxc_base;
  hxc_compiler_constructor_caxecraft_content_RuntimeContentPack_RuntimeLocatedId(&hxc_l_self->hxc_base, hxc_l_id, hxc_l_line, hxc_l_column);
  (*hxc_l_self).hxc_presentation = hxc_l_presentation;
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return;
}

void hxc_compiler_constructor_caxecraft_content_RuntimeContentPack_RuntimeItemDefinition(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeItemDefinition *hxc_l_self, hxc_string hxc_l_id, int32_t hxc_l_line, int32_t hxc_l_column, int32_t hxc_l_maximumStack, enum hxc_caxecraft_content_RuntimeItemUseProfile hxc_l_useProfile, struct hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference hxc_l_placementBlock, struct hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference hxc_l_aquaticProfile, struct hxc_caxecraft_content_RuntimePresentation *hxc_l_presentation)
{
  const void *volatile hxc_l_gc_roots[5] = { NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  hxc_l_gc_roots[1] = hxc_l_placementBlock.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference_RuntimeReferenceReady ? (const void *)hxc_l_placementBlock.hxc_payload.hxc_RuntimeReferenceReady.hxc_reference : NULL;
  hxc_l_gc_roots[2] = hxc_l_aquaticProfile.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference_RuntimeReferenceReady ? (const void *)hxc_l_aquaticProfile.hxc_payload.hxc_RuntimeReferenceReady.hxc_reference : NULL;
  hxc_l_gc_roots[3] = (const void *)hxc_l_presentation;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 5, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_gc_roots[4] = (const void *)&hxc_l_self->hxc_base;
  hxc_compiler_constructor_caxecraft_content_RuntimeContentPack_RuntimeLocatedId(&hxc_l_self->hxc_base, hxc_l_id, hxc_l_line, hxc_l_column);
  (*hxc_l_self).hxc_maximumStack = hxc_l_maximumStack;
  (*hxc_l_self).hxc_useProfile = hxc_l_useProfile;
  (*hxc_l_self).hxc_placementBlock = hxc_l_placementBlock;
  (*hxc_l_self).hxc_aquaticProfile = hxc_l_aquaticProfile;
  (*hxc_l_self).hxc_presentation = hxc_l_presentation;
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return;
}

void hxc_compiler_constructor_caxecraft_content_RuntimeContentPack_RuntimeKindId(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeKindId *hxc_l_self, hxc_string hxc_l_id, hxc_string hxc_l_kind)
{
  const void *volatile hxc_l_gc_roots[1] = { NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 1, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_TField_id_managed_String_initializer_owner_n3 = hxc_l_id;
  if (hxc_string_retain(hxc_l_tmp_TField_id_managed_String_initializer_owner_n3) != HXC_STATUS_OK)
  {
    abort();
  }
  (*hxc_l_self).hxc_id = hxc_l_tmp_TField_id_managed_String_initializer_owner_n3;
  hxc_string hxc_l_tmp_TField_kind_managed_String_initializer_owner_n4 = hxc_l_kind;
  if (hxc_string_retain(hxc_l_tmp_TField_kind_managed_String_initializer_owner_n4) != HXC_STATUS_OK)
  {
    abort();
  }
  (*hxc_l_self).hxc_kind = hxc_l_tmp_TField_kind_managed_String_initializer_owner_n4;
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return;
}

void hxc_compiler_constructor_caxecraft_content_RuntimeContentPack_RuntimeLocatedId(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeLocatedId *hxc_l_self, hxc_string hxc_l_id, int32_t hxc_l_line, int32_t hxc_l_column)
{
  const void *volatile hxc_l_gc_roots[1] = { NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 1, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_TField_id_managed_String_initializer_owner_n4 = hxc_l_id;
  if (hxc_string_retain(hxc_l_tmp_TField_id_managed_String_initializer_owner_n4) != HXC_STATUS_OK)
  {
    abort();
  }
  (*hxc_l_self).hxc_id = hxc_l_tmp_TField_id_managed_String_initializer_owner_n4;
  (*hxc_l_self).hxc_line = hxc_l_line;
  (*hxc_l_self).hxc_column = hxc_l_column;
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return;
}

void hxc_compiler_constructor_caxecraft_content_RuntimeContentPack_RuntimeNpcDefinition(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeNpcDefinition *hxc_l_self, hxc_string hxc_l_id, int32_t hxc_l_line, int32_t hxc_l_column, int32_t hxc_l_maximumHealth, int32_t hxc_l_interactionRadiusMilli, struct hxc_caxecraft_content_RuntimePresentation *hxc_l_presentation)
{
  const void *volatile hxc_l_gc_roots[3] = { NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  hxc_l_gc_roots[1] = (const void *)hxc_l_presentation;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 3, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_gc_roots[2] = (const void *)&hxc_l_self->hxc_base;
  hxc_compiler_constructor_caxecraft_content_RuntimeContentPack_RuntimeLocatedId(&hxc_l_self->hxc_base, hxc_l_id, hxc_l_line, hxc_l_column);
  (*hxc_l_self).hxc_maximumHealth = hxc_l_maximumHealth;
  (*hxc_l_self).hxc_interactionRadiusMilli = hxc_l_interactionRadiusMilli;
  (*hxc_l_self).hxc_presentation = hxc_l_presentation;
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return;
}

void hxc_compiler_constructor_caxecraft_content_RuntimeContentPack_RuntimeReference(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_self, hxc_string hxc_l_id, int32_t hxc_l_line, int32_t hxc_l_column)
{
  const void *volatile hxc_l_gc_roots[1] = { NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 1, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_TField_id_managed_String_initializer_owner_n4 = hxc_l_id;
  if (hxc_string_retain(hxc_l_tmp_TField_id_managed_String_initializer_owner_n4) != HXC_STATUS_OK)
  {
    abort();
  }
  (*hxc_l_self).hxc_id = hxc_l_tmp_TField_id_managed_String_initializer_owner_n4;
  (*hxc_l_self).hxc_line = hxc_l_line;
  (*hxc_l_self).hxc_column = hxc_l_column;
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return;
}

void hxc_compiler_constructor_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectDefinition(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectDefinition *hxc_l_self, hxc_string hxc_l_id, int32_t hxc_l_line, int32_t hxc_l_column, int32_t hxc_l_interactionRadiusMilli, int32_t hxc_l_widthMilli, int32_t hxc_l_heightMilli, int32_t hxc_l_depthMilli, struct hxc_array_ref *hxc_l_states)
{
  const void *volatile hxc_l_gc_roots[4] = { NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  hxc_l_gc_roots[1] = (const void *)hxc_l_states;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 4, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_gc_roots[2] = (const void *)&hxc_l_self->hxc_base;
  hxc_compiler_constructor_caxecraft_content_RuntimeContentPack_RuntimeLocatedId(&hxc_l_self->hxc_base, hxc_l_id, hxc_l_line, hxc_l_column);
  (*hxc_l_self).hxc_interactionRadiusMilli = hxc_l_interactionRadiusMilli;
  (*hxc_l_self).hxc_widthMilli = hxc_l_widthMilli;
  (*hxc_l_self).hxc_heightMilli = hxc_l_heightMilli;
  (*hxc_l_self).hxc_depthMilli = hxc_l_depthMilli;
  struct hxc_array_ref *hxc_l_tmp_array_copy_result_n0 = NULL;
  if (hxc_gc_allocate(&hxc_program_gc, &hxc_array_b05b5be3_descriptor, (void **)&hxc_l_tmp_array_copy_result_n0) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_array_ref_copy_in_place(hxc_l_states, hxc_l_tmp_array_copy_result_n0) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_gc_roots[3] = (const void *)hxc_l_tmp_array_copy_result_n0;
  (*hxc_l_self).hxc_states = hxc_l_tmp_array_copy_result_n0;
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return;
}

void hxc_compiler_constructor_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectState(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectState *hxc_l_self, hxc_string hxc_l_id, int32_t hxc_l_line, int32_t hxc_l_column, bool hxc_l_solid, bool hxc_l_visible, struct hxc_caxecraft_content_RuntimePresentation *hxc_l_presentation)
{
  const void *volatile hxc_l_gc_roots[3] = { NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  hxc_l_gc_roots[1] = (const void *)hxc_l_presentation;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 3, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_gc_roots[2] = (const void *)&hxc_l_self->hxc_base;
  hxc_compiler_constructor_caxecraft_content_RuntimeContentPack_RuntimeLocatedId(&hxc_l_self->hxc_base, hxc_l_id, hxc_l_line, hxc_l_column);
  (*hxc_l_self).hxc_solid = hxc_l_solid;
  (*hxc_l_self).hxc_visible = hxc_l_visible;
  (*hxc_l_self).hxc_presentation = hxc_l_presentation;
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return;
}

bool hxc_caxecraft_content_RuntimeContentPack_addKind(struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_reader, struct hxc_array_ref *hxc_l_kinds, struct hxc_caxecraft_content_RuntimeContentPack_RuntimeLocatedId *hxc_l_entry, hxc_string hxc_l_kind)
{
  const void *volatile hxc_l_gc_roots[6] = { NULL, NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_kinds;
  hxc_l_gc_roots[1] = (const void *)hxc_l_entry;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 6, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_enum_payload_0_owner_n7 = { 0 };
  struct hxc_caxecraft_content_RuntimeSchemaErrorKind hxc_l_tmp_instance_call_argument_2_owner_n8 = { 0 };
  int32_t hxc_l_g = 0;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n0 = hxc_l_g;
    int32_t hxc_l_tmp_array_length_result_n1;
    if (hxc_array_ref_length(hxc_l_kinds, &hxc_l_tmp_array_length_result_n1) != HXC_STATUS_OK)
    {
      abort();
    }
    if (!(hxc_l_tmp_load_result_n0 < hxc_l_tmp_array_length_result_n1))
    {
      break;
    }
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeKindId *hxc_l_tmp_array_get_result_n3;
    if (hxc_array_ref_get_copy(hxc_l_kinds, (size_t)hxc_l_g, &hxc_l_tmp_array_get_result_n3) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[2] = (const void *)hxc_l_tmp_array_get_result_n3;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeKindId *hxc_l_existing = hxc_l_tmp_array_get_result_n3;
    hxc_l_g = hxc_i32_add_wrapping(hxc_l_g, 1);
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeKindId *hxc_l_tmp_load_result_n5 = hxc_l_existing;
    hxc_l_gc_roots[3] = (const void *)hxc_l_tmp_load_result_n5;
    if (hxc_l_tmp_load_result_n5 == NULL)
    {
      abort();
    }
    hxc_string hxc_l_tmp_class_field_load_result_n6 = (*hxc_l_tmp_load_result_n5).hxc_id;
    if (hxc_l_entry == NULL)
    {
      abort();
    }
    hxc_string hxc_l_tmp_class_field_load_result_n7 = (*hxc_l_entry).hxc_id;
    bool hxc_l_tmp_string_equality_result_n6 = hxc_l_tmp_class_field_load_result_n6.data == NULL || hxc_l_tmp_class_field_load_result_n7.data == NULL ? hxc_l_tmp_class_field_load_result_n6.data == hxc_l_tmp_class_field_load_result_n7.data : hxc_l_tmp_class_field_load_result_n6.byte_length == hxc_l_tmp_class_field_load_result_n7.byte_length && (hxc_l_tmp_class_field_load_result_n6.byte_length == 0 || memcmp(hxc_l_tmp_class_field_load_result_n6.data, hxc_l_tmp_class_field_load_result_n7.data, hxc_l_tmp_class_field_load_result_n6.byte_length) == 0);
    if (hxc_l_tmp_string_equality_result_n6)
    {
      if (hxc_l_reader == NULL)
      {
        abort();
      }
      int32_t hxc_l_tmp_class_field_load_result_n10 = (*hxc_l_entry).hxc_line;
      int32_t hxc_l_tmp_class_field_load_result_n11 = (*hxc_l_entry).hxc_column;
      hxc_string hxc_l_tmp_class_field_load_result_n12 = (*hxc_l_entry).hxc_id;
      hxc_l_tmp_enum_payload_0_owner_n7 = hxc_l_tmp_class_field_load_result_n12;
      if (hxc_string_retain(hxc_l_tmp_enum_payload_0_owner_n7) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_l_tmp_instance_call_argument_2_owner_n8 = (struct hxc_caxecraft_content_RuntimeSchemaErrorKind){ .hxc_tag = hxc_caxecraft_content_RuntimeSchemaErrorKind_SchemaCrossKindId, .hxc_payload.hxc_SchemaCrossKindId.hxc_id = hxc_l_tmp_enum_payload_0_owner_n7 };
      hxc_caxecraft_content_RuntimeSchemaReader_rejectAt(hxc_l_reader, hxc_l_tmp_class_field_load_result_n10, hxc_l_tmp_class_field_load_result_n11, hxc_l_tmp_instance_call_argument_2_owner_n8);
      hxc_enum_7ebbe54d_destroy(&hxc_l_tmp_instance_call_argument_2_owner_n8);
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return false;
    }
  }
  if (hxc_l_entry == NULL)
  {
    abort();
  }
  hxc_string hxc_l_tmp_class_field_load_result_n16 = (*hxc_l_entry).hxc_id;
  struct hxc_caxecraft_content_RuntimeContentPack_RuntimeKindId *hxc_l_tmp_managed_class_result_n17 = NULL;
  if (hxc_gc_allocate(&hxc_program_gc, &hxc_caxecraft_content_RuntimeContentPack_RuntimeKindId_descriptor, (void **)&hxc_l_tmp_managed_class_result_n17) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_gc_roots[4] = (const void *)hxc_l_tmp_managed_class_result_n17;
  hxc_compiler_constructor_caxecraft_content_RuntimeContentPack_RuntimeKindId(hxc_l_tmp_managed_class_result_n17, hxc_l_tmp_class_field_load_result_n16, hxc_l_kind);
  hxc_l_gc_roots[5] = (const void *)hxc_l_tmp_managed_class_result_n17;
  int32_t hxc_l_tmp_array_push_result_n18;
  if (hxc_array_ref_push_copy(hxc_l_kinds, &(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeKindId *){ hxc_l_tmp_managed_class_result_n17 }, &hxc_l_tmp_array_push_result_n18) != HXC_STATUS_OK)
  {
    abort();
  }
  (void)hxc_l_tmp_array_push_result_n18;
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return true;
}

struct hxc_caxecraft_content_RuntimeContentPackResult hxc_caxecraft_content_RuntimeContentPack_decode(struct hxc_bytes_ref *hxc_l_input)
{
  const void *volatile hxc_l_gc_roots[6] = { NULL, NULL, NULL, NULL, NULL, NULL };
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 6, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  struct hxc_caxecraft_content_RuntimeSchemaReader hxc_l_tmp_object_storage_n2 = { 0 };
  struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_tmp_class_object_address_n0 = &hxc_l_tmp_object_storage_n2;
  hxc_compiler_constructor_caxecraft_content_RuntimeSchemaReader(hxc_l_tmp_class_object_address_n0);
  struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_reader = hxc_l_tmp_class_object_address_n0;
  struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_tmp_load_result_n1 = hxc_l_reader;
  if (hxc_l_tmp_load_result_n1 == NULL)
  {
    abort();
  }
  struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n2 = hxc_caxecraft_content_RuntimeSchemaReader_parse(hxc_l_tmp_load_result_n1, hxc_l_input);
  hxc_l_gc_roots[0] = (const void *)hxc_l_tmp_instance_call_result_n2;
  struct hxc_caxecraft_content_ContentJsonNode *hxc_l_root = hxc_l_tmp_instance_call_result_n2;
  hxc_l_gc_roots[1] = (const void *)hxc_l_root;
  hxc_l_gc_roots[2] = (const void *)NULL;
  if (!(hxc_l_root == NULL))
  {
    hxc_l_gc_roots[4] = (const void *)hxc_l_root;
    struct hxc_caxecraft_content_RuntimeContentPackResult hxc_l_tmp_call_result_n7 = hxc_caxecraft_content_RuntimeContentPack_decodeParsed(hxc_l_root);
    hxc_l_gc_roots[5] = hxc_l_tmp_call_result_n7.hxc_tag == hxc_caxecraft_content_RuntimeContentPackResult_RuntimeContentPackReady ? (const void *)hxc_l_tmp_call_result_n7.hxc_payload.hxc_RuntimeContentPackReady.hxc_registry : NULL;
    hxc_optional_a967a598_destroy(&hxc_l_tmp_object_storage_n2.hxc_failure);
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return hxc_l_tmp_call_result_n7;
  }
  struct hxc_caxecraft_content_RuntimeContentPackResult hxc_l_tmp_call_result_n5 = hxc_caxecraft_content_RuntimeContentPack_rejected(hxc_l_reader);
  hxc_l_gc_roots[3] = hxc_l_tmp_call_result_n5.hxc_tag == hxc_caxecraft_content_RuntimeContentPackResult_RuntimeContentPackReady ? (const void *)hxc_l_tmp_call_result_n5.hxc_payload.hxc_RuntimeContentPackReady.hxc_registry : NULL;
  hxc_optional_a967a598_destroy(&hxc_l_tmp_object_storage_n2.hxc_failure);
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return hxc_l_tmp_call_result_n5;
}

struct hxc_caxecraft_content_RuntimeContentPackResult hxc_caxecraft_content_RuntimeContentPack_decodeParsed(struct hxc_caxecraft_content_ContentJsonNode *hxc_l_root)
{
  const void *volatile hxc_l_gc_roots[180] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_root;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 180, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_enum_payload_0_owner_n11 = { 0 };
  struct hxc_caxecraft_content_RuntimeSchemaErrorKind hxc_l_tmp_instance_call_argument_1_owner_n12 = { 0 };
  hxc_string hxc_l_packId = { 0 };
  hxc_string hxc_l_logicalPath = { 0 };
  hxc_string hxc_l_manifestId = { 0 };
  hxc_string hxc_l_air = { 0 };
  hxc_string hxc_l_defaultAquatic = { 0 };
  hxc_string hxc_l_reserved_h9f1dd188cce6 = { 0 };
  hxc_string hxc_l_tmp_enum_payload_0_owner_n56 = { 0 };
  struct hxc_caxecraft_content_RuntimeSchemaErrorKind hxc_l_tmp_instance_call_argument_1_owner_n57 = { 0 };
  hxc_string hxc_l_reserved_h4c644f20c823 = { 0 };
  hxc_string hxc_l_tmp_enum_payload_0_owner_n62 = { 0 };
  struct hxc_caxecraft_content_RuntimeSchemaErrorKind hxc_l_tmp_instance_call_argument_1_owner_n63 = { 0 };
  hxc_string hxc_l_tmp_enum_payload_0_owner_n66 = { 0 };
  struct hxc_caxecraft_content_RuntimeSchemaErrorKind hxc_l_tmp_instance_call_argument_1_owner_n67 = { 0 };
  struct hxc_caxecraft_content_RuntimeSchemaReader hxc_l_tmp_object_storage_n2 = { 0 };
  struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_tmp_class_object_address_n0 = &hxc_l_tmp_object_storage_n2;
  hxc_compiler_constructor_caxecraft_content_RuntimeSchemaReader(hxc_l_tmp_class_object_address_n0);
  struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_reader = hxc_l_tmp_class_object_address_n0;
  struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_tmp_load_result_n1 = hxc_l_reader;
  if (hxc_l_tmp_load_result_n1 == NULL)
  {
    abort();
  }
  struct hxc_array_ref *hxc_l_tmp_array_create_result_n2 = NULL;
  if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(hxc_string), _Alignof(hxc_string), NULL, hxc_array_87af1a2c_element_copy, hxc_array_87af1a2c_element_assign, hxc_array_87af1a2c_element_destroy }, &hxc_l_tmp_array_create_result_n2) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n2->value, &(hxc_string){ (const uint8_t *)"schemaVersion", 13, true, NULL }) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n2->value, &(hxc_string){ (const uint8_t *)"logicalPath", 11, true, NULL }) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n2->value, &(hxc_string){ (const uint8_t *)"packId", 6, true, NULL }) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n2->value, &(hxc_string){ (const uint8_t *)"packVersion", 11, true, NULL }) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n2->value, &(hxc_string){ (const uint8_t *)"assetManifestId", 15, true, NULL }) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n2->value, &(hxc_string){ (const uint8_t *)"assetCells", 10, true, NULL }) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n2->value, &(hxc_string){ (const uint8_t *)"airBlock", 8, true, NULL }) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n2->value, &(hxc_string){ (const uint8_t *)"defaultAquaticProfile", 21, true, NULL }) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n2->value, &(hxc_string){ (const uint8_t *)"features", 8, true, NULL }) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n2->value, &(hxc_string){ (const uint8_t *)"blocks", 6, true, NULL }) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n2->value, &(hxc_string){ (const uint8_t *)"fluids", 6, true, NULL }) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n2->value, &(hxc_string){ (const uint8_t *)"aquaticProfiles", 15, true, NULL }) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n2->value, &(hxc_string){ (const uint8_t *)"items", 5, true, NULL }) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n2->value, &(hxc_string){ (const uint8_t *)"npcs", 4, true, NULL }) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n2->value, &(hxc_string){ (const uint8_t *)"enemies", 7, true, NULL }) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n2->value, &(hxc_string){ (const uint8_t *)"drops", 5, true, NULL }) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n2->value, &(hxc_string){ (const uint8_t *)"effects", 7, true, NULL }) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n2->value, &(hxc_string){ (const uint8_t *)"editorObjects", 13, true, NULL }) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n2->value, &(hxc_string){ (const uint8_t *)"prefabs", 7, true, NULL }) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n2->value, &(hxc_string){ (const uint8_t *)"statefulObjects", 15, true, NULL }) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n2->value, &(hxc_string){ (const uint8_t *)"states", 6, true, NULL }) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n2->value, &(hxc_string){ (const uint8_t *)"signals", 7, true, NULL }) != HXC_STATUS_OK)
  {
    abort();
  }
  struct hxc_array_ref *hxc_l_tmp_instance_call_argument_2_owner_n4 = hxc_l_tmp_array_create_result_n2;
  struct hxc_array_ref *hxc_l_tmp_instance_call_result_n4 = hxc_caxecraft_content_RuntimeSchemaReader_object(hxc_l_tmp_load_result_n1, hxc_l_root, (hxc_string){ (const uint8_t *)"content pack", 12, true, NULL }, hxc_l_tmp_instance_call_argument_2_owner_n4);
  hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_instance_call_result_n4;
  struct hxc_array_ref *hxc_l_fields = hxc_l_tmp_instance_call_result_n4;
  hxc_l_gc_roots[2] = (const void *)hxc_l_fields;
  hxc_l_gc_roots[3] = (const void *)NULL;
  bool hxc_l_tmp_array_reference_equality_result_n5 = hxc_l_fields == NULL;
  if (hxc_l_tmp_array_reference_equality_result_n5)
  {
    struct hxc_caxecraft_content_RuntimeContentPackResult hxc_l_tmp_call_result_n8 = hxc_caxecraft_content_RuntimeContentPack_rejected(hxc_l_reader);
    hxc_l_gc_roots[4] = hxc_l_tmp_call_result_n8.hxc_tag == hxc_caxecraft_content_RuntimeContentPackResult_RuntimeContentPackReady ? (const void *)hxc_l_tmp_call_result_n8.hxc_payload.hxc_RuntimeContentPackReady.hxc_registry : NULL;
    if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n4) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_optional_a967a598_destroy(&hxc_l_tmp_object_storage_n2.hxc_failure);
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return hxc_l_tmp_call_result_n8;
  }
  struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_tmp_load_result_n9 = hxc_l_reader;
  if (hxc_l_tmp_load_result_n9 == NULL)
  {
    abort();
  }
  hxc_l_gc_roots[5] = (const void *)hxc_l_fields;
  struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n11 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_tmp_load_result_n9, hxc_l_fields, (hxc_string){ (const uint8_t *)"schemaVersion", 13, true, NULL });
  hxc_l_gc_roots[6] = (const void *)hxc_l_tmp_instance_call_result_n11;
  struct hxc_caxecraft_content_ContentJsonNode *hxc_l_schemaNode = hxc_l_tmp_instance_call_result_n11;
  struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_tmp_load_result_n12 = hxc_l_reader;
  hxc_l_gc_roots[7] = (const void *)hxc_l_schemaNode;
  struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_instance_call_result_n14 = hxc_caxecraft_content_RuntimeSchemaReader_integer(hxc_l_tmp_load_result_n12, hxc_l_schemaNode, (hxc_string){ (const uint8_t *)"schemaVersion", 13, true, NULL }, 0, 2147483647);
  struct hxc_optional_value_h76f8e80e9d2b hxc_l_schemaVersion = hxc_l_tmp_instance_call_result_n14;
  if (!hxc_l_schemaVersion.hxc_has_value)
  {
    struct hxc_caxecraft_content_RuntimeContentPackResult hxc_l_tmp_call_result_n17 = hxc_caxecraft_content_RuntimeContentPack_rejected(hxc_l_reader);
    hxc_l_gc_roots[8] = hxc_l_tmp_call_result_n17.hxc_tag == hxc_caxecraft_content_RuntimeContentPackResult_RuntimeContentPackReady ? (const void *)hxc_l_tmp_call_result_n17.hxc_payload.hxc_RuntimeContentPackReady.hxc_registry : NULL;
    if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n4) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_optional_a967a598_destroy(&hxc_l_tmp_object_storage_n2.hxc_failure);
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return hxc_l_tmp_call_result_n17;
  }
  struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_optional_scalar_equality_optional_n8 = hxc_l_schemaVersion;
  int32_t hxc_l_tmp_optional_scalar_equality_scalar_n9 = 2;
  bool hxc_l_tmp_optional_scalar_equality_result_n10 = true;
  if (hxc_l_tmp_optional_scalar_equality_optional_n8.hxc_has_value)
  {
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_optional_scalar_compare_optional_load_result_n20 = hxc_l_tmp_optional_scalar_equality_optional_n8;
    int32_t hxc_l_tmp_optional_scalar_compare_scalar_load_result_n21 = hxc_l_tmp_optional_scalar_equality_scalar_n9;
    if (!hxc_l_tmp_optional_scalar_compare_optional_load_result_n20.hxc_has_value)
    {
      abort();
    }
    hxc_l_tmp_optional_scalar_equality_result_n10 = hxc_l_tmp_optional_scalar_compare_optional_load_result_n20.hxc_value != hxc_l_tmp_optional_scalar_compare_scalar_load_result_n21;
  }
  if (hxc_l_tmp_optional_scalar_equality_result_n10)
  {
    struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_tmp_load_result_n23 = hxc_l_reader;
    if (hxc_l_tmp_load_result_n23 == NULL)
    {
      abort();
    }
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_load_result_n24 = hxc_l_schemaNode;
    hxc_l_gc_roots[9] = (const void *)hxc_l_tmp_load_result_n24;
    hxc_l_tmp_enum_payload_0_owner_n11 = (hxc_string){ (const uint8_t *)"schemaVersion", 13, true, NULL };
    if (hxc_string_retain(hxc_l_tmp_enum_payload_0_owner_n11) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_instance_call_argument_1_owner_n12 = (struct hxc_caxecraft_content_RuntimeSchemaErrorKind){ .hxc_tag = hxc_caxecraft_content_RuntimeSchemaErrorKind_SchemaUnsupportedVersion, .hxc_payload.hxc_SchemaUnsupportedVersion.hxc_path = hxc_l_tmp_enum_payload_0_owner_n11, .hxc_payload.hxc_SchemaUnsupportedVersion.hxc_expected = 2 };
    hxc_caxecraft_content_RuntimeSchemaReader_reject(hxc_l_tmp_load_result_n23, hxc_l_tmp_load_result_n24, hxc_l_tmp_instance_call_argument_1_owner_n12);
    struct hxc_caxecraft_content_RuntimeContentPackResult hxc_l_tmp_call_result_n29 = hxc_caxecraft_content_RuntimeContentPack_rejected(hxc_l_reader);
    hxc_l_gc_roots[10] = hxc_l_tmp_call_result_n29.hxc_tag == hxc_caxecraft_content_RuntimeContentPackResult_RuntimeContentPackReady ? (const void *)hxc_l_tmp_call_result_n29.hxc_payload.hxc_RuntimeContentPackReady.hxc_registry : NULL;
    hxc_enum_7ebbe54d_destroy(&hxc_l_tmp_instance_call_argument_1_owner_n12);
    if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n4) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_optional_a967a598_destroy(&hxc_l_tmp_object_storage_n2.hxc_failure);
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return hxc_l_tmp_call_result_n29;
  }
  struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_tmp_load_result_n30 = hxc_l_reader;
  struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_tmp_load_result_n31 = hxc_l_reader;
  if (hxc_l_tmp_load_result_n31 == NULL)
  {
    abort();
  }
  hxc_l_gc_roots[11] = (const void *)hxc_l_fields;
  struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n33 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_tmp_load_result_n31, hxc_l_fields, (hxc_string){ (const uint8_t *)"packId", 6, true, NULL });
  hxc_l_gc_roots[12] = (const void *)hxc_l_tmp_instance_call_result_n33;
  hxc_string hxc_l_tmp_call_result_n34 = hxc_caxecraft_content_RuntimeContentPack_readContentId(hxc_l_tmp_load_result_n30, hxc_l_tmp_instance_call_result_n33, (hxc_string){ (const uint8_t *)"packId", 6, true, NULL });
  hxc_l_packId = hxc_l_tmp_call_result_n34;
  bool hxc_l_tmp_string_null_equality_result_n14 = hxc_l_packId.data == NULL;
  if (hxc_l_tmp_string_null_equality_result_n14)
  {
    struct hxc_caxecraft_content_RuntimeContentPackResult hxc_l_tmp_call_result_n38 = hxc_caxecraft_content_RuntimeContentPack_rejected(hxc_l_reader);
    hxc_l_gc_roots[13] = hxc_l_tmp_call_result_n38.hxc_tag == hxc_caxecraft_content_RuntimeContentPackResult_RuntimeContentPackReady ? (const void *)hxc_l_tmp_call_result_n38.hxc_payload.hxc_RuntimeContentPackReady.hxc_registry : NULL;
    if (hxc_string_release(&hxc_l_packId) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n4) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_optional_a967a598_destroy(&hxc_l_tmp_object_storage_n2.hxc_failure);
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return hxc_l_tmp_call_result_n38;
  }
  struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_tmp_load_result_n39 = hxc_l_reader;
  struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_tmp_load_result_n40 = hxc_l_reader;
  if (hxc_l_tmp_load_result_n40 == NULL)
  {
    abort();
  }
  hxc_l_gc_roots[14] = (const void *)hxc_l_fields;
  struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n42 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_tmp_load_result_n40, hxc_l_fields, (hxc_string){ (const uint8_t *)"logicalPath", 11, true, NULL });
  hxc_l_gc_roots[15] = (const void *)hxc_l_tmp_instance_call_result_n42;
  hxc_string hxc_l_tmp_call_result_n43 = hxc_caxecraft_content_RuntimeContentPack_readLogicalPath(hxc_l_tmp_load_result_n39, hxc_l_tmp_instance_call_result_n42, (hxc_string){ (const uint8_t *)"logicalPath", 11, true, NULL });
  hxc_l_logicalPath = hxc_l_tmp_call_result_n43;
  bool hxc_l_tmp_string_null_equality_result_n16 = hxc_l_logicalPath.data == NULL;
  if (hxc_l_tmp_string_null_equality_result_n16)
  {
    struct hxc_caxecraft_content_RuntimeContentPackResult hxc_l_tmp_call_result_n47 = hxc_caxecraft_content_RuntimeContentPack_rejected(hxc_l_reader);
    hxc_l_gc_roots[16] = hxc_l_tmp_call_result_n47.hxc_tag == hxc_caxecraft_content_RuntimeContentPackResult_RuntimeContentPackReady ? (const void *)hxc_l_tmp_call_result_n47.hxc_payload.hxc_RuntimeContentPackReady.hxc_registry : NULL;
    if (hxc_string_release(&hxc_l_logicalPath) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_packId) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n4) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_optional_a967a598_destroy(&hxc_l_tmp_object_storage_n2.hxc_failure);
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return hxc_l_tmp_call_result_n47;
  }
  struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_tmp_load_result_n48 = hxc_l_reader;
  if (hxc_l_tmp_load_result_n48 == NULL)
  {
    abort();
  }
  struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_tmp_load_result_n49 = hxc_l_reader;
  hxc_l_gc_roots[17] = (const void *)hxc_l_fields;
  struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n51 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_tmp_load_result_n49, hxc_l_fields, (hxc_string){ (const uint8_t *)"packVersion", 11, true, NULL });
  hxc_l_gc_roots[18] = (const void *)hxc_l_tmp_instance_call_result_n51;
  struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_instance_call_result_n52 = hxc_caxecraft_content_RuntimeSchemaReader_integer(hxc_l_tmp_load_result_n48, hxc_l_tmp_instance_call_result_n51, (hxc_string){ (const uint8_t *)"packVersion", 11, true, NULL }, 1, 2147483647);
  struct hxc_optional_value_h76f8e80e9d2b hxc_l_packVersion = hxc_l_tmp_instance_call_result_n52;
  if (!hxc_l_packVersion.hxc_has_value)
  {
    struct hxc_caxecraft_content_RuntimeContentPackResult hxc_l_tmp_call_result_n55 = hxc_caxecraft_content_RuntimeContentPack_rejected(hxc_l_reader);
    hxc_l_gc_roots[19] = hxc_l_tmp_call_result_n55.hxc_tag == hxc_caxecraft_content_RuntimeContentPackResult_RuntimeContentPackReady ? (const void *)hxc_l_tmp_call_result_n55.hxc_payload.hxc_RuntimeContentPackReady.hxc_registry : NULL;
    if (hxc_string_release(&hxc_l_logicalPath) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_packId) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n4) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_optional_a967a598_destroy(&hxc_l_tmp_object_storage_n2.hxc_failure);
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return hxc_l_tmp_call_result_n55;
  }
  struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_tmp_load_result_n56 = hxc_l_reader;
  if (hxc_l_tmp_load_result_n56 == NULL)
  {
    abort();
  }
  hxc_l_gc_roots[20] = (const void *)hxc_l_fields;
  struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n58 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_tmp_load_result_n56, hxc_l_fields, (hxc_string){ (const uint8_t *)"assetManifestId", 15, true, NULL });
  hxc_l_gc_roots[21] = (const void *)hxc_l_tmp_instance_call_result_n58;
  struct hxc_caxecraft_content_ContentJsonNode *hxc_l_manifestNode = hxc_l_tmp_instance_call_result_n58;
  struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_tmp_load_result_n59 = hxc_l_reader;
  hxc_l_gc_roots[22] = (const void *)hxc_l_manifestNode;
  hxc_string hxc_l_tmp_instance_call_result_n61 = hxc_caxecraft_content_RuntimeSchemaReader_string(hxc_l_tmp_load_result_n59, hxc_l_manifestNode, (hxc_string){ (const uint8_t *)"assetManifestId", 15, true, NULL }, 128);
  hxc_l_manifestId = hxc_l_tmp_instance_call_result_n61;
  bool hxc_l_tmp_string_null_equality_result_n20 = hxc_l_manifestId.data == NULL;
  if (hxc_l_tmp_string_null_equality_result_n20)
  {
    struct hxc_caxecraft_content_RuntimeContentPackResult hxc_l_tmp_call_result_n65 = hxc_caxecraft_content_RuntimeContentPack_rejected(hxc_l_reader);
    hxc_l_gc_roots[23] = hxc_l_tmp_call_result_n65.hxc_tag == hxc_caxecraft_content_RuntimeContentPackResult_RuntimeContentPackReady ? (const void *)hxc_l_tmp_call_result_n65.hxc_payload.hxc_RuntimeContentPackReady.hxc_registry : NULL;
    if (hxc_string_release(&hxc_l_manifestId) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_logicalPath) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_packId) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n4) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_optional_a967a598_destroy(&hxc_l_tmp_object_storage_n2.hxc_failure);
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return hxc_l_tmp_call_result_n65;
  }
  struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_tmp_load_result_n66 = hxc_l_reader;
  if (hxc_l_tmp_load_result_n66 == NULL)
  {
    abort();
  }
  hxc_l_gc_roots[24] = (const void *)hxc_l_fields;
  struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n68 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_tmp_load_result_n66, hxc_l_fields, (hxc_string){ (const uint8_t *)"airBlock", 8, true, NULL });
  hxc_l_gc_roots[25] = (const void *)hxc_l_tmp_instance_call_result_n68;
  struct hxc_caxecraft_content_ContentJsonNode *hxc_l_airNode = hxc_l_tmp_instance_call_result_n68;
  struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_tmp_load_result_n69 = hxc_l_reader;
  hxc_l_gc_roots[26] = (const void *)hxc_l_airNode;
  hxc_string hxc_l_tmp_call_result_n71 = hxc_caxecraft_content_RuntimeContentPack_readContentId(hxc_l_tmp_load_result_n69, hxc_l_airNode, (hxc_string){ (const uint8_t *)"airBlock", 8, true, NULL });
  hxc_l_air = hxc_l_tmp_call_result_n71;
  bool hxc_l_tmp_string_null_equality_result_n23 = hxc_l_air.data == NULL;
  if (hxc_l_tmp_string_null_equality_result_n23)
  {
    struct hxc_caxecraft_content_RuntimeContentPackResult hxc_l_tmp_call_result_n75 = hxc_caxecraft_content_RuntimeContentPack_rejected(hxc_l_reader);
    hxc_l_gc_roots[27] = hxc_l_tmp_call_result_n75.hxc_tag == hxc_caxecraft_content_RuntimeContentPackResult_RuntimeContentPackReady ? (const void *)hxc_l_tmp_call_result_n75.hxc_payload.hxc_RuntimeContentPackReady.hxc_registry : NULL;
    if (hxc_string_release(&hxc_l_air) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_manifestId) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_logicalPath) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_packId) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n4) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_optional_a967a598_destroy(&hxc_l_tmp_object_storage_n2.hxc_failure);
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return hxc_l_tmp_call_result_n75;
  }
  struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_tmp_load_result_n76 = hxc_l_reader;
  if (hxc_l_tmp_load_result_n76 == NULL)
  {
    abort();
  }
  hxc_l_gc_roots[28] = (const void *)hxc_l_fields;
  struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n78 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_tmp_load_result_n76, hxc_l_fields, (hxc_string){ (const uint8_t *)"defaultAquaticProfile", 21, true, NULL });
  hxc_l_gc_roots[29] = (const void *)hxc_l_tmp_instance_call_result_n78;
  struct hxc_caxecraft_content_ContentJsonNode *hxc_l_defaultAquaticNode = hxc_l_tmp_instance_call_result_n78;
  struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_tmp_load_result_n79 = hxc_l_reader;
  hxc_l_gc_roots[30] = (const void *)hxc_l_defaultAquaticNode;
  hxc_string hxc_l_tmp_call_result_n81 = hxc_caxecraft_content_RuntimeContentPack_readContentId(hxc_l_tmp_load_result_n79, hxc_l_defaultAquaticNode, (hxc_string){ (const uint8_t *)"defaultAquaticProfile", 21, true, NULL });
  hxc_l_defaultAquatic = hxc_l_tmp_call_result_n81;
  bool hxc_l_tmp_string_null_equality_result_n26 = hxc_l_defaultAquatic.data == NULL;
  if (hxc_l_tmp_string_null_equality_result_n26)
  {
    struct hxc_caxecraft_content_RuntimeContentPackResult hxc_l_tmp_call_result_n85 = hxc_caxecraft_content_RuntimeContentPack_rejected(hxc_l_reader);
    hxc_l_gc_roots[31] = hxc_l_tmp_call_result_n85.hxc_tag == hxc_caxecraft_content_RuntimeContentPackResult_RuntimeContentPackReady ? (const void *)hxc_l_tmp_call_result_n85.hxc_payload.hxc_RuntimeContentPackReady.hxc_registry : NULL;
    if (hxc_string_release(&hxc_l_defaultAquatic) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_air) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_manifestId) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_logicalPath) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_packId) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n4) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_optional_a967a598_destroy(&hxc_l_tmp_object_storage_n2.hxc_failure);
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return hxc_l_tmp_call_result_n85;
  }
  struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_tmp_load_result_n86 = hxc_l_reader;
  struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_tmp_load_result_n87 = hxc_l_reader;
  if (hxc_l_tmp_load_result_n87 == NULL)
  {
    abort();
  }
  hxc_l_gc_roots[32] = (const void *)hxc_l_fields;
  struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n89 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_tmp_load_result_n87, hxc_l_fields, (hxc_string){ (const uint8_t *)"assetCells", 10, true, NULL });
  hxc_l_gc_roots[33] = (const void *)hxc_l_tmp_instance_call_result_n89;
  struct hxc_caxecraft_content_RuntimeAssetInventory *hxc_l_tmp_call_result_n91 = hxc_caxecraft_content_RuntimeContentPack_readAssetInventory(hxc_l_tmp_load_result_n86, hxc_l_tmp_instance_call_result_n89, hxc_l_manifestId);
  hxc_l_gc_roots[34] = (const void *)hxc_l_tmp_call_result_n91;
  struct hxc_caxecraft_content_RuntimeAssetInventory *hxc_l_assets = hxc_l_tmp_call_result_n91;
  hxc_l_gc_roots[35] = (const void *)hxc_l_assets;
  hxc_l_gc_roots[36] = (const void *)NULL;
  if (hxc_l_assets == NULL)
  {
    struct hxc_caxecraft_content_RuntimeContentPackResult hxc_l_tmp_call_result_n94 = hxc_caxecraft_content_RuntimeContentPack_rejected(hxc_l_reader);
    hxc_l_gc_roots[37] = hxc_l_tmp_call_result_n94.hxc_tag == hxc_caxecraft_content_RuntimeContentPackResult_RuntimeContentPackReady ? (const void *)hxc_l_tmp_call_result_n94.hxc_payload.hxc_RuntimeContentPackReady.hxc_registry : NULL;
    if (hxc_string_release(&hxc_l_defaultAquatic) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_air) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_manifestId) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_logicalPath) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_packId) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n4) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_optional_a967a598_destroy(&hxc_l_tmp_object_storage_n2.hxc_failure);
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return hxc_l_tmp_call_result_n94;
  }
  struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_tmp_load_result_n95 = hxc_l_reader;
  struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_tmp_load_result_n96 = hxc_l_reader;
  if (hxc_l_tmp_load_result_n96 == NULL)
  {
    abort();
  }
  hxc_l_gc_roots[38] = (const void *)hxc_l_fields;
  struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n98 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_tmp_load_result_n96, hxc_l_fields, (hxc_string){ (const uint8_t *)"features", 8, true, NULL });
  hxc_l_gc_roots[39] = (const void *)hxc_l_tmp_instance_call_result_n98;
  struct hxc_array_ref *hxc_l_tmp_call_result_n99 = hxc_caxecraft_content_RuntimeContentPack_readIdArray(hxc_l_tmp_load_result_n95, hxc_l_tmp_instance_call_result_n98, (hxc_string){ (const uint8_t *)"features", 8, true, NULL }, 1, 32);
  hxc_l_gc_roots[40] = (const void *)hxc_l_tmp_call_result_n99;
  struct hxc_array_ref *hxc_l_features = hxc_l_tmp_call_result_n99;
  hxc_l_gc_roots[41] = (const void *)hxc_l_features;
  hxc_l_gc_roots[42] = (const void *)NULL;
  bool hxc_l_tmp_array_reference_equality_result_n29 = hxc_l_features == NULL;
  if (hxc_l_tmp_array_reference_equality_result_n29)
  {
    struct hxc_caxecraft_content_RuntimeContentPackResult hxc_l_tmp_call_result_n103 = hxc_caxecraft_content_RuntimeContentPack_rejected(hxc_l_reader);
    hxc_l_gc_roots[43] = hxc_l_tmp_call_result_n103.hxc_tag == hxc_caxecraft_content_RuntimeContentPackResult_RuntimeContentPackReady ? (const void *)hxc_l_tmp_call_result_n103.hxc_payload.hxc_RuntimeContentPackReady.hxc_registry : NULL;
    if (hxc_string_release(&hxc_l_defaultAquatic) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_air) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_manifestId) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_logicalPath) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_packId) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n4) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_optional_a967a598_destroy(&hxc_l_tmp_object_storage_n2.hxc_failure);
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return hxc_l_tmp_call_result_n103;
  }
  struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_tmp_load_result_n104 = hxc_l_reader;
  struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_tmp_load_result_n105 = hxc_l_reader;
  if (hxc_l_tmp_load_result_n105 == NULL)
  {
    abort();
  }
  hxc_l_gc_roots[44] = (const void *)hxc_l_fields;
  struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n107 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_tmp_load_result_n105, hxc_l_fields, (hxc_string){ (const uint8_t *)"blocks", 6, true, NULL });
  hxc_l_gc_roots[45] = (const void *)hxc_l_tmp_instance_call_result_n107;
  struct hxc_array_ref *hxc_l_tmp_call_result_n108 = hxc_caxecraft_content_RuntimeContentPack_readBlocks(hxc_l_tmp_load_result_n104, hxc_l_tmp_instance_call_result_n107);
  hxc_l_gc_roots[46] = (const void *)hxc_l_tmp_call_result_n108;
  struct hxc_array_ref *hxc_l_blocks = hxc_l_tmp_call_result_n108;
  hxc_l_gc_roots[47] = (const void *)hxc_l_blocks;
  hxc_l_gc_roots[48] = (const void *)NULL;
  bool hxc_l_tmp_array_reference_equality_result_n31 = hxc_l_blocks == NULL;
  if (hxc_l_tmp_array_reference_equality_result_n31)
  {
    struct hxc_caxecraft_content_RuntimeContentPackResult hxc_l_tmp_call_result_n112 = hxc_caxecraft_content_RuntimeContentPack_rejected(hxc_l_reader);
    hxc_l_gc_roots[49] = hxc_l_tmp_call_result_n112.hxc_tag == hxc_caxecraft_content_RuntimeContentPackResult_RuntimeContentPackReady ? (const void *)hxc_l_tmp_call_result_n112.hxc_payload.hxc_RuntimeContentPackReady.hxc_registry : NULL;
    if (hxc_string_release(&hxc_l_defaultAquatic) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_air) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_manifestId) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_logicalPath) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_packId) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n4) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_optional_a967a598_destroy(&hxc_l_tmp_object_storage_n2.hxc_failure);
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return hxc_l_tmp_call_result_n112;
  }
  struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_tmp_load_result_n113 = hxc_l_reader;
  struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_tmp_load_result_n114 = hxc_l_reader;
  if (hxc_l_tmp_load_result_n114 == NULL)
  {
    abort();
  }
  hxc_l_gc_roots[50] = (const void *)hxc_l_fields;
  struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n116 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_tmp_load_result_n114, hxc_l_fields, (hxc_string){ (const uint8_t *)"fluids", 6, true, NULL });
  hxc_l_gc_roots[51] = (const void *)hxc_l_tmp_instance_call_result_n116;
  hxc_l_gc_roots[52] = (const void *)hxc_l_assets;
  struct hxc_array_ref *hxc_l_tmp_call_result_n118 = hxc_caxecraft_content_RuntimeContentPack_readFluids(hxc_l_tmp_load_result_n113, hxc_l_tmp_instance_call_result_n116, hxc_l_assets);
  hxc_l_gc_roots[53] = (const void *)hxc_l_tmp_call_result_n118;
  struct hxc_array_ref *hxc_l_fluids = hxc_l_tmp_call_result_n118;
  hxc_l_gc_roots[54] = (const void *)hxc_l_fluids;
  hxc_l_gc_roots[55] = (const void *)NULL;
  bool hxc_l_tmp_array_reference_equality_result_n33 = hxc_l_fluids == NULL;
  if (hxc_l_tmp_array_reference_equality_result_n33)
  {
    struct hxc_caxecraft_content_RuntimeContentPackResult hxc_l_tmp_call_result_n122 = hxc_caxecraft_content_RuntimeContentPack_rejected(hxc_l_reader);
    hxc_l_gc_roots[56] = hxc_l_tmp_call_result_n122.hxc_tag == hxc_caxecraft_content_RuntimeContentPackResult_RuntimeContentPackReady ? (const void *)hxc_l_tmp_call_result_n122.hxc_payload.hxc_RuntimeContentPackReady.hxc_registry : NULL;
    if (hxc_string_release(&hxc_l_defaultAquatic) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_air) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_manifestId) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_logicalPath) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_packId) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n4) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_optional_a967a598_destroy(&hxc_l_tmp_object_storage_n2.hxc_failure);
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return hxc_l_tmp_call_result_n122;
  }
  struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_tmp_load_result_n123 = hxc_l_reader;
  struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_tmp_load_result_n124 = hxc_l_reader;
  if (hxc_l_tmp_load_result_n124 == NULL)
  {
    abort();
  }
  hxc_l_gc_roots[57] = (const void *)hxc_l_fields;
  struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n126 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_tmp_load_result_n124, hxc_l_fields, (hxc_string){ (const uint8_t *)"aquaticProfiles", 15, true, NULL });
  hxc_l_gc_roots[58] = (const void *)hxc_l_tmp_instance_call_result_n126;
  struct hxc_array_ref *hxc_l_tmp_call_result_n127 = hxc_caxecraft_content_RuntimeContentPack_readAquaticProfiles(hxc_l_tmp_load_result_n123, hxc_l_tmp_instance_call_result_n126);
  hxc_l_gc_roots[59] = (const void *)hxc_l_tmp_call_result_n127;
  struct hxc_array_ref *hxc_l_aquaticProfiles = hxc_l_tmp_call_result_n127;
  hxc_l_gc_roots[60] = (const void *)hxc_l_aquaticProfiles;
  hxc_l_gc_roots[61] = (const void *)NULL;
  bool hxc_l_tmp_array_reference_equality_result_n35 = hxc_l_aquaticProfiles == NULL;
  if (hxc_l_tmp_array_reference_equality_result_n35)
  {
    struct hxc_caxecraft_content_RuntimeContentPackResult hxc_l_tmp_call_result_n131 = hxc_caxecraft_content_RuntimeContentPack_rejected(hxc_l_reader);
    hxc_l_gc_roots[62] = hxc_l_tmp_call_result_n131.hxc_tag == hxc_caxecraft_content_RuntimeContentPackResult_RuntimeContentPackReady ? (const void *)hxc_l_tmp_call_result_n131.hxc_payload.hxc_RuntimeContentPackReady.hxc_registry : NULL;
    if (hxc_string_release(&hxc_l_defaultAquatic) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_air) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_manifestId) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_logicalPath) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_packId) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n4) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_optional_a967a598_destroy(&hxc_l_tmp_object_storage_n2.hxc_failure);
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return hxc_l_tmp_call_result_n131;
  }
  struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_tmp_load_result_n132 = hxc_l_reader;
  struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_tmp_load_result_n133 = hxc_l_reader;
  if (hxc_l_tmp_load_result_n133 == NULL)
  {
    abort();
  }
  hxc_l_gc_roots[63] = (const void *)hxc_l_fields;
  struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n135 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_tmp_load_result_n133, hxc_l_fields, (hxc_string){ (const uint8_t *)"items", 5, true, NULL });
  hxc_l_gc_roots[64] = (const void *)hxc_l_tmp_instance_call_result_n135;
  hxc_l_gc_roots[65] = (const void *)hxc_l_assets;
  struct hxc_array_ref *hxc_l_tmp_call_result_n137 = hxc_caxecraft_content_RuntimeContentPack_readItems(hxc_l_tmp_load_result_n132, hxc_l_tmp_instance_call_result_n135, hxc_l_assets);
  hxc_l_gc_roots[66] = (const void *)hxc_l_tmp_call_result_n137;
  struct hxc_array_ref *hxc_l_items = hxc_l_tmp_call_result_n137;
  hxc_l_gc_roots[67] = (const void *)hxc_l_items;
  hxc_l_gc_roots[68] = (const void *)NULL;
  bool hxc_l_tmp_array_reference_equality_result_n37 = hxc_l_items == NULL;
  if (hxc_l_tmp_array_reference_equality_result_n37)
  {
    struct hxc_caxecraft_content_RuntimeContentPackResult hxc_l_tmp_call_result_n141 = hxc_caxecraft_content_RuntimeContentPack_rejected(hxc_l_reader);
    hxc_l_gc_roots[69] = hxc_l_tmp_call_result_n141.hxc_tag == hxc_caxecraft_content_RuntimeContentPackResult_RuntimeContentPackReady ? (const void *)hxc_l_tmp_call_result_n141.hxc_payload.hxc_RuntimeContentPackReady.hxc_registry : NULL;
    if (hxc_string_release(&hxc_l_defaultAquatic) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_air) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_manifestId) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_logicalPath) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_packId) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n4) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_optional_a967a598_destroy(&hxc_l_tmp_object_storage_n2.hxc_failure);
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return hxc_l_tmp_call_result_n141;
  }
  struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_tmp_load_result_n142 = hxc_l_reader;
  struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_tmp_load_result_n143 = hxc_l_reader;
  if (hxc_l_tmp_load_result_n143 == NULL)
  {
    abort();
  }
  hxc_l_gc_roots[70] = (const void *)hxc_l_fields;
  struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n145 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_tmp_load_result_n143, hxc_l_fields, (hxc_string){ (const uint8_t *)"npcs", 4, true, NULL });
  hxc_l_gc_roots[71] = (const void *)hxc_l_tmp_instance_call_result_n145;
  hxc_l_gc_roots[72] = (const void *)hxc_l_assets;
  struct hxc_array_ref *hxc_l_tmp_call_result_n147 = hxc_caxecraft_content_RuntimeContentPack_readNpcs(hxc_l_tmp_load_result_n142, hxc_l_tmp_instance_call_result_n145, hxc_l_assets);
  hxc_l_gc_roots[73] = (const void *)hxc_l_tmp_call_result_n147;
  struct hxc_array_ref *hxc_l_npcs = hxc_l_tmp_call_result_n147;
  hxc_l_gc_roots[74] = (const void *)hxc_l_npcs;
  hxc_l_gc_roots[75] = (const void *)NULL;
  bool hxc_l_tmp_array_reference_equality_result_n39 = hxc_l_npcs == NULL;
  if (hxc_l_tmp_array_reference_equality_result_n39)
  {
    struct hxc_caxecraft_content_RuntimeContentPackResult hxc_l_tmp_call_result_n151 = hxc_caxecraft_content_RuntimeContentPack_rejected(hxc_l_reader);
    hxc_l_gc_roots[76] = hxc_l_tmp_call_result_n151.hxc_tag == hxc_caxecraft_content_RuntimeContentPackResult_RuntimeContentPackReady ? (const void *)hxc_l_tmp_call_result_n151.hxc_payload.hxc_RuntimeContentPackReady.hxc_registry : NULL;
    if (hxc_string_release(&hxc_l_defaultAquatic) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_air) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_manifestId) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_logicalPath) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_packId) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n4) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_optional_a967a598_destroy(&hxc_l_tmp_object_storage_n2.hxc_failure);
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return hxc_l_tmp_call_result_n151;
  }
  struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_tmp_load_result_n152 = hxc_l_reader;
  struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_tmp_load_result_n153 = hxc_l_reader;
  if (hxc_l_tmp_load_result_n153 == NULL)
  {
    abort();
  }
  hxc_l_gc_roots[77] = (const void *)hxc_l_fields;
  struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n155 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_tmp_load_result_n153, hxc_l_fields, (hxc_string){ (const uint8_t *)"enemies", 7, true, NULL });
  hxc_l_gc_roots[78] = (const void *)hxc_l_tmp_instance_call_result_n155;
  hxc_l_gc_roots[79] = (const void *)hxc_l_assets;
  struct hxc_array_ref *hxc_l_tmp_call_result_n157 = hxc_caxecraft_content_RuntimeContentPack_readEnemies(hxc_l_tmp_load_result_n152, hxc_l_tmp_instance_call_result_n155, hxc_l_assets);
  hxc_l_gc_roots[80] = (const void *)hxc_l_tmp_call_result_n157;
  struct hxc_array_ref *hxc_l_enemies = hxc_l_tmp_call_result_n157;
  hxc_l_gc_roots[81] = (const void *)hxc_l_enemies;
  hxc_l_gc_roots[82] = (const void *)NULL;
  bool hxc_l_tmp_array_reference_equality_result_n41 = hxc_l_enemies == NULL;
  if (hxc_l_tmp_array_reference_equality_result_n41)
  {
    struct hxc_caxecraft_content_RuntimeContentPackResult hxc_l_tmp_call_result_n161 = hxc_caxecraft_content_RuntimeContentPack_rejected(hxc_l_reader);
    hxc_l_gc_roots[83] = hxc_l_tmp_call_result_n161.hxc_tag == hxc_caxecraft_content_RuntimeContentPackResult_RuntimeContentPackReady ? (const void *)hxc_l_tmp_call_result_n161.hxc_payload.hxc_RuntimeContentPackReady.hxc_registry : NULL;
    if (hxc_string_release(&hxc_l_defaultAquatic) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_air) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_manifestId) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_logicalPath) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_packId) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n4) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_optional_a967a598_destroy(&hxc_l_tmp_object_storage_n2.hxc_failure);
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return hxc_l_tmp_call_result_n161;
  }
  struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_tmp_load_result_n162 = hxc_l_reader;
  struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_tmp_load_result_n163 = hxc_l_reader;
  if (hxc_l_tmp_load_result_n163 == NULL)
  {
    abort();
  }
  hxc_l_gc_roots[84] = (const void *)hxc_l_fields;
  struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n165 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_tmp_load_result_n163, hxc_l_fields, (hxc_string){ (const uint8_t *)"drops", 5, true, NULL });
  hxc_l_gc_roots[85] = (const void *)hxc_l_tmp_instance_call_result_n165;
  hxc_l_gc_roots[86] = (const void *)hxc_l_assets;
  struct hxc_array_ref *hxc_l_tmp_call_result_n167 = hxc_caxecraft_content_RuntimeContentPack_readDrops(hxc_l_tmp_load_result_n162, hxc_l_tmp_instance_call_result_n165, hxc_l_assets);
  hxc_l_gc_roots[87] = (const void *)hxc_l_tmp_call_result_n167;
  struct hxc_array_ref *hxc_l_drops = hxc_l_tmp_call_result_n167;
  hxc_l_gc_roots[88] = (const void *)hxc_l_drops;
  hxc_l_gc_roots[89] = (const void *)NULL;
  bool hxc_l_tmp_array_reference_equality_result_n43 = hxc_l_drops == NULL;
  if (hxc_l_tmp_array_reference_equality_result_n43)
  {
    struct hxc_caxecraft_content_RuntimeContentPackResult hxc_l_tmp_call_result_n171 = hxc_caxecraft_content_RuntimeContentPack_rejected(hxc_l_reader);
    hxc_l_gc_roots[90] = hxc_l_tmp_call_result_n171.hxc_tag == hxc_caxecraft_content_RuntimeContentPackResult_RuntimeContentPackReady ? (const void *)hxc_l_tmp_call_result_n171.hxc_payload.hxc_RuntimeContentPackReady.hxc_registry : NULL;
    if (hxc_string_release(&hxc_l_defaultAquatic) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_air) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_manifestId) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_logicalPath) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_packId) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n4) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_optional_a967a598_destroy(&hxc_l_tmp_object_storage_n2.hxc_failure);
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return hxc_l_tmp_call_result_n171;
  }
  struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_tmp_load_result_n172 = hxc_l_reader;
  struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_tmp_load_result_n173 = hxc_l_reader;
  if (hxc_l_tmp_load_result_n173 == NULL)
  {
    abort();
  }
  hxc_l_gc_roots[91] = (const void *)hxc_l_fields;
  struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n175 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_tmp_load_result_n173, hxc_l_fields, (hxc_string){ (const uint8_t *)"effects", 7, true, NULL });
  hxc_l_gc_roots[92] = (const void *)hxc_l_tmp_instance_call_result_n175;
  struct hxc_array_ref *hxc_l_tmp_call_result_n176 = hxc_caxecraft_content_RuntimeContentPack_readEffects(hxc_l_tmp_load_result_n172, hxc_l_tmp_instance_call_result_n175);
  hxc_l_gc_roots[93] = (const void *)hxc_l_tmp_call_result_n176;
  struct hxc_array_ref *hxc_l_effects = hxc_l_tmp_call_result_n176;
  hxc_l_gc_roots[94] = (const void *)hxc_l_effects;
  hxc_l_gc_roots[95] = (const void *)NULL;
  bool hxc_l_tmp_array_reference_equality_result_n45 = hxc_l_effects == NULL;
  if (hxc_l_tmp_array_reference_equality_result_n45)
  {
    struct hxc_caxecraft_content_RuntimeContentPackResult hxc_l_tmp_call_result_n180 = hxc_caxecraft_content_RuntimeContentPack_rejected(hxc_l_reader);
    hxc_l_gc_roots[96] = hxc_l_tmp_call_result_n180.hxc_tag == hxc_caxecraft_content_RuntimeContentPackResult_RuntimeContentPackReady ? (const void *)hxc_l_tmp_call_result_n180.hxc_payload.hxc_RuntimeContentPackReady.hxc_registry : NULL;
    if (hxc_string_release(&hxc_l_defaultAquatic) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_air) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_manifestId) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_logicalPath) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_packId) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n4) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_optional_a967a598_destroy(&hxc_l_tmp_object_storage_n2.hxc_failure);
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return hxc_l_tmp_call_result_n180;
  }
  struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_tmp_load_result_n181 = hxc_l_reader;
  struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_tmp_load_result_n182 = hxc_l_reader;
  if (hxc_l_tmp_load_result_n182 == NULL)
  {
    abort();
  }
  hxc_l_gc_roots[97] = (const void *)hxc_l_fields;
  struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n184 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_tmp_load_result_n182, hxc_l_fields, (hxc_string){ (const uint8_t *)"editorObjects", 13, true, NULL });
  hxc_l_gc_roots[98] = (const void *)hxc_l_tmp_instance_call_result_n184;
  struct hxc_array_ref *hxc_l_tmp_call_result_n185 = hxc_caxecraft_content_RuntimeContentPack_readEditorObjects(hxc_l_tmp_load_result_n181, hxc_l_tmp_instance_call_result_n184);
  hxc_l_gc_roots[99] = (const void *)hxc_l_tmp_call_result_n185;
  struct hxc_array_ref *hxc_l_editorObjects = hxc_l_tmp_call_result_n185;
  hxc_l_gc_roots[100] = (const void *)hxc_l_editorObjects;
  hxc_l_gc_roots[101] = (const void *)NULL;
  bool hxc_l_tmp_array_reference_equality_result_n47 = hxc_l_editorObjects == NULL;
  if (hxc_l_tmp_array_reference_equality_result_n47)
  {
    struct hxc_caxecraft_content_RuntimeContentPackResult hxc_l_tmp_call_result_n189 = hxc_caxecraft_content_RuntimeContentPack_rejected(hxc_l_reader);
    hxc_l_gc_roots[102] = hxc_l_tmp_call_result_n189.hxc_tag == hxc_caxecraft_content_RuntimeContentPackResult_RuntimeContentPackReady ? (const void *)hxc_l_tmp_call_result_n189.hxc_payload.hxc_RuntimeContentPackReady.hxc_registry : NULL;
    if (hxc_string_release(&hxc_l_defaultAquatic) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_air) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_manifestId) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_logicalPath) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_packId) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n4) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_optional_a967a598_destroy(&hxc_l_tmp_object_storage_n2.hxc_failure);
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return hxc_l_tmp_call_result_n189;
  }
  struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_tmp_load_result_n190 = hxc_l_reader;
  struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_tmp_load_result_n191 = hxc_l_reader;
  if (hxc_l_tmp_load_result_n191 == NULL)
  {
    abort();
  }
  hxc_l_gc_roots[103] = (const void *)hxc_l_fields;
  struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n193 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_tmp_load_result_n191, hxc_l_fields, (hxc_string){ (const uint8_t *)"states", 6, true, NULL });
  hxc_l_gc_roots[104] = (const void *)hxc_l_tmp_instance_call_result_n193;
  struct hxc_array_ref *hxc_l_tmp_call_result_n194 = hxc_caxecraft_content_RuntimeContentPack_readIdArray(hxc_l_tmp_load_result_n190, hxc_l_tmp_instance_call_result_n193, (hxc_string){ (const uint8_t *)"states", 6, true, NULL }, 0, 128);
  hxc_l_gc_roots[105] = (const void *)hxc_l_tmp_call_result_n194;
  struct hxc_array_ref *hxc_l_states = hxc_l_tmp_call_result_n194;
  hxc_l_gc_roots[106] = (const void *)hxc_l_states;
  hxc_l_gc_roots[107] = (const void *)NULL;
  bool hxc_l_tmp_array_reference_equality_result_n49 = hxc_l_states == NULL;
  if (hxc_l_tmp_array_reference_equality_result_n49)
  {
    struct hxc_caxecraft_content_RuntimeContentPackResult hxc_l_tmp_call_result_n198 = hxc_caxecraft_content_RuntimeContentPack_rejected(hxc_l_reader);
    hxc_l_gc_roots[108] = hxc_l_tmp_call_result_n198.hxc_tag == hxc_caxecraft_content_RuntimeContentPackResult_RuntimeContentPackReady ? (const void *)hxc_l_tmp_call_result_n198.hxc_payload.hxc_RuntimeContentPackReady.hxc_registry : NULL;
    if (hxc_string_release(&hxc_l_defaultAquatic) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_air) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_manifestId) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_logicalPath) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_packId) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n4) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_optional_a967a598_destroy(&hxc_l_tmp_object_storage_n2.hxc_failure);
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return hxc_l_tmp_call_result_n198;
  }
  struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_tmp_load_result_n199 = hxc_l_reader;
  struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_tmp_load_result_n200 = hxc_l_reader;
  if (hxc_l_tmp_load_result_n200 == NULL)
  {
    abort();
  }
  hxc_l_gc_roots[109] = (const void *)hxc_l_fields;
  struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n202 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_tmp_load_result_n200, hxc_l_fields, (hxc_string){ (const uint8_t *)"statefulObjects", 15, true, NULL });
  hxc_l_gc_roots[110] = (const void *)hxc_l_tmp_instance_call_result_n202;
  hxc_l_gc_roots[111] = (const void *)hxc_l_assets;
  struct hxc_array_ref *hxc_l_tmp_call_result_n204 = hxc_caxecraft_content_RuntimeContentPack_readStatefulObjects(hxc_l_tmp_load_result_n199, hxc_l_tmp_instance_call_result_n202, hxc_l_assets);
  hxc_l_gc_roots[112] = (const void *)hxc_l_tmp_call_result_n204;
  struct hxc_array_ref *hxc_l_statefulObjects = hxc_l_tmp_call_result_n204;
  hxc_l_gc_roots[113] = (const void *)hxc_l_statefulObjects;
  hxc_l_gc_roots[114] = (const void *)NULL;
  bool hxc_l_tmp_array_reference_equality_result_n51 = hxc_l_statefulObjects == NULL;
  if (hxc_l_tmp_array_reference_equality_result_n51)
  {
    struct hxc_caxecraft_content_RuntimeContentPackResult hxc_l_tmp_call_result_n208 = hxc_caxecraft_content_RuntimeContentPack_rejected(hxc_l_reader);
    hxc_l_gc_roots[115] = hxc_l_tmp_call_result_n208.hxc_tag == hxc_caxecraft_content_RuntimeContentPackResult_RuntimeContentPackReady ? (const void *)hxc_l_tmp_call_result_n208.hxc_payload.hxc_RuntimeContentPackReady.hxc_registry : NULL;
    if (hxc_string_release(&hxc_l_defaultAquatic) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_air) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_manifestId) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_logicalPath) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_packId) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n4) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_optional_a967a598_destroy(&hxc_l_tmp_object_storage_n2.hxc_failure);
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return hxc_l_tmp_call_result_n208;
  }
  hxc_l_reserved_h9f1dd188cce6 = (hxc_string){ (const uint8_t *)"prefabs", 7, true, NULL };
  if (hxc_string_retain(hxc_l_reserved_h9f1dd188cce6) != HXC_STATUS_OK)
  {
    abort();
  }
  struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_tmp_load_result_n209 = hxc_l_reader;
  if (hxc_l_tmp_load_result_n209 == NULL)
  {
    abort();
  }
  struct hxc_array_ref *hxc_l_tmp_load_result_n210 = hxc_l_fields;
  hxc_l_gc_roots[116] = (const void *)hxc_l_tmp_load_result_n210;
  struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n212 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_tmp_load_result_n209, hxc_l_tmp_load_result_n210, hxc_l_reserved_h9f1dd188cce6);
  hxc_l_gc_roots[117] = (const void *)hxc_l_tmp_instance_call_result_n212;
  struct hxc_caxecraft_content_ContentJsonNode *hxc_l_reservedNode_h3367a6dc2cf8 = hxc_l_tmp_instance_call_result_n212;
  struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_tmp_load_result_n213 = hxc_l_reader;
  struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_load_result_n214 = hxc_l_reservedNode_h3367a6dc2cf8;
  hxc_l_gc_roots[118] = (const void *)hxc_l_tmp_load_result_n214;
  struct hxc_array_ref *hxc_l_tmp_instance_call_result_n216 = hxc_caxecraft_content_RuntimeSchemaReader_array(hxc_l_tmp_load_result_n213, hxc_l_tmp_load_result_n214, hxc_l_reserved_h9f1dd188cce6, 0, 128);
  hxc_l_gc_roots[119] = (const void *)hxc_l_tmp_instance_call_result_n216;
  struct hxc_array_ref *hxc_l_values_hc947c8ce3e5e = hxc_l_tmp_instance_call_result_n216;
  hxc_l_gc_roots[120] = (const void *)hxc_l_values_hc947c8ce3e5e;
  hxc_l_gc_roots[121] = (const void *)NULL;
  bool hxc_l_tmp_array_reference_equality_result_n55 = hxc_l_values_hc947c8ce3e5e == NULL;
  if (hxc_l_tmp_array_reference_equality_result_n55)
  {
    struct hxc_caxecraft_content_RuntimeContentPackResult hxc_l_tmp_call_result_n220 = hxc_caxecraft_content_RuntimeContentPack_rejected(hxc_l_reader);
    hxc_l_gc_roots[122] = hxc_l_tmp_call_result_n220.hxc_tag == hxc_caxecraft_content_RuntimeContentPackResult_RuntimeContentPackReady ? (const void *)hxc_l_tmp_call_result_n220.hxc_payload.hxc_RuntimeContentPackReady.hxc_registry : NULL;
    if (hxc_string_release(&hxc_l_reserved_h9f1dd188cce6) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_defaultAquatic) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_air) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_manifestId) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_logicalPath) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_packId) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n4) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_optional_a967a598_destroy(&hxc_l_tmp_object_storage_n2.hxc_failure);
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return hxc_l_tmp_call_result_n220;
  }
  hxc_l_gc_roots[123] = (const void *)hxc_l_values_hc947c8ce3e5e;
  int32_t hxc_l_tmp_array_length_result_n222;
  if (hxc_array_ref_length(hxc_l_values_hc947c8ce3e5e, &hxc_l_tmp_array_length_result_n222) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_l_tmp_array_length_result_n222 != 0)
  {
    struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_tmp_load_result_n223 = hxc_l_reader;
    if (hxc_l_tmp_load_result_n223 == NULL)
    {
      abort();
    }
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_load_result_n224 = hxc_l_reservedNode_h3367a6dc2cf8;
    hxc_l_gc_roots[124] = (const void *)hxc_l_tmp_load_result_n224;
    hxc_l_tmp_enum_payload_0_owner_n56 = hxc_l_reserved_h9f1dd188cce6;
    if (hxc_string_retain(hxc_l_tmp_enum_payload_0_owner_n56) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_instance_call_argument_1_owner_n57 = (struct hxc_caxecraft_content_RuntimeSchemaErrorKind){ .hxc_tag = hxc_caxecraft_content_RuntimeSchemaErrorKind_SchemaUnsupportedReservedKind, .hxc_payload.hxc_SchemaUnsupportedReservedKind.hxc_path = hxc_l_tmp_enum_payload_0_owner_n56 };
    hxc_caxecraft_content_RuntimeSchemaReader_reject(hxc_l_tmp_load_result_n223, hxc_l_tmp_load_result_n224, hxc_l_tmp_instance_call_argument_1_owner_n57);
    struct hxc_caxecraft_content_RuntimeContentPackResult hxc_l_tmp_call_result_n230 = hxc_caxecraft_content_RuntimeContentPack_rejected(hxc_l_reader);
    hxc_l_gc_roots[125] = hxc_l_tmp_call_result_n230.hxc_tag == hxc_caxecraft_content_RuntimeContentPackResult_RuntimeContentPackReady ? (const void *)hxc_l_tmp_call_result_n230.hxc_payload.hxc_RuntimeContentPackReady.hxc_registry : NULL;
    hxc_enum_7ebbe54d_destroy(&hxc_l_tmp_instance_call_argument_1_owner_n57);
    if (hxc_string_release(&hxc_l_reserved_h9f1dd188cce6) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_defaultAquatic) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_air) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_manifestId) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_logicalPath) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_packId) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n4) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_optional_a967a598_destroy(&hxc_l_tmp_object_storage_n2.hxc_failure);
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return hxc_l_tmp_call_result_n230;
  }
  hxc_l_reserved_h4c644f20c823 = (hxc_string){ (const uint8_t *)"signals", 7, true, NULL };
  if (hxc_string_retain(hxc_l_reserved_h4c644f20c823) != HXC_STATUS_OK)
  {
    abort();
  }
  struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_tmp_load_result_n231 = hxc_l_reader;
  if (hxc_l_tmp_load_result_n231 == NULL)
  {
    abort();
  }
  struct hxc_array_ref *hxc_l_tmp_load_result_n232 = hxc_l_fields;
  hxc_l_gc_roots[126] = (const void *)hxc_l_tmp_load_result_n232;
  struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n234 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_tmp_load_result_n231, hxc_l_tmp_load_result_n232, hxc_l_reserved_h4c644f20c823);
  hxc_l_gc_roots[127] = (const void *)hxc_l_tmp_instance_call_result_n234;
  struct hxc_caxecraft_content_ContentJsonNode *hxc_l_reservedNode_h78bc87769790 = hxc_l_tmp_instance_call_result_n234;
  struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_tmp_load_result_n235 = hxc_l_reader;
  struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_load_result_n236 = hxc_l_reservedNode_h78bc87769790;
  hxc_l_gc_roots[128] = (const void *)hxc_l_tmp_load_result_n236;
  struct hxc_array_ref *hxc_l_tmp_instance_call_result_n238 = hxc_caxecraft_content_RuntimeSchemaReader_array(hxc_l_tmp_load_result_n235, hxc_l_tmp_load_result_n236, hxc_l_reserved_h4c644f20c823, 0, 128);
  hxc_l_gc_roots[129] = (const void *)hxc_l_tmp_instance_call_result_n238;
  struct hxc_array_ref *hxc_l_values_h8fc7624487dd = hxc_l_tmp_instance_call_result_n238;
  hxc_l_gc_roots[130] = (const void *)hxc_l_values_h8fc7624487dd;
  hxc_l_gc_roots[131] = (const void *)NULL;
  bool hxc_l_tmp_array_reference_equality_result_n61 = hxc_l_values_h8fc7624487dd == NULL;
  if (hxc_l_tmp_array_reference_equality_result_n61)
  {
    struct hxc_caxecraft_content_RuntimeContentPackResult hxc_l_tmp_call_result_n242 = hxc_caxecraft_content_RuntimeContentPack_rejected(hxc_l_reader);
    hxc_l_gc_roots[132] = hxc_l_tmp_call_result_n242.hxc_tag == hxc_caxecraft_content_RuntimeContentPackResult_RuntimeContentPackReady ? (const void *)hxc_l_tmp_call_result_n242.hxc_payload.hxc_RuntimeContentPackReady.hxc_registry : NULL;
    if (hxc_string_release(&hxc_l_reserved_h4c644f20c823) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_reserved_h9f1dd188cce6) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_defaultAquatic) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_air) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_manifestId) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_logicalPath) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_packId) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n4) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_optional_a967a598_destroy(&hxc_l_tmp_object_storage_n2.hxc_failure);
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return hxc_l_tmp_call_result_n242;
  }
  hxc_l_gc_roots[133] = (const void *)hxc_l_values_h8fc7624487dd;
  int32_t hxc_l_tmp_array_length_result_n244;
  if (hxc_array_ref_length(hxc_l_values_h8fc7624487dd, &hxc_l_tmp_array_length_result_n244) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_l_tmp_array_length_result_n244 != 0)
  {
    struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_tmp_load_result_n245 = hxc_l_reader;
    if (hxc_l_tmp_load_result_n245 == NULL)
    {
      abort();
    }
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_load_result_n246 = hxc_l_reservedNode_h78bc87769790;
    hxc_l_gc_roots[134] = (const void *)hxc_l_tmp_load_result_n246;
    hxc_l_tmp_enum_payload_0_owner_n62 = hxc_l_reserved_h4c644f20c823;
    if (hxc_string_retain(hxc_l_tmp_enum_payload_0_owner_n62) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_instance_call_argument_1_owner_n63 = (struct hxc_caxecraft_content_RuntimeSchemaErrorKind){ .hxc_tag = hxc_caxecraft_content_RuntimeSchemaErrorKind_SchemaUnsupportedReservedKind, .hxc_payload.hxc_SchemaUnsupportedReservedKind.hxc_path = hxc_l_tmp_enum_payload_0_owner_n62 };
    hxc_caxecraft_content_RuntimeSchemaReader_reject(hxc_l_tmp_load_result_n245, hxc_l_tmp_load_result_n246, hxc_l_tmp_instance_call_argument_1_owner_n63);
    struct hxc_caxecraft_content_RuntimeContentPackResult hxc_l_tmp_call_result_n252 = hxc_caxecraft_content_RuntimeContentPack_rejected(hxc_l_reader);
    hxc_l_gc_roots[135] = hxc_l_tmp_call_result_n252.hxc_tag == hxc_caxecraft_content_RuntimeContentPackResult_RuntimeContentPackReady ? (const void *)hxc_l_tmp_call_result_n252.hxc_payload.hxc_RuntimeContentPackReady.hxc_registry : NULL;
    hxc_enum_7ebbe54d_destroy(&hxc_l_tmp_instance_call_argument_1_owner_n63);
    if (hxc_string_release(&hxc_l_reserved_h4c644f20c823) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_reserved_h9f1dd188cce6) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_defaultAquatic) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_air) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_manifestId) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_logicalPath) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_packId) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n4) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_optional_a967a598_destroy(&hxc_l_tmp_object_storage_n2.hxc_failure);
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return hxc_l_tmp_call_result_n252;
  }
  hxc_l_gc_roots[136] = (const void *)hxc_l_features;
  int32_t hxc_l_tmp_array_length_result_n254;
  if (hxc_array_ref_length(hxc_l_features, &hxc_l_tmp_array_length_result_n254) != HXC_STATUS_OK)
  {
    abort();
  }
  bool hxc_l_tmp_short_circuit_result_n64 = hxc_l_tmp_array_length_result_n254 != 1;
  if (!(hxc_l_tmp_array_length_result_n254 != 1))
  {
    hxc_l_gc_roots[137] = (const void *)hxc_l_features;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeLocatedId *hxc_l_tmp_array_get_result_n256;
    if (hxc_array_ref_get_copy(hxc_l_features, (size_t)0, &hxc_l_tmp_array_get_result_n256) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[138] = (const void *)hxc_l_tmp_array_get_result_n256;
    if (hxc_l_tmp_array_get_result_n256 == NULL)
    {
      abort();
    }
    hxc_string hxc_l_tmp_class_field_load_result_n257 = (*hxc_l_tmp_array_get_result_n256).hxc_id;
    bool hxc_l_tmp_string_equality_result_n65 = !(hxc_l_tmp_class_field_load_result_n257.data != NULL && (hxc_l_tmp_class_field_load_result_n257.byte_length == (hxc_string){ (const uint8_t *)"caxecraft:core", 14, true, NULL }.byte_length && (hxc_l_tmp_class_field_load_result_n257.byte_length == 0 || memcmp(hxc_l_tmp_class_field_load_result_n257.data, (hxc_string){ (const uint8_t *)"caxecraft:core", 14, true, NULL }.data, hxc_l_tmp_class_field_load_result_n257.byte_length) == 0)));
    hxc_l_tmp_short_circuit_result_n64 = hxc_l_tmp_string_equality_result_n65;
  }
  if (hxc_l_tmp_short_circuit_result_n64)
  {
    struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_tmp_load_result_n261 = hxc_l_reader;
    if (hxc_l_tmp_load_result_n261 == NULL)
    {
      abort();
    }
    struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_tmp_load_result_n262 = hxc_l_reader;
    hxc_l_gc_roots[139] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n264 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_tmp_load_result_n262, hxc_l_fields, (hxc_string){ (const uint8_t *)"features", 8, true, NULL });
    hxc_l_gc_roots[140] = (const void *)hxc_l_tmp_instance_call_result_n264;
    hxc_l_tmp_enum_payload_0_owner_n66 = (hxc_string){ (const uint8_t *)"features", 8, true, NULL };
    if (hxc_string_retain(hxc_l_tmp_enum_payload_0_owner_n66) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_instance_call_argument_1_owner_n67 = (struct hxc_caxecraft_content_RuntimeSchemaErrorKind){ .hxc_tag = hxc_caxecraft_content_RuntimeSchemaErrorKind_SchemaInvalidInvariant, .hxc_payload.hxc_SchemaInvalidInvariant.hxc_path = hxc_l_tmp_enum_payload_0_owner_n66 };
    hxc_caxecraft_content_RuntimeSchemaReader_reject(hxc_l_tmp_load_result_n261, hxc_l_tmp_instance_call_result_n264, hxc_l_tmp_instance_call_argument_1_owner_n67);
    struct hxc_caxecraft_content_RuntimeContentPackResult hxc_l_tmp_call_result_n269 = hxc_caxecraft_content_RuntimeContentPack_rejected(hxc_l_reader);
    hxc_l_gc_roots[141] = hxc_l_tmp_call_result_n269.hxc_tag == hxc_caxecraft_content_RuntimeContentPackResult_RuntimeContentPackReady ? (const void *)hxc_l_tmp_call_result_n269.hxc_payload.hxc_RuntimeContentPackReady.hxc_registry : NULL;
    hxc_enum_7ebbe54d_destroy(&hxc_l_tmp_instance_call_argument_1_owner_n67);
    if (hxc_string_release(&hxc_l_reserved_h4c644f20c823) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_reserved_h9f1dd188cce6) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_defaultAquatic) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_air) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_manifestId) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_logicalPath) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_packId) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n4) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_optional_a967a598_destroy(&hxc_l_tmp_object_storage_n2.hxc_failure);
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return hxc_l_tmp_call_result_n269;
  }
  hxc_string hxc_l_tmp_load_result_n270 = hxc_l_air;
  struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_load_result_n271 = hxc_l_airNode;
  hxc_l_gc_roots[142] = (const void *)hxc_l_tmp_load_result_n271;
  if (hxc_l_tmp_load_result_n271 == NULL)
  {
    abort();
  }
  int32_t hxc_l_tmp_class_field_load_result_n272 = (*hxc_l_tmp_load_result_n271).hxc_line;
  hxc_l_gc_roots[143] = (const void *)hxc_l_airNode;
  int32_t hxc_l_tmp_class_field_load_result_n274 = (*hxc_l_airNode).hxc_column;
  struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_tmp_managed_class_result_n275 = NULL;
  if (hxc_gc_allocate(&hxc_program_gc, &hxc_caxecraft_content_RuntimeContentPack_RuntimeReference_descriptor, (void **)&hxc_l_tmp_managed_class_result_n275) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_gc_roots[144] = (const void *)hxc_l_tmp_managed_class_result_n275;
  hxc_compiler_constructor_caxecraft_content_RuntimeContentPack_RuntimeReference(hxc_l_tmp_managed_class_result_n275, hxc_l_tmp_load_result_n270, hxc_l_tmp_class_field_load_result_n272, hxc_l_tmp_class_field_load_result_n274);
  hxc_l_gc_roots[145] = (const void *)hxc_l_tmp_managed_class_result_n275;
  struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_airReference = hxc_l_tmp_managed_class_result_n275;
  hxc_string hxc_l_tmp_load_result_n276 = hxc_l_defaultAquatic;
  struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_load_result_n277 = hxc_l_defaultAquaticNode;
  hxc_l_gc_roots[146] = (const void *)hxc_l_tmp_load_result_n277;
  if (hxc_l_tmp_load_result_n277 == NULL)
  {
    abort();
  }
  int32_t hxc_l_tmp_class_field_load_result_n278 = (*hxc_l_tmp_load_result_n277).hxc_line;
  hxc_l_gc_roots[147] = (const void *)hxc_l_defaultAquaticNode;
  int32_t hxc_l_tmp_class_field_load_result_n280 = (*hxc_l_defaultAquaticNode).hxc_column;
  struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_tmp_managed_class_result_n281 = NULL;
  if (hxc_gc_allocate(&hxc_program_gc, &hxc_caxecraft_content_RuntimeContentPack_RuntimeReference_descriptor, (void **)&hxc_l_tmp_managed_class_result_n281) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_gc_roots[148] = (const void *)hxc_l_tmp_managed_class_result_n281;
  hxc_compiler_constructor_caxecraft_content_RuntimeContentPack_RuntimeReference(hxc_l_tmp_managed_class_result_n281, hxc_l_tmp_load_result_n276, hxc_l_tmp_class_field_load_result_n278, hxc_l_tmp_class_field_load_result_n280);
  hxc_l_gc_roots[149] = (const void *)hxc_l_tmp_managed_class_result_n281;
  struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_defaultAquaticReference = hxc_l_tmp_managed_class_result_n281;
  struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_tmp_load_result_n282 = hxc_l_reader;
  struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_tmp_load_result_n283 = hxc_l_airReference;
  hxc_l_gc_roots[150] = (const void *)hxc_l_tmp_load_result_n283;
  struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_tmp_load_result_n284 = hxc_l_defaultAquaticReference;
  hxc_l_gc_roots[151] = (const void *)hxc_l_tmp_load_result_n284;
  struct hxc_array_ref *hxc_l_tmp_load_result_n285 = hxc_l_features;
  hxc_l_gc_roots[152] = (const void *)hxc_l_tmp_load_result_n285;
  struct hxc_array_ref *hxc_l_tmp_load_result_n286 = hxc_l_blocks;
  hxc_l_gc_roots[153] = (const void *)hxc_l_tmp_load_result_n286;
  struct hxc_array_ref *hxc_l_tmp_load_result_n287 = hxc_l_fluids;
  hxc_l_gc_roots[154] = (const void *)hxc_l_tmp_load_result_n287;
  struct hxc_array_ref *hxc_l_tmp_load_result_n288 = hxc_l_aquaticProfiles;
  hxc_l_gc_roots[155] = (const void *)hxc_l_tmp_load_result_n288;
  struct hxc_array_ref *hxc_l_tmp_load_result_n289 = hxc_l_items;
  hxc_l_gc_roots[156] = (const void *)hxc_l_tmp_load_result_n289;
  struct hxc_array_ref *hxc_l_tmp_load_result_n290 = hxc_l_npcs;
  hxc_l_gc_roots[157] = (const void *)hxc_l_tmp_load_result_n290;
  struct hxc_array_ref *hxc_l_tmp_load_result_n291 = hxc_l_enemies;
  hxc_l_gc_roots[158] = (const void *)hxc_l_tmp_load_result_n291;
  struct hxc_array_ref *hxc_l_tmp_load_result_n292 = hxc_l_drops;
  hxc_l_gc_roots[159] = (const void *)hxc_l_tmp_load_result_n292;
  struct hxc_array_ref *hxc_l_tmp_load_result_n293 = hxc_l_effects;
  hxc_l_gc_roots[160] = (const void *)hxc_l_tmp_load_result_n293;
  struct hxc_array_ref *hxc_l_tmp_load_result_n294 = hxc_l_editorObjects;
  hxc_l_gc_roots[161] = (const void *)hxc_l_tmp_load_result_n294;
  struct hxc_array_ref *hxc_l_tmp_load_result_n295 = hxc_l_statefulObjects;
  hxc_l_gc_roots[162] = (const void *)hxc_l_tmp_load_result_n295;
  hxc_l_gc_roots[163] = (const void *)hxc_l_states;
  bool hxc_l_tmp_call_result_n297 = hxc_caxecraft_content_RuntimeContentPack_validatePack(hxc_l_tmp_load_result_n282, hxc_l_tmp_load_result_n283, hxc_l_tmp_load_result_n284, hxc_l_tmp_load_result_n285, hxc_l_tmp_load_result_n286, hxc_l_tmp_load_result_n287, hxc_l_tmp_load_result_n288, hxc_l_tmp_load_result_n289, hxc_l_tmp_load_result_n290, hxc_l_tmp_load_result_n291, hxc_l_tmp_load_result_n292, hxc_l_tmp_load_result_n293, hxc_l_tmp_load_result_n294, hxc_l_tmp_load_result_n295, hxc_l_states);
  if (!!hxc_l_tmp_call_result_n297)
  {
    hxc_string hxc_l_tmp_load_result_n300 = hxc_l_packId;
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_load_result_n301 = hxc_l_packVersion;
    if (!hxc_l_tmp_load_result_n301.hxc_has_value)
    {
      abort();
    }
    hxc_string hxc_l_tmp_load_result_n303 = hxc_l_logicalPath;
    hxc_string hxc_l_tmp_load_result_n304 = hxc_l_manifestId;
    hxc_string hxc_l_tmp_load_result_n305 = hxc_l_air;
    hxc_string hxc_l_tmp_load_result_n306 = hxc_l_defaultAquatic;
    struct hxc_array_ref *hxc_l_tmp_load_result_n307 = hxc_l_features;
    hxc_l_gc_roots[165] = (const void *)hxc_l_tmp_load_result_n307;
    struct hxc_array_ref *hxc_l_tmp_load_result_n308 = hxc_l_blocks;
    hxc_l_gc_roots[166] = (const void *)hxc_l_tmp_load_result_n308;
    struct hxc_array_ref *hxc_l_tmp_load_result_n309 = hxc_l_fluids;
    hxc_l_gc_roots[167] = (const void *)hxc_l_tmp_load_result_n309;
    struct hxc_array_ref *hxc_l_tmp_load_result_n310 = hxc_l_aquaticProfiles;
    hxc_l_gc_roots[168] = (const void *)hxc_l_tmp_load_result_n310;
    struct hxc_array_ref *hxc_l_tmp_load_result_n311 = hxc_l_items;
    hxc_l_gc_roots[169] = (const void *)hxc_l_tmp_load_result_n311;
    struct hxc_array_ref *hxc_l_tmp_load_result_n312 = hxc_l_npcs;
    hxc_l_gc_roots[170] = (const void *)hxc_l_tmp_load_result_n312;
    struct hxc_array_ref *hxc_l_tmp_load_result_n313 = hxc_l_enemies;
    hxc_l_gc_roots[171] = (const void *)hxc_l_tmp_load_result_n313;
    struct hxc_array_ref *hxc_l_tmp_load_result_n314 = hxc_l_drops;
    hxc_l_gc_roots[172] = (const void *)hxc_l_tmp_load_result_n314;
    struct hxc_array_ref *hxc_l_tmp_load_result_n315 = hxc_l_effects;
    hxc_l_gc_roots[173] = (const void *)hxc_l_tmp_load_result_n315;
    struct hxc_array_ref *hxc_l_tmp_load_result_n316 = hxc_l_editorObjects;
    hxc_l_gc_roots[174] = (const void *)hxc_l_tmp_load_result_n316;
    struct hxc_array_ref *hxc_l_tmp_load_result_n317 = hxc_l_statefulObjects;
    hxc_l_gc_roots[175] = (const void *)hxc_l_tmp_load_result_n317;
    struct hxc_array_ref *hxc_l_tmp_load_result_n318 = hxc_l_states;
    hxc_l_gc_roots[176] = (const void *)hxc_l_tmp_load_result_n318;
    struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_managed_class_result_n319 = NULL;
    if (hxc_gc_allocate(&hxc_program_gc, &hxc_caxecraft_content_RuntimeContentRegistry_descriptor, (void **)&hxc_l_tmp_managed_class_result_n319) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[177] = (const void *)hxc_l_tmp_managed_class_result_n319;
    hxc_compiler_constructor_caxecraft_content_RuntimeContentRegistry(hxc_l_tmp_managed_class_result_n319, hxc_l_tmp_load_result_n300, hxc_l_tmp_load_result_n301.hxc_value, hxc_l_tmp_load_result_n303, hxc_l_tmp_load_result_n304, hxc_l_tmp_load_result_n305, hxc_l_tmp_load_result_n306, hxc_l_tmp_load_result_n307, hxc_l_tmp_load_result_n308, hxc_l_tmp_load_result_n309, hxc_l_tmp_load_result_n310, hxc_l_tmp_load_result_n311, hxc_l_tmp_load_result_n312, hxc_l_tmp_load_result_n313, hxc_l_tmp_load_result_n314, hxc_l_tmp_load_result_n315, hxc_l_tmp_load_result_n316, hxc_l_tmp_load_result_n317, hxc_l_tmp_load_result_n318);
    hxc_l_gc_roots[178] = (const void *)hxc_l_tmp_managed_class_result_n319;
    hxc_l_gc_roots[179] = (struct hxc_caxecraft_content_RuntimeContentPackResult){ .hxc_tag = hxc_caxecraft_content_RuntimeContentPackResult_RuntimeContentPackReady, .hxc_payload.hxc_RuntimeContentPackReady.hxc_registry = hxc_l_tmp_managed_class_result_n319 }.hxc_tag == hxc_caxecraft_content_RuntimeContentPackResult_RuntimeContentPackReady ? (const void *)(struct hxc_caxecraft_content_RuntimeContentPackResult){ .hxc_tag = hxc_caxecraft_content_RuntimeContentPackResult_RuntimeContentPackReady, .hxc_payload.hxc_RuntimeContentPackReady.hxc_registry = hxc_l_tmp_managed_class_result_n319 }.hxc_payload.hxc_RuntimeContentPackReady.hxc_registry : NULL;
    if (hxc_string_release(&hxc_l_reserved_h4c644f20c823) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_reserved_h9f1dd188cce6) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_defaultAquatic) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_air) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_manifestId) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_logicalPath) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_packId) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n4) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_optional_a967a598_destroy(&hxc_l_tmp_object_storage_n2.hxc_failure);
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return (struct hxc_caxecraft_content_RuntimeContentPackResult){ .hxc_tag = hxc_caxecraft_content_RuntimeContentPackResult_RuntimeContentPackReady, .hxc_payload.hxc_RuntimeContentPackReady.hxc_registry = hxc_l_tmp_managed_class_result_n319 };
  }
  struct hxc_caxecraft_content_RuntimeContentPackResult hxc_l_tmp_call_result_n299 = hxc_caxecraft_content_RuntimeContentPack_rejected(hxc_l_reader);
  hxc_l_gc_roots[164] = hxc_l_tmp_call_result_n299.hxc_tag == hxc_caxecraft_content_RuntimeContentPackResult_RuntimeContentPackReady ? (const void *)hxc_l_tmp_call_result_n299.hxc_payload.hxc_RuntimeContentPackReady.hxc_registry : NULL;
  if (hxc_string_release(&hxc_l_reserved_h4c644f20c823) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_string_release(&hxc_l_reserved_h9f1dd188cce6) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_string_release(&hxc_l_defaultAquatic) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_string_release(&hxc_l_air) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_string_release(&hxc_l_manifestId) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_string_release(&hxc_l_logicalPath) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_string_release(&hxc_l_packId) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n4) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_optional_a967a598_destroy(&hxc_l_tmp_object_storage_n2.hxc_failure);
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return hxc_l_tmp_call_result_n299;
}

struct hxc_caxecraft_content_RuntimeContentPack_RuntimeItemDefinition *hxc_caxecraft_content_RuntimeContentPack_findItemDefinition(struct hxc_array_ref *hxc_l_values, hxc_string hxc_l_id)
{
  const void *volatile hxc_l_gc_roots[5] = { NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_values;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 5, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_g = 0;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n0 = hxc_l_g;
    int32_t hxc_l_tmp_array_length_result_n1;
    if (hxc_array_ref_length(hxc_l_values, &hxc_l_tmp_array_length_result_n1) != HXC_STATUS_OK)
    {
      abort();
    }
    if (!(hxc_l_tmp_load_result_n0 < hxc_l_tmp_array_length_result_n1))
    {
      break;
    }
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeItemDefinition *hxc_l_tmp_array_get_result_n3;
    if (hxc_array_ref_get_copy(hxc_l_values, (size_t)hxc_l_g, &hxc_l_tmp_array_get_result_n3) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_array_get_result_n3;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeItemDefinition *hxc_l_value = hxc_l_tmp_array_get_result_n3;
    hxc_l_g = hxc_i32_add_wrapping(hxc_l_g, 1);
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeItemDefinition *hxc_l_tmp_load_result_n5 = hxc_l_value;
    hxc_l_gc_roots[2] = (const void *)hxc_l_tmp_load_result_n5;
    if (hxc_l_tmp_load_result_n5 == NULL)
    {
      abort();
    }
    hxc_string hxc_l_tmp_class_field_load_result_n6 = (*hxc_l_tmp_load_result_n5).hxc_base.hxc_id;
    bool hxc_l_tmp_string_equality_result_n4 = hxc_l_tmp_class_field_load_result_n6.data == NULL || hxc_l_id.data == NULL ? hxc_l_tmp_class_field_load_result_n6.data == hxc_l_id.data : hxc_l_tmp_class_field_load_result_n6.byte_length == hxc_l_id.byte_length && (hxc_l_tmp_class_field_load_result_n6.byte_length == 0 || memcmp(hxc_l_tmp_class_field_load_result_n6.data, hxc_l_id.data, hxc_l_tmp_class_field_load_result_n6.byte_length) == 0);
    if (hxc_l_tmp_string_equality_result_n4)
    {
      hxc_l_gc_roots[4] = (const void *)hxc_l_value;
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return hxc_l_value;
    }
  }
  hxc_l_gc_roots[3] = (const void *)NULL;
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return NULL;
}

struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectDefinition *hxc_caxecraft_content_RuntimeContentPack_findStatefulObjectDefinition(struct hxc_array_ref *hxc_l_values, hxc_string hxc_l_id)
{
  const void *volatile hxc_l_gc_roots[5] = { NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_values;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 5, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_g = 0;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n0 = hxc_l_g;
    int32_t hxc_l_tmp_array_length_result_n1;
    if (hxc_array_ref_length(hxc_l_values, &hxc_l_tmp_array_length_result_n1) != HXC_STATUS_OK)
    {
      abort();
    }
    if (!(hxc_l_tmp_load_result_n0 < hxc_l_tmp_array_length_result_n1))
    {
      break;
    }
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectDefinition *hxc_l_tmp_array_get_result_n3;
    if (hxc_array_ref_get_copy(hxc_l_values, (size_t)hxc_l_g, &hxc_l_tmp_array_get_result_n3) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_array_get_result_n3;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectDefinition *hxc_l_value = hxc_l_tmp_array_get_result_n3;
    hxc_l_g = hxc_i32_add_wrapping(hxc_l_g, 1);
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectDefinition *hxc_l_tmp_load_result_n5 = hxc_l_value;
    hxc_l_gc_roots[2] = (const void *)hxc_l_tmp_load_result_n5;
    if (hxc_l_tmp_load_result_n5 == NULL)
    {
      abort();
    }
    hxc_string hxc_l_tmp_class_field_load_result_n6 = (*hxc_l_tmp_load_result_n5).hxc_base.hxc_id;
    bool hxc_l_tmp_string_equality_result_n4 = hxc_l_tmp_class_field_load_result_n6.data == NULL || hxc_l_id.data == NULL ? hxc_l_tmp_class_field_load_result_n6.data == hxc_l_id.data : hxc_l_tmp_class_field_load_result_n6.byte_length == hxc_l_id.byte_length && (hxc_l_tmp_class_field_load_result_n6.byte_length == 0 || memcmp(hxc_l_tmp_class_field_load_result_n6.data, hxc_l_id.data, hxc_l_tmp_class_field_load_result_n6.byte_length) == 0);
    if (hxc_l_tmp_string_equality_result_n4)
    {
      hxc_l_gc_roots[4] = (const void *)hxc_l_value;
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return hxc_l_value;
    }
  }
  hxc_l_gc_roots[3] = (const void *)NULL;
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return NULL;
}

enum hxc_caxecraft_content_RuntimeItemUseProfile hxc_caxecraft_content_RuntimeContentPack_itemUse(hxc_string hxc_l_value)
{
  bool hxc_l_tmp_string_equality_result_n1 = hxc_l_value.data != NULL && (hxc_l_value.byte_length == (hxc_string){ (const uint8_t *)"consume-one-heart", 17, true, NULL }.byte_length && (hxc_l_value.byte_length == 0 || memcmp(hxc_l_value.data, (hxc_string){ (const uint8_t *)"consume-one-heart", 17, true, NULL }.data, hxc_l_value.byte_length) == 0));
  if (hxc_l_tmp_string_equality_result_n1)
  {
    return hxc_caxecraft_content_RuntimeItemUseProfile_ConsumeOneHeart;
  }
  bool hxc_l_tmp_string_equality_result_n2 = hxc_l_value.data != NULL && (hxc_l_value.byte_length == (hxc_string){ (const uint8_t *)"equip-aquatic", 13, true, NULL }.byte_length && (hxc_l_value.byte_length == 0 || memcmp(hxc_l_value.data, (hxc_string){ (const uint8_t *)"equip-aquatic", 13, true, NULL }.data, hxc_l_value.byte_length) == 0));
  if (hxc_l_tmp_string_equality_result_n2)
  {
    return hxc_caxecraft_content_RuntimeItemUseProfile_EquipAquatic;
  }
  bool hxc_l_tmp_string_equality_result_n3 = hxc_l_value.data != NULL && (hxc_l_value.byte_length == (hxc_string){ (const uint8_t *)"haxeforge-tool", 14, true, NULL }.byte_length && (hxc_l_value.byte_length == 0 || memcmp(hxc_l_value.data, (hxc_string){ (const uint8_t *)"haxeforge-tool", 14, true, NULL }.data, hxc_l_value.byte_length) == 0));
  if (hxc_l_tmp_string_equality_result_n3)
  {
    return hxc_caxecraft_content_RuntimeItemUseProfile_HaxeforgeTool;
  }
  bool hxc_l_tmp_string_equality_result_n4 = hxc_l_value.data != NULL && (hxc_l_value.byte_length == (hxc_string){ (const uint8_t *)"light-source", 12, true, NULL }.byte_length && (hxc_l_value.byte_length == 0 || memcmp(hxc_l_value.data, (hxc_string){ (const uint8_t *)"light-source", 12, true, NULL }.data, hxc_l_value.byte_length) == 0));
  if (hxc_l_tmp_string_equality_result_n4)
  {
    return hxc_caxecraft_content_RuntimeItemUseProfile_LightSource;
  }
  bool hxc_l_tmp_string_equality_result_n5 = hxc_l_value.data != NULL && (hxc_l_value.byte_length == (hxc_string){ (const uint8_t *)"melee-sword", 11, true, NULL }.byte_length && (hxc_l_value.byte_length == 0 || memcmp(hxc_l_value.data, (hxc_string){ (const uint8_t *)"melee-sword", 11, true, NULL }.data, hxc_l_value.byte_length) == 0));
  if (hxc_l_tmp_string_equality_result_n5)
  {
    return hxc_caxecraft_content_RuntimeItemUseProfile_MeleeSword;
  }
  bool hxc_l_tmp_string_equality_result_n6 = hxc_l_value.data != NULL && (hxc_l_value.byte_length == (hxc_string){ (const uint8_t *)"place-block", 11, true, NULL }.byte_length && (hxc_l_value.byte_length == 0 || memcmp(hxc_l_value.data, (hxc_string){ (const uint8_t *)"place-block", 11, true, NULL }.data, hxc_l_value.byte_length) == 0));
  if (!hxc_l_tmp_string_equality_result_n6)
  {
    return hxc_caxecraft_content_RuntimeItemUseProfile_NoItemUse;
  }
  return hxc_caxecraft_content_RuntimeItemUseProfile_PlaceBlock;
}

hxc_string hxc_caxecraft_content_RuntimeContentPack_kindOf(struct hxc_array_ref *hxc_l_kinds, hxc_string hxc_l_id)
{
  const void *volatile hxc_l_gc_roots[4] = { NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_kinds;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 4, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_returned_string_owner_n5 = { 0 };
  int32_t hxc_l_g = 0;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n0 = hxc_l_g;
    int32_t hxc_l_tmp_array_length_result_n1;
    if (hxc_array_ref_length(hxc_l_kinds, &hxc_l_tmp_array_length_result_n1) != HXC_STATUS_OK)
    {
      abort();
    }
    if (!(hxc_l_tmp_load_result_n0 < hxc_l_tmp_array_length_result_n1))
    {
      break;
    }
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeKindId *hxc_l_tmp_array_get_result_n3;
    if (hxc_array_ref_get_copy(hxc_l_kinds, (size_t)hxc_l_g, &hxc_l_tmp_array_get_result_n3) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_array_get_result_n3;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeKindId *hxc_l_entry = hxc_l_tmp_array_get_result_n3;
    hxc_l_g = hxc_i32_add_wrapping(hxc_l_g, 1);
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeKindId *hxc_l_tmp_load_result_n5 = hxc_l_entry;
    hxc_l_gc_roots[2] = (const void *)hxc_l_tmp_load_result_n5;
    if (hxc_l_tmp_load_result_n5 == NULL)
    {
      abort();
    }
    hxc_string hxc_l_tmp_class_field_load_result_n6 = (*hxc_l_tmp_load_result_n5).hxc_id;
    bool hxc_l_tmp_string_equality_result_n4 = hxc_l_tmp_class_field_load_result_n6.data == NULL || hxc_l_id.data == NULL ? hxc_l_tmp_class_field_load_result_n6.data == hxc_l_id.data : hxc_l_tmp_class_field_load_result_n6.byte_length == hxc_l_id.byte_length && (hxc_l_tmp_class_field_load_result_n6.byte_length == 0 || memcmp(hxc_l_tmp_class_field_load_result_n6.data, hxc_l_id.data, hxc_l_tmp_class_field_load_result_n6.byte_length) == 0);
    if (hxc_l_tmp_string_equality_result_n4)
    {
      struct hxc_caxecraft_content_RuntimeContentPack_RuntimeKindId *hxc_l_tmp_load_result_n9 = hxc_l_entry;
      hxc_l_gc_roots[3] = (const void *)hxc_l_tmp_load_result_n9;
      if (hxc_l_tmp_load_result_n9 == NULL)
      {
        abort();
      }
      hxc_string hxc_l_tmp_class_field_load_result_n10 = (*hxc_l_tmp_load_result_n9).hxc_kind;
      hxc_l_tmp_returned_string_owner_n5 = hxc_l_tmp_class_field_load_result_n10;
      if (hxc_string_retain(hxc_l_tmp_returned_string_owner_n5) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return hxc_l_tmp_returned_string_owner_n5;
    }
  }
  hxc_string hxc_l_tmp_returned_string_owner_n6 = (hxc_string){ (const uint8_t *)"", 0, true, NULL };
  if (hxc_string_retain(hxc_l_tmp_returned_string_owner_n6) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return hxc_l_tmp_returned_string_owner_n6;
}

struct hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference hxc_caxecraft_content_RuntimeContentPack_optionalReference(struct hxc_caxecraft_content_LocatedOptionalString hxc_l_value)
{
  const void *volatile hxc_l_gc_roots[4] = { NULL, NULL, NULL, NULL };
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 4, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  bool hxc_l_tmp_string_null_equality_result_n1 = hxc_l_value.hxc_value.data == NULL;
  if (!hxc_l_tmp_string_null_equality_result_n1)
  {
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_tmp_managed_class_result_n6 = NULL;
    if (hxc_gc_allocate(&hxc_program_gc, &hxc_caxecraft_content_RuntimeContentPack_RuntimeReference_descriptor, (void **)&hxc_l_tmp_managed_class_result_n6) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_managed_class_result_n6;
    hxc_compiler_constructor_caxecraft_content_RuntimeContentPack_RuntimeReference(hxc_l_tmp_managed_class_result_n6, hxc_l_value.hxc_value, hxc_l_value.hxc_line, hxc_l_value.hxc_column);
    hxc_l_gc_roots[2] = (const void *)hxc_l_tmp_managed_class_result_n6;
    hxc_l_gc_roots[3] = (struct hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference){ .hxc_tag = hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference_RuntimeReferenceReady, .hxc_payload.hxc_RuntimeReferenceReady.hxc_reference = hxc_l_tmp_managed_class_result_n6 }.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference_RuntimeReferenceReady ? (const void *)(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference){ .hxc_tag = hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference_RuntimeReferenceReady, .hxc_payload.hxc_RuntimeReferenceReady.hxc_reference = hxc_l_tmp_managed_class_result_n6 }.hxc_payload.hxc_RuntimeReferenceReady.hxc_reference : NULL;
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return (struct hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference){ .hxc_tag = hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference_RuntimeReferenceReady, .hxc_payload.hxc_RuntimeReferenceReady.hxc_reference = hxc_l_tmp_managed_class_result_n6 };
  }
  hxc_l_gc_roots[0] = (struct hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference){ .hxc_tag = hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference_NoRuntimeReference }.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference_RuntimeReferenceReady ? (const void *)(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference){ .hxc_tag = hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference_NoRuntimeReference }.hxc_payload.hxc_RuntimeReferenceReady.hxc_reference : NULL;
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return (struct hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference){ .hxc_tag = hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference_NoRuntimeReference };
}

struct hxc_caxecraft_content_RuntimePresentation *hxc_caxecraft_content_RuntimeContentPack_readActorPresentation(struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_reader, struct hxc_caxecraft_content_ContentJsonNode *hxc_l_node, hxc_string hxc_l_path, struct hxc_caxecraft_content_RuntimeAssetInventory *hxc_l_assets)
{
  const void *volatile hxc_l_gc_roots[3] = { NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_node;
  hxc_l_gc_roots[1] = (const void *)hxc_l_assets;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 3, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  struct hxc_caxecraft_content_RuntimePresentation *hxc_l_tmp_call_result_n0 = hxc_caxecraft_content_RuntimeContentPack_readPresentation(hxc_l_reader, hxc_l_node, hxc_l_path, hxc_l_assets);
  hxc_l_gc_roots[2] = (const void *)hxc_l_tmp_call_result_n0;
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return hxc_l_tmp_call_result_n0;
}

struct hxc_array_ref *hxc_caxecraft_content_RuntimeContentPack_readAquaticProfiles(struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_reader, struct hxc_caxecraft_content_ContentJsonNode *hxc_l_node)
{
  const void *volatile hxc_l_gc_roots[45] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_node;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 45, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_string_concat_left_owner_n10 = { 0 };
  struct hxc_array_ref *hxc_l_tmp_instance_call_argument_2_owner_n12 = { 0 };
  hxc_string hxc_l_id = { 0 };
  hxc_string hxc_l_tmp_static_call_argument_2_owner_n16 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n18 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n20 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n22 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n24 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n26 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n28 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n30 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n32 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n34 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n36 = { 0 };
  hxc_string hxc_l_path = { 0 };
  hxc_string hxc_l_tmp_string_concat_right_owner_n9 = { 0 };
  if (hxc_l_reader == NULL)
  {
    abort();
  }
  struct hxc_array_ref *hxc_l_tmp_instance_call_result_n0 = hxc_caxecraft_content_RuntimeSchemaReader_array(hxc_l_reader, hxc_l_node, (hxc_string){ (const uint8_t *)"aquaticProfiles", 15, true, NULL }, 0, 128);
  hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_instance_call_result_n0;
  struct hxc_array_ref *hxc_l_values = hxc_l_tmp_instance_call_result_n0;
  hxc_l_gc_roots[2] = (const void *)hxc_l_values;
  hxc_l_gc_roots[3] = (const void *)NULL;
  bool hxc_l_tmp_array_reference_equality_result_n3 = hxc_l_values == NULL;
  if (hxc_l_tmp_array_reference_equality_result_n3)
  {
    hxc_l_gc_roots[4] = (const void *)NULL;
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return NULL;
  }
  struct hxc_array_ref *hxc_l_tmp_array_create_result_n3 = NULL;
  if (hxc_gc_allocate(&hxc_program_gc, &hxc_array_9ab8d331_descriptor, (void **)&hxc_l_tmp_array_create_result_n3) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_array_ref_init_in_place(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeAquaticDefinition *), _Alignof(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeAquaticDefinition *), NULL, NULL, NULL, NULL }, hxc_l_tmp_array_create_result_n3) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_gc_roots[5] = (const void *)hxc_l_tmp_array_create_result_n3;
  struct hxc_array_ref *hxc_l_result = hxc_l_tmp_array_create_result_n3;
  int32_t hxc_l_g = 0;
  hxc_l_gc_roots[6] = (const void *)hxc_l_values;
  int32_t hxc_l_tmp_array_length_result_n5;
  if (hxc_array_ref_length(hxc_l_values, &hxc_l_tmp_array_length_result_n5) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_g1 = hxc_l_tmp_array_length_result_n5;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n6 = hxc_l_g;
    if (!(hxc_l_tmp_load_result_n6 < hxc_l_g1))
    {
      break;
    }
    int32_t hxc_l_tmp_increment_load_result_n8 = hxc_l_g;
    hxc_l_g = hxc_i32_add_wrapping(hxc_l_tmp_increment_load_result_n8, 1);
    int32_t hxc_l_index = hxc_l_tmp_increment_load_result_n8;
    hxc_string hxc_l_tmp_std_string_int_result_n10 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_from_int32(hxc_l_index, hxc_default_allocator(), &hxc_l_tmp_std_string_int_result_n10) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_string_concat_right_owner_n9 = hxc_l_tmp_std_string_int_result_n10;
    hxc_string hxc_l_tmp_string_concat_result_n12 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref((hxc_string){ (const uint8_t *)"aquaticProfiles[", 16, true, NULL }, hxc_l_tmp_string_concat_right_owner_n9, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n12) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_string_concat_left_owner_n10 = hxc_l_tmp_string_concat_result_n12;
    hxc_string hxc_l_tmp_string_concat_result_n14 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_tmp_string_concat_left_owner_n10, (hxc_string){ (const uint8_t *)"]", 1, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n14) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_path = hxc_l_tmp_string_concat_result_n14;
    struct hxc_array_ref *hxc_l_tmp_load_result_n15 = hxc_l_values;
    hxc_l_gc_roots[7] = (const void *)hxc_l_tmp_load_result_n15;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_array_get_result_n17;
    if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n15, (size_t)hxc_l_index, &hxc_l_tmp_array_get_result_n17) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[8] = (const void *)hxc_l_tmp_array_get_result_n17;
    hxc_string hxc_l_tmp_load_result_n18 = hxc_l_path;
    struct hxc_array_ref *hxc_l_tmp_array_create_result_n19 = NULL;
    if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(hxc_string), _Alignof(hxc_string), NULL, hxc_array_87af1a2c_element_copy, hxc_array_87af1a2c_element_assign, hxc_array_87af1a2c_element_destroy }, &hxc_l_tmp_array_create_result_n19) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n19->value, &(hxc_string){ (const uint8_t *)"id", 2, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n19->value, &(hxc_string){ (const uint8_t *)"maximumBreathTicks", 18, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n19->value, &(hxc_string){ (const uint8_t *)"breathRecoveryPerTick", 21, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n19->value, &(hxc_string){ (const uint8_t *)"horizontalControlMilli", 22, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n19->value, &(hxc_string){ (const uint8_t *)"ascentAccelerationMilli", 23, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n19->value, &(hxc_string){ (const uint8_t *)"descentAccelerationMilli", 24, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n19->value, &(hxc_string){ (const uint8_t *)"buoyancyAccelerationMilli", 25, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n19->value, &(hxc_string){ (const uint8_t *)"dragPerTickMilli", 16, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n19->value, &(hxc_string){ (const uint8_t *)"drowningIntervalTicks", 21, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n19->value, &(hxc_string){ (const uint8_t *)"underwaterMining", 16, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n19->value, &(hxc_string){ (const uint8_t *)"coldProtection", 14, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_instance_call_argument_2_owner_n12 = hxc_l_tmp_array_create_result_n19;
    struct hxc_array_ref *hxc_l_tmp_instance_call_result_n21 = hxc_caxecraft_content_RuntimeSchemaReader_object(hxc_l_reader, hxc_l_tmp_array_get_result_n17, hxc_l_tmp_load_result_n18, hxc_l_tmp_instance_call_argument_2_owner_n12);
    hxc_l_gc_roots[9] = (const void *)hxc_l_tmp_instance_call_result_n21;
    struct hxc_array_ref *hxc_l_fields = hxc_l_tmp_instance_call_result_n21;
    hxc_l_gc_roots[10] = (const void *)hxc_l_fields;
    hxc_l_gc_roots[11] = (const void *)NULL;
    bool hxc_l_tmp_array_reference_equality_result_n13 = hxc_l_fields == NULL;
    if (hxc_l_tmp_array_reference_equality_result_n13)
    {
      hxc_l_gc_roots[13] = (const void *)NULL;
      if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n12) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_path) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n10) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n9) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return NULL;
    }
    hxc_l_gc_roots[14] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n25 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"id", 2, true, NULL });
    hxc_l_gc_roots[15] = (const void *)hxc_l_tmp_instance_call_result_n25;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_idNode = hxc_l_tmp_instance_call_result_n25;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_load_result_n26 = hxc_l_idNode;
    hxc_l_gc_roots[16] = (const void *)hxc_l_tmp_load_result_n26;
    hxc_string hxc_l_tmp_string_concat_result_n28 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".id", 3, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n28) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_static_call_argument_2_owner_n16 = hxc_l_tmp_string_concat_result_n28;
    hxc_string hxc_l_tmp_call_result_n30 = hxc_caxecraft_content_RuntimeContentPack_readContentId(hxc_l_reader, hxc_l_tmp_load_result_n26, hxc_l_tmp_static_call_argument_2_owner_n16);
    hxc_l_id = hxc_l_tmp_call_result_n30;
    hxc_l_gc_roots[17] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n32 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"maximumBreathTicks", 18, true, NULL });
    hxc_l_gc_roots[18] = (const void *)hxc_l_tmp_instance_call_result_n32;
    hxc_string hxc_l_tmp_string_concat_result_n34 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".maximumBreathTicks", 19, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n34) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_instance_call_argument_1_owner_n18 = hxc_l_tmp_string_concat_result_n34;
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_instance_call_result_n36 = hxc_caxecraft_content_RuntimeSchemaReader_integer(hxc_l_reader, hxc_l_tmp_instance_call_result_n32, hxc_l_tmp_instance_call_argument_1_owner_n18, 1, 12000);
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_maximumBreath = hxc_l_tmp_instance_call_result_n36;
    hxc_l_gc_roots[19] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n38 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"breathRecoveryPerTick", 21, true, NULL });
    hxc_l_gc_roots[20] = (const void *)hxc_l_tmp_instance_call_result_n38;
    hxc_string hxc_l_tmp_string_concat_result_n40 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".breathRecoveryPerTick", 22, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n40) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_instance_call_argument_1_owner_n20 = hxc_l_tmp_string_concat_result_n40;
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_instance_call_result_n42 = hxc_caxecraft_content_RuntimeSchemaReader_integer(hxc_l_reader, hxc_l_tmp_instance_call_result_n38, hxc_l_tmp_instance_call_argument_1_owner_n20, 1, 120);
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_recovery = hxc_l_tmp_instance_call_result_n42;
    hxc_l_gc_roots[21] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n44 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"horizontalControlMilli", 22, true, NULL });
    hxc_l_gc_roots[22] = (const void *)hxc_l_tmp_instance_call_result_n44;
    hxc_string hxc_l_tmp_string_concat_result_n46 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".horizontalControlMilli", 23, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n46) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_instance_call_argument_1_owner_n22 = hxc_l_tmp_string_concat_result_n46;
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_instance_call_result_n48 = hxc_caxecraft_content_RuntimeSchemaReader_integer(hxc_l_reader, hxc_l_tmp_instance_call_result_n44, hxc_l_tmp_instance_call_argument_1_owner_n22, 0, 1000);
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_horizontal = hxc_l_tmp_instance_call_result_n48;
    hxc_l_gc_roots[23] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n50 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"ascentAccelerationMilli", 23, true, NULL });
    hxc_l_gc_roots[24] = (const void *)hxc_l_tmp_instance_call_result_n50;
    hxc_string hxc_l_tmp_string_concat_result_n52 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".ascentAccelerationMilli", 24, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n52) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_instance_call_argument_1_owner_n24 = hxc_l_tmp_string_concat_result_n52;
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_instance_call_result_n54 = hxc_caxecraft_content_RuntimeSchemaReader_integer(hxc_l_reader, hxc_l_tmp_instance_call_result_n50, hxc_l_tmp_instance_call_argument_1_owner_n24, 0, 40000);
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_ascent = hxc_l_tmp_instance_call_result_n54;
    hxc_l_gc_roots[25] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n56 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"descentAccelerationMilli", 24, true, NULL });
    hxc_l_gc_roots[26] = (const void *)hxc_l_tmp_instance_call_result_n56;
    hxc_string hxc_l_tmp_string_concat_result_n58 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".descentAccelerationMilli", 25, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n58) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_instance_call_argument_1_owner_n26 = hxc_l_tmp_string_concat_result_n58;
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_instance_call_result_n60 = hxc_caxecraft_content_RuntimeSchemaReader_integer(hxc_l_reader, hxc_l_tmp_instance_call_result_n56, hxc_l_tmp_instance_call_argument_1_owner_n26, 0, 40000);
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_descent = hxc_l_tmp_instance_call_result_n60;
    hxc_l_gc_roots[27] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n62 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"buoyancyAccelerationMilli", 25, true, NULL });
    hxc_l_gc_roots[28] = (const void *)hxc_l_tmp_instance_call_result_n62;
    hxc_string hxc_l_tmp_string_concat_result_n64 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".buoyancyAccelerationMilli", 26, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n64) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_instance_call_argument_1_owner_n28 = hxc_l_tmp_string_concat_result_n64;
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_instance_call_result_n66 = hxc_caxecraft_content_RuntimeSchemaReader_integer(hxc_l_reader, hxc_l_tmp_instance_call_result_n62, hxc_l_tmp_instance_call_argument_1_owner_n28, 0, 30000);
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_buoyancy = hxc_l_tmp_instance_call_result_n66;
    hxc_l_gc_roots[29] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n68 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"dragPerTickMilli", 16, true, NULL });
    hxc_l_gc_roots[30] = (const void *)hxc_l_tmp_instance_call_result_n68;
    hxc_string hxc_l_tmp_string_concat_result_n70 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".dragPerTickMilli", 17, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n70) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_instance_call_argument_1_owner_n30 = hxc_l_tmp_string_concat_result_n70;
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_instance_call_result_n72 = hxc_caxecraft_content_RuntimeSchemaReader_integer(hxc_l_reader, hxc_l_tmp_instance_call_result_n68, hxc_l_tmp_instance_call_argument_1_owner_n30, 0, 900);
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_drag = hxc_l_tmp_instance_call_result_n72;
    hxc_l_gc_roots[31] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n74 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"drowningIntervalTicks", 21, true, NULL });
    hxc_l_gc_roots[32] = (const void *)hxc_l_tmp_instance_call_result_n74;
    hxc_string hxc_l_tmp_string_concat_result_n76 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".drowningIntervalTicks", 22, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n76) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_instance_call_argument_1_owner_n32 = hxc_l_tmp_string_concat_result_n76;
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_instance_call_result_n78 = hxc_caxecraft_content_RuntimeSchemaReader_integer(hxc_l_reader, hxc_l_tmp_instance_call_result_n74, hxc_l_tmp_instance_call_argument_1_owner_n32, 1, 1200);
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_drowning = hxc_l_tmp_instance_call_result_n78;
    hxc_l_gc_roots[33] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n80 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"underwaterMining", 16, true, NULL });
    hxc_l_gc_roots[34] = (const void *)hxc_l_tmp_instance_call_result_n80;
    hxc_string hxc_l_tmp_string_concat_result_n82 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".underwaterMining", 17, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n82) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_instance_call_argument_1_owner_n34 = hxc_l_tmp_string_concat_result_n82;
    struct hxc_optional_value_hc2f19e60157e hxc_l_tmp_instance_call_result_n84 = hxc_caxecraft_content_RuntimeSchemaReader_boolean(hxc_l_reader, hxc_l_tmp_instance_call_result_n80, hxc_l_tmp_instance_call_argument_1_owner_n34);
    struct hxc_optional_value_hc2f19e60157e hxc_l_mining = hxc_l_tmp_instance_call_result_n84;
    hxc_l_gc_roots[35] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n86 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"coldProtection", 14, true, NULL });
    hxc_l_gc_roots[36] = (const void *)hxc_l_tmp_instance_call_result_n86;
    hxc_string hxc_l_tmp_string_concat_result_n88 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".coldProtection", 15, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n88) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_instance_call_argument_1_owner_n36 = hxc_l_tmp_string_concat_result_n88;
    struct hxc_optional_value_hc2f19e60157e hxc_l_tmp_instance_call_result_n90 = hxc_caxecraft_content_RuntimeSchemaReader_boolean(hxc_l_reader, hxc_l_tmp_instance_call_result_n86, hxc_l_tmp_instance_call_argument_1_owner_n36);
    struct hxc_optional_value_hc2f19e60157e hxc_l_cold = hxc_l_tmp_instance_call_result_n90;
    struct hxc_optional_caxecraft_content_RuntimeSchemaDiagnostic hxc_l_tmp_class_field_load_result_n91 = (*hxc_l_reader).hxc_failure;
    bool hxc_l_tmp_short_circuit_result_n37 = hxc_l_tmp_class_field_load_result_n91.hxc_has_value;
    if (!hxc_l_tmp_class_field_load_result_n91.hxc_has_value)
    {
      bool hxc_l_tmp_string_null_equality_result_n38 = hxc_l_id.data == NULL;
      hxc_l_tmp_short_circuit_result_n37 = hxc_l_tmp_string_null_equality_result_n38;
    }
    bool hxc_l_tmp_short_circuit_load_result_n94 = hxc_l_tmp_short_circuit_result_n37;
    bool hxc_l_tmp_short_circuit_result_n39 = hxc_l_tmp_short_circuit_load_result_n94;
    if (!hxc_l_tmp_short_circuit_load_result_n94)
    {
      hxc_l_tmp_short_circuit_result_n39 = !hxc_l_maximumBreath.hxc_has_value;
    }
    bool hxc_l_tmp_short_circuit_load_result_n96 = hxc_l_tmp_short_circuit_result_n39;
    bool hxc_l_tmp_short_circuit_result_n40 = hxc_l_tmp_short_circuit_load_result_n96;
    if (!hxc_l_tmp_short_circuit_load_result_n96)
    {
      hxc_l_tmp_short_circuit_result_n40 = !hxc_l_recovery.hxc_has_value;
    }
    bool hxc_l_tmp_short_circuit_load_result_n98 = hxc_l_tmp_short_circuit_result_n40;
    bool hxc_l_tmp_short_circuit_result_n41 = hxc_l_tmp_short_circuit_load_result_n98;
    if (!hxc_l_tmp_short_circuit_load_result_n98)
    {
      hxc_l_tmp_short_circuit_result_n41 = !hxc_l_horizontal.hxc_has_value;
    }
    bool hxc_l_tmp_short_circuit_load_result_n100 = hxc_l_tmp_short_circuit_result_n41;
    bool hxc_l_tmp_short_circuit_result_n42 = hxc_l_tmp_short_circuit_load_result_n100;
    if (!hxc_l_tmp_short_circuit_load_result_n100)
    {
      hxc_l_tmp_short_circuit_result_n42 = !hxc_l_ascent.hxc_has_value;
    }
    bool hxc_l_tmp_short_circuit_load_result_n102 = hxc_l_tmp_short_circuit_result_n42;
    bool hxc_l_tmp_short_circuit_result_n43 = hxc_l_tmp_short_circuit_load_result_n102;
    if (!hxc_l_tmp_short_circuit_load_result_n102)
    {
      hxc_l_tmp_short_circuit_result_n43 = !hxc_l_descent.hxc_has_value;
    }
    bool hxc_l_tmp_short_circuit_load_result_n104 = hxc_l_tmp_short_circuit_result_n43;
    bool hxc_l_tmp_short_circuit_result_n44 = hxc_l_tmp_short_circuit_load_result_n104;
    if (!hxc_l_tmp_short_circuit_load_result_n104)
    {
      hxc_l_tmp_short_circuit_result_n44 = !hxc_l_buoyancy.hxc_has_value;
    }
    bool hxc_l_tmp_short_circuit_load_result_n106 = hxc_l_tmp_short_circuit_result_n44;
    bool hxc_l_tmp_short_circuit_result_n45 = hxc_l_tmp_short_circuit_load_result_n106;
    if (!hxc_l_tmp_short_circuit_load_result_n106)
    {
      hxc_l_tmp_short_circuit_result_n45 = !hxc_l_drag.hxc_has_value;
    }
    bool hxc_l_tmp_short_circuit_load_result_n108 = hxc_l_tmp_short_circuit_result_n45;
    bool hxc_l_tmp_short_circuit_result_n46 = hxc_l_tmp_short_circuit_load_result_n108;
    if (!hxc_l_tmp_short_circuit_load_result_n108)
    {
      hxc_l_tmp_short_circuit_result_n46 = !hxc_l_drowning.hxc_has_value;
    }
    bool hxc_l_tmp_short_circuit_load_result_n110 = hxc_l_tmp_short_circuit_result_n46;
    bool hxc_l_tmp_short_circuit_result_n47 = hxc_l_tmp_short_circuit_load_result_n110;
    if (!hxc_l_tmp_short_circuit_load_result_n110)
    {
      hxc_l_tmp_short_circuit_result_n47 = !hxc_l_mining.hxc_has_value;
    }
    bool hxc_l_tmp_short_circuit_load_result_n112 = hxc_l_tmp_short_circuit_result_n47;
    bool hxc_l_tmp_short_circuit_result_n48 = hxc_l_tmp_short_circuit_load_result_n112;
    if (!hxc_l_tmp_short_circuit_load_result_n112)
    {
      hxc_l_tmp_short_circuit_result_n48 = !hxc_l_cold.hxc_has_value;
    }
    if (hxc_l_tmp_short_circuit_result_n48)
    {
      hxc_l_gc_roots[37] = (const void *)NULL;
      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n36) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n34) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n32) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n30) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n28) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n26) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n24) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n22) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n20) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n18) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_id) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n16) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n12) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_path) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n10) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n9) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return NULL;
    }
    struct hxc_array_ref *hxc_l_tmp_load_result_n115 = hxc_l_result;
    hxc_l_gc_roots[38] = (const void *)hxc_l_tmp_load_result_n115;
    hxc_string hxc_l_tmp_load_result_n116 = hxc_l_id;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_load_result_n117 = hxc_l_idNode;
    hxc_l_gc_roots[39] = (const void *)hxc_l_tmp_load_result_n117;
    if (hxc_l_tmp_load_result_n117 == NULL)
    {
      abort();
    }
    int32_t hxc_l_tmp_class_field_load_result_n118 = (*hxc_l_tmp_load_result_n117).hxc_line;
    hxc_l_gc_roots[40] = (const void *)hxc_l_idNode;
    int32_t hxc_l_tmp_class_field_load_result_n120 = (*hxc_l_idNode).hxc_column;
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_load_result_n121 = hxc_l_maximumBreath;
    if (!hxc_l_tmp_load_result_n121.hxc_has_value)
    {
      abort();
    }
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_load_result_n123 = hxc_l_recovery;
    if (!hxc_l_tmp_load_result_n123.hxc_has_value)
    {
      abort();
    }
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_load_result_n125 = hxc_l_horizontal;
    if (!hxc_l_tmp_load_result_n125.hxc_has_value)
    {
      abort();
    }
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_load_result_n127 = hxc_l_ascent;
    if (!hxc_l_tmp_load_result_n127.hxc_has_value)
    {
      abort();
    }
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_load_result_n129 = hxc_l_descent;
    if (!hxc_l_tmp_load_result_n129.hxc_has_value)
    {
      abort();
    }
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_load_result_n131 = hxc_l_buoyancy;
    if (!hxc_l_tmp_load_result_n131.hxc_has_value)
    {
      abort();
    }
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_load_result_n133 = hxc_l_drag;
    if (!hxc_l_tmp_load_result_n133.hxc_has_value)
    {
      abort();
    }
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_load_result_n135 = hxc_l_drowning;
    if (!hxc_l_tmp_load_result_n135.hxc_has_value)
    {
      abort();
    }
    struct hxc_optional_value_hc2f19e60157e hxc_l_tmp_load_result_n137 = hxc_l_mining;
    if (!hxc_l_tmp_load_result_n137.hxc_has_value)
    {
      abort();
    }
    struct hxc_optional_value_hc2f19e60157e hxc_l_tmp_load_result_n139 = hxc_l_cold;
    if (!hxc_l_tmp_load_result_n139.hxc_has_value)
    {
      abort();
    }
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeAquaticDefinition *hxc_l_tmp_managed_class_result_n141 = NULL;
    if (hxc_gc_allocate(&hxc_program_gc, &hxc_caxecraft_content_RuntimeContentPack_RuntimeAquaticDefinition_descriptor, (void **)&hxc_l_tmp_managed_class_result_n141) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[41] = (const void *)hxc_l_tmp_managed_class_result_n141;
    hxc_compiler_constructor_caxecraft_content_RuntimeContentPack_RuntimeAquaticDefinition(hxc_l_tmp_managed_class_result_n141, hxc_l_tmp_load_result_n116, hxc_l_tmp_class_field_load_result_n118, hxc_l_tmp_class_field_load_result_n120, hxc_l_tmp_load_result_n121.hxc_value, hxc_l_tmp_load_result_n123.hxc_value, hxc_l_tmp_load_result_n125.hxc_value, hxc_l_tmp_load_result_n127.hxc_value, hxc_l_tmp_load_result_n129.hxc_value, hxc_l_tmp_load_result_n131.hxc_value, hxc_l_tmp_load_result_n133.hxc_value, hxc_l_tmp_load_result_n135.hxc_value, hxc_l_tmp_load_result_n137.hxc_value, hxc_l_tmp_load_result_n139.hxc_value);
    hxc_l_gc_roots[42] = (const void *)hxc_l_tmp_managed_class_result_n141;
    int32_t hxc_l_tmp_array_push_result_n142;
    if (hxc_array_ref_push_copy(hxc_l_tmp_load_result_n115, &(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeAquaticDefinition *){ hxc_l_tmp_managed_class_result_n141 }, &hxc_l_tmp_array_push_result_n142) != HXC_STATUS_OK)
    {
      abort();
    }
    (void)hxc_l_tmp_array_push_result_n142;
    if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n36) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n34) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n32) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n30) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n28) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n26) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n24) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n22) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n20) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n18) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_id) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n16) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n12) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_path) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n10) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n9) != HXC_STATUS_OK)
    {
      abort();
    }
  }
  hxc_l_gc_roots[12] = (const void *)hxc_l_result;
  bool hxc_l_tmp_call_result_n144 = hxc_caxecraft_content_RuntimeContentPack_validateAquaticOrder(hxc_l_reader, (hxc_string){ (const uint8_t *)"aquaticProfiles", 15, true, NULL }, hxc_l_result);
  if (!hxc_l_tmp_call_result_n144)
  {
    hxc_l_gc_roots[44] = (const void *)NULL;
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return NULL;
  }
  hxc_l_gc_roots[43] = (const void *)hxc_l_result;
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return hxc_l_result;
}

struct hxc_caxecraft_content_RuntimeAssetInventory *hxc_caxecraft_content_RuntimeContentPack_readAssetInventory(struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_reader, struct hxc_caxecraft_content_ContentJsonNode *hxc_l_node, hxc_string hxc_l_manifestId)
{
  const void *volatile hxc_l_gc_roots[47] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_node;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 47, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_path = { 0 };
  hxc_string hxc_l_tmp_string_concat_right_owner_n11 = { 0 };
  hxc_string hxc_l_tmp_string_concat_left_owner_n12 = { 0 };
  struct hxc_array_ref *hxc_l_tmp_instance_call_argument_2_owner_n14 = { 0 };
  hxc_string hxc_l_id = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n18 = { 0 };
  struct hxc_caxecraft_content_RuntimeSchemaErrorKind hxc_l_tmp_instance_call_argument_1_owner_n21 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n23 = { 0 };
  struct hxc_array_ref *hxc_l_cells = { 0 };
  hxc_string hxc_l_cellPath = { 0 };
  hxc_string hxc_l_tmp_string_concat_left_owner_n30 = { 0 };
  hxc_string hxc_l_tmp_string_concat_right_owner_n31 = { 0 };
  hxc_string hxc_l_tmp_string_concat_left_owner_n32 = { 0 };
  hxc_string hxc_l_cell = { 0 };
  hxc_string hxc_l_tmp_enum_payload_0_owner_n36 = { 0 };
  struct hxc_caxecraft_content_RuntimeSchemaErrorKind hxc_l_tmp_instance_call_argument_1_owner_n37 = { 0 };
  hxc_string hxc_l_previous = { 0 };
  hxc_string hxc_l_tmp_array_element_owner_n40 = { 0 };
  hxc_string hxc_l_tmp_enum_payload_1_owner_n42 = { 0 };
  struct hxc_caxecraft_content_RuntimeSchemaErrorKind hxc_l_tmp_instance_call_argument_1_owner_n43 = { 0 };
  if (hxc_l_reader == NULL)
  {
    abort();
  }
  struct hxc_array_ref *hxc_l_tmp_instance_call_result_n0 = hxc_caxecraft_content_RuntimeSchemaReader_array(hxc_l_reader, hxc_l_node, (hxc_string){ (const uint8_t *)"assetCells", 10, true, NULL }, 1, 32);
  hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_instance_call_result_n0;
  struct hxc_array_ref *hxc_l_values = hxc_l_tmp_instance_call_result_n0;
  hxc_l_gc_roots[2] = (const void *)hxc_l_values;
  hxc_l_gc_roots[3] = (const void *)NULL;
  bool hxc_l_tmp_array_reference_equality_result_n4 = hxc_l_values == NULL;
  if (hxc_l_tmp_array_reference_equality_result_n4)
  {
    hxc_l_gc_roots[4] = (const void *)NULL;
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return NULL;
  }
  struct hxc_array_ref *hxc_l_tmp_array_create_result_n3 = NULL;
  if (hxc_gc_allocate(&hxc_program_gc, &hxc_array_4bb13185_descriptor, (void **)&hxc_l_tmp_array_create_result_n3) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_array_ref_init_in_place(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(struct hxc_caxecraft_content_RuntimeAssetFacts *), _Alignof(struct hxc_caxecraft_content_RuntimeAssetFacts *), NULL, NULL, NULL, NULL }, hxc_l_tmp_array_create_result_n3) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_gc_roots[5] = (const void *)hxc_l_tmp_array_create_result_n3;
  struct hxc_array_ref *hxc_l_assets = hxc_l_tmp_array_create_result_n3;
  struct hxc_array_ref *hxc_l_tmp_array_create_result_n4 = NULL;
  if (hxc_gc_allocate(&hxc_program_gc, &hxc_array_70e85228_descriptor, (void **)&hxc_l_tmp_array_create_result_n4) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_array_ref_init_in_place(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeLocatedId *), _Alignof(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeLocatedId *), NULL, NULL, NULL, NULL }, hxc_l_tmp_array_create_result_n4) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_gc_roots[6] = (const void *)hxc_l_tmp_array_create_result_n4;
  struct hxc_array_ref *hxc_l_located = hxc_l_tmp_array_create_result_n4;
  int32_t hxc_l_g_h443e541545d5 = 0;
  hxc_l_gc_roots[7] = (const void *)hxc_l_values;
  int32_t hxc_l_tmp_array_length_result_n6;
  if (hxc_array_ref_length(hxc_l_values, &hxc_l_tmp_array_length_result_n6) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_g1_he685cec0ef3a = hxc_l_tmp_array_length_result_n6;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n7 = hxc_l_g_h443e541545d5;
    if (!(hxc_l_tmp_load_result_n7 < hxc_l_g1_he685cec0ef3a))
    {
      break;
    }
    int32_t hxc_l_tmp_increment_load_result_n9 = hxc_l_g_h443e541545d5;
    hxc_l_g_h443e541545d5 = hxc_i32_add_wrapping(hxc_l_tmp_increment_load_result_n9, 1);
    int32_t hxc_l_index = hxc_l_tmp_increment_load_result_n9;
    hxc_string hxc_l_tmp_std_string_int_result_n11 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_from_int32(hxc_l_index, hxc_default_allocator(), &hxc_l_tmp_std_string_int_result_n11) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_string_concat_right_owner_n11 = hxc_l_tmp_std_string_int_result_n11;
    hxc_string hxc_l_tmp_string_concat_result_n13 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref((hxc_string){ (const uint8_t *)"assetCells[", 11, true, NULL }, hxc_l_tmp_string_concat_right_owner_n11, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n13) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_string_concat_left_owner_n12 = hxc_l_tmp_string_concat_result_n13;
    hxc_string hxc_l_tmp_string_concat_result_n15 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_tmp_string_concat_left_owner_n12, (hxc_string){ (const uint8_t *)"]", 1, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n15) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_path = hxc_l_tmp_string_concat_result_n15;
    struct hxc_array_ref *hxc_l_tmp_load_result_n16 = hxc_l_values;
    hxc_l_gc_roots[8] = (const void *)hxc_l_tmp_load_result_n16;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_array_get_result_n18;
    if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n16, (size_t)hxc_l_index, &hxc_l_tmp_array_get_result_n18) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[9] = (const void *)hxc_l_tmp_array_get_result_n18;
    hxc_string hxc_l_tmp_load_result_n19 = hxc_l_path;
    struct hxc_array_ref *hxc_l_tmp_array_create_result_n20 = NULL;
    if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(hxc_string), _Alignof(hxc_string), NULL, hxc_array_87af1a2c_element_copy, hxc_array_87af1a2c_element_assign, hxc_array_87af1a2c_element_destroy }, &hxc_l_tmp_array_create_result_n20) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n20->value, &(hxc_string){ (const uint8_t *)"id", 2, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n20->value, &(hxc_string){ (const uint8_t *)"cells", 5, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_instance_call_argument_2_owner_n14 = hxc_l_tmp_array_create_result_n20;
    struct hxc_array_ref *hxc_l_tmp_instance_call_result_n22 = hxc_caxecraft_content_RuntimeSchemaReader_object(hxc_l_reader, hxc_l_tmp_array_get_result_n18, hxc_l_tmp_load_result_n19, hxc_l_tmp_instance_call_argument_2_owner_n14);
    hxc_l_gc_roots[10] = (const void *)hxc_l_tmp_instance_call_result_n22;
    struct hxc_array_ref *hxc_l_fields = hxc_l_tmp_instance_call_result_n22;
    hxc_l_gc_roots[11] = (const void *)hxc_l_fields;
    hxc_l_gc_roots[12] = (const void *)NULL;
    bool hxc_l_tmp_array_reference_equality_result_n15 = hxc_l_fields == NULL;
    if (hxc_l_tmp_array_reference_equality_result_n15)
    {
      hxc_l_gc_roots[14] = (const void *)NULL;
      if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n14) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_path) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n12) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n11) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return NULL;
    }
    hxc_l_gc_roots[15] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n26 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"id", 2, true, NULL });
    hxc_l_gc_roots[16] = (const void *)hxc_l_tmp_instance_call_result_n26;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_idNode = hxc_l_tmp_instance_call_result_n26;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_load_result_n27 = hxc_l_idNode;
    hxc_l_gc_roots[17] = (const void *)hxc_l_tmp_load_result_n27;
    hxc_string hxc_l_tmp_string_concat_result_n29 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".id", 3, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n29) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_instance_call_argument_1_owner_n18 = hxc_l_tmp_string_concat_result_n29;
    hxc_string hxc_l_tmp_instance_call_result_n31 = hxc_caxecraft_content_RuntimeSchemaReader_string(hxc_l_reader, hxc_l_tmp_load_result_n27, hxc_l_tmp_instance_call_argument_1_owner_n18, 128);
    hxc_l_id = hxc_l_tmp_instance_call_result_n31;
    bool hxc_l_tmp_string_null_equality_result_n19 = hxc_l_id.data == NULL;
    bool hxc_l_tmp_string_null_equality_result_result_n33 = hxc_l_tmp_string_null_equality_result_n19;
    bool hxc_l_tmp_short_circuit_result_n20 = hxc_l_tmp_string_null_equality_result_result_n33;
    if (!hxc_l_tmp_string_null_equality_result_result_n33)
    {
      bool hxc_l_tmp_call_result_n35 = hxc_caxecraft_content_RuntimeSchemaReader_validProfile(hxc_l_id);
      hxc_l_tmp_short_circuit_result_n20 = !hxc_l_tmp_call_result_n35;
    }
    if (hxc_l_tmp_short_circuit_result_n20)
    {
      struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_load_result_n37 = hxc_l_idNode;
      hxc_l_gc_roots[18] = (const void *)hxc_l_tmp_load_result_n37;
      hxc_string hxc_l_tmp_string_concat_result_n39 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
      if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".id", 3, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n39) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_l_tmp_instance_call_argument_1_owner_n21 = (struct hxc_caxecraft_content_RuntimeSchemaErrorKind){ .hxc_tag = hxc_caxecraft_content_RuntimeSchemaErrorKind_SchemaInvalidString, .hxc_payload.hxc_SchemaInvalidString.hxc_path = hxc_l_tmp_string_concat_result_n39 };
      hxc_caxecraft_content_RuntimeSchemaReader_reject(hxc_l_reader, hxc_l_tmp_load_result_n37, hxc_l_tmp_instance_call_argument_1_owner_n21);
      hxc_l_gc_roots[19] = (const void *)NULL;
      hxc_enum_7ebbe54d_destroy(&hxc_l_tmp_instance_call_argument_1_owner_n21);
      if (hxc_string_release(&hxc_l_id) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n18) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n14) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_path) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n12) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n11) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return NULL;
    }
    hxc_l_gc_roots[20] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n43 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"cells", 5, true, NULL });
    hxc_l_gc_roots[21] = (const void *)hxc_l_tmp_instance_call_result_n43;
    hxc_string hxc_l_tmp_string_concat_result_n45 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".cells", 6, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n45) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_instance_call_argument_1_owner_n23 = hxc_l_tmp_string_concat_result_n45;
    struct hxc_array_ref *hxc_l_tmp_instance_call_result_n47 = hxc_caxecraft_content_RuntimeSchemaReader_array(hxc_l_reader, hxc_l_tmp_instance_call_result_n43, hxc_l_tmp_instance_call_argument_1_owner_n23, 1, 256);
    hxc_l_gc_roots[22] = (const void *)hxc_l_tmp_instance_call_result_n47;
    struct hxc_array_ref *hxc_l_cellNodes = hxc_l_tmp_instance_call_result_n47;
    hxc_l_gc_roots[23] = (const void *)hxc_l_cellNodes;
    hxc_l_gc_roots[24] = (const void *)NULL;
    bool hxc_l_tmp_array_reference_equality_result_n24 = hxc_l_cellNodes == NULL;
    if (hxc_l_tmp_array_reference_equality_result_n24)
    {
      hxc_l_gc_roots[25] = (const void *)NULL;
      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n23) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_id) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n18) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n14) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_path) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n12) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n11) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return NULL;
    }
    struct hxc_array_ref *hxc_l_tmp_array_create_result_n50 = NULL;
    if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(hxc_string), _Alignof(hxc_string), NULL, hxc_array_87af1a2c_element_copy, hxc_array_87af1a2c_element_assign, hxc_array_87af1a2c_element_destroy }, &hxc_l_tmp_array_create_result_n50) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_cells = hxc_l_tmp_array_create_result_n50;
    int32_t hxc_l_g_h85f66c6284c4 = 0;
    hxc_l_gc_roots[26] = (const void *)hxc_l_cellNodes;
    int32_t hxc_l_tmp_array_length_result_n52;
    if (hxc_array_ref_length(hxc_l_cellNodes, &hxc_l_tmp_array_length_result_n52) != HXC_STATUS_OK)
    {
      abort();
    }
    int32_t hxc_l_g1_h7ab8e1af5a39 = hxc_l_tmp_array_length_result_n52;
    while (1)
    {
      int32_t hxc_l_tmp_load_result_n53 = hxc_l_g_h85f66c6284c4;
      if (!(hxc_l_tmp_load_result_n53 < hxc_l_g1_h7ab8e1af5a39))
      {
        break;
      }
      int32_t hxc_l_tmp_increment_load_result_n55 = hxc_l_g_h85f66c6284c4;
      hxc_l_g_h85f66c6284c4 = hxc_i32_add_wrapping(hxc_l_tmp_increment_load_result_n55, 1);
      int32_t hxc_l_cellIndex = hxc_l_tmp_increment_load_result_n55;
      hxc_string hxc_l_tmp_string_concat_result_n57 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
      if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".cells[", 7, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n57) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_l_tmp_string_concat_left_owner_n30 = hxc_l_tmp_string_concat_result_n57;
      hxc_string hxc_l_tmp_string_concat_left_borrow_result_n58 = hxc_l_tmp_string_concat_left_owner_n30;
      hxc_string hxc_l_tmp_std_string_int_result_n60 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
      if (hxc_string_from_int32(hxc_l_cellIndex, hxc_default_allocator(), &hxc_l_tmp_std_string_int_result_n60) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_l_tmp_string_concat_right_owner_n31 = hxc_l_tmp_std_string_int_result_n60;
      hxc_string hxc_l_tmp_string_concat_result_n62 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
      if (hxc_string_concat_ref(hxc_l_tmp_string_concat_left_borrow_result_n58, hxc_l_tmp_string_concat_right_owner_n31, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n62) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_l_tmp_string_concat_left_owner_n32 = hxc_l_tmp_string_concat_result_n62;
      hxc_string hxc_l_tmp_string_concat_result_n64 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
      if (hxc_string_concat_ref(hxc_l_tmp_string_concat_left_owner_n32, (hxc_string){ (const uint8_t *)"]", 1, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n64) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_l_cellPath = hxc_l_tmp_string_concat_result_n64;
      struct hxc_array_ref *hxc_l_tmp_load_result_n65 = hxc_l_cellNodes;
      hxc_l_gc_roots[27] = (const void *)hxc_l_tmp_load_result_n65;
      struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_array_get_result_n67;
      if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n65, (size_t)hxc_l_cellIndex, &hxc_l_tmp_array_get_result_n67) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_l_gc_roots[28] = (const void *)hxc_l_tmp_array_get_result_n67;
      hxc_string hxc_l_tmp_instance_call_result_n69 = hxc_caxecraft_content_RuntimeSchemaReader_string(hxc_l_reader, hxc_l_tmp_array_get_result_n67, hxc_l_cellPath, 128);
      hxc_l_cell = hxc_l_tmp_instance_call_result_n69;
      bool hxc_l_tmp_string_null_equality_result_n34 = hxc_l_cell.data == NULL;
      bool hxc_l_tmp_string_null_equality_result_result_n71 = hxc_l_tmp_string_null_equality_result_n34;
      bool hxc_l_tmp_short_circuit_result_n35 = hxc_l_tmp_string_null_equality_result_result_n71;
      if (!hxc_l_tmp_string_null_equality_result_result_n71)
      {
        bool hxc_l_tmp_call_result_n73 = hxc_caxecraft_content_RuntimeSchemaReader_validProfile(hxc_l_cell);
        hxc_l_tmp_short_circuit_result_n35 = !hxc_l_tmp_call_result_n73;
      }
      if (hxc_l_tmp_short_circuit_result_n35)
      {
        struct hxc_array_ref *hxc_l_tmp_load_result_n75 = hxc_l_cellNodes;
        hxc_l_gc_roots[37] = (const void *)hxc_l_tmp_load_result_n75;
        struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_array_get_result_n77;
        if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n75, (size_t)hxc_l_cellIndex, &hxc_l_tmp_array_get_result_n77) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_gc_roots[38] = (const void *)hxc_l_tmp_array_get_result_n77;
        hxc_l_tmp_enum_payload_0_owner_n36 = hxc_l_cellPath;
        if (hxc_string_retain(hxc_l_tmp_enum_payload_0_owner_n36) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_tmp_instance_call_argument_1_owner_n37 = (struct hxc_caxecraft_content_RuntimeSchemaErrorKind){ .hxc_tag = hxc_caxecraft_content_RuntimeSchemaErrorKind_SchemaInvalidString, .hxc_payload.hxc_SchemaInvalidString.hxc_path = hxc_l_tmp_enum_payload_0_owner_n36 };
        hxc_caxecraft_content_RuntimeSchemaReader_reject(hxc_l_reader, hxc_l_tmp_array_get_result_n77, hxc_l_tmp_instance_call_argument_1_owner_n37);
        hxc_l_gc_roots[39] = (const void *)NULL;
        hxc_enum_7ebbe54d_destroy(&hxc_l_tmp_instance_call_argument_1_owner_n37);
        if (hxc_string_release(&hxc_l_cell) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_cellPath) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n32) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n31) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n30) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_array_ref_release(hxc_l_cells) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n23) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_id) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n18) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n14) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_path) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n12) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n11) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
        {
          abort();
        }
        return NULL;
      }
      int32_t hxc_l_g_h274e506c5594 = 0;
      while (1)
      {
        int32_t hxc_l_tmp_load_result_n82 = hxc_l_g_h274e506c5594;
        int32_t hxc_l_tmp_array_length_result_n84;
        if (hxc_array_ref_length(hxc_l_cells, &hxc_l_tmp_array_length_result_n84) != HXC_STATUS_OK)
        {
          abort();
        }
        if (!(hxc_l_tmp_load_result_n82 < hxc_l_tmp_array_length_result_n84))
        {
          break;
        }
        struct hxc_array_ref *hxc_l_tmp_load_result_n85 = hxc_l_cells;
        hxc_string hxc_l_tmp_array_get_result_n87;
        if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n85, (size_t)hxc_l_g_h274e506c5594, &hxc_l_tmp_array_get_result_n87) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_tmp_array_element_owner_n40 = hxc_l_tmp_array_get_result_n87;
        hxc_l_previous = hxc_l_tmp_array_element_owner_n40;
        if (hxc_string_retain(hxc_l_previous) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_g_h274e506c5594 = hxc_i32_add_wrapping(hxc_l_g_h274e506c5594, 1);
        hxc_string hxc_l_tmp_load_result_n90 = hxc_l_previous;
        bool hxc_l_tmp_string_equality_result_n41 = hxc_l_tmp_load_result_n90.data == NULL || hxc_l_cell.data == NULL ? hxc_l_tmp_load_result_n90.data == hxc_l_cell.data : hxc_l_tmp_load_result_n90.byte_length == hxc_l_cell.byte_length && (hxc_l_tmp_load_result_n90.byte_length == 0 || memcmp(hxc_l_tmp_load_result_n90.data, hxc_l_cell.data, hxc_l_tmp_load_result_n90.byte_length) == 0);
        if (hxc_l_tmp_string_equality_result_n41)
        {
          struct hxc_array_ref *hxc_l_tmp_load_result_n94 = hxc_l_cellNodes;
          hxc_l_gc_roots[40] = (const void *)hxc_l_tmp_load_result_n94;
          struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_array_get_result_n96;
          if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n94, (size_t)hxc_l_cellIndex, &hxc_l_tmp_array_get_result_n96) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_l_gc_roots[41] = (const void *)hxc_l_tmp_array_get_result_n96;
          hxc_string hxc_l_tmp_string_concat_result_n98 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
          if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".cells", 6, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n98) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_l_tmp_enum_payload_1_owner_n42 = hxc_l_cell;
          if (hxc_string_retain(hxc_l_tmp_enum_payload_1_owner_n42) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_l_tmp_instance_call_argument_1_owner_n43 = (struct hxc_caxecraft_content_RuntimeSchemaErrorKind){ .hxc_tag = hxc_caxecraft_content_RuntimeSchemaErrorKind_SchemaDuplicateValue, .hxc_payload.hxc_SchemaDuplicateValue.hxc_path = hxc_l_tmp_string_concat_result_n98, .hxc_payload.hxc_SchemaDuplicateValue.hxc_value = hxc_l_tmp_enum_payload_1_owner_n42 };
          hxc_caxecraft_content_RuntimeSchemaReader_reject(hxc_l_reader, hxc_l_tmp_array_get_result_n96, hxc_l_tmp_instance_call_argument_1_owner_n43);
          hxc_l_gc_roots[42] = (const void *)NULL;
          hxc_enum_7ebbe54d_destroy(&hxc_l_tmp_instance_call_argument_1_owner_n43);
          if (hxc_string_release(&hxc_l_previous) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_array_element_owner_n40) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_cell) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_cellPath) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n32) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n31) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n30) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_array_ref_release(hxc_l_cells) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n23) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_id) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n18) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n14) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_path) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n12) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n11) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
          {
            abort();
          }
          return NULL;
        }
        if (hxc_string_release(&hxc_l_previous) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_tmp_array_element_owner_n40) != HXC_STATUS_OK)
        {
          abort();
        }
      }
      struct hxc_array_ref *hxc_l_tmp_load_result_n103 = hxc_l_cells;
      int32_t hxc_l_tmp_array_push_result_n105;
      if (hxc_array_ref_push_copy(hxc_l_tmp_load_result_n103, &hxc_l_cell, &hxc_l_tmp_array_push_result_n105) != HXC_STATUS_OK)
      {
        abort();
      }
      (void)hxc_l_tmp_array_push_result_n105;
      if (hxc_string_release(&hxc_l_cell) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_cellPath) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n32) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n31) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n30) != HXC_STATUS_OK)
      {
        abort();
      }
    }
    struct hxc_array_ref *hxc_l_tmp_load_result_n106 = hxc_l_assets;
    hxc_l_gc_roots[29] = (const void *)hxc_l_tmp_load_result_n106;
    hxc_string hxc_l_tmp_load_result_n107 = hxc_l_id;
    struct hxc_array_ref *hxc_l_tmp_load_result_n108 = hxc_l_cells;
    struct hxc_caxecraft_content_RuntimeAssetFacts *hxc_l_tmp_managed_class_result_n109 = NULL;
    if (hxc_gc_allocate(&hxc_program_gc, &hxc_caxecraft_content_RuntimeAssetFacts_descriptor, (void **)&hxc_l_tmp_managed_class_result_n109) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[30] = (const void *)hxc_l_tmp_managed_class_result_n109;
    hxc_compiler_constructor_caxecraft_content_RuntimeAssetFacts(hxc_l_tmp_managed_class_result_n109, hxc_l_tmp_load_result_n107, hxc_l_tmp_load_result_n108);
    hxc_l_gc_roots[31] = (const void *)hxc_l_tmp_managed_class_result_n109;
    int32_t hxc_l_tmp_array_push_result_n110;
    if (hxc_array_ref_push_copy(hxc_l_tmp_load_result_n106, &(struct hxc_caxecraft_content_RuntimeAssetFacts *){ hxc_l_tmp_managed_class_result_n109 }, &hxc_l_tmp_array_push_result_n110) != HXC_STATUS_OK)
    {
      abort();
    }
    (void)hxc_l_tmp_array_push_result_n110;
    struct hxc_array_ref *hxc_l_tmp_load_result_n111 = hxc_l_located;
    hxc_l_gc_roots[32] = (const void *)hxc_l_tmp_load_result_n111;
    hxc_string hxc_l_tmp_load_result_n112 = hxc_l_id;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_load_result_n113 = hxc_l_idNode;
    hxc_l_gc_roots[33] = (const void *)hxc_l_tmp_load_result_n113;
    if (hxc_l_tmp_load_result_n113 == NULL)
    {
      abort();
    }
    int32_t hxc_l_tmp_class_field_load_result_n114 = (*hxc_l_tmp_load_result_n113).hxc_line;
    hxc_l_gc_roots[34] = (const void *)hxc_l_idNode;
    int32_t hxc_l_tmp_class_field_load_result_n116 = (*hxc_l_idNode).hxc_column;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeLocatedId *hxc_l_tmp_managed_class_result_n117 = NULL;
    if (hxc_gc_allocate(&hxc_program_gc, &hxc_caxecraft_content_RuntimeContentPack_RuntimeLocatedId_descriptor, (void **)&hxc_l_tmp_managed_class_result_n117) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[35] = (const void *)hxc_l_tmp_managed_class_result_n117;
    hxc_compiler_constructor_caxecraft_content_RuntimeContentPack_RuntimeLocatedId(hxc_l_tmp_managed_class_result_n117, hxc_l_tmp_load_result_n112, hxc_l_tmp_class_field_load_result_n114, hxc_l_tmp_class_field_load_result_n116);
    hxc_l_gc_roots[36] = (const void *)hxc_l_tmp_managed_class_result_n117;
    int32_t hxc_l_tmp_array_push_result_n118;
    if (hxc_array_ref_push_copy(hxc_l_tmp_load_result_n111, &(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeLocatedId *){ hxc_l_tmp_managed_class_result_n117 }, &hxc_l_tmp_array_push_result_n118) != HXC_STATUS_OK)
    {
      abort();
    }
    (void)hxc_l_tmp_array_push_result_n118;
    if (hxc_array_ref_release(hxc_l_cells) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n23) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_id) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n18) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n14) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_path) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n12) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n11) != HXC_STATUS_OK)
    {
      abort();
    }
  }
  hxc_l_gc_roots[13] = (const void *)hxc_l_located;
  bool hxc_l_tmp_call_result_n120 = hxc_caxecraft_content_RuntimeContentPack_validateOrder(hxc_l_reader, hxc_l_node, (hxc_string){ (const uint8_t *)"assetCells", 10, true, NULL }, hxc_l_located);
  if (!!hxc_l_tmp_call_result_n120)
  {
    struct hxc_array_ref *hxc_l_tmp_load_result_n121 = hxc_l_assets;
    hxc_l_gc_roots[44] = (const void *)hxc_l_tmp_load_result_n121;
    struct hxc_caxecraft_content_RuntimeAssetInventory *hxc_l_tmp_managed_class_result_n122 = NULL;
    if (hxc_gc_allocate(&hxc_program_gc, &hxc_caxecraft_content_RuntimeAssetInventory_descriptor, (void **)&hxc_l_tmp_managed_class_result_n122) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[45] = (const void *)hxc_l_tmp_managed_class_result_n122;
    hxc_compiler_constructor_caxecraft_content_RuntimeAssetInventory(hxc_l_tmp_managed_class_result_n122, hxc_l_manifestId, hxc_l_tmp_load_result_n121);
    hxc_l_gc_roots[46] = (const void *)hxc_l_tmp_managed_class_result_n122;
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return hxc_l_tmp_managed_class_result_n122;
  }
  hxc_l_gc_roots[43] = (const void *)NULL;
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return NULL;
}

struct hxc_array_ref *hxc_caxecraft_content_RuntimeContentPack_readBlocks(struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_reader, struct hxc_caxecraft_content_ContentJsonNode *hxc_l_node)
{
  const void *volatile hxc_l_gc_roots[39] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_node;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 39, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_string_concat_left_owner_n10 = { 0 };
  struct hxc_array_ref *hxc_l_tmp_instance_call_argument_2_owner_n12 = { 0 };
  hxc_string hxc_l_id = { 0 };
  hxc_string hxc_l_tmp_static_call_argument_2_owner_n16 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n18 = { 0 };
  hxc_string hxc_l_collision = { 0 };
  hxc_string hxc_l_tmp_static_call_argument_2_owner_n20 = { 0 };
  struct hxc_array_ref *hxc_l_tmp_static_call_argument_3_owner_n21 = { 0 };
  hxc_string hxc_l_edit = { 0 };
  hxc_string hxc_l_tmp_static_call_argument_2_owner_n23 = { 0 };
  struct hxc_array_ref *hxc_l_tmp_static_call_argument_3_owner_n24 = { 0 };
  struct hxc_optional_caxecraft_content_LocatedOptionalString hxc_l_dropItem = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n26 = { 0 };
  hxc_string hxc_l_renderProfile = { 0 };
  hxc_string hxc_l_tmp_static_call_argument_2_owner_n28 = { 0 };
  struct hxc_array_ref *hxc_l_tmp_static_call_argument_3_owner_n29 = { 0 };
  struct hxc_caxecraft_content_RuntimeSchemaErrorKind hxc_l_tmp_instance_call_argument_1_owner_n42 = { 0 };
  hxc_string hxc_l_path = { 0 };
  hxc_string hxc_l_tmp_string_concat_right_owner_n9 = { 0 };
  if (hxc_l_reader == NULL)
  {
    abort();
  }
  struct hxc_array_ref *hxc_l_tmp_instance_call_result_n0 = hxc_caxecraft_content_RuntimeSchemaReader_array(hxc_l_reader, hxc_l_node, (hxc_string){ (const uint8_t *)"blocks", 6, true, NULL }, 0, 128);
  hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_instance_call_result_n0;
  struct hxc_array_ref *hxc_l_values = hxc_l_tmp_instance_call_result_n0;
  hxc_l_gc_roots[2] = (const void *)hxc_l_values;
  hxc_l_gc_roots[3] = (const void *)NULL;
  bool hxc_l_tmp_array_reference_equality_result_n3 = hxc_l_values == NULL;
  if (hxc_l_tmp_array_reference_equality_result_n3)
  {
    hxc_l_gc_roots[4] = (const void *)NULL;
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return NULL;
  }
  struct hxc_array_ref *hxc_l_tmp_array_create_result_n3 = NULL;
  if (hxc_gc_allocate(&hxc_program_gc, &hxc_array_87e9c36e_descriptor, (void **)&hxc_l_tmp_array_create_result_n3) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_array_ref_init_in_place(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeBlockDefinition *), _Alignof(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeBlockDefinition *), NULL, NULL, NULL, NULL }, hxc_l_tmp_array_create_result_n3) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_gc_roots[5] = (const void *)hxc_l_tmp_array_create_result_n3;
  struct hxc_array_ref *hxc_l_result = hxc_l_tmp_array_create_result_n3;
  int32_t hxc_l_g = 0;
  hxc_l_gc_roots[6] = (const void *)hxc_l_values;
  int32_t hxc_l_tmp_array_length_result_n5;
  if (hxc_array_ref_length(hxc_l_values, &hxc_l_tmp_array_length_result_n5) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_g1 = hxc_l_tmp_array_length_result_n5;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n6 = hxc_l_g;
    if (!(hxc_l_tmp_load_result_n6 < hxc_l_g1))
    {
      break;
    }
    int32_t hxc_l_tmp_increment_load_result_n8 = hxc_l_g;
    hxc_l_g = hxc_i32_add_wrapping(hxc_l_tmp_increment_load_result_n8, 1);
    int32_t hxc_l_index = hxc_l_tmp_increment_load_result_n8;
    hxc_string hxc_l_tmp_std_string_int_result_n10 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_from_int32(hxc_l_index, hxc_default_allocator(), &hxc_l_tmp_std_string_int_result_n10) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_string_concat_right_owner_n9 = hxc_l_tmp_std_string_int_result_n10;
    hxc_string hxc_l_tmp_string_concat_result_n12 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref((hxc_string){ (const uint8_t *)"blocks[", 7, true, NULL }, hxc_l_tmp_string_concat_right_owner_n9, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n12) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_string_concat_left_owner_n10 = hxc_l_tmp_string_concat_result_n12;
    hxc_string hxc_l_tmp_string_concat_result_n14 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_tmp_string_concat_left_owner_n10, (hxc_string){ (const uint8_t *)"]", 1, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n14) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_path = hxc_l_tmp_string_concat_result_n14;
    struct hxc_array_ref *hxc_l_tmp_load_result_n15 = hxc_l_values;
    hxc_l_gc_roots[7] = (const void *)hxc_l_tmp_load_result_n15;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_array_get_result_n17;
    if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n15, (size_t)hxc_l_index, &hxc_l_tmp_array_get_result_n17) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[8] = (const void *)hxc_l_tmp_array_get_result_n17;
    hxc_string hxc_l_tmp_load_result_n18 = hxc_l_path;
    struct hxc_array_ref *hxc_l_tmp_array_create_result_n19 = NULL;
    if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(hxc_string), _Alignof(hxc_string), NULL, hxc_array_87af1a2c_element_copy, hxc_array_87af1a2c_element_assign, hxc_array_87af1a2c_element_destroy }, &hxc_l_tmp_array_create_result_n19) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n19->value, &(hxc_string){ (const uint8_t *)"id", 2, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n19->value, &(hxc_string){ (const uint8_t *)"storageCode", 11, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n19->value, &(hxc_string){ (const uint8_t *)"collision", 9, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n19->value, &(hxc_string){ (const uint8_t *)"edit", 4, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n19->value, &(hxc_string){ (const uint8_t *)"dropItem", 8, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n19->value, &(hxc_string){ (const uint8_t *)"renderProfile", 13, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_instance_call_argument_2_owner_n12 = hxc_l_tmp_array_create_result_n19;
    struct hxc_array_ref *hxc_l_tmp_instance_call_result_n21 = hxc_caxecraft_content_RuntimeSchemaReader_object(hxc_l_reader, hxc_l_tmp_array_get_result_n17, hxc_l_tmp_load_result_n18, hxc_l_tmp_instance_call_argument_2_owner_n12);
    hxc_l_gc_roots[9] = (const void *)hxc_l_tmp_instance_call_result_n21;
    struct hxc_array_ref *hxc_l_fields = hxc_l_tmp_instance_call_result_n21;
    hxc_l_gc_roots[10] = (const void *)hxc_l_fields;
    hxc_l_gc_roots[11] = (const void *)NULL;
    bool hxc_l_tmp_array_reference_equality_result_n13 = hxc_l_fields == NULL;
    if (hxc_l_tmp_array_reference_equality_result_n13)
    {
      hxc_l_gc_roots[13] = (const void *)NULL;
      if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n12) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_path) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n10) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n9) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return NULL;
    }
    hxc_l_gc_roots[14] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n25 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"id", 2, true, NULL });
    hxc_l_gc_roots[15] = (const void *)hxc_l_tmp_instance_call_result_n25;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_idNode = hxc_l_tmp_instance_call_result_n25;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_load_result_n26 = hxc_l_idNode;
    hxc_l_gc_roots[16] = (const void *)hxc_l_tmp_load_result_n26;
    hxc_string hxc_l_tmp_string_concat_result_n28 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".id", 3, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n28) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_static_call_argument_2_owner_n16 = hxc_l_tmp_string_concat_result_n28;
    hxc_string hxc_l_tmp_call_result_n30 = hxc_caxecraft_content_RuntimeContentPack_readContentId(hxc_l_reader, hxc_l_tmp_load_result_n26, hxc_l_tmp_static_call_argument_2_owner_n16);
    hxc_l_id = hxc_l_tmp_call_result_n30;
    hxc_l_gc_roots[17] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n32 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"storageCode", 11, true, NULL });
    hxc_l_gc_roots[18] = (const void *)hxc_l_tmp_instance_call_result_n32;
    hxc_string hxc_l_tmp_string_concat_result_n34 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".storageCode", 12, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n34) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_instance_call_argument_1_owner_n18 = hxc_l_tmp_string_concat_result_n34;
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_instance_call_result_n36 = hxc_caxecraft_content_RuntimeSchemaReader_integer(hxc_l_reader, hxc_l_tmp_instance_call_result_n32, hxc_l_tmp_instance_call_argument_1_owner_n18, 0, 255);
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_storage = hxc_l_tmp_instance_call_result_n36;
    hxc_l_gc_roots[19] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n38 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"collision", 9, true, NULL });
    hxc_l_gc_roots[20] = (const void *)hxc_l_tmp_instance_call_result_n38;
    hxc_string hxc_l_tmp_string_concat_result_n40 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".collision", 10, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n40) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_static_call_argument_2_owner_n20 = hxc_l_tmp_string_concat_result_n40;
    hxc_string hxc_l_tmp_static_call_argument_2_borrow_result_n41 = hxc_l_tmp_static_call_argument_2_owner_n20;
    struct hxc_array_ref *hxc_l_tmp_array_create_result_n42 = NULL;
    if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(hxc_string), _Alignof(hxc_string), NULL, hxc_array_87af1a2c_element_copy, hxc_array_87af1a2c_element_assign, hxc_array_87af1a2c_element_destroy }, &hxc_l_tmp_array_create_result_n42) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n42->value, &(hxc_string){ (const uint8_t *)"passable", 8, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n42->value, &(hxc_string){ (const uint8_t *)"solid", 5, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_static_call_argument_3_owner_n21 = hxc_l_tmp_array_create_result_n42;
    hxc_string hxc_l_tmp_call_result_n44 = hxc_caxecraft_content_RuntimeContentPack_readClosed(hxc_l_reader, hxc_l_tmp_instance_call_result_n38, hxc_l_tmp_static_call_argument_2_borrow_result_n41, hxc_l_tmp_static_call_argument_3_owner_n21);
    hxc_l_collision = hxc_l_tmp_call_result_n44;
    hxc_l_gc_roots[21] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n46 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"edit", 4, true, NULL });
    hxc_l_gc_roots[22] = (const void *)hxc_l_tmp_instance_call_result_n46;
    hxc_string hxc_l_tmp_string_concat_result_n48 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".edit", 5, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n48) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_static_call_argument_2_owner_n23 = hxc_l_tmp_string_concat_result_n48;
    hxc_string hxc_l_tmp_static_call_argument_2_borrow_result_n49 = hxc_l_tmp_static_call_argument_2_owner_n23;
    struct hxc_array_ref *hxc_l_tmp_array_create_result_n50 = NULL;
    if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(hxc_string), _Alignof(hxc_string), NULL, hxc_array_87af1a2c_element_copy, hxc_array_87af1a2c_element_assign, hxc_array_87af1a2c_element_destroy }, &hxc_l_tmp_array_create_result_n50) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n50->value, &(hxc_string){ (const uint8_t *)"collectable", 11, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n50->value, &(hxc_string){ (const uint8_t *)"immutable", 9, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_static_call_argument_3_owner_n24 = hxc_l_tmp_array_create_result_n50;
    hxc_string hxc_l_tmp_call_result_n52 = hxc_caxecraft_content_RuntimeContentPack_readClosed(hxc_l_reader, hxc_l_tmp_instance_call_result_n46, hxc_l_tmp_static_call_argument_2_borrow_result_n49, hxc_l_tmp_static_call_argument_3_owner_n24);
    hxc_l_edit = hxc_l_tmp_call_result_n52;
    hxc_l_gc_roots[23] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n54 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"dropItem", 8, true, NULL });
    hxc_l_gc_roots[24] = (const void *)hxc_l_tmp_instance_call_result_n54;
    hxc_string hxc_l_tmp_string_concat_result_n56 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".dropItem", 9, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n56) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_instance_call_argument_1_owner_n26 = hxc_l_tmp_string_concat_result_n56;
    struct hxc_optional_caxecraft_content_LocatedOptionalString hxc_l_tmp_instance_call_result_n58 = hxc_caxecraft_content_RuntimeSchemaReader_nullableContentId(hxc_l_reader, hxc_l_tmp_instance_call_result_n54, hxc_l_tmp_instance_call_argument_1_owner_n26);
    hxc_l_dropItem = hxc_l_tmp_instance_call_result_n58;
    hxc_l_gc_roots[25] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n60 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"renderProfile", 13, true, NULL });
    hxc_l_gc_roots[26] = (const void *)hxc_l_tmp_instance_call_result_n60;
    hxc_string hxc_l_tmp_string_concat_result_n62 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".renderProfile", 14, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n62) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_static_call_argument_2_owner_n28 = hxc_l_tmp_string_concat_result_n62;
    hxc_string hxc_l_tmp_static_call_argument_2_borrow_result_n63 = hxc_l_tmp_static_call_argument_2_owner_n28;
    struct hxc_array_ref *hxc_l_tmp_array_create_result_n64 = NULL;
    if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(hxc_string), _Alignof(hxc_string), NULL, hxc_array_87af1a2c_element_copy, hxc_array_87af1a2c_element_assign, hxc_array_87af1a2c_element_destroy }, &hxc_l_tmp_array_create_result_n64) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n64->value, &(hxc_string){ (const uint8_t *)"air", 3, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n64->value, &(hxc_string){ (const uint8_t *)"ash-field", 9, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n64->value, &(hxc_string){ (const uint8_t *)"foundation-rock", 15, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n64->value, &(hxc_string){ (const uint8_t *)"forest-leaves", 13, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n64->value, &(hxc_string){ (const uint8_t *)"forest-wood", 11, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n64->value, &(hxc_string){ (const uint8_t *)"meadow-grass", 12, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n64->value, &(hxc_string){ (const uint8_t *)"rich-soil", 9, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n64->value, &(hxc_string){ (const uint8_t *)"river-sand", 10, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n64->value, &(hxc_string){ (const uint8_t *)"slate-stone", 11, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n64->value, &(hxc_string){ (const uint8_t *)"snow-field", 10, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_static_call_argument_3_owner_n29 = hxc_l_tmp_array_create_result_n64;
    hxc_string hxc_l_tmp_call_result_n66 = hxc_caxecraft_content_RuntimeContentPack_readClosed(hxc_l_reader, hxc_l_tmp_instance_call_result_n60, hxc_l_tmp_static_call_argument_2_borrow_result_n63, hxc_l_tmp_static_call_argument_3_owner_n29);
    hxc_l_renderProfile = hxc_l_tmp_call_result_n66;
    struct hxc_optional_caxecraft_content_RuntimeSchemaDiagnostic hxc_l_tmp_class_field_load_result_n67 = (*hxc_l_reader).hxc_failure;
    bool hxc_l_tmp_short_circuit_result_n30 = hxc_l_tmp_class_field_load_result_n67.hxc_has_value;
    if (!hxc_l_tmp_class_field_load_result_n67.hxc_has_value)
    {
      bool hxc_l_tmp_string_null_equality_result_n31 = hxc_l_id.data == NULL;
      hxc_l_tmp_short_circuit_result_n30 = hxc_l_tmp_string_null_equality_result_n31;
    }
    bool hxc_l_tmp_short_circuit_load_result_n70 = hxc_l_tmp_short_circuit_result_n30;
    bool hxc_l_tmp_short_circuit_result_n32 = hxc_l_tmp_short_circuit_load_result_n70;
    if (!hxc_l_tmp_short_circuit_load_result_n70)
    {
      hxc_l_tmp_short_circuit_result_n32 = !hxc_l_storage.hxc_has_value;
    }
    bool hxc_l_tmp_short_circuit_load_result_n72 = hxc_l_tmp_short_circuit_result_n32;
    bool hxc_l_tmp_short_circuit_result_n33 = hxc_l_tmp_short_circuit_load_result_n72;
    if (!hxc_l_tmp_short_circuit_load_result_n72)
    {
      bool hxc_l_tmp_string_null_equality_result_n34 = hxc_l_collision.data == NULL;
      hxc_l_tmp_short_circuit_result_n33 = hxc_l_tmp_string_null_equality_result_n34;
    }
    bool hxc_l_tmp_short_circuit_load_result_n75 = hxc_l_tmp_short_circuit_result_n33;
    bool hxc_l_tmp_short_circuit_result_n35 = hxc_l_tmp_short_circuit_load_result_n75;
    if (!hxc_l_tmp_short_circuit_load_result_n75)
    {
      bool hxc_l_tmp_string_null_equality_result_n36 = hxc_l_edit.data == NULL;
      hxc_l_tmp_short_circuit_result_n35 = hxc_l_tmp_string_null_equality_result_n36;
    }
    bool hxc_l_tmp_short_circuit_load_result_n78 = hxc_l_tmp_short_circuit_result_n35;
    bool hxc_l_tmp_short_circuit_result_n37 = hxc_l_tmp_short_circuit_load_result_n78;
    if (!hxc_l_tmp_short_circuit_load_result_n78)
    {
      hxc_l_tmp_short_circuit_result_n37 = !hxc_l_dropItem.hxc_has_value;
    }
    bool hxc_l_tmp_short_circuit_load_result_n80 = hxc_l_tmp_short_circuit_result_n37;
    bool hxc_l_tmp_short_circuit_result_n38 = hxc_l_tmp_short_circuit_load_result_n80;
    if (!hxc_l_tmp_short_circuit_load_result_n80)
    {
      bool hxc_l_tmp_string_null_equality_result_n39 = hxc_l_renderProfile.data == NULL;
      hxc_l_tmp_short_circuit_result_n38 = hxc_l_tmp_string_null_equality_result_n39;
    }
    if (hxc_l_tmp_short_circuit_result_n38)
    {
      hxc_l_gc_roots[27] = (const void *)NULL;
      if (hxc_string_release(&hxc_l_renderProfile) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_ref_release(hxc_l_tmp_static_call_argument_3_owner_n29) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n28) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_optional_01d9fa01_destroy(&hxc_l_dropItem);
      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n26) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_edit) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_ref_release(hxc_l_tmp_static_call_argument_3_owner_n24) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n23) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_collision) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_ref_release(hxc_l_tmp_static_call_argument_3_owner_n21) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n20) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n18) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_id) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n16) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n12) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_path) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n10) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n9) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return NULL;
    }
    bool hxc_l_tmp_string_equality_result_n40 = hxc_l_edit.data != NULL && (hxc_l_edit.byte_length == (hxc_string){ (const uint8_t *)"collectable", 11, true, NULL }.byte_length && (hxc_l_edit.byte_length == 0 || memcmp(hxc_l_edit.data, (hxc_string){ (const uint8_t *)"collectable", 11, true, NULL }.data, hxc_l_edit.byte_length) == 0));
    bool hxc_l_tmp_string_equality_result_result_n86 = hxc_l_tmp_string_equality_result_n40;
    struct hxc_optional_caxecraft_content_LocatedOptionalString hxc_l_tmp_load_result_n87 = hxc_l_dropItem;
    if (!hxc_l_tmp_load_result_n87.hxc_has_value)
    {
      abort();
    }
    bool hxc_l_tmp_string_null_equality_result_n41 = hxc_l_tmp_load_result_n87.hxc_value.hxc_value.data != NULL;
    if (hxc_l_tmp_string_equality_result_result_n86 != hxc_l_tmp_string_null_equality_result_n41)
    {
      struct hxc_array_ref *hxc_l_tmp_load_result_n91 = hxc_l_values;
      hxc_l_gc_roots[28] = (const void *)hxc_l_tmp_load_result_n91;
      struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_array_get_result_n93;
      if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n91, (size_t)hxc_l_index, &hxc_l_tmp_array_get_result_n93) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_l_gc_roots[29] = (const void *)hxc_l_tmp_array_get_result_n93;
      hxc_string hxc_l_tmp_string_concat_result_n95 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
      if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".dropItem", 9, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n95) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_l_tmp_instance_call_argument_1_owner_n42 = (struct hxc_caxecraft_content_RuntimeSchemaErrorKind){ .hxc_tag = hxc_caxecraft_content_RuntimeSchemaErrorKind_SchemaInvalidInvariant, .hxc_payload.hxc_SchemaInvalidInvariant.hxc_path = hxc_l_tmp_string_concat_result_n95 };
      hxc_caxecraft_content_RuntimeSchemaReader_reject(hxc_l_reader, hxc_l_tmp_array_get_result_n93, hxc_l_tmp_instance_call_argument_1_owner_n42);
      hxc_l_gc_roots[30] = (const void *)NULL;
      hxc_enum_7ebbe54d_destroy(&hxc_l_tmp_instance_call_argument_1_owner_n42);
      if (hxc_string_release(&hxc_l_renderProfile) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_ref_release(hxc_l_tmp_static_call_argument_3_owner_n29) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n28) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_optional_01d9fa01_destroy(&hxc_l_dropItem);
      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n26) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_edit) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_ref_release(hxc_l_tmp_static_call_argument_3_owner_n24) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n23) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_collision) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_ref_release(hxc_l_tmp_static_call_argument_3_owner_n21) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n20) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n18) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_id) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n16) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n12) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_path) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n10) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n9) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return NULL;
    }
    struct hxc_array_ref *hxc_l_tmp_load_result_n98 = hxc_l_result;
    hxc_l_gc_roots[31] = (const void *)hxc_l_tmp_load_result_n98;
    hxc_string hxc_l_tmp_load_result_n99 = hxc_l_id;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_load_result_n100 = hxc_l_idNode;
    hxc_l_gc_roots[32] = (const void *)hxc_l_tmp_load_result_n100;
    if (hxc_l_tmp_load_result_n100 == NULL)
    {
      abort();
    }
    int32_t hxc_l_tmp_class_field_load_result_n101 = (*hxc_l_tmp_load_result_n100).hxc_line;
    hxc_l_gc_roots[33] = (const void *)hxc_l_idNode;
    int32_t hxc_l_tmp_class_field_load_result_n103 = (*hxc_l_idNode).hxc_column;
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_load_result_n104 = hxc_l_storage;
    if (!hxc_l_tmp_load_result_n104.hxc_has_value)
    {
      abort();
    }
    bool hxc_l_tmp_string_equality_result_n43 = hxc_l_collision.data != NULL && (hxc_l_collision.byte_length == (hxc_string){ (const uint8_t *)"passable", 8, true, NULL }.byte_length && (hxc_l_collision.byte_length == 0 || memcmp(hxc_l_collision.data, (hxc_string){ (const uint8_t *)"passable", 8, true, NULL }.data, hxc_l_collision.byte_length) == 0));
    bool hxc_l_tmp_string_equality_result_result_n108 = hxc_l_tmp_string_equality_result_n43;
    bool hxc_l_tmp_string_equality_result_n44 = hxc_l_edit.data != NULL && (hxc_l_edit.byte_length == (hxc_string){ (const uint8_t *)"collectable", 11, true, NULL }.byte_length && (hxc_l_edit.byte_length == 0 || memcmp(hxc_l_edit.data, (hxc_string){ (const uint8_t *)"collectable", 11, true, NULL }.data, hxc_l_edit.byte_length) == 0));
    bool hxc_l_tmp_string_equality_result_result_n111 = hxc_l_tmp_string_equality_result_n44;
    struct hxc_optional_caxecraft_content_LocatedOptionalString hxc_l_tmp_load_result_n112 = hxc_l_dropItem;
    if (!hxc_l_tmp_load_result_n112.hxc_has_value)
    {
      abort();
    }
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference hxc_l_tmp_call_result_n114 = hxc_caxecraft_content_RuntimeContentPack_optionalReference(hxc_l_tmp_load_result_n112.hxc_value);
    hxc_l_gc_roots[34] = hxc_l_tmp_call_result_n114.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference_RuntimeReferenceReady ? (const void *)hxc_l_tmp_call_result_n114.hxc_payload.hxc_RuntimeReferenceReady.hxc_reference : NULL;
    hxc_string hxc_l_tmp_load_result_n115 = hxc_l_renderProfile;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeBlockDefinition *hxc_l_tmp_managed_class_result_n116 = NULL;
    if (hxc_gc_allocate(&hxc_program_gc, &hxc_caxecraft_content_RuntimeContentPack_RuntimeBlockDefinition_descriptor, (void **)&hxc_l_tmp_managed_class_result_n116) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[35] = (const void *)hxc_l_tmp_managed_class_result_n116;
    hxc_compiler_constructor_caxecraft_content_RuntimeContentPack_RuntimeBlockDefinition(hxc_l_tmp_managed_class_result_n116, hxc_l_tmp_load_result_n99, hxc_l_tmp_class_field_load_result_n101, hxc_l_tmp_class_field_load_result_n103, hxc_l_tmp_load_result_n104.hxc_value, hxc_l_tmp_string_equality_result_result_n108, hxc_l_tmp_string_equality_result_result_n111, hxc_l_tmp_call_result_n114, hxc_l_tmp_load_result_n115);
    hxc_l_gc_roots[36] = (const void *)hxc_l_tmp_managed_class_result_n116;
    int32_t hxc_l_tmp_array_push_result_n117;
    if (hxc_array_ref_push_copy(hxc_l_tmp_load_result_n98, &(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeBlockDefinition *){ hxc_l_tmp_managed_class_result_n116 }, &hxc_l_tmp_array_push_result_n117) != HXC_STATUS_OK)
    {
      abort();
    }
    (void)hxc_l_tmp_array_push_result_n117;
    if (hxc_string_release(&hxc_l_renderProfile) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_ref_release(hxc_l_tmp_static_call_argument_3_owner_n29) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n28) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_optional_01d9fa01_destroy(&hxc_l_dropItem);
    if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n26) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_edit) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_ref_release(hxc_l_tmp_static_call_argument_3_owner_n24) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n23) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_collision) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_ref_release(hxc_l_tmp_static_call_argument_3_owner_n21) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n20) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n18) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_id) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n16) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n12) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_path) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n10) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n9) != HXC_STATUS_OK)
    {
      abort();
    }
  }
  hxc_l_gc_roots[12] = (const void *)hxc_l_result;
  bool hxc_l_tmp_call_result_n119 = hxc_caxecraft_content_RuntimeContentPack_validateBlockOrder(hxc_l_reader, (hxc_string){ (const uint8_t *)"blocks", 6, true, NULL }, hxc_l_result);
  if (!hxc_l_tmp_call_result_n119)
  {
    hxc_l_gc_roots[38] = (const void *)NULL;
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return NULL;
  }
  hxc_l_gc_roots[37] = (const void *)hxc_l_result;
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return hxc_l_result;
}

hxc_string hxc_caxecraft_content_RuntimeContentPack_readClosed(struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_reader, struct hxc_caxecraft_content_ContentJsonNode *hxc_l_node, hxc_string hxc_l_path, struct hxc_array_ref *hxc_l_admitted)
{
  const void *volatile hxc_l_gc_roots[1] = { NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_node;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 1, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_array_element_owner_n10 = { 0 };
  struct hxc_caxecraft_content_RuntimeSchemaErrorKind hxc_l_tmp_instance_call_argument_1_owner_n15 = { 0 };
  hxc_string hxc_l_tmp_returned_string_owner_n6 = { 0 };
  hxc_string hxc_l_choice = { 0 };
  if (hxc_l_reader == NULL)
  {
    abort();
  }
  hxc_string hxc_l_tmp_instance_call_result_n0 = hxc_caxecraft_content_RuntimeSchemaReader_string(hxc_l_reader, hxc_l_node, hxc_l_path, 128);
  hxc_string hxc_l_value = hxc_l_tmp_instance_call_result_n0;
  bool hxc_l_tmp_string_null_equality_result_n5 = hxc_l_value.data == NULL;
  if (hxc_l_tmp_string_null_equality_result_n5)
  {
    hxc_l_tmp_returned_string_owner_n6 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_retain(hxc_l_tmp_returned_string_owner_n6) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_string hxc_l_tmp_returned_string_owned_load_result_n3 = hxc_l_tmp_returned_string_owner_n6;
    if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return hxc_l_tmp_returned_string_owned_load_result_n3;
  }
  bool hxc_l_found = false;
  int32_t hxc_l_g = 0;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n4 = hxc_l_g;
    int32_t hxc_l_tmp_array_length_result_n5;
    if (hxc_array_ref_length(hxc_l_admitted, &hxc_l_tmp_array_length_result_n5) != HXC_STATUS_OK)
    {
      abort();
    }
    if (!(hxc_l_tmp_load_result_n4 < hxc_l_tmp_array_length_result_n5))
    {
      break;
    }
    hxc_string hxc_l_tmp_array_get_result_n7;
    if (hxc_array_ref_get_copy(hxc_l_admitted, (size_t)hxc_l_g, &hxc_l_tmp_array_get_result_n7) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_array_element_owner_n10 = hxc_l_tmp_array_get_result_n7;
    hxc_l_choice = hxc_l_tmp_array_element_owner_n10;
    if (hxc_string_retain(hxc_l_choice) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_g = hxc_i32_add_wrapping(hxc_l_g, 1);
    hxc_string hxc_l_tmp_load_result_n10 = hxc_l_choice;
    bool hxc_l_tmp_string_equality_result_n11 = hxc_l_tmp_load_result_n10.data == NULL || hxc_l_value.data == NULL ? hxc_l_tmp_load_result_n10.data == hxc_l_value.data : hxc_l_tmp_load_result_n10.byte_length == hxc_l_value.byte_length && (hxc_l_tmp_load_result_n10.byte_length == 0 || memcmp(hxc_l_tmp_load_result_n10.data, hxc_l_value.data, hxc_l_tmp_load_result_n10.byte_length) == 0);
    if (hxc_l_tmp_string_equality_result_n11)
    {
      hxc_l_found = true;
    }
    if (hxc_string_release(&hxc_l_choice) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_array_element_owner_n10) != HXC_STATUS_OK)
    {
      abort();
    }
  }
  bool hxc_l_tmp_call_result_n15 = hxc_caxecraft_content_RuntimeSchemaReader_validProfile(hxc_l_value);
  bool hxc_l_tmp_short_circuit_result_n12 = !hxc_l_tmp_call_result_n15;
  if (!!hxc_l_tmp_call_result_n15)
  {
    hxc_l_tmp_short_circuit_result_n12 = !hxc_l_found;
  }
  if (!hxc_l_tmp_short_circuit_result_n12)
  {
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return hxc_l_value;
  }
  hxc_string hxc_l_tmp_enum_payload_0_owner_n13 = hxc_l_path;
  if (hxc_string_retain(hxc_l_tmp_enum_payload_0_owner_n13) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_enum_payload_0_owned_load_result_n18 = hxc_l_tmp_enum_payload_0_owner_n13;
  hxc_string hxc_l_tmp_enum_payload_1_owner_n14 = hxc_l_value;
  if (hxc_string_retain(hxc_l_tmp_enum_payload_1_owner_n14) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_tmp_instance_call_argument_1_owner_n15 = (struct hxc_caxecraft_content_RuntimeSchemaErrorKind){ .hxc_tag = hxc_caxecraft_content_RuntimeSchemaErrorKind_SchemaInvalidClosedValue, .hxc_payload.hxc_SchemaInvalidClosedValue.hxc_path = hxc_l_tmp_enum_payload_0_owned_load_result_n18, .hxc_payload.hxc_SchemaInvalidClosedValue.hxc_value = hxc_l_tmp_enum_payload_1_owner_n14 };
  hxc_caxecraft_content_RuntimeSchemaReader_reject(hxc_l_reader, hxc_l_node, hxc_l_tmp_instance_call_argument_1_owner_n15);
  hxc_string hxc_l_tmp_returned_string_owner_n16 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
  if (hxc_string_retain(hxc_l_tmp_returned_string_owner_n16) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_returned_string_owned_load_result_n23 = hxc_l_tmp_returned_string_owner_n16;
  hxc_enum_7ebbe54d_destroy(&hxc_l_tmp_instance_call_argument_1_owner_n15);
  if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return hxc_l_tmp_returned_string_owned_load_result_n23;
}

hxc_string hxc_caxecraft_content_RuntimeContentPack_readContentId(struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_reader, struct hxc_caxecraft_content_ContentJsonNode *hxc_l_node, hxc_string hxc_l_path)
{
  const void *volatile hxc_l_gc_roots[1] = { NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_node;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 1, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_returned_string_owner_n5 = { 0 };
  struct hxc_caxecraft_content_RuntimeSchemaErrorKind hxc_l_tmp_instance_call_argument_1_owner_n7 = { 0 };
  if (hxc_l_reader == NULL)
  {
    abort();
  }
  hxc_string hxc_l_tmp_instance_call_result_n0 = hxc_caxecraft_content_RuntimeSchemaReader_string(hxc_l_reader, hxc_l_node, hxc_l_path, 128);
  hxc_string hxc_l_value = hxc_l_tmp_instance_call_result_n0;
  bool hxc_l_tmp_string_null_equality_result_n4 = hxc_l_value.data == NULL;
  if (hxc_l_tmp_string_null_equality_result_n4)
  {
    hxc_l_tmp_returned_string_owner_n5 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_retain(hxc_l_tmp_returned_string_owner_n5) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_string hxc_l_tmp_returned_string_owned_load_result_n3 = hxc_l_tmp_returned_string_owner_n5;
    if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return hxc_l_tmp_returned_string_owned_load_result_n3;
  }
  bool hxc_l_tmp_call_result_n5 = hxc_caxecraft_content_RuntimeSchemaReader_validContentId(hxc_l_value);
  if (!!hxc_l_tmp_call_result_n5)
  {
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return hxc_l_value;
  }
  hxc_string hxc_l_tmp_enum_payload_0_owner_n6 = hxc_l_path;
  if (hxc_string_retain(hxc_l_tmp_enum_payload_0_owner_n6) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_tmp_instance_call_argument_1_owner_n7 = (struct hxc_caxecraft_content_RuntimeSchemaErrorKind){ .hxc_tag = hxc_caxecraft_content_RuntimeSchemaErrorKind_SchemaInvalidContentId, .hxc_payload.hxc_SchemaInvalidContentId.hxc_path = hxc_l_tmp_enum_payload_0_owner_n6 };
  hxc_caxecraft_content_RuntimeSchemaReader_reject(hxc_l_reader, hxc_l_node, hxc_l_tmp_instance_call_argument_1_owner_n7);
  hxc_string hxc_l_tmp_returned_string_owner_n8 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
  if (hxc_string_retain(hxc_l_tmp_returned_string_owner_n8) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_returned_string_owned_load_result_n9 = hxc_l_tmp_returned_string_owner_n8;
  hxc_enum_7ebbe54d_destroy(&hxc_l_tmp_instance_call_argument_1_owner_n7);
  if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return hxc_l_tmp_returned_string_owned_load_result_n9;
}

struct hxc_array_ref *hxc_caxecraft_content_RuntimeContentPack_readDrops(struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_reader, struct hxc_caxecraft_content_ContentJsonNode *hxc_l_node, struct hxc_caxecraft_content_RuntimeAssetInventory *hxc_l_assets)
{
  const void *volatile hxc_l_gc_roots[43] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_node;
  hxc_l_gc_roots[1] = (const void *)hxc_l_assets;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 43, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_string_concat_right_owner_n10 = { 0 };
  hxc_string hxc_l_tmp_string_concat_left_owner_n11 = { 0 };
  struct hxc_array_ref *hxc_l_tmp_instance_call_argument_2_owner_n13 = { 0 };
  hxc_string hxc_l_id = { 0 };
  hxc_string hxc_l_tmp_static_call_argument_2_owner_n17 = { 0 };
  hxc_string hxc_l_item = { 0 };
  hxc_string hxc_l_tmp_static_call_argument_2_owner_n20 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n22 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n24 = { 0 };
  hxc_string hxc_l_tmp_static_call_argument_2_owner_n26 = { 0 };
  hxc_string hxc_l_path = { 0 };
  if (hxc_l_reader == NULL)
  {
    abort();
  }
  struct hxc_array_ref *hxc_l_tmp_instance_call_result_n0 = hxc_caxecraft_content_RuntimeSchemaReader_array(hxc_l_reader, hxc_l_node, (hxc_string){ (const uint8_t *)"drops", 5, true, NULL }, 0, 128);
  hxc_l_gc_roots[2] = (const void *)hxc_l_tmp_instance_call_result_n0;
  struct hxc_array_ref *hxc_l_values = hxc_l_tmp_instance_call_result_n0;
  hxc_l_gc_roots[3] = (const void *)hxc_l_values;
  hxc_l_gc_roots[4] = (const void *)NULL;
  bool hxc_l_tmp_array_reference_equality_result_n4 = hxc_l_values == NULL;
  if (hxc_l_tmp_array_reference_equality_result_n4)
  {
    hxc_l_gc_roots[5] = (const void *)NULL;
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return NULL;
  }
  struct hxc_array_ref *hxc_l_tmp_array_create_result_n3 = NULL;
  if (hxc_gc_allocate(&hxc_program_gc, &hxc_array_a4eca502_descriptor, (void **)&hxc_l_tmp_array_create_result_n3) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_array_ref_init_in_place(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeDropDefinition *), _Alignof(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeDropDefinition *), NULL, NULL, NULL, NULL }, hxc_l_tmp_array_create_result_n3) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_gc_roots[6] = (const void *)hxc_l_tmp_array_create_result_n3;
  struct hxc_array_ref *hxc_l_result = hxc_l_tmp_array_create_result_n3;
  int32_t hxc_l_g = 0;
  hxc_l_gc_roots[7] = (const void *)hxc_l_values;
  int32_t hxc_l_tmp_array_length_result_n5;
  if (hxc_array_ref_length(hxc_l_values, &hxc_l_tmp_array_length_result_n5) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_g1 = hxc_l_tmp_array_length_result_n5;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n6 = hxc_l_g;
    if (!(hxc_l_tmp_load_result_n6 < hxc_l_g1))
    {
      break;
    }
    int32_t hxc_l_tmp_increment_load_result_n8 = hxc_l_g;
    hxc_l_g = hxc_i32_add_wrapping(hxc_l_tmp_increment_load_result_n8, 1);
    int32_t hxc_l_index = hxc_l_tmp_increment_load_result_n8;
    hxc_string hxc_l_tmp_std_string_int_result_n10 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_from_int32(hxc_l_index, hxc_default_allocator(), &hxc_l_tmp_std_string_int_result_n10) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_string_concat_right_owner_n10 = hxc_l_tmp_std_string_int_result_n10;
    hxc_string hxc_l_tmp_string_concat_result_n12 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref((hxc_string){ (const uint8_t *)"drops[", 6, true, NULL }, hxc_l_tmp_string_concat_right_owner_n10, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n12) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_string_concat_left_owner_n11 = hxc_l_tmp_string_concat_result_n12;
    hxc_string hxc_l_tmp_string_concat_result_n14 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_tmp_string_concat_left_owner_n11, (hxc_string){ (const uint8_t *)"]", 1, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n14) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_path = hxc_l_tmp_string_concat_result_n14;
    struct hxc_array_ref *hxc_l_tmp_load_result_n15 = hxc_l_values;
    hxc_l_gc_roots[8] = (const void *)hxc_l_tmp_load_result_n15;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_array_get_result_n17;
    if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n15, (size_t)hxc_l_index, &hxc_l_tmp_array_get_result_n17) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[9] = (const void *)hxc_l_tmp_array_get_result_n17;
    hxc_string hxc_l_tmp_load_result_n18 = hxc_l_path;
    struct hxc_array_ref *hxc_l_tmp_array_create_result_n19 = NULL;
    if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(hxc_string), _Alignof(hxc_string), NULL, hxc_array_87af1a2c_element_copy, hxc_array_87af1a2c_element_assign, hxc_array_87af1a2c_element_destroy }, &hxc_l_tmp_array_create_result_n19) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n19->value, &(hxc_string){ (const uint8_t *)"id", 2, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n19->value, &(hxc_string){ (const uint8_t *)"item", 4, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n19->value, &(hxc_string){ (const uint8_t *)"quantity", 8, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n19->value, &(hxc_string){ (const uint8_t *)"pickupRadiusMilli", 17, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n19->value, &(hxc_string){ (const uint8_t *)"presentation", 12, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_instance_call_argument_2_owner_n13 = hxc_l_tmp_array_create_result_n19;
    struct hxc_array_ref *hxc_l_tmp_instance_call_result_n21 = hxc_caxecraft_content_RuntimeSchemaReader_object(hxc_l_reader, hxc_l_tmp_array_get_result_n17, hxc_l_tmp_load_result_n18, hxc_l_tmp_instance_call_argument_2_owner_n13);
    hxc_l_gc_roots[10] = (const void *)hxc_l_tmp_instance_call_result_n21;
    struct hxc_array_ref *hxc_l_fields = hxc_l_tmp_instance_call_result_n21;
    hxc_l_gc_roots[11] = (const void *)hxc_l_fields;
    hxc_l_gc_roots[12] = (const void *)NULL;
    bool hxc_l_tmp_array_reference_equality_result_n14 = hxc_l_fields == NULL;
    if (hxc_l_tmp_array_reference_equality_result_n14)
    {
      hxc_l_gc_roots[14] = (const void *)NULL;
      if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n13) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_path) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n11) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n10) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return NULL;
    }
    hxc_l_gc_roots[15] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n25 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"id", 2, true, NULL });
    hxc_l_gc_roots[16] = (const void *)hxc_l_tmp_instance_call_result_n25;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_idNode = hxc_l_tmp_instance_call_result_n25;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_load_result_n26 = hxc_l_idNode;
    hxc_l_gc_roots[17] = (const void *)hxc_l_tmp_load_result_n26;
    hxc_string hxc_l_tmp_string_concat_result_n28 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".id", 3, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n28) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_static_call_argument_2_owner_n17 = hxc_l_tmp_string_concat_result_n28;
    hxc_string hxc_l_tmp_call_result_n30 = hxc_caxecraft_content_RuntimeContentPack_readContentId(hxc_l_reader, hxc_l_tmp_load_result_n26, hxc_l_tmp_static_call_argument_2_owner_n17);
    hxc_l_id = hxc_l_tmp_call_result_n30;
    hxc_l_gc_roots[18] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n32 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"item", 4, true, NULL });
    hxc_l_gc_roots[19] = (const void *)hxc_l_tmp_instance_call_result_n32;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_itemNode = hxc_l_tmp_instance_call_result_n32;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_load_result_n33 = hxc_l_itemNode;
    hxc_l_gc_roots[20] = (const void *)hxc_l_tmp_load_result_n33;
    hxc_string hxc_l_tmp_string_concat_result_n35 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".item", 5, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n35) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_static_call_argument_2_owner_n20 = hxc_l_tmp_string_concat_result_n35;
    hxc_string hxc_l_tmp_call_result_n37 = hxc_caxecraft_content_RuntimeContentPack_readContentId(hxc_l_reader, hxc_l_tmp_load_result_n33, hxc_l_tmp_static_call_argument_2_owner_n20);
    hxc_l_item = hxc_l_tmp_call_result_n37;
    hxc_l_gc_roots[21] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n39 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"quantity", 8, true, NULL });
    hxc_l_gc_roots[22] = (const void *)hxc_l_tmp_instance_call_result_n39;
    hxc_string hxc_l_tmp_string_concat_result_n41 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".quantity", 9, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n41) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_instance_call_argument_1_owner_n22 = hxc_l_tmp_string_concat_result_n41;
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_instance_call_result_n43 = hxc_caxecraft_content_RuntimeSchemaReader_integer(hxc_l_reader, hxc_l_tmp_instance_call_result_n39, hxc_l_tmp_instance_call_argument_1_owner_n22, 1, 64);
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_quantity = hxc_l_tmp_instance_call_result_n43;
    hxc_l_gc_roots[23] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n45 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"pickupRadiusMilli", 17, true, NULL });
    hxc_l_gc_roots[24] = (const void *)hxc_l_tmp_instance_call_result_n45;
    hxc_string hxc_l_tmp_string_concat_result_n47 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".pickupRadiusMilli", 18, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n47) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_instance_call_argument_1_owner_n24 = hxc_l_tmp_string_concat_result_n47;
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_instance_call_result_n49 = hxc_caxecraft_content_RuntimeSchemaReader_integer(hxc_l_reader, hxc_l_tmp_instance_call_result_n45, hxc_l_tmp_instance_call_argument_1_owner_n24, 100, 32000);
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_radius = hxc_l_tmp_instance_call_result_n49;
    hxc_l_gc_roots[25] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n51 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"presentation", 12, true, NULL });
    hxc_l_gc_roots[26] = (const void *)hxc_l_tmp_instance_call_result_n51;
    hxc_string hxc_l_tmp_string_concat_result_n53 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".presentation", 13, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n53) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_static_call_argument_2_owner_n26 = hxc_l_tmp_string_concat_result_n53;
    struct hxc_caxecraft_content_RuntimePresentation *hxc_l_tmp_call_result_n55 = hxc_caxecraft_content_RuntimeContentPack_readPresentation(hxc_l_reader, hxc_l_tmp_instance_call_result_n51, hxc_l_tmp_static_call_argument_2_owner_n26, hxc_l_assets);
    hxc_l_gc_roots[27] = (const void *)hxc_l_tmp_call_result_n55;
    struct hxc_caxecraft_content_RuntimePresentation *hxc_l_presentation = hxc_l_tmp_call_result_n55;
    struct hxc_optional_caxecraft_content_RuntimeSchemaDiagnostic hxc_l_tmp_class_field_load_result_n56 = (*hxc_l_reader).hxc_failure;
    bool hxc_l_tmp_short_circuit_result_n27 = hxc_l_tmp_class_field_load_result_n56.hxc_has_value;
    if (!hxc_l_tmp_class_field_load_result_n56.hxc_has_value)
    {
      bool hxc_l_tmp_string_null_equality_result_n28 = hxc_l_id.data == NULL;
      hxc_l_tmp_short_circuit_result_n27 = hxc_l_tmp_string_null_equality_result_n28;
    }
    bool hxc_l_tmp_short_circuit_load_result_n59 = hxc_l_tmp_short_circuit_result_n27;
    bool hxc_l_tmp_short_circuit_result_n29 = hxc_l_tmp_short_circuit_load_result_n59;
    if (!hxc_l_tmp_short_circuit_load_result_n59)
    {
      bool hxc_l_tmp_string_null_equality_result_n30 = hxc_l_item.data == NULL;
      hxc_l_tmp_short_circuit_result_n29 = hxc_l_tmp_string_null_equality_result_n30;
    }
    bool hxc_l_tmp_short_circuit_load_result_n62 = hxc_l_tmp_short_circuit_result_n29;
    bool hxc_l_tmp_short_circuit_result_n31 = hxc_l_tmp_short_circuit_load_result_n62;
    if (!hxc_l_tmp_short_circuit_load_result_n62)
    {
      hxc_l_tmp_short_circuit_result_n31 = !hxc_l_quantity.hxc_has_value;
    }
    bool hxc_l_tmp_short_circuit_load_result_n64 = hxc_l_tmp_short_circuit_result_n31;
    bool hxc_l_tmp_short_circuit_result_n32 = hxc_l_tmp_short_circuit_load_result_n64;
    if (!hxc_l_tmp_short_circuit_load_result_n64)
    {
      hxc_l_tmp_short_circuit_result_n32 = !hxc_l_radius.hxc_has_value;
    }
    bool hxc_l_tmp_short_circuit_load_result_n66 = hxc_l_tmp_short_circuit_result_n32;
    bool hxc_l_tmp_short_circuit_result_n33 = hxc_l_tmp_short_circuit_load_result_n66;
    if (!hxc_l_tmp_short_circuit_load_result_n66)
    {
      hxc_l_gc_roots[28] = (const void *)hxc_l_presentation;
      hxc_l_gc_roots[29] = (const void *)NULL;
      hxc_l_tmp_short_circuit_result_n33 = hxc_l_presentation == NULL;
    }
    if (hxc_l_tmp_short_circuit_result_n33)
    {
      hxc_l_gc_roots[30] = (const void *)NULL;
      if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n26) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n24) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n22) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_item) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n20) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_id) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n17) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n13) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_path) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n11) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n10) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return NULL;
    }
    struct hxc_array_ref *hxc_l_tmp_load_result_n69 = hxc_l_result;
    hxc_l_gc_roots[31] = (const void *)hxc_l_tmp_load_result_n69;
    hxc_string hxc_l_tmp_load_result_n70 = hxc_l_id;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_load_result_n71 = hxc_l_idNode;
    hxc_l_gc_roots[32] = (const void *)hxc_l_tmp_load_result_n71;
    if (hxc_l_tmp_load_result_n71 == NULL)
    {
      abort();
    }
    int32_t hxc_l_tmp_class_field_load_result_n72 = (*hxc_l_tmp_load_result_n71).hxc_line;
    hxc_l_gc_roots[33] = (const void *)hxc_l_idNode;
    int32_t hxc_l_tmp_class_field_load_result_n74 = (*hxc_l_idNode).hxc_column;
    hxc_string hxc_l_tmp_load_result_n75 = hxc_l_item;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_load_result_n76 = hxc_l_itemNode;
    hxc_l_gc_roots[34] = (const void *)hxc_l_tmp_load_result_n76;
    if (hxc_l_tmp_load_result_n76 == NULL)
    {
      abort();
    }
    int32_t hxc_l_tmp_class_field_load_result_n77 = (*hxc_l_tmp_load_result_n76).hxc_line;
    hxc_l_gc_roots[35] = (const void *)hxc_l_itemNode;
    int32_t hxc_l_tmp_class_field_load_result_n79 = (*hxc_l_itemNode).hxc_column;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_tmp_managed_class_result_n80 = NULL;
    if (hxc_gc_allocate(&hxc_program_gc, &hxc_caxecraft_content_RuntimeContentPack_RuntimeReference_descriptor, (void **)&hxc_l_tmp_managed_class_result_n80) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[36] = (const void *)hxc_l_tmp_managed_class_result_n80;
    hxc_compiler_constructor_caxecraft_content_RuntimeContentPack_RuntimeReference(hxc_l_tmp_managed_class_result_n80, hxc_l_tmp_load_result_n75, hxc_l_tmp_class_field_load_result_n77, hxc_l_tmp_class_field_load_result_n79);
    hxc_l_gc_roots[37] = (const void *)hxc_l_tmp_managed_class_result_n80;
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_load_result_n81 = hxc_l_quantity;
    if (!hxc_l_tmp_load_result_n81.hxc_has_value)
    {
      abort();
    }
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_load_result_n83 = hxc_l_radius;
    if (!hxc_l_tmp_load_result_n83.hxc_has_value)
    {
      abort();
    }
    struct hxc_caxecraft_content_RuntimePresentation *hxc_l_tmp_load_result_n85 = hxc_l_presentation;
    hxc_l_gc_roots[38] = (const void *)hxc_l_tmp_load_result_n85;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeDropDefinition *hxc_l_tmp_managed_class_result_n86 = NULL;
    if (hxc_gc_allocate(&hxc_program_gc, &hxc_caxecraft_content_RuntimeContentPack_RuntimeDropDefinition_descriptor, (void **)&hxc_l_tmp_managed_class_result_n86) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[39] = (const void *)hxc_l_tmp_managed_class_result_n86;
    hxc_compiler_constructor_caxecraft_content_RuntimeContentPack_RuntimeDropDefinition(hxc_l_tmp_managed_class_result_n86, hxc_l_tmp_load_result_n70, hxc_l_tmp_class_field_load_result_n72, hxc_l_tmp_class_field_load_result_n74, hxc_l_tmp_managed_class_result_n80, hxc_l_tmp_load_result_n81.hxc_value, hxc_l_tmp_load_result_n83.hxc_value, hxc_l_tmp_load_result_n85);
    hxc_l_gc_roots[40] = (const void *)hxc_l_tmp_managed_class_result_n86;
    int32_t hxc_l_tmp_array_push_result_n87;
    if (hxc_array_ref_push_copy(hxc_l_tmp_load_result_n69, &(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeDropDefinition *){ hxc_l_tmp_managed_class_result_n86 }, &hxc_l_tmp_array_push_result_n87) != HXC_STATUS_OK)
    {
      abort();
    }
    (void)hxc_l_tmp_array_push_result_n87;
    if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n26) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n24) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n22) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_item) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n20) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_id) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n17) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n13) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_path) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n11) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n10) != HXC_STATUS_OK)
    {
      abort();
    }
  }
  hxc_l_gc_roots[13] = (const void *)hxc_l_result;
  bool hxc_l_tmp_call_result_n89 = hxc_caxecraft_content_RuntimeContentPack_validateDropOrder(hxc_l_reader, (hxc_string){ (const uint8_t *)"drops", 5, true, NULL }, hxc_l_result);
  if (!hxc_l_tmp_call_result_n89)
  {
    hxc_l_gc_roots[42] = (const void *)NULL;
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return NULL;
  }
  hxc_l_gc_roots[41] = (const void *)hxc_l_result;
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return hxc_l_result;
}

struct hxc_array_ref *hxc_caxecraft_content_RuntimeContentPack_readEditorObjects(struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_reader, struct hxc_caxecraft_content_ContentJsonNode *hxc_l_node)
{
  const void *volatile hxc_l_gc_roots[122] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_node;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 122, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_string_concat_left_owner_n10 = { 0 };
  struct hxc_array_ref *hxc_l_tmp_instance_call_argument_2_owner_n12 = { 0 };
  hxc_string hxc_l_id = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n16 = { 0 };
  hxc_string hxc_l_kind = { 0 };
  hxc_string hxc_l_tmp_static_call_argument_2_owner_n18 = { 0 };
  struct hxc_array_ref *hxc_l_tmp_static_call_argument_3_owner_n19 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n21 = { 0 };
  struct hxc_array_ref *hxc_l_tmp_instance_call_argument_2_owner_n22 = { 0 };
  hxc_string hxc_l_labelEn = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n25 = { 0 };
  hxc_string hxc_l_labelEsMx = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n27 = { 0 };
  hxc_string hxc_l_objectType = { 0 };
  hxc_string hxc_l_tmp_static_call_argument_2_owner_n30 = { 0 };
  hxc_string hxc_l_initialState = { 0 };
  hxc_string hxc_l_tmp_static_call_argument_2_owner_n33 = { 0 };
  struct hxc_optional_caxecraft_content_LocatedOptionalString hxc_l_activeState = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n36 = { 0 };
  struct hxc_optional_caxecraft_content_LocatedOptionalString hxc_l_targetObjectType = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n39 = { 0 };
  struct hxc_optional_caxecraft_content_LocatedOptionalString hxc_l_targetInitialState = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n42 = { 0 };
  struct hxc_optional_caxecraft_content_LocatedOptionalString hxc_l_targetActiveState = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n45 = { 0 };
  struct hxc_caxecraft_content_RuntimeSchemaErrorKind hxc_l_tmp_instance_call_argument_1_owner_n64 = { 0 };
  hxc_string hxc_l_active = { 0 };
  hxc_string hxc_l_targetType = { 0 };
  hxc_string hxc_l_targetInitial = { 0 };
  hxc_string hxc_l_targetActive = { 0 };
  hxc_string hxc_l_path = { 0 };
  struct hxc_caxecraft_content_RuntimeSchemaErrorKind hxc_l_tmp_instance_call_argument_1_owner_n80 = { 0 };
  struct hxc_caxecraft_content_RuntimeSchemaErrorKind hxc_l_tmp_instance_call_argument_1_owner_n88 = { 0 };
  hxc_string hxc_l_tmp_string_concat_right_owner_n9 = { 0 };
  if (hxc_l_reader == NULL)
  {
    abort();
  }
  struct hxc_array_ref *hxc_l_tmp_instance_call_result_n0 = hxc_caxecraft_content_RuntimeSchemaReader_array(hxc_l_reader, hxc_l_node, (hxc_string){ (const uint8_t *)"editorObjects", 13, true, NULL }, 0, 64);
  hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_instance_call_result_n0;
  struct hxc_array_ref *hxc_l_values = hxc_l_tmp_instance_call_result_n0;
  hxc_l_gc_roots[2] = (const void *)hxc_l_values;
  hxc_l_gc_roots[3] = (const void *)NULL;
  bool hxc_l_tmp_array_reference_equality_result_n3 = hxc_l_values == NULL;
  if (hxc_l_tmp_array_reference_equality_result_n3)
  {
    hxc_l_gc_roots[4] = (const void *)NULL;
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return NULL;
  }
  struct hxc_array_ref *hxc_l_tmp_array_create_result_n3 = NULL;
  if (hxc_gc_allocate(&hxc_program_gc, &hxc_array_edc6d5df_descriptor, (void **)&hxc_l_tmp_array_create_result_n3) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_array_ref_init_in_place(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectDefinition *), _Alignof(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectDefinition *), NULL, NULL, NULL, NULL }, hxc_l_tmp_array_create_result_n3) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_gc_roots[5] = (const void *)hxc_l_tmp_array_create_result_n3;
  struct hxc_array_ref *hxc_l_result = hxc_l_tmp_array_create_result_n3;
  int32_t hxc_l_g = 0;
  hxc_l_gc_roots[6] = (const void *)hxc_l_values;
  int32_t hxc_l_tmp_array_length_result_n5;
  if (hxc_array_ref_length(hxc_l_values, &hxc_l_tmp_array_length_result_n5) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_g1 = hxc_l_tmp_array_length_result_n5;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n6 = hxc_l_g;
    if (!(hxc_l_tmp_load_result_n6 < hxc_l_g1))
    {
      break;
    }
    int32_t hxc_l_tmp_increment_load_result_n8 = hxc_l_g;
    hxc_l_g = hxc_i32_add_wrapping(hxc_l_tmp_increment_load_result_n8, 1);
    int32_t hxc_l_index = hxc_l_tmp_increment_load_result_n8;
    hxc_string hxc_l_tmp_std_string_int_result_n10 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_from_int32(hxc_l_index, hxc_default_allocator(), &hxc_l_tmp_std_string_int_result_n10) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_string_concat_right_owner_n9 = hxc_l_tmp_std_string_int_result_n10;
    hxc_string hxc_l_tmp_string_concat_result_n12 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref((hxc_string){ (const uint8_t *)"editorObjects[", 14, true, NULL }, hxc_l_tmp_string_concat_right_owner_n9, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n12) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_string_concat_left_owner_n10 = hxc_l_tmp_string_concat_result_n12;
    hxc_string hxc_l_tmp_string_concat_result_n14 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_tmp_string_concat_left_owner_n10, (hxc_string){ (const uint8_t *)"]", 1, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n14) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_path = hxc_l_tmp_string_concat_result_n14;
    struct hxc_array_ref *hxc_l_tmp_load_result_n15 = hxc_l_values;
    hxc_l_gc_roots[7] = (const void *)hxc_l_tmp_load_result_n15;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_array_get_result_n17;
    if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n15, (size_t)hxc_l_index, &hxc_l_tmp_array_get_result_n17) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[8] = (const void *)hxc_l_tmp_array_get_result_n17;
    hxc_string hxc_l_tmp_load_result_n18 = hxc_l_path;
    struct hxc_array_ref *hxc_l_tmp_array_create_result_n19 = NULL;
    if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(hxc_string), _Alignof(hxc_string), NULL, hxc_array_87af1a2c_element_copy, hxc_array_87af1a2c_element_assign, hxc_array_87af1a2c_element_destroy }, &hxc_l_tmp_array_create_result_n19) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n19->value, &(hxc_string){ (const uint8_t *)"id", 2, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n19->value, &(hxc_string){ (const uint8_t *)"kind", 4, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n19->value, &(hxc_string){ (const uint8_t *)"label", 5, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n19->value, &(hxc_string){ (const uint8_t *)"objectType", 10, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n19->value, &(hxc_string){ (const uint8_t *)"initialState", 12, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n19->value, &(hxc_string){ (const uint8_t *)"activeState", 11, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n19->value, &(hxc_string){ (const uint8_t *)"targetObjectType", 16, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n19->value, &(hxc_string){ (const uint8_t *)"targetInitialState", 18, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n19->value, &(hxc_string){ (const uint8_t *)"targetActiveState", 17, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_instance_call_argument_2_owner_n12 = hxc_l_tmp_array_create_result_n19;
    struct hxc_array_ref *hxc_l_tmp_instance_call_result_n21 = hxc_caxecraft_content_RuntimeSchemaReader_object(hxc_l_reader, hxc_l_tmp_array_get_result_n17, hxc_l_tmp_load_result_n18, hxc_l_tmp_instance_call_argument_2_owner_n12);
    hxc_l_gc_roots[9] = (const void *)hxc_l_tmp_instance_call_result_n21;
    struct hxc_array_ref *hxc_l_fields = hxc_l_tmp_instance_call_result_n21;
    hxc_l_gc_roots[10] = (const void *)hxc_l_fields;
    hxc_l_gc_roots[11] = (const void *)NULL;
    bool hxc_l_tmp_array_reference_equality_result_n13 = hxc_l_fields == NULL;
    if (hxc_l_tmp_array_reference_equality_result_n13)
    {
      hxc_l_gc_roots[13] = (const void *)NULL;
      if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n12) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_path) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n10) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n9) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return NULL;
    }
    hxc_l_gc_roots[14] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n25 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"id", 2, true, NULL });
    hxc_l_gc_roots[15] = (const void *)hxc_l_tmp_instance_call_result_n25;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_idNode = hxc_l_tmp_instance_call_result_n25;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_load_result_n26 = hxc_l_idNode;
    hxc_l_gc_roots[16] = (const void *)hxc_l_tmp_load_result_n26;
    hxc_string hxc_l_tmp_string_concat_result_n28 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".id", 3, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n28) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_instance_call_argument_1_owner_n16 = hxc_l_tmp_string_concat_result_n28;
    hxc_string hxc_l_tmp_instance_call_result_n30 = hxc_caxecraft_content_RuntimeSchemaReader_string(hxc_l_reader, hxc_l_tmp_load_result_n26, hxc_l_tmp_instance_call_argument_1_owner_n16, 64);
    hxc_l_id = hxc_l_tmp_instance_call_result_n30;
    hxc_l_gc_roots[17] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n32 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"kind", 4, true, NULL });
    hxc_l_gc_roots[18] = (const void *)hxc_l_tmp_instance_call_result_n32;
    hxc_string hxc_l_tmp_string_concat_result_n34 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".kind", 5, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n34) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_static_call_argument_2_owner_n18 = hxc_l_tmp_string_concat_result_n34;
    hxc_string hxc_l_tmp_static_call_argument_2_borrow_result_n35 = hxc_l_tmp_static_call_argument_2_owner_n18;
    struct hxc_array_ref *hxc_l_tmp_array_create_result_n36 = NULL;
    if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(hxc_string), _Alignof(hxc_string), NULL, hxc_array_87af1a2c_element_copy, hxc_array_87af1a2c_element_assign, hxc_array_87af1a2c_element_destroy }, &hxc_l_tmp_array_create_result_n36) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n36->value, &(hxc_string){ (const uint8_t *)"linked-stateful-pair", 20, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n36->value, &(hxc_string){ (const uint8_t *)"stateful-object", 15, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_static_call_argument_3_owner_n19 = hxc_l_tmp_array_create_result_n36;
    hxc_string hxc_l_tmp_call_result_n38 = hxc_caxecraft_content_RuntimeContentPack_readClosed(hxc_l_reader, hxc_l_tmp_instance_call_result_n32, hxc_l_tmp_static_call_argument_2_borrow_result_n35, hxc_l_tmp_static_call_argument_3_owner_n19);
    hxc_l_kind = hxc_l_tmp_call_result_n38;
    hxc_l_gc_roots[19] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n40 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"label", 5, true, NULL });
    hxc_l_gc_roots[20] = (const void *)hxc_l_tmp_instance_call_result_n40;
    hxc_string hxc_l_tmp_string_concat_result_n42 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".label", 6, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n42) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_instance_call_argument_1_owner_n21 = hxc_l_tmp_string_concat_result_n42;
    hxc_string hxc_l_tmp_instance_call_argument_1_borrow_result_n43 = hxc_l_tmp_instance_call_argument_1_owner_n21;
    struct hxc_array_ref *hxc_l_tmp_array_create_result_n44 = NULL;
    if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(hxc_string), _Alignof(hxc_string), NULL, hxc_array_87af1a2c_element_copy, hxc_array_87af1a2c_element_assign, hxc_array_87af1a2c_element_destroy }, &hxc_l_tmp_array_create_result_n44) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n44->value, &(hxc_string){ (const uint8_t *)"en", 2, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n44->value, &(hxc_string){ (const uint8_t *)"es-MX", 5, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_instance_call_argument_2_owner_n22 = hxc_l_tmp_array_create_result_n44;
    struct hxc_array_ref *hxc_l_tmp_instance_call_result_n46 = hxc_caxecraft_content_RuntimeSchemaReader_object(hxc_l_reader, hxc_l_tmp_instance_call_result_n40, hxc_l_tmp_instance_call_argument_1_borrow_result_n43, hxc_l_tmp_instance_call_argument_2_owner_n22);
    hxc_l_gc_roots[21] = (const void *)hxc_l_tmp_instance_call_result_n46;
    struct hxc_array_ref *hxc_l_labelFields = hxc_l_tmp_instance_call_result_n46;
    hxc_l_gc_roots[22] = (const void *)hxc_l_labelFields;
    hxc_l_gc_roots[23] = (const void *)NULL;
    bool hxc_l_tmp_array_reference_equality_result_n23 = hxc_l_labelFields == NULL;
    if (hxc_l_tmp_array_reference_equality_result_n23)
    {
      hxc_l_gc_roots[24] = (const void *)NULL;
      if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n22) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n21) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_kind) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_ref_release(hxc_l_tmp_static_call_argument_3_owner_n19) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n18) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_id) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n16) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n12) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_path) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n10) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n9) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return NULL;
    }
    hxc_l_gc_roots[25] = (const void *)hxc_l_labelFields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n50 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_labelFields, (hxc_string){ (const uint8_t *)"en", 2, true, NULL });
    hxc_l_gc_roots[26] = (const void *)hxc_l_tmp_instance_call_result_n50;
    hxc_string hxc_l_tmp_string_concat_result_n52 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".label.en", 9, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n52) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_instance_call_argument_1_owner_n25 = hxc_l_tmp_string_concat_result_n52;
    hxc_string hxc_l_tmp_instance_call_result_n54 = hxc_caxecraft_content_RuntimeSchemaReader_string(hxc_l_reader, hxc_l_tmp_instance_call_result_n50, hxc_l_tmp_instance_call_argument_1_owner_n25, 64);
    hxc_l_labelEn = hxc_l_tmp_instance_call_result_n54;
    hxc_l_gc_roots[27] = (const void *)hxc_l_labelFields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n56 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_labelFields, (hxc_string){ (const uint8_t *)"es-MX", 5, true, NULL });
    hxc_l_gc_roots[28] = (const void *)hxc_l_tmp_instance_call_result_n56;
    hxc_string hxc_l_tmp_string_concat_result_n58 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".label.es-MX", 12, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n58) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_instance_call_argument_1_owner_n27 = hxc_l_tmp_string_concat_result_n58;
    hxc_string hxc_l_tmp_instance_call_result_n60 = hxc_caxecraft_content_RuntimeSchemaReader_string(hxc_l_reader, hxc_l_tmp_instance_call_result_n56, hxc_l_tmp_instance_call_argument_1_owner_n27, 64);
    hxc_l_labelEsMx = hxc_l_tmp_instance_call_result_n60;
    hxc_l_gc_roots[29] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n62 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"objectType", 10, true, NULL });
    hxc_l_gc_roots[30] = (const void *)hxc_l_tmp_instance_call_result_n62;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_objectNode = hxc_l_tmp_instance_call_result_n62;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_load_result_n63 = hxc_l_objectNode;
    hxc_l_gc_roots[31] = (const void *)hxc_l_tmp_load_result_n63;
    hxc_string hxc_l_tmp_string_concat_result_n65 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".objectType", 11, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n65) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_static_call_argument_2_owner_n30 = hxc_l_tmp_string_concat_result_n65;
    hxc_string hxc_l_tmp_call_result_n67 = hxc_caxecraft_content_RuntimeContentPack_readContentId(hxc_l_reader, hxc_l_tmp_load_result_n63, hxc_l_tmp_static_call_argument_2_owner_n30);
    hxc_l_objectType = hxc_l_tmp_call_result_n67;
    hxc_l_gc_roots[32] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n69 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"initialState", 12, true, NULL });
    hxc_l_gc_roots[33] = (const void *)hxc_l_tmp_instance_call_result_n69;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_stateNode = hxc_l_tmp_instance_call_result_n69;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_load_result_n70 = hxc_l_stateNode;
    hxc_l_gc_roots[34] = (const void *)hxc_l_tmp_load_result_n70;
    hxc_string hxc_l_tmp_string_concat_result_n72 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".initialState", 13, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n72) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_static_call_argument_2_owner_n33 = hxc_l_tmp_string_concat_result_n72;
    hxc_string hxc_l_tmp_call_result_n74 = hxc_caxecraft_content_RuntimeContentPack_readContentId(hxc_l_reader, hxc_l_tmp_load_result_n70, hxc_l_tmp_static_call_argument_2_owner_n33);
    hxc_l_initialState = hxc_l_tmp_call_result_n74;
    hxc_l_gc_roots[35] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n76 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"activeState", 11, true, NULL });
    hxc_l_gc_roots[36] = (const void *)hxc_l_tmp_instance_call_result_n76;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_activeNode = hxc_l_tmp_instance_call_result_n76;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_load_result_n77 = hxc_l_activeNode;
    hxc_l_gc_roots[37] = (const void *)hxc_l_tmp_load_result_n77;
    hxc_string hxc_l_tmp_string_concat_result_n79 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".activeState", 12, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n79) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_instance_call_argument_1_owner_n36 = hxc_l_tmp_string_concat_result_n79;
    struct hxc_optional_caxecraft_content_LocatedOptionalString hxc_l_tmp_instance_call_result_n81 = hxc_caxecraft_content_RuntimeSchemaReader_nullableContentId(hxc_l_reader, hxc_l_tmp_load_result_n77, hxc_l_tmp_instance_call_argument_1_owner_n36);
    hxc_l_activeState = hxc_l_tmp_instance_call_result_n81;
    hxc_l_gc_roots[38] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n83 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"targetObjectType", 16, true, NULL });
    hxc_l_gc_roots[39] = (const void *)hxc_l_tmp_instance_call_result_n83;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_targetObjectNode = hxc_l_tmp_instance_call_result_n83;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_load_result_n84 = hxc_l_targetObjectNode;
    hxc_l_gc_roots[40] = (const void *)hxc_l_tmp_load_result_n84;
    hxc_string hxc_l_tmp_string_concat_result_n86 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".targetObjectType", 17, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n86) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_instance_call_argument_1_owner_n39 = hxc_l_tmp_string_concat_result_n86;
    struct hxc_optional_caxecraft_content_LocatedOptionalString hxc_l_tmp_instance_call_result_n88 = hxc_caxecraft_content_RuntimeSchemaReader_nullableContentId(hxc_l_reader, hxc_l_tmp_load_result_n84, hxc_l_tmp_instance_call_argument_1_owner_n39);
    hxc_l_targetObjectType = hxc_l_tmp_instance_call_result_n88;
    hxc_l_gc_roots[41] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n90 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"targetInitialState", 18, true, NULL });
    hxc_l_gc_roots[42] = (const void *)hxc_l_tmp_instance_call_result_n90;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_targetInitialNode = hxc_l_tmp_instance_call_result_n90;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_load_result_n91 = hxc_l_targetInitialNode;
    hxc_l_gc_roots[43] = (const void *)hxc_l_tmp_load_result_n91;
    hxc_string hxc_l_tmp_string_concat_result_n93 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".targetInitialState", 19, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n93) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_instance_call_argument_1_owner_n42 = hxc_l_tmp_string_concat_result_n93;
    struct hxc_optional_caxecraft_content_LocatedOptionalString hxc_l_tmp_instance_call_result_n95 = hxc_caxecraft_content_RuntimeSchemaReader_nullableContentId(hxc_l_reader, hxc_l_tmp_load_result_n91, hxc_l_tmp_instance_call_argument_1_owner_n42);
    hxc_l_targetInitialState = hxc_l_tmp_instance_call_result_n95;
    hxc_l_gc_roots[44] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n97 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"targetActiveState", 17, true, NULL });
    hxc_l_gc_roots[45] = (const void *)hxc_l_tmp_instance_call_result_n97;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_targetActiveNode = hxc_l_tmp_instance_call_result_n97;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_load_result_n98 = hxc_l_targetActiveNode;
    hxc_l_gc_roots[46] = (const void *)hxc_l_tmp_load_result_n98;
    hxc_string hxc_l_tmp_string_concat_result_n100 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".targetActiveState", 18, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n100) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_instance_call_argument_1_owner_n45 = hxc_l_tmp_string_concat_result_n100;
    struct hxc_optional_caxecraft_content_LocatedOptionalString hxc_l_tmp_instance_call_result_n102 = hxc_caxecraft_content_RuntimeSchemaReader_nullableContentId(hxc_l_reader, hxc_l_tmp_load_result_n98, hxc_l_tmp_instance_call_argument_1_owner_n45);
    hxc_l_targetActiveState = hxc_l_tmp_instance_call_result_n102;
    bool hxc_l_tmp_string_null_equality_result_n46 = hxc_l_id.data == NULL;
    bool hxc_l_tmp_string_null_equality_result_result_n104 = hxc_l_tmp_string_null_equality_result_n46;
    bool hxc_l_tmp_short_circuit_result_n47 = hxc_l_tmp_string_null_equality_result_result_n104;
    if (!hxc_l_tmp_string_null_equality_result_result_n104)
    {
      bool hxc_l_tmp_call_result_n106 = hxc_caxecraft_content_RuntimeSchemaReader_validProfile(hxc_l_id);
      hxc_l_tmp_short_circuit_result_n47 = !hxc_l_tmp_call_result_n106;
    }
    bool hxc_l_tmp_short_circuit_load_result_n107 = hxc_l_tmp_short_circuit_result_n47;
    bool hxc_l_tmp_short_circuit_result_n48 = hxc_l_tmp_short_circuit_load_result_n107;
    if (!hxc_l_tmp_short_circuit_load_result_n107)
    {
      bool hxc_l_tmp_string_null_equality_result_n49 = hxc_l_kind.data == NULL;
      hxc_l_tmp_short_circuit_result_n48 = hxc_l_tmp_string_null_equality_result_n49;
    }
    bool hxc_l_tmp_short_circuit_load_result_n110 = hxc_l_tmp_short_circuit_result_n48;
    bool hxc_l_tmp_short_circuit_result_n50 = hxc_l_tmp_short_circuit_load_result_n110;
    if (!hxc_l_tmp_short_circuit_load_result_n110)
    {
      bool hxc_l_tmp_string_null_equality_result_n51 = hxc_l_labelEn.data == NULL;
      hxc_l_tmp_short_circuit_result_n50 = hxc_l_tmp_string_null_equality_result_n51;
    }
    bool hxc_l_tmp_short_circuit_load_result_n113 = hxc_l_tmp_short_circuit_result_n50;
    bool hxc_l_tmp_short_circuit_result_n52 = hxc_l_tmp_short_circuit_load_result_n113;
    if (!hxc_l_tmp_short_circuit_load_result_n113)
    {
      bool hxc_l_tmp_string_null_equality_result_n53 = hxc_l_labelEsMx.data == NULL;
      hxc_l_tmp_short_circuit_result_n52 = hxc_l_tmp_string_null_equality_result_n53;
    }
    bool hxc_l_tmp_short_circuit_load_result_n116 = hxc_l_tmp_short_circuit_result_n52;
    bool hxc_l_tmp_short_circuit_result_n54 = hxc_l_tmp_short_circuit_load_result_n116;
    if (!hxc_l_tmp_short_circuit_load_result_n116)
    {
      bool hxc_l_tmp_string_null_equality_result_n55 = hxc_l_objectType.data == NULL;
      hxc_l_tmp_short_circuit_result_n54 = hxc_l_tmp_string_null_equality_result_n55;
    }
    bool hxc_l_tmp_short_circuit_load_result_n119 = hxc_l_tmp_short_circuit_result_n54;
    bool hxc_l_tmp_short_circuit_result_n56 = hxc_l_tmp_short_circuit_load_result_n119;
    if (!hxc_l_tmp_short_circuit_load_result_n119)
    {
      bool hxc_l_tmp_string_null_equality_result_n57 = hxc_l_initialState.data == NULL;
      hxc_l_tmp_short_circuit_result_n56 = hxc_l_tmp_string_null_equality_result_n57;
    }
    bool hxc_l_tmp_short_circuit_load_result_n122 = hxc_l_tmp_short_circuit_result_n56;
    bool hxc_l_tmp_short_circuit_result_n58 = hxc_l_tmp_short_circuit_load_result_n122;
    if (!hxc_l_tmp_short_circuit_load_result_n122)
    {
      hxc_l_tmp_short_circuit_result_n58 = !hxc_l_activeState.hxc_has_value;
    }
    bool hxc_l_tmp_short_circuit_load_result_n124 = hxc_l_tmp_short_circuit_result_n58;
    bool hxc_l_tmp_short_circuit_result_n59 = hxc_l_tmp_short_circuit_load_result_n124;
    if (!hxc_l_tmp_short_circuit_load_result_n124)
    {
      hxc_l_tmp_short_circuit_result_n59 = !hxc_l_targetObjectType.hxc_has_value;
    }
    bool hxc_l_tmp_short_circuit_load_result_n126 = hxc_l_tmp_short_circuit_result_n59;
    bool hxc_l_tmp_short_circuit_result_n60 = hxc_l_tmp_short_circuit_load_result_n126;
    if (!hxc_l_tmp_short_circuit_load_result_n126)
    {
      hxc_l_tmp_short_circuit_result_n60 = !hxc_l_targetInitialState.hxc_has_value;
    }
    bool hxc_l_tmp_short_circuit_load_result_n128 = hxc_l_tmp_short_circuit_result_n60;
    bool hxc_l_tmp_short_circuit_result_n61 = hxc_l_tmp_short_circuit_load_result_n128;
    if (!hxc_l_tmp_short_circuit_load_result_n128)
    {
      hxc_l_tmp_short_circuit_result_n61 = !hxc_l_targetActiveState.hxc_has_value;
    }
    if (!hxc_l_tmp_short_circuit_result_n61)
    {
      hxc_string hxc_l_tmp_load_result_n141 = hxc_l_objectType;
      struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_load_result_n142 = hxc_l_objectNode;
      hxc_l_gc_roots[47] = (const void *)hxc_l_tmp_load_result_n142;
      if (hxc_l_tmp_load_result_n142 == NULL)
      {
        abort();
      }
      int32_t hxc_l_tmp_class_field_load_result_n143 = (*hxc_l_tmp_load_result_n142).hxc_line;
      hxc_l_gc_roots[48] = (const void *)hxc_l_objectNode;
      int32_t hxc_l_tmp_class_field_load_result_n145 = (*hxc_l_objectNode).hxc_column;
      struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_tmp_managed_class_result_n146 = NULL;
      if (hxc_gc_allocate(&hxc_program_gc, &hxc_caxecraft_content_RuntimeContentPack_RuntimeReference_descriptor, (void **)&hxc_l_tmp_managed_class_result_n146) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_l_gc_roots[49] = (const void *)hxc_l_tmp_managed_class_result_n146;
      hxc_compiler_constructor_caxecraft_content_RuntimeContentPack_RuntimeReference(hxc_l_tmp_managed_class_result_n146, hxc_l_tmp_load_result_n141, hxc_l_tmp_class_field_load_result_n143, hxc_l_tmp_class_field_load_result_n145);
      hxc_l_gc_roots[50] = (const void *)hxc_l_tmp_managed_class_result_n146;
      struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_sourceTypeReference = hxc_l_tmp_managed_class_result_n146;
      hxc_string hxc_l_tmp_load_result_n147 = hxc_l_initialState;
      struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_load_result_n148 = hxc_l_stateNode;
      hxc_l_gc_roots[51] = (const void *)hxc_l_tmp_load_result_n148;
      if (hxc_l_tmp_load_result_n148 == NULL)
      {
        abort();
      }
      int32_t hxc_l_tmp_class_field_load_result_n149 = (*hxc_l_tmp_load_result_n148).hxc_line;
      hxc_l_gc_roots[52] = (const void *)hxc_l_stateNode;
      int32_t hxc_l_tmp_class_field_load_result_n151 = (*hxc_l_stateNode).hxc_column;
      struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_tmp_managed_class_result_n152 = NULL;
      if (hxc_gc_allocate(&hxc_program_gc, &hxc_caxecraft_content_RuntimeContentPack_RuntimeReference_descriptor, (void **)&hxc_l_tmp_managed_class_result_n152) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_l_gc_roots[53] = (const void *)hxc_l_tmp_managed_class_result_n152;
      hxc_compiler_constructor_caxecraft_content_RuntimeContentPack_RuntimeReference(hxc_l_tmp_managed_class_result_n152, hxc_l_tmp_load_result_n147, hxc_l_tmp_class_field_load_result_n149, hxc_l_tmp_class_field_load_result_n151);
      hxc_l_gc_roots[54] = (const void *)hxc_l_tmp_managed_class_result_n152;
      struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_sourceInitialReference = hxc_l_tmp_managed_class_result_n152;
      struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind hxc_l_recipe = { 0 };
      bool hxc_l_tmp_string_null_equality_result_n68 = hxc_l_kind.data == NULL;
      if (hxc_l_tmp_string_null_equality_result_n68)
      {
        hxc_l_gc_roots[57] = (const void *)NULL;
        hxc_optional_01d9fa01_destroy(&hxc_l_targetActiveState);
        if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n45) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_optional_01d9fa01_destroy(&hxc_l_targetInitialState);
        if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n42) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_optional_01d9fa01_destroy(&hxc_l_targetObjectType);
        if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n39) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_optional_01d9fa01_destroy(&hxc_l_activeState);
        if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n36) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_initialState) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n33) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_objectType) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n30) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_labelEsMx) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n27) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_labelEn) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n25) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n22) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n21) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_kind) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_array_ref_release(hxc_l_tmp_static_call_argument_3_owner_n19) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n18) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_id) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n16) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n12) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_path) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n10) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n9) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
        {
          abort();
        }
        return NULL;
      }
      hxc_string hxc_l_tmp_string_switch_subject_n89 = hxc_l_kind;
      if (hxc_l_tmp_string_switch_subject_n89.data != NULL && (hxc_l_tmp_string_switch_subject_n89.byte_length == (hxc_string){ (const uint8_t *)"linked-stateful-pair", 20, true, NULL }.byte_length && (hxc_l_tmp_string_switch_subject_n89.byte_length == 0 || memcmp(hxc_l_tmp_string_switch_subject_n89.data, (hxc_string){ (const uint8_t *)"linked-stateful-pair", 20, true, NULL }.data, hxc_l_tmp_string_switch_subject_n89.byte_length) == 0)))
      {
        struct hxc_optional_caxecraft_content_LocatedOptionalString hxc_l_tmp_load_result_n156 = hxc_l_activeState;
        if (!hxc_l_tmp_load_result_n156.hxc_has_value)
        {
          abort();
        }
        hxc_l_active = hxc_l_tmp_load_result_n156.hxc_value.hxc_value;
        if (hxc_string_retain(hxc_l_active) != HXC_STATUS_OK)
        {
          abort();
        }
        struct hxc_optional_caxecraft_content_LocatedOptionalString hxc_l_tmp_load_result_n159 = hxc_l_targetObjectType;
        if (!hxc_l_tmp_load_result_n159.hxc_has_value)
        {
          abort();
        }
        hxc_l_targetType = hxc_l_tmp_load_result_n159.hxc_value.hxc_value;
        if (hxc_string_retain(hxc_l_targetType) != HXC_STATUS_OK)
        {
          abort();
        }
        struct hxc_optional_caxecraft_content_LocatedOptionalString hxc_l_tmp_load_result_n162 = hxc_l_targetInitialState;
        if (!hxc_l_tmp_load_result_n162.hxc_has_value)
        {
          abort();
        }
        hxc_l_targetInitial = hxc_l_tmp_load_result_n162.hxc_value.hxc_value;
        if (hxc_string_retain(hxc_l_targetInitial) != HXC_STATUS_OK)
        {
          abort();
        }
        struct hxc_optional_caxecraft_content_LocatedOptionalString hxc_l_tmp_load_result_n165 = hxc_l_targetActiveState;
        if (!hxc_l_tmp_load_result_n165.hxc_has_value)
        {
          abort();
        }
        hxc_l_targetActive = hxc_l_tmp_load_result_n165.hxc_value.hxc_value;
        if (hxc_string_retain(hxc_l_targetActive) != HXC_STATUS_OK)
        {
          abort();
        }
        bool hxc_l_tmp_string_null_equality_result_n73 = hxc_l_active.data == NULL;
        bool hxc_l_tmp_string_null_equality_result_result_n169 = hxc_l_tmp_string_null_equality_result_n73;
        bool hxc_l_tmp_short_circuit_result_n74 = hxc_l_tmp_string_null_equality_result_result_n169;
        if (!hxc_l_tmp_string_null_equality_result_result_n169)
        {
          bool hxc_l_tmp_string_null_equality_result_n75 = hxc_l_targetType.data == NULL;
          hxc_l_tmp_short_circuit_result_n74 = hxc_l_tmp_string_null_equality_result_n75;
        }
        bool hxc_l_tmp_short_circuit_load_result_n172 = hxc_l_tmp_short_circuit_result_n74;
        bool hxc_l_tmp_short_circuit_result_n76 = hxc_l_tmp_short_circuit_load_result_n172;
        if (!hxc_l_tmp_short_circuit_load_result_n172)
        {
          bool hxc_l_tmp_string_null_equality_result_n77 = hxc_l_targetInitial.data == NULL;
          hxc_l_tmp_short_circuit_result_n76 = hxc_l_tmp_string_null_equality_result_n77;
        }
        bool hxc_l_tmp_short_circuit_load_result_n175 = hxc_l_tmp_short_circuit_result_n76;
        bool hxc_l_tmp_short_circuit_result_n78 = hxc_l_tmp_short_circuit_load_result_n175;
        if (!hxc_l_tmp_short_circuit_load_result_n175)
        {
          bool hxc_l_tmp_string_null_equality_result_n79 = hxc_l_targetActive.data == NULL;
          hxc_l_tmp_short_circuit_result_n78 = hxc_l_tmp_string_null_equality_result_n79;
        }
        if (hxc_l_tmp_short_circuit_result_n78)
        {
          struct hxc_array_ref *hxc_l_tmp_load_result_n179 = hxc_l_values;
          hxc_l_gc_roots[59] = (const void *)hxc_l_tmp_load_result_n179;
          struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_array_get_result_n181;
          if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n179, (size_t)hxc_l_index, &hxc_l_tmp_array_get_result_n181) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_l_gc_roots[60] = (const void *)hxc_l_tmp_array_get_result_n181;
          hxc_string hxc_l_tmp_string_concat_result_n183 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
          if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".kind", 5, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n183) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_l_tmp_instance_call_argument_1_owner_n80 = (struct hxc_caxecraft_content_RuntimeSchemaErrorKind){ .hxc_tag = hxc_caxecraft_content_RuntimeSchemaErrorKind_SchemaInvalidInvariant, .hxc_payload.hxc_SchemaInvalidInvariant.hxc_path = hxc_l_tmp_string_concat_result_n183 };
          hxc_caxecraft_content_RuntimeSchemaReader_reject(hxc_l_reader, hxc_l_tmp_array_get_result_n181, hxc_l_tmp_instance_call_argument_1_owner_n80);
          hxc_l_gc_roots[61] = (const void *)NULL;
          hxc_enum_7ebbe54d_destroy(&hxc_l_tmp_instance_call_argument_1_owner_n80);
          if (hxc_string_release(&hxc_l_targetActive) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_targetInitial) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_targetType) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_active) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_optional_01d9fa01_destroy(&hxc_l_targetActiveState);
          if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n45) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_optional_01d9fa01_destroy(&hxc_l_targetInitialState);
          if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n42) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_optional_01d9fa01_destroy(&hxc_l_targetObjectType);
          if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n39) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_optional_01d9fa01_destroy(&hxc_l_activeState);
          if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n36) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_initialState) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n33) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_objectType) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n30) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_labelEsMx) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n27) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_labelEn) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n25) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n22) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n21) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_kind) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_array_ref_release(hxc_l_tmp_static_call_argument_3_owner_n19) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n18) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_id) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n16) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n12) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_path) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n10) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n9) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
          {
            abort();
          }
          return NULL;
        }
        else
        {
          struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_tmp_load_result_n186 = hxc_l_sourceTypeReference;
          hxc_l_gc_roots[62] = (const void *)hxc_l_tmp_load_result_n186;
          struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_tmp_load_result_n187 = hxc_l_sourceInitialReference;
          hxc_l_gc_roots[63] = (const void *)hxc_l_tmp_load_result_n187;
          hxc_string hxc_l_tmp_load_result_n188 = hxc_l_active;
          struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_load_result_n189 = hxc_l_activeNode;
          hxc_l_gc_roots[64] = (const void *)hxc_l_tmp_load_result_n189;
          if (hxc_l_tmp_load_result_n189 == NULL)
          {
            abort();
          }
          int32_t hxc_l_tmp_class_field_load_result_n190 = (*hxc_l_tmp_load_result_n189).hxc_line;
          hxc_l_gc_roots[65] = (const void *)hxc_l_activeNode;
          int32_t hxc_l_tmp_class_field_load_result_n192 = (*hxc_l_activeNode).hxc_column;
          struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_tmp_managed_class_result_n193 = NULL;
          if (hxc_gc_allocate(&hxc_program_gc, &hxc_caxecraft_content_RuntimeContentPack_RuntimeReference_descriptor, (void **)&hxc_l_tmp_managed_class_result_n193) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_l_gc_roots[66] = (const void *)hxc_l_tmp_managed_class_result_n193;
          hxc_compiler_constructor_caxecraft_content_RuntimeContentPack_RuntimeReference(hxc_l_tmp_managed_class_result_n193, hxc_l_tmp_load_result_n188, hxc_l_tmp_class_field_load_result_n190, hxc_l_tmp_class_field_load_result_n192);
          hxc_l_gc_roots[67] = (const void *)hxc_l_tmp_managed_class_result_n193;
          hxc_l_gc_roots[68] = (const void *)(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulTransitionRecipe){ .hxc_activeState = hxc_l_tmp_managed_class_result_n193, .hxc_initialState = hxc_l_tmp_load_result_n187, .hxc_objectType = hxc_l_tmp_load_result_n186 }.hxc_activeState;
          hxc_l_gc_roots[69] = (const void *)(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulTransitionRecipe){ .hxc_activeState = hxc_l_tmp_managed_class_result_n193, .hxc_initialState = hxc_l_tmp_load_result_n187, .hxc_objectType = hxc_l_tmp_load_result_n186 }.hxc_initialState;
          hxc_l_gc_roots[70] = (const void *)(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulTransitionRecipe){ .hxc_activeState = hxc_l_tmp_managed_class_result_n193, .hxc_initialState = hxc_l_tmp_load_result_n187, .hxc_objectType = hxc_l_tmp_load_result_n186 }.hxc_objectType;
          hxc_string hxc_l_tmp_load_result_n195 = hxc_l_targetType;
          struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_load_result_n196 = hxc_l_targetObjectNode;
          hxc_l_gc_roots[71] = (const void *)hxc_l_tmp_load_result_n196;
          if (hxc_l_tmp_load_result_n196 == NULL)
          {
            abort();
          }
          int32_t hxc_l_tmp_class_field_load_result_n197 = (*hxc_l_tmp_load_result_n196).hxc_line;
          hxc_l_gc_roots[72] = (const void *)hxc_l_targetObjectNode;
          int32_t hxc_l_tmp_class_field_load_result_n199 = (*hxc_l_targetObjectNode).hxc_column;
          struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_tmp_managed_class_result_n200 = NULL;
          if (hxc_gc_allocate(&hxc_program_gc, &hxc_caxecraft_content_RuntimeContentPack_RuntimeReference_descriptor, (void **)&hxc_l_tmp_managed_class_result_n200) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_l_gc_roots[73] = (const void *)hxc_l_tmp_managed_class_result_n200;
          hxc_compiler_constructor_caxecraft_content_RuntimeContentPack_RuntimeReference(hxc_l_tmp_managed_class_result_n200, hxc_l_tmp_load_result_n195, hxc_l_tmp_class_field_load_result_n197, hxc_l_tmp_class_field_load_result_n199);
          hxc_l_gc_roots[74] = (const void *)hxc_l_tmp_managed_class_result_n200;
          hxc_string hxc_l_tmp_load_result_n201 = hxc_l_targetInitial;
          struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_load_result_n202 = hxc_l_targetInitialNode;
          hxc_l_gc_roots[75] = (const void *)hxc_l_tmp_load_result_n202;
          if (hxc_l_tmp_load_result_n202 == NULL)
          {
            abort();
          }
          int32_t hxc_l_tmp_class_field_load_result_n203 = (*hxc_l_tmp_load_result_n202).hxc_line;
          hxc_l_gc_roots[76] = (const void *)hxc_l_targetInitialNode;
          int32_t hxc_l_tmp_class_field_load_result_n205 = (*hxc_l_targetInitialNode).hxc_column;
          struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_tmp_managed_class_result_n206 = NULL;
          if (hxc_gc_allocate(&hxc_program_gc, &hxc_caxecraft_content_RuntimeContentPack_RuntimeReference_descriptor, (void **)&hxc_l_tmp_managed_class_result_n206) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_l_gc_roots[77] = (const void *)hxc_l_tmp_managed_class_result_n206;
          hxc_compiler_constructor_caxecraft_content_RuntimeContentPack_RuntimeReference(hxc_l_tmp_managed_class_result_n206, hxc_l_tmp_load_result_n201, hxc_l_tmp_class_field_load_result_n203, hxc_l_tmp_class_field_load_result_n205);
          hxc_l_gc_roots[78] = (const void *)hxc_l_tmp_managed_class_result_n206;
          hxc_string hxc_l_tmp_load_result_n207 = hxc_l_targetActive;
          struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_load_result_n208 = hxc_l_targetActiveNode;
          hxc_l_gc_roots[79] = (const void *)hxc_l_tmp_load_result_n208;
          if (hxc_l_tmp_load_result_n208 == NULL)
          {
            abort();
          }
          int32_t hxc_l_tmp_class_field_load_result_n209 = (*hxc_l_tmp_load_result_n208).hxc_line;
          hxc_l_gc_roots[80] = (const void *)hxc_l_targetActiveNode;
          int32_t hxc_l_tmp_class_field_load_result_n211 = (*hxc_l_targetActiveNode).hxc_column;
          struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_tmp_managed_class_result_n212 = NULL;
          if (hxc_gc_allocate(&hxc_program_gc, &hxc_caxecraft_content_RuntimeContentPack_RuntimeReference_descriptor, (void **)&hxc_l_tmp_managed_class_result_n212) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_l_gc_roots[81] = (const void *)hxc_l_tmp_managed_class_result_n212;
          hxc_compiler_constructor_caxecraft_content_RuntimeContentPack_RuntimeReference(hxc_l_tmp_managed_class_result_n212, hxc_l_tmp_load_result_n207, hxc_l_tmp_class_field_load_result_n209, hxc_l_tmp_class_field_load_result_n211);
          hxc_l_gc_roots[82] = (const void *)hxc_l_tmp_managed_class_result_n212;
          hxc_l_gc_roots[83] = (const void *)(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulTransitionRecipe){ .hxc_activeState = hxc_l_tmp_managed_class_result_n212, .hxc_initialState = hxc_l_tmp_managed_class_result_n206, .hxc_objectType = hxc_l_tmp_managed_class_result_n200 }.hxc_activeState;
          hxc_l_gc_roots[84] = (const void *)(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulTransitionRecipe){ .hxc_activeState = hxc_l_tmp_managed_class_result_n212, .hxc_initialState = hxc_l_tmp_managed_class_result_n206, .hxc_objectType = hxc_l_tmp_managed_class_result_n200 }.hxc_initialState;
          hxc_l_gc_roots[85] = (const void *)(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulTransitionRecipe){ .hxc_activeState = hxc_l_tmp_managed_class_result_n212, .hxc_initialState = hxc_l_tmp_managed_class_result_n206, .hxc_objectType = hxc_l_tmp_managed_class_result_n200 }.hxc_objectType;
          hxc_l_gc_roots[86] = (struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind){ .hxc_tag = hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair, .hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_source = (struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulTransitionRecipe){ .hxc_activeState = hxc_l_tmp_managed_class_result_n193, .hxc_initialState = hxc_l_tmp_load_result_n187, .hxc_objectType = hxc_l_tmp_load_result_n186 }, .hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_target = (struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulTransitionRecipe){ .hxc_activeState = hxc_l_tmp_managed_class_result_n212, .hxc_initialState = hxc_l_tmp_managed_class_result_n206, .hxc_objectType = hxc_l_tmp_managed_class_result_n200 } }.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeStatefulEditorObject ? (const void *)(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind){ .hxc_tag = hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair, .hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_source = (struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulTransitionRecipe){ .hxc_activeState = hxc_l_tmp_managed_class_result_n193, .hxc_initialState = hxc_l_tmp_load_result_n187, .hxc_objectType = hxc_l_tmp_load_result_n186 }, .hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_target = (struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulTransitionRecipe){ .hxc_activeState = hxc_l_tmp_managed_class_result_n212, .hxc_initialState = hxc_l_tmp_managed_class_result_n206, .hxc_objectType = hxc_l_tmp_managed_class_result_n200 } }.hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_objectType : NULL;
          hxc_l_gc_roots[87] = (struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind){ .hxc_tag = hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair, .hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_source = (struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulTransitionRecipe){ .hxc_activeState = hxc_l_tmp_managed_class_result_n193, .hxc_initialState = hxc_l_tmp_load_result_n187, .hxc_objectType = hxc_l_tmp_load_result_n186 }, .hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_target = (struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulTransitionRecipe){ .hxc_activeState = hxc_l_tmp_managed_class_result_n212, .hxc_initialState = hxc_l_tmp_managed_class_result_n206, .hxc_objectType = hxc_l_tmp_managed_class_result_n200 } }.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeStatefulEditorObject ? (const void *)(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind){ .hxc_tag = hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair, .hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_source = (struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulTransitionRecipe){ .hxc_activeState = hxc_l_tmp_managed_class_result_n193, .hxc_initialState = hxc_l_tmp_load_result_n187, .hxc_objectType = hxc_l_tmp_load_result_n186 }, .hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_target = (struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulTransitionRecipe){ .hxc_activeState = hxc_l_tmp_managed_class_result_n212, .hxc_initialState = hxc_l_tmp_managed_class_result_n206, .hxc_objectType = hxc_l_tmp_managed_class_result_n200 } }.hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_initialState : NULL;
          hxc_l_gc_roots[88] = (struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind){ .hxc_tag = hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair, .hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_source = (struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulTransitionRecipe){ .hxc_activeState = hxc_l_tmp_managed_class_result_n193, .hxc_initialState = hxc_l_tmp_load_result_n187, .hxc_objectType = hxc_l_tmp_load_result_n186 }, .hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_target = (struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulTransitionRecipe){ .hxc_activeState = hxc_l_tmp_managed_class_result_n212, .hxc_initialState = hxc_l_tmp_managed_class_result_n206, .hxc_objectType = hxc_l_tmp_managed_class_result_n200 } }.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind){ .hxc_tag = hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair, .hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_source = (struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulTransitionRecipe){ .hxc_activeState = hxc_l_tmp_managed_class_result_n193, .hxc_initialState = hxc_l_tmp_load_result_n187, .hxc_objectType = hxc_l_tmp_load_result_n186 }, .hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_target = (struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulTransitionRecipe){ .hxc_activeState = hxc_l_tmp_managed_class_result_n212, .hxc_initialState = hxc_l_tmp_managed_class_result_n206, .hxc_objectType = hxc_l_tmp_managed_class_result_n200 } }.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_source.hxc_activeState : NULL;
          hxc_l_gc_roots[89] = (struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind){ .hxc_tag = hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair, .hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_source = (struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulTransitionRecipe){ .hxc_activeState = hxc_l_tmp_managed_class_result_n193, .hxc_initialState = hxc_l_tmp_load_result_n187, .hxc_objectType = hxc_l_tmp_load_result_n186 }, .hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_target = (struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulTransitionRecipe){ .hxc_activeState = hxc_l_tmp_managed_class_result_n212, .hxc_initialState = hxc_l_tmp_managed_class_result_n206, .hxc_objectType = hxc_l_tmp_managed_class_result_n200 } }.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind){ .hxc_tag = hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair, .hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_source = (struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulTransitionRecipe){ .hxc_activeState = hxc_l_tmp_managed_class_result_n193, .hxc_initialState = hxc_l_tmp_load_result_n187, .hxc_objectType = hxc_l_tmp_load_result_n186 }, .hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_target = (struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulTransitionRecipe){ .hxc_activeState = hxc_l_tmp_managed_class_result_n212, .hxc_initialState = hxc_l_tmp_managed_class_result_n206, .hxc_objectType = hxc_l_tmp_managed_class_result_n200 } }.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_source.hxc_initialState : NULL;
          hxc_l_gc_roots[90] = (struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind){ .hxc_tag = hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair, .hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_source = (struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulTransitionRecipe){ .hxc_activeState = hxc_l_tmp_managed_class_result_n193, .hxc_initialState = hxc_l_tmp_load_result_n187, .hxc_objectType = hxc_l_tmp_load_result_n186 }, .hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_target = (struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulTransitionRecipe){ .hxc_activeState = hxc_l_tmp_managed_class_result_n212, .hxc_initialState = hxc_l_tmp_managed_class_result_n206, .hxc_objectType = hxc_l_tmp_managed_class_result_n200 } }.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind){ .hxc_tag = hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair, .hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_source = (struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulTransitionRecipe){ .hxc_activeState = hxc_l_tmp_managed_class_result_n193, .hxc_initialState = hxc_l_tmp_load_result_n187, .hxc_objectType = hxc_l_tmp_load_result_n186 }, .hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_target = (struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulTransitionRecipe){ .hxc_activeState = hxc_l_tmp_managed_class_result_n212, .hxc_initialState = hxc_l_tmp_managed_class_result_n206, .hxc_objectType = hxc_l_tmp_managed_class_result_n200 } }.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_source.hxc_objectType : NULL;
          hxc_l_gc_roots[91] = (struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind){ .hxc_tag = hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair, .hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_source = (struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulTransitionRecipe){ .hxc_activeState = hxc_l_tmp_managed_class_result_n193, .hxc_initialState = hxc_l_tmp_load_result_n187, .hxc_objectType = hxc_l_tmp_load_result_n186 }, .hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_target = (struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulTransitionRecipe){ .hxc_activeState = hxc_l_tmp_managed_class_result_n212, .hxc_initialState = hxc_l_tmp_managed_class_result_n206, .hxc_objectType = hxc_l_tmp_managed_class_result_n200 } }.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind){ .hxc_tag = hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair, .hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_source = (struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulTransitionRecipe){ .hxc_activeState = hxc_l_tmp_managed_class_result_n193, .hxc_initialState = hxc_l_tmp_load_result_n187, .hxc_objectType = hxc_l_tmp_load_result_n186 }, .hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_target = (struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulTransitionRecipe){ .hxc_activeState = hxc_l_tmp_managed_class_result_n212, .hxc_initialState = hxc_l_tmp_managed_class_result_n206, .hxc_objectType = hxc_l_tmp_managed_class_result_n200 } }.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_target.hxc_activeState : NULL;
          hxc_l_gc_roots[92] = (struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind){ .hxc_tag = hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair, .hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_source = (struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulTransitionRecipe){ .hxc_activeState = hxc_l_tmp_managed_class_result_n193, .hxc_initialState = hxc_l_tmp_load_result_n187, .hxc_objectType = hxc_l_tmp_load_result_n186 }, .hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_target = (struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulTransitionRecipe){ .hxc_activeState = hxc_l_tmp_managed_class_result_n212, .hxc_initialState = hxc_l_tmp_managed_class_result_n206, .hxc_objectType = hxc_l_tmp_managed_class_result_n200 } }.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind){ .hxc_tag = hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair, .hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_source = (struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulTransitionRecipe){ .hxc_activeState = hxc_l_tmp_managed_class_result_n193, .hxc_initialState = hxc_l_tmp_load_result_n187, .hxc_objectType = hxc_l_tmp_load_result_n186 }, .hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_target = (struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulTransitionRecipe){ .hxc_activeState = hxc_l_tmp_managed_class_result_n212, .hxc_initialState = hxc_l_tmp_managed_class_result_n206, .hxc_objectType = hxc_l_tmp_managed_class_result_n200 } }.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_target.hxc_initialState : NULL;
          hxc_l_gc_roots[93] = (struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind){ .hxc_tag = hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair, .hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_source = (struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulTransitionRecipe){ .hxc_activeState = hxc_l_tmp_managed_class_result_n193, .hxc_initialState = hxc_l_tmp_load_result_n187, .hxc_objectType = hxc_l_tmp_load_result_n186 }, .hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_target = (struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulTransitionRecipe){ .hxc_activeState = hxc_l_tmp_managed_class_result_n212, .hxc_initialState = hxc_l_tmp_managed_class_result_n206, .hxc_objectType = hxc_l_tmp_managed_class_result_n200 } }.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind){ .hxc_tag = hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair, .hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_source = (struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulTransitionRecipe){ .hxc_activeState = hxc_l_tmp_managed_class_result_n193, .hxc_initialState = hxc_l_tmp_load_result_n187, .hxc_objectType = hxc_l_tmp_load_result_n186 }, .hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_target = (struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulTransitionRecipe){ .hxc_activeState = hxc_l_tmp_managed_class_result_n212, .hxc_initialState = hxc_l_tmp_managed_class_result_n206, .hxc_objectType = hxc_l_tmp_managed_class_result_n200 } }.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_target.hxc_objectType : NULL;
          hxc_l_recipe = (struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind){ .hxc_tag = hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair, .hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_source = (struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulTransitionRecipe){ .hxc_activeState = hxc_l_tmp_managed_class_result_n193, .hxc_initialState = hxc_l_tmp_load_result_n187, .hxc_objectType = hxc_l_tmp_load_result_n186 }, .hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_target = (struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulTransitionRecipe){ .hxc_activeState = hxc_l_tmp_managed_class_result_n212, .hxc_initialState = hxc_l_tmp_managed_class_result_n206, .hxc_objectType = hxc_l_tmp_managed_class_result_n200 } };
          if (hxc_string_release(&hxc_l_targetActive) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_targetInitial) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_targetType) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_active) != HXC_STATUS_OK)
          {
            abort();
          }
        }
      }
      else
      {
        if (hxc_l_tmp_string_switch_subject_n89.data != NULL && (hxc_l_tmp_string_switch_subject_n89.byte_length == (hxc_string){ (const uint8_t *)"stateful-object", 15, true, NULL }.byte_length && (hxc_l_tmp_string_switch_subject_n89.byte_length == 0 || memcmp(hxc_l_tmp_string_switch_subject_n89.data, (hxc_string){ (const uint8_t *)"stateful-object", 15, true, NULL }.data, hxc_l_tmp_string_switch_subject_n89.byte_length) == 0)))
        {
          struct hxc_optional_caxecraft_content_LocatedOptionalString hxc_l_tmp_load_result_n215 = hxc_l_activeState;
          if (!hxc_l_tmp_load_result_n215.hxc_has_value)
          {
            abort();
          }
          bool hxc_l_tmp_string_null_equality_result_n81 = hxc_l_tmp_load_result_n215.hxc_value.hxc_value.data != NULL;
          bool hxc_l_tmp_string_null_equality_result_result_n218 = hxc_l_tmp_string_null_equality_result_n81;
          bool hxc_l_tmp_short_circuit_result_n82 = hxc_l_tmp_string_null_equality_result_result_n218;
          if (!hxc_l_tmp_string_null_equality_result_result_n218)
          {
            struct hxc_optional_caxecraft_content_LocatedOptionalString hxc_l_tmp_load_result_n219 = hxc_l_targetObjectType;
            if (!hxc_l_tmp_load_result_n219.hxc_has_value)
            {
              abort();
            }
            bool hxc_l_tmp_string_null_equality_result_n83 = hxc_l_tmp_load_result_n219.hxc_value.hxc_value.data != NULL;
            hxc_l_tmp_short_circuit_result_n82 = hxc_l_tmp_string_null_equality_result_n83;
          }
          bool hxc_l_tmp_short_circuit_load_result_n223 = hxc_l_tmp_short_circuit_result_n82;
          bool hxc_l_tmp_short_circuit_result_n84 = hxc_l_tmp_short_circuit_load_result_n223;
          if (!hxc_l_tmp_short_circuit_load_result_n223)
          {
            struct hxc_optional_caxecraft_content_LocatedOptionalString hxc_l_tmp_load_result_n224 = hxc_l_targetInitialState;
            if (!hxc_l_tmp_load_result_n224.hxc_has_value)
            {
              abort();
            }
            bool hxc_l_tmp_string_null_equality_result_n85 = hxc_l_tmp_load_result_n224.hxc_value.hxc_value.data != NULL;
            hxc_l_tmp_short_circuit_result_n84 = hxc_l_tmp_string_null_equality_result_n85;
          }
          bool hxc_l_tmp_short_circuit_load_result_n228 = hxc_l_tmp_short_circuit_result_n84;
          bool hxc_l_tmp_short_circuit_result_n86 = hxc_l_tmp_short_circuit_load_result_n228;
          if (!hxc_l_tmp_short_circuit_load_result_n228)
          {
            struct hxc_optional_caxecraft_content_LocatedOptionalString hxc_l_tmp_load_result_n229 = hxc_l_targetActiveState;
            if (!hxc_l_tmp_load_result_n229.hxc_has_value)
            {
              abort();
            }
            bool hxc_l_tmp_string_null_equality_result_n87 = hxc_l_tmp_load_result_n229.hxc_value.hxc_value.data != NULL;
            hxc_l_tmp_short_circuit_result_n86 = hxc_l_tmp_string_null_equality_result_n87;
          }
          if (hxc_l_tmp_short_circuit_result_n86)
          {
            struct hxc_array_ref *hxc_l_tmp_load_result_n234 = hxc_l_values;
            hxc_l_gc_roots[94] = (const void *)hxc_l_tmp_load_result_n234;
            struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_array_get_result_n236;
            if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n234, (size_t)hxc_l_index, &hxc_l_tmp_array_get_result_n236) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_gc_roots[95] = (const void *)hxc_l_tmp_array_get_result_n236;
            hxc_string hxc_l_tmp_string_concat_result_n238 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
            if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".kind", 5, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n238) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_tmp_instance_call_argument_1_owner_n88 = (struct hxc_caxecraft_content_RuntimeSchemaErrorKind){ .hxc_tag = hxc_caxecraft_content_RuntimeSchemaErrorKind_SchemaInvalidInvariant, .hxc_payload.hxc_SchemaInvalidInvariant.hxc_path = hxc_l_tmp_string_concat_result_n238 };
            hxc_caxecraft_content_RuntimeSchemaReader_reject(hxc_l_reader, hxc_l_tmp_array_get_result_n236, hxc_l_tmp_instance_call_argument_1_owner_n88);
            hxc_l_gc_roots[96] = (const void *)NULL;
            hxc_enum_7ebbe54d_destroy(&hxc_l_tmp_instance_call_argument_1_owner_n88);
            hxc_optional_01d9fa01_destroy(&hxc_l_targetActiveState);
            if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n45) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_optional_01d9fa01_destroy(&hxc_l_targetInitialState);
            if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n42) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_optional_01d9fa01_destroy(&hxc_l_targetObjectType);
            if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n39) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_optional_01d9fa01_destroy(&hxc_l_activeState);
            if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n36) != HXC_STATUS_OK)
            {
              abort();
            }
            if (hxc_string_release(&hxc_l_initialState) != HXC_STATUS_OK)
            {
              abort();
            }
            if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n33) != HXC_STATUS_OK)
            {
              abort();
            }
            if (hxc_string_release(&hxc_l_objectType) != HXC_STATUS_OK)
            {
              abort();
            }
            if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n30) != HXC_STATUS_OK)
            {
              abort();
            }
            if (hxc_string_release(&hxc_l_labelEsMx) != HXC_STATUS_OK)
            {
              abort();
            }
            if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n27) != HXC_STATUS_OK)
            {
              abort();
            }
            if (hxc_string_release(&hxc_l_labelEn) != HXC_STATUS_OK)
            {
              abort();
            }
            if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n25) != HXC_STATUS_OK)
            {
              abort();
            }
            if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n22) != HXC_STATUS_OK)
            {
              abort();
            }
            if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n21) != HXC_STATUS_OK)
            {
              abort();
            }
            if (hxc_string_release(&hxc_l_kind) != HXC_STATUS_OK)
            {
              abort();
            }
            if (hxc_array_ref_release(hxc_l_tmp_static_call_argument_3_owner_n19) != HXC_STATUS_OK)
            {
              abort();
            }
            if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n18) != HXC_STATUS_OK)
            {
              abort();
            }
            if (hxc_string_release(&hxc_l_id) != HXC_STATUS_OK)
            {
              abort();
            }
            if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n16) != HXC_STATUS_OK)
            {
              abort();
            }
            if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n12) != HXC_STATUS_OK)
            {
              abort();
            }
            if (hxc_string_release(&hxc_l_path) != HXC_STATUS_OK)
            {
              abort();
            }
            if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n10) != HXC_STATUS_OK)
            {
              abort();
            }
            if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n9) != HXC_STATUS_OK)
            {
              abort();
            }
            if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
            {
              abort();
            }
            return NULL;
          }
          else
          {
            struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_tmp_load_result_n241 = hxc_l_sourceTypeReference;
            hxc_l_gc_roots[97] = (const void *)hxc_l_tmp_load_result_n241;
            hxc_l_gc_roots[98] = (const void *)hxc_l_sourceInitialReference;
            hxc_l_gc_roots[99] = (struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind){ .hxc_tag = hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeStatefulEditorObject, .hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_objectType = hxc_l_tmp_load_result_n241, .hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_initialState = hxc_l_sourceInitialReference }.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeStatefulEditorObject ? (const void *)(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind){ .hxc_tag = hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeStatefulEditorObject, .hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_objectType = hxc_l_tmp_load_result_n241, .hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_initialState = hxc_l_sourceInitialReference }.hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_objectType : NULL;
            hxc_l_gc_roots[100] = (struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind){ .hxc_tag = hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeStatefulEditorObject, .hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_objectType = hxc_l_tmp_load_result_n241, .hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_initialState = hxc_l_sourceInitialReference }.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeStatefulEditorObject ? (const void *)(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind){ .hxc_tag = hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeStatefulEditorObject, .hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_objectType = hxc_l_tmp_load_result_n241, .hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_initialState = hxc_l_sourceInitialReference }.hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_initialState : NULL;
            hxc_l_gc_roots[101] = (struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind){ .hxc_tag = hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeStatefulEditorObject, .hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_objectType = hxc_l_tmp_load_result_n241, .hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_initialState = hxc_l_sourceInitialReference }.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind){ .hxc_tag = hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeStatefulEditorObject, .hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_objectType = hxc_l_tmp_load_result_n241, .hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_initialState = hxc_l_sourceInitialReference }.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_source.hxc_activeState : NULL;
            hxc_l_gc_roots[102] = (struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind){ .hxc_tag = hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeStatefulEditorObject, .hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_objectType = hxc_l_tmp_load_result_n241, .hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_initialState = hxc_l_sourceInitialReference }.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind){ .hxc_tag = hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeStatefulEditorObject, .hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_objectType = hxc_l_tmp_load_result_n241, .hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_initialState = hxc_l_sourceInitialReference }.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_source.hxc_initialState : NULL;
            hxc_l_gc_roots[103] = (struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind){ .hxc_tag = hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeStatefulEditorObject, .hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_objectType = hxc_l_tmp_load_result_n241, .hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_initialState = hxc_l_sourceInitialReference }.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind){ .hxc_tag = hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeStatefulEditorObject, .hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_objectType = hxc_l_tmp_load_result_n241, .hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_initialState = hxc_l_sourceInitialReference }.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_source.hxc_objectType : NULL;
            hxc_l_gc_roots[104] = (struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind){ .hxc_tag = hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeStatefulEditorObject, .hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_objectType = hxc_l_tmp_load_result_n241, .hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_initialState = hxc_l_sourceInitialReference }.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind){ .hxc_tag = hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeStatefulEditorObject, .hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_objectType = hxc_l_tmp_load_result_n241, .hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_initialState = hxc_l_sourceInitialReference }.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_target.hxc_activeState : NULL;
            hxc_l_gc_roots[105] = (struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind){ .hxc_tag = hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeStatefulEditorObject, .hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_objectType = hxc_l_tmp_load_result_n241, .hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_initialState = hxc_l_sourceInitialReference }.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind){ .hxc_tag = hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeStatefulEditorObject, .hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_objectType = hxc_l_tmp_load_result_n241, .hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_initialState = hxc_l_sourceInitialReference }.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_target.hxc_initialState : NULL;
            hxc_l_gc_roots[106] = (struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind){ .hxc_tag = hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeStatefulEditorObject, .hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_objectType = hxc_l_tmp_load_result_n241, .hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_initialState = hxc_l_sourceInitialReference }.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind){ .hxc_tag = hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeStatefulEditorObject, .hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_objectType = hxc_l_tmp_load_result_n241, .hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_initialState = hxc_l_sourceInitialReference }.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_target.hxc_objectType : NULL;
            hxc_l_recipe = (struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind){ .hxc_tag = hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeStatefulEditorObject, .hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_objectType = hxc_l_tmp_load_result_n241, .hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_initialState = hxc_l_sourceInitialReference };
          }
        }
        else
        {
          hxc_l_gc_roots[58] = (const void *)NULL;
          hxc_optional_01d9fa01_destroy(&hxc_l_targetActiveState);
          if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n45) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_optional_01d9fa01_destroy(&hxc_l_targetInitialState);
          if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n42) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_optional_01d9fa01_destroy(&hxc_l_targetObjectType);
          if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n39) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_optional_01d9fa01_destroy(&hxc_l_activeState);
          if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n36) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_initialState) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n33) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_objectType) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n30) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_labelEsMx) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n27) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_labelEn) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n25) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n22) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n21) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_kind) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_array_ref_release(hxc_l_tmp_static_call_argument_3_owner_n19) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n18) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_id) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n16) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n12) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_path) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n10) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n9) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
          {
            abort();
          }
          return NULL;
        }
      }
      struct hxc_array_ref *hxc_l_tmp_load_result_n248 = hxc_l_result;
      hxc_l_gc_roots[107] = (const void *)hxc_l_tmp_load_result_n248;
      hxc_string hxc_l_tmp_load_result_n249 = hxc_l_id;
      struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_load_result_n250 = hxc_l_idNode;
      hxc_l_gc_roots[108] = (const void *)hxc_l_tmp_load_result_n250;
      if (hxc_l_tmp_load_result_n250 == NULL)
      {
        abort();
      }
      int32_t hxc_l_tmp_class_field_load_result_n251 = (*hxc_l_tmp_load_result_n250).hxc_line;
      hxc_l_gc_roots[109] = (const void *)hxc_l_idNode;
      int32_t hxc_l_tmp_class_field_load_result_n253 = (*hxc_l_idNode).hxc_column;
      hxc_string hxc_l_tmp_load_result_n254 = hxc_l_labelEn;
      hxc_string hxc_l_tmp_load_result_n255 = hxc_l_labelEsMx;
      struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind hxc_l_tmp_load_result_n256 = hxc_l_recipe;
      hxc_l_gc_roots[110] = hxc_l_tmp_load_result_n256.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeStatefulEditorObject ? (const void *)hxc_l_tmp_load_result_n256.hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_objectType : NULL;
      hxc_l_gc_roots[111] = hxc_l_tmp_load_result_n256.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeStatefulEditorObject ? (const void *)hxc_l_tmp_load_result_n256.hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_initialState : NULL;
      hxc_l_gc_roots[112] = hxc_l_tmp_load_result_n256.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_tmp_load_result_n256.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_source.hxc_activeState : NULL;
      hxc_l_gc_roots[113] = hxc_l_tmp_load_result_n256.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_tmp_load_result_n256.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_source.hxc_initialState : NULL;
      hxc_l_gc_roots[114] = hxc_l_tmp_load_result_n256.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_tmp_load_result_n256.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_source.hxc_objectType : NULL;
      hxc_l_gc_roots[115] = hxc_l_tmp_load_result_n256.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_tmp_load_result_n256.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_target.hxc_activeState : NULL;
      hxc_l_gc_roots[116] = hxc_l_tmp_load_result_n256.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_tmp_load_result_n256.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_target.hxc_initialState : NULL;
      hxc_l_gc_roots[117] = hxc_l_tmp_load_result_n256.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_tmp_load_result_n256.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_target.hxc_objectType : NULL;
      struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectDefinition *hxc_l_tmp_managed_class_result_n257 = NULL;
      if (hxc_gc_allocate(&hxc_program_gc, &hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectDefinition_descriptor, (void **)&hxc_l_tmp_managed_class_result_n257) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_l_gc_roots[118] = (const void *)hxc_l_tmp_managed_class_result_n257;
      hxc_compiler_constructor_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectDefinition(hxc_l_tmp_managed_class_result_n257, hxc_l_tmp_load_result_n249, hxc_l_tmp_class_field_load_result_n251, hxc_l_tmp_class_field_load_result_n253, hxc_l_tmp_load_result_n254, hxc_l_tmp_load_result_n255, hxc_l_tmp_load_result_n256);
      hxc_l_gc_roots[119] = (const void *)hxc_l_tmp_managed_class_result_n257;
      int32_t hxc_l_tmp_array_push_result_n258;
      if (hxc_array_ref_push_copy(hxc_l_tmp_load_result_n248, &(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectDefinition *){ hxc_l_tmp_managed_class_result_n257 }, &hxc_l_tmp_array_push_result_n258) != HXC_STATUS_OK)
      {
        abort();
      }
      (void)hxc_l_tmp_array_push_result_n258;
      hxc_optional_01d9fa01_destroy(&hxc_l_targetActiveState);
      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n45) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_optional_01d9fa01_destroy(&hxc_l_targetInitialState);
      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n42) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_optional_01d9fa01_destroy(&hxc_l_targetObjectType);
      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n39) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_optional_01d9fa01_destroy(&hxc_l_activeState);
      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n36) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_initialState) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n33) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_objectType) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n30) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_labelEsMx) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n27) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_labelEn) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n25) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n22) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n21) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_kind) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_ref_release(hxc_l_tmp_static_call_argument_3_owner_n19) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n18) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_id) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n16) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n12) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_path) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n10) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n9) != HXC_STATUS_OK)
      {
        abort();
      }
      continue;
    }
    bool hxc_l_tmp_string_null_equality_result_n62 = hxc_l_id.data != NULL;
    bool hxc_l_tmp_string_null_equality_result_result_n132 = hxc_l_tmp_string_null_equality_result_n62;
    bool hxc_l_tmp_short_circuit_result_n63 = hxc_l_tmp_string_null_equality_result_result_n132;
    if (hxc_l_tmp_string_null_equality_result_result_n132)
    {
      bool hxc_l_tmp_call_result_n134 = hxc_caxecraft_content_RuntimeSchemaReader_validProfile(hxc_l_id);
      hxc_l_tmp_short_circuit_result_n63 = !hxc_l_tmp_call_result_n134;
    }
    if (hxc_l_tmp_short_circuit_result_n63)
    {
      struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_load_result_n136 = hxc_l_idNode;
      hxc_l_gc_roots[55] = (const void *)hxc_l_tmp_load_result_n136;
      hxc_string hxc_l_tmp_string_concat_result_n138 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
      if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".id", 3, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n138) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_l_tmp_instance_call_argument_1_owner_n64 = (struct hxc_caxecraft_content_RuntimeSchemaErrorKind){ .hxc_tag = hxc_caxecraft_content_RuntimeSchemaErrorKind_SchemaInvalidString, .hxc_payload.hxc_SchemaInvalidString.hxc_path = hxc_l_tmp_string_concat_result_n138 };
      hxc_caxecraft_content_RuntimeSchemaReader_reject(hxc_l_reader, hxc_l_tmp_load_result_n136, hxc_l_tmp_instance_call_argument_1_owner_n64);
      hxc_enum_7ebbe54d_destroy(&hxc_l_tmp_instance_call_argument_1_owner_n64);
    }
    hxc_l_gc_roots[56] = (const void *)NULL;
    hxc_optional_01d9fa01_destroy(&hxc_l_targetActiveState);
    if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n45) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_optional_01d9fa01_destroy(&hxc_l_targetInitialState);
    if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n42) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_optional_01d9fa01_destroy(&hxc_l_targetObjectType);
    if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n39) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_optional_01d9fa01_destroy(&hxc_l_activeState);
    if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n36) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_initialState) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n33) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_objectType) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n30) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_labelEsMx) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n27) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_labelEn) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n25) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n22) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n21) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_kind) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_ref_release(hxc_l_tmp_static_call_argument_3_owner_n19) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n18) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_id) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n16) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n12) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_path) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n10) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n9) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return NULL;
  }
  hxc_l_gc_roots[12] = (const void *)hxc_l_result;
  bool hxc_l_tmp_call_result_n260 = hxc_caxecraft_content_RuntimeContentPack_validateEditorObjectOrder(hxc_l_reader, (hxc_string){ (const uint8_t *)"editorObjects", 13, true, NULL }, hxc_l_result);
  if (!hxc_l_tmp_call_result_n260)
  {
    hxc_l_gc_roots[121] = (const void *)NULL;
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return NULL;
  }
  hxc_l_gc_roots[120] = (const void *)hxc_l_result;
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return hxc_l_result;
}

struct hxc_array_ref *hxc_caxecraft_content_RuntimeContentPack_readEffects(struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_reader, struct hxc_caxecraft_content_ContentJsonNode *hxc_l_node)
{
  const void *volatile hxc_l_gc_roots[27] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_node;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 27, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_string_concat_left_owner_n10 = { 0 };
  struct hxc_array_ref *hxc_l_tmp_instance_call_argument_2_owner_n12 = { 0 };
  hxc_string hxc_l_id = { 0 };
  hxc_string hxc_l_tmp_static_call_argument_2_owner_n16 = { 0 };
  hxc_string hxc_l_profile = { 0 };
  hxc_string hxc_l_tmp_static_call_argument_2_owner_n18 = { 0 };
  struct hxc_array_ref *hxc_l_tmp_static_call_argument_3_owner_n19 = { 0 };
  hxc_string hxc_l_path = { 0 };
  hxc_string hxc_l_tmp_string_concat_right_owner_n9 = { 0 };
  if (hxc_l_reader == NULL)
  {
    abort();
  }
  struct hxc_array_ref *hxc_l_tmp_instance_call_result_n0 = hxc_caxecraft_content_RuntimeSchemaReader_array(hxc_l_reader, hxc_l_node, (hxc_string){ (const uint8_t *)"effects", 7, true, NULL }, 0, 128);
  hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_instance_call_result_n0;
  struct hxc_array_ref *hxc_l_values = hxc_l_tmp_instance_call_result_n0;
  hxc_l_gc_roots[2] = (const void *)hxc_l_values;
  hxc_l_gc_roots[3] = (const void *)NULL;
  bool hxc_l_tmp_array_reference_equality_result_n3 = hxc_l_values == NULL;
  if (hxc_l_tmp_array_reference_equality_result_n3)
  {
    hxc_l_gc_roots[4] = (const void *)NULL;
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return NULL;
  }
  struct hxc_array_ref *hxc_l_tmp_array_create_result_n3 = NULL;
  if (hxc_gc_allocate(&hxc_program_gc, &hxc_array_08ae2cc0_descriptor, (void **)&hxc_l_tmp_array_create_result_n3) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_array_ref_init_in_place(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEffectDefinition *), _Alignof(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEffectDefinition *), NULL, NULL, NULL, NULL }, hxc_l_tmp_array_create_result_n3) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_gc_roots[5] = (const void *)hxc_l_tmp_array_create_result_n3;
  struct hxc_array_ref *hxc_l_result = hxc_l_tmp_array_create_result_n3;
  int32_t hxc_l_g = 0;
  hxc_l_gc_roots[6] = (const void *)hxc_l_values;
  int32_t hxc_l_tmp_array_length_result_n5;
  if (hxc_array_ref_length(hxc_l_values, &hxc_l_tmp_array_length_result_n5) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_g1 = hxc_l_tmp_array_length_result_n5;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n6 = hxc_l_g;
    if (!(hxc_l_tmp_load_result_n6 < hxc_l_g1))
    {
      break;
    }
    int32_t hxc_l_tmp_increment_load_result_n8 = hxc_l_g;
    hxc_l_g = hxc_i32_add_wrapping(hxc_l_tmp_increment_load_result_n8, 1);
    int32_t hxc_l_index = hxc_l_tmp_increment_load_result_n8;
    hxc_string hxc_l_tmp_std_string_int_result_n10 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_from_int32(hxc_l_index, hxc_default_allocator(), &hxc_l_tmp_std_string_int_result_n10) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_string_concat_right_owner_n9 = hxc_l_tmp_std_string_int_result_n10;
    hxc_string hxc_l_tmp_string_concat_result_n12 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref((hxc_string){ (const uint8_t *)"effects[", 8, true, NULL }, hxc_l_tmp_string_concat_right_owner_n9, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n12) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_string_concat_left_owner_n10 = hxc_l_tmp_string_concat_result_n12;
    hxc_string hxc_l_tmp_string_concat_result_n14 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_tmp_string_concat_left_owner_n10, (hxc_string){ (const uint8_t *)"]", 1, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n14) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_path = hxc_l_tmp_string_concat_result_n14;
    struct hxc_array_ref *hxc_l_tmp_load_result_n15 = hxc_l_values;
    hxc_l_gc_roots[7] = (const void *)hxc_l_tmp_load_result_n15;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_array_get_result_n17;
    if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n15, (size_t)hxc_l_index, &hxc_l_tmp_array_get_result_n17) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[8] = (const void *)hxc_l_tmp_array_get_result_n17;
    hxc_string hxc_l_tmp_load_result_n18 = hxc_l_path;
    struct hxc_array_ref *hxc_l_tmp_array_create_result_n19 = NULL;
    if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(hxc_string), _Alignof(hxc_string), NULL, hxc_array_87af1a2c_element_copy, hxc_array_87af1a2c_element_assign, hxc_array_87af1a2c_element_destroy }, &hxc_l_tmp_array_create_result_n19) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n19->value, &(hxc_string){ (const uint8_t *)"id", 2, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n19->value, &(hxc_string){ (const uint8_t *)"profile", 7, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_instance_call_argument_2_owner_n12 = hxc_l_tmp_array_create_result_n19;
    struct hxc_array_ref *hxc_l_tmp_instance_call_result_n21 = hxc_caxecraft_content_RuntimeSchemaReader_object(hxc_l_reader, hxc_l_tmp_array_get_result_n17, hxc_l_tmp_load_result_n18, hxc_l_tmp_instance_call_argument_2_owner_n12);
    hxc_l_gc_roots[9] = (const void *)hxc_l_tmp_instance_call_result_n21;
    struct hxc_array_ref *hxc_l_fields = hxc_l_tmp_instance_call_result_n21;
    hxc_l_gc_roots[10] = (const void *)hxc_l_fields;
    hxc_l_gc_roots[11] = (const void *)NULL;
    bool hxc_l_tmp_array_reference_equality_result_n13 = hxc_l_fields == NULL;
    if (hxc_l_tmp_array_reference_equality_result_n13)
    {
      hxc_l_gc_roots[13] = (const void *)NULL;
      if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n12) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_path) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n10) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n9) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return NULL;
    }
    hxc_l_gc_roots[14] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n25 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"id", 2, true, NULL });
    hxc_l_gc_roots[15] = (const void *)hxc_l_tmp_instance_call_result_n25;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_idNode = hxc_l_tmp_instance_call_result_n25;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_load_result_n26 = hxc_l_idNode;
    hxc_l_gc_roots[16] = (const void *)hxc_l_tmp_load_result_n26;
    hxc_string hxc_l_tmp_string_concat_result_n28 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".id", 3, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n28) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_static_call_argument_2_owner_n16 = hxc_l_tmp_string_concat_result_n28;
    hxc_string hxc_l_tmp_call_result_n30 = hxc_caxecraft_content_RuntimeContentPack_readContentId(hxc_l_reader, hxc_l_tmp_load_result_n26, hxc_l_tmp_static_call_argument_2_owner_n16);
    hxc_l_id = hxc_l_tmp_call_result_n30;
    hxc_l_gc_roots[17] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n32 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"profile", 7, true, NULL });
    hxc_l_gc_roots[18] = (const void *)hxc_l_tmp_instance_call_result_n32;
    hxc_string hxc_l_tmp_string_concat_result_n34 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".profile", 8, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n34) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_static_call_argument_2_owner_n18 = hxc_l_tmp_string_concat_result_n34;
    hxc_string hxc_l_tmp_static_call_argument_2_borrow_result_n35 = hxc_l_tmp_static_call_argument_2_owner_n18;
    struct hxc_array_ref *hxc_l_tmp_array_create_result_n36 = NULL;
    if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(hxc_string), _Alignof(hxc_string), NULL, hxc_array_87af1a2c_element_copy, hxc_array_87af1a2c_element_assign, hxc_array_87af1a2c_element_destroy }, &hxc_l_tmp_array_create_result_n36) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n36->value, &(hxc_string){ (const uint8_t *)"melee-feedback", 14, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n36->value, &(hxc_string){ (const uint8_t *)"pickup-feedback", 15, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_static_call_argument_3_owner_n19 = hxc_l_tmp_array_create_result_n36;
    hxc_string hxc_l_tmp_call_result_n38 = hxc_caxecraft_content_RuntimeContentPack_readClosed(hxc_l_reader, hxc_l_tmp_instance_call_result_n32, hxc_l_tmp_static_call_argument_2_borrow_result_n35, hxc_l_tmp_static_call_argument_3_owner_n19);
    hxc_l_profile = hxc_l_tmp_call_result_n38;
    struct hxc_optional_caxecraft_content_RuntimeSchemaDiagnostic hxc_l_tmp_class_field_load_result_n39 = (*hxc_l_reader).hxc_failure;
    bool hxc_l_tmp_short_circuit_result_n20 = hxc_l_tmp_class_field_load_result_n39.hxc_has_value;
    if (!hxc_l_tmp_class_field_load_result_n39.hxc_has_value)
    {
      bool hxc_l_tmp_string_null_equality_result_n21 = hxc_l_id.data == NULL;
      hxc_l_tmp_short_circuit_result_n20 = hxc_l_tmp_string_null_equality_result_n21;
    }
    bool hxc_l_tmp_short_circuit_load_result_n42 = hxc_l_tmp_short_circuit_result_n20;
    bool hxc_l_tmp_short_circuit_result_n22 = hxc_l_tmp_short_circuit_load_result_n42;
    if (!hxc_l_tmp_short_circuit_load_result_n42)
    {
      bool hxc_l_tmp_string_null_equality_result_n23 = hxc_l_profile.data == NULL;
      hxc_l_tmp_short_circuit_result_n22 = hxc_l_tmp_string_null_equality_result_n23;
    }
    if (hxc_l_tmp_short_circuit_result_n22)
    {
      hxc_l_gc_roots[19] = (const void *)NULL;
      if (hxc_string_release(&hxc_l_profile) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_ref_release(hxc_l_tmp_static_call_argument_3_owner_n19) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n18) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_id) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n16) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n12) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_path) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n10) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n9) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return NULL;
    }
    struct hxc_array_ref *hxc_l_tmp_load_result_n46 = hxc_l_result;
    hxc_l_gc_roots[20] = (const void *)hxc_l_tmp_load_result_n46;
    hxc_string hxc_l_tmp_load_result_n47 = hxc_l_id;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_load_result_n48 = hxc_l_idNode;
    hxc_l_gc_roots[21] = (const void *)hxc_l_tmp_load_result_n48;
    if (hxc_l_tmp_load_result_n48 == NULL)
    {
      abort();
    }
    int32_t hxc_l_tmp_class_field_load_result_n49 = (*hxc_l_tmp_load_result_n48).hxc_line;
    hxc_l_gc_roots[22] = (const void *)hxc_l_idNode;
    int32_t hxc_l_tmp_class_field_load_result_n51 = (*hxc_l_idNode).hxc_column;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEffectDefinition *hxc_l_tmp_managed_class_result_n52 = NULL;
    if (hxc_gc_allocate(&hxc_program_gc, &hxc_caxecraft_content_RuntimeContentPack_RuntimeEffectDefinition_descriptor, (void **)&hxc_l_tmp_managed_class_result_n52) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[23] = (const void *)hxc_l_tmp_managed_class_result_n52;
    hxc_compiler_constructor_caxecraft_content_RuntimeContentPack_RuntimeEffectDefinition(hxc_l_tmp_managed_class_result_n52, hxc_l_tmp_load_result_n47, hxc_l_tmp_class_field_load_result_n49, hxc_l_tmp_class_field_load_result_n51);
    hxc_l_gc_roots[24] = (const void *)hxc_l_tmp_managed_class_result_n52;
    int32_t hxc_l_tmp_array_push_result_n53;
    if (hxc_array_ref_push_copy(hxc_l_tmp_load_result_n46, &(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEffectDefinition *){ hxc_l_tmp_managed_class_result_n52 }, &hxc_l_tmp_array_push_result_n53) != HXC_STATUS_OK)
    {
      abort();
    }
    (void)hxc_l_tmp_array_push_result_n53;
    if (hxc_string_release(&hxc_l_profile) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_ref_release(hxc_l_tmp_static_call_argument_3_owner_n19) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n18) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_id) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n16) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n12) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_path) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n10) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n9) != HXC_STATUS_OK)
    {
      abort();
    }
  }
  hxc_l_gc_roots[12] = (const void *)hxc_l_result;
  bool hxc_l_tmp_call_result_n55 = hxc_caxecraft_content_RuntimeContentPack_validateEffectOrder(hxc_l_reader, (hxc_string){ (const uint8_t *)"effects", 7, true, NULL }, hxc_l_result);
  if (!hxc_l_tmp_call_result_n55)
  {
    hxc_l_gc_roots[26] = (const void *)NULL;
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return NULL;
  }
  hxc_l_gc_roots[25] = (const void *)hxc_l_result;
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return hxc_l_result;
}

struct hxc_array_ref *hxc_caxecraft_content_RuntimeContentPack_readEnemies(struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_reader, struct hxc_caxecraft_content_ContentJsonNode *hxc_l_node, struct hxc_caxecraft_content_RuntimeAssetInventory *hxc_l_assets)
{
  const void *volatile hxc_l_gc_roots[58] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_node;
  hxc_l_gc_roots[1] = (const void *)hxc_l_assets;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 58, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_string_concat_right_owner_n10 = { 0 };
  hxc_string hxc_l_tmp_string_concat_left_owner_n11 = { 0 };
  struct hxc_array_ref *hxc_l_tmp_instance_call_argument_2_owner_n13 = { 0 };
  hxc_string hxc_l_id = { 0 };
  hxc_string hxc_l_tmp_static_call_argument_2_owner_n17 = { 0 };
  hxc_string hxc_l_behavior = { 0 };
  hxc_string hxc_l_tmp_static_call_argument_2_owner_n19 = { 0 };
  struct hxc_array_ref *hxc_l_tmp_static_call_argument_3_owner_n20 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n22 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n24 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n26 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n28 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n30 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n32 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n34 = { 0 };
  hxc_string hxc_l_drop = { 0 };
  hxc_string hxc_l_tmp_static_call_argument_2_owner_n37 = { 0 };
  hxc_string hxc_l_tmp_static_call_argument_2_owner_n39 = { 0 };
  struct hxc_caxecraft_content_RuntimeSchemaErrorKind hxc_l_tmp_instance_call_argument_1_owner_n55 = { 0 };
  hxc_string hxc_l_path = { 0 };
  if (hxc_l_reader == NULL)
  {
    abort();
  }
  struct hxc_array_ref *hxc_l_tmp_instance_call_result_n0 = hxc_caxecraft_content_RuntimeSchemaReader_array(hxc_l_reader, hxc_l_node, (hxc_string){ (const uint8_t *)"enemies", 7, true, NULL }, 0, 128);
  hxc_l_gc_roots[2] = (const void *)hxc_l_tmp_instance_call_result_n0;
  struct hxc_array_ref *hxc_l_values = hxc_l_tmp_instance_call_result_n0;
  hxc_l_gc_roots[3] = (const void *)hxc_l_values;
  hxc_l_gc_roots[4] = (const void *)NULL;
  bool hxc_l_tmp_array_reference_equality_result_n4 = hxc_l_values == NULL;
  if (hxc_l_tmp_array_reference_equality_result_n4)
  {
    hxc_l_gc_roots[5] = (const void *)NULL;
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return NULL;
  }
  struct hxc_array_ref *hxc_l_tmp_array_create_result_n3 = NULL;
  if (hxc_gc_allocate(&hxc_program_gc, &hxc_array_3ee5a53e_descriptor, (void **)&hxc_l_tmp_array_create_result_n3) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_array_ref_init_in_place(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEnemyDefinition *), _Alignof(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEnemyDefinition *), NULL, NULL, NULL, NULL }, hxc_l_tmp_array_create_result_n3) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_gc_roots[6] = (const void *)hxc_l_tmp_array_create_result_n3;
  struct hxc_array_ref *hxc_l_result = hxc_l_tmp_array_create_result_n3;
  int32_t hxc_l_g = 0;
  hxc_l_gc_roots[7] = (const void *)hxc_l_values;
  int32_t hxc_l_tmp_array_length_result_n5;
  if (hxc_array_ref_length(hxc_l_values, &hxc_l_tmp_array_length_result_n5) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_g1 = hxc_l_tmp_array_length_result_n5;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n6 = hxc_l_g;
    if (!(hxc_l_tmp_load_result_n6 < hxc_l_g1))
    {
      break;
    }
    int32_t hxc_l_tmp_increment_load_result_n8 = hxc_l_g;
    hxc_l_g = hxc_i32_add_wrapping(hxc_l_tmp_increment_load_result_n8, 1);
    int32_t hxc_l_index = hxc_l_tmp_increment_load_result_n8;
    hxc_string hxc_l_tmp_std_string_int_result_n10 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_from_int32(hxc_l_index, hxc_default_allocator(), &hxc_l_tmp_std_string_int_result_n10) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_string_concat_right_owner_n10 = hxc_l_tmp_std_string_int_result_n10;
    hxc_string hxc_l_tmp_string_concat_result_n12 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref((hxc_string){ (const uint8_t *)"enemies[", 8, true, NULL }, hxc_l_tmp_string_concat_right_owner_n10, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n12) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_string_concat_left_owner_n11 = hxc_l_tmp_string_concat_result_n12;
    hxc_string hxc_l_tmp_string_concat_result_n14 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_tmp_string_concat_left_owner_n11, (hxc_string){ (const uint8_t *)"]", 1, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n14) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_path = hxc_l_tmp_string_concat_result_n14;
    struct hxc_array_ref *hxc_l_tmp_load_result_n15 = hxc_l_values;
    hxc_l_gc_roots[8] = (const void *)hxc_l_tmp_load_result_n15;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_array_get_result_n17;
    if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n15, (size_t)hxc_l_index, &hxc_l_tmp_array_get_result_n17) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[9] = (const void *)hxc_l_tmp_array_get_result_n17;
    hxc_string hxc_l_tmp_load_result_n18 = hxc_l_path;
    struct hxc_array_ref *hxc_l_tmp_array_create_result_n19 = NULL;
    if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(hxc_string), _Alignof(hxc_string), NULL, hxc_array_87af1a2c_element_copy, hxc_array_87af1a2c_element_assign, hxc_array_87af1a2c_element_destroy }, &hxc_l_tmp_array_create_result_n19) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n19->value, &(hxc_string){ (const uint8_t *)"id", 2, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n19->value, &(hxc_string){ (const uint8_t *)"behaviorProfile", 15, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n19->value, &(hxc_string){ (const uint8_t *)"maxHealth", 9, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n19->value, &(hxc_string){ (const uint8_t *)"noticeRadiusMilli", 17, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n19->value, &(hxc_string){ (const uint8_t *)"strikeRadiusMilli", 17, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n19->value, &(hxc_string){ (const uint8_t *)"attackRadiusMilli", 17, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n19->value, &(hxc_string){ (const uint8_t *)"windupTicks", 11, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n19->value, &(hxc_string){ (const uint8_t *)"recoveryTicks", 13, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n19->value, &(hxc_string){ (const uint8_t *)"stepMilli", 9, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n19->value, &(hxc_string){ (const uint8_t *)"drop", 4, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n19->value, &(hxc_string){ (const uint8_t *)"presentation", 12, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_instance_call_argument_2_owner_n13 = hxc_l_tmp_array_create_result_n19;
    struct hxc_array_ref *hxc_l_tmp_instance_call_result_n21 = hxc_caxecraft_content_RuntimeSchemaReader_object(hxc_l_reader, hxc_l_tmp_array_get_result_n17, hxc_l_tmp_load_result_n18, hxc_l_tmp_instance_call_argument_2_owner_n13);
    hxc_l_gc_roots[10] = (const void *)hxc_l_tmp_instance_call_result_n21;
    struct hxc_array_ref *hxc_l_fields = hxc_l_tmp_instance_call_result_n21;
    hxc_l_gc_roots[11] = (const void *)hxc_l_fields;
    hxc_l_gc_roots[12] = (const void *)NULL;
    bool hxc_l_tmp_array_reference_equality_result_n14 = hxc_l_fields == NULL;
    if (hxc_l_tmp_array_reference_equality_result_n14)
    {
      hxc_l_gc_roots[14] = (const void *)NULL;
      if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n13) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_path) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n11) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n10) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return NULL;
    }
    hxc_l_gc_roots[15] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n25 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"id", 2, true, NULL });
    hxc_l_gc_roots[16] = (const void *)hxc_l_tmp_instance_call_result_n25;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_idNode = hxc_l_tmp_instance_call_result_n25;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_load_result_n26 = hxc_l_idNode;
    hxc_l_gc_roots[17] = (const void *)hxc_l_tmp_load_result_n26;
    hxc_string hxc_l_tmp_string_concat_result_n28 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".id", 3, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n28) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_static_call_argument_2_owner_n17 = hxc_l_tmp_string_concat_result_n28;
    hxc_string hxc_l_tmp_call_result_n30 = hxc_caxecraft_content_RuntimeContentPack_readContentId(hxc_l_reader, hxc_l_tmp_load_result_n26, hxc_l_tmp_static_call_argument_2_owner_n17);
    hxc_l_id = hxc_l_tmp_call_result_n30;
    hxc_l_gc_roots[18] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n32 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"behaviorProfile", 15, true, NULL });
    hxc_l_gc_roots[19] = (const void *)hxc_l_tmp_instance_call_result_n32;
    hxc_string hxc_l_tmp_string_concat_result_n34 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".behaviorProfile", 16, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n34) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_static_call_argument_2_owner_n19 = hxc_l_tmp_string_concat_result_n34;
    hxc_string hxc_l_tmp_static_call_argument_2_borrow_result_n35 = hxc_l_tmp_static_call_argument_2_owner_n19;
    struct hxc_array_ref *hxc_l_tmp_array_create_result_n36 = NULL;
    if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(hxc_string), _Alignof(hxc_string), NULL, hxc_array_87af1a2c_element_copy, hxc_array_87af1a2c_element_assign, hxc_array_87af1a2c_element_destroy }, &hxc_l_tmp_array_create_result_n36) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n36->value, &(hxc_string){ (const uint8_t *)"telegraphed-charge", 18, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n36->value, &(hxc_string){ (const uint8_t *)"wander-chase-melee", 18, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_static_call_argument_3_owner_n20 = hxc_l_tmp_array_create_result_n36;
    hxc_string hxc_l_tmp_call_result_n38 = hxc_caxecraft_content_RuntimeContentPack_readClosed(hxc_l_reader, hxc_l_tmp_instance_call_result_n32, hxc_l_tmp_static_call_argument_2_borrow_result_n35, hxc_l_tmp_static_call_argument_3_owner_n20);
    hxc_l_behavior = hxc_l_tmp_call_result_n38;
    hxc_l_gc_roots[20] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n40 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"maxHealth", 9, true, NULL });
    hxc_l_gc_roots[21] = (const void *)hxc_l_tmp_instance_call_result_n40;
    hxc_string hxc_l_tmp_string_concat_result_n42 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".maxHealth", 10, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n42) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_instance_call_argument_1_owner_n22 = hxc_l_tmp_string_concat_result_n42;
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_instance_call_result_n44 = hxc_caxecraft_content_RuntimeSchemaReader_integer(hxc_l_reader, hxc_l_tmp_instance_call_result_n40, hxc_l_tmp_instance_call_argument_1_owner_n22, 1, 10000);
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_health = hxc_l_tmp_instance_call_result_n44;
    hxc_l_gc_roots[22] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n46 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"noticeRadiusMilli", 17, true, NULL });
    hxc_l_gc_roots[23] = (const void *)hxc_l_tmp_instance_call_result_n46;
    hxc_string hxc_l_tmp_string_concat_result_n48 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".noticeRadiusMilli", 18, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n48) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_instance_call_argument_1_owner_n24 = hxc_l_tmp_string_concat_result_n48;
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_instance_call_result_n50 = hxc_caxecraft_content_RuntimeSchemaReader_integer(hxc_l_reader, hxc_l_tmp_instance_call_result_n46, hxc_l_tmp_instance_call_argument_1_owner_n24, 250, 64000);
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_notice = hxc_l_tmp_instance_call_result_n50;
    hxc_l_gc_roots[24] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n52 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"strikeRadiusMilli", 17, true, NULL });
    hxc_l_gc_roots[25] = (const void *)hxc_l_tmp_instance_call_result_n52;
    hxc_string hxc_l_tmp_string_concat_result_n54 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".strikeRadiusMilli", 18, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n54) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_instance_call_argument_1_owner_n26 = hxc_l_tmp_string_concat_result_n54;
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_instance_call_result_n56 = hxc_caxecraft_content_RuntimeSchemaReader_integer(hxc_l_reader, hxc_l_tmp_instance_call_result_n52, hxc_l_tmp_instance_call_argument_1_owner_n26, 250, 64000);
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_strike = hxc_l_tmp_instance_call_result_n56;
    hxc_l_gc_roots[26] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n58 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"attackRadiusMilli", 17, true, NULL });
    hxc_l_gc_roots[27] = (const void *)hxc_l_tmp_instance_call_result_n58;
    hxc_string hxc_l_tmp_string_concat_result_n60 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".attackRadiusMilli", 18, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n60) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_instance_call_argument_1_owner_n28 = hxc_l_tmp_string_concat_result_n60;
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_instance_call_result_n62 = hxc_caxecraft_content_RuntimeSchemaReader_integer(hxc_l_reader, hxc_l_tmp_instance_call_result_n58, hxc_l_tmp_instance_call_argument_1_owner_n28, 250, 64000);
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_attack = hxc_l_tmp_instance_call_result_n62;
    hxc_l_gc_roots[28] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n64 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"windupTicks", 11, true, NULL });
    hxc_l_gc_roots[29] = (const void *)hxc_l_tmp_instance_call_result_n64;
    hxc_string hxc_l_tmp_string_concat_result_n66 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".windupTicks", 12, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n66) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_instance_call_argument_1_owner_n30 = hxc_l_tmp_string_concat_result_n66;
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_instance_call_result_n68 = hxc_caxecraft_content_RuntimeSchemaReader_integer(hxc_l_reader, hxc_l_tmp_instance_call_result_n64, hxc_l_tmp_instance_call_argument_1_owner_n30, 1, 1200);
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_windup = hxc_l_tmp_instance_call_result_n68;
    hxc_l_gc_roots[30] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n70 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"recoveryTicks", 13, true, NULL });
    hxc_l_gc_roots[31] = (const void *)hxc_l_tmp_instance_call_result_n70;
    hxc_string hxc_l_tmp_string_concat_result_n72 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".recoveryTicks", 14, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n72) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_instance_call_argument_1_owner_n32 = hxc_l_tmp_string_concat_result_n72;
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_instance_call_result_n74 = hxc_caxecraft_content_RuntimeSchemaReader_integer(hxc_l_reader, hxc_l_tmp_instance_call_result_n70, hxc_l_tmp_instance_call_argument_1_owner_n32, 1, 1200);
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_recovery = hxc_l_tmp_instance_call_result_n74;
    hxc_l_gc_roots[32] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n76 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"stepMilli", 9, true, NULL });
    hxc_l_gc_roots[33] = (const void *)hxc_l_tmp_instance_call_result_n76;
    hxc_string hxc_l_tmp_string_concat_result_n78 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".stepMilli", 10, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n78) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_instance_call_argument_1_owner_n34 = hxc_l_tmp_string_concat_result_n78;
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_instance_call_result_n80 = hxc_caxecraft_content_RuntimeSchemaReader_integer(hxc_l_reader, hxc_l_tmp_instance_call_result_n76, hxc_l_tmp_instance_call_argument_1_owner_n34, 1, 10000);
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_step = hxc_l_tmp_instance_call_result_n80;
    hxc_l_gc_roots[34] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n82 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"drop", 4, true, NULL });
    hxc_l_gc_roots[35] = (const void *)hxc_l_tmp_instance_call_result_n82;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_dropNode = hxc_l_tmp_instance_call_result_n82;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_load_result_n83 = hxc_l_dropNode;
    hxc_l_gc_roots[36] = (const void *)hxc_l_tmp_load_result_n83;
    hxc_string hxc_l_tmp_string_concat_result_n85 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".drop", 5, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n85) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_static_call_argument_2_owner_n37 = hxc_l_tmp_string_concat_result_n85;
    hxc_string hxc_l_tmp_call_result_n87 = hxc_caxecraft_content_RuntimeContentPack_readContentId(hxc_l_reader, hxc_l_tmp_load_result_n83, hxc_l_tmp_static_call_argument_2_owner_n37);
    hxc_l_drop = hxc_l_tmp_call_result_n87;
    hxc_l_gc_roots[37] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n89 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"presentation", 12, true, NULL });
    hxc_l_gc_roots[38] = (const void *)hxc_l_tmp_instance_call_result_n89;
    hxc_string hxc_l_tmp_string_concat_result_n91 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".presentation", 13, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n91) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_static_call_argument_2_owner_n39 = hxc_l_tmp_string_concat_result_n91;
    struct hxc_caxecraft_content_RuntimePresentation *hxc_l_tmp_call_result_n93 = hxc_caxecraft_content_RuntimeContentPack_readActorPresentation(hxc_l_reader, hxc_l_tmp_instance_call_result_n89, hxc_l_tmp_static_call_argument_2_owner_n39, hxc_l_assets);
    hxc_l_gc_roots[39] = (const void *)hxc_l_tmp_call_result_n93;
    struct hxc_caxecraft_content_RuntimePresentation *hxc_l_presentation = hxc_l_tmp_call_result_n93;
    struct hxc_optional_caxecraft_content_RuntimeSchemaDiagnostic hxc_l_tmp_class_field_load_result_n94 = (*hxc_l_reader).hxc_failure;
    bool hxc_l_tmp_short_circuit_result_n40 = hxc_l_tmp_class_field_load_result_n94.hxc_has_value;
    if (!hxc_l_tmp_class_field_load_result_n94.hxc_has_value)
    {
      bool hxc_l_tmp_string_null_equality_result_n41 = hxc_l_id.data == NULL;
      hxc_l_tmp_short_circuit_result_n40 = hxc_l_tmp_string_null_equality_result_n41;
    }
    bool hxc_l_tmp_short_circuit_load_result_n97 = hxc_l_tmp_short_circuit_result_n40;
    bool hxc_l_tmp_short_circuit_result_n42 = hxc_l_tmp_short_circuit_load_result_n97;
    if (!hxc_l_tmp_short_circuit_load_result_n97)
    {
      bool hxc_l_tmp_string_null_equality_result_n43 = hxc_l_behavior.data == NULL;
      hxc_l_tmp_short_circuit_result_n42 = hxc_l_tmp_string_null_equality_result_n43;
    }
    bool hxc_l_tmp_short_circuit_load_result_n100 = hxc_l_tmp_short_circuit_result_n42;
    bool hxc_l_tmp_short_circuit_result_n44 = hxc_l_tmp_short_circuit_load_result_n100;
    if (!hxc_l_tmp_short_circuit_load_result_n100)
    {
      hxc_l_tmp_short_circuit_result_n44 = !hxc_l_health.hxc_has_value;
    }
    bool hxc_l_tmp_short_circuit_load_result_n102 = hxc_l_tmp_short_circuit_result_n44;
    bool hxc_l_tmp_short_circuit_result_n45 = hxc_l_tmp_short_circuit_load_result_n102;
    if (!hxc_l_tmp_short_circuit_load_result_n102)
    {
      hxc_l_tmp_short_circuit_result_n45 = !hxc_l_notice.hxc_has_value;
    }
    bool hxc_l_tmp_short_circuit_load_result_n104 = hxc_l_tmp_short_circuit_result_n45;
    bool hxc_l_tmp_short_circuit_result_n46 = hxc_l_tmp_short_circuit_load_result_n104;
    if (!hxc_l_tmp_short_circuit_load_result_n104)
    {
      hxc_l_tmp_short_circuit_result_n46 = !hxc_l_strike.hxc_has_value;
    }
    bool hxc_l_tmp_short_circuit_load_result_n106 = hxc_l_tmp_short_circuit_result_n46;
    bool hxc_l_tmp_short_circuit_result_n47 = hxc_l_tmp_short_circuit_load_result_n106;
    if (!hxc_l_tmp_short_circuit_load_result_n106)
    {
      hxc_l_tmp_short_circuit_result_n47 = !hxc_l_attack.hxc_has_value;
    }
    bool hxc_l_tmp_short_circuit_load_result_n108 = hxc_l_tmp_short_circuit_result_n47;
    bool hxc_l_tmp_short_circuit_result_n48 = hxc_l_tmp_short_circuit_load_result_n108;
    if (!hxc_l_tmp_short_circuit_load_result_n108)
    {
      hxc_l_tmp_short_circuit_result_n48 = !hxc_l_windup.hxc_has_value;
    }
    bool hxc_l_tmp_short_circuit_load_result_n110 = hxc_l_tmp_short_circuit_result_n48;
    bool hxc_l_tmp_short_circuit_result_n49 = hxc_l_tmp_short_circuit_load_result_n110;
    if (!hxc_l_tmp_short_circuit_load_result_n110)
    {
      hxc_l_tmp_short_circuit_result_n49 = !hxc_l_recovery.hxc_has_value;
    }
    bool hxc_l_tmp_short_circuit_load_result_n112 = hxc_l_tmp_short_circuit_result_n49;
    bool hxc_l_tmp_short_circuit_result_n50 = hxc_l_tmp_short_circuit_load_result_n112;
    if (!hxc_l_tmp_short_circuit_load_result_n112)
    {
      hxc_l_tmp_short_circuit_result_n50 = !hxc_l_step.hxc_has_value;
    }
    bool hxc_l_tmp_short_circuit_load_result_n114 = hxc_l_tmp_short_circuit_result_n50;
    bool hxc_l_tmp_short_circuit_result_n51 = hxc_l_tmp_short_circuit_load_result_n114;
    if (!hxc_l_tmp_short_circuit_load_result_n114)
    {
      bool hxc_l_tmp_string_null_equality_result_n52 = hxc_l_drop.data == NULL;
      hxc_l_tmp_short_circuit_result_n51 = hxc_l_tmp_string_null_equality_result_n52;
    }
    bool hxc_l_tmp_short_circuit_load_result_n117 = hxc_l_tmp_short_circuit_result_n51;
    bool hxc_l_tmp_short_circuit_result_n53 = hxc_l_tmp_short_circuit_load_result_n117;
    if (!hxc_l_tmp_short_circuit_load_result_n117)
    {
      hxc_l_gc_roots[40] = (const void *)hxc_l_presentation;
      hxc_l_gc_roots[41] = (const void *)NULL;
      hxc_l_tmp_short_circuit_result_n53 = hxc_l_presentation == NULL;
    }
    if (hxc_l_tmp_short_circuit_result_n53)
    {
      hxc_l_gc_roots[42] = (const void *)NULL;
      if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n39) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_drop) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n37) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n34) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n32) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n30) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n28) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n26) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n24) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n22) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_behavior) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_ref_release(hxc_l_tmp_static_call_argument_3_owner_n20) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n19) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_id) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n17) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n13) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_path) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n11) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n10) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return NULL;
    }
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_load_result_n120 = hxc_l_attack;
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_load_result_n121 = hxc_l_strike;
    if (!hxc_l_tmp_load_result_n120.hxc_has_value)
    {
      abort();
    }
    if (!hxc_l_tmp_load_result_n121.hxc_has_value)
    {
      abort();
    }
    bool hxc_l_tmp_short_circuit_result_n54 = hxc_l_tmp_load_result_n120.hxc_value <= hxc_l_tmp_load_result_n121.hxc_value;
    if (hxc_l_tmp_load_result_n120.hxc_value <= hxc_l_tmp_load_result_n121.hxc_value)
    {
      struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_load_result_n124 = hxc_l_strike;
      struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_load_result_n125 = hxc_l_notice;
      if (!hxc_l_tmp_load_result_n124.hxc_has_value)
      {
        abort();
      }
      if (!hxc_l_tmp_load_result_n125.hxc_has_value)
      {
        abort();
      }
      hxc_l_tmp_short_circuit_result_n54 = hxc_l_tmp_load_result_n124.hxc_value <= hxc_l_tmp_load_result_n125.hxc_value;
    }
    if (!hxc_l_tmp_short_circuit_result_n54)
    {
      struct hxc_array_ref *hxc_l_tmp_load_result_n129 = hxc_l_values;
      hxc_l_gc_roots[43] = (const void *)hxc_l_tmp_load_result_n129;
      struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_array_get_result_n131;
      if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n129, (size_t)hxc_l_index, &hxc_l_tmp_array_get_result_n131) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_l_gc_roots[44] = (const void *)hxc_l_tmp_array_get_result_n131;
      hxc_string hxc_l_tmp_string_concat_result_n133 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
      if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".attackRadiusMilli", 18, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n133) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_l_tmp_instance_call_argument_1_owner_n55 = (struct hxc_caxecraft_content_RuntimeSchemaErrorKind){ .hxc_tag = hxc_caxecraft_content_RuntimeSchemaErrorKind_SchemaInvalidInvariant, .hxc_payload.hxc_SchemaInvalidInvariant.hxc_path = hxc_l_tmp_string_concat_result_n133 };
      hxc_caxecraft_content_RuntimeSchemaReader_reject(hxc_l_reader, hxc_l_tmp_array_get_result_n131, hxc_l_tmp_instance_call_argument_1_owner_n55);
      hxc_l_gc_roots[45] = (const void *)NULL;
      hxc_enum_7ebbe54d_destroy(&hxc_l_tmp_instance_call_argument_1_owner_n55);
      if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n39) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_drop) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n37) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n34) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n32) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n30) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n28) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n26) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n24) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n22) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_behavior) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_ref_release(hxc_l_tmp_static_call_argument_3_owner_n20) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n19) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_id) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n17) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n13) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_path) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n11) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n10) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return NULL;
    }
    struct hxc_array_ref *hxc_l_tmp_load_result_n136 = hxc_l_result;
    hxc_l_gc_roots[46] = (const void *)hxc_l_tmp_load_result_n136;
    hxc_string hxc_l_tmp_load_result_n137 = hxc_l_id;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_load_result_n138 = hxc_l_idNode;
    hxc_l_gc_roots[47] = (const void *)hxc_l_tmp_load_result_n138;
    if (hxc_l_tmp_load_result_n138 == NULL)
    {
      abort();
    }
    int32_t hxc_l_tmp_class_field_load_result_n139 = (*hxc_l_tmp_load_result_n138).hxc_line;
    hxc_l_gc_roots[48] = (const void *)hxc_l_idNode;
    int32_t hxc_l_tmp_class_field_load_result_n141 = (*hxc_l_idNode).hxc_column;
    hxc_string hxc_l_tmp_load_result_n142 = hxc_l_behavior;
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_load_result_n143 = hxc_l_health;
    if (!hxc_l_tmp_load_result_n143.hxc_has_value)
    {
      abort();
    }
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_load_result_n145 = hxc_l_notice;
    if (!hxc_l_tmp_load_result_n145.hxc_has_value)
    {
      abort();
    }
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_load_result_n147 = hxc_l_strike;
    if (!hxc_l_tmp_load_result_n147.hxc_has_value)
    {
      abort();
    }
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_load_result_n149 = hxc_l_attack;
    if (!hxc_l_tmp_load_result_n149.hxc_has_value)
    {
      abort();
    }
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_load_result_n151 = hxc_l_windup;
    if (!hxc_l_tmp_load_result_n151.hxc_has_value)
    {
      abort();
    }
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_load_result_n153 = hxc_l_recovery;
    if (!hxc_l_tmp_load_result_n153.hxc_has_value)
    {
      abort();
    }
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_load_result_n155 = hxc_l_step;
    if (!hxc_l_tmp_load_result_n155.hxc_has_value)
    {
      abort();
    }
    hxc_string hxc_l_tmp_load_result_n157 = hxc_l_drop;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_load_result_n158 = hxc_l_dropNode;
    hxc_l_gc_roots[49] = (const void *)hxc_l_tmp_load_result_n158;
    if (hxc_l_tmp_load_result_n158 == NULL)
    {
      abort();
    }
    int32_t hxc_l_tmp_class_field_load_result_n159 = (*hxc_l_tmp_load_result_n158).hxc_line;
    hxc_l_gc_roots[50] = (const void *)hxc_l_dropNode;
    int32_t hxc_l_tmp_class_field_load_result_n161 = (*hxc_l_dropNode).hxc_column;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_tmp_managed_class_result_n162 = NULL;
    if (hxc_gc_allocate(&hxc_program_gc, &hxc_caxecraft_content_RuntimeContentPack_RuntimeReference_descriptor, (void **)&hxc_l_tmp_managed_class_result_n162) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[51] = (const void *)hxc_l_tmp_managed_class_result_n162;
    hxc_compiler_constructor_caxecraft_content_RuntimeContentPack_RuntimeReference(hxc_l_tmp_managed_class_result_n162, hxc_l_tmp_load_result_n157, hxc_l_tmp_class_field_load_result_n159, hxc_l_tmp_class_field_load_result_n161);
    hxc_l_gc_roots[52] = (const void *)hxc_l_tmp_managed_class_result_n162;
    struct hxc_caxecraft_content_RuntimePresentation *hxc_l_tmp_load_result_n163 = hxc_l_presentation;
    hxc_l_gc_roots[53] = (const void *)hxc_l_tmp_load_result_n163;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEnemyDefinition *hxc_l_tmp_managed_class_result_n164 = NULL;
    if (hxc_gc_allocate(&hxc_program_gc, &hxc_caxecraft_content_RuntimeContentPack_RuntimeEnemyDefinition_descriptor, (void **)&hxc_l_tmp_managed_class_result_n164) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[54] = (const void *)hxc_l_tmp_managed_class_result_n164;
    hxc_compiler_constructor_caxecraft_content_RuntimeContentPack_RuntimeEnemyDefinition(hxc_l_tmp_managed_class_result_n164, hxc_l_tmp_load_result_n137, hxc_l_tmp_class_field_load_result_n139, hxc_l_tmp_class_field_load_result_n141, hxc_l_tmp_load_result_n142, hxc_l_tmp_load_result_n143.hxc_value, hxc_l_tmp_load_result_n145.hxc_value, hxc_l_tmp_load_result_n147.hxc_value, hxc_l_tmp_load_result_n149.hxc_value, hxc_l_tmp_load_result_n151.hxc_value, hxc_l_tmp_load_result_n153.hxc_value, hxc_l_tmp_load_result_n155.hxc_value, hxc_l_tmp_managed_class_result_n162, hxc_l_tmp_load_result_n163);
    hxc_l_gc_roots[55] = (const void *)hxc_l_tmp_managed_class_result_n164;
    int32_t hxc_l_tmp_array_push_result_n165;
    if (hxc_array_ref_push_copy(hxc_l_tmp_load_result_n136, &(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEnemyDefinition *){ hxc_l_tmp_managed_class_result_n164 }, &hxc_l_tmp_array_push_result_n165) != HXC_STATUS_OK)
    {
      abort();
    }
    (void)hxc_l_tmp_array_push_result_n165;
    if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n39) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_drop) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n37) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n34) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n32) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n30) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n28) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n26) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n24) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n22) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_behavior) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_ref_release(hxc_l_tmp_static_call_argument_3_owner_n20) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n19) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_id) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n17) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n13) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_path) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n11) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n10) != HXC_STATUS_OK)
    {
      abort();
    }
  }
  hxc_l_gc_roots[13] = (const void *)hxc_l_result;
  bool hxc_l_tmp_call_result_n167 = hxc_caxecraft_content_RuntimeContentPack_validateEnemyOrder(hxc_l_reader, (hxc_string){ (const uint8_t *)"enemies", 7, true, NULL }, hxc_l_result);
  if (!hxc_l_tmp_call_result_n167)
  {
    hxc_l_gc_roots[57] = (const void *)NULL;
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return NULL;
  }
  hxc_l_gc_roots[56] = (const void *)hxc_l_result;
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return hxc_l_result;
}

struct hxc_array_ref *hxc_caxecraft_content_RuntimeContentPack_readFluids(struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_reader, struct hxc_caxecraft_content_ContentJsonNode *hxc_l_node, struct hxc_caxecraft_content_RuntimeAssetInventory *hxc_l_assets)
{
  const void *volatile hxc_l_gc_roots[40] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_node;
  hxc_l_gc_roots[1] = (const void *)hxc_l_assets;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 40, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_string_concat_right_owner_n10 = { 0 };
  hxc_string hxc_l_tmp_string_concat_left_owner_n11 = { 0 };
  struct hxc_array_ref *hxc_l_tmp_instance_call_argument_2_owner_n13 = { 0 };
  hxc_string hxc_l_id = { 0 };
  hxc_string hxc_l_tmp_static_call_argument_2_owner_n17 = { 0 };
  hxc_string hxc_l_simulation = { 0 };
  hxc_string hxc_l_tmp_static_call_argument_2_owner_n19 = { 0 };
  struct hxc_array_ref *hxc_l_tmp_static_call_argument_3_owner_n20 = { 0 };
  hxc_string hxc_l_render = { 0 };
  hxc_string hxc_l_tmp_static_call_argument_2_owner_n22 = { 0 };
  struct hxc_array_ref *hxc_l_tmp_static_call_argument_3_owner_n23 = { 0 };
  hxc_string hxc_l_camera = { 0 };
  hxc_string hxc_l_tmp_static_call_argument_2_owner_n25 = { 0 };
  struct hxc_array_ref *hxc_l_tmp_static_call_argument_3_owner_n26 = { 0 };
  hxc_string hxc_l_audio = { 0 };
  hxc_string hxc_l_tmp_static_call_argument_2_owner_n28 = { 0 };
  struct hxc_array_ref *hxc_l_tmp_static_call_argument_3_owner_n29 = { 0 };
  hxc_string hxc_l_tmp_static_call_argument_2_owner_n31 = { 0 };
  hxc_string hxc_l_path = { 0 };
  if (hxc_l_reader == NULL)
  {
    abort();
  }
  struct hxc_array_ref *hxc_l_tmp_instance_call_result_n0 = hxc_caxecraft_content_RuntimeSchemaReader_array(hxc_l_reader, hxc_l_node, (hxc_string){ (const uint8_t *)"fluids", 6, true, NULL }, 1, 128);
  hxc_l_gc_roots[2] = (const void *)hxc_l_tmp_instance_call_result_n0;
  struct hxc_array_ref *hxc_l_values = hxc_l_tmp_instance_call_result_n0;
  hxc_l_gc_roots[3] = (const void *)hxc_l_values;
  hxc_l_gc_roots[4] = (const void *)NULL;
  bool hxc_l_tmp_array_reference_equality_result_n4 = hxc_l_values == NULL;
  if (hxc_l_tmp_array_reference_equality_result_n4)
  {
    hxc_l_gc_roots[5] = (const void *)NULL;
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return NULL;
  }
  struct hxc_array_ref *hxc_l_tmp_array_create_result_n3 = NULL;
  if (hxc_gc_allocate(&hxc_program_gc, &hxc_array_a482c2d4_descriptor, (void **)&hxc_l_tmp_array_create_result_n3) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_array_ref_init_in_place(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeFluidDefinition *), _Alignof(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeFluidDefinition *), NULL, NULL, NULL, NULL }, hxc_l_tmp_array_create_result_n3) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_gc_roots[6] = (const void *)hxc_l_tmp_array_create_result_n3;
  struct hxc_array_ref *hxc_l_result = hxc_l_tmp_array_create_result_n3;
  int32_t hxc_l_g = 0;
  hxc_l_gc_roots[7] = (const void *)hxc_l_values;
  int32_t hxc_l_tmp_array_length_result_n5;
  if (hxc_array_ref_length(hxc_l_values, &hxc_l_tmp_array_length_result_n5) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_g1 = hxc_l_tmp_array_length_result_n5;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n6 = hxc_l_g;
    if (!(hxc_l_tmp_load_result_n6 < hxc_l_g1))
    {
      break;
    }
    int32_t hxc_l_tmp_increment_load_result_n8 = hxc_l_g;
    hxc_l_g = hxc_i32_add_wrapping(hxc_l_tmp_increment_load_result_n8, 1);
    int32_t hxc_l_index = hxc_l_tmp_increment_load_result_n8;
    hxc_string hxc_l_tmp_std_string_int_result_n10 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_from_int32(hxc_l_index, hxc_default_allocator(), &hxc_l_tmp_std_string_int_result_n10) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_string_concat_right_owner_n10 = hxc_l_tmp_std_string_int_result_n10;
    hxc_string hxc_l_tmp_string_concat_result_n12 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref((hxc_string){ (const uint8_t *)"fluids[", 7, true, NULL }, hxc_l_tmp_string_concat_right_owner_n10, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n12) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_string_concat_left_owner_n11 = hxc_l_tmp_string_concat_result_n12;
    hxc_string hxc_l_tmp_string_concat_result_n14 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_tmp_string_concat_left_owner_n11, (hxc_string){ (const uint8_t *)"]", 1, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n14) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_path = hxc_l_tmp_string_concat_result_n14;
    struct hxc_array_ref *hxc_l_tmp_load_result_n15 = hxc_l_values;
    hxc_l_gc_roots[8] = (const void *)hxc_l_tmp_load_result_n15;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_array_get_result_n17;
    if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n15, (size_t)hxc_l_index, &hxc_l_tmp_array_get_result_n17) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[9] = (const void *)hxc_l_tmp_array_get_result_n17;
    hxc_string hxc_l_tmp_load_result_n18 = hxc_l_path;
    struct hxc_array_ref *hxc_l_tmp_array_create_result_n19 = NULL;
    if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(hxc_string), _Alignof(hxc_string), NULL, hxc_array_87af1a2c_element_copy, hxc_array_87af1a2c_element_assign, hxc_array_87af1a2c_element_destroy }, &hxc_l_tmp_array_create_result_n19) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n19->value, &(hxc_string){ (const uint8_t *)"id", 2, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n19->value, &(hxc_string){ (const uint8_t *)"simulationProfile", 17, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n19->value, &(hxc_string){ (const uint8_t *)"renderProfile", 13, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n19->value, &(hxc_string){ (const uint8_t *)"cameraProfile", 13, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n19->value, &(hxc_string){ (const uint8_t *)"audioProfile", 12, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n19->value, &(hxc_string){ (const uint8_t *)"presentation", 12, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_instance_call_argument_2_owner_n13 = hxc_l_tmp_array_create_result_n19;
    struct hxc_array_ref *hxc_l_tmp_instance_call_result_n21 = hxc_caxecraft_content_RuntimeSchemaReader_object(hxc_l_reader, hxc_l_tmp_array_get_result_n17, hxc_l_tmp_load_result_n18, hxc_l_tmp_instance_call_argument_2_owner_n13);
    hxc_l_gc_roots[10] = (const void *)hxc_l_tmp_instance_call_result_n21;
    struct hxc_array_ref *hxc_l_fields = hxc_l_tmp_instance_call_result_n21;
    hxc_l_gc_roots[11] = (const void *)hxc_l_fields;
    hxc_l_gc_roots[12] = (const void *)NULL;
    bool hxc_l_tmp_array_reference_equality_result_n14 = hxc_l_fields == NULL;
    if (hxc_l_tmp_array_reference_equality_result_n14)
    {
      hxc_l_gc_roots[14] = (const void *)NULL;
      if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n13) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_path) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n11) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n10) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return NULL;
    }
    hxc_l_gc_roots[15] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n25 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"id", 2, true, NULL });
    hxc_l_gc_roots[16] = (const void *)hxc_l_tmp_instance_call_result_n25;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_idNode = hxc_l_tmp_instance_call_result_n25;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_load_result_n26 = hxc_l_idNode;
    hxc_l_gc_roots[17] = (const void *)hxc_l_tmp_load_result_n26;
    hxc_string hxc_l_tmp_string_concat_result_n28 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".id", 3, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n28) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_static_call_argument_2_owner_n17 = hxc_l_tmp_string_concat_result_n28;
    hxc_string hxc_l_tmp_call_result_n30 = hxc_caxecraft_content_RuntimeContentPack_readContentId(hxc_l_reader, hxc_l_tmp_load_result_n26, hxc_l_tmp_static_call_argument_2_owner_n17);
    hxc_l_id = hxc_l_tmp_call_result_n30;
    hxc_l_gc_roots[18] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n32 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"simulationProfile", 17, true, NULL });
    hxc_l_gc_roots[19] = (const void *)hxc_l_tmp_instance_call_result_n32;
    hxc_string hxc_l_tmp_string_concat_result_n34 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".simulationProfile", 18, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n34) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_static_call_argument_2_owner_n19 = hxc_l_tmp_string_concat_result_n34;
    hxc_string hxc_l_tmp_static_call_argument_2_borrow_result_n35 = hxc_l_tmp_static_call_argument_2_owner_n19;
    struct hxc_array_ref *hxc_l_tmp_array_create_result_n36 = NULL;
    if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(hxc_string), _Alignof(hxc_string), NULL, hxc_array_87af1a2c_element_copy, hxc_array_87af1a2c_element_assign, hxc_array_87af1a2c_element_destroy }, &hxc_l_tmp_array_create_result_n36) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n36->value, &(hxc_string){ (const uint8_t *)"bounded-water", 13, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_static_call_argument_3_owner_n20 = hxc_l_tmp_array_create_result_n36;
    hxc_string hxc_l_tmp_call_result_n38 = hxc_caxecraft_content_RuntimeContentPack_readClosed(hxc_l_reader, hxc_l_tmp_instance_call_result_n32, hxc_l_tmp_static_call_argument_2_borrow_result_n35, hxc_l_tmp_static_call_argument_3_owner_n20);
    hxc_l_simulation = hxc_l_tmp_call_result_n38;
    hxc_l_gc_roots[20] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n40 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"renderProfile", 13, true, NULL });
    hxc_l_gc_roots[21] = (const void *)hxc_l_tmp_instance_call_result_n40;
    hxc_string hxc_l_tmp_string_concat_result_n42 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".renderProfile", 14, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n42) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_static_call_argument_2_owner_n22 = hxc_l_tmp_string_concat_result_n42;
    hxc_string hxc_l_tmp_static_call_argument_2_borrow_result_n43 = hxc_l_tmp_static_call_argument_2_owner_n22;
    struct hxc_array_ref *hxc_l_tmp_array_create_result_n44 = NULL;
    if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(hxc_string), _Alignof(hxc_string), NULL, hxc_array_87af1a2c_element_copy, hxc_array_87af1a2c_element_assign, hxc_array_87af1a2c_element_destroy }, &hxc_l_tmp_array_create_result_n44) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n44->value, &(hxc_string){ (const uint8_t *)"translucent-voxel", 17, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_static_call_argument_3_owner_n23 = hxc_l_tmp_array_create_result_n44;
    hxc_string hxc_l_tmp_call_result_n46 = hxc_caxecraft_content_RuntimeContentPack_readClosed(hxc_l_reader, hxc_l_tmp_instance_call_result_n40, hxc_l_tmp_static_call_argument_2_borrow_result_n43, hxc_l_tmp_static_call_argument_3_owner_n23);
    hxc_l_render = hxc_l_tmp_call_result_n46;
    hxc_l_gc_roots[22] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n48 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"cameraProfile", 13, true, NULL });
    hxc_l_gc_roots[23] = (const void *)hxc_l_tmp_instance_call_result_n48;
    hxc_string hxc_l_tmp_string_concat_result_n50 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".cameraProfile", 14, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n50) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_static_call_argument_2_owner_n25 = hxc_l_tmp_string_concat_result_n50;
    hxc_string hxc_l_tmp_static_call_argument_2_borrow_result_n51 = hxc_l_tmp_static_call_argument_2_owner_n25;
    struct hxc_array_ref *hxc_l_tmp_array_create_result_n52 = NULL;
    if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(hxc_string), _Alignof(hxc_string), NULL, hxc_array_87af1a2c_element_copy, hxc_array_87af1a2c_element_assign, hxc_array_87af1a2c_element_destroy }, &hxc_l_tmp_array_create_result_n52) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n52->value, &(hxc_string){ (const uint8_t *)"clear-submersion", 16, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_static_call_argument_3_owner_n26 = hxc_l_tmp_array_create_result_n52;
    hxc_string hxc_l_tmp_call_result_n54 = hxc_caxecraft_content_RuntimeContentPack_readClosed(hxc_l_reader, hxc_l_tmp_instance_call_result_n48, hxc_l_tmp_static_call_argument_2_borrow_result_n51, hxc_l_tmp_static_call_argument_3_owner_n26);
    hxc_l_camera = hxc_l_tmp_call_result_n54;
    hxc_l_gc_roots[24] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n56 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"audioProfile", 12, true, NULL });
    hxc_l_gc_roots[25] = (const void *)hxc_l_tmp_instance_call_result_n56;
    hxc_string hxc_l_tmp_string_concat_result_n58 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".audioProfile", 13, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n58) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_static_call_argument_2_owner_n28 = hxc_l_tmp_string_concat_result_n58;
    hxc_string hxc_l_tmp_static_call_argument_2_borrow_result_n59 = hxc_l_tmp_static_call_argument_2_owner_n28;
    struct hxc_array_ref *hxc_l_tmp_array_create_result_n60 = NULL;
    if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(hxc_string), _Alignof(hxc_string), NULL, hxc_array_87af1a2c_element_copy, hxc_array_87af1a2c_element_assign, hxc_array_87af1a2c_element_destroy }, &hxc_l_tmp_array_create_result_n60) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n60->value, &(hxc_string){ (const uint8_t *)"fresh-water", 11, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_static_call_argument_3_owner_n29 = hxc_l_tmp_array_create_result_n60;
    hxc_string hxc_l_tmp_call_result_n62 = hxc_caxecraft_content_RuntimeContentPack_readClosed(hxc_l_reader, hxc_l_tmp_instance_call_result_n56, hxc_l_tmp_static_call_argument_2_borrow_result_n59, hxc_l_tmp_static_call_argument_3_owner_n29);
    hxc_l_audio = hxc_l_tmp_call_result_n62;
    hxc_l_gc_roots[26] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n64 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"presentation", 12, true, NULL });
    hxc_l_gc_roots[27] = (const void *)hxc_l_tmp_instance_call_result_n64;
    hxc_string hxc_l_tmp_string_concat_result_n66 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".presentation", 13, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n66) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_static_call_argument_2_owner_n31 = hxc_l_tmp_string_concat_result_n66;
    struct hxc_caxecraft_content_RuntimePresentation *hxc_l_tmp_call_result_n68 = hxc_caxecraft_content_RuntimeContentPack_readPresentation(hxc_l_reader, hxc_l_tmp_instance_call_result_n64, hxc_l_tmp_static_call_argument_2_owner_n31, hxc_l_assets);
    hxc_l_gc_roots[28] = (const void *)hxc_l_tmp_call_result_n68;
    struct hxc_caxecraft_content_RuntimePresentation *hxc_l_presentation = hxc_l_tmp_call_result_n68;
    struct hxc_optional_caxecraft_content_RuntimeSchemaDiagnostic hxc_l_tmp_class_field_load_result_n69 = (*hxc_l_reader).hxc_failure;
    bool hxc_l_tmp_short_circuit_result_n32 = hxc_l_tmp_class_field_load_result_n69.hxc_has_value;
    if (!hxc_l_tmp_class_field_load_result_n69.hxc_has_value)
    {
      bool hxc_l_tmp_string_null_equality_result_n33 = hxc_l_id.data == NULL;
      hxc_l_tmp_short_circuit_result_n32 = hxc_l_tmp_string_null_equality_result_n33;
    }
    bool hxc_l_tmp_short_circuit_load_result_n72 = hxc_l_tmp_short_circuit_result_n32;
    bool hxc_l_tmp_short_circuit_result_n34 = hxc_l_tmp_short_circuit_load_result_n72;
    if (!hxc_l_tmp_short_circuit_load_result_n72)
    {
      bool hxc_l_tmp_string_null_equality_result_n35 = hxc_l_simulation.data == NULL;
      hxc_l_tmp_short_circuit_result_n34 = hxc_l_tmp_string_null_equality_result_n35;
    }
    bool hxc_l_tmp_short_circuit_load_result_n75 = hxc_l_tmp_short_circuit_result_n34;
    bool hxc_l_tmp_short_circuit_result_n36 = hxc_l_tmp_short_circuit_load_result_n75;
    if (!hxc_l_tmp_short_circuit_load_result_n75)
    {
      bool hxc_l_tmp_string_null_equality_result_n37 = hxc_l_render.data == NULL;
      hxc_l_tmp_short_circuit_result_n36 = hxc_l_tmp_string_null_equality_result_n37;
    }
    bool hxc_l_tmp_short_circuit_load_result_n78 = hxc_l_tmp_short_circuit_result_n36;
    bool hxc_l_tmp_short_circuit_result_n38 = hxc_l_tmp_short_circuit_load_result_n78;
    if (!hxc_l_tmp_short_circuit_load_result_n78)
    {
      bool hxc_l_tmp_string_null_equality_result_n39 = hxc_l_camera.data == NULL;
      hxc_l_tmp_short_circuit_result_n38 = hxc_l_tmp_string_null_equality_result_n39;
    }
    bool hxc_l_tmp_short_circuit_load_result_n81 = hxc_l_tmp_short_circuit_result_n38;
    bool hxc_l_tmp_short_circuit_result_n40 = hxc_l_tmp_short_circuit_load_result_n81;
    if (!hxc_l_tmp_short_circuit_load_result_n81)
    {
      bool hxc_l_tmp_string_null_equality_result_n41 = hxc_l_audio.data == NULL;
      hxc_l_tmp_short_circuit_result_n40 = hxc_l_tmp_string_null_equality_result_n41;
    }
    bool hxc_l_tmp_short_circuit_load_result_n84 = hxc_l_tmp_short_circuit_result_n40;
    bool hxc_l_tmp_short_circuit_result_n42 = hxc_l_tmp_short_circuit_load_result_n84;
    if (!hxc_l_tmp_short_circuit_load_result_n84)
    {
      hxc_l_gc_roots[29] = (const void *)hxc_l_presentation;
      hxc_l_gc_roots[30] = (const void *)NULL;
      hxc_l_tmp_short_circuit_result_n42 = hxc_l_presentation == NULL;
    }
    if (hxc_l_tmp_short_circuit_result_n42)
    {
      hxc_l_gc_roots[31] = (const void *)NULL;
      if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n31) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_audio) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_ref_release(hxc_l_tmp_static_call_argument_3_owner_n29) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n28) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_camera) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_ref_release(hxc_l_tmp_static_call_argument_3_owner_n26) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n25) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_render) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_ref_release(hxc_l_tmp_static_call_argument_3_owner_n23) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n22) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_simulation) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_ref_release(hxc_l_tmp_static_call_argument_3_owner_n20) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n19) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_id) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n17) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n13) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_path) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n11) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n10) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return NULL;
    }
    struct hxc_array_ref *hxc_l_tmp_load_result_n87 = hxc_l_result;
    hxc_l_gc_roots[32] = (const void *)hxc_l_tmp_load_result_n87;
    hxc_string hxc_l_tmp_load_result_n88 = hxc_l_id;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_load_result_n89 = hxc_l_idNode;
    hxc_l_gc_roots[33] = (const void *)hxc_l_tmp_load_result_n89;
    if (hxc_l_tmp_load_result_n89 == NULL)
    {
      abort();
    }
    int32_t hxc_l_tmp_class_field_load_result_n90 = (*hxc_l_tmp_load_result_n89).hxc_line;
    hxc_l_gc_roots[34] = (const void *)hxc_l_idNode;
    int32_t hxc_l_tmp_class_field_load_result_n92 = (*hxc_l_idNode).hxc_column;
    struct hxc_caxecraft_content_RuntimePresentation *hxc_l_tmp_load_result_n93 = hxc_l_presentation;
    hxc_l_gc_roots[35] = (const void *)hxc_l_tmp_load_result_n93;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeFluidDefinition *hxc_l_tmp_managed_class_result_n94 = NULL;
    if (hxc_gc_allocate(&hxc_program_gc, &hxc_caxecraft_content_RuntimeContentPack_RuntimeFluidDefinition_descriptor, (void **)&hxc_l_tmp_managed_class_result_n94) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[36] = (const void *)hxc_l_tmp_managed_class_result_n94;
    hxc_compiler_constructor_caxecraft_content_RuntimeContentPack_RuntimeFluidDefinition(hxc_l_tmp_managed_class_result_n94, hxc_l_tmp_load_result_n88, hxc_l_tmp_class_field_load_result_n90, hxc_l_tmp_class_field_load_result_n92, hxc_l_tmp_load_result_n93);
    hxc_l_gc_roots[37] = (const void *)hxc_l_tmp_managed_class_result_n94;
    int32_t hxc_l_tmp_array_push_result_n95;
    if (hxc_array_ref_push_copy(hxc_l_tmp_load_result_n87, &(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeFluidDefinition *){ hxc_l_tmp_managed_class_result_n94 }, &hxc_l_tmp_array_push_result_n95) != HXC_STATUS_OK)
    {
      abort();
    }
    (void)hxc_l_tmp_array_push_result_n95;
    if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n31) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_audio) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_ref_release(hxc_l_tmp_static_call_argument_3_owner_n29) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n28) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_camera) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_ref_release(hxc_l_tmp_static_call_argument_3_owner_n26) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n25) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_render) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_ref_release(hxc_l_tmp_static_call_argument_3_owner_n23) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n22) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_simulation) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_ref_release(hxc_l_tmp_static_call_argument_3_owner_n20) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n19) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_id) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n17) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n13) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_path) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n11) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n10) != HXC_STATUS_OK)
    {
      abort();
    }
  }
  hxc_l_gc_roots[13] = (const void *)hxc_l_result;
  bool hxc_l_tmp_call_result_n97 = hxc_caxecraft_content_RuntimeContentPack_validateFluidOrder(hxc_l_reader, (hxc_string){ (const uint8_t *)"fluids", 6, true, NULL }, hxc_l_result);
  if (!hxc_l_tmp_call_result_n97)
  {
    hxc_l_gc_roots[39] = (const void *)NULL;
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return NULL;
  }
  hxc_l_gc_roots[38] = (const void *)hxc_l_result;
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return hxc_l_result;
}

struct hxc_array_ref *hxc_caxecraft_content_RuntimeContentPack_readIdArray(struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_reader, struct hxc_caxecraft_content_ContentJsonNode *hxc_l_node, hxc_string hxc_l_path, int32_t hxc_l_minimum, int32_t hxc_l_maximum)
{
  const void *volatile hxc_l_gc_roots[20] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_node;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 20, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_value = { 0 };
  hxc_string hxc_l_tmp_string_concat_left_owner_n12 = { 0 };
  hxc_string hxc_l_tmp_string_concat_right_owner_n13 = { 0 };
  hxc_string hxc_l_tmp_string_concat_left_owner_n14 = { 0 };
  hxc_string hxc_l_tmp_static_call_argument_2_owner_n15 = { 0 };
  if (hxc_l_reader == NULL)
  {
    abort();
  }
  struct hxc_array_ref *hxc_l_tmp_instance_call_result_n0 = hxc_caxecraft_content_RuntimeSchemaReader_array(hxc_l_reader, hxc_l_node, hxc_l_path, hxc_l_minimum, hxc_l_maximum);
  hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_instance_call_result_n0;
  struct hxc_array_ref *hxc_l_values = hxc_l_tmp_instance_call_result_n0;
  hxc_l_gc_roots[2] = (const void *)hxc_l_values;
  hxc_l_gc_roots[3] = (const void *)NULL;
  bool hxc_l_tmp_array_reference_equality_result_n6 = hxc_l_values == NULL;
  if (hxc_l_tmp_array_reference_equality_result_n6)
  {
    hxc_l_gc_roots[4] = (const void *)NULL;
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return NULL;
  }
  struct hxc_array_ref *hxc_l_tmp_array_create_result_n3 = NULL;
  if (hxc_gc_allocate(&hxc_program_gc, &hxc_array_70e85228_descriptor, (void **)&hxc_l_tmp_array_create_result_n3) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_array_ref_init_in_place(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeLocatedId *), _Alignof(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeLocatedId *), NULL, NULL, NULL, NULL }, hxc_l_tmp_array_create_result_n3) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_gc_roots[5] = (const void *)hxc_l_tmp_array_create_result_n3;
  struct hxc_array_ref *hxc_l_result = hxc_l_tmp_array_create_result_n3;
  int32_t hxc_l_g = 0;
  hxc_l_gc_roots[6] = (const void *)hxc_l_values;
  int32_t hxc_l_tmp_array_length_result_n5;
  if (hxc_array_ref_length(hxc_l_values, &hxc_l_tmp_array_length_result_n5) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_g1 = hxc_l_tmp_array_length_result_n5;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n6 = hxc_l_g;
    if (!(hxc_l_tmp_load_result_n6 < hxc_l_g1))
    {
      break;
    }
    int32_t hxc_l_tmp_increment_load_result_n8 = hxc_l_g;
    hxc_l_g = hxc_i32_add_wrapping(hxc_l_tmp_increment_load_result_n8, 1);
    int32_t hxc_l_index = hxc_l_tmp_increment_load_result_n8;
    struct hxc_array_ref *hxc_l_tmp_load_result_n9 = hxc_l_values;
    hxc_l_gc_roots[7] = (const void *)hxc_l_tmp_load_result_n9;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_array_get_result_n11;
    if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n9, (size_t)hxc_l_index, &hxc_l_tmp_array_get_result_n11) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[8] = (const void *)hxc_l_tmp_array_get_result_n11;
    hxc_string hxc_l_tmp_string_concat_result_n12 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)"[", 1, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n12) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_string_concat_left_owner_n12 = hxc_l_tmp_string_concat_result_n12;
    hxc_string hxc_l_tmp_string_concat_left_borrow_result_n13 = hxc_l_tmp_string_concat_left_owner_n12;
    hxc_string hxc_l_tmp_std_string_int_result_n15 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_from_int32(hxc_l_index, hxc_default_allocator(), &hxc_l_tmp_std_string_int_result_n15) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_string_concat_right_owner_n13 = hxc_l_tmp_std_string_int_result_n15;
    hxc_string hxc_l_tmp_string_concat_result_n17 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_tmp_string_concat_left_borrow_result_n13, hxc_l_tmp_string_concat_right_owner_n13, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n17) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_string_concat_left_owner_n14 = hxc_l_tmp_string_concat_result_n17;
    hxc_string hxc_l_tmp_string_concat_result_n19 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_tmp_string_concat_left_owner_n14, (hxc_string){ (const uint8_t *)"]", 1, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n19) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_static_call_argument_2_owner_n15 = hxc_l_tmp_string_concat_result_n19;
    hxc_string hxc_l_tmp_call_result_n21 = hxc_caxecraft_content_RuntimeContentPack_readContentId(hxc_l_reader, hxc_l_tmp_array_get_result_n11, hxc_l_tmp_static_call_argument_2_owner_n15);
    hxc_l_value = hxc_l_tmp_call_result_n21;
    bool hxc_l_tmp_string_null_equality_result_n16 = hxc_l_value.data == NULL;
    if (hxc_l_tmp_string_null_equality_result_n16)
    {
      hxc_l_gc_roots[10] = (const void *)NULL;
      if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n15) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n14) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n13) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n12) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return NULL;
    }
    struct hxc_array_ref *hxc_l_tmp_load_result_n24 = hxc_l_result;
    hxc_l_gc_roots[11] = (const void *)hxc_l_tmp_load_result_n24;
    hxc_string hxc_l_tmp_load_result_n25 = hxc_l_value;
    struct hxc_array_ref *hxc_l_tmp_load_result_n26 = hxc_l_values;
    hxc_l_gc_roots[12] = (const void *)hxc_l_tmp_load_result_n26;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_array_get_result_n28;
    if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n26, (size_t)hxc_l_index, &hxc_l_tmp_array_get_result_n28) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[13] = (const void *)hxc_l_tmp_array_get_result_n28;
    if (hxc_l_tmp_array_get_result_n28 == NULL)
    {
      abort();
    }
    int32_t hxc_l_tmp_class_field_load_result_n29 = (*hxc_l_tmp_array_get_result_n28).hxc_line;
    struct hxc_array_ref *hxc_l_tmp_load_result_n30 = hxc_l_values;
    hxc_l_gc_roots[14] = (const void *)hxc_l_tmp_load_result_n30;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_array_get_result_n32;
    if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n30, (size_t)hxc_l_index, &hxc_l_tmp_array_get_result_n32) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[15] = (const void *)hxc_l_tmp_array_get_result_n32;
    if (hxc_l_tmp_array_get_result_n32 == NULL)
    {
      abort();
    }
    int32_t hxc_l_tmp_class_field_load_result_n33 = (*hxc_l_tmp_array_get_result_n32).hxc_column;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeLocatedId *hxc_l_tmp_managed_class_result_n34 = NULL;
    if (hxc_gc_allocate(&hxc_program_gc, &hxc_caxecraft_content_RuntimeContentPack_RuntimeLocatedId_descriptor, (void **)&hxc_l_tmp_managed_class_result_n34) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[16] = (const void *)hxc_l_tmp_managed_class_result_n34;
    hxc_compiler_constructor_caxecraft_content_RuntimeContentPack_RuntimeLocatedId(hxc_l_tmp_managed_class_result_n34, hxc_l_tmp_load_result_n25, hxc_l_tmp_class_field_load_result_n29, hxc_l_tmp_class_field_load_result_n33);
    hxc_l_gc_roots[17] = (const void *)hxc_l_tmp_managed_class_result_n34;
    int32_t hxc_l_tmp_array_push_result_n35;
    if (hxc_array_ref_push_copy(hxc_l_tmp_load_result_n24, &(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeLocatedId *){ hxc_l_tmp_managed_class_result_n34 }, &hxc_l_tmp_array_push_result_n35) != HXC_STATUS_OK)
    {
      abort();
    }
    (void)hxc_l_tmp_array_push_result_n35;
    if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n15) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n14) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n13) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n12) != HXC_STATUS_OK)
    {
      abort();
    }
  }
  hxc_l_gc_roots[9] = (const void *)hxc_l_result;
  bool hxc_l_tmp_call_result_n37 = hxc_caxecraft_content_RuntimeContentPack_validateOrder(hxc_l_reader, hxc_l_node, hxc_l_path, hxc_l_result);
  if (!hxc_l_tmp_call_result_n37)
  {
    hxc_l_gc_roots[19] = (const void *)NULL;
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return NULL;
  }
  hxc_l_gc_roots[18] = (const void *)hxc_l_result;
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return hxc_l_result;
}

struct hxc_array_ref *hxc_caxecraft_content_RuntimeContentPack_readItems(struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_reader, struct hxc_caxecraft_content_ContentJsonNode *hxc_l_node, struct hxc_caxecraft_content_RuntimeAssetInventory *hxc_l_assets)
{
  const void *volatile hxc_l_gc_roots[45] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_node;
  hxc_l_gc_roots[1] = (const void *)hxc_l_assets;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 45, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_string_concat_right_owner_n10 = { 0 };
  hxc_string hxc_l_tmp_string_concat_left_owner_n11 = { 0 };
  struct hxc_array_ref *hxc_l_tmp_instance_call_argument_2_owner_n13 = { 0 };
  hxc_string hxc_l_id = { 0 };
  hxc_string hxc_l_tmp_static_call_argument_2_owner_n17 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n19 = { 0 };
  hxc_string hxc_l_useText = { 0 };
  hxc_string hxc_l_tmp_static_call_argument_2_owner_n21 = { 0 };
  struct hxc_array_ref *hxc_l_tmp_static_call_argument_3_owner_n22 = { 0 };
  struct hxc_optional_caxecraft_content_LocatedOptionalString hxc_l_placement = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n24 = { 0 };
  struct hxc_optional_caxecraft_content_LocatedOptionalString hxc_l_aquatic = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n26 = { 0 };
  hxc_string hxc_l_tmp_static_call_argument_2_owner_n28 = { 0 };
  struct hxc_caxecraft_content_RuntimeSchemaErrorKind hxc_l_tmp_instance_call_argument_1_owner_n42 = { 0 };
  hxc_string hxc_l_path = { 0 };
  if (hxc_l_reader == NULL)
  {
    abort();
  }
  struct hxc_array_ref *hxc_l_tmp_instance_call_result_n0 = hxc_caxecraft_content_RuntimeSchemaReader_array(hxc_l_reader, hxc_l_node, (hxc_string){ (const uint8_t *)"items", 5, true, NULL }, 0, 128);
  hxc_l_gc_roots[2] = (const void *)hxc_l_tmp_instance_call_result_n0;
  struct hxc_array_ref *hxc_l_values = hxc_l_tmp_instance_call_result_n0;
  hxc_l_gc_roots[3] = (const void *)hxc_l_values;
  hxc_l_gc_roots[4] = (const void *)NULL;
  bool hxc_l_tmp_array_reference_equality_result_n4 = hxc_l_values == NULL;
  if (hxc_l_tmp_array_reference_equality_result_n4)
  {
    hxc_l_gc_roots[5] = (const void *)NULL;
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return NULL;
  }
  struct hxc_array_ref *hxc_l_tmp_array_create_result_n3 = NULL;
  if (hxc_gc_allocate(&hxc_program_gc, &hxc_array_fb75e297_descriptor, (void **)&hxc_l_tmp_array_create_result_n3) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_array_ref_init_in_place(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeItemDefinition *), _Alignof(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeItemDefinition *), NULL, NULL, NULL, NULL }, hxc_l_tmp_array_create_result_n3) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_gc_roots[6] = (const void *)hxc_l_tmp_array_create_result_n3;
  struct hxc_array_ref *hxc_l_result = hxc_l_tmp_array_create_result_n3;
  int32_t hxc_l_g = 0;
  hxc_l_gc_roots[7] = (const void *)hxc_l_values;
  int32_t hxc_l_tmp_array_length_result_n5;
  if (hxc_array_ref_length(hxc_l_values, &hxc_l_tmp_array_length_result_n5) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_g1 = hxc_l_tmp_array_length_result_n5;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n6 = hxc_l_g;
    if (!(hxc_l_tmp_load_result_n6 < hxc_l_g1))
    {
      break;
    }
    int32_t hxc_l_tmp_increment_load_result_n8 = hxc_l_g;
    hxc_l_g = hxc_i32_add_wrapping(hxc_l_tmp_increment_load_result_n8, 1);
    int32_t hxc_l_index = hxc_l_tmp_increment_load_result_n8;
    hxc_string hxc_l_tmp_std_string_int_result_n10 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_from_int32(hxc_l_index, hxc_default_allocator(), &hxc_l_tmp_std_string_int_result_n10) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_string_concat_right_owner_n10 = hxc_l_tmp_std_string_int_result_n10;
    hxc_string hxc_l_tmp_string_concat_result_n12 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref((hxc_string){ (const uint8_t *)"items[", 6, true, NULL }, hxc_l_tmp_string_concat_right_owner_n10, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n12) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_string_concat_left_owner_n11 = hxc_l_tmp_string_concat_result_n12;
    hxc_string hxc_l_tmp_string_concat_result_n14 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_tmp_string_concat_left_owner_n11, (hxc_string){ (const uint8_t *)"]", 1, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n14) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_path = hxc_l_tmp_string_concat_result_n14;
    struct hxc_array_ref *hxc_l_tmp_load_result_n15 = hxc_l_values;
    hxc_l_gc_roots[8] = (const void *)hxc_l_tmp_load_result_n15;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_array_get_result_n17;
    if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n15, (size_t)hxc_l_index, &hxc_l_tmp_array_get_result_n17) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[9] = (const void *)hxc_l_tmp_array_get_result_n17;
    hxc_string hxc_l_tmp_load_result_n18 = hxc_l_path;
    struct hxc_array_ref *hxc_l_tmp_array_create_result_n19 = NULL;
    if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(hxc_string), _Alignof(hxc_string), NULL, hxc_array_87af1a2c_element_copy, hxc_array_87af1a2c_element_assign, hxc_array_87af1a2c_element_destroy }, &hxc_l_tmp_array_create_result_n19) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n19->value, &(hxc_string){ (const uint8_t *)"id", 2, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n19->value, &(hxc_string){ (const uint8_t *)"maxStack", 8, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n19->value, &(hxc_string){ (const uint8_t *)"useProfile", 10, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n19->value, &(hxc_string){ (const uint8_t *)"placementBlock", 14, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n19->value, &(hxc_string){ (const uint8_t *)"aquaticProfile", 14, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n19->value, &(hxc_string){ (const uint8_t *)"icon", 4, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_instance_call_argument_2_owner_n13 = hxc_l_tmp_array_create_result_n19;
    struct hxc_array_ref *hxc_l_tmp_instance_call_result_n21 = hxc_caxecraft_content_RuntimeSchemaReader_object(hxc_l_reader, hxc_l_tmp_array_get_result_n17, hxc_l_tmp_load_result_n18, hxc_l_tmp_instance_call_argument_2_owner_n13);
    hxc_l_gc_roots[10] = (const void *)hxc_l_tmp_instance_call_result_n21;
    struct hxc_array_ref *hxc_l_fields = hxc_l_tmp_instance_call_result_n21;
    hxc_l_gc_roots[11] = (const void *)hxc_l_fields;
    hxc_l_gc_roots[12] = (const void *)NULL;
    bool hxc_l_tmp_array_reference_equality_result_n14 = hxc_l_fields == NULL;
    if (hxc_l_tmp_array_reference_equality_result_n14)
    {
      hxc_l_gc_roots[14] = (const void *)NULL;
      if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n13) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_path) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n11) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n10) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return NULL;
    }
    hxc_l_gc_roots[15] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n25 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"id", 2, true, NULL });
    hxc_l_gc_roots[16] = (const void *)hxc_l_tmp_instance_call_result_n25;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_idNode = hxc_l_tmp_instance_call_result_n25;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_load_result_n26 = hxc_l_idNode;
    hxc_l_gc_roots[17] = (const void *)hxc_l_tmp_load_result_n26;
    hxc_string hxc_l_tmp_string_concat_result_n28 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".id", 3, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n28) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_static_call_argument_2_owner_n17 = hxc_l_tmp_string_concat_result_n28;
    hxc_string hxc_l_tmp_call_result_n30 = hxc_caxecraft_content_RuntimeContentPack_readContentId(hxc_l_reader, hxc_l_tmp_load_result_n26, hxc_l_tmp_static_call_argument_2_owner_n17);
    hxc_l_id = hxc_l_tmp_call_result_n30;
    hxc_l_gc_roots[18] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n32 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"maxStack", 8, true, NULL });
    hxc_l_gc_roots[19] = (const void *)hxc_l_tmp_instance_call_result_n32;
    hxc_string hxc_l_tmp_string_concat_result_n34 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".maxStack", 9, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n34) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_instance_call_argument_1_owner_n19 = hxc_l_tmp_string_concat_result_n34;
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_instance_call_result_n36 = hxc_caxecraft_content_RuntimeSchemaReader_integer(hxc_l_reader, hxc_l_tmp_instance_call_result_n32, hxc_l_tmp_instance_call_argument_1_owner_n19, 1, 64);
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_maximumStack = hxc_l_tmp_instance_call_result_n36;
    hxc_l_gc_roots[20] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n38 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"useProfile", 10, true, NULL });
    hxc_l_gc_roots[21] = (const void *)hxc_l_tmp_instance_call_result_n38;
    hxc_string hxc_l_tmp_string_concat_result_n40 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".useProfile", 11, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n40) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_static_call_argument_2_owner_n21 = hxc_l_tmp_string_concat_result_n40;
    hxc_string hxc_l_tmp_static_call_argument_2_borrow_result_n41 = hxc_l_tmp_static_call_argument_2_owner_n21;
    struct hxc_array_ref *hxc_l_tmp_array_create_result_n42 = NULL;
    if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(hxc_string), _Alignof(hxc_string), NULL, hxc_array_87af1a2c_element_copy, hxc_array_87af1a2c_element_assign, hxc_array_87af1a2c_element_destroy }, &hxc_l_tmp_array_create_result_n42) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n42->value, &(hxc_string){ (const uint8_t *)"consume-one-heart", 17, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n42->value, &(hxc_string){ (const uint8_t *)"equip-aquatic", 13, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n42->value, &(hxc_string){ (const uint8_t *)"haxeforge-tool", 14, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n42->value, &(hxc_string){ (const uint8_t *)"light-source", 12, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n42->value, &(hxc_string){ (const uint8_t *)"melee-sword", 11, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n42->value, &(hxc_string){ (const uint8_t *)"none", 4, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n42->value, &(hxc_string){ (const uint8_t *)"place-block", 11, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_static_call_argument_3_owner_n22 = hxc_l_tmp_array_create_result_n42;
    hxc_string hxc_l_tmp_call_result_n44 = hxc_caxecraft_content_RuntimeContentPack_readClosed(hxc_l_reader, hxc_l_tmp_instance_call_result_n38, hxc_l_tmp_static_call_argument_2_borrow_result_n41, hxc_l_tmp_static_call_argument_3_owner_n22);
    hxc_l_useText = hxc_l_tmp_call_result_n44;
    hxc_l_gc_roots[22] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n46 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"placementBlock", 14, true, NULL });
    hxc_l_gc_roots[23] = (const void *)hxc_l_tmp_instance_call_result_n46;
    hxc_string hxc_l_tmp_string_concat_result_n48 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".placementBlock", 15, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n48) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_instance_call_argument_1_owner_n24 = hxc_l_tmp_string_concat_result_n48;
    struct hxc_optional_caxecraft_content_LocatedOptionalString hxc_l_tmp_instance_call_result_n50 = hxc_caxecraft_content_RuntimeSchemaReader_nullableContentId(hxc_l_reader, hxc_l_tmp_instance_call_result_n46, hxc_l_tmp_instance_call_argument_1_owner_n24);
    hxc_l_placement = hxc_l_tmp_instance_call_result_n50;
    hxc_l_gc_roots[24] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n52 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"aquaticProfile", 14, true, NULL });
    hxc_l_gc_roots[25] = (const void *)hxc_l_tmp_instance_call_result_n52;
    hxc_string hxc_l_tmp_string_concat_result_n54 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".aquaticProfile", 15, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n54) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_instance_call_argument_1_owner_n26 = hxc_l_tmp_string_concat_result_n54;
    struct hxc_optional_caxecraft_content_LocatedOptionalString hxc_l_tmp_instance_call_result_n56 = hxc_caxecraft_content_RuntimeSchemaReader_nullableContentId(hxc_l_reader, hxc_l_tmp_instance_call_result_n52, hxc_l_tmp_instance_call_argument_1_owner_n26);
    hxc_l_aquatic = hxc_l_tmp_instance_call_result_n56;
    hxc_l_gc_roots[26] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n58 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"icon", 4, true, NULL });
    hxc_l_gc_roots[27] = (const void *)hxc_l_tmp_instance_call_result_n58;
    hxc_string hxc_l_tmp_string_concat_result_n60 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".icon", 5, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n60) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_static_call_argument_2_owner_n28 = hxc_l_tmp_string_concat_result_n60;
    struct hxc_caxecraft_content_RuntimePresentation *hxc_l_tmp_call_result_n62 = hxc_caxecraft_content_RuntimeContentPack_readPresentation(hxc_l_reader, hxc_l_tmp_instance_call_result_n58, hxc_l_tmp_static_call_argument_2_owner_n28, hxc_l_assets);
    hxc_l_gc_roots[28] = (const void *)hxc_l_tmp_call_result_n62;
    struct hxc_caxecraft_content_RuntimePresentation *hxc_l_presentation = hxc_l_tmp_call_result_n62;
    struct hxc_optional_caxecraft_content_RuntimeSchemaDiagnostic hxc_l_tmp_class_field_load_result_n63 = (*hxc_l_reader).hxc_failure;
    bool hxc_l_tmp_short_circuit_result_n29 = hxc_l_tmp_class_field_load_result_n63.hxc_has_value;
    if (!hxc_l_tmp_class_field_load_result_n63.hxc_has_value)
    {
      bool hxc_l_tmp_string_null_equality_result_n30 = hxc_l_id.data == NULL;
      hxc_l_tmp_short_circuit_result_n29 = hxc_l_tmp_string_null_equality_result_n30;
    }
    bool hxc_l_tmp_short_circuit_load_result_n66 = hxc_l_tmp_short_circuit_result_n29;
    bool hxc_l_tmp_short_circuit_result_n31 = hxc_l_tmp_short_circuit_load_result_n66;
    if (!hxc_l_tmp_short_circuit_load_result_n66)
    {
      hxc_l_tmp_short_circuit_result_n31 = !hxc_l_maximumStack.hxc_has_value;
    }
    bool hxc_l_tmp_short_circuit_load_result_n68 = hxc_l_tmp_short_circuit_result_n31;
    bool hxc_l_tmp_short_circuit_result_n32 = hxc_l_tmp_short_circuit_load_result_n68;
    if (!hxc_l_tmp_short_circuit_load_result_n68)
    {
      bool hxc_l_tmp_string_null_equality_result_n33 = hxc_l_useText.data == NULL;
      hxc_l_tmp_short_circuit_result_n32 = hxc_l_tmp_string_null_equality_result_n33;
    }
    bool hxc_l_tmp_short_circuit_load_result_n71 = hxc_l_tmp_short_circuit_result_n32;
    bool hxc_l_tmp_short_circuit_result_n34 = hxc_l_tmp_short_circuit_load_result_n71;
    if (!hxc_l_tmp_short_circuit_load_result_n71)
    {
      hxc_l_tmp_short_circuit_result_n34 = !hxc_l_placement.hxc_has_value;
    }
    bool hxc_l_tmp_short_circuit_load_result_n73 = hxc_l_tmp_short_circuit_result_n34;
    bool hxc_l_tmp_short_circuit_result_n35 = hxc_l_tmp_short_circuit_load_result_n73;
    if (!hxc_l_tmp_short_circuit_load_result_n73)
    {
      hxc_l_tmp_short_circuit_result_n35 = !hxc_l_aquatic.hxc_has_value;
    }
    bool hxc_l_tmp_short_circuit_load_result_n75 = hxc_l_tmp_short_circuit_result_n35;
    bool hxc_l_tmp_short_circuit_result_n36 = hxc_l_tmp_short_circuit_load_result_n75;
    if (!hxc_l_tmp_short_circuit_load_result_n75)
    {
      hxc_l_gc_roots[29] = (const void *)hxc_l_presentation;
      hxc_l_gc_roots[30] = (const void *)NULL;
      hxc_l_tmp_short_circuit_result_n36 = hxc_l_presentation == NULL;
    }
    if (hxc_l_tmp_short_circuit_result_n36)
    {
      hxc_l_gc_roots[31] = (const void *)NULL;
      if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n28) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_optional_01d9fa01_destroy(&hxc_l_aquatic);
      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n26) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_optional_01d9fa01_destroy(&hxc_l_placement);
      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n24) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_useText) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_ref_release(hxc_l_tmp_static_call_argument_3_owner_n22) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n21) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n19) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_id) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n17) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n13) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_path) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n11) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n10) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return NULL;
    }
    bool hxc_l_tmp_string_equality_result_n37 = hxc_l_useText.data != NULL && (hxc_l_useText.byte_length == (hxc_string){ (const uint8_t *)"place-block", 11, true, NULL }.byte_length && (hxc_l_useText.byte_length == 0 || memcmp(hxc_l_useText.data, (hxc_string){ (const uint8_t *)"place-block", 11, true, NULL }.data, hxc_l_useText.byte_length) == 0));
    bool hxc_l_tmp_string_equality_result_result_n80 = hxc_l_tmp_string_equality_result_n37;
    struct hxc_optional_caxecraft_content_LocatedOptionalString hxc_l_tmp_load_result_n81 = hxc_l_placement;
    if (!hxc_l_tmp_load_result_n81.hxc_has_value)
    {
      abort();
    }
    bool hxc_l_tmp_string_null_equality_result_n38 = hxc_l_tmp_load_result_n81.hxc_value.hxc_value.data != NULL;
    bool hxc_l_tmp_string_null_equality_result_result_n84 = hxc_l_tmp_string_null_equality_result_n38;
    bool hxc_l_tmp_short_circuit_result_n39 = hxc_l_tmp_string_equality_result_result_n80 != hxc_l_tmp_string_null_equality_result_result_n84;
    if (!(hxc_l_tmp_string_equality_result_result_n80 != hxc_l_tmp_string_null_equality_result_result_n84))
    {
      bool hxc_l_tmp_string_equality_result_n40 = hxc_l_useText.data != NULL && (hxc_l_useText.byte_length == (hxc_string){ (const uint8_t *)"equip-aquatic", 13, true, NULL }.byte_length && (hxc_l_useText.byte_length == 0 || memcmp(hxc_l_useText.data, (hxc_string){ (const uint8_t *)"equip-aquatic", 13, true, NULL }.data, hxc_l_useText.byte_length) == 0));
      bool hxc_l_tmp_string_equality_result_result_n87 = hxc_l_tmp_string_equality_result_n40;
      struct hxc_optional_caxecraft_content_LocatedOptionalString hxc_l_tmp_load_result_n88 = hxc_l_aquatic;
      if (!hxc_l_tmp_load_result_n88.hxc_has_value)
      {
        abort();
      }
      bool hxc_l_tmp_string_null_equality_result_n41 = hxc_l_tmp_load_result_n88.hxc_value.hxc_value.data != NULL;
      hxc_l_tmp_short_circuit_result_n39 = hxc_l_tmp_string_equality_result_result_n87 != hxc_l_tmp_string_null_equality_result_n41;
    }
    if (hxc_l_tmp_short_circuit_result_n39)
    {
      struct hxc_array_ref *hxc_l_tmp_load_result_n93 = hxc_l_values;
      hxc_l_gc_roots[32] = (const void *)hxc_l_tmp_load_result_n93;
      struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_array_get_result_n95;
      if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n93, (size_t)hxc_l_index, &hxc_l_tmp_array_get_result_n95) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_l_gc_roots[33] = (const void *)hxc_l_tmp_array_get_result_n95;
      hxc_string hxc_l_tmp_string_concat_result_n97 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
      if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".useProfile", 11, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n97) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_l_tmp_instance_call_argument_1_owner_n42 = (struct hxc_caxecraft_content_RuntimeSchemaErrorKind){ .hxc_tag = hxc_caxecraft_content_RuntimeSchemaErrorKind_SchemaInvalidInvariant, .hxc_payload.hxc_SchemaInvalidInvariant.hxc_path = hxc_l_tmp_string_concat_result_n97 };
      hxc_caxecraft_content_RuntimeSchemaReader_reject(hxc_l_reader, hxc_l_tmp_array_get_result_n95, hxc_l_tmp_instance_call_argument_1_owner_n42);
      hxc_l_gc_roots[34] = (const void *)NULL;
      hxc_enum_7ebbe54d_destroy(&hxc_l_tmp_instance_call_argument_1_owner_n42);
      if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n28) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_optional_01d9fa01_destroy(&hxc_l_aquatic);
      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n26) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_optional_01d9fa01_destroy(&hxc_l_placement);
      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n24) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_useText) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_ref_release(hxc_l_tmp_static_call_argument_3_owner_n22) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n21) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n19) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_id) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n17) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n13) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_path) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n11) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n10) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return NULL;
    }
    struct hxc_array_ref *hxc_l_tmp_load_result_n100 = hxc_l_result;
    hxc_l_gc_roots[35] = (const void *)hxc_l_tmp_load_result_n100;
    hxc_string hxc_l_tmp_load_result_n101 = hxc_l_id;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_load_result_n102 = hxc_l_idNode;
    hxc_l_gc_roots[36] = (const void *)hxc_l_tmp_load_result_n102;
    if (hxc_l_tmp_load_result_n102 == NULL)
    {
      abort();
    }
    int32_t hxc_l_tmp_class_field_load_result_n103 = (*hxc_l_tmp_load_result_n102).hxc_line;
    hxc_l_gc_roots[37] = (const void *)hxc_l_idNode;
    int32_t hxc_l_tmp_class_field_load_result_n105 = (*hxc_l_idNode).hxc_column;
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_load_result_n106 = hxc_l_maximumStack;
    if (!hxc_l_tmp_load_result_n106.hxc_has_value)
    {
      abort();
    }
    enum hxc_caxecraft_content_RuntimeItemUseProfile hxc_l_tmp_call_result_n109 = hxc_caxecraft_content_RuntimeContentPack_itemUse(hxc_l_useText);
    struct hxc_optional_caxecraft_content_LocatedOptionalString hxc_l_tmp_load_result_n110 = hxc_l_placement;
    if (!hxc_l_tmp_load_result_n110.hxc_has_value)
    {
      abort();
    }
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference hxc_l_tmp_call_result_n112 = hxc_caxecraft_content_RuntimeContentPack_optionalReference(hxc_l_tmp_load_result_n110.hxc_value);
    hxc_l_gc_roots[38] = hxc_l_tmp_call_result_n112.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference_RuntimeReferenceReady ? (const void *)hxc_l_tmp_call_result_n112.hxc_payload.hxc_RuntimeReferenceReady.hxc_reference : NULL;
    struct hxc_optional_caxecraft_content_LocatedOptionalString hxc_l_tmp_load_result_n113 = hxc_l_aquatic;
    if (!hxc_l_tmp_load_result_n113.hxc_has_value)
    {
      abort();
    }
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference hxc_l_tmp_call_result_n115 = hxc_caxecraft_content_RuntimeContentPack_optionalReference(hxc_l_tmp_load_result_n113.hxc_value);
    hxc_l_gc_roots[39] = hxc_l_tmp_call_result_n115.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference_RuntimeReferenceReady ? (const void *)hxc_l_tmp_call_result_n115.hxc_payload.hxc_RuntimeReferenceReady.hxc_reference : NULL;
    struct hxc_caxecraft_content_RuntimePresentation *hxc_l_tmp_load_result_n116 = hxc_l_presentation;
    hxc_l_gc_roots[40] = (const void *)hxc_l_tmp_load_result_n116;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeItemDefinition *hxc_l_tmp_managed_class_result_n117 = NULL;
    if (hxc_gc_allocate(&hxc_program_gc, &hxc_caxecraft_content_RuntimeContentPack_RuntimeItemDefinition_descriptor, (void **)&hxc_l_tmp_managed_class_result_n117) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[41] = (const void *)hxc_l_tmp_managed_class_result_n117;
    hxc_compiler_constructor_caxecraft_content_RuntimeContentPack_RuntimeItemDefinition(hxc_l_tmp_managed_class_result_n117, hxc_l_tmp_load_result_n101, hxc_l_tmp_class_field_load_result_n103, hxc_l_tmp_class_field_load_result_n105, hxc_l_tmp_load_result_n106.hxc_value, hxc_l_tmp_call_result_n109, hxc_l_tmp_call_result_n112, hxc_l_tmp_call_result_n115, hxc_l_tmp_load_result_n116);
    hxc_l_gc_roots[42] = (const void *)hxc_l_tmp_managed_class_result_n117;
    int32_t hxc_l_tmp_array_push_result_n118;
    if (hxc_array_ref_push_copy(hxc_l_tmp_load_result_n100, &(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeItemDefinition *){ hxc_l_tmp_managed_class_result_n117 }, &hxc_l_tmp_array_push_result_n118) != HXC_STATUS_OK)
    {
      abort();
    }
    (void)hxc_l_tmp_array_push_result_n118;
    if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n28) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_optional_01d9fa01_destroy(&hxc_l_aquatic);
    if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n26) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_optional_01d9fa01_destroy(&hxc_l_placement);
    if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n24) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_useText) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_ref_release(hxc_l_tmp_static_call_argument_3_owner_n22) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n21) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n19) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_id) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n17) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n13) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_path) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n11) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n10) != HXC_STATUS_OK)
    {
      abort();
    }
  }
  hxc_l_gc_roots[13] = (const void *)hxc_l_result;
  bool hxc_l_tmp_call_result_n120 = hxc_caxecraft_content_RuntimeContentPack_validateItemOrder(hxc_l_reader, (hxc_string){ (const uint8_t *)"items", 5, true, NULL }, hxc_l_result);
  if (!hxc_l_tmp_call_result_n120)
  {
    hxc_l_gc_roots[44] = (const void *)NULL;
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return NULL;
  }
  hxc_l_gc_roots[43] = (const void *)hxc_l_result;
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return hxc_l_result;
}

hxc_string hxc_caxecraft_content_RuntimeContentPack_readLogicalPath(struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_reader, struct hxc_caxecraft_content_ContentJsonNode *hxc_l_node, hxc_string hxc_l_path)
{
  const void *volatile hxc_l_gc_roots[1] = { NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_node;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 1, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_returned_string_owner_n5 = { 0 };
  struct hxc_caxecraft_content_RuntimeSchemaErrorKind hxc_l_tmp_instance_call_argument_1_owner_n7 = { 0 };
  if (hxc_l_reader == NULL)
  {
    abort();
  }
  hxc_string hxc_l_tmp_instance_call_result_n0 = hxc_caxecraft_content_RuntimeSchemaReader_string(hxc_l_reader, hxc_l_node, hxc_l_path, 128);
  hxc_string hxc_l_value = hxc_l_tmp_instance_call_result_n0;
  bool hxc_l_tmp_string_null_equality_result_n4 = hxc_l_value.data == NULL;
  if (hxc_l_tmp_string_null_equality_result_n4)
  {
    hxc_l_tmp_returned_string_owner_n5 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_retain(hxc_l_tmp_returned_string_owner_n5) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_string hxc_l_tmp_returned_string_owned_load_result_n3 = hxc_l_tmp_returned_string_owner_n5;
    if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return hxc_l_tmp_returned_string_owned_load_result_n3;
  }
  bool hxc_l_tmp_call_result_n5 = hxc_caxecraft_content_RuntimeSchemaReader_validLogicalPath(hxc_l_value);
  if (!!hxc_l_tmp_call_result_n5)
  {
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return hxc_l_value;
  }
  hxc_string hxc_l_tmp_enum_payload_0_owner_n6 = hxc_l_path;
  if (hxc_string_retain(hxc_l_tmp_enum_payload_0_owner_n6) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_tmp_instance_call_argument_1_owner_n7 = (struct hxc_caxecraft_content_RuntimeSchemaErrorKind){ .hxc_tag = hxc_caxecraft_content_RuntimeSchemaErrorKind_SchemaInvalidLogicalPath, .hxc_payload.hxc_SchemaInvalidLogicalPath.hxc_path = hxc_l_tmp_enum_payload_0_owner_n6 };
  hxc_caxecraft_content_RuntimeSchemaReader_reject(hxc_l_reader, hxc_l_node, hxc_l_tmp_instance_call_argument_1_owner_n7);
  hxc_string hxc_l_tmp_returned_string_owner_n8 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
  if (hxc_string_retain(hxc_l_tmp_returned_string_owner_n8) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_returned_string_owned_load_result_n9 = hxc_l_tmp_returned_string_owner_n8;
  hxc_enum_7ebbe54d_destroy(&hxc_l_tmp_instance_call_argument_1_owner_n7);
  if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return hxc_l_tmp_returned_string_owned_load_result_n9;
}

struct hxc_array_ref *hxc_caxecraft_content_RuntimeContentPack_readNpcs(struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_reader, struct hxc_caxecraft_content_ContentJsonNode *hxc_l_node, struct hxc_caxecraft_content_RuntimeAssetInventory *hxc_l_assets)
{
  const void *volatile hxc_l_gc_roots[38] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_node;
  hxc_l_gc_roots[1] = (const void *)hxc_l_assets;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 38, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_string_concat_right_owner_n10 = { 0 };
  hxc_string hxc_l_tmp_string_concat_left_owner_n11 = { 0 };
  struct hxc_array_ref *hxc_l_tmp_instance_call_argument_2_owner_n13 = { 0 };
  hxc_string hxc_l_id = { 0 };
  hxc_string hxc_l_tmp_static_call_argument_2_owner_n17 = { 0 };
  hxc_string hxc_l_behavior = { 0 };
  hxc_string hxc_l_tmp_static_call_argument_2_owner_n19 = { 0 };
  struct hxc_array_ref *hxc_l_tmp_static_call_argument_3_owner_n20 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n22 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n24 = { 0 };
  hxc_string hxc_l_tmp_static_call_argument_2_owner_n26 = { 0 };
  hxc_string hxc_l_path = { 0 };
  if (hxc_l_reader == NULL)
  {
    abort();
  }
  struct hxc_array_ref *hxc_l_tmp_instance_call_result_n0 = hxc_caxecraft_content_RuntimeSchemaReader_array(hxc_l_reader, hxc_l_node, (hxc_string){ (const uint8_t *)"npcs", 4, true, NULL }, 0, 128);
  hxc_l_gc_roots[2] = (const void *)hxc_l_tmp_instance_call_result_n0;
  struct hxc_array_ref *hxc_l_values = hxc_l_tmp_instance_call_result_n0;
  hxc_l_gc_roots[3] = (const void *)hxc_l_values;
  hxc_l_gc_roots[4] = (const void *)NULL;
  bool hxc_l_tmp_array_reference_equality_result_n4 = hxc_l_values == NULL;
  if (hxc_l_tmp_array_reference_equality_result_n4)
  {
    hxc_l_gc_roots[5] = (const void *)NULL;
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return NULL;
  }
  struct hxc_array_ref *hxc_l_tmp_array_create_result_n3 = NULL;
  if (hxc_gc_allocate(&hxc_program_gc, &hxc_array_1c332922_descriptor, (void **)&hxc_l_tmp_array_create_result_n3) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_array_ref_init_in_place(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeNpcDefinition *), _Alignof(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeNpcDefinition *), NULL, NULL, NULL, NULL }, hxc_l_tmp_array_create_result_n3) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_gc_roots[6] = (const void *)hxc_l_tmp_array_create_result_n3;
  struct hxc_array_ref *hxc_l_result = hxc_l_tmp_array_create_result_n3;
  int32_t hxc_l_g = 0;
  hxc_l_gc_roots[7] = (const void *)hxc_l_values;
  int32_t hxc_l_tmp_array_length_result_n5;
  if (hxc_array_ref_length(hxc_l_values, &hxc_l_tmp_array_length_result_n5) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_g1 = hxc_l_tmp_array_length_result_n5;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n6 = hxc_l_g;
    if (!(hxc_l_tmp_load_result_n6 < hxc_l_g1))
    {
      break;
    }
    int32_t hxc_l_tmp_increment_load_result_n8 = hxc_l_g;
    hxc_l_g = hxc_i32_add_wrapping(hxc_l_tmp_increment_load_result_n8, 1);
    int32_t hxc_l_index = hxc_l_tmp_increment_load_result_n8;
    hxc_string hxc_l_tmp_std_string_int_result_n10 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_from_int32(hxc_l_index, hxc_default_allocator(), &hxc_l_tmp_std_string_int_result_n10) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_string_concat_right_owner_n10 = hxc_l_tmp_std_string_int_result_n10;
    hxc_string hxc_l_tmp_string_concat_result_n12 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref((hxc_string){ (const uint8_t *)"npcs[", 5, true, NULL }, hxc_l_tmp_string_concat_right_owner_n10, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n12) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_string_concat_left_owner_n11 = hxc_l_tmp_string_concat_result_n12;
    hxc_string hxc_l_tmp_string_concat_result_n14 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_tmp_string_concat_left_owner_n11, (hxc_string){ (const uint8_t *)"]", 1, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n14) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_path = hxc_l_tmp_string_concat_result_n14;
    struct hxc_array_ref *hxc_l_tmp_load_result_n15 = hxc_l_values;
    hxc_l_gc_roots[8] = (const void *)hxc_l_tmp_load_result_n15;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_array_get_result_n17;
    if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n15, (size_t)hxc_l_index, &hxc_l_tmp_array_get_result_n17) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[9] = (const void *)hxc_l_tmp_array_get_result_n17;
    hxc_string hxc_l_tmp_load_result_n18 = hxc_l_path;
    struct hxc_array_ref *hxc_l_tmp_array_create_result_n19 = NULL;
    if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(hxc_string), _Alignof(hxc_string), NULL, hxc_array_87af1a2c_element_copy, hxc_array_87af1a2c_element_assign, hxc_array_87af1a2c_element_destroy }, &hxc_l_tmp_array_create_result_n19) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n19->value, &(hxc_string){ (const uint8_t *)"id", 2, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n19->value, &(hxc_string){ (const uint8_t *)"behaviorProfile", 15, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n19->value, &(hxc_string){ (const uint8_t *)"maxHealth", 9, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n19->value, &(hxc_string){ (const uint8_t *)"interactionRadiusMilli", 22, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n19->value, &(hxc_string){ (const uint8_t *)"presentation", 12, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_instance_call_argument_2_owner_n13 = hxc_l_tmp_array_create_result_n19;
    struct hxc_array_ref *hxc_l_tmp_instance_call_result_n21 = hxc_caxecraft_content_RuntimeSchemaReader_object(hxc_l_reader, hxc_l_tmp_array_get_result_n17, hxc_l_tmp_load_result_n18, hxc_l_tmp_instance_call_argument_2_owner_n13);
    hxc_l_gc_roots[10] = (const void *)hxc_l_tmp_instance_call_result_n21;
    struct hxc_array_ref *hxc_l_fields = hxc_l_tmp_instance_call_result_n21;
    hxc_l_gc_roots[11] = (const void *)hxc_l_fields;
    hxc_l_gc_roots[12] = (const void *)NULL;
    bool hxc_l_tmp_array_reference_equality_result_n14 = hxc_l_fields == NULL;
    if (hxc_l_tmp_array_reference_equality_result_n14)
    {
      hxc_l_gc_roots[14] = (const void *)NULL;
      if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n13) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_path) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n11) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n10) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return NULL;
    }
    hxc_l_gc_roots[15] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n25 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"id", 2, true, NULL });
    hxc_l_gc_roots[16] = (const void *)hxc_l_tmp_instance_call_result_n25;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_idNode = hxc_l_tmp_instance_call_result_n25;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_load_result_n26 = hxc_l_idNode;
    hxc_l_gc_roots[17] = (const void *)hxc_l_tmp_load_result_n26;
    hxc_string hxc_l_tmp_string_concat_result_n28 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".id", 3, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n28) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_static_call_argument_2_owner_n17 = hxc_l_tmp_string_concat_result_n28;
    hxc_string hxc_l_tmp_call_result_n30 = hxc_caxecraft_content_RuntimeContentPack_readContentId(hxc_l_reader, hxc_l_tmp_load_result_n26, hxc_l_tmp_static_call_argument_2_owner_n17);
    hxc_l_id = hxc_l_tmp_call_result_n30;
    hxc_l_gc_roots[18] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n32 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"behaviorProfile", 15, true, NULL });
    hxc_l_gc_roots[19] = (const void *)hxc_l_tmp_instance_call_result_n32;
    hxc_string hxc_l_tmp_string_concat_result_n34 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".behaviorProfile", 16, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n34) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_static_call_argument_2_owner_n19 = hxc_l_tmp_string_concat_result_n34;
    hxc_string hxc_l_tmp_static_call_argument_2_borrow_result_n35 = hxc_l_tmp_static_call_argument_2_owner_n19;
    struct hxc_array_ref *hxc_l_tmp_array_create_result_n36 = NULL;
    if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(hxc_string), _Alignof(hxc_string), NULL, hxc_array_87af1a2c_element_copy, hxc_array_87af1a2c_element_assign, hxc_array_87af1a2c_element_destroy }, &hxc_l_tmp_array_create_result_n36) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n36->value, &(hxc_string){ (const uint8_t *)"stationary-dialogue", 19, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_static_call_argument_3_owner_n20 = hxc_l_tmp_array_create_result_n36;
    hxc_string hxc_l_tmp_call_result_n38 = hxc_caxecraft_content_RuntimeContentPack_readClosed(hxc_l_reader, hxc_l_tmp_instance_call_result_n32, hxc_l_tmp_static_call_argument_2_borrow_result_n35, hxc_l_tmp_static_call_argument_3_owner_n20);
    hxc_l_behavior = hxc_l_tmp_call_result_n38;
    hxc_l_gc_roots[20] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n40 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"maxHealth", 9, true, NULL });
    hxc_l_gc_roots[21] = (const void *)hxc_l_tmp_instance_call_result_n40;
    hxc_string hxc_l_tmp_string_concat_result_n42 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".maxHealth", 10, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n42) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_instance_call_argument_1_owner_n22 = hxc_l_tmp_string_concat_result_n42;
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_instance_call_result_n44 = hxc_caxecraft_content_RuntimeSchemaReader_integer(hxc_l_reader, hxc_l_tmp_instance_call_result_n40, hxc_l_tmp_instance_call_argument_1_owner_n22, 1, 10000);
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_health = hxc_l_tmp_instance_call_result_n44;
    hxc_l_gc_roots[22] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n46 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"interactionRadiusMilli", 22, true, NULL });
    hxc_l_gc_roots[23] = (const void *)hxc_l_tmp_instance_call_result_n46;
    hxc_string hxc_l_tmp_string_concat_result_n48 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".interactionRadiusMilli", 23, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n48) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_instance_call_argument_1_owner_n24 = hxc_l_tmp_string_concat_result_n48;
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_instance_call_result_n50 = hxc_caxecraft_content_RuntimeSchemaReader_integer(hxc_l_reader, hxc_l_tmp_instance_call_result_n46, hxc_l_tmp_instance_call_argument_1_owner_n24, 250, 32000);
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_radius = hxc_l_tmp_instance_call_result_n50;
    hxc_l_gc_roots[24] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n52 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"presentation", 12, true, NULL });
    hxc_l_gc_roots[25] = (const void *)hxc_l_tmp_instance_call_result_n52;
    hxc_string hxc_l_tmp_string_concat_result_n54 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".presentation", 13, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n54) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_static_call_argument_2_owner_n26 = hxc_l_tmp_string_concat_result_n54;
    struct hxc_caxecraft_content_RuntimePresentation *hxc_l_tmp_call_result_n56 = hxc_caxecraft_content_RuntimeContentPack_readActorPresentation(hxc_l_reader, hxc_l_tmp_instance_call_result_n52, hxc_l_tmp_static_call_argument_2_owner_n26, hxc_l_assets);
    hxc_l_gc_roots[26] = (const void *)hxc_l_tmp_call_result_n56;
    struct hxc_caxecraft_content_RuntimePresentation *hxc_l_presentation = hxc_l_tmp_call_result_n56;
    struct hxc_optional_caxecraft_content_RuntimeSchemaDiagnostic hxc_l_tmp_class_field_load_result_n57 = (*hxc_l_reader).hxc_failure;
    bool hxc_l_tmp_short_circuit_result_n27 = hxc_l_tmp_class_field_load_result_n57.hxc_has_value;
    if (!hxc_l_tmp_class_field_load_result_n57.hxc_has_value)
    {
      bool hxc_l_tmp_string_null_equality_result_n28 = hxc_l_id.data == NULL;
      hxc_l_tmp_short_circuit_result_n27 = hxc_l_tmp_string_null_equality_result_n28;
    }
    bool hxc_l_tmp_short_circuit_load_result_n60 = hxc_l_tmp_short_circuit_result_n27;
    bool hxc_l_tmp_short_circuit_result_n29 = hxc_l_tmp_short_circuit_load_result_n60;
    if (!hxc_l_tmp_short_circuit_load_result_n60)
    {
      bool hxc_l_tmp_string_null_equality_result_n30 = hxc_l_behavior.data == NULL;
      hxc_l_tmp_short_circuit_result_n29 = hxc_l_tmp_string_null_equality_result_n30;
    }
    bool hxc_l_tmp_short_circuit_load_result_n63 = hxc_l_tmp_short_circuit_result_n29;
    bool hxc_l_tmp_short_circuit_result_n31 = hxc_l_tmp_short_circuit_load_result_n63;
    if (!hxc_l_tmp_short_circuit_load_result_n63)
    {
      hxc_l_tmp_short_circuit_result_n31 = !hxc_l_health.hxc_has_value;
    }
    bool hxc_l_tmp_short_circuit_load_result_n65 = hxc_l_tmp_short_circuit_result_n31;
    bool hxc_l_tmp_short_circuit_result_n32 = hxc_l_tmp_short_circuit_load_result_n65;
    if (!hxc_l_tmp_short_circuit_load_result_n65)
    {
      hxc_l_tmp_short_circuit_result_n32 = !hxc_l_radius.hxc_has_value;
    }
    bool hxc_l_tmp_short_circuit_load_result_n67 = hxc_l_tmp_short_circuit_result_n32;
    bool hxc_l_tmp_short_circuit_result_n33 = hxc_l_tmp_short_circuit_load_result_n67;
    if (!hxc_l_tmp_short_circuit_load_result_n67)
    {
      hxc_l_gc_roots[27] = (const void *)hxc_l_presentation;
      hxc_l_gc_roots[28] = (const void *)NULL;
      hxc_l_tmp_short_circuit_result_n33 = hxc_l_presentation == NULL;
    }
    if (hxc_l_tmp_short_circuit_result_n33)
    {
      hxc_l_gc_roots[29] = (const void *)NULL;
      if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n26) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n24) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n22) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_behavior) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_ref_release(hxc_l_tmp_static_call_argument_3_owner_n20) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n19) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_id) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n17) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n13) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_path) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n11) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n10) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return NULL;
    }
    struct hxc_array_ref *hxc_l_tmp_load_result_n70 = hxc_l_result;
    hxc_l_gc_roots[30] = (const void *)hxc_l_tmp_load_result_n70;
    hxc_string hxc_l_tmp_load_result_n71 = hxc_l_id;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_load_result_n72 = hxc_l_idNode;
    hxc_l_gc_roots[31] = (const void *)hxc_l_tmp_load_result_n72;
    if (hxc_l_tmp_load_result_n72 == NULL)
    {
      abort();
    }
    int32_t hxc_l_tmp_class_field_load_result_n73 = (*hxc_l_tmp_load_result_n72).hxc_line;
    hxc_l_gc_roots[32] = (const void *)hxc_l_idNode;
    int32_t hxc_l_tmp_class_field_load_result_n75 = (*hxc_l_idNode).hxc_column;
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_load_result_n76 = hxc_l_health;
    if (!hxc_l_tmp_load_result_n76.hxc_has_value)
    {
      abort();
    }
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_load_result_n78 = hxc_l_radius;
    if (!hxc_l_tmp_load_result_n78.hxc_has_value)
    {
      abort();
    }
    struct hxc_caxecraft_content_RuntimePresentation *hxc_l_tmp_load_result_n80 = hxc_l_presentation;
    hxc_l_gc_roots[33] = (const void *)hxc_l_tmp_load_result_n80;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeNpcDefinition *hxc_l_tmp_managed_class_result_n81 = NULL;
    if (hxc_gc_allocate(&hxc_program_gc, &hxc_caxecraft_content_RuntimeContentPack_RuntimeNpcDefinition_descriptor, (void **)&hxc_l_tmp_managed_class_result_n81) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[34] = (const void *)hxc_l_tmp_managed_class_result_n81;
    hxc_compiler_constructor_caxecraft_content_RuntimeContentPack_RuntimeNpcDefinition(hxc_l_tmp_managed_class_result_n81, hxc_l_tmp_load_result_n71, hxc_l_tmp_class_field_load_result_n73, hxc_l_tmp_class_field_load_result_n75, hxc_l_tmp_load_result_n76.hxc_value, hxc_l_tmp_load_result_n78.hxc_value, hxc_l_tmp_load_result_n80);
    hxc_l_gc_roots[35] = (const void *)hxc_l_tmp_managed_class_result_n81;
    int32_t hxc_l_tmp_array_push_result_n82;
    if (hxc_array_ref_push_copy(hxc_l_tmp_load_result_n70, &(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeNpcDefinition *){ hxc_l_tmp_managed_class_result_n81 }, &hxc_l_tmp_array_push_result_n82) != HXC_STATUS_OK)
    {
      abort();
    }
    (void)hxc_l_tmp_array_push_result_n82;
    if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n26) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n24) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n22) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_behavior) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_ref_release(hxc_l_tmp_static_call_argument_3_owner_n20) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n19) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_id) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n17) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n13) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_path) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n11) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n10) != HXC_STATUS_OK)
    {
      abort();
    }
  }
  hxc_l_gc_roots[13] = (const void *)hxc_l_result;
  bool hxc_l_tmp_call_result_n84 = hxc_caxecraft_content_RuntimeContentPack_validateNpcOrder(hxc_l_reader, (hxc_string){ (const uint8_t *)"npcs", 4, true, NULL }, hxc_l_result);
  if (!hxc_l_tmp_call_result_n84)
  {
    hxc_l_gc_roots[37] = (const void *)NULL;
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return NULL;
  }
  hxc_l_gc_roots[36] = (const void *)hxc_l_result;
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return hxc_l_result;
}

struct hxc_caxecraft_content_RuntimePresentation *hxc_caxecraft_content_RuntimeContentPack_readPresentation(struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_reader, struct hxc_caxecraft_content_ContentJsonNode *hxc_l_node, hxc_string hxc_l_path, struct hxc_caxecraft_content_RuntimeAssetInventory *hxc_l_assets)
{
  const void *volatile hxc_l_gc_roots[85] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_node;
  hxc_l_gc_roots[1] = (const void *)hxc_l_assets;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 85, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  struct hxc_array_ref *hxc_l_expected = { 0 };
  hxc_string hxc_l_asset = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n17 = { 0 };
  hxc_string hxc_l_cell = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n19 = { 0 };
  hxc_string hxc_l_tmp_enum_payload_1_owner_n23 = { 0 };
  struct hxc_caxecraft_content_RuntimeSchemaErrorKind hxc_l_tmp_instance_call_argument_1_owner_n24 = { 0 };
  hxc_string hxc_l_tmp_enum_payload_1_owner_n26 = { 0 };
  hxc_string hxc_l_tmp_enum_payload_2_owner_n27 = { 0 };
  struct hxc_caxecraft_content_RuntimeSchemaErrorKind hxc_l_tmp_instance_call_argument_1_owner_n28 = { 0 };
  struct hxc_caxecraft_content_RuntimeModelPresentation hxc_l_model = { 0 };
  hxc_string hxc_l_modelPathPrefix = { 0 };
  struct hxc_caxecraft_content_ContentJsonValue hxc_l_g_h6aa19d61b4ba = { 0 };
  struct hxc_array_ref *hxc_l_modelFieldNames = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n44 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n46 = { 0 };
  struct hxc_array_ref *hxc_l_framePaths = { 0 };
  struct hxc_array_ref *hxc_l_frameDurations = { 0 };
  hxc_string hxc_l_framePathPrefix = { 0 };
  hxc_string hxc_l_tmp_string_concat_left_owner_n54 = { 0 };
  hxc_string hxc_l_tmp_string_concat_right_owner_n55 = { 0 };
  hxc_string hxc_l_tmp_string_concat_left_owner_n56 = { 0 };
  struct hxc_array_ref *hxc_l_tmp_instance_call_argument_2_owner_n58 = { 0 };
  hxc_string hxc_l_framePath = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n62 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n64 = { 0 };
  struct hxc_caxecraft_content_RuntimeSchemaErrorKind hxc_l_tmp_instance_call_argument_1_owner_n67 = { 0 };
  hxc_string hxc_l_modelPath = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n70 = { 0 };
  struct hxc_caxecraft_content_RuntimeSchemaErrorKind hxc_l_tmp_instance_call_argument_1_owner_n72 = { 0 };
  bool hxc_l_hasModel = { 0 };
  if (hxc_l_node == NULL)
  {
    abort();
  }
  struct hxc_caxecraft_content_ContentJsonValue hxc_l_tmp_class_field_load_result_n0 = (*hxc_l_node).hxc_value;
  hxc_l_gc_roots[2] = hxc_l_tmp_class_field_load_result_n0.hxc_tag == hxc_caxecraft_content_ContentJsonValue_JsonArray ? (const void *)hxc_l_tmp_class_field_load_result_n0.hxc_payload.hxc_JsonArray.hxc_values : NULL;
  hxc_l_gc_roots[3] = hxc_l_tmp_class_field_load_result_n0.hxc_tag == hxc_caxecraft_content_ContentJsonValue_JsonObject ? (const void *)hxc_l_tmp_class_field_load_result_n0.hxc_payload.hxc_JsonObject.hxc_fields : NULL;
  struct hxc_caxecraft_content_ContentJsonValue hxc_l_g_hafb0fe1333b3 = hxc_l_tmp_class_field_load_result_n0;
  if (hxc_enum_3a7ff4b0_retain(&hxc_l_g_hafb0fe1333b3) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_gc_roots[4] = hxc_l_g_hafb0fe1333b3.hxc_tag == hxc_caxecraft_content_ContentJsonValue_JsonArray ? (const void *)hxc_l_g_hafb0fe1333b3.hxc_payload.hxc_JsonArray.hxc_values : NULL;
  hxc_l_gc_roots[5] = hxc_l_g_hafb0fe1333b3.hxc_tag == hxc_caxecraft_content_ContentJsonValue_JsonObject ? (const void *)hxc_l_g_hafb0fe1333b3.hxc_payload.hxc_JsonObject.hxc_fields : NULL;
  if (hxc_l_g_hafb0fe1333b3.hxc_tag == hxc_caxecraft_content_ContentJsonValue_JsonObject)
  {
    hxc_l_gc_roots[6] = hxc_l_g_hafb0fe1333b3.hxc_tag == hxc_caxecraft_content_ContentJsonValue_JsonArray ? (const void *)hxc_l_g_hafb0fe1333b3.hxc_payload.hxc_JsonArray.hxc_values : NULL;
    hxc_l_gc_roots[7] = hxc_l_g_hafb0fe1333b3.hxc_tag == hxc_caxecraft_content_ContentJsonValue_JsonObject ? (const void *)hxc_l_g_hafb0fe1333b3.hxc_payload.hxc_JsonObject.hxc_fields : NULL;
    if (hxc_l_g_hafb0fe1333b3.hxc_tag != hxc_caxecraft_content_ContentJsonValue_JsonObject)
    {
      abort();
    }
    struct hxc_array_ref *hxc_l_tmp_enum_payload_project_n3 = hxc_l_g_hafb0fe1333b3.hxc_payload.hxc_JsonObject.hxc_fields;
    hxc_l_gc_roots[8] = (const void *)hxc_l_tmp_enum_payload_project_n3;
    struct hxc_array_ref *hxc_l_values_ha4f9044d6ebe = hxc_l_tmp_enum_payload_project_n3;
    bool hxc_l_found_h60ad3a59f7d5 = false;
    int32_t hxc_l_g_hefd28b26461b = 0;
    while (1)
    {
      int32_t hxc_l_tmp_load_result_n4 = hxc_l_g_hefd28b26461b;
      hxc_l_gc_roots[9] = (const void *)hxc_l_values_ha4f9044d6ebe;
      int32_t hxc_l_tmp_array_length_result_n6;
      if (hxc_array_ref_length(hxc_l_values_ha4f9044d6ebe, &hxc_l_tmp_array_length_result_n6) != HXC_STATUS_OK)
      {
        abort();
      }
      if (!(hxc_l_tmp_load_result_n4 < hxc_l_tmp_array_length_result_n6))
      {
        break;
      }
      struct hxc_array_ref *hxc_l_tmp_load_result_n7 = hxc_l_values_ha4f9044d6ebe;
      hxc_l_gc_roots[10] = (const void *)hxc_l_tmp_load_result_n7;
      struct hxc_caxecraft_content_ContentJsonField *hxc_l_tmp_array_get_result_n9;
      if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n7, (size_t)hxc_l_g_hefd28b26461b, &hxc_l_tmp_array_get_result_n9) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_l_gc_roots[11] = (const void *)hxc_l_tmp_array_get_result_n9;
      struct hxc_caxecraft_content_ContentJsonField *hxc_l_field_h9fe4a4bbbbdd = hxc_l_tmp_array_get_result_n9;
      hxc_l_g_hefd28b26461b = hxc_i32_add_wrapping(hxc_l_g_hefd28b26461b, 1);
      struct hxc_caxecraft_content_ContentJsonField *hxc_l_tmp_load_result_n11 = hxc_l_field_h9fe4a4bbbbdd;
      hxc_l_gc_roots[12] = (const void *)hxc_l_tmp_load_result_n11;
      if (hxc_l_tmp_load_result_n11 == NULL)
      {
        abort();
      }
      hxc_string hxc_l_tmp_class_field_load_result_n12 = (*hxc_l_tmp_load_result_n11).hxc_name;
      bool hxc_l_tmp_string_equality_result_n10 = hxc_l_tmp_class_field_load_result_n12.data != NULL && (hxc_l_tmp_class_field_load_result_n12.byte_length == (hxc_string){ (const uint8_t *)"model", 5, true, NULL }.byte_length && (hxc_l_tmp_class_field_load_result_n12.byte_length == 0 || memcmp(hxc_l_tmp_class_field_load_result_n12.data, (hxc_string){ (const uint8_t *)"model", 5, true, NULL }.data, hxc_l_tmp_class_field_load_result_n12.byte_length) == 0));
      if (hxc_l_tmp_string_equality_result_n10)
      {
        hxc_l_found_h60ad3a59f7d5 = true;
      }
    }
    hxc_l_hasModel = hxc_l_found_h60ad3a59f7d5;
  }
  else
  {
    hxc_l_hasModel = false;
  }
  struct hxc_array_ref *hxc_l_tmp_array_create_result_n16 = NULL;
  if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(hxc_string), _Alignof(hxc_string), NULL, hxc_array_87af1a2c_element_copy, hxc_array_87af1a2c_element_assign, hxc_array_87af1a2c_element_destroy }, &hxc_l_tmp_array_create_result_n16) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n16->value, &(hxc_string){ (const uint8_t *)"asset", 5, true, NULL }) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n16->value, &(hxc_string){ (const uint8_t *)"cell", 4, true, NULL }) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_expected = hxc_l_tmp_array_create_result_n16;
  if (hxc_l_hasModel)
  {
    int32_t hxc_l_tmp_array_push_result_n19;
    if (hxc_array_ref_push_copy(hxc_l_expected, &(hxc_string){ (const uint8_t *)"model", 5, true, NULL }, &hxc_l_tmp_array_push_result_n19) != HXC_STATUS_OK)
    {
      abort();
    }
    (void)hxc_l_tmp_array_push_result_n19;
  }
  if (hxc_l_reader == NULL)
  {
    abort();
  }
  struct hxc_array_ref *hxc_l_tmp_instance_call_result_n21 = hxc_caxecraft_content_RuntimeSchemaReader_object(hxc_l_reader, hxc_l_node, hxc_l_path, hxc_l_expected);
  hxc_l_gc_roots[13] = (const void *)hxc_l_tmp_instance_call_result_n21;
  struct hxc_array_ref *hxc_l_fields = hxc_l_tmp_instance_call_result_n21;
  hxc_l_gc_roots[14] = (const void *)hxc_l_fields;
  hxc_l_gc_roots[15] = (const void *)NULL;
  bool hxc_l_tmp_array_reference_equality_result_n13 = hxc_l_fields == NULL;
  if (hxc_l_tmp_array_reference_equality_result_n13)
  {
    hxc_l_gc_roots[16] = (const void *)NULL;
    if (hxc_array_ref_release(hxc_l_expected) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_enum_3a7ff4b0_destroy(&hxc_l_g_hafb0fe1333b3);
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return NULL;
  }
  hxc_l_gc_roots[17] = (const void *)hxc_l_fields;
  struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n25 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"asset", 5, true, NULL });
  hxc_l_gc_roots[18] = (const void *)hxc_l_tmp_instance_call_result_n25;
  struct hxc_caxecraft_content_ContentJsonNode *hxc_l_assetNode = hxc_l_tmp_instance_call_result_n25;
  hxc_l_gc_roots[19] = (const void *)hxc_l_fields;
  struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n27 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"cell", 4, true, NULL });
  hxc_l_gc_roots[20] = (const void *)hxc_l_tmp_instance_call_result_n27;
  struct hxc_caxecraft_content_ContentJsonNode *hxc_l_cellNode = hxc_l_tmp_instance_call_result_n27;
  struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_load_result_n28 = hxc_l_assetNode;
  hxc_l_gc_roots[21] = (const void *)hxc_l_tmp_load_result_n28;
  hxc_string hxc_l_tmp_string_concat_result_n29 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
  if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".asset", 6, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n29) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_tmp_instance_call_argument_1_owner_n17 = hxc_l_tmp_string_concat_result_n29;
  hxc_string hxc_l_tmp_instance_call_result_n31 = hxc_caxecraft_content_RuntimeSchemaReader_string(hxc_l_reader, hxc_l_tmp_load_result_n28, hxc_l_tmp_instance_call_argument_1_owner_n17, 128);
  hxc_l_asset = hxc_l_tmp_instance_call_result_n31;
  struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_load_result_n32 = hxc_l_cellNode;
  hxc_l_gc_roots[22] = (const void *)hxc_l_tmp_load_result_n32;
  hxc_string hxc_l_tmp_string_concat_result_n33 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
  if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".cell", 5, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n33) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_tmp_instance_call_argument_1_owner_n19 = hxc_l_tmp_string_concat_result_n33;
  hxc_string hxc_l_tmp_instance_call_result_n35 = hxc_caxecraft_content_RuntimeSchemaReader_string(hxc_l_reader, hxc_l_tmp_load_result_n32, hxc_l_tmp_instance_call_argument_1_owner_n19, 128);
  hxc_l_cell = hxc_l_tmp_instance_call_result_n35;
  bool hxc_l_tmp_string_null_equality_result_n20 = hxc_l_asset.data == NULL;
  bool hxc_l_tmp_string_null_equality_result_result_n37 = hxc_l_tmp_string_null_equality_result_n20;
  bool hxc_l_tmp_short_circuit_result_n21 = hxc_l_tmp_string_null_equality_result_result_n37;
  if (!hxc_l_tmp_string_null_equality_result_result_n37)
  {
    bool hxc_l_tmp_string_null_equality_result_n22 = hxc_l_cell.data == NULL;
    hxc_l_tmp_short_circuit_result_n21 = hxc_l_tmp_string_null_equality_result_n22;
  }
  if (hxc_l_tmp_short_circuit_result_n21)
  {
    hxc_l_gc_roots[23] = (const void *)NULL;
    if (hxc_string_release(&hxc_l_cell) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n19) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_asset) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n17) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_ref_release(hxc_l_expected) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_enum_3a7ff4b0_destroy(&hxc_l_g_hafb0fe1333b3);
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return NULL;
  }
  if (hxc_l_assets == NULL)
  {
    abort();
  }
  bool hxc_l_tmp_instance_call_result_n42 = hxc_caxecraft_content_RuntimeAssetInventory_hasAsset(hxc_l_assets, hxc_l_asset);
  if (!hxc_l_tmp_instance_call_result_n42)
  {
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_load_result_n43 = hxc_l_assetNode;
    hxc_l_gc_roots[24] = (const void *)hxc_l_tmp_load_result_n43;
    hxc_string hxc_l_tmp_string_concat_result_n44 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".asset", 6, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n44) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_enum_payload_1_owner_n23 = hxc_l_asset;
    if (hxc_string_retain(hxc_l_tmp_enum_payload_1_owner_n23) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_instance_call_argument_1_owner_n24 = (struct hxc_caxecraft_content_RuntimeSchemaErrorKind){ .hxc_tag = hxc_caxecraft_content_RuntimeSchemaErrorKind_SchemaUnknownAsset, .hxc_payload.hxc_SchemaUnknownAsset.hxc_path = hxc_l_tmp_string_concat_result_n44, .hxc_payload.hxc_SchemaUnknownAsset.hxc_id = hxc_l_tmp_enum_payload_1_owner_n23 };
    hxc_caxecraft_content_RuntimeSchemaReader_reject(hxc_l_reader, hxc_l_tmp_load_result_n43, hxc_l_tmp_instance_call_argument_1_owner_n24);
    hxc_l_gc_roots[25] = (const void *)NULL;
    hxc_enum_7ebbe54d_destroy(&hxc_l_tmp_instance_call_argument_1_owner_n24);
    if (hxc_string_release(&hxc_l_cell) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n19) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_asset) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n17) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_ref_release(hxc_l_expected) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_enum_3a7ff4b0_destroy(&hxc_l_g_hafb0fe1333b3);
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return NULL;
  }
  hxc_string hxc_l_tmp_load_result_n49 = hxc_l_asset;
  int32_t hxc_l_tmp_instance_call_result_n51 = hxc_caxecraft_content_RuntimeAssetInventory_cellIndex(hxc_l_assets, hxc_l_tmp_load_result_n49, hxc_l_cell);
  int32_t hxc_l_index_hb9e10bda96bb = hxc_l_tmp_instance_call_result_n51;
  if (hxc_l_index_hb9e10bda96bb < 0)
  {
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_load_result_n53 = hxc_l_cellNode;
    hxc_l_gc_roots[26] = (const void *)hxc_l_tmp_load_result_n53;
    hxc_string hxc_l_tmp_string_concat_result_n54 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".cell", 5, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n54) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_enum_payload_1_owner_n26 = hxc_l_asset;
    if (hxc_string_retain(hxc_l_tmp_enum_payload_1_owner_n26) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_string hxc_l_tmp_enum_payload_1_owned_load_result_n56 = hxc_l_tmp_enum_payload_1_owner_n26;
    hxc_l_tmp_enum_payload_2_owner_n27 = hxc_l_cell;
    if (hxc_string_retain(hxc_l_tmp_enum_payload_2_owner_n27) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_instance_call_argument_1_owner_n28 = (struct hxc_caxecraft_content_RuntimeSchemaErrorKind){ .hxc_tag = hxc_caxecraft_content_RuntimeSchemaErrorKind_SchemaUnknownAssetCell, .hxc_payload.hxc_SchemaUnknownAssetCell.hxc_path = hxc_l_tmp_string_concat_result_n54, .hxc_payload.hxc_SchemaUnknownAssetCell.hxc_asset = hxc_l_tmp_enum_payload_1_owned_load_result_n56, .hxc_payload.hxc_SchemaUnknownAssetCell.hxc_cell = hxc_l_tmp_enum_payload_2_owner_n27 };
    hxc_caxecraft_content_RuntimeSchemaReader_reject(hxc_l_reader, hxc_l_tmp_load_result_n53, hxc_l_tmp_instance_call_argument_1_owner_n28);
    hxc_l_gc_roots[27] = (const void *)NULL;
    hxc_enum_7ebbe54d_destroy(&hxc_l_tmp_instance_call_argument_1_owner_n28);
    if (hxc_string_release(&hxc_l_cell) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n19) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_asset) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n17) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_ref_release(hxc_l_expected) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_enum_3a7ff4b0_destroy(&hxc_l_g_hafb0fe1333b3);
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return NULL;
  }
  hxc_l_gc_roots[28] = (struct hxc_caxecraft_content_RuntimeModelPresentation){ .hxc_tag = hxc_caxecraft_content_RuntimeModelPresentation_NoRuntimeModel }.hxc_tag == hxc_caxecraft_content_RuntimeModelPresentation_RuntimeVoxelAnimation ? (const void *)(struct hxc_caxecraft_content_RuntimeModelPresentation){ .hxc_tag = hxc_caxecraft_content_RuntimeModelPresentation_NoRuntimeModel }.hxc_payload.hxc_RuntimeVoxelAnimation.hxc_clip : NULL;
  hxc_l_model = (struct hxc_caxecraft_content_RuntimeModelPresentation){ .hxc_tag = hxc_caxecraft_content_RuntimeModelPresentation_NoRuntimeModel };
  if (hxc_l_hasModel)
  {
    hxc_l_gc_roots[29] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n64 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"model", 5, true, NULL });
    hxc_l_gc_roots[30] = (const void *)hxc_l_tmp_instance_call_result_n64;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_modelNode = hxc_l_tmp_instance_call_result_n64;
    hxc_string hxc_l_tmp_string_concat_result_n65 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".model", 6, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n65) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_modelPathPrefix = hxc_l_tmp_string_concat_result_n65;
    bool hxc_l_hasFrames = { 0 };
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_load_result_n66 = hxc_l_modelNode;
    hxc_l_gc_roots[31] = (const void *)hxc_l_tmp_load_result_n66;
    if (hxc_l_tmp_load_result_n66 == NULL)
    {
      abort();
    }
    struct hxc_caxecraft_content_ContentJsonValue hxc_l_tmp_class_field_load_result_n67 = (*hxc_l_tmp_load_result_n66).hxc_value;
    hxc_l_gc_roots[32] = hxc_l_tmp_class_field_load_result_n67.hxc_tag == hxc_caxecraft_content_ContentJsonValue_JsonArray ? (const void *)hxc_l_tmp_class_field_load_result_n67.hxc_payload.hxc_JsonArray.hxc_values : NULL;
    hxc_l_gc_roots[33] = hxc_l_tmp_class_field_load_result_n67.hxc_tag == hxc_caxecraft_content_ContentJsonValue_JsonObject ? (const void *)hxc_l_tmp_class_field_load_result_n67.hxc_payload.hxc_JsonObject.hxc_fields : NULL;
    hxc_l_g_h6aa19d61b4ba = hxc_l_tmp_class_field_load_result_n67;
    if (hxc_enum_3a7ff4b0_retain(&hxc_l_g_h6aa19d61b4ba) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[34] = hxc_l_g_h6aa19d61b4ba.hxc_tag == hxc_caxecraft_content_ContentJsonValue_JsonArray ? (const void *)hxc_l_g_h6aa19d61b4ba.hxc_payload.hxc_JsonArray.hxc_values : NULL;
    hxc_l_gc_roots[35] = hxc_l_g_h6aa19d61b4ba.hxc_tag == hxc_caxecraft_content_ContentJsonValue_JsonObject ? (const void *)hxc_l_g_h6aa19d61b4ba.hxc_payload.hxc_JsonObject.hxc_fields : NULL;
    if (hxc_l_g_h6aa19d61b4ba.hxc_tag == hxc_caxecraft_content_ContentJsonValue_JsonObject)
    {
      hxc_l_gc_roots[39] = hxc_l_g_h6aa19d61b4ba.hxc_tag == hxc_caxecraft_content_ContentJsonValue_JsonArray ? (const void *)hxc_l_g_h6aa19d61b4ba.hxc_payload.hxc_JsonArray.hxc_values : NULL;
      hxc_l_gc_roots[40] = hxc_l_g_h6aa19d61b4ba.hxc_tag == hxc_caxecraft_content_ContentJsonValue_JsonObject ? (const void *)hxc_l_g_h6aa19d61b4ba.hxc_payload.hxc_JsonObject.hxc_fields : NULL;
      if (hxc_l_g_h6aa19d61b4ba.hxc_tag != hxc_caxecraft_content_ContentJsonValue_JsonObject)
      {
        abort();
      }
      struct hxc_array_ref *hxc_l_tmp_enum_payload_project_n70 = hxc_l_g_h6aa19d61b4ba.hxc_payload.hxc_JsonObject.hxc_fields;
      hxc_l_gc_roots[41] = (const void *)hxc_l_tmp_enum_payload_project_n70;
      struct hxc_array_ref *hxc_l_values_h89d377a35acd = hxc_l_tmp_enum_payload_project_n70;
      bool hxc_l_found_had83340207c8 = false;
      int32_t hxc_l_g_h122837907dfa = 0;
      while (1)
      {
        int32_t hxc_l_tmp_load_result_n71 = hxc_l_g_h122837907dfa;
        hxc_l_gc_roots[42] = (const void *)hxc_l_values_h89d377a35acd;
        int32_t hxc_l_tmp_array_length_result_n73;
        if (hxc_array_ref_length(hxc_l_values_h89d377a35acd, &hxc_l_tmp_array_length_result_n73) != HXC_STATUS_OK)
        {
          abort();
        }
        if (!(hxc_l_tmp_load_result_n71 < hxc_l_tmp_array_length_result_n73))
        {
          break;
        }
        struct hxc_array_ref *hxc_l_tmp_load_result_n74 = hxc_l_values_h89d377a35acd;
        hxc_l_gc_roots[43] = (const void *)hxc_l_tmp_load_result_n74;
        struct hxc_caxecraft_content_ContentJsonField *hxc_l_tmp_array_get_result_n76;
        if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n74, (size_t)hxc_l_g_h122837907dfa, &hxc_l_tmp_array_get_result_n76) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_gc_roots[44] = (const void *)hxc_l_tmp_array_get_result_n76;
        struct hxc_caxecraft_content_ContentJsonField *hxc_l_field_hbb61b4c3c105 = hxc_l_tmp_array_get_result_n76;
        hxc_l_g_h122837907dfa = hxc_i32_add_wrapping(hxc_l_g_h122837907dfa, 1);
        struct hxc_caxecraft_content_ContentJsonField *hxc_l_tmp_load_result_n78 = hxc_l_field_hbb61b4c3c105;
        hxc_l_gc_roots[45] = (const void *)hxc_l_tmp_load_result_n78;
        if (hxc_l_tmp_load_result_n78 == NULL)
        {
          abort();
        }
        hxc_string hxc_l_tmp_class_field_load_result_n79 = (*hxc_l_tmp_load_result_n78).hxc_name;
        bool hxc_l_tmp_string_equality_result_n38 = hxc_l_tmp_class_field_load_result_n79.data != NULL && (hxc_l_tmp_class_field_load_result_n79.byte_length == (hxc_string){ (const uint8_t *)"frames", 6, true, NULL }.byte_length && (hxc_l_tmp_class_field_load_result_n79.byte_length == 0 || memcmp(hxc_l_tmp_class_field_load_result_n79.data, (hxc_string){ (const uint8_t *)"frames", 6, true, NULL }.data, hxc_l_tmp_class_field_load_result_n79.byte_length) == 0));
        if (hxc_l_tmp_string_equality_result_n38)
        {
          hxc_l_found_had83340207c8 = true;
        }
      }
      hxc_l_hasFrames = hxc_l_found_had83340207c8;
    }
    else
    {
      hxc_l_hasFrames = false;
    }
    bool hxc_l_tmp_load_result_n83 = hxc_l_hasFrames;
    struct hxc_array_ref *hxc_l_tmp_conditional_managed_result_n40 = { 0 };
    if (hxc_l_tmp_load_result_n83)
    {
      struct hxc_array_ref *hxc_l_tmp_array_create_result_n84 = NULL;
      if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(hxc_string), _Alignof(hxc_string), NULL, hxc_array_87af1a2c_element_copy, hxc_array_87af1a2c_element_assign, hxc_array_87af1a2c_element_destroy }, &hxc_l_tmp_array_create_result_n84) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n84->value, &(hxc_string){ (const uint8_t *)"frames", 6, true, NULL }) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n84->value, &(hxc_string){ (const uint8_t *)"cellsPerAxis", 12, true, NULL }) != HXC_STATUS_OK)
      {
        abort();
      }
      (void)hxc_l_tmp_array_create_result_n84;
      hxc_l_tmp_conditional_managed_result_n40 = hxc_l_tmp_array_create_result_n84;
    }
    else
    {
      struct hxc_array_ref *hxc_l_tmp_array_create_result_n85 = NULL;
      if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(hxc_string), _Alignof(hxc_string), NULL, hxc_array_87af1a2c_element_copy, hxc_array_87af1a2c_element_assign, hxc_array_87af1a2c_element_destroy }, &hxc_l_tmp_array_create_result_n85) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n85->value, &(hxc_string){ (const uint8_t *)"path", 4, true, NULL }) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n85->value, &(hxc_string){ (const uint8_t *)"cellsPerAxis", 12, true, NULL }) != HXC_STATUS_OK)
      {
        abort();
      }
      (void)hxc_l_tmp_array_create_result_n85;
      hxc_l_tmp_conditional_managed_result_n40 = hxc_l_tmp_array_create_result_n85;
    }
    struct hxc_array_ref *hxc_l_tmp_conditional_managed_move_result_n86 = hxc_l_tmp_conditional_managed_result_n40;
    hxc_l_modelFieldNames = hxc_l_tmp_conditional_managed_move_result_n86;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_load_result_n87 = hxc_l_modelNode;
    hxc_l_gc_roots[46] = (const void *)hxc_l_tmp_load_result_n87;
    hxc_string hxc_l_tmp_load_result_n88 = hxc_l_modelPathPrefix;
    struct hxc_array_ref *hxc_l_tmp_instance_call_result_n90 = hxc_caxecraft_content_RuntimeSchemaReader_object(hxc_l_reader, hxc_l_tmp_load_result_n87, hxc_l_tmp_load_result_n88, hxc_l_modelFieldNames);
    hxc_l_gc_roots[47] = (const void *)hxc_l_tmp_instance_call_result_n90;
    struct hxc_array_ref *hxc_l_modelFields = hxc_l_tmp_instance_call_result_n90;
    hxc_l_gc_roots[48] = (const void *)hxc_l_modelFields;
    hxc_l_gc_roots[49] = (const void *)NULL;
    bool hxc_l_tmp_array_reference_equality_result_n42 = hxc_l_modelFields == NULL;
    if (hxc_l_tmp_array_reference_equality_result_n42)
    {
      hxc_l_gc_roots[50] = (const void *)NULL;
      if (hxc_array_ref_release(hxc_l_modelFieldNames) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_enum_3a7ff4b0_destroy(&hxc_l_g_h6aa19d61b4ba);
      if (hxc_string_release(&hxc_l_modelPathPrefix) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_enum_ae8fe099_destroy(&hxc_l_model);
      if (hxc_string_release(&hxc_l_cell) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n19) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_asset) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n17) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_ref_release(hxc_l_expected) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_enum_3a7ff4b0_destroy(&hxc_l_g_hafb0fe1333b3);
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return NULL;
    }
    else
    {
      hxc_l_gc_roots[51] = (const void *)hxc_l_modelFields;
      struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n94 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_modelFields, (hxc_string){ (const uint8_t *)"cellsPerAxis", 12, true, NULL });
      hxc_l_gc_roots[52] = (const void *)hxc_l_tmp_instance_call_result_n94;
      hxc_string hxc_l_tmp_string_concat_result_n96 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
      if (hxc_string_concat_ref(hxc_l_modelPathPrefix, (hxc_string){ (const uint8_t *)".cellsPerAxis", 13, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n96) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_l_tmp_instance_call_argument_1_owner_n44 = hxc_l_tmp_string_concat_result_n96;
      struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_instance_call_result_n98 = hxc_caxecraft_content_RuntimeSchemaReader_integer(hxc_l_reader, hxc_l_tmp_instance_call_result_n94, hxc_l_tmp_instance_call_argument_1_owner_n44, 1, 128);
      struct hxc_optional_value_h76f8e80e9d2b hxc_l_cellsPerAxis = hxc_l_tmp_instance_call_result_n98;
      if (!hxc_l_cellsPerAxis.hxc_has_value)
      {
        hxc_l_gc_roots[53] = (const void *)NULL;
        if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n44) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_array_ref_release(hxc_l_modelFieldNames) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_enum_3a7ff4b0_destroy(&hxc_l_g_h6aa19d61b4ba);
        if (hxc_string_release(&hxc_l_modelPathPrefix) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_enum_ae8fe099_destroy(&hxc_l_model);
        if (hxc_string_release(&hxc_l_cell) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n19) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_asset) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n17) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_array_ref_release(hxc_l_expected) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_enum_3a7ff4b0_destroy(&hxc_l_g_hafb0fe1333b3);
        if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
        {
          abort();
        }
        return NULL;
      }
      else
      {
        if (hxc_l_hasFrames)
        {
          hxc_l_gc_roots[54] = (const void *)hxc_l_modelFields;
          struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n102 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_modelFields, (hxc_string){ (const uint8_t *)"frames", 6, true, NULL });
          hxc_l_gc_roots[55] = (const void *)hxc_l_tmp_instance_call_result_n102;
          hxc_string hxc_l_tmp_string_concat_result_n104 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
          if (hxc_string_concat_ref(hxc_l_modelPathPrefix, (hxc_string){ (const uint8_t *)".frames", 7, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n104) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_l_tmp_instance_call_argument_1_owner_n46 = hxc_l_tmp_string_concat_result_n104;
          struct hxc_array_ref *hxc_l_tmp_instance_call_result_n106 = hxc_caxecraft_content_RuntimeSchemaReader_array(hxc_l_reader, hxc_l_tmp_instance_call_result_n102, hxc_l_tmp_instance_call_argument_1_owner_n46, 2, 16);
          hxc_l_gc_roots[56] = (const void *)hxc_l_tmp_instance_call_result_n106;
          struct hxc_array_ref *hxc_l_frameNodes = hxc_l_tmp_instance_call_result_n106;
          hxc_l_gc_roots[57] = (const void *)hxc_l_frameNodes;
          hxc_l_gc_roots[58] = (const void *)NULL;
          bool hxc_l_tmp_array_reference_equality_result_n47 = hxc_l_frameNodes == NULL;
          if (hxc_l_tmp_array_reference_equality_result_n47)
          {
            hxc_l_gc_roots[62] = (const void *)NULL;
            if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n46) != HXC_STATUS_OK)
            {
              abort();
            }
            if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n44) != HXC_STATUS_OK)
            {
              abort();
            }
            if (hxc_array_ref_release(hxc_l_modelFieldNames) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_enum_3a7ff4b0_destroy(&hxc_l_g_h6aa19d61b4ba);
            if (hxc_string_release(&hxc_l_modelPathPrefix) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_enum_ae8fe099_destroy(&hxc_l_model);
            if (hxc_string_release(&hxc_l_cell) != HXC_STATUS_OK)
            {
              abort();
            }
            if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n19) != HXC_STATUS_OK)
            {
              abort();
            }
            if (hxc_string_release(&hxc_l_asset) != HXC_STATUS_OK)
            {
              abort();
            }
            if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n17) != HXC_STATUS_OK)
            {
              abort();
            }
            if (hxc_array_ref_release(hxc_l_expected) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_enum_3a7ff4b0_destroy(&hxc_l_g_hafb0fe1333b3);
            if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
            {
              abort();
            }
            return NULL;
          }
          else
          {
            struct hxc_array_ref *hxc_l_tmp_array_create_result_n109 = NULL;
            if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(hxc_string), _Alignof(hxc_string), NULL, hxc_array_87af1a2c_element_copy, hxc_array_87af1a2c_element_assign, hxc_array_87af1a2c_element_destroy }, &hxc_l_tmp_array_create_result_n109) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_framePaths = hxc_l_tmp_array_create_result_n109;
            struct hxc_array_ref *hxc_l_tmp_array_create_result_n110 = NULL;
            if (hxc_array_ref_create_trivial(hxc_default_allocator(), sizeof(int32_t), _Alignof(int32_t), &hxc_l_tmp_array_create_result_n110) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_frameDurations = hxc_l_tmp_array_create_result_n110;
            int32_t hxc_l_g_hc708f03acf43 = 0;
            hxc_l_gc_roots[63] = (const void *)hxc_l_frameNodes;
            int32_t hxc_l_tmp_array_length_result_n112;
            if (hxc_array_ref_length(hxc_l_frameNodes, &hxc_l_tmp_array_length_result_n112) != HXC_STATUS_OK)
            {
              abort();
            }
            int32_t hxc_l_g1 = hxc_l_tmp_array_length_result_n112;
            while (1)
            {
              int32_t hxc_l_tmp_load_result_n113 = hxc_l_g_hc708f03acf43;
              if (!(hxc_l_tmp_load_result_n113 < hxc_l_g1))
              {
                break;
              }
              int32_t hxc_l_tmp_increment_load_result_n115 = hxc_l_g_hc708f03acf43;
              hxc_l_g_hc708f03acf43 = hxc_i32_add_wrapping(hxc_l_tmp_increment_load_result_n115, 1);
              int32_t hxc_l_index_h6cfef350b800 = hxc_l_tmp_increment_load_result_n115;
              hxc_string hxc_l_tmp_string_concat_result_n117 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
              if (hxc_string_concat_ref(hxc_l_modelPathPrefix, (hxc_string){ (const uint8_t *)".frames[", 8, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n117) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_l_tmp_string_concat_left_owner_n54 = hxc_l_tmp_string_concat_result_n117;
              hxc_string hxc_l_tmp_string_concat_left_borrow_result_n118 = hxc_l_tmp_string_concat_left_owner_n54;
              hxc_string hxc_l_tmp_std_string_int_result_n120 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
              if (hxc_string_from_int32(hxc_l_index_h6cfef350b800, hxc_default_allocator(), &hxc_l_tmp_std_string_int_result_n120) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_l_tmp_string_concat_right_owner_n55 = hxc_l_tmp_std_string_int_result_n120;
              hxc_string hxc_l_tmp_string_concat_result_n122 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
              if (hxc_string_concat_ref(hxc_l_tmp_string_concat_left_borrow_result_n118, hxc_l_tmp_string_concat_right_owner_n55, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n122) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_l_tmp_string_concat_left_owner_n56 = hxc_l_tmp_string_concat_result_n122;
              hxc_string hxc_l_tmp_string_concat_result_n124 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
              if (hxc_string_concat_ref(hxc_l_tmp_string_concat_left_owner_n56, (hxc_string){ (const uint8_t *)"]", 1, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n124) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_l_framePathPrefix = hxc_l_tmp_string_concat_result_n124;
              struct hxc_array_ref *hxc_l_tmp_load_result_n125 = hxc_l_frameNodes;
              hxc_l_gc_roots[64] = (const void *)hxc_l_tmp_load_result_n125;
              struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_array_get_result_n127;
              if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n125, (size_t)hxc_l_index_h6cfef350b800, &hxc_l_tmp_array_get_result_n127) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_l_gc_roots[65] = (const void *)hxc_l_tmp_array_get_result_n127;
              hxc_string hxc_l_tmp_load_result_n128 = hxc_l_framePathPrefix;
              struct hxc_array_ref *hxc_l_tmp_array_create_result_n129 = NULL;
              if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(hxc_string), _Alignof(hxc_string), NULL, hxc_array_87af1a2c_element_copy, hxc_array_87af1a2c_element_assign, hxc_array_87af1a2c_element_destroy }, &hxc_l_tmp_array_create_result_n129) != HXC_STATUS_OK)
              {
                abort();
              }
              if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n129->value, &(hxc_string){ (const uint8_t *)"path", 4, true, NULL }) != HXC_STATUS_OK)
              {
                abort();
              }
              if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n129->value, &(hxc_string){ (const uint8_t *)"durationTicks", 13, true, NULL }) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_l_tmp_instance_call_argument_2_owner_n58 = hxc_l_tmp_array_create_result_n129;
              struct hxc_array_ref *hxc_l_tmp_instance_call_result_n131 = hxc_caxecraft_content_RuntimeSchemaReader_object(hxc_l_reader, hxc_l_tmp_array_get_result_n127, hxc_l_tmp_load_result_n128, hxc_l_tmp_instance_call_argument_2_owner_n58);
              hxc_l_gc_roots[66] = (const void *)hxc_l_tmp_instance_call_result_n131;
              struct hxc_array_ref *hxc_l_frameFields = hxc_l_tmp_instance_call_result_n131;
              hxc_l_gc_roots[67] = (const void *)hxc_l_frameFields;
              hxc_l_gc_roots[68] = (const void *)NULL;
              bool hxc_l_tmp_array_reference_equality_result_n59 = hxc_l_frameFields == NULL;
              if (hxc_l_tmp_array_reference_equality_result_n59)
              {
                hxc_l_gc_roots[72] = (const void *)NULL;
                if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n58) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_string_release(&hxc_l_framePathPrefix) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n56) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n55) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n54) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_array_ref_release(hxc_l_frameDurations) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_array_ref_release(hxc_l_framePaths) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n46) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n44) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_array_ref_release(hxc_l_modelFieldNames) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_enum_3a7ff4b0_destroy(&hxc_l_g_h6aa19d61b4ba);
                if (hxc_string_release(&hxc_l_modelPathPrefix) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_enum_ae8fe099_destroy(&hxc_l_model);
                if (hxc_string_release(&hxc_l_cell) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n19) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_string_release(&hxc_l_asset) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n17) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_array_ref_release(hxc_l_expected) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_enum_3a7ff4b0_destroy(&hxc_l_g_hafb0fe1333b3);
                if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
                {
                  abort();
                }
                return NULL;
              }
              hxc_l_gc_roots[73] = (const void *)hxc_l_frameFields;
              struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n135 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_frameFields, (hxc_string){ (const uint8_t *)"path", 4, true, NULL });
              hxc_l_gc_roots[74] = (const void *)hxc_l_tmp_instance_call_result_n135;
              struct hxc_caxecraft_content_ContentJsonNode *hxc_l_framePathNode = hxc_l_tmp_instance_call_result_n135;
              struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_load_result_n136 = hxc_l_framePathNode;
              hxc_l_gc_roots[75] = (const void *)hxc_l_tmp_load_result_n136;
              hxc_string hxc_l_tmp_string_concat_result_n138 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
              if (hxc_string_concat_ref(hxc_l_framePathPrefix, (hxc_string){ (const uint8_t *)".path", 5, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n138) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_l_tmp_instance_call_argument_1_owner_n62 = hxc_l_tmp_string_concat_result_n138;
              hxc_string hxc_l_tmp_instance_call_result_n140 = hxc_caxecraft_content_RuntimeSchemaReader_string(hxc_l_reader, hxc_l_tmp_load_result_n136, hxc_l_tmp_instance_call_argument_1_owner_n62, 128);
              hxc_l_framePath = hxc_l_tmp_instance_call_result_n140;
              hxc_l_gc_roots[76] = (const void *)hxc_l_frameFields;
              struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n142 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_frameFields, (hxc_string){ (const uint8_t *)"durationTicks", 13, true, NULL });
              hxc_l_gc_roots[77] = (const void *)hxc_l_tmp_instance_call_result_n142;
              hxc_string hxc_l_tmp_string_concat_result_n144 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
              if (hxc_string_concat_ref(hxc_l_framePathPrefix, (hxc_string){ (const uint8_t *)".durationTicks", 14, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n144) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_l_tmp_instance_call_argument_1_owner_n64 = hxc_l_tmp_string_concat_result_n144;
              struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_instance_call_result_n146 = hxc_caxecraft_content_RuntimeSchemaReader_integer(hxc_l_reader, hxc_l_tmp_instance_call_result_n142, hxc_l_tmp_instance_call_argument_1_owner_n64, 1, 200);
              struct hxc_optional_value_h76f8e80e9d2b hxc_l_duration = hxc_l_tmp_instance_call_result_n146;
              bool hxc_l_tmp_string_null_equality_result_n65 = hxc_l_framePath.data == NULL;
              bool hxc_l_tmp_string_null_equality_result_result_n148 = hxc_l_tmp_string_null_equality_result_n65;
              bool hxc_l_tmp_short_circuit_result_n66 = hxc_l_tmp_string_null_equality_result_result_n148;
              if (!hxc_l_tmp_string_null_equality_result_result_n148)
              {
                hxc_l_tmp_short_circuit_result_n66 = !hxc_l_duration.hxc_has_value;
              }
              if (hxc_l_tmp_short_circuit_result_n66)
              {
                hxc_l_gc_roots[78] = (const void *)NULL;
                if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n64) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_string_release(&hxc_l_framePath) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n62) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n58) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_string_release(&hxc_l_framePathPrefix) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n56) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n55) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n54) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_array_ref_release(hxc_l_frameDurations) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_array_ref_release(hxc_l_framePaths) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n46) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n44) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_array_ref_release(hxc_l_modelFieldNames) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_enum_3a7ff4b0_destroy(&hxc_l_g_h6aa19d61b4ba);
                if (hxc_string_release(&hxc_l_modelPathPrefix) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_enum_ae8fe099_destroy(&hxc_l_model);
                if (hxc_string_release(&hxc_l_cell) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n19) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_string_release(&hxc_l_asset) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n17) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_array_ref_release(hxc_l_expected) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_enum_3a7ff4b0_destroy(&hxc_l_g_hafb0fe1333b3);
                if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
                {
                  abort();
                }
                return NULL;
              }
              bool hxc_l_tmp_call_result_n152 = hxc_caxecraft_content_RuntimeContentPack_validVoxelModelPath(hxc_l_framePath);
              if (!hxc_l_tmp_call_result_n152)
              {
                struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_load_result_n153 = hxc_l_framePathNode;
                hxc_l_gc_roots[79] = (const void *)hxc_l_tmp_load_result_n153;
                hxc_string hxc_l_tmp_string_concat_result_n155 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                if (hxc_string_concat_ref(hxc_l_framePathPrefix, (hxc_string){ (const uint8_t *)".path", 5, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n155) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_l_tmp_instance_call_argument_1_owner_n67 = (struct hxc_caxecraft_content_RuntimeSchemaErrorKind){ .hxc_tag = hxc_caxecraft_content_RuntimeSchemaErrorKind_SchemaInvalidLogicalPath, .hxc_payload.hxc_SchemaInvalidLogicalPath.hxc_path = hxc_l_tmp_string_concat_result_n155 };
                hxc_caxecraft_content_RuntimeSchemaReader_reject(hxc_l_reader, hxc_l_tmp_load_result_n153, hxc_l_tmp_instance_call_argument_1_owner_n67);
                hxc_l_gc_roots[80] = (const void *)NULL;
                hxc_enum_7ebbe54d_destroy(&hxc_l_tmp_instance_call_argument_1_owner_n67);
                if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n64) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_string_release(&hxc_l_framePath) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n62) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n58) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_string_release(&hxc_l_framePathPrefix) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n56) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n55) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n54) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_array_ref_release(hxc_l_frameDurations) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_array_ref_release(hxc_l_framePaths) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n46) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n44) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_array_ref_release(hxc_l_modelFieldNames) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_enum_3a7ff4b0_destroy(&hxc_l_g_h6aa19d61b4ba);
                if (hxc_string_release(&hxc_l_modelPathPrefix) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_enum_ae8fe099_destroy(&hxc_l_model);
                if (hxc_string_release(&hxc_l_cell) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n19) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_string_release(&hxc_l_asset) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n17) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_array_ref_release(hxc_l_expected) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_enum_3a7ff4b0_destroy(&hxc_l_g_hafb0fe1333b3);
                if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
                {
                  abort();
                }
                return NULL;
              }
              struct hxc_array_ref *hxc_l_tmp_load_result_n158 = hxc_l_framePaths;
              int32_t hxc_l_tmp_array_push_result_n160;
              if (hxc_array_ref_push_copy(hxc_l_tmp_load_result_n158, &hxc_l_framePath, &hxc_l_tmp_array_push_result_n160) != HXC_STATUS_OK)
              {
                abort();
              }
              (void)hxc_l_tmp_array_push_result_n160;
              struct hxc_array_ref *hxc_l_tmp_load_result_n161 = hxc_l_frameDurations;
              struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_load_result_n162 = hxc_l_duration;
              if (!hxc_l_tmp_load_result_n162.hxc_has_value)
              {
                abort();
              }
              int32_t hxc_l_tmp_array_push_result_n164;
              if (hxc_array_ref_push_copy(hxc_l_tmp_load_result_n161, &(int32_t){ hxc_l_tmp_load_result_n162.hxc_value }, &hxc_l_tmp_array_push_result_n164) != HXC_STATUS_OK)
              {
                abort();
              }
              (void)hxc_l_tmp_array_push_result_n164;
              if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n64) != HXC_STATUS_OK)
              {
                abort();
              }
              if (hxc_string_release(&hxc_l_framePath) != HXC_STATUS_OK)
              {
                abort();
              }
              if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n62) != HXC_STATUS_OK)
              {
                abort();
              }
              if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n58) != HXC_STATUS_OK)
              {
                abort();
              }
              if (hxc_string_release(&hxc_l_framePathPrefix) != HXC_STATUS_OK)
              {
                abort();
              }
              if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n56) != HXC_STATUS_OK)
              {
                abort();
              }
              if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n55) != HXC_STATUS_OK)
              {
                abort();
              }
              if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n54) != HXC_STATUS_OK)
              {
                abort();
              }
            }
            struct hxc_array_ref *hxc_l_tmp_load_result_n165 = hxc_l_framePaths;
            struct hxc_array_ref *hxc_l_tmp_load_result_n166 = hxc_l_frameDurations;
            struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_load_result_n167 = hxc_l_cellsPerAxis;
            if (!hxc_l_tmp_load_result_n167.hxc_has_value)
            {
              abort();
            }
            struct hxc_caxecraft_content_RuntimeVoxelClip *hxc_l_tmp_managed_class_result_n169 = NULL;
            if (hxc_gc_allocate(&hxc_program_gc, &hxc_caxecraft_content_RuntimeVoxelClip_descriptor, (void **)&hxc_l_tmp_managed_class_result_n169) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_gc_roots[69] = (const void *)hxc_l_tmp_managed_class_result_n169;
            hxc_compiler_constructor_caxecraft_content_RuntimeVoxelClip(hxc_l_tmp_managed_class_result_n169, hxc_l_tmp_load_result_n165, hxc_l_tmp_load_result_n166, hxc_l_tmp_load_result_n167.hxc_value);
            hxc_l_gc_roots[70] = (const void *)hxc_l_tmp_managed_class_result_n169;
            hxc_l_gc_roots[71] = (struct hxc_caxecraft_content_RuntimeModelPresentation){ .hxc_tag = hxc_caxecraft_content_RuntimeModelPresentation_RuntimeVoxelAnimation, .hxc_payload.hxc_RuntimeVoxelAnimation.hxc_clip = hxc_l_tmp_managed_class_result_n169 }.hxc_tag == hxc_caxecraft_content_RuntimeModelPresentation_RuntimeVoxelAnimation ? (const void *)(struct hxc_caxecraft_content_RuntimeModelPresentation){ .hxc_tag = hxc_caxecraft_content_RuntimeModelPresentation_RuntimeVoxelAnimation, .hxc_payload.hxc_RuntimeVoxelAnimation.hxc_clip = hxc_l_tmp_managed_class_result_n169 }.hxc_payload.hxc_RuntimeVoxelAnimation.hxc_clip : NULL;
            hxc_enum_ae8fe099_destroy(&hxc_l_model);
            hxc_l_model = (struct hxc_caxecraft_content_RuntimeModelPresentation){ .hxc_tag = hxc_caxecraft_content_RuntimeModelPresentation_RuntimeVoxelAnimation, .hxc_payload.hxc_RuntimeVoxelAnimation.hxc_clip = hxc_l_tmp_managed_class_result_n169 };
            if (hxc_array_ref_release(hxc_l_frameDurations) != HXC_STATUS_OK)
            {
              abort();
            }
            if (hxc_array_ref_release(hxc_l_framePaths) != HXC_STATUS_OK)
            {
              abort();
            }
            if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n46) != HXC_STATUS_OK)
            {
              abort();
            }
          }
        }
        else
        {
          hxc_l_gc_roots[59] = (const void *)hxc_l_modelFields;
          struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n172 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_modelFields, (hxc_string){ (const uint8_t *)"path", 4, true, NULL });
          hxc_l_gc_roots[60] = (const void *)hxc_l_tmp_instance_call_result_n172;
          struct hxc_caxecraft_content_ContentJsonNode *hxc_l_modelPathNode = hxc_l_tmp_instance_call_result_n172;
          struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_load_result_n173 = hxc_l_modelPathNode;
          hxc_l_gc_roots[61] = (const void *)hxc_l_tmp_load_result_n173;
          hxc_string hxc_l_tmp_string_concat_result_n175 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
          if (hxc_string_concat_ref(hxc_l_modelPathPrefix, (hxc_string){ (const uint8_t *)".path", 5, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n175) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_l_tmp_instance_call_argument_1_owner_n70 = hxc_l_tmp_string_concat_result_n175;
          hxc_string hxc_l_tmp_instance_call_result_n177 = hxc_caxecraft_content_RuntimeSchemaReader_string(hxc_l_reader, hxc_l_tmp_load_result_n173, hxc_l_tmp_instance_call_argument_1_owner_n70, 128);
          hxc_l_modelPath = hxc_l_tmp_instance_call_result_n177;
          bool hxc_l_tmp_string_null_equality_result_n71 = hxc_l_modelPath.data == NULL;
          if (hxc_l_tmp_string_null_equality_result_n71)
          {
            hxc_l_gc_roots[81] = (const void *)NULL;
            if (hxc_string_release(&hxc_l_modelPath) != HXC_STATUS_OK)
            {
              abort();
            }
            if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n70) != HXC_STATUS_OK)
            {
              abort();
            }
            if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n44) != HXC_STATUS_OK)
            {
              abort();
            }
            if (hxc_array_ref_release(hxc_l_modelFieldNames) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_enum_3a7ff4b0_destroy(&hxc_l_g_h6aa19d61b4ba);
            if (hxc_string_release(&hxc_l_modelPathPrefix) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_enum_ae8fe099_destroy(&hxc_l_model);
            if (hxc_string_release(&hxc_l_cell) != HXC_STATUS_OK)
            {
              abort();
            }
            if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n19) != HXC_STATUS_OK)
            {
              abort();
            }
            if (hxc_string_release(&hxc_l_asset) != HXC_STATUS_OK)
            {
              abort();
            }
            if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n17) != HXC_STATUS_OK)
            {
              abort();
            }
            if (hxc_array_ref_release(hxc_l_expected) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_enum_3a7ff4b0_destroy(&hxc_l_g_hafb0fe1333b3);
            if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
            {
              abort();
            }
            return NULL;
          }
          else
          {
            bool hxc_l_tmp_call_result_n181 = hxc_caxecraft_content_RuntimeContentPack_validVoxelModelPath(hxc_l_modelPath);
            if (!hxc_l_tmp_call_result_n181)
            {
              struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_load_result_n182 = hxc_l_modelPathNode;
              hxc_l_gc_roots[82] = (const void *)hxc_l_tmp_load_result_n182;
              hxc_string hxc_l_tmp_string_concat_result_n184 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
              if (hxc_string_concat_ref(hxc_l_modelPathPrefix, (hxc_string){ (const uint8_t *)".path", 5, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n184) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_l_tmp_instance_call_argument_1_owner_n72 = (struct hxc_caxecraft_content_RuntimeSchemaErrorKind){ .hxc_tag = hxc_caxecraft_content_RuntimeSchemaErrorKind_SchemaInvalidLogicalPath, .hxc_payload.hxc_SchemaInvalidLogicalPath.hxc_path = hxc_l_tmp_string_concat_result_n184 };
              hxc_caxecraft_content_RuntimeSchemaReader_reject(hxc_l_reader, hxc_l_tmp_load_result_n182, hxc_l_tmp_instance_call_argument_1_owner_n72);
              hxc_l_gc_roots[83] = (const void *)NULL;
              hxc_enum_7ebbe54d_destroy(&hxc_l_tmp_instance_call_argument_1_owner_n72);
              if (hxc_string_release(&hxc_l_modelPath) != HXC_STATUS_OK)
              {
                abort();
              }
              if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n70) != HXC_STATUS_OK)
              {
                abort();
              }
              if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n44) != HXC_STATUS_OK)
              {
                abort();
              }
              if (hxc_array_ref_release(hxc_l_modelFieldNames) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_enum_3a7ff4b0_destroy(&hxc_l_g_h6aa19d61b4ba);
              if (hxc_string_release(&hxc_l_modelPathPrefix) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_enum_ae8fe099_destroy(&hxc_l_model);
              if (hxc_string_release(&hxc_l_cell) != HXC_STATUS_OK)
              {
                abort();
              }
              if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n19) != HXC_STATUS_OK)
              {
                abort();
              }
              if (hxc_string_release(&hxc_l_asset) != HXC_STATUS_OK)
              {
                abort();
              }
              if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n17) != HXC_STATUS_OK)
              {
                abort();
              }
              if (hxc_array_ref_release(hxc_l_expected) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_enum_3a7ff4b0_destroy(&hxc_l_g_hafb0fe1333b3);
              if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
              {
                abort();
              }
              return NULL;
            }
            else
            {
              hxc_string hxc_l_tmp_enum_payload_0_owner_n73 = hxc_l_modelPath;
              if (hxc_string_retain(hxc_l_tmp_enum_payload_0_owner_n73) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_string hxc_l_tmp_enum_payload_0_owned_load_result_n188 = hxc_l_tmp_enum_payload_0_owner_n73;
              struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_load_result_n189 = hxc_l_cellsPerAxis;
              if (!hxc_l_tmp_load_result_n189.hxc_has_value)
              {
                abort();
              }
              hxc_l_gc_roots[84] = (struct hxc_caxecraft_content_RuntimeModelPresentation){ .hxc_tag = hxc_caxecraft_content_RuntimeModelPresentation_RuntimeVoxelModel, .hxc_payload.hxc_RuntimeVoxelModel.hxc_path = hxc_l_tmp_enum_payload_0_owned_load_result_n188, .hxc_payload.hxc_RuntimeVoxelModel.hxc_cellsPerAxis = hxc_l_tmp_load_result_n189.hxc_value }.hxc_tag == hxc_caxecraft_content_RuntimeModelPresentation_RuntimeVoxelAnimation ? (const void *)(struct hxc_caxecraft_content_RuntimeModelPresentation){ .hxc_tag = hxc_caxecraft_content_RuntimeModelPresentation_RuntimeVoxelModel, .hxc_payload.hxc_RuntimeVoxelModel.hxc_path = hxc_l_tmp_enum_payload_0_owned_load_result_n188, .hxc_payload.hxc_RuntimeVoxelModel.hxc_cellsPerAxis = hxc_l_tmp_load_result_n189.hxc_value }.hxc_payload.hxc_RuntimeVoxelAnimation.hxc_clip : NULL;
              hxc_enum_ae8fe099_destroy(&hxc_l_model);
              hxc_l_model = (struct hxc_caxecraft_content_RuntimeModelPresentation){ .hxc_tag = hxc_caxecraft_content_RuntimeModelPresentation_RuntimeVoxelModel, .hxc_payload.hxc_RuntimeVoxelModel.hxc_path = hxc_l_tmp_enum_payload_0_owned_load_result_n188, .hxc_payload.hxc_RuntimeVoxelModel.hxc_cellsPerAxis = hxc_l_tmp_load_result_n189.hxc_value };
              if (hxc_string_release(&hxc_l_modelPath) != HXC_STATUS_OK)
              {
                abort();
              }
              if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n70) != HXC_STATUS_OK)
              {
                abort();
              }
            }
          }
        }
        if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n44) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_array_ref_release(hxc_l_modelFieldNames) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_enum_3a7ff4b0_destroy(&hxc_l_g_h6aa19d61b4ba);
        if (hxc_string_release(&hxc_l_modelPathPrefix) != HXC_STATUS_OK)
        {
          abort();
        }
      }
    }
  }
  hxc_string hxc_l_tmp_load_result_n192 = hxc_l_asset;
  hxc_string hxc_l_tmp_load_result_n193 = hxc_l_cell;
  int32_t hxc_l_tmp_load_result_n194 = hxc_l_index_hb9e10bda96bb;
  struct hxc_caxecraft_content_RuntimeModelPresentation hxc_l_tmp_load_result_n195 = hxc_l_model;
  hxc_l_gc_roots[36] = hxc_l_tmp_load_result_n195.hxc_tag == hxc_caxecraft_content_RuntimeModelPresentation_RuntimeVoxelAnimation ? (const void *)hxc_l_tmp_load_result_n195.hxc_payload.hxc_RuntimeVoxelAnimation.hxc_clip : NULL;
  struct hxc_caxecraft_content_RuntimePresentation *hxc_l_tmp_managed_class_result_n196 = NULL;
  if (hxc_gc_allocate(&hxc_program_gc, &hxc_caxecraft_content_RuntimePresentation_descriptor, (void **)&hxc_l_tmp_managed_class_result_n196) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_gc_roots[37] = (const void *)hxc_l_tmp_managed_class_result_n196;
  hxc_compiler_constructor_caxecraft_content_RuntimePresentation(hxc_l_tmp_managed_class_result_n196, hxc_l_tmp_load_result_n192, hxc_l_tmp_load_result_n193, hxc_l_tmp_load_result_n194, hxc_l_tmp_load_result_n195);
  hxc_l_gc_roots[38] = (const void *)hxc_l_tmp_managed_class_result_n196;
  hxc_enum_ae8fe099_destroy(&hxc_l_model);
  if (hxc_string_release(&hxc_l_cell) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n19) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_string_release(&hxc_l_asset) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n17) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_array_ref_release(hxc_l_expected) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_enum_3a7ff4b0_destroy(&hxc_l_g_hafb0fe1333b3);
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return hxc_l_tmp_managed_class_result_n196;
}

struct hxc_array_ref *hxc_caxecraft_content_RuntimeContentPack_readStatefulObjects(struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_reader, struct hxc_caxecraft_content_ContentJsonNode *hxc_l_node, struct hxc_caxecraft_content_RuntimeAssetInventory *hxc_l_assets)
{
  const void *volatile hxc_l_gc_roots[80] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_node;
  hxc_l_gc_roots[1] = (const void *)hxc_l_assets;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 80, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_string_concat_right_owner_n10 = { 0 };
  hxc_string hxc_l_tmp_string_concat_left_owner_n11 = { 0 };
  struct hxc_array_ref *hxc_l_tmp_instance_call_argument_2_owner_n13 = { 0 };
  hxc_string hxc_l_id = { 0 };
  hxc_string hxc_l_tmp_static_call_argument_2_owner_n17 = { 0 };
  hxc_string hxc_l_interaction = { 0 };
  hxc_string hxc_l_tmp_static_call_argument_2_owner_n19 = { 0 };
  struct hxc_array_ref *hxc_l_tmp_static_call_argument_3_owner_n20 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n22 = { 0 };
  hxc_string hxc_l_boundsPath = { 0 };
  struct hxc_array_ref *hxc_l_tmp_instance_call_argument_2_owner_n25 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n28 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n30 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n32 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n34 = { 0 };
  struct hxc_caxecraft_content_RuntimeSchemaErrorKind hxc_l_tmp_instance_call_argument_1_owner_n49 = { 0 };
  hxc_string hxc_l_statePath = { 0 };
  hxc_string hxc_l_tmp_string_concat_left_owner_n55 = { 0 };
  hxc_string hxc_l_tmp_string_concat_right_owner_n56 = { 0 };
  hxc_string hxc_l_tmp_string_concat_left_owner_n57 = { 0 };
  struct hxc_array_ref *hxc_l_tmp_instance_call_argument_2_owner_n59 = { 0 };
  hxc_string hxc_l_stateId = { 0 };
  hxc_string hxc_l_tmp_static_call_argument_2_owner_n63 = { 0 };
  hxc_string hxc_l_collision = { 0 };
  hxc_string hxc_l_tmp_static_call_argument_2_owner_n65 = { 0 };
  struct hxc_array_ref *hxc_l_tmp_static_call_argument_3_owner_n66 = { 0 };
  hxc_string hxc_l_render = { 0 };
  hxc_string hxc_l_tmp_static_call_argument_2_owner_n68 = { 0 };
  struct hxc_array_ref *hxc_l_tmp_static_call_argument_3_owner_n69 = { 0 };
  hxc_string hxc_l_tmp_static_call_argument_2_owner_n71 = { 0 };
  hxc_string hxc_l_tmp_static_call_argument_1_owner_n80 = { 0 };
  hxc_string hxc_l_path = { 0 };
  if (hxc_l_reader == NULL)
  {
    abort();
  }
  struct hxc_array_ref *hxc_l_tmp_instance_call_result_n0 = hxc_caxecraft_content_RuntimeSchemaReader_array(hxc_l_reader, hxc_l_node, (hxc_string){ (const uint8_t *)"statefulObjects", 15, true, NULL }, 0, 128);
  hxc_l_gc_roots[2] = (const void *)hxc_l_tmp_instance_call_result_n0;
  struct hxc_array_ref *hxc_l_values = hxc_l_tmp_instance_call_result_n0;
  hxc_l_gc_roots[3] = (const void *)hxc_l_values;
  hxc_l_gc_roots[4] = (const void *)NULL;
  bool hxc_l_tmp_array_reference_equality_result_n4 = hxc_l_values == NULL;
  if (hxc_l_tmp_array_reference_equality_result_n4)
  {
    hxc_l_gc_roots[5] = (const void *)NULL;
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return NULL;
  }
  struct hxc_array_ref *hxc_l_tmp_array_create_result_n3 = NULL;
  if (hxc_gc_allocate(&hxc_program_gc, &hxc_array_1142a661_descriptor, (void **)&hxc_l_tmp_array_create_result_n3) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_array_ref_init_in_place(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectDefinition *), _Alignof(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectDefinition *), NULL, NULL, NULL, NULL }, hxc_l_tmp_array_create_result_n3) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_gc_roots[6] = (const void *)hxc_l_tmp_array_create_result_n3;
  struct hxc_array_ref *hxc_l_result = hxc_l_tmp_array_create_result_n3;
  int32_t hxc_l_g_heff63f3f6248 = 0;
  hxc_l_gc_roots[7] = (const void *)hxc_l_values;
  int32_t hxc_l_tmp_array_length_result_n5;
  if (hxc_array_ref_length(hxc_l_values, &hxc_l_tmp_array_length_result_n5) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_g1_h4e131de4d746 = hxc_l_tmp_array_length_result_n5;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n6 = hxc_l_g_heff63f3f6248;
    if (!(hxc_l_tmp_load_result_n6 < hxc_l_g1_h4e131de4d746))
    {
      break;
    }
    int32_t hxc_l_tmp_increment_load_result_n8 = hxc_l_g_heff63f3f6248;
    hxc_l_g_heff63f3f6248 = hxc_i32_add_wrapping(hxc_l_tmp_increment_load_result_n8, 1);
    int32_t hxc_l_index = hxc_l_tmp_increment_load_result_n8;
    hxc_string hxc_l_tmp_std_string_int_result_n10 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_from_int32(hxc_l_index, hxc_default_allocator(), &hxc_l_tmp_std_string_int_result_n10) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_string_concat_right_owner_n10 = hxc_l_tmp_std_string_int_result_n10;
    hxc_string hxc_l_tmp_string_concat_result_n12 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref((hxc_string){ (const uint8_t *)"statefulObjects[", 16, true, NULL }, hxc_l_tmp_string_concat_right_owner_n10, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n12) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_string_concat_left_owner_n11 = hxc_l_tmp_string_concat_result_n12;
    hxc_string hxc_l_tmp_string_concat_result_n14 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_tmp_string_concat_left_owner_n11, (hxc_string){ (const uint8_t *)"]", 1, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n14) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_path = hxc_l_tmp_string_concat_result_n14;
    struct hxc_array_ref *hxc_l_tmp_load_result_n15 = hxc_l_values;
    hxc_l_gc_roots[8] = (const void *)hxc_l_tmp_load_result_n15;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_array_get_result_n17;
    if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n15, (size_t)hxc_l_index, &hxc_l_tmp_array_get_result_n17) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[9] = (const void *)hxc_l_tmp_array_get_result_n17;
    hxc_string hxc_l_tmp_load_result_n18 = hxc_l_path;
    struct hxc_array_ref *hxc_l_tmp_array_create_result_n19 = NULL;
    if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(hxc_string), _Alignof(hxc_string), NULL, hxc_array_87af1a2c_element_copy, hxc_array_87af1a2c_element_assign, hxc_array_87af1a2c_element_destroy }, &hxc_l_tmp_array_create_result_n19) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n19->value, &(hxc_string){ (const uint8_t *)"id", 2, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n19->value, &(hxc_string){ (const uint8_t *)"interaction", 11, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n19->value, &(hxc_string){ (const uint8_t *)"interactionRadiusMilli", 22, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n19->value, &(hxc_string){ (const uint8_t *)"bounds", 6, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n19->value, &(hxc_string){ (const uint8_t *)"states", 6, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_instance_call_argument_2_owner_n13 = hxc_l_tmp_array_create_result_n19;
    struct hxc_array_ref *hxc_l_tmp_instance_call_result_n21 = hxc_caxecraft_content_RuntimeSchemaReader_object(hxc_l_reader, hxc_l_tmp_array_get_result_n17, hxc_l_tmp_load_result_n18, hxc_l_tmp_instance_call_argument_2_owner_n13);
    hxc_l_gc_roots[10] = (const void *)hxc_l_tmp_instance_call_result_n21;
    struct hxc_array_ref *hxc_l_fields = hxc_l_tmp_instance_call_result_n21;
    hxc_l_gc_roots[11] = (const void *)hxc_l_fields;
    hxc_l_gc_roots[12] = (const void *)NULL;
    bool hxc_l_tmp_array_reference_equality_result_n14 = hxc_l_fields == NULL;
    if (hxc_l_tmp_array_reference_equality_result_n14)
    {
      hxc_l_gc_roots[14] = (const void *)NULL;
      if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n13) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_path) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n11) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n10) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return NULL;
    }
    hxc_l_gc_roots[15] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n25 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"id", 2, true, NULL });
    hxc_l_gc_roots[16] = (const void *)hxc_l_tmp_instance_call_result_n25;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_idNode = hxc_l_tmp_instance_call_result_n25;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_load_result_n26 = hxc_l_idNode;
    hxc_l_gc_roots[17] = (const void *)hxc_l_tmp_load_result_n26;
    hxc_string hxc_l_tmp_string_concat_result_n28 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".id", 3, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n28) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_static_call_argument_2_owner_n17 = hxc_l_tmp_string_concat_result_n28;
    hxc_string hxc_l_tmp_call_result_n30 = hxc_caxecraft_content_RuntimeContentPack_readContentId(hxc_l_reader, hxc_l_tmp_load_result_n26, hxc_l_tmp_static_call_argument_2_owner_n17);
    hxc_l_id = hxc_l_tmp_call_result_n30;
    hxc_l_gc_roots[18] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n32 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"interaction", 11, true, NULL });
    hxc_l_gc_roots[19] = (const void *)hxc_l_tmp_instance_call_result_n32;
    hxc_string hxc_l_tmp_string_concat_result_n34 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".interaction", 12, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n34) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_static_call_argument_2_owner_n19 = hxc_l_tmp_string_concat_result_n34;
    hxc_string hxc_l_tmp_static_call_argument_2_borrow_result_n35 = hxc_l_tmp_static_call_argument_2_owner_n19;
    struct hxc_array_ref *hxc_l_tmp_array_create_result_n36 = NULL;
    if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(hxc_string), _Alignof(hxc_string), NULL, hxc_array_87af1a2c_element_copy, hxc_array_87af1a2c_element_assign, hxc_array_87af1a2c_element_destroy }, &hxc_l_tmp_array_create_result_n36) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n36->value, &(hxc_string){ (const uint8_t *)"activate", 8, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n36->value, &(hxc_string){ (const uint8_t *)"none", 4, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_static_call_argument_3_owner_n20 = hxc_l_tmp_array_create_result_n36;
    hxc_string hxc_l_tmp_call_result_n38 = hxc_caxecraft_content_RuntimeContentPack_readClosed(hxc_l_reader, hxc_l_tmp_instance_call_result_n32, hxc_l_tmp_static_call_argument_2_borrow_result_n35, hxc_l_tmp_static_call_argument_3_owner_n20);
    hxc_l_interaction = hxc_l_tmp_call_result_n38;
    hxc_l_gc_roots[20] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n40 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"interactionRadiusMilli", 22, true, NULL });
    hxc_l_gc_roots[21] = (const void *)hxc_l_tmp_instance_call_result_n40;
    hxc_string hxc_l_tmp_string_concat_result_n42 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".interactionRadiusMilli", 23, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n42) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_instance_call_argument_1_owner_n22 = hxc_l_tmp_string_concat_result_n42;
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_instance_call_result_n44 = hxc_caxecraft_content_RuntimeSchemaReader_integer(hxc_l_reader, hxc_l_tmp_instance_call_result_n40, hxc_l_tmp_instance_call_argument_1_owner_n22, 0, 32000);
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_radius = hxc_l_tmp_instance_call_result_n44;
    hxc_string hxc_l_tmp_string_concat_result_n46 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".bounds", 7, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n46) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_boundsPath = hxc_l_tmp_string_concat_result_n46;
    hxc_l_gc_roots[22] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n48 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"bounds", 6, true, NULL });
    hxc_l_gc_roots[23] = (const void *)hxc_l_tmp_instance_call_result_n48;
    hxc_string hxc_l_tmp_load_result_n49 = hxc_l_boundsPath;
    struct hxc_array_ref *hxc_l_tmp_array_create_result_n50 = NULL;
    if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(hxc_string), _Alignof(hxc_string), NULL, hxc_array_87af1a2c_element_copy, hxc_array_87af1a2c_element_assign, hxc_array_87af1a2c_element_destroy }, &hxc_l_tmp_array_create_result_n50) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n50->value, &(hxc_string){ (const uint8_t *)"widthMilli", 10, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n50->value, &(hxc_string){ (const uint8_t *)"heightMilli", 11, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n50->value, &(hxc_string){ (const uint8_t *)"depthMilli", 10, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_instance_call_argument_2_owner_n25 = hxc_l_tmp_array_create_result_n50;
    struct hxc_array_ref *hxc_l_tmp_instance_call_result_n52 = hxc_caxecraft_content_RuntimeSchemaReader_object(hxc_l_reader, hxc_l_tmp_instance_call_result_n48, hxc_l_tmp_load_result_n49, hxc_l_tmp_instance_call_argument_2_owner_n25);
    hxc_l_gc_roots[24] = (const void *)hxc_l_tmp_instance_call_result_n52;
    struct hxc_array_ref *hxc_l_boundsFields = hxc_l_tmp_instance_call_result_n52;
    hxc_l_gc_roots[25] = (const void *)hxc_l_boundsFields;
    hxc_l_gc_roots[26] = (const void *)NULL;
    bool hxc_l_tmp_array_reference_equality_result_n26 = hxc_l_boundsFields == NULL;
    if (hxc_l_tmp_array_reference_equality_result_n26)
    {
      hxc_l_gc_roots[27] = (const void *)NULL;
      if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n25) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_boundsPath) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n22) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_interaction) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_ref_release(hxc_l_tmp_static_call_argument_3_owner_n20) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n19) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_id) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n17) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n13) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_path) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n11) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n10) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return NULL;
    }
    hxc_l_gc_roots[28] = (const void *)hxc_l_boundsFields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n56 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_boundsFields, (hxc_string){ (const uint8_t *)"widthMilli", 10, true, NULL });
    hxc_l_gc_roots[29] = (const void *)hxc_l_tmp_instance_call_result_n56;
    hxc_string hxc_l_tmp_string_concat_result_n58 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_boundsPath, (hxc_string){ (const uint8_t *)".widthMilli", 11, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n58) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_instance_call_argument_1_owner_n28 = hxc_l_tmp_string_concat_result_n58;
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_instance_call_result_n60 = hxc_caxecraft_content_RuntimeSchemaReader_integer(hxc_l_reader, hxc_l_tmp_instance_call_result_n56, hxc_l_tmp_instance_call_argument_1_owner_n28, 1, 32000);
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_width = hxc_l_tmp_instance_call_result_n60;
    hxc_l_gc_roots[30] = (const void *)hxc_l_boundsFields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n62 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_boundsFields, (hxc_string){ (const uint8_t *)"heightMilli", 11, true, NULL });
    hxc_l_gc_roots[31] = (const void *)hxc_l_tmp_instance_call_result_n62;
    hxc_string hxc_l_tmp_string_concat_result_n64 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_boundsPath, (hxc_string){ (const uint8_t *)".heightMilli", 12, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n64) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_instance_call_argument_1_owner_n30 = hxc_l_tmp_string_concat_result_n64;
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_instance_call_result_n66 = hxc_caxecraft_content_RuntimeSchemaReader_integer(hxc_l_reader, hxc_l_tmp_instance_call_result_n62, hxc_l_tmp_instance_call_argument_1_owner_n30, 1, 32000);
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_height = hxc_l_tmp_instance_call_result_n66;
    hxc_l_gc_roots[32] = (const void *)hxc_l_boundsFields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n68 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_boundsFields, (hxc_string){ (const uint8_t *)"depthMilli", 10, true, NULL });
    hxc_l_gc_roots[33] = (const void *)hxc_l_tmp_instance_call_result_n68;
    hxc_string hxc_l_tmp_string_concat_result_n70 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_boundsPath, (hxc_string){ (const uint8_t *)".depthMilli", 11, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n70) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_instance_call_argument_1_owner_n32 = hxc_l_tmp_string_concat_result_n70;
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_instance_call_result_n72 = hxc_caxecraft_content_RuntimeSchemaReader_integer(hxc_l_reader, hxc_l_tmp_instance_call_result_n68, hxc_l_tmp_instance_call_argument_1_owner_n32, 1, 32000);
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_depth = hxc_l_tmp_instance_call_result_n72;
    hxc_l_gc_roots[34] = (const void *)hxc_l_fields;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n74 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_fields, (hxc_string){ (const uint8_t *)"states", 6, true, NULL });
    hxc_l_gc_roots[35] = (const void *)hxc_l_tmp_instance_call_result_n74;
    hxc_string hxc_l_tmp_string_concat_result_n76 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".states", 7, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n76) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_instance_call_argument_1_owner_n34 = hxc_l_tmp_string_concat_result_n76;
    struct hxc_array_ref *hxc_l_tmp_instance_call_result_n78 = hxc_caxecraft_content_RuntimeSchemaReader_array(hxc_l_reader, hxc_l_tmp_instance_call_result_n74, hxc_l_tmp_instance_call_argument_1_owner_n34, 1, 32);
    hxc_l_gc_roots[36] = (const void *)hxc_l_tmp_instance_call_result_n78;
    struct hxc_array_ref *hxc_l_stateNodes = hxc_l_tmp_instance_call_result_n78;
    bool hxc_l_tmp_string_null_equality_result_n35 = hxc_l_id.data == NULL;
    bool hxc_l_tmp_string_null_equality_result_result_n80 = hxc_l_tmp_string_null_equality_result_n35;
    bool hxc_l_tmp_short_circuit_result_n36 = hxc_l_tmp_string_null_equality_result_result_n80;
    if (!hxc_l_tmp_string_null_equality_result_result_n80)
    {
      bool hxc_l_tmp_string_null_equality_result_n37 = hxc_l_interaction.data == NULL;
      hxc_l_tmp_short_circuit_result_n36 = hxc_l_tmp_string_null_equality_result_n37;
    }
    bool hxc_l_tmp_short_circuit_load_result_n83 = hxc_l_tmp_short_circuit_result_n36;
    bool hxc_l_tmp_short_circuit_result_n38 = hxc_l_tmp_short_circuit_load_result_n83;
    if (!hxc_l_tmp_short_circuit_load_result_n83)
    {
      hxc_l_tmp_short_circuit_result_n38 = !hxc_l_radius.hxc_has_value;
    }
    bool hxc_l_tmp_short_circuit_load_result_n85 = hxc_l_tmp_short_circuit_result_n38;
    bool hxc_l_tmp_short_circuit_result_n39 = hxc_l_tmp_short_circuit_load_result_n85;
    if (!hxc_l_tmp_short_circuit_load_result_n85)
    {
      hxc_l_tmp_short_circuit_result_n39 = !hxc_l_width.hxc_has_value;
    }
    bool hxc_l_tmp_short_circuit_load_result_n87 = hxc_l_tmp_short_circuit_result_n39;
    bool hxc_l_tmp_short_circuit_result_n40 = hxc_l_tmp_short_circuit_load_result_n87;
    if (!hxc_l_tmp_short_circuit_load_result_n87)
    {
      hxc_l_tmp_short_circuit_result_n40 = !hxc_l_height.hxc_has_value;
    }
    bool hxc_l_tmp_short_circuit_load_result_n89 = hxc_l_tmp_short_circuit_result_n40;
    bool hxc_l_tmp_short_circuit_result_n41 = hxc_l_tmp_short_circuit_load_result_n89;
    if (!hxc_l_tmp_short_circuit_load_result_n89)
    {
      hxc_l_tmp_short_circuit_result_n41 = !hxc_l_depth.hxc_has_value;
    }
    bool hxc_l_tmp_short_circuit_load_result_n91 = hxc_l_tmp_short_circuit_result_n41;
    bool hxc_l_tmp_short_circuit_result_n42 = hxc_l_tmp_short_circuit_load_result_n91;
    if (!hxc_l_tmp_short_circuit_load_result_n91)
    {
      hxc_l_gc_roots[37] = (const void *)hxc_l_stateNodes;
      hxc_l_gc_roots[38] = (const void *)NULL;
      bool hxc_l_tmp_array_reference_equality_result_n43 = hxc_l_stateNodes == NULL;
      hxc_l_tmp_short_circuit_result_n42 = hxc_l_tmp_array_reference_equality_result_n43;
    }
    if (hxc_l_tmp_short_circuit_result_n42)
    {
      hxc_l_gc_roots[39] = (const void *)NULL;
      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n34) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n32) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n30) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n28) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n25) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_boundsPath) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n22) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_interaction) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_ref_release(hxc_l_tmp_static_call_argument_3_owner_n20) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n19) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_id) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n17) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n13) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_path) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n11) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n10) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return NULL;
    }
    bool hxc_l_tmp_string_equality_result_n44 = hxc_l_interaction.data != NULL && (hxc_l_interaction.byte_length == (hxc_string){ (const uint8_t *)"none", 4, true, NULL }.byte_length && (hxc_l_interaction.byte_length == 0 || memcmp(hxc_l_interaction.data, (hxc_string){ (const uint8_t *)"none", 4, true, NULL }.data, hxc_l_interaction.byte_length) == 0));
    bool hxc_l_tmp_binary_left_n45 = hxc_l_tmp_string_equality_result_n44;
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_optional_scalar_equality_optional_n46 = hxc_l_radius;
    int32_t hxc_l_tmp_optional_scalar_equality_scalar_n47 = 0;
    bool hxc_l_tmp_optional_scalar_equality_result_n48 = false;
    if (hxc_l_tmp_optional_scalar_equality_optional_n46.hxc_has_value)
    {
      struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_optional_scalar_compare_optional_load_result_n100 = hxc_l_tmp_optional_scalar_equality_optional_n46;
      int32_t hxc_l_tmp_optional_scalar_compare_scalar_load_result_n101 = hxc_l_tmp_optional_scalar_equality_scalar_n47;
      if (!hxc_l_tmp_optional_scalar_compare_optional_load_result_n100.hxc_has_value)
      {
        abort();
      }
      hxc_l_tmp_optional_scalar_equality_result_n48 = hxc_l_tmp_optional_scalar_compare_optional_load_result_n100.hxc_value == hxc_l_tmp_optional_scalar_compare_scalar_load_result_n101;
    }
    bool hxc_l_tmp_optional_scalar_result_load_result_n102 = hxc_l_tmp_optional_scalar_equality_result_n48;
    if (hxc_l_tmp_binary_left_n45 != hxc_l_tmp_optional_scalar_result_load_result_n102)
    {
      struct hxc_array_ref *hxc_l_tmp_load_result_n104 = hxc_l_values;
      hxc_l_gc_roots[40] = (const void *)hxc_l_tmp_load_result_n104;
      struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_array_get_result_n106;
      if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n104, (size_t)hxc_l_index, &hxc_l_tmp_array_get_result_n106) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_l_gc_roots[41] = (const void *)hxc_l_tmp_array_get_result_n106;
      hxc_string hxc_l_tmp_string_concat_result_n108 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
      if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".interactionRadiusMilli", 23, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n108) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_l_tmp_instance_call_argument_1_owner_n49 = (struct hxc_caxecraft_content_RuntimeSchemaErrorKind){ .hxc_tag = hxc_caxecraft_content_RuntimeSchemaErrorKind_SchemaInvalidInvariant, .hxc_payload.hxc_SchemaInvalidInvariant.hxc_path = hxc_l_tmp_string_concat_result_n108 };
      hxc_caxecraft_content_RuntimeSchemaReader_reject(hxc_l_reader, hxc_l_tmp_array_get_result_n106, hxc_l_tmp_instance_call_argument_1_owner_n49);
      hxc_l_gc_roots[42] = (const void *)NULL;
      hxc_enum_7ebbe54d_destroy(&hxc_l_tmp_instance_call_argument_1_owner_n49);
      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n34) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n32) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n30) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n28) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n25) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_boundsPath) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n22) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_interaction) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_ref_release(hxc_l_tmp_static_call_argument_3_owner_n20) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n19) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_id) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n17) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n13) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_path) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n11) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n10) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return NULL;
    }
    struct hxc_array_ref *hxc_l_tmp_array_create_result_n111 = NULL;
    if (hxc_gc_allocate(&hxc_program_gc, &hxc_array_b05b5be3_descriptor, (void **)&hxc_l_tmp_array_create_result_n111) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_ref_init_in_place(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectState *), _Alignof(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectState *), NULL, NULL, NULL, NULL }, hxc_l_tmp_array_create_result_n111) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[43] = (const void *)hxc_l_tmp_array_create_result_n111;
    struct hxc_array_ref *hxc_l_objectStates = hxc_l_tmp_array_create_result_n111;
    int32_t hxc_l_g_heca9e6b89464 = 0;
    hxc_l_gc_roots[44] = (const void *)hxc_l_stateNodes;
    int32_t hxc_l_tmp_array_length_result_n113;
    if (hxc_array_ref_length(hxc_l_stateNodes, &hxc_l_tmp_array_length_result_n113) != HXC_STATUS_OK)
    {
      abort();
    }
    int32_t hxc_l_g1_h28602cdf9e24 = hxc_l_tmp_array_length_result_n113;
    while (1)
    {
      int32_t hxc_l_tmp_load_result_n114 = hxc_l_g_heca9e6b89464;
      if (!(hxc_l_tmp_load_result_n114 < hxc_l_g1_h28602cdf9e24))
      {
        break;
      }
      int32_t hxc_l_tmp_increment_load_result_n116 = hxc_l_g_heca9e6b89464;
      hxc_l_g_heca9e6b89464 = hxc_i32_add_wrapping(hxc_l_tmp_increment_load_result_n116, 1);
      int32_t hxc_l_stateIndex = hxc_l_tmp_increment_load_result_n116;
      hxc_string hxc_l_tmp_string_concat_result_n118 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
      if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".states[", 8, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n118) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_l_tmp_string_concat_left_owner_n55 = hxc_l_tmp_string_concat_result_n118;
      hxc_string hxc_l_tmp_string_concat_left_borrow_result_n119 = hxc_l_tmp_string_concat_left_owner_n55;
      hxc_string hxc_l_tmp_std_string_int_result_n121 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
      if (hxc_string_from_int32(hxc_l_stateIndex, hxc_default_allocator(), &hxc_l_tmp_std_string_int_result_n121) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_l_tmp_string_concat_right_owner_n56 = hxc_l_tmp_std_string_int_result_n121;
      hxc_string hxc_l_tmp_string_concat_result_n123 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
      if (hxc_string_concat_ref(hxc_l_tmp_string_concat_left_borrow_result_n119, hxc_l_tmp_string_concat_right_owner_n56, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n123) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_l_tmp_string_concat_left_owner_n57 = hxc_l_tmp_string_concat_result_n123;
      hxc_string hxc_l_tmp_string_concat_result_n125 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
      if (hxc_string_concat_ref(hxc_l_tmp_string_concat_left_owner_n57, (hxc_string){ (const uint8_t *)"]", 1, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n125) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_l_statePath = hxc_l_tmp_string_concat_result_n125;
      struct hxc_array_ref *hxc_l_tmp_load_result_n126 = hxc_l_stateNodes;
      hxc_l_gc_roots[45] = (const void *)hxc_l_tmp_load_result_n126;
      struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_array_get_result_n128;
      if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n126, (size_t)hxc_l_stateIndex, &hxc_l_tmp_array_get_result_n128) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_l_gc_roots[46] = (const void *)hxc_l_tmp_array_get_result_n128;
      hxc_string hxc_l_tmp_load_result_n129 = hxc_l_statePath;
      struct hxc_array_ref *hxc_l_tmp_array_create_result_n130 = NULL;
      if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(hxc_string), _Alignof(hxc_string), NULL, hxc_array_87af1a2c_element_copy, hxc_array_87af1a2c_element_assign, hxc_array_87af1a2c_element_destroy }, &hxc_l_tmp_array_create_result_n130) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n130->value, &(hxc_string){ (const uint8_t *)"id", 2, true, NULL }) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n130->value, &(hxc_string){ (const uint8_t *)"collision", 9, true, NULL }) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n130->value, &(hxc_string){ (const uint8_t *)"render", 6, true, NULL }) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n130->value, &(hxc_string){ (const uint8_t *)"presentation", 12, true, NULL }) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_l_tmp_instance_call_argument_2_owner_n59 = hxc_l_tmp_array_create_result_n130;
      struct hxc_array_ref *hxc_l_tmp_instance_call_result_n132 = hxc_caxecraft_content_RuntimeSchemaReader_object(hxc_l_reader, hxc_l_tmp_array_get_result_n128, hxc_l_tmp_load_result_n129, hxc_l_tmp_instance_call_argument_2_owner_n59);
      hxc_l_gc_roots[47] = (const void *)hxc_l_tmp_instance_call_result_n132;
      struct hxc_array_ref *hxc_l_stateFields = hxc_l_tmp_instance_call_result_n132;
      hxc_l_gc_roots[48] = (const void *)hxc_l_stateFields;
      hxc_l_gc_roots[49] = (const void *)NULL;
      bool hxc_l_tmp_array_reference_equality_result_n60 = hxc_l_stateFields == NULL;
      if (hxc_l_tmp_array_reference_equality_result_n60)
      {
        hxc_l_gc_roots[51] = (const void *)NULL;
        if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n59) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_statePath) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n57) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n56) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n55) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n34) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n32) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n30) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n28) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n25) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_boundsPath) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n22) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_interaction) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_array_ref_release(hxc_l_tmp_static_call_argument_3_owner_n20) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n19) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_id) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n17) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n13) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_path) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n11) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n10) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
        {
          abort();
        }
        return NULL;
      }
      hxc_l_gc_roots[52] = (const void *)hxc_l_stateFields;
      struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n136 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_stateFields, (hxc_string){ (const uint8_t *)"id", 2, true, NULL });
      hxc_l_gc_roots[53] = (const void *)hxc_l_tmp_instance_call_result_n136;
      struct hxc_caxecraft_content_ContentJsonNode *hxc_l_stateNode = hxc_l_tmp_instance_call_result_n136;
      struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_load_result_n137 = hxc_l_stateNode;
      hxc_l_gc_roots[54] = (const void *)hxc_l_tmp_load_result_n137;
      hxc_string hxc_l_tmp_string_concat_result_n139 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
      if (hxc_string_concat_ref(hxc_l_statePath, (hxc_string){ (const uint8_t *)".id", 3, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n139) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_l_tmp_static_call_argument_2_owner_n63 = hxc_l_tmp_string_concat_result_n139;
      hxc_string hxc_l_tmp_call_result_n141 = hxc_caxecraft_content_RuntimeContentPack_readContentId(hxc_l_reader, hxc_l_tmp_load_result_n137, hxc_l_tmp_static_call_argument_2_owner_n63);
      hxc_l_stateId = hxc_l_tmp_call_result_n141;
      hxc_l_gc_roots[55] = (const void *)hxc_l_stateFields;
      struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n143 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_stateFields, (hxc_string){ (const uint8_t *)"collision", 9, true, NULL });
      hxc_l_gc_roots[56] = (const void *)hxc_l_tmp_instance_call_result_n143;
      hxc_string hxc_l_tmp_string_concat_result_n145 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
      if (hxc_string_concat_ref(hxc_l_statePath, (hxc_string){ (const uint8_t *)".collision", 10, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n145) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_l_tmp_static_call_argument_2_owner_n65 = hxc_l_tmp_string_concat_result_n145;
      hxc_string hxc_l_tmp_static_call_argument_2_borrow_result_n146 = hxc_l_tmp_static_call_argument_2_owner_n65;
      struct hxc_array_ref *hxc_l_tmp_array_create_result_n147 = NULL;
      if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(hxc_string), _Alignof(hxc_string), NULL, hxc_array_87af1a2c_element_copy, hxc_array_87af1a2c_element_assign, hxc_array_87af1a2c_element_destroy }, &hxc_l_tmp_array_create_result_n147) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n147->value, &(hxc_string){ (const uint8_t *)"passable", 8, true, NULL }) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n147->value, &(hxc_string){ (const uint8_t *)"solid", 5, true, NULL }) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_l_tmp_static_call_argument_3_owner_n66 = hxc_l_tmp_array_create_result_n147;
      hxc_string hxc_l_tmp_call_result_n149 = hxc_caxecraft_content_RuntimeContentPack_readClosed(hxc_l_reader, hxc_l_tmp_instance_call_result_n143, hxc_l_tmp_static_call_argument_2_borrow_result_n146, hxc_l_tmp_static_call_argument_3_owner_n66);
      hxc_l_collision = hxc_l_tmp_call_result_n149;
      hxc_l_gc_roots[57] = (const void *)hxc_l_stateFields;
      struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n151 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_stateFields, (hxc_string){ (const uint8_t *)"render", 6, true, NULL });
      hxc_l_gc_roots[58] = (const void *)hxc_l_tmp_instance_call_result_n151;
      hxc_string hxc_l_tmp_string_concat_result_n153 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
      if (hxc_string_concat_ref(hxc_l_statePath, (hxc_string){ (const uint8_t *)".render", 7, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n153) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_l_tmp_static_call_argument_2_owner_n68 = hxc_l_tmp_string_concat_result_n153;
      hxc_string hxc_l_tmp_static_call_argument_2_borrow_result_n154 = hxc_l_tmp_static_call_argument_2_owner_n68;
      struct hxc_array_ref *hxc_l_tmp_array_create_result_n155 = NULL;
      if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(hxc_string), _Alignof(hxc_string), NULL, hxc_array_87af1a2c_element_copy, hxc_array_87af1a2c_element_assign, hxc_array_87af1a2c_element_destroy }, &hxc_l_tmp_array_create_result_n155) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n155->value, &(hxc_string){ (const uint8_t *)"hidden", 6, true, NULL }) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n155->value, &(hxc_string){ (const uint8_t *)"visible", 7, true, NULL }) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_l_tmp_static_call_argument_3_owner_n69 = hxc_l_tmp_array_create_result_n155;
      hxc_string hxc_l_tmp_call_result_n157 = hxc_caxecraft_content_RuntimeContentPack_readClosed(hxc_l_reader, hxc_l_tmp_instance_call_result_n151, hxc_l_tmp_static_call_argument_2_borrow_result_n154, hxc_l_tmp_static_call_argument_3_owner_n69);
      hxc_l_render = hxc_l_tmp_call_result_n157;
      hxc_l_gc_roots[59] = (const void *)hxc_l_stateFields;
      struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_instance_call_result_n159 = hxc_caxecraft_content_RuntimeSchemaReader_field(hxc_l_reader, hxc_l_stateFields, (hxc_string){ (const uint8_t *)"presentation", 12, true, NULL });
      hxc_l_gc_roots[60] = (const void *)hxc_l_tmp_instance_call_result_n159;
      hxc_string hxc_l_tmp_string_concat_result_n161 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
      if (hxc_string_concat_ref(hxc_l_statePath, (hxc_string){ (const uint8_t *)".presentation", 13, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n161) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_l_tmp_static_call_argument_2_owner_n71 = hxc_l_tmp_string_concat_result_n161;
      struct hxc_caxecraft_content_RuntimePresentation *hxc_l_tmp_call_result_n163 = hxc_caxecraft_content_RuntimeContentPack_readPresentation(hxc_l_reader, hxc_l_tmp_instance_call_result_n159, hxc_l_tmp_static_call_argument_2_owner_n71, hxc_l_assets);
      hxc_l_gc_roots[61] = (const void *)hxc_l_tmp_call_result_n163;
      struct hxc_caxecraft_content_RuntimePresentation *hxc_l_presentation = hxc_l_tmp_call_result_n163;
      bool hxc_l_tmp_string_null_equality_result_n72 = hxc_l_stateId.data == NULL;
      bool hxc_l_tmp_string_null_equality_result_result_n165 = hxc_l_tmp_string_null_equality_result_n72;
      bool hxc_l_tmp_short_circuit_result_n73 = hxc_l_tmp_string_null_equality_result_result_n165;
      if (!hxc_l_tmp_string_null_equality_result_result_n165)
      {
        bool hxc_l_tmp_string_null_equality_result_n74 = hxc_l_collision.data == NULL;
        hxc_l_tmp_short_circuit_result_n73 = hxc_l_tmp_string_null_equality_result_n74;
      }
      bool hxc_l_tmp_short_circuit_load_result_n168 = hxc_l_tmp_short_circuit_result_n73;
      bool hxc_l_tmp_short_circuit_result_n75 = hxc_l_tmp_short_circuit_load_result_n168;
      if (!hxc_l_tmp_short_circuit_load_result_n168)
      {
        bool hxc_l_tmp_string_null_equality_result_n76 = hxc_l_render.data == NULL;
        hxc_l_tmp_short_circuit_result_n75 = hxc_l_tmp_string_null_equality_result_n76;
      }
      bool hxc_l_tmp_short_circuit_load_result_n171 = hxc_l_tmp_short_circuit_result_n75;
      bool hxc_l_tmp_short_circuit_result_n77 = hxc_l_tmp_short_circuit_load_result_n171;
      if (!hxc_l_tmp_short_circuit_load_result_n171)
      {
        hxc_l_gc_roots[62] = (const void *)hxc_l_presentation;
        hxc_l_gc_roots[63] = (const void *)NULL;
        hxc_l_tmp_short_circuit_result_n77 = hxc_l_presentation == NULL;
      }
      if (hxc_l_tmp_short_circuit_result_n77)
      {
        hxc_l_gc_roots[64] = (const void *)NULL;
        if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n71) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_render) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_array_ref_release(hxc_l_tmp_static_call_argument_3_owner_n69) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n68) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_collision) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_array_ref_release(hxc_l_tmp_static_call_argument_3_owner_n66) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n65) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_stateId) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n63) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n59) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_statePath) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n57) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n56) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n55) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n34) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n32) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n30) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n28) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n25) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_boundsPath) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n22) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_interaction) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_array_ref_release(hxc_l_tmp_static_call_argument_3_owner_n20) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n19) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_id) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n17) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n13) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_path) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n11) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n10) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
        {
          abort();
        }
        return NULL;
      }
      struct hxc_array_ref *hxc_l_tmp_load_result_n174 = hxc_l_objectStates;
      hxc_l_gc_roots[65] = (const void *)hxc_l_tmp_load_result_n174;
      hxc_string hxc_l_tmp_load_result_n175 = hxc_l_stateId;
      struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_load_result_n176 = hxc_l_stateNode;
      hxc_l_gc_roots[66] = (const void *)hxc_l_tmp_load_result_n176;
      if (hxc_l_tmp_load_result_n176 == NULL)
      {
        abort();
      }
      int32_t hxc_l_tmp_class_field_load_result_n177 = (*hxc_l_tmp_load_result_n176).hxc_line;
      hxc_l_gc_roots[67] = (const void *)hxc_l_stateNode;
      int32_t hxc_l_tmp_class_field_load_result_n179 = (*hxc_l_stateNode).hxc_column;
      bool hxc_l_tmp_string_equality_result_n78 = hxc_l_collision.data != NULL && (hxc_l_collision.byte_length == (hxc_string){ (const uint8_t *)"solid", 5, true, NULL }.byte_length && (hxc_l_collision.byte_length == 0 || memcmp(hxc_l_collision.data, (hxc_string){ (const uint8_t *)"solid", 5, true, NULL }.data, hxc_l_collision.byte_length) == 0));
      bool hxc_l_tmp_string_equality_result_result_n182 = hxc_l_tmp_string_equality_result_n78;
      bool hxc_l_tmp_string_equality_result_n79 = hxc_l_render.data != NULL && (hxc_l_render.byte_length == (hxc_string){ (const uint8_t *)"visible", 7, true, NULL }.byte_length && (hxc_l_render.byte_length == 0 || memcmp(hxc_l_render.data, (hxc_string){ (const uint8_t *)"visible", 7, true, NULL }.data, hxc_l_render.byte_length) == 0));
      bool hxc_l_tmp_string_equality_result_result_n185 = hxc_l_tmp_string_equality_result_n79;
      struct hxc_caxecraft_content_RuntimePresentation *hxc_l_tmp_load_result_n186 = hxc_l_presentation;
      hxc_l_gc_roots[68] = (const void *)hxc_l_tmp_load_result_n186;
      struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectState *hxc_l_tmp_managed_class_result_n187 = NULL;
      if (hxc_gc_allocate(&hxc_program_gc, &hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectState_descriptor, (void **)&hxc_l_tmp_managed_class_result_n187) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_l_gc_roots[69] = (const void *)hxc_l_tmp_managed_class_result_n187;
      hxc_compiler_constructor_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectState(hxc_l_tmp_managed_class_result_n187, hxc_l_tmp_load_result_n175, hxc_l_tmp_class_field_load_result_n177, hxc_l_tmp_class_field_load_result_n179, hxc_l_tmp_string_equality_result_result_n182, hxc_l_tmp_string_equality_result_result_n185, hxc_l_tmp_load_result_n186);
      hxc_l_gc_roots[70] = (const void *)hxc_l_tmp_managed_class_result_n187;
      int32_t hxc_l_tmp_array_push_result_n188;
      if (hxc_array_ref_push_copy(hxc_l_tmp_load_result_n174, &(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectState *){ hxc_l_tmp_managed_class_result_n187 }, &hxc_l_tmp_array_push_result_n188) != HXC_STATUS_OK)
      {
        abort();
      }
      (void)hxc_l_tmp_array_push_result_n188;
      if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n71) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_render) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_ref_release(hxc_l_tmp_static_call_argument_3_owner_n69) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n68) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_collision) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_ref_release(hxc_l_tmp_static_call_argument_3_owner_n66) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n65) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_stateId) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n63) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n59) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_statePath) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n57) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n56) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n55) != HXC_STATUS_OK)
      {
        abort();
      }
    }
    hxc_string hxc_l_tmp_string_concat_result_n190 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref(hxc_l_path, (hxc_string){ (const uint8_t *)".states", 7, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n190) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_static_call_argument_1_owner_n80 = hxc_l_tmp_string_concat_result_n190;
    hxc_string hxc_l_tmp_static_call_argument_1_borrow_result_n191 = hxc_l_tmp_static_call_argument_1_owner_n80;
    hxc_l_gc_roots[50] = (const void *)hxc_l_objectStates;
    bool hxc_l_tmp_call_result_n193 = hxc_caxecraft_content_RuntimeContentPack_validateStatefulObjectStateOrder(hxc_l_reader, hxc_l_tmp_static_call_argument_1_borrow_result_n191, hxc_l_objectStates);
    if (hxc_string_release(&hxc_l_tmp_static_call_argument_1_owner_n80) != HXC_STATUS_OK)
    {
      abort();
    }
    if (!hxc_l_tmp_call_result_n193)
    {
      hxc_l_gc_roots[71] = (const void *)NULL;
      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n34) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n32) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n30) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n28) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n25) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_boundsPath) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n22) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_interaction) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_ref_release(hxc_l_tmp_static_call_argument_3_owner_n20) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n19) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_id) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n17) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n13) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_path) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n11) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n10) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return NULL;
    }
    struct hxc_array_ref *hxc_l_tmp_load_result_n194 = hxc_l_result;
    hxc_l_gc_roots[72] = (const void *)hxc_l_tmp_load_result_n194;
    hxc_string hxc_l_tmp_load_result_n195 = hxc_l_id;
    struct hxc_caxecraft_content_ContentJsonNode *hxc_l_tmp_load_result_n196 = hxc_l_idNode;
    hxc_l_gc_roots[73] = (const void *)hxc_l_tmp_load_result_n196;
    if (hxc_l_tmp_load_result_n196 == NULL)
    {
      abort();
    }
    int32_t hxc_l_tmp_class_field_load_result_n197 = (*hxc_l_tmp_load_result_n196).hxc_line;
    hxc_l_gc_roots[74] = (const void *)hxc_l_idNode;
    int32_t hxc_l_tmp_class_field_load_result_n199 = (*hxc_l_idNode).hxc_column;
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_load_result_n200 = hxc_l_radius;
    if (!hxc_l_tmp_load_result_n200.hxc_has_value)
    {
      abort();
    }
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_load_result_n202 = hxc_l_width;
    if (!hxc_l_tmp_load_result_n202.hxc_has_value)
    {
      abort();
    }
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_load_result_n204 = hxc_l_height;
    if (!hxc_l_tmp_load_result_n204.hxc_has_value)
    {
      abort();
    }
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_load_result_n206 = hxc_l_depth;
    if (!hxc_l_tmp_load_result_n206.hxc_has_value)
    {
      abort();
    }
    struct hxc_array_ref *hxc_l_tmp_load_result_n208 = hxc_l_objectStates;
    hxc_l_gc_roots[75] = (const void *)hxc_l_tmp_load_result_n208;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectDefinition *hxc_l_tmp_managed_class_result_n209 = NULL;
    if (hxc_gc_allocate(&hxc_program_gc, &hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectDefinition_descriptor, (void **)&hxc_l_tmp_managed_class_result_n209) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[76] = (const void *)hxc_l_tmp_managed_class_result_n209;
    hxc_compiler_constructor_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectDefinition(hxc_l_tmp_managed_class_result_n209, hxc_l_tmp_load_result_n195, hxc_l_tmp_class_field_load_result_n197, hxc_l_tmp_class_field_load_result_n199, hxc_l_tmp_load_result_n200.hxc_value, hxc_l_tmp_load_result_n202.hxc_value, hxc_l_tmp_load_result_n204.hxc_value, hxc_l_tmp_load_result_n206.hxc_value, hxc_l_tmp_load_result_n208);
    hxc_l_gc_roots[77] = (const void *)hxc_l_tmp_managed_class_result_n209;
    int32_t hxc_l_tmp_array_push_result_n210;
    if (hxc_array_ref_push_copy(hxc_l_tmp_load_result_n194, &(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectDefinition *){ hxc_l_tmp_managed_class_result_n209 }, &hxc_l_tmp_array_push_result_n210) != HXC_STATUS_OK)
    {
      abort();
    }
    (void)hxc_l_tmp_array_push_result_n210;
    if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n34) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n32) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n30) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n28) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n25) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_boundsPath) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n22) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_interaction) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_ref_release(hxc_l_tmp_static_call_argument_3_owner_n20) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n19) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_id) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n17) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_ref_release(hxc_l_tmp_instance_call_argument_2_owner_n13) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_path) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n11) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n10) != HXC_STATUS_OK)
    {
      abort();
    }
  }
  hxc_l_gc_roots[13] = (const void *)hxc_l_result;
  bool hxc_l_tmp_call_result_n212 = hxc_caxecraft_content_RuntimeContentPack_validateStatefulObjectOrder(hxc_l_reader, (hxc_string){ (const uint8_t *)"statefulObjects", 15, true, NULL }, hxc_l_result);
  if (!hxc_l_tmp_call_result_n212)
  {
    hxc_l_gc_roots[79] = (const void *)NULL;
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return NULL;
  }
  hxc_l_gc_roots[78] = (const void *)hxc_l_result;
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return hxc_l_result;
}

bool hxc_caxecraft_content_RuntimeContentPack_rejectReference(struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_reader, struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_reference, hxc_string hxc_l_path, hxc_string hxc_l_expectedKind, struct hxc_array_ref *hxc_l_kinds)
{
  const void *volatile hxc_l_gc_roots[5] = { NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_reference;
  hxc_l_gc_roots[1] = (const void *)hxc_l_kinds;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 5, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_enum_payload_2_owner_n10 = { 0 };
  struct hxc_caxecraft_content_RuntimeSchemaErrorKind hxc_l_tmp_instance_call_argument_2_owner_n11 = { 0 };
  struct hxc_caxecraft_content_RuntimeSchemaErrorKind hxc_l_tmp_instance_call_argument_2_owner_n15 = { 0 };
  hxc_string hxc_l_tmp_enum_payload_0_owner_n8 = { 0 };
  hxc_string hxc_l_tmp_enum_payload_1_owner_n9 = { 0 };
  int32_t hxc_l_g = 0;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n0 = hxc_l_g;
    int32_t hxc_l_tmp_array_length_result_n1;
    if (hxc_array_ref_length(hxc_l_kinds, &hxc_l_tmp_array_length_result_n1) != HXC_STATUS_OK)
    {
      abort();
    }
    if (!(hxc_l_tmp_load_result_n0 < hxc_l_tmp_array_length_result_n1))
    {
      break;
    }
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeKindId *hxc_l_tmp_array_get_result_n3;
    if (hxc_array_ref_get_copy(hxc_l_kinds, (size_t)hxc_l_g, &hxc_l_tmp_array_get_result_n3) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[2] = (const void *)hxc_l_tmp_array_get_result_n3;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeKindId *hxc_l_entry = hxc_l_tmp_array_get_result_n3;
    hxc_l_g = hxc_i32_add_wrapping(hxc_l_g, 1);
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeKindId *hxc_l_tmp_load_result_n5 = hxc_l_entry;
    hxc_l_gc_roots[3] = (const void *)hxc_l_tmp_load_result_n5;
    if (hxc_l_tmp_load_result_n5 == NULL)
    {
      abort();
    }
    hxc_string hxc_l_tmp_class_field_load_result_n6 = (*hxc_l_tmp_load_result_n5).hxc_id;
    if (hxc_l_reference == NULL)
    {
      abort();
    }
    hxc_string hxc_l_tmp_class_field_load_result_n7 = (*hxc_l_reference).hxc_id;
    bool hxc_l_tmp_string_equality_result_n7 = hxc_l_tmp_class_field_load_result_n6.data == NULL || hxc_l_tmp_class_field_load_result_n7.data == NULL ? hxc_l_tmp_class_field_load_result_n6.data == hxc_l_tmp_class_field_load_result_n7.data : hxc_l_tmp_class_field_load_result_n6.byte_length == hxc_l_tmp_class_field_load_result_n7.byte_length && (hxc_l_tmp_class_field_load_result_n6.byte_length == 0 || memcmp(hxc_l_tmp_class_field_load_result_n6.data, hxc_l_tmp_class_field_load_result_n7.data, hxc_l_tmp_class_field_load_result_n6.byte_length) == 0);
    if (hxc_l_tmp_string_equality_result_n7)
    {
      if (hxc_l_reader == NULL)
      {
        abort();
      }
      int32_t hxc_l_tmp_class_field_load_result_n10 = (*hxc_l_reference).hxc_line;
      int32_t hxc_l_tmp_class_field_load_result_n11 = (*hxc_l_reference).hxc_column;
      hxc_l_tmp_enum_payload_0_owner_n8 = hxc_l_path;
      if (hxc_string_retain(hxc_l_tmp_enum_payload_0_owner_n8) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_string hxc_l_tmp_enum_payload_0_owned_load_result_n12 = hxc_l_tmp_enum_payload_0_owner_n8;
      hxc_string hxc_l_tmp_class_field_load_result_n13 = (*hxc_l_reference).hxc_id;
      hxc_l_tmp_enum_payload_1_owner_n9 = hxc_l_tmp_class_field_load_result_n13;
      if (hxc_string_retain(hxc_l_tmp_enum_payload_1_owner_n9) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_string hxc_l_tmp_enum_payload_1_owned_load_result_n14 = hxc_l_tmp_enum_payload_1_owner_n9;
      struct hxc_caxecraft_content_RuntimeContentPack_RuntimeKindId *hxc_l_tmp_load_result_n15 = hxc_l_entry;
      hxc_l_gc_roots[4] = (const void *)hxc_l_tmp_load_result_n15;
      if (hxc_l_tmp_load_result_n15 == NULL)
      {
        abort();
      }
      hxc_string hxc_l_tmp_class_field_load_result_n16 = (*hxc_l_tmp_load_result_n15).hxc_kind;
      hxc_l_tmp_enum_payload_2_owner_n10 = hxc_l_tmp_class_field_load_result_n16;
      if (hxc_string_retain(hxc_l_tmp_enum_payload_2_owner_n10) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_l_tmp_instance_call_argument_2_owner_n11 = (struct hxc_caxecraft_content_RuntimeSchemaErrorKind){ .hxc_tag = hxc_caxecraft_content_RuntimeSchemaErrorKind_SchemaWrongReferenceKind, .hxc_payload.hxc_SchemaWrongReferenceKind.hxc_path = hxc_l_tmp_enum_payload_0_owned_load_result_n12, .hxc_payload.hxc_SchemaWrongReferenceKind.hxc_id = hxc_l_tmp_enum_payload_1_owned_load_result_n14, .hxc_payload.hxc_SchemaWrongReferenceKind.hxc_actualKind = hxc_l_tmp_enum_payload_2_owner_n10 };
      hxc_caxecraft_content_RuntimeSchemaReader_rejectAt(hxc_l_reader, hxc_l_tmp_class_field_load_result_n10, hxc_l_tmp_class_field_load_result_n11, hxc_l_tmp_instance_call_argument_2_owner_n11);
      hxc_enum_7ebbe54d_destroy(&hxc_l_tmp_instance_call_argument_2_owner_n11);
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return false;
    }
  }
  if (hxc_l_reader == NULL)
  {
    abort();
  }
  if (hxc_l_reference == NULL)
  {
    abort();
  }
  int32_t hxc_l_tmp_class_field_load_result_n20 = (*hxc_l_reference).hxc_line;
  int32_t hxc_l_tmp_class_field_load_result_n21 = (*hxc_l_reference).hxc_column;
  hxc_string hxc_l_tmp_enum_payload_0_owner_n12 = hxc_l_path;
  if (hxc_string_retain(hxc_l_tmp_enum_payload_0_owner_n12) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_enum_payload_0_owned_load_result_n22 = hxc_l_tmp_enum_payload_0_owner_n12;
  hxc_string hxc_l_tmp_class_field_load_result_n23 = (*hxc_l_reference).hxc_id;
  hxc_string hxc_l_tmp_enum_payload_1_owner_n13 = hxc_l_tmp_class_field_load_result_n23;
  if (hxc_string_retain(hxc_l_tmp_enum_payload_1_owner_n13) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_enum_payload_1_owned_load_result_n24 = hxc_l_tmp_enum_payload_1_owner_n13;
  hxc_string hxc_l_tmp_enum_payload_2_owner_n14 = hxc_l_expectedKind;
  if (hxc_string_retain(hxc_l_tmp_enum_payload_2_owner_n14) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_tmp_instance_call_argument_2_owner_n15 = (struct hxc_caxecraft_content_RuntimeSchemaErrorKind){ .hxc_tag = hxc_caxecraft_content_RuntimeSchemaErrorKind_SchemaUnresolvedReference, .hxc_payload.hxc_SchemaUnresolvedReference.hxc_path = hxc_l_tmp_enum_payload_0_owned_load_result_n22, .hxc_payload.hxc_SchemaUnresolvedReference.hxc_id = hxc_l_tmp_enum_payload_1_owned_load_result_n24, .hxc_payload.hxc_SchemaUnresolvedReference.hxc_expectedKind = hxc_l_tmp_enum_payload_2_owner_n14 };
  hxc_caxecraft_content_RuntimeSchemaReader_rejectAt(hxc_l_reader, hxc_l_tmp_class_field_load_result_n20, hxc_l_tmp_class_field_load_result_n21, hxc_l_tmp_instance_call_argument_2_owner_n15);
  hxc_enum_7ebbe54d_destroy(&hxc_l_tmp_instance_call_argument_2_owner_n15);
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return false;
}

struct hxc_caxecraft_content_RuntimeContentPackResult hxc_caxecraft_content_RuntimeContentPack_rejected(struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_reader)
{
  const void *volatile hxc_l_gc_roots[2] = { NULL, NULL };
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 2, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  struct hxc_caxecraft_content_RuntimeSchemaDiagnostic hxc_l_tmp_enum_payload_0_owner_n3 = { 0 };
  if (hxc_l_reader == NULL)
  {
    abort();
  }
  struct hxc_optional_caxecraft_content_RuntimeSchemaDiagnostic hxc_l_tmp_class_field_load_result_n0 = (*hxc_l_reader).hxc_failure;
  struct hxc_optional_caxecraft_content_RuntimeSchemaDiagnostic hxc_l_diagnostic = hxc_l_tmp_class_field_load_result_n0;
  if (hxc_optional_a967a598_retain(&hxc_l_diagnostic) != HXC_STATUS_OK)
  {
    abort();
  }
  if (!!hxc_l_diagnostic.hxc_has_value)
  {
    struct hxc_optional_caxecraft_content_RuntimeSchemaDiagnostic hxc_l_tmp_load_result_n6 = hxc_l_diagnostic;
    if (!hxc_l_tmp_load_result_n6.hxc_has_value)
    {
      abort();
    }
    hxc_l_tmp_enum_payload_0_owner_n3 = hxc_l_tmp_load_result_n6.hxc_value;
    if (hxc_record_c8d3a25f_retain(&hxc_l_tmp_enum_payload_0_owner_n3) != HXC_STATUS_OK)
    {
      abort();
    }
    struct hxc_caxecraft_content_RuntimeSchemaDiagnostic hxc_l_tmp_enum_payload_0_owned_load_result_n8 = hxc_l_tmp_enum_payload_0_owner_n3;
    hxc_l_gc_roots[1] = (struct hxc_caxecraft_content_RuntimeContentPackResult){ .hxc_tag = hxc_caxecraft_content_RuntimeContentPackResult_RuntimeContentPackRejected, .hxc_payload.hxc_RuntimeContentPackRejected.hxc_diagnostic = hxc_l_tmp_enum_payload_0_owned_load_result_n8 }.hxc_tag == hxc_caxecraft_content_RuntimeContentPackResult_RuntimeContentPackReady ? (const void *)(struct hxc_caxecraft_content_RuntimeContentPackResult){ .hxc_tag = hxc_caxecraft_content_RuntimeContentPackResult_RuntimeContentPackRejected, .hxc_payload.hxc_RuntimeContentPackRejected.hxc_diagnostic = hxc_l_tmp_enum_payload_0_owned_load_result_n8 }.hxc_payload.hxc_RuntimeContentPackReady.hxc_registry : NULL;
    hxc_optional_a967a598_destroy(&hxc_l_diagnostic);
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return (struct hxc_caxecraft_content_RuntimeContentPackResult){ .hxc_tag = hxc_caxecraft_content_RuntimeContentPackResult_RuntimeContentPackRejected, .hxc_payload.hxc_RuntimeContentPackRejected.hxc_diagnostic = hxc_l_tmp_enum_payload_0_owned_load_result_n8 };
  }
  hxc_string hxc_l_tmp_enum_payload_0_owner_n2 = (hxc_string){ (const uint8_t *)"decoder", 7, true, NULL };
  if (hxc_string_retain(hxc_l_tmp_enum_payload_0_owner_n2) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_enum_payload_0_owned_load_result_n2 = hxc_l_tmp_enum_payload_0_owner_n2;
  hxc_l_gc_roots[0] = (struct hxc_caxecraft_content_RuntimeContentPackResult){ .hxc_tag = hxc_caxecraft_content_RuntimeContentPackResult_RuntimeContentPackRejected, .hxc_payload.hxc_RuntimeContentPackRejected.hxc_diagnostic = (struct hxc_caxecraft_content_RuntimeSchemaDiagnostic){ .hxc_column = 1, .hxc_kind = (struct hxc_caxecraft_content_RuntimeSchemaErrorKind){ .hxc_tag = hxc_caxecraft_content_RuntimeSchemaErrorKind_SchemaInvalidInvariant, .hxc_payload.hxc_SchemaInvalidInvariant.hxc_path = hxc_l_tmp_enum_payload_0_owned_load_result_n2 }, .hxc_line = 1 } }.hxc_tag == hxc_caxecraft_content_RuntimeContentPackResult_RuntimeContentPackReady ? (const void *)(struct hxc_caxecraft_content_RuntimeContentPackResult){ .hxc_tag = hxc_caxecraft_content_RuntimeContentPackResult_RuntimeContentPackRejected, .hxc_payload.hxc_RuntimeContentPackRejected.hxc_diagnostic = (struct hxc_caxecraft_content_RuntimeSchemaDiagnostic){ .hxc_column = 1, .hxc_kind = (struct hxc_caxecraft_content_RuntimeSchemaErrorKind){ .hxc_tag = hxc_caxecraft_content_RuntimeSchemaErrorKind_SchemaInvalidInvariant, .hxc_payload.hxc_SchemaInvalidInvariant.hxc_path = hxc_l_tmp_enum_payload_0_owned_load_result_n2 }, .hxc_line = 1 } }.hxc_payload.hxc_RuntimeContentPackReady.hxc_registry : NULL;
  hxc_optional_a967a598_destroy(&hxc_l_diagnostic);
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return (struct hxc_caxecraft_content_RuntimeContentPackResult){ .hxc_tag = hxc_caxecraft_content_RuntimeContentPackResult_RuntimeContentPackRejected, .hxc_payload.hxc_RuntimeContentPackRejected.hxc_diagnostic = (struct hxc_caxecraft_content_RuntimeSchemaDiagnostic){ .hxc_column = 1, .hxc_kind = (struct hxc_caxecraft_content_RuntimeSchemaErrorKind){ .hxc_tag = hxc_caxecraft_content_RuntimeSchemaErrorKind_SchemaInvalidInvariant, .hxc_payload.hxc_SchemaInvalidInvariant.hxc_path = hxc_l_tmp_enum_payload_0_owned_load_result_n2 }, .hxc_line = 1 } };
}

bool hxc_caxecraft_content_RuntimeContentPack_validVoxelModelPath(hxc_string hxc_l_path)
{
  const void *volatile hxc_l_gc_roots[1] = { NULL };
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 1, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  bool hxc_l_accepted = { 0 };
  struct hxc_caxecraft_content_ContentPackagePathResult hxc_l_tmp_call_result_n0 = hxc_caxecraft_content_ContentPackagePath_parse(hxc_l_path);
  hxc_l_gc_roots[0] = hxc_l_tmp_call_result_n0.hxc_tag == hxc_caxecraft_content_ContentPackagePathResult_PathAccepted ? (const void *)hxc_l_tmp_call_result_n0.hxc_payload.hxc_PathAccepted.hxc_path : NULL;
  switch (hxc_l_tmp_call_result_n0.hxc_tag) {
    case hxc_caxecraft_content_ContentPackagePathResult_PathAccepted:
      {
        hxc_l_accepted = true;
        break;
      }
    case hxc_caxecraft_content_ContentPackagePathResult_PathRejected:
      {
        hxc_l_accepted = false;
        break;
      }
    default:
      {
        abort();
      }
  }
  bool hxc_l_tmp_load_result_n1 = hxc_l_accepted;
  bool hxc_l_tmp_short_circuit_result_n2 = hxc_l_tmp_load_result_n1;
  if (hxc_l_tmp_load_result_n1)
  {
    bool hxc_l_tmp_call_result_n2 = hxc_StringTools_startsWith(hxc_l_path, (hxc_string){ (const uint8_t *)"assets/", 7, true, NULL });
    hxc_l_tmp_short_circuit_result_n2 = hxc_l_tmp_call_result_n2;
  }
  bool hxc_l_tmp_short_circuit_load_result_n3 = hxc_l_tmp_short_circuit_result_n2;
  bool hxc_l_tmp_short_circuit_result_n3 = hxc_l_tmp_short_circuit_load_result_n3;
  if (hxc_l_tmp_short_circuit_load_result_n3)
  {
    bool hxc_l_tmp_call_result_n4 = hxc_StringTools_endsWith(hxc_l_path, (hxc_string){ (const uint8_t *)".vox", 4, true, NULL });
    hxc_l_tmp_short_circuit_result_n3 = hxc_l_tmp_call_result_n4;
  }
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return hxc_l_tmp_short_circuit_result_n3;
}

bool hxc_caxecraft_content_RuntimeContentPack_validateAquaticOrder(struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_reader, hxc_string hxc_l_path, struct hxc_array_ref *hxc_l_values)
{
  const void *volatile hxc_l_gc_roots[5] = { NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_values;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 5, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_g = 1;
  int32_t hxc_l_tmp_array_length_result_n0;
  if (hxc_array_ref_length(hxc_l_values, &hxc_l_tmp_array_length_result_n0) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_g1 = hxc_l_tmp_array_length_result_n0;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n1 = hxc_l_g;
    if (!(hxc_l_tmp_load_result_n1 < hxc_l_g1))
    {
      break;
    }
    int32_t hxc_l_tmp_increment_load_result_n3 = hxc_l_g;
    hxc_l_g = hxc_i32_add_wrapping(hxc_l_tmp_increment_load_result_n3, 1);
    int32_t hxc_l_index = hxc_l_tmp_increment_load_result_n3;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeAquaticDefinition *hxc_l_tmp_array_get_result_n5;
    if (hxc_array_ref_get_copy(hxc_l_values, (size_t)hxc_i32_subtract_wrapping(hxc_l_index, 1), &hxc_l_tmp_array_get_result_n5) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_array_get_result_n5;
    hxc_l_gc_roots[2] = (const void *)(hxc_l_tmp_array_get_result_n5 == NULL ? NULL : &hxc_l_tmp_array_get_result_n5->hxc_base);
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeAquaticDefinition *hxc_l_tmp_array_get_result_n7;
    if (hxc_array_ref_get_copy(hxc_l_values, (size_t)hxc_l_index, &hxc_l_tmp_array_get_result_n7) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[3] = (const void *)hxc_l_tmp_array_get_result_n7;
    hxc_l_gc_roots[4] = (const void *)(hxc_l_tmp_array_get_result_n7 == NULL ? NULL : &hxc_l_tmp_array_get_result_n7->hxc_base);
    bool hxc_l_tmp_call_result_n8 = hxc_caxecraft_content_RuntimeContentPack_validatePair(hxc_l_reader, hxc_l_path, hxc_l_tmp_array_get_result_n5 == NULL ? NULL : &hxc_l_tmp_array_get_result_n5->hxc_base, hxc_l_tmp_array_get_result_n7 == NULL ? NULL : &hxc_l_tmp_array_get_result_n7->hxc_base);
    if (!hxc_l_tmp_call_result_n8)
    {
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return false;
    }
  }
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return true;
}

bool hxc_caxecraft_content_RuntimeContentPack_validateBlockOrder(struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_reader, hxc_string hxc_l_path, struct hxc_array_ref *hxc_l_values)
{
  const void *volatile hxc_l_gc_roots[5] = { NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_values;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 5, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_g = 1;
  int32_t hxc_l_tmp_array_length_result_n0;
  if (hxc_array_ref_length(hxc_l_values, &hxc_l_tmp_array_length_result_n0) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_g1 = hxc_l_tmp_array_length_result_n0;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n1 = hxc_l_g;
    if (!(hxc_l_tmp_load_result_n1 < hxc_l_g1))
    {
      break;
    }
    int32_t hxc_l_tmp_increment_load_result_n3 = hxc_l_g;
    hxc_l_g = hxc_i32_add_wrapping(hxc_l_tmp_increment_load_result_n3, 1);
    int32_t hxc_l_index = hxc_l_tmp_increment_load_result_n3;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeBlockDefinition *hxc_l_tmp_array_get_result_n5;
    if (hxc_array_ref_get_copy(hxc_l_values, (size_t)hxc_i32_subtract_wrapping(hxc_l_index, 1), &hxc_l_tmp_array_get_result_n5) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_array_get_result_n5;
    hxc_l_gc_roots[2] = (const void *)(hxc_l_tmp_array_get_result_n5 == NULL ? NULL : &hxc_l_tmp_array_get_result_n5->hxc_base);
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeBlockDefinition *hxc_l_tmp_array_get_result_n7;
    if (hxc_array_ref_get_copy(hxc_l_values, (size_t)hxc_l_index, &hxc_l_tmp_array_get_result_n7) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[3] = (const void *)hxc_l_tmp_array_get_result_n7;
    hxc_l_gc_roots[4] = (const void *)(hxc_l_tmp_array_get_result_n7 == NULL ? NULL : &hxc_l_tmp_array_get_result_n7->hxc_base);
    bool hxc_l_tmp_call_result_n8 = hxc_caxecraft_content_RuntimeContentPack_validatePair(hxc_l_reader, hxc_l_path, hxc_l_tmp_array_get_result_n5 == NULL ? NULL : &hxc_l_tmp_array_get_result_n5->hxc_base, hxc_l_tmp_array_get_result_n7 == NULL ? NULL : &hxc_l_tmp_array_get_result_n7->hxc_base);
    if (!hxc_l_tmp_call_result_n8)
    {
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return false;
    }
  }
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return true;
}

bool hxc_caxecraft_content_RuntimeContentPack_validateDropOrder(struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_reader, hxc_string hxc_l_path, struct hxc_array_ref *hxc_l_values)
{
  const void *volatile hxc_l_gc_roots[5] = { NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_values;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 5, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_g = 1;
  int32_t hxc_l_tmp_array_length_result_n0;
  if (hxc_array_ref_length(hxc_l_values, &hxc_l_tmp_array_length_result_n0) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_g1 = hxc_l_tmp_array_length_result_n0;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n1 = hxc_l_g;
    if (!(hxc_l_tmp_load_result_n1 < hxc_l_g1))
    {
      break;
    }
    int32_t hxc_l_tmp_increment_load_result_n3 = hxc_l_g;
    hxc_l_g = hxc_i32_add_wrapping(hxc_l_tmp_increment_load_result_n3, 1);
    int32_t hxc_l_index = hxc_l_tmp_increment_load_result_n3;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeDropDefinition *hxc_l_tmp_array_get_result_n5;
    if (hxc_array_ref_get_copy(hxc_l_values, (size_t)hxc_i32_subtract_wrapping(hxc_l_index, 1), &hxc_l_tmp_array_get_result_n5) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_array_get_result_n5;
    hxc_l_gc_roots[2] = (const void *)(hxc_l_tmp_array_get_result_n5 == NULL ? NULL : &hxc_l_tmp_array_get_result_n5->hxc_base);
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeDropDefinition *hxc_l_tmp_array_get_result_n7;
    if (hxc_array_ref_get_copy(hxc_l_values, (size_t)hxc_l_index, &hxc_l_tmp_array_get_result_n7) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[3] = (const void *)hxc_l_tmp_array_get_result_n7;
    hxc_l_gc_roots[4] = (const void *)(hxc_l_tmp_array_get_result_n7 == NULL ? NULL : &hxc_l_tmp_array_get_result_n7->hxc_base);
    bool hxc_l_tmp_call_result_n8 = hxc_caxecraft_content_RuntimeContentPack_validatePair(hxc_l_reader, hxc_l_path, hxc_l_tmp_array_get_result_n5 == NULL ? NULL : &hxc_l_tmp_array_get_result_n5->hxc_base, hxc_l_tmp_array_get_result_n7 == NULL ? NULL : &hxc_l_tmp_array_get_result_n7->hxc_base);
    if (!hxc_l_tmp_call_result_n8)
    {
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return false;
    }
  }
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return true;
}

bool hxc_caxecraft_content_RuntimeContentPack_validateEditorObjectOrder(struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_reader, hxc_string hxc_l_path, struct hxc_array_ref *hxc_l_values)
{
  const void *volatile hxc_l_gc_roots[5] = { NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_values;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 5, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_g = 1;
  int32_t hxc_l_tmp_array_length_result_n0;
  if (hxc_array_ref_length(hxc_l_values, &hxc_l_tmp_array_length_result_n0) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_g1 = hxc_l_tmp_array_length_result_n0;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n1 = hxc_l_g;
    if (!(hxc_l_tmp_load_result_n1 < hxc_l_g1))
    {
      break;
    }
    int32_t hxc_l_tmp_increment_load_result_n3 = hxc_l_g;
    hxc_l_g = hxc_i32_add_wrapping(hxc_l_tmp_increment_load_result_n3, 1);
    int32_t hxc_l_index = hxc_l_tmp_increment_load_result_n3;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectDefinition *hxc_l_tmp_array_get_result_n5;
    if (hxc_array_ref_get_copy(hxc_l_values, (size_t)hxc_i32_subtract_wrapping(hxc_l_index, 1), &hxc_l_tmp_array_get_result_n5) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_array_get_result_n5;
    hxc_l_gc_roots[2] = (const void *)(hxc_l_tmp_array_get_result_n5 == NULL ? NULL : &hxc_l_tmp_array_get_result_n5->hxc_base);
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectDefinition *hxc_l_tmp_array_get_result_n7;
    if (hxc_array_ref_get_copy(hxc_l_values, (size_t)hxc_l_index, &hxc_l_tmp_array_get_result_n7) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[3] = (const void *)hxc_l_tmp_array_get_result_n7;
    hxc_l_gc_roots[4] = (const void *)(hxc_l_tmp_array_get_result_n7 == NULL ? NULL : &hxc_l_tmp_array_get_result_n7->hxc_base);
    bool hxc_l_tmp_call_result_n8 = hxc_caxecraft_content_RuntimeContentPack_validatePair(hxc_l_reader, hxc_l_path, hxc_l_tmp_array_get_result_n5 == NULL ? NULL : &hxc_l_tmp_array_get_result_n5->hxc_base, hxc_l_tmp_array_get_result_n7 == NULL ? NULL : &hxc_l_tmp_array_get_result_n7->hxc_base);
    if (!hxc_l_tmp_call_result_n8)
    {
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return false;
    }
  }
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return true;
}

bool hxc_caxecraft_content_RuntimeContentPack_validateEditorObjectStates(struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_reader, struct hxc_array_ref *hxc_l_kinds, struct hxc_array_ref *hxc_l_statefulObjects, struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_objectReference, struct hxc_array_ref *hxc_l_stateReferences, hxc_string hxc_l_objectField, hxc_string hxc_l_stateField)
{
  const void *volatile hxc_l_gc_roots[19] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_kinds;
  hxc_l_gc_roots[1] = (const void *)hxc_l_statefulObjects;
  hxc_l_gc_roots[2] = (const void *)hxc_l_objectReference;
  hxc_l_gc_roots[3] = (const void *)hxc_l_stateReferences;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 19, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_string_equality_left_owner_n16 = { 0 };
  hxc_string hxc_l_tmp_static_call_argument_2_owner_n18 = { 0 };
  struct hxc_caxecraft_content_RuntimeSchemaErrorKind hxc_l_tmp_instance_call_argument_2_owner_n19 = { 0 };
  hxc_string hxc_l_tmp_static_call_argument_2_owner_n8 = { 0 };
  if (hxc_l_objectReference == NULL)
  {
    abort();
  }
  hxc_string hxc_l_tmp_class_field_load_result_n0 = (*hxc_l_objectReference).hxc_id;
  struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectDefinition *hxc_l_tmp_call_result_n1 = hxc_caxecraft_content_RuntimeContentPack_findStatefulObjectDefinition(hxc_l_statefulObjects, hxc_l_tmp_class_field_load_result_n0);
  hxc_l_gc_roots[4] = (const void *)hxc_l_tmp_call_result_n1;
  struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectDefinition *hxc_l_object = hxc_l_tmp_call_result_n1;
  hxc_l_gc_roots[5] = (const void *)hxc_l_object;
  hxc_l_gc_roots[6] = (const void *)NULL;
  if (hxc_l_object == NULL)
  {
    hxc_string hxc_l_tmp_string_concat_result_n3 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref((hxc_string){ (const uint8_t *)"editorObjects.", 14, true, NULL }, hxc_l_objectField, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n3) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_static_call_argument_2_owner_n8 = hxc_l_tmp_string_concat_result_n3;
    bool hxc_l_tmp_call_result_n5 = hxc_caxecraft_content_RuntimeContentPack_rejectReference(hxc_l_reader, hxc_l_objectReference, hxc_l_tmp_static_call_argument_2_owner_n8, (hxc_string){ (const uint8_t *)"stateful object", 15, true, NULL }, hxc_l_kinds);
    if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n8) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return hxc_l_tmp_call_result_n5;
  }
  int32_t hxc_l_g_h89a098c312f1 = 0;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n6 = hxc_l_g_h89a098c312f1;
    int32_t hxc_l_tmp_array_length_result_n7;
    if (hxc_array_ref_length(hxc_l_stateReferences, &hxc_l_tmp_array_length_result_n7) != HXC_STATUS_OK)
    {
      abort();
    }
    if (!(hxc_l_tmp_load_result_n6 < hxc_l_tmp_array_length_result_n7))
    {
      break;
    }
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_tmp_array_get_result_n9;
    if (hxc_array_ref_get_copy(hxc_l_stateReferences, (size_t)hxc_l_g_h89a098c312f1, &hxc_l_tmp_array_get_result_n9) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[7] = (const void *)hxc_l_tmp_array_get_result_n9;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_reference = hxc_l_tmp_array_get_result_n9;
    hxc_l_g_h89a098c312f1 = hxc_i32_add_wrapping(hxc_l_g_h89a098c312f1, 1);
    bool hxc_l_owned = false;
    int32_t hxc_l_g_h6474604cc9aa = 0;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectDefinition *hxc_l_tmp_load_result_n11 = hxc_l_object;
    hxc_l_gc_roots[8] = (const void *)hxc_l_tmp_load_result_n11;
    if (hxc_l_tmp_load_result_n11 == NULL)
    {
      abort();
    }
    struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n12 = (*hxc_l_tmp_load_result_n11).hxc_states;
    hxc_l_gc_roots[9] = (const void *)hxc_l_tmp_class_field_load_result_n12;
    struct hxc_array_ref *hxc_l_g1 = hxc_l_tmp_class_field_load_result_n12;
    while (1)
    {
      int32_t hxc_l_tmp_load_result_n13 = hxc_l_g_h6474604cc9aa;
      hxc_l_gc_roots[10] = (const void *)hxc_l_g1;
      int32_t hxc_l_tmp_array_length_result_n15;
      if (hxc_array_ref_length(hxc_l_g1, &hxc_l_tmp_array_length_result_n15) != HXC_STATUS_OK)
      {
        abort();
      }
      if (!(hxc_l_tmp_load_result_n13 < hxc_l_tmp_array_length_result_n15))
      {
        break;
      }
      struct hxc_array_ref *hxc_l_tmp_load_result_n16 = hxc_l_g1;
      hxc_l_gc_roots[11] = (const void *)hxc_l_tmp_load_result_n16;
      struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectState *hxc_l_tmp_array_get_result_n18;
      if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n16, (size_t)hxc_l_g_h6474604cc9aa, &hxc_l_tmp_array_get_result_n18) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_l_gc_roots[12] = (const void *)hxc_l_tmp_array_get_result_n18;
      struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectState *hxc_l_state = hxc_l_tmp_array_get_result_n18;
      hxc_l_g_h6474604cc9aa = hxc_i32_add_wrapping(hxc_l_g_h6474604cc9aa, 1);
      struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectState *hxc_l_tmp_load_result_n20 = hxc_l_state;
      hxc_l_gc_roots[13] = (const void *)hxc_l_tmp_load_result_n20;
      if (hxc_l_tmp_load_result_n20 == NULL)
      {
        abort();
      }
      hxc_string hxc_l_tmp_class_field_load_result_n21 = (*hxc_l_tmp_load_result_n20).hxc_base.hxc_id;
      struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_tmp_load_result_n22 = hxc_l_reference;
      hxc_l_gc_roots[14] = (const void *)hxc_l_tmp_load_result_n22;
      if (hxc_l_tmp_load_result_n22 == NULL)
      {
        abort();
      }
      hxc_string hxc_l_tmp_class_field_load_result_n23 = (*hxc_l_tmp_load_result_n22).hxc_id;
      bool hxc_l_tmp_string_equality_result_n15 = hxc_l_tmp_class_field_load_result_n21.data == NULL || hxc_l_tmp_class_field_load_result_n23.data == NULL ? hxc_l_tmp_class_field_load_result_n21.data == hxc_l_tmp_class_field_load_result_n23.data : hxc_l_tmp_class_field_load_result_n21.byte_length == hxc_l_tmp_class_field_load_result_n23.byte_length && (hxc_l_tmp_class_field_load_result_n21.byte_length == 0 || memcmp(hxc_l_tmp_class_field_load_result_n21.data, hxc_l_tmp_class_field_load_result_n23.data, hxc_l_tmp_class_field_load_result_n21.byte_length) == 0);
      if (hxc_l_tmp_string_equality_result_n15)
      {
        hxc_l_owned = true;
      }
    }
    if (!!hxc_l_owned)
    {
      continue;
    }
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_tmp_load_result_n27 = hxc_l_reference;
    hxc_l_gc_roots[15] = (const void *)hxc_l_tmp_load_result_n27;
    if (hxc_l_tmp_load_result_n27 == NULL)
    {
      abort();
    }
    hxc_string hxc_l_tmp_class_field_load_result_n28 = (*hxc_l_tmp_load_result_n27).hxc_id;
    hxc_string hxc_l_tmp_call_result_n29 = hxc_caxecraft_content_RuntimeContentPack_kindOf(hxc_l_kinds, hxc_l_tmp_class_field_load_result_n28);
    hxc_l_tmp_string_equality_left_owner_n16 = hxc_l_tmp_call_result_n29;
    bool hxc_l_tmp_string_equality_result_n17 = !(hxc_l_tmp_string_equality_left_owner_n16.data != NULL && (hxc_l_tmp_string_equality_left_owner_n16.byte_length == (hxc_string){ (const uint8_t *)"state", 5, true, NULL }.byte_length && (hxc_l_tmp_string_equality_left_owner_n16.byte_length == 0 || memcmp(hxc_l_tmp_string_equality_left_owner_n16.data, (hxc_string){ (const uint8_t *)"state", 5, true, NULL }.data, hxc_l_tmp_string_equality_left_owner_n16.byte_length) == 0)));
    bool hxc_l_tmp_string_equality_result_result_n32 = hxc_l_tmp_string_equality_result_n17;
    if (hxc_string_release(&hxc_l_tmp_string_equality_left_owner_n16) != HXC_STATUS_OK)
    {
      abort();
    }
    if (!hxc_l_tmp_string_equality_result_result_n32)
    {
      if (hxc_l_reader == NULL)
      {
        abort();
      }
      struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_tmp_load_result_n37 = hxc_l_reference;
      hxc_l_gc_roots[17] = (const void *)hxc_l_tmp_load_result_n37;
      if (hxc_l_tmp_load_result_n37 == NULL)
      {
        abort();
      }
      int32_t hxc_l_tmp_class_field_load_result_n38 = (*hxc_l_tmp_load_result_n37).hxc_line;
      hxc_l_gc_roots[18] = (const void *)hxc_l_reference;
      int32_t hxc_l_tmp_class_field_load_result_n40 = (*hxc_l_reference).hxc_column;
      hxc_string hxc_l_tmp_string_concat_result_n41 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
      if (hxc_string_concat_ref((hxc_string){ (const uint8_t *)"editorObjects.", 14, true, NULL }, hxc_l_stateField, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n41) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_l_tmp_instance_call_argument_2_owner_n19 = (struct hxc_caxecraft_content_RuntimeSchemaErrorKind){ .hxc_tag = hxc_caxecraft_content_RuntimeSchemaErrorKind_SchemaInvalidInvariant, .hxc_payload.hxc_SchemaInvalidInvariant.hxc_path = hxc_l_tmp_string_concat_result_n41 };
      hxc_caxecraft_content_RuntimeSchemaReader_rejectAt(hxc_l_reader, hxc_l_tmp_class_field_load_result_n38, hxc_l_tmp_class_field_load_result_n40, hxc_l_tmp_instance_call_argument_2_owner_n19);
      hxc_enum_7ebbe54d_destroy(&hxc_l_tmp_instance_call_argument_2_owner_n19);
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return false;
    }
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_tmp_load_result_n33 = hxc_l_reference;
    hxc_l_gc_roots[16] = (const void *)hxc_l_tmp_load_result_n33;
    hxc_string hxc_l_tmp_string_concat_result_n34 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_concat_ref((hxc_string){ (const uint8_t *)"editorObjects.", 14, true, NULL }, hxc_l_stateField, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n34) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_static_call_argument_2_owner_n18 = hxc_l_tmp_string_concat_result_n34;
    bool hxc_l_tmp_call_result_n36 = hxc_caxecraft_content_RuntimeContentPack_rejectReference(hxc_l_reader, hxc_l_tmp_load_result_n33, hxc_l_tmp_static_call_argument_2_owner_n18, (hxc_string){ (const uint8_t *)"state", 5, true, NULL }, hxc_l_kinds);
    if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n18) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return hxc_l_tmp_call_result_n36;
  }
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return true;
}

bool hxc_caxecraft_content_RuntimeContentPack_validateEffectOrder(struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_reader, hxc_string hxc_l_path, struct hxc_array_ref *hxc_l_values)
{
  const void *volatile hxc_l_gc_roots[5] = { NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_values;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 5, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_g = 1;
  int32_t hxc_l_tmp_array_length_result_n0;
  if (hxc_array_ref_length(hxc_l_values, &hxc_l_tmp_array_length_result_n0) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_g1 = hxc_l_tmp_array_length_result_n0;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n1 = hxc_l_g;
    if (!(hxc_l_tmp_load_result_n1 < hxc_l_g1))
    {
      break;
    }
    int32_t hxc_l_tmp_increment_load_result_n3 = hxc_l_g;
    hxc_l_g = hxc_i32_add_wrapping(hxc_l_tmp_increment_load_result_n3, 1);
    int32_t hxc_l_index = hxc_l_tmp_increment_load_result_n3;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEffectDefinition *hxc_l_tmp_array_get_result_n5;
    if (hxc_array_ref_get_copy(hxc_l_values, (size_t)hxc_i32_subtract_wrapping(hxc_l_index, 1), &hxc_l_tmp_array_get_result_n5) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_array_get_result_n5;
    hxc_l_gc_roots[2] = (const void *)(hxc_l_tmp_array_get_result_n5 == NULL ? NULL : &hxc_l_tmp_array_get_result_n5->hxc_base);
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEffectDefinition *hxc_l_tmp_array_get_result_n7;
    if (hxc_array_ref_get_copy(hxc_l_values, (size_t)hxc_l_index, &hxc_l_tmp_array_get_result_n7) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[3] = (const void *)hxc_l_tmp_array_get_result_n7;
    hxc_l_gc_roots[4] = (const void *)(hxc_l_tmp_array_get_result_n7 == NULL ? NULL : &hxc_l_tmp_array_get_result_n7->hxc_base);
    bool hxc_l_tmp_call_result_n8 = hxc_caxecraft_content_RuntimeContentPack_validatePair(hxc_l_reader, hxc_l_path, hxc_l_tmp_array_get_result_n5 == NULL ? NULL : &hxc_l_tmp_array_get_result_n5->hxc_base, hxc_l_tmp_array_get_result_n7 == NULL ? NULL : &hxc_l_tmp_array_get_result_n7->hxc_base);
    if (!hxc_l_tmp_call_result_n8)
    {
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return false;
    }
  }
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return true;
}

bool hxc_caxecraft_content_RuntimeContentPack_validateEnemyOrder(struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_reader, hxc_string hxc_l_path, struct hxc_array_ref *hxc_l_values)
{
  const void *volatile hxc_l_gc_roots[5] = { NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_values;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 5, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_g = 1;
  int32_t hxc_l_tmp_array_length_result_n0;
  if (hxc_array_ref_length(hxc_l_values, &hxc_l_tmp_array_length_result_n0) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_g1 = hxc_l_tmp_array_length_result_n0;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n1 = hxc_l_g;
    if (!(hxc_l_tmp_load_result_n1 < hxc_l_g1))
    {
      break;
    }
    int32_t hxc_l_tmp_increment_load_result_n3 = hxc_l_g;
    hxc_l_g = hxc_i32_add_wrapping(hxc_l_tmp_increment_load_result_n3, 1);
    int32_t hxc_l_index = hxc_l_tmp_increment_load_result_n3;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEnemyDefinition *hxc_l_tmp_array_get_result_n5;
    if (hxc_array_ref_get_copy(hxc_l_values, (size_t)hxc_i32_subtract_wrapping(hxc_l_index, 1), &hxc_l_tmp_array_get_result_n5) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_array_get_result_n5;
    hxc_l_gc_roots[2] = (const void *)(hxc_l_tmp_array_get_result_n5 == NULL ? NULL : &hxc_l_tmp_array_get_result_n5->hxc_base);
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEnemyDefinition *hxc_l_tmp_array_get_result_n7;
    if (hxc_array_ref_get_copy(hxc_l_values, (size_t)hxc_l_index, &hxc_l_tmp_array_get_result_n7) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[3] = (const void *)hxc_l_tmp_array_get_result_n7;
    hxc_l_gc_roots[4] = (const void *)(hxc_l_tmp_array_get_result_n7 == NULL ? NULL : &hxc_l_tmp_array_get_result_n7->hxc_base);
    bool hxc_l_tmp_call_result_n8 = hxc_caxecraft_content_RuntimeContentPack_validatePair(hxc_l_reader, hxc_l_path, hxc_l_tmp_array_get_result_n5 == NULL ? NULL : &hxc_l_tmp_array_get_result_n5->hxc_base, hxc_l_tmp_array_get_result_n7 == NULL ? NULL : &hxc_l_tmp_array_get_result_n7->hxc_base);
    if (!hxc_l_tmp_call_result_n8)
    {
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return false;
    }
  }
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return true;
}

bool hxc_caxecraft_content_RuntimeContentPack_validateFluidOrder(struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_reader, hxc_string hxc_l_path, struct hxc_array_ref *hxc_l_values)
{
  const void *volatile hxc_l_gc_roots[5] = { NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_values;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 5, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_g = 1;
  int32_t hxc_l_tmp_array_length_result_n0;
  if (hxc_array_ref_length(hxc_l_values, &hxc_l_tmp_array_length_result_n0) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_g1 = hxc_l_tmp_array_length_result_n0;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n1 = hxc_l_g;
    if (!(hxc_l_tmp_load_result_n1 < hxc_l_g1))
    {
      break;
    }
    int32_t hxc_l_tmp_increment_load_result_n3 = hxc_l_g;
    hxc_l_g = hxc_i32_add_wrapping(hxc_l_tmp_increment_load_result_n3, 1);
    int32_t hxc_l_index = hxc_l_tmp_increment_load_result_n3;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeFluidDefinition *hxc_l_tmp_array_get_result_n5;
    if (hxc_array_ref_get_copy(hxc_l_values, (size_t)hxc_i32_subtract_wrapping(hxc_l_index, 1), &hxc_l_tmp_array_get_result_n5) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_array_get_result_n5;
    hxc_l_gc_roots[2] = (const void *)(hxc_l_tmp_array_get_result_n5 == NULL ? NULL : &hxc_l_tmp_array_get_result_n5->hxc_base);
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeFluidDefinition *hxc_l_tmp_array_get_result_n7;
    if (hxc_array_ref_get_copy(hxc_l_values, (size_t)hxc_l_index, &hxc_l_tmp_array_get_result_n7) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[3] = (const void *)hxc_l_tmp_array_get_result_n7;
    hxc_l_gc_roots[4] = (const void *)(hxc_l_tmp_array_get_result_n7 == NULL ? NULL : &hxc_l_tmp_array_get_result_n7->hxc_base);
    bool hxc_l_tmp_call_result_n8 = hxc_caxecraft_content_RuntimeContentPack_validatePair(hxc_l_reader, hxc_l_path, hxc_l_tmp_array_get_result_n5 == NULL ? NULL : &hxc_l_tmp_array_get_result_n5->hxc_base, hxc_l_tmp_array_get_result_n7 == NULL ? NULL : &hxc_l_tmp_array_get_result_n7->hxc_base);
    if (!hxc_l_tmp_call_result_n8)
    {
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return false;
    }
  }
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return true;
}

bool hxc_caxecraft_content_RuntimeContentPack_validateItemOrder(struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_reader, hxc_string hxc_l_path, struct hxc_array_ref *hxc_l_values)
{
  const void *volatile hxc_l_gc_roots[5] = { NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_values;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 5, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_g = 1;
  int32_t hxc_l_tmp_array_length_result_n0;
  if (hxc_array_ref_length(hxc_l_values, &hxc_l_tmp_array_length_result_n0) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_g1 = hxc_l_tmp_array_length_result_n0;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n1 = hxc_l_g;
    if (!(hxc_l_tmp_load_result_n1 < hxc_l_g1))
    {
      break;
    }
    int32_t hxc_l_tmp_increment_load_result_n3 = hxc_l_g;
    hxc_l_g = hxc_i32_add_wrapping(hxc_l_tmp_increment_load_result_n3, 1);
    int32_t hxc_l_index = hxc_l_tmp_increment_load_result_n3;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeItemDefinition *hxc_l_tmp_array_get_result_n5;
    if (hxc_array_ref_get_copy(hxc_l_values, (size_t)hxc_i32_subtract_wrapping(hxc_l_index, 1), &hxc_l_tmp_array_get_result_n5) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_array_get_result_n5;
    hxc_l_gc_roots[2] = (const void *)(hxc_l_tmp_array_get_result_n5 == NULL ? NULL : &hxc_l_tmp_array_get_result_n5->hxc_base);
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeItemDefinition *hxc_l_tmp_array_get_result_n7;
    if (hxc_array_ref_get_copy(hxc_l_values, (size_t)hxc_l_index, &hxc_l_tmp_array_get_result_n7) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[3] = (const void *)hxc_l_tmp_array_get_result_n7;
    hxc_l_gc_roots[4] = (const void *)(hxc_l_tmp_array_get_result_n7 == NULL ? NULL : &hxc_l_tmp_array_get_result_n7->hxc_base);
    bool hxc_l_tmp_call_result_n8 = hxc_caxecraft_content_RuntimeContentPack_validatePair(hxc_l_reader, hxc_l_path, hxc_l_tmp_array_get_result_n5 == NULL ? NULL : &hxc_l_tmp_array_get_result_n5->hxc_base, hxc_l_tmp_array_get_result_n7 == NULL ? NULL : &hxc_l_tmp_array_get_result_n7->hxc_base);
    if (!hxc_l_tmp_call_result_n8)
    {
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return false;
    }
  }
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return true;
}

bool hxc_caxecraft_content_RuntimeContentPack_validateNpcOrder(struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_reader, hxc_string hxc_l_path, struct hxc_array_ref *hxc_l_values)
{
  const void *volatile hxc_l_gc_roots[5] = { NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_values;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 5, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_g = 1;
  int32_t hxc_l_tmp_array_length_result_n0;
  if (hxc_array_ref_length(hxc_l_values, &hxc_l_tmp_array_length_result_n0) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_g1 = hxc_l_tmp_array_length_result_n0;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n1 = hxc_l_g;
    if (!(hxc_l_tmp_load_result_n1 < hxc_l_g1))
    {
      break;
    }
    int32_t hxc_l_tmp_increment_load_result_n3 = hxc_l_g;
    hxc_l_g = hxc_i32_add_wrapping(hxc_l_tmp_increment_load_result_n3, 1);
    int32_t hxc_l_index = hxc_l_tmp_increment_load_result_n3;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeNpcDefinition *hxc_l_tmp_array_get_result_n5;
    if (hxc_array_ref_get_copy(hxc_l_values, (size_t)hxc_i32_subtract_wrapping(hxc_l_index, 1), &hxc_l_tmp_array_get_result_n5) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_array_get_result_n5;
    hxc_l_gc_roots[2] = (const void *)(hxc_l_tmp_array_get_result_n5 == NULL ? NULL : &hxc_l_tmp_array_get_result_n5->hxc_base);
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeNpcDefinition *hxc_l_tmp_array_get_result_n7;
    if (hxc_array_ref_get_copy(hxc_l_values, (size_t)hxc_l_index, &hxc_l_tmp_array_get_result_n7) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[3] = (const void *)hxc_l_tmp_array_get_result_n7;
    hxc_l_gc_roots[4] = (const void *)(hxc_l_tmp_array_get_result_n7 == NULL ? NULL : &hxc_l_tmp_array_get_result_n7->hxc_base);
    bool hxc_l_tmp_call_result_n8 = hxc_caxecraft_content_RuntimeContentPack_validatePair(hxc_l_reader, hxc_l_path, hxc_l_tmp_array_get_result_n5 == NULL ? NULL : &hxc_l_tmp_array_get_result_n5->hxc_base, hxc_l_tmp_array_get_result_n7 == NULL ? NULL : &hxc_l_tmp_array_get_result_n7->hxc_base);
    if (!hxc_l_tmp_call_result_n8)
    {
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return false;
    }
  }
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return true;
}

bool hxc_caxecraft_content_RuntimeContentPack_validateOrder(struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_reader, struct hxc_caxecraft_content_ContentJsonNode *hxc_l_node, hxc_string hxc_l_path, struct hxc_array_ref *hxc_l_values)
{
  const void *volatile hxc_l_gc_roots[4] = { NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_node;
  hxc_l_gc_roots[1] = (const void *)hxc_l_values;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 4, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_g = 1;
  int32_t hxc_l_tmp_array_length_result_n0;
  if (hxc_array_ref_length(hxc_l_values, &hxc_l_tmp_array_length_result_n0) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_g1 = hxc_l_tmp_array_length_result_n0;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n1 = hxc_l_g;
    if (!(hxc_l_tmp_load_result_n1 < hxc_l_g1))
    {
      break;
    }
    int32_t hxc_l_tmp_increment_load_result_n3 = hxc_l_g;
    hxc_l_g = hxc_i32_add_wrapping(hxc_l_tmp_increment_load_result_n3, 1);
    int32_t hxc_l_index = hxc_l_tmp_increment_load_result_n3;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeLocatedId *hxc_l_tmp_array_get_result_n5;
    if (hxc_array_ref_get_copy(hxc_l_values, (size_t)hxc_i32_subtract_wrapping(hxc_l_index, 1), &hxc_l_tmp_array_get_result_n5) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[2] = (const void *)hxc_l_tmp_array_get_result_n5;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeLocatedId *hxc_l_tmp_array_get_result_n7;
    if (hxc_array_ref_get_copy(hxc_l_values, (size_t)hxc_l_index, &hxc_l_tmp_array_get_result_n7) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[3] = (const void *)hxc_l_tmp_array_get_result_n7;
    bool hxc_l_tmp_call_result_n8 = hxc_caxecraft_content_RuntimeContentPack_validatePair(hxc_l_reader, hxc_l_path, hxc_l_tmp_array_get_result_n5, hxc_l_tmp_array_get_result_n7);
    if (!hxc_l_tmp_call_result_n8)
    {
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return false;
    }
  }
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return true;
}

bool hxc_caxecraft_content_RuntimeContentPack_validatePack(struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_reader, struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_airReference, struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_defaultAquaticReference, struct hxc_array_ref *hxc_l_features, struct hxc_array_ref *hxc_l_blocks, struct hxc_array_ref *hxc_l_fluids, struct hxc_array_ref *hxc_l_aquatic, struct hxc_array_ref *hxc_l_items, struct hxc_array_ref *hxc_l_npcs, struct hxc_array_ref *hxc_l_enemies, struct hxc_array_ref *hxc_l_drops, struct hxc_array_ref *hxc_l_effects, struct hxc_array_ref *hxc_l_editorObjects, struct hxc_array_ref *hxc_l_statefulObjects, struct hxc_array_ref *hxc_l_states)
{
  const void *volatile hxc_l_gc_roots[214] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_airReference;
  hxc_l_gc_roots[1] = (const void *)hxc_l_defaultAquaticReference;
  hxc_l_gc_roots[2] = (const void *)hxc_l_features;
  hxc_l_gc_roots[3] = (const void *)hxc_l_blocks;
  hxc_l_gc_roots[4] = (const void *)hxc_l_fluids;
  hxc_l_gc_roots[5] = (const void *)hxc_l_aquatic;
  hxc_l_gc_roots[6] = (const void *)hxc_l_items;
  hxc_l_gc_roots[7] = (const void *)hxc_l_npcs;
  hxc_l_gc_roots[8] = (const void *)hxc_l_enemies;
  hxc_l_gc_roots[9] = (const void *)hxc_l_drops;
  hxc_l_gc_roots[10] = (const void *)hxc_l_effects;
  hxc_l_gc_roots[11] = (const void *)hxc_l_editorObjects;
  hxc_l_gc_roots[12] = (const void *)hxc_l_statefulObjects;
  hxc_l_gc_roots[13] = (const void *)hxc_l_states;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 214, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  struct hxc_caxecraft_content_RuntimeSchemaErrorKind hxc_l_tmp_instance_call_argument_2_owner_n46 = { 0 };
  hxc_string hxc_l_tmp_enum_payload_0_owner_n47 = { 0 };
  hxc_string hxc_l_tmp_enum_payload_1_owner_n48 = { 0 };
  hxc_string hxc_l_tmp_enum_payload_2_owner_n49 = { 0 };
  struct hxc_caxecraft_content_RuntimeSchemaErrorKind hxc_l_tmp_instance_call_argument_2_owner_n50 = { 0 };
  hxc_string hxc_l_tmp_enum_payload_0_owner_n55 = { 0 };
  struct hxc_caxecraft_content_RuntimeSchemaErrorKind hxc_l_tmp_instance_call_argument_2_owner_n56 = { 0 };
  hxc_string hxc_l_tmp_string_equality_left_owner_n57 = { 0 };
  hxc_string hxc_l_tmp_string_equality_left_owner_n63 = { 0 };
  hxc_string hxc_l_tmp_string_equality_left_owner_n70 = { 0 };
  hxc_string hxc_l_tmp_string_equality_left_owner_n75 = { 0 };
  hxc_string hxc_l_tmp_enum_payload_0_owner_n81 = { 0 };
  struct hxc_caxecraft_content_RuntimeSchemaErrorKind hxc_l_tmp_instance_call_argument_2_owner_n82 = { 0 };
  hxc_string hxc_l_tmp_string_equality_left_owner_n85 = { 0 };
  hxc_string hxc_l_tmp_string_equality_left_owner_n93 = { 0 };
  struct hxc_array_ref *hxc_l_tmp_array_create_result_n0 = NULL;
  if (hxc_gc_allocate(&hxc_program_gc, &hxc_array_b828e297_descriptor, (void **)&hxc_l_tmp_array_create_result_n0) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_array_ref_init_in_place(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeKindId *), _Alignof(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeKindId *), NULL, NULL, NULL, NULL }, hxc_l_tmp_array_create_result_n0) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_gc_roots[14] = (const void *)hxc_l_tmp_array_create_result_n0;
  struct hxc_array_ref *hxc_l_kinds = hxc_l_tmp_array_create_result_n0;
  int32_t hxc_l_g_h49a3f22fc4e9 = 0;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n1 = hxc_l_g_h49a3f22fc4e9;
    int32_t hxc_l_tmp_array_length_result_n2;
    if (hxc_array_ref_length(hxc_l_features, &hxc_l_tmp_array_length_result_n2) != HXC_STATUS_OK)
    {
      abort();
    }
    if (!(hxc_l_tmp_load_result_n1 < hxc_l_tmp_array_length_result_n2))
    {
      break;
    }
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeLocatedId *hxc_l_tmp_array_get_result_n4;
    if (hxc_array_ref_get_copy(hxc_l_features, (size_t)hxc_l_g_h49a3f22fc4e9, &hxc_l_tmp_array_get_result_n4) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[15] = (const void *)hxc_l_tmp_array_get_result_n4;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeLocatedId *hxc_l_entry_h30e6d89a5971 = hxc_l_tmp_array_get_result_n4;
    hxc_l_g_h49a3f22fc4e9 = hxc_i32_add_wrapping(hxc_l_g_h49a3f22fc4e9, 1);
    struct hxc_array_ref *hxc_l_tmp_load_result_n6 = hxc_l_kinds;
    hxc_l_gc_roots[16] = (const void *)hxc_l_tmp_load_result_n6;
    hxc_l_gc_roots[17] = (const void *)hxc_l_entry_h30e6d89a5971;
    bool hxc_l_tmp_call_result_n8 = hxc_caxecraft_content_RuntimeContentPack_addKind(hxc_l_reader, hxc_l_tmp_load_result_n6, hxc_l_entry_h30e6d89a5971, (hxc_string){ (const uint8_t *)"feature", 7, true, NULL });
    if (!hxc_l_tmp_call_result_n8)
    {
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return false;
    }
  }
  int32_t hxc_l_g_h5658aceb9a0c = 0;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n9 = hxc_l_g_h5658aceb9a0c;
    int32_t hxc_l_tmp_array_length_result_n10;
    if (hxc_array_ref_length(hxc_l_blocks, &hxc_l_tmp_array_length_result_n10) != HXC_STATUS_OK)
    {
      abort();
    }
    if (!(hxc_l_tmp_load_result_n9 < hxc_l_tmp_array_length_result_n10))
    {
      break;
    }
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeBlockDefinition *hxc_l_tmp_array_get_result_n12;
    if (hxc_array_ref_get_copy(hxc_l_blocks, (size_t)hxc_l_g_h5658aceb9a0c, &hxc_l_tmp_array_get_result_n12) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[18] = (const void *)hxc_l_tmp_array_get_result_n12;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeBlockDefinition *hxc_l_entry_hd56b0642fdaf = hxc_l_tmp_array_get_result_n12;
    hxc_l_g_h5658aceb9a0c = hxc_i32_add_wrapping(hxc_l_g_h5658aceb9a0c, 1);
    struct hxc_array_ref *hxc_l_tmp_load_result_n14 = hxc_l_kinds;
    hxc_l_gc_roots[19] = (const void *)hxc_l_tmp_load_result_n14;
    hxc_l_gc_roots[20] = (const void *)hxc_l_entry_hd56b0642fdaf;
    hxc_l_gc_roots[21] = (const void *)(hxc_l_entry_hd56b0642fdaf == NULL ? NULL : &hxc_l_entry_hd56b0642fdaf->hxc_base);
    bool hxc_l_tmp_call_result_n16 = hxc_caxecraft_content_RuntimeContentPack_addKind(hxc_l_reader, hxc_l_tmp_load_result_n14, hxc_l_entry_hd56b0642fdaf == NULL ? NULL : &hxc_l_entry_hd56b0642fdaf->hxc_base, (hxc_string){ (const uint8_t *)"block", 5, true, NULL });
    if (!hxc_l_tmp_call_result_n16)
    {
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return false;
    }
  }
  int32_t hxc_l_g_h2ede05e7bcc1 = 0;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n17 = hxc_l_g_h2ede05e7bcc1;
    int32_t hxc_l_tmp_array_length_result_n18;
    if (hxc_array_ref_length(hxc_l_fluids, &hxc_l_tmp_array_length_result_n18) != HXC_STATUS_OK)
    {
      abort();
    }
    if (!(hxc_l_tmp_load_result_n17 < hxc_l_tmp_array_length_result_n18))
    {
      break;
    }
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeFluidDefinition *hxc_l_tmp_array_get_result_n20;
    if (hxc_array_ref_get_copy(hxc_l_fluids, (size_t)hxc_l_g_h2ede05e7bcc1, &hxc_l_tmp_array_get_result_n20) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[22] = (const void *)hxc_l_tmp_array_get_result_n20;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeFluidDefinition *hxc_l_entry_h6b4126282b35 = hxc_l_tmp_array_get_result_n20;
    hxc_l_g_h2ede05e7bcc1 = hxc_i32_add_wrapping(hxc_l_g_h2ede05e7bcc1, 1);
    struct hxc_array_ref *hxc_l_tmp_load_result_n22 = hxc_l_kinds;
    hxc_l_gc_roots[23] = (const void *)hxc_l_tmp_load_result_n22;
    hxc_l_gc_roots[24] = (const void *)hxc_l_entry_h6b4126282b35;
    hxc_l_gc_roots[25] = (const void *)(hxc_l_entry_h6b4126282b35 == NULL ? NULL : &hxc_l_entry_h6b4126282b35->hxc_base);
    bool hxc_l_tmp_call_result_n24 = hxc_caxecraft_content_RuntimeContentPack_addKind(hxc_l_reader, hxc_l_tmp_load_result_n22, hxc_l_entry_h6b4126282b35 == NULL ? NULL : &hxc_l_entry_h6b4126282b35->hxc_base, (hxc_string){ (const uint8_t *)"fluid", 5, true, NULL });
    if (!hxc_l_tmp_call_result_n24)
    {
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return false;
    }
  }
  int32_t hxc_l_g_h3e6d49bddbd4 = 0;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n25 = hxc_l_g_h3e6d49bddbd4;
    int32_t hxc_l_tmp_array_length_result_n26;
    if (hxc_array_ref_length(hxc_l_aquatic, &hxc_l_tmp_array_length_result_n26) != HXC_STATUS_OK)
    {
      abort();
    }
    if (!(hxc_l_tmp_load_result_n25 < hxc_l_tmp_array_length_result_n26))
    {
      break;
    }
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeAquaticDefinition *hxc_l_tmp_array_get_result_n28;
    if (hxc_array_ref_get_copy(hxc_l_aquatic, (size_t)hxc_l_g_h3e6d49bddbd4, &hxc_l_tmp_array_get_result_n28) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[26] = (const void *)hxc_l_tmp_array_get_result_n28;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeAquaticDefinition *hxc_l_entry_hd3246957ea93 = hxc_l_tmp_array_get_result_n28;
    hxc_l_g_h3e6d49bddbd4 = hxc_i32_add_wrapping(hxc_l_g_h3e6d49bddbd4, 1);
    struct hxc_array_ref *hxc_l_tmp_load_result_n30 = hxc_l_kinds;
    hxc_l_gc_roots[27] = (const void *)hxc_l_tmp_load_result_n30;
    hxc_l_gc_roots[28] = (const void *)hxc_l_entry_hd3246957ea93;
    hxc_l_gc_roots[29] = (const void *)(hxc_l_entry_hd3246957ea93 == NULL ? NULL : &hxc_l_entry_hd3246957ea93->hxc_base);
    bool hxc_l_tmp_call_result_n32 = hxc_caxecraft_content_RuntimeContentPack_addKind(hxc_l_reader, hxc_l_tmp_load_result_n30, hxc_l_entry_hd3246957ea93 == NULL ? NULL : &hxc_l_entry_hd3246957ea93->hxc_base, (hxc_string){ (const uint8_t *)"aquatic profile", 15, true, NULL });
    if (!hxc_l_tmp_call_result_n32)
    {
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return false;
    }
  }
  int32_t hxc_l_g_h63d60cb23168 = 0;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n33 = hxc_l_g_h63d60cb23168;
    int32_t hxc_l_tmp_array_length_result_n34;
    if (hxc_array_ref_length(hxc_l_items, &hxc_l_tmp_array_length_result_n34) != HXC_STATUS_OK)
    {
      abort();
    }
    if (!(hxc_l_tmp_load_result_n33 < hxc_l_tmp_array_length_result_n34))
    {
      break;
    }
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeItemDefinition *hxc_l_tmp_array_get_result_n36;
    if (hxc_array_ref_get_copy(hxc_l_items, (size_t)hxc_l_g_h63d60cb23168, &hxc_l_tmp_array_get_result_n36) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[30] = (const void *)hxc_l_tmp_array_get_result_n36;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeItemDefinition *hxc_l_entry_h7470db30f1dc = hxc_l_tmp_array_get_result_n36;
    hxc_l_g_h63d60cb23168 = hxc_i32_add_wrapping(hxc_l_g_h63d60cb23168, 1);
    struct hxc_array_ref *hxc_l_tmp_load_result_n38 = hxc_l_kinds;
    hxc_l_gc_roots[31] = (const void *)hxc_l_tmp_load_result_n38;
    hxc_l_gc_roots[32] = (const void *)hxc_l_entry_h7470db30f1dc;
    hxc_l_gc_roots[33] = (const void *)(hxc_l_entry_h7470db30f1dc == NULL ? NULL : &hxc_l_entry_h7470db30f1dc->hxc_base);
    bool hxc_l_tmp_call_result_n40 = hxc_caxecraft_content_RuntimeContentPack_addKind(hxc_l_reader, hxc_l_tmp_load_result_n38, hxc_l_entry_h7470db30f1dc == NULL ? NULL : &hxc_l_entry_h7470db30f1dc->hxc_base, (hxc_string){ (const uint8_t *)"item", 4, true, NULL });
    if (!hxc_l_tmp_call_result_n40)
    {
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return false;
    }
  }
  int32_t hxc_l_g_hddd8093b36a8 = 0;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n41 = hxc_l_g_hddd8093b36a8;
    int32_t hxc_l_tmp_array_length_result_n42;
    if (hxc_array_ref_length(hxc_l_npcs, &hxc_l_tmp_array_length_result_n42) != HXC_STATUS_OK)
    {
      abort();
    }
    if (!(hxc_l_tmp_load_result_n41 < hxc_l_tmp_array_length_result_n42))
    {
      break;
    }
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeNpcDefinition *hxc_l_tmp_array_get_result_n44;
    if (hxc_array_ref_get_copy(hxc_l_npcs, (size_t)hxc_l_g_hddd8093b36a8, &hxc_l_tmp_array_get_result_n44) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[34] = (const void *)hxc_l_tmp_array_get_result_n44;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeNpcDefinition *hxc_l_entry_hdae9c9fd24fe = hxc_l_tmp_array_get_result_n44;
    hxc_l_g_hddd8093b36a8 = hxc_i32_add_wrapping(hxc_l_g_hddd8093b36a8, 1);
    struct hxc_array_ref *hxc_l_tmp_load_result_n46 = hxc_l_kinds;
    hxc_l_gc_roots[35] = (const void *)hxc_l_tmp_load_result_n46;
    hxc_l_gc_roots[36] = (const void *)hxc_l_entry_hdae9c9fd24fe;
    hxc_l_gc_roots[37] = (const void *)(hxc_l_entry_hdae9c9fd24fe == NULL ? NULL : &hxc_l_entry_hdae9c9fd24fe->hxc_base);
    bool hxc_l_tmp_call_result_n48 = hxc_caxecraft_content_RuntimeContentPack_addKind(hxc_l_reader, hxc_l_tmp_load_result_n46, hxc_l_entry_hdae9c9fd24fe == NULL ? NULL : &hxc_l_entry_hdae9c9fd24fe->hxc_base, (hxc_string){ (const uint8_t *)"npc", 3, true, NULL });
    if (!hxc_l_tmp_call_result_n48)
    {
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return false;
    }
  }
  int32_t hxc_l_g_h828d88c87e26 = 0;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n49 = hxc_l_g_h828d88c87e26;
    int32_t hxc_l_tmp_array_length_result_n50;
    if (hxc_array_ref_length(hxc_l_enemies, &hxc_l_tmp_array_length_result_n50) != HXC_STATUS_OK)
    {
      abort();
    }
    if (!(hxc_l_tmp_load_result_n49 < hxc_l_tmp_array_length_result_n50))
    {
      break;
    }
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEnemyDefinition *hxc_l_tmp_array_get_result_n52;
    if (hxc_array_ref_get_copy(hxc_l_enemies, (size_t)hxc_l_g_h828d88c87e26, &hxc_l_tmp_array_get_result_n52) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[38] = (const void *)hxc_l_tmp_array_get_result_n52;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEnemyDefinition *hxc_l_entry_h4943137b8f44 = hxc_l_tmp_array_get_result_n52;
    hxc_l_g_h828d88c87e26 = hxc_i32_add_wrapping(hxc_l_g_h828d88c87e26, 1);
    struct hxc_array_ref *hxc_l_tmp_load_result_n54 = hxc_l_kinds;
    hxc_l_gc_roots[39] = (const void *)hxc_l_tmp_load_result_n54;
    hxc_l_gc_roots[40] = (const void *)hxc_l_entry_h4943137b8f44;
    hxc_l_gc_roots[41] = (const void *)(hxc_l_entry_h4943137b8f44 == NULL ? NULL : &hxc_l_entry_h4943137b8f44->hxc_base);
    bool hxc_l_tmp_call_result_n56 = hxc_caxecraft_content_RuntimeContentPack_addKind(hxc_l_reader, hxc_l_tmp_load_result_n54, hxc_l_entry_h4943137b8f44 == NULL ? NULL : &hxc_l_entry_h4943137b8f44->hxc_base, (hxc_string){ (const uint8_t *)"enemy", 5, true, NULL });
    if (!hxc_l_tmp_call_result_n56)
    {
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return false;
    }
  }
  int32_t hxc_l_g_h7efb2b077537 = 0;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n57 = hxc_l_g_h7efb2b077537;
    int32_t hxc_l_tmp_array_length_result_n58;
    if (hxc_array_ref_length(hxc_l_drops, &hxc_l_tmp_array_length_result_n58) != HXC_STATUS_OK)
    {
      abort();
    }
    if (!(hxc_l_tmp_load_result_n57 < hxc_l_tmp_array_length_result_n58))
    {
      break;
    }
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeDropDefinition *hxc_l_tmp_array_get_result_n60;
    if (hxc_array_ref_get_copy(hxc_l_drops, (size_t)hxc_l_g_h7efb2b077537, &hxc_l_tmp_array_get_result_n60) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[42] = (const void *)hxc_l_tmp_array_get_result_n60;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeDropDefinition *hxc_l_entry_h14c1d5ef6f50 = hxc_l_tmp_array_get_result_n60;
    hxc_l_g_h7efb2b077537 = hxc_i32_add_wrapping(hxc_l_g_h7efb2b077537, 1);
    struct hxc_array_ref *hxc_l_tmp_load_result_n62 = hxc_l_kinds;
    hxc_l_gc_roots[43] = (const void *)hxc_l_tmp_load_result_n62;
    hxc_l_gc_roots[44] = (const void *)hxc_l_entry_h14c1d5ef6f50;
    hxc_l_gc_roots[45] = (const void *)(hxc_l_entry_h14c1d5ef6f50 == NULL ? NULL : &hxc_l_entry_h14c1d5ef6f50->hxc_base);
    bool hxc_l_tmp_call_result_n64 = hxc_caxecraft_content_RuntimeContentPack_addKind(hxc_l_reader, hxc_l_tmp_load_result_n62, hxc_l_entry_h14c1d5ef6f50 == NULL ? NULL : &hxc_l_entry_h14c1d5ef6f50->hxc_base, (hxc_string){ (const uint8_t *)"drop", 4, true, NULL });
    if (!hxc_l_tmp_call_result_n64)
    {
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return false;
    }
  }
  int32_t hxc_l_g_he06e8d244c33 = 0;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n65 = hxc_l_g_he06e8d244c33;
    int32_t hxc_l_tmp_array_length_result_n66;
    if (hxc_array_ref_length(hxc_l_effects, &hxc_l_tmp_array_length_result_n66) != HXC_STATUS_OK)
    {
      abort();
    }
    if (!(hxc_l_tmp_load_result_n65 < hxc_l_tmp_array_length_result_n66))
    {
      break;
    }
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEffectDefinition *hxc_l_tmp_array_get_result_n68;
    if (hxc_array_ref_get_copy(hxc_l_effects, (size_t)hxc_l_g_he06e8d244c33, &hxc_l_tmp_array_get_result_n68) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[46] = (const void *)hxc_l_tmp_array_get_result_n68;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEffectDefinition *hxc_l_entry_h6afe8d558fd7 = hxc_l_tmp_array_get_result_n68;
    hxc_l_g_he06e8d244c33 = hxc_i32_add_wrapping(hxc_l_g_he06e8d244c33, 1);
    struct hxc_array_ref *hxc_l_tmp_load_result_n70 = hxc_l_kinds;
    hxc_l_gc_roots[47] = (const void *)hxc_l_tmp_load_result_n70;
    hxc_l_gc_roots[48] = (const void *)hxc_l_entry_h6afe8d558fd7;
    hxc_l_gc_roots[49] = (const void *)(hxc_l_entry_h6afe8d558fd7 == NULL ? NULL : &hxc_l_entry_h6afe8d558fd7->hxc_base);
    bool hxc_l_tmp_call_result_n72 = hxc_caxecraft_content_RuntimeContentPack_addKind(hxc_l_reader, hxc_l_tmp_load_result_n70, hxc_l_entry_h6afe8d558fd7 == NULL ? NULL : &hxc_l_entry_h6afe8d558fd7->hxc_base, (hxc_string){ (const uint8_t *)"effect", 6, true, NULL });
    if (!hxc_l_tmp_call_result_n72)
    {
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return false;
    }
  }
  int32_t hxc_l_g_h62e47da6a64e = 0;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n73 = hxc_l_g_h62e47da6a64e;
    int32_t hxc_l_tmp_array_length_result_n74;
    if (hxc_array_ref_length(hxc_l_statefulObjects, &hxc_l_tmp_array_length_result_n74) != HXC_STATUS_OK)
    {
      abort();
    }
    if (!(hxc_l_tmp_load_result_n73 < hxc_l_tmp_array_length_result_n74))
    {
      break;
    }
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectDefinition *hxc_l_tmp_array_get_result_n76;
    if (hxc_array_ref_get_copy(hxc_l_statefulObjects, (size_t)hxc_l_g_h62e47da6a64e, &hxc_l_tmp_array_get_result_n76) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[50] = (const void *)hxc_l_tmp_array_get_result_n76;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectDefinition *hxc_l_entry_hdae4934d4851 = hxc_l_tmp_array_get_result_n76;
    hxc_l_g_h62e47da6a64e = hxc_i32_add_wrapping(hxc_l_g_h62e47da6a64e, 1);
    struct hxc_array_ref *hxc_l_tmp_load_result_n78 = hxc_l_kinds;
    hxc_l_gc_roots[51] = (const void *)hxc_l_tmp_load_result_n78;
    hxc_l_gc_roots[52] = (const void *)hxc_l_entry_hdae4934d4851;
    hxc_l_gc_roots[53] = (const void *)(hxc_l_entry_hdae4934d4851 == NULL ? NULL : &hxc_l_entry_hdae4934d4851->hxc_base);
    bool hxc_l_tmp_call_result_n80 = hxc_caxecraft_content_RuntimeContentPack_addKind(hxc_l_reader, hxc_l_tmp_load_result_n78, hxc_l_entry_hdae4934d4851 == NULL ? NULL : &hxc_l_entry_hdae4934d4851->hxc_base, (hxc_string){ (const uint8_t *)"stateful object", 15, true, NULL });
    if (!hxc_l_tmp_call_result_n80)
    {
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return false;
    }
  }
  int32_t hxc_l_g_h39a4eddb4d62 = 0;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n81 = hxc_l_g_h39a4eddb4d62;
    int32_t hxc_l_tmp_array_length_result_n82;
    if (hxc_array_ref_length(hxc_l_states, &hxc_l_tmp_array_length_result_n82) != HXC_STATUS_OK)
    {
      abort();
    }
    if (!(hxc_l_tmp_load_result_n81 < hxc_l_tmp_array_length_result_n82))
    {
      break;
    }
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeLocatedId *hxc_l_tmp_array_get_result_n84;
    if (hxc_array_ref_get_copy(hxc_l_states, (size_t)hxc_l_g_h39a4eddb4d62, &hxc_l_tmp_array_get_result_n84) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[54] = (const void *)hxc_l_tmp_array_get_result_n84;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeLocatedId *hxc_l_entry_h5985186f8eca = hxc_l_tmp_array_get_result_n84;
    hxc_l_g_h39a4eddb4d62 = hxc_i32_add_wrapping(hxc_l_g_h39a4eddb4d62, 1);
    struct hxc_array_ref *hxc_l_tmp_load_result_n86 = hxc_l_kinds;
    hxc_l_gc_roots[55] = (const void *)hxc_l_tmp_load_result_n86;
    hxc_l_gc_roots[56] = (const void *)hxc_l_entry_h5985186f8eca;
    bool hxc_l_tmp_call_result_n88 = hxc_caxecraft_content_RuntimeContentPack_addKind(hxc_l_reader, hxc_l_tmp_load_result_n86, hxc_l_entry_h5985186f8eca, (hxc_string){ (const uint8_t *)"state", 5, true, NULL });
    if (!hxc_l_tmp_call_result_n88)
    {
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return false;
    }
  }
  hxc_l_gc_roots[57] = (const void *)NULL;
  struct hxc_caxecraft_content_RuntimeContentPack_RuntimeBlockDefinition *hxc_l_air = NULL;
  int32_t hxc_l_passable = 0;
  int32_t hxc_l_g_haddaf57b85c2 = 0;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n89 = hxc_l_g_haddaf57b85c2;
    int32_t hxc_l_tmp_array_length_result_n90;
    if (hxc_array_ref_length(hxc_l_blocks, &hxc_l_tmp_array_length_result_n90) != HXC_STATUS_OK)
    {
      abort();
    }
    if (!(hxc_l_tmp_load_result_n89 < hxc_l_tmp_array_length_result_n90))
    {
      break;
    }
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeBlockDefinition *hxc_l_tmp_array_get_result_n92;
    if (hxc_array_ref_get_copy(hxc_l_blocks, (size_t)hxc_l_g_haddaf57b85c2, &hxc_l_tmp_array_get_result_n92) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[58] = (const void *)hxc_l_tmp_array_get_result_n92;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeBlockDefinition *hxc_l_block_hf325f730271f = hxc_l_tmp_array_get_result_n92;
    hxc_l_g_haddaf57b85c2 = hxc_i32_add_wrapping(hxc_l_g_haddaf57b85c2, 1);
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeBlockDefinition *hxc_l_tmp_load_result_n94 = hxc_l_block_hf325f730271f;
    hxc_l_gc_roots[59] = (const void *)hxc_l_tmp_load_result_n94;
    if (hxc_l_tmp_load_result_n94 == NULL)
    {
      abort();
    }
    hxc_string hxc_l_tmp_class_field_load_result_n95 = (*hxc_l_tmp_load_result_n94).hxc_base.hxc_id;
    if (hxc_l_airReference == NULL)
    {
      abort();
    }
    hxc_string hxc_l_tmp_class_field_load_result_n96 = (*hxc_l_airReference).hxc_id;
    bool hxc_l_tmp_string_equality_result_n42 = hxc_l_tmp_class_field_load_result_n95.data == NULL || hxc_l_tmp_class_field_load_result_n96.data == NULL ? hxc_l_tmp_class_field_load_result_n95.data == hxc_l_tmp_class_field_load_result_n96.data : hxc_l_tmp_class_field_load_result_n95.byte_length == hxc_l_tmp_class_field_load_result_n96.byte_length && (hxc_l_tmp_class_field_load_result_n95.byte_length == 0 || memcmp(hxc_l_tmp_class_field_load_result_n95.data, hxc_l_tmp_class_field_load_result_n96.data, hxc_l_tmp_class_field_load_result_n95.byte_length) == 0);
    if (hxc_l_tmp_string_equality_result_n42)
    {
      hxc_l_gc_roots[62] = (const void *)hxc_l_block_hf325f730271f;
      hxc_l_air = hxc_l_block_hf325f730271f;
    }
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeBlockDefinition *hxc_l_tmp_load_result_n100 = hxc_l_block_hf325f730271f;
    hxc_l_gc_roots[63] = (const void *)hxc_l_tmp_load_result_n100;
    if (hxc_l_tmp_load_result_n100 == NULL)
    {
      abort();
    }
    bool hxc_l_tmp_class_field_load_result_n101 = (*hxc_l_tmp_load_result_n100).hxc_passable;
    if (hxc_l_tmp_class_field_load_result_n101)
    {
      hxc_l_passable = hxc_i32_add_wrapping(hxc_l_passable, 1);
    }
    int32_t hxc_l_g_h9de0ec0f5ad4 = 0;
    while (1)
    {
      int32_t hxc_l_tmp_load_result_n103 = hxc_l_g_h9de0ec0f5ad4;
      int32_t hxc_l_tmp_array_length_result_n104;
      if (hxc_array_ref_length(hxc_l_blocks, &hxc_l_tmp_array_length_result_n104) != HXC_STATUS_OK)
      {
        abort();
      }
      if (!(hxc_l_tmp_load_result_n103 < hxc_l_tmp_array_length_result_n104))
      {
        break;
      }
      struct hxc_caxecraft_content_RuntimeContentPack_RuntimeBlockDefinition *hxc_l_tmp_array_get_result_n106;
      if (hxc_array_ref_get_copy(hxc_l_blocks, (size_t)hxc_l_g_h9de0ec0f5ad4, &hxc_l_tmp_array_get_result_n106) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_l_gc_roots[64] = (const void *)hxc_l_tmp_array_get_result_n106;
      struct hxc_caxecraft_content_RuntimeContentPack_RuntimeBlockDefinition *hxc_l_other = hxc_l_tmp_array_get_result_n106;
      hxc_l_g_h9de0ec0f5ad4 = hxc_i32_add_wrapping(hxc_l_g_h9de0ec0f5ad4, 1);
      struct hxc_caxecraft_content_RuntimeContentPack_RuntimeBlockDefinition *hxc_l_tmp_load_result_n108 = hxc_l_block_hf325f730271f;
      hxc_l_gc_roots[65] = (const void *)hxc_l_tmp_load_result_n108;
      struct hxc_caxecraft_content_RuntimeContentPack_RuntimeBlockDefinition *hxc_l_tmp_load_result_n109 = hxc_l_other;
      hxc_l_gc_roots[66] = (const void *)hxc_l_tmp_load_result_n109;
      bool hxc_l_tmp_short_circuit_result_n45 = hxc_l_tmp_load_result_n108 != hxc_l_tmp_load_result_n109;
      if (hxc_l_tmp_load_result_n108 != hxc_l_tmp_load_result_n109)
      {
        struct hxc_caxecraft_content_RuntimeContentPack_RuntimeBlockDefinition *hxc_l_tmp_load_result_n110 = hxc_l_block_hf325f730271f;
        hxc_l_gc_roots[67] = (const void *)hxc_l_tmp_load_result_n110;
        if (hxc_l_tmp_load_result_n110 == NULL)
        {
          abort();
        }
        int32_t hxc_l_tmp_class_field_load_result_n111 = (*hxc_l_tmp_load_result_n110).hxc_storageCode;
        struct hxc_caxecraft_content_RuntimeContentPack_RuntimeBlockDefinition *hxc_l_tmp_load_result_n112 = hxc_l_other;
        hxc_l_gc_roots[68] = (const void *)hxc_l_tmp_load_result_n112;
        if (hxc_l_tmp_load_result_n112 == NULL)
        {
          abort();
        }
        int32_t hxc_l_tmp_class_field_load_result_n113 = (*hxc_l_tmp_load_result_n112).hxc_storageCode;
        hxc_l_tmp_short_circuit_result_n45 = hxc_l_tmp_class_field_load_result_n111 == hxc_l_tmp_class_field_load_result_n113;
      }
      if (hxc_l_tmp_short_circuit_result_n45)
      {
        if (hxc_l_reader == NULL)
        {
          abort();
        }
        struct hxc_caxecraft_content_RuntimeContentPack_RuntimeBlockDefinition *hxc_l_tmp_load_result_n115 = hxc_l_other;
        hxc_l_gc_roots[69] = (const void *)hxc_l_tmp_load_result_n115;
        if (hxc_l_tmp_load_result_n115 == NULL)
        {
          abort();
        }
        int32_t hxc_l_tmp_class_field_load_result_n116 = (*hxc_l_tmp_load_result_n115).hxc_base.hxc_line;
        hxc_l_gc_roots[70] = (const void *)hxc_l_other;
        int32_t hxc_l_tmp_class_field_load_result_n118 = (*hxc_l_other).hxc_base.hxc_column;
        hxc_l_gc_roots[71] = (const void *)hxc_l_other;
        int32_t hxc_l_tmp_class_field_load_result_n120 = (*hxc_l_other).hxc_storageCode;
        hxc_l_tmp_instance_call_argument_2_owner_n46 = (struct hxc_caxecraft_content_RuntimeSchemaErrorKind){ .hxc_tag = hxc_caxecraft_content_RuntimeSchemaErrorKind_SchemaDuplicateStorageCode, .hxc_payload.hxc_SchemaDuplicateStorageCode.hxc_code = hxc_l_tmp_class_field_load_result_n120 };
        hxc_caxecraft_content_RuntimeSchemaReader_rejectAt(hxc_l_reader, hxc_l_tmp_class_field_load_result_n116, hxc_l_tmp_class_field_load_result_n118, hxc_l_tmp_instance_call_argument_2_owner_n46);
        hxc_enum_7ebbe54d_destroy(&hxc_l_tmp_instance_call_argument_2_owner_n46);
        if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
        {
          abort();
        }
        return false;
      }
    }
  }
  hxc_l_gc_roots[60] = (const void *)hxc_l_air;
  hxc_l_gc_roots[61] = (const void *)NULL;
  if (hxc_l_air == NULL)
  {
    if (hxc_l_reader == NULL)
    {
      abort();
    }
    if (hxc_l_airReference == NULL)
    {
      abort();
    }
    int32_t hxc_l_tmp_class_field_load_result_n124 = (*hxc_l_airReference).hxc_line;
    int32_t hxc_l_tmp_class_field_load_result_n125 = (*hxc_l_airReference).hxc_column;
    hxc_l_tmp_enum_payload_0_owner_n47 = (hxc_string){ (const uint8_t *)"airBlock", 8, true, NULL };
    if (hxc_string_retain(hxc_l_tmp_enum_payload_0_owner_n47) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_string hxc_l_tmp_enum_payload_0_owned_load_result_n126 = hxc_l_tmp_enum_payload_0_owner_n47;
    hxc_string hxc_l_tmp_class_field_load_result_n127 = (*hxc_l_airReference).hxc_id;
    hxc_l_tmp_enum_payload_1_owner_n48 = hxc_l_tmp_class_field_load_result_n127;
    if (hxc_string_retain(hxc_l_tmp_enum_payload_1_owner_n48) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_string hxc_l_tmp_enum_payload_1_owned_load_result_n128 = hxc_l_tmp_enum_payload_1_owner_n48;
    hxc_l_tmp_enum_payload_2_owner_n49 = (hxc_string){ (const uint8_t *)"block", 5, true, NULL };
    if (hxc_string_retain(hxc_l_tmp_enum_payload_2_owner_n49) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_instance_call_argument_2_owner_n50 = (struct hxc_caxecraft_content_RuntimeSchemaErrorKind){ .hxc_tag = hxc_caxecraft_content_RuntimeSchemaErrorKind_SchemaUnresolvedReference, .hxc_payload.hxc_SchemaUnresolvedReference.hxc_path = hxc_l_tmp_enum_payload_0_owned_load_result_n126, .hxc_payload.hxc_SchemaUnresolvedReference.hxc_id = hxc_l_tmp_enum_payload_1_owned_load_result_n128, .hxc_payload.hxc_SchemaUnresolvedReference.hxc_expectedKind = hxc_l_tmp_enum_payload_2_owner_n49 };
    hxc_caxecraft_content_RuntimeSchemaReader_rejectAt(hxc_l_reader, hxc_l_tmp_class_field_load_result_n124, hxc_l_tmp_class_field_load_result_n125, hxc_l_tmp_instance_call_argument_2_owner_n50);
    hxc_enum_7ebbe54d_destroy(&hxc_l_tmp_instance_call_argument_2_owner_n50);
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return false;
  }
  struct hxc_caxecraft_content_RuntimeContentPack_RuntimeBlockDefinition *hxc_l_tmp_load_result_n132 = hxc_l_air;
  hxc_l_gc_roots[72] = (const void *)hxc_l_tmp_load_result_n132;
  if (hxc_l_tmp_load_result_n132 == NULL)
  {
    abort();
  }
  int32_t hxc_l_tmp_class_field_load_result_n133 = (*hxc_l_tmp_load_result_n132).hxc_storageCode;
  bool hxc_l_tmp_short_circuit_result_n51 = hxc_l_tmp_class_field_load_result_n133 != 0;
  if (!(hxc_l_tmp_class_field_load_result_n133 != 0))
  {
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeBlockDefinition *hxc_l_tmp_load_result_n134 = hxc_l_air;
    hxc_l_gc_roots[73] = (const void *)hxc_l_tmp_load_result_n134;
    if (hxc_l_tmp_load_result_n134 == NULL)
    {
      abort();
    }
    bool hxc_l_tmp_class_field_load_result_n135 = (*hxc_l_tmp_load_result_n134).hxc_passable;
    hxc_l_tmp_short_circuit_result_n51 = !hxc_l_tmp_class_field_load_result_n135;
  }
  bool hxc_l_tmp_short_circuit_load_result_n136 = hxc_l_tmp_short_circuit_result_n51;
  bool hxc_l_tmp_short_circuit_result_n52 = hxc_l_tmp_short_circuit_load_result_n136;
  if (!hxc_l_tmp_short_circuit_load_result_n136)
  {
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeBlockDefinition *hxc_l_tmp_load_result_n137 = hxc_l_air;
    hxc_l_gc_roots[74] = (const void *)hxc_l_tmp_load_result_n137;
    if (hxc_l_tmp_load_result_n137 == NULL)
    {
      abort();
    }
    hxc_string hxc_l_tmp_class_field_load_result_n138 = (*hxc_l_tmp_load_result_n137).hxc_renderProfile;
    bool hxc_l_tmp_string_equality_result_n53 = !(hxc_l_tmp_class_field_load_result_n138.data != NULL && (hxc_l_tmp_class_field_load_result_n138.byte_length == (hxc_string){ (const uint8_t *)"air", 3, true, NULL }.byte_length && (hxc_l_tmp_class_field_load_result_n138.byte_length == 0 || memcmp(hxc_l_tmp_class_field_load_result_n138.data, (hxc_string){ (const uint8_t *)"air", 3, true, NULL }.data, hxc_l_tmp_class_field_load_result_n138.byte_length) == 0)));
    hxc_l_tmp_short_circuit_result_n52 = hxc_l_tmp_string_equality_result_n53;
  }
  bool hxc_l_tmp_short_circuit_load_result_n141 = hxc_l_tmp_short_circuit_result_n52;
  bool hxc_l_tmp_short_circuit_result_n54 = hxc_l_tmp_short_circuit_load_result_n141;
  if (!hxc_l_tmp_short_circuit_load_result_n141)
  {
    hxc_l_tmp_short_circuit_result_n54 = hxc_l_passable != 1;
  }
  if (hxc_l_tmp_short_circuit_result_n54)
  {
    if (hxc_l_reader == NULL)
    {
      abort();
    }
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeBlockDefinition *hxc_l_tmp_load_result_n144 = hxc_l_air;
    hxc_l_gc_roots[75] = (const void *)hxc_l_tmp_load_result_n144;
    if (hxc_l_tmp_load_result_n144 == NULL)
    {
      abort();
    }
    int32_t hxc_l_tmp_class_field_load_result_n145 = (*hxc_l_tmp_load_result_n144).hxc_base.hxc_line;
    hxc_l_gc_roots[76] = (const void *)hxc_l_air;
    int32_t hxc_l_tmp_class_field_load_result_n147 = (*hxc_l_air).hxc_base.hxc_column;
    hxc_l_tmp_enum_payload_0_owner_n55 = (hxc_string){ (const uint8_t *)"airBlock", 8, true, NULL };
    if (hxc_string_retain(hxc_l_tmp_enum_payload_0_owner_n55) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_instance_call_argument_2_owner_n56 = (struct hxc_caxecraft_content_RuntimeSchemaErrorKind){ .hxc_tag = hxc_caxecraft_content_RuntimeSchemaErrorKind_SchemaInvalidInvariant, .hxc_payload.hxc_SchemaInvalidInvariant.hxc_path = hxc_l_tmp_enum_payload_0_owner_n55 };
    hxc_caxecraft_content_RuntimeSchemaReader_rejectAt(hxc_l_reader, hxc_l_tmp_class_field_load_result_n145, hxc_l_tmp_class_field_load_result_n147, hxc_l_tmp_instance_call_argument_2_owner_n56);
    hxc_enum_7ebbe54d_destroy(&hxc_l_tmp_instance_call_argument_2_owner_n56);
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return false;
  }
  struct hxc_array_ref *hxc_l_tmp_load_result_n151 = hxc_l_kinds;
  hxc_l_gc_roots[77] = (const void *)hxc_l_tmp_load_result_n151;
  if (hxc_l_defaultAquaticReference == NULL)
  {
    abort();
  }
  hxc_string hxc_l_tmp_class_field_load_result_n152 = (*hxc_l_defaultAquaticReference).hxc_id;
  hxc_string hxc_l_tmp_call_result_n153 = hxc_caxecraft_content_RuntimeContentPack_kindOf(hxc_l_tmp_load_result_n151, hxc_l_tmp_class_field_load_result_n152);
  hxc_l_tmp_string_equality_left_owner_n57 = hxc_l_tmp_call_result_n153;
  bool hxc_l_tmp_string_equality_result_n58 = !(hxc_l_tmp_string_equality_left_owner_n57.data != NULL && (hxc_l_tmp_string_equality_left_owner_n57.byte_length == (hxc_string){ (const uint8_t *)"aquatic profile", 15, true, NULL }.byte_length && (hxc_l_tmp_string_equality_left_owner_n57.byte_length == 0 || memcmp(hxc_l_tmp_string_equality_left_owner_n57.data, (hxc_string){ (const uint8_t *)"aquatic profile", 15, true, NULL }.data, hxc_l_tmp_string_equality_left_owner_n57.byte_length) == 0)));
  bool hxc_l_tmp_string_equality_result_result_n156 = hxc_l_tmp_string_equality_result_n58;
  if (hxc_string_release(&hxc_l_tmp_string_equality_left_owner_n57) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_l_tmp_string_equality_result_result_n156)
  {
    hxc_l_gc_roots[78] = (const void *)hxc_l_kinds;
    bool hxc_l_tmp_call_result_n158 = hxc_caxecraft_content_RuntimeContentPack_rejectReference(hxc_l_reader, hxc_l_defaultAquaticReference, (hxc_string){ (const uint8_t *)"defaultAquaticProfile", 21, true, NULL }, (hxc_string){ (const uint8_t *)"aquatic profile", 15, true, NULL }, hxc_l_kinds);
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return hxc_l_tmp_call_result_n158;
  }
  int32_t hxc_l_g_h466b37c3654f = 0;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n159 = hxc_l_g_h466b37c3654f;
    int32_t hxc_l_tmp_array_length_result_n160;
    if (hxc_array_ref_length(hxc_l_blocks, &hxc_l_tmp_array_length_result_n160) != HXC_STATUS_OK)
    {
      abort();
    }
    if (!(hxc_l_tmp_load_result_n159 < hxc_l_tmp_array_length_result_n160))
    {
      break;
    }
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeBlockDefinition *hxc_l_tmp_array_get_result_n162;
    if (hxc_array_ref_get_copy(hxc_l_blocks, (size_t)hxc_l_g_h466b37c3654f, &hxc_l_tmp_array_get_result_n162) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[79] = (const void *)hxc_l_tmp_array_get_result_n162;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeBlockDefinition *hxc_l_block_h42f6ff2128c0 = hxc_l_tmp_array_get_result_n162;
    hxc_l_g_h466b37c3654f = hxc_i32_add_wrapping(hxc_l_g_h466b37c3654f, 1);
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeBlockDefinition *hxc_l_tmp_load_result_n164 = hxc_l_block_h42f6ff2128c0;
    hxc_l_gc_roots[80] = (const void *)hxc_l_tmp_load_result_n164;
    if (hxc_l_tmp_load_result_n164 == NULL)
    {
      abort();
    }
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference hxc_l_tmp_class_field_load_result_n165 = (*hxc_l_tmp_load_result_n164).hxc_dropItem;
    hxc_l_gc_roots[81] = hxc_l_tmp_class_field_load_result_n165.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference_RuntimeReferenceReady ? (const void *)hxc_l_tmp_class_field_load_result_n165.hxc_payload.hxc_RuntimeReferenceReady.hxc_reference : NULL;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference hxc_l_g_h06eb470d909d = hxc_l_tmp_class_field_load_result_n165;
    hxc_l_gc_roots[82] = hxc_l_g_h06eb470d909d.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference_RuntimeReferenceReady ? (const void *)hxc_l_g_h06eb470d909d.hxc_payload.hxc_RuntimeReferenceReady.hxc_reference : NULL;
    switch (hxc_l_g_h06eb470d909d.hxc_tag) {
      case hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference_NoRuntimeReference:
        {
          break;
        }
      case hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference_RuntimeReferenceReady:
        {
          hxc_l_gc_roots[83] = hxc_l_g_h06eb470d909d.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference_RuntimeReferenceReady ? (const void *)hxc_l_g_h06eb470d909d.hxc_payload.hxc_RuntimeReferenceReady.hxc_reference : NULL;
          if (hxc_l_g_h06eb470d909d.hxc_tag != hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference_RuntimeReferenceReady)
          {
            abort();
          }
          struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_tmp_enum_payload_project_n168 = hxc_l_g_h06eb470d909d.hxc_payload.hxc_RuntimeReferenceReady.hxc_reference;
          hxc_l_gc_roots[84] = (const void *)hxc_l_tmp_enum_payload_project_n168;
          struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_reference_h065dcec8be6e = hxc_l_tmp_enum_payload_project_n168;
          struct hxc_array_ref *hxc_l_tmp_load_result_n169 = hxc_l_kinds;
          hxc_l_gc_roots[85] = (const void *)hxc_l_tmp_load_result_n169;
          struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_tmp_load_result_n170 = hxc_l_reference_h065dcec8be6e;
          hxc_l_gc_roots[86] = (const void *)hxc_l_tmp_load_result_n170;
          if (hxc_l_tmp_load_result_n170 == NULL)
          {
            abort();
          }
          hxc_string hxc_l_tmp_class_field_load_result_n171 = (*hxc_l_tmp_load_result_n170).hxc_id;
          hxc_string hxc_l_tmp_call_result_n172 = hxc_caxecraft_content_RuntimeContentPack_kindOf(hxc_l_tmp_load_result_n169, hxc_l_tmp_class_field_load_result_n171);
          hxc_l_tmp_string_equality_left_owner_n63 = hxc_l_tmp_call_result_n172;
          bool hxc_l_tmp_string_equality_result_n64 = !(hxc_l_tmp_string_equality_left_owner_n63.data != NULL && (hxc_l_tmp_string_equality_left_owner_n63.byte_length == (hxc_string){ (const uint8_t *)"item", 4, true, NULL }.byte_length && (hxc_l_tmp_string_equality_left_owner_n63.byte_length == 0 || memcmp(hxc_l_tmp_string_equality_left_owner_n63.data, (hxc_string){ (const uint8_t *)"item", 4, true, NULL }.data, hxc_l_tmp_string_equality_left_owner_n63.byte_length) == 0)));
          bool hxc_l_tmp_string_equality_result_result_n175 = hxc_l_tmp_string_equality_result_n64;
          bool hxc_l_tmp_short_circuit_result_n65 = hxc_l_tmp_string_equality_result_result_n175;
          if (hxc_l_tmp_string_equality_result_result_n175)
          {
            struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_tmp_load_result_n176 = hxc_l_reference_h065dcec8be6e;
            hxc_l_gc_roots[87] = (const void *)hxc_l_tmp_load_result_n176;
            hxc_l_gc_roots[88] = (const void *)hxc_l_kinds;
            bool hxc_l_tmp_call_result_n178 = hxc_caxecraft_content_RuntimeContentPack_rejectReference(hxc_l_reader, hxc_l_tmp_load_result_n176, (hxc_string){ (const uint8_t *)"block.dropItem", 14, true, NULL }, (hxc_string){ (const uint8_t *)"item", 4, true, NULL }, hxc_l_kinds);
            hxc_l_tmp_short_circuit_result_n65 = !hxc_l_tmp_call_result_n178;
          }
          bool hxc_l_tmp_short_circuit_load_result_n179 = hxc_l_tmp_short_circuit_result_n65;
          if (hxc_string_release(&hxc_l_tmp_string_equality_left_owner_n63) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_l_tmp_short_circuit_load_result_n179)
          {
            if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
            {
              abort();
            }
            return false;
          }
          break;
        }
      default:
        {
          abort();
        }
    }
  }
  int32_t hxc_l_g_h86adc4c81552 = 0;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n180 = hxc_l_g_h86adc4c81552;
    int32_t hxc_l_tmp_array_length_result_n181;
    if (hxc_array_ref_length(hxc_l_items, &hxc_l_tmp_array_length_result_n181) != HXC_STATUS_OK)
    {
      abort();
    }
    if (!(hxc_l_tmp_load_result_n180 < hxc_l_tmp_array_length_result_n181))
    {
      break;
    }
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeItemDefinition *hxc_l_tmp_array_get_result_n183;
    if (hxc_array_ref_get_copy(hxc_l_items, (size_t)hxc_l_g_h86adc4c81552, &hxc_l_tmp_array_get_result_n183) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[89] = (const void *)hxc_l_tmp_array_get_result_n183;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeItemDefinition *hxc_l_item_h726aed8b6f4a = hxc_l_tmp_array_get_result_n183;
    hxc_l_g_h86adc4c81552 = hxc_i32_add_wrapping(hxc_l_g_h86adc4c81552, 1);
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeItemDefinition *hxc_l_tmp_load_result_n185 = hxc_l_item_h726aed8b6f4a;
    hxc_l_gc_roots[90] = (const void *)hxc_l_tmp_load_result_n185;
    if (hxc_l_tmp_load_result_n185 == NULL)
    {
      abort();
    }
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference hxc_l_tmp_class_field_load_result_n186 = (*hxc_l_tmp_load_result_n185).hxc_placementBlock;
    hxc_l_gc_roots[91] = hxc_l_tmp_class_field_load_result_n186.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference_RuntimeReferenceReady ? (const void *)hxc_l_tmp_class_field_load_result_n186.hxc_payload.hxc_RuntimeReferenceReady.hxc_reference : NULL;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference hxc_l_g_h6f4375fd2d8a = hxc_l_tmp_class_field_load_result_n186;
    hxc_l_gc_roots[92] = hxc_l_g_h6f4375fd2d8a.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference_RuntimeReferenceReady ? (const void *)hxc_l_g_h6f4375fd2d8a.hxc_payload.hxc_RuntimeReferenceReady.hxc_reference : NULL;
    switch (hxc_l_g_h6f4375fd2d8a.hxc_tag) {
      case hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference_NoRuntimeReference:
        {
          break;
        }
      case hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference_RuntimeReferenceReady:
        {
          hxc_l_gc_roots[93] = hxc_l_g_h6f4375fd2d8a.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference_RuntimeReferenceReady ? (const void *)hxc_l_g_h6f4375fd2d8a.hxc_payload.hxc_RuntimeReferenceReady.hxc_reference : NULL;
          if (hxc_l_g_h6f4375fd2d8a.hxc_tag != hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference_RuntimeReferenceReady)
          {
            abort();
          }
          struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_tmp_enum_payload_project_n189 = hxc_l_g_h6f4375fd2d8a.hxc_payload.hxc_RuntimeReferenceReady.hxc_reference;
          hxc_l_gc_roots[94] = (const void *)hxc_l_tmp_enum_payload_project_n189;
          struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_reference_hc1688cc8d5de = hxc_l_tmp_enum_payload_project_n189;
          struct hxc_array_ref *hxc_l_tmp_load_result_n190 = hxc_l_kinds;
          hxc_l_gc_roots[95] = (const void *)hxc_l_tmp_load_result_n190;
          struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_tmp_load_result_n191 = hxc_l_reference_hc1688cc8d5de;
          hxc_l_gc_roots[96] = (const void *)hxc_l_tmp_load_result_n191;
          if (hxc_l_tmp_load_result_n191 == NULL)
          {
            abort();
          }
          hxc_string hxc_l_tmp_class_field_load_result_n192 = (*hxc_l_tmp_load_result_n191).hxc_id;
          hxc_string hxc_l_tmp_call_result_n193 = hxc_caxecraft_content_RuntimeContentPack_kindOf(hxc_l_tmp_load_result_n190, hxc_l_tmp_class_field_load_result_n192);
          hxc_l_tmp_string_equality_left_owner_n70 = hxc_l_tmp_call_result_n193;
          bool hxc_l_tmp_string_equality_result_n71 = !(hxc_l_tmp_string_equality_left_owner_n70.data != NULL && (hxc_l_tmp_string_equality_left_owner_n70.byte_length == (hxc_string){ (const uint8_t *)"block", 5, true, NULL }.byte_length && (hxc_l_tmp_string_equality_left_owner_n70.byte_length == 0 || memcmp(hxc_l_tmp_string_equality_left_owner_n70.data, (hxc_string){ (const uint8_t *)"block", 5, true, NULL }.data, hxc_l_tmp_string_equality_left_owner_n70.byte_length) == 0)));
          bool hxc_l_tmp_string_equality_result_result_n196 = hxc_l_tmp_string_equality_result_n71;
          bool hxc_l_tmp_short_circuit_result_n72 = hxc_l_tmp_string_equality_result_result_n196;
          if (hxc_l_tmp_string_equality_result_result_n196)
          {
            struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_tmp_load_result_n197 = hxc_l_reference_hc1688cc8d5de;
            hxc_l_gc_roots[97] = (const void *)hxc_l_tmp_load_result_n197;
            hxc_l_gc_roots[98] = (const void *)hxc_l_kinds;
            bool hxc_l_tmp_call_result_n199 = hxc_caxecraft_content_RuntimeContentPack_rejectReference(hxc_l_reader, hxc_l_tmp_load_result_n197, (hxc_string){ (const uint8_t *)"item.placementBlock", 19, true, NULL }, (hxc_string){ (const uint8_t *)"block", 5, true, NULL }, hxc_l_kinds);
            hxc_l_tmp_short_circuit_result_n72 = !hxc_l_tmp_call_result_n199;
          }
          bool hxc_l_tmp_short_circuit_load_result_n200 = hxc_l_tmp_short_circuit_result_n72;
          if (hxc_string_release(&hxc_l_tmp_string_equality_left_owner_n70) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_l_tmp_short_circuit_load_result_n200)
          {
            if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
            {
              abort();
            }
            return false;
          }
          break;
        }
      default:
        {
          abort();
        }
    }
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeItemDefinition *hxc_l_tmp_load_result_n201 = hxc_l_item_h726aed8b6f4a;
    hxc_l_gc_roots[99] = (const void *)hxc_l_tmp_load_result_n201;
    if (hxc_l_tmp_load_result_n201 == NULL)
    {
      abort();
    }
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference hxc_l_tmp_class_field_load_result_n202 = (*hxc_l_tmp_load_result_n201).hxc_aquaticProfile;
    hxc_l_gc_roots[100] = hxc_l_tmp_class_field_load_result_n202.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference_RuntimeReferenceReady ? (const void *)hxc_l_tmp_class_field_load_result_n202.hxc_payload.hxc_RuntimeReferenceReady.hxc_reference : NULL;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference hxc_l_g_h4204f5336999 = hxc_l_tmp_class_field_load_result_n202;
    hxc_l_gc_roots[101] = hxc_l_g_h4204f5336999.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference_RuntimeReferenceReady ? (const void *)hxc_l_g_h4204f5336999.hxc_payload.hxc_RuntimeReferenceReady.hxc_reference : NULL;
    switch (hxc_l_g_h4204f5336999.hxc_tag) {
      case hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference_NoRuntimeReference:
        {
          break;
        }
      case hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference_RuntimeReferenceReady:
        {
          hxc_l_gc_roots[102] = hxc_l_g_h4204f5336999.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference_RuntimeReferenceReady ? (const void *)hxc_l_g_h4204f5336999.hxc_payload.hxc_RuntimeReferenceReady.hxc_reference : NULL;
          if (hxc_l_g_h4204f5336999.hxc_tag != hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference_RuntimeReferenceReady)
          {
            abort();
          }
          struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_tmp_enum_payload_project_n205 = hxc_l_g_h4204f5336999.hxc_payload.hxc_RuntimeReferenceReady.hxc_reference;
          hxc_l_gc_roots[103] = (const void *)hxc_l_tmp_enum_payload_project_n205;
          struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_reference_he95ecf24d55d = hxc_l_tmp_enum_payload_project_n205;
          struct hxc_array_ref *hxc_l_tmp_load_result_n206 = hxc_l_kinds;
          hxc_l_gc_roots[104] = (const void *)hxc_l_tmp_load_result_n206;
          struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_tmp_load_result_n207 = hxc_l_reference_he95ecf24d55d;
          hxc_l_gc_roots[105] = (const void *)hxc_l_tmp_load_result_n207;
          if (hxc_l_tmp_load_result_n207 == NULL)
          {
            abort();
          }
          hxc_string hxc_l_tmp_class_field_load_result_n208 = (*hxc_l_tmp_load_result_n207).hxc_id;
          hxc_string hxc_l_tmp_call_result_n209 = hxc_caxecraft_content_RuntimeContentPack_kindOf(hxc_l_tmp_load_result_n206, hxc_l_tmp_class_field_load_result_n208);
          hxc_l_tmp_string_equality_left_owner_n75 = hxc_l_tmp_call_result_n209;
          bool hxc_l_tmp_string_equality_result_n76 = !(hxc_l_tmp_string_equality_left_owner_n75.data != NULL && (hxc_l_tmp_string_equality_left_owner_n75.byte_length == (hxc_string){ (const uint8_t *)"aquatic profile", 15, true, NULL }.byte_length && (hxc_l_tmp_string_equality_left_owner_n75.byte_length == 0 || memcmp(hxc_l_tmp_string_equality_left_owner_n75.data, (hxc_string){ (const uint8_t *)"aquatic profile", 15, true, NULL }.data, hxc_l_tmp_string_equality_left_owner_n75.byte_length) == 0)));
          bool hxc_l_tmp_string_equality_result_result_n212 = hxc_l_tmp_string_equality_result_n76;
          bool hxc_l_tmp_short_circuit_result_n77 = hxc_l_tmp_string_equality_result_result_n212;
          if (hxc_l_tmp_string_equality_result_result_n212)
          {
            struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_tmp_load_result_n213 = hxc_l_reference_he95ecf24d55d;
            hxc_l_gc_roots[106] = (const void *)hxc_l_tmp_load_result_n213;
            hxc_l_gc_roots[107] = (const void *)hxc_l_kinds;
            bool hxc_l_tmp_call_result_n215 = hxc_caxecraft_content_RuntimeContentPack_rejectReference(hxc_l_reader, hxc_l_tmp_load_result_n213, (hxc_string){ (const uint8_t *)"item.aquaticProfile", 19, true, NULL }, (hxc_string){ (const uint8_t *)"aquatic profile", 15, true, NULL }, hxc_l_kinds);
            hxc_l_tmp_short_circuit_result_n77 = !hxc_l_tmp_call_result_n215;
          }
          bool hxc_l_tmp_short_circuit_load_result_n216 = hxc_l_tmp_short_circuit_result_n77;
          if (hxc_string_release(&hxc_l_tmp_string_equality_left_owner_n75) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_l_tmp_short_circuit_load_result_n216)
          {
            if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
            {
              abort();
            }
            return false;
          }
          break;
        }
      default:
        {
          abort();
        }
    }
  }
  int32_t hxc_l_g_h9dc81cdb26e9 = 0;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n217 = hxc_l_g_h9dc81cdb26e9;
    int32_t hxc_l_tmp_array_length_result_n218;
    if (hxc_array_ref_length(hxc_l_drops, &hxc_l_tmp_array_length_result_n218) != HXC_STATUS_OK)
    {
      abort();
    }
    if (!(hxc_l_tmp_load_result_n217 < hxc_l_tmp_array_length_result_n218))
    {
      break;
    }
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeDropDefinition *hxc_l_tmp_array_get_result_n220;
    if (hxc_array_ref_get_copy(hxc_l_drops, (size_t)hxc_l_g_h9dc81cdb26e9, &hxc_l_tmp_array_get_result_n220) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[108] = (const void *)hxc_l_tmp_array_get_result_n220;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeDropDefinition *hxc_l_drop = hxc_l_tmp_array_get_result_n220;
    hxc_l_g_h9dc81cdb26e9 = hxc_i32_add_wrapping(hxc_l_g_h9dc81cdb26e9, 1);
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeDropDefinition *hxc_l_tmp_load_result_n222 = hxc_l_drop;
    hxc_l_gc_roots[109] = (const void *)hxc_l_tmp_load_result_n222;
    if (hxc_l_tmp_load_result_n222 == NULL)
    {
      abort();
    }
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_tmp_class_field_load_result_n223 = (*hxc_l_tmp_load_result_n222).hxc_item;
    hxc_l_gc_roots[110] = (const void *)hxc_l_tmp_class_field_load_result_n223;
    if (hxc_l_tmp_class_field_load_result_n223 == NULL)
    {
      abort();
    }
    hxc_string hxc_l_tmp_class_field_load_result_n224 = (*hxc_l_tmp_class_field_load_result_n223).hxc_id;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeItemDefinition *hxc_l_tmp_call_result_n225 = hxc_caxecraft_content_RuntimeContentPack_findItemDefinition(hxc_l_items, hxc_l_tmp_class_field_load_result_n224);
    hxc_l_gc_roots[111] = (const void *)hxc_l_tmp_call_result_n225;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeItemDefinition *hxc_l_item_h8772c19caf9f = hxc_l_tmp_call_result_n225;
    hxc_l_gc_roots[112] = (const void *)hxc_l_item_h8772c19caf9f;
    hxc_l_gc_roots[113] = (const void *)NULL;
    if (hxc_l_item_h8772c19caf9f == NULL)
    {
      struct hxc_caxecraft_content_RuntimeContentPack_RuntimeDropDefinition *hxc_l_tmp_load_result_n227 = hxc_l_drop;
      hxc_l_gc_roots[114] = (const void *)hxc_l_tmp_load_result_n227;
      if (hxc_l_tmp_load_result_n227 == NULL)
      {
        abort();
      }
      struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_tmp_class_field_load_result_n228 = (*hxc_l_tmp_load_result_n227).hxc_item;
      hxc_l_gc_roots[115] = (const void *)hxc_l_tmp_class_field_load_result_n228;
      hxc_l_gc_roots[116] = (const void *)hxc_l_kinds;
      bool hxc_l_tmp_call_result_n230 = hxc_caxecraft_content_RuntimeContentPack_rejectReference(hxc_l_reader, hxc_l_tmp_class_field_load_result_n228, (hxc_string){ (const uint8_t *)"drop.item", 9, true, NULL }, (hxc_string){ (const uint8_t *)"item", 4, true, NULL }, hxc_l_kinds);
      if (!hxc_l_tmp_call_result_n230)
      {
        if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
        {
          abort();
        }
        return false;
      }
    }
    else
    {
      struct hxc_caxecraft_content_RuntimeContentPack_RuntimeDropDefinition *hxc_l_tmp_load_result_n231 = hxc_l_drop;
      hxc_l_gc_roots[117] = (const void *)hxc_l_tmp_load_result_n231;
      if (hxc_l_tmp_load_result_n231 == NULL)
      {
        abort();
      }
      int32_t hxc_l_tmp_class_field_load_result_n232 = (*hxc_l_tmp_load_result_n231).hxc_quantity;
      struct hxc_caxecraft_content_RuntimeContentPack_RuntimeItemDefinition *hxc_l_tmp_load_result_n233 = hxc_l_item_h8772c19caf9f;
      hxc_l_gc_roots[118] = (const void *)hxc_l_tmp_load_result_n233;
      if (hxc_l_tmp_load_result_n233 == NULL)
      {
        abort();
      }
      int32_t hxc_l_tmp_class_field_load_result_n234 = (*hxc_l_tmp_load_result_n233).hxc_maximumStack;
      if (hxc_l_tmp_class_field_load_result_n232 > hxc_l_tmp_class_field_load_result_n234)
      {
        if (hxc_l_reader == NULL)
        {
          abort();
        }
        struct hxc_caxecraft_content_RuntimeContentPack_RuntimeDropDefinition *hxc_l_tmp_load_result_n235 = hxc_l_drop;
        hxc_l_gc_roots[119] = (const void *)hxc_l_tmp_load_result_n235;
        if (hxc_l_tmp_load_result_n235 == NULL)
        {
          abort();
        }
        int32_t hxc_l_tmp_class_field_load_result_n236 = (*hxc_l_tmp_load_result_n235).hxc_base.hxc_line;
        hxc_l_gc_roots[120] = (const void *)hxc_l_drop;
        int32_t hxc_l_tmp_class_field_load_result_n238 = (*hxc_l_drop).hxc_base.hxc_column;
        hxc_l_tmp_enum_payload_0_owner_n81 = (hxc_string){ (const uint8_t *)"drop.quantity", 13, true, NULL };
        if (hxc_string_retain(hxc_l_tmp_enum_payload_0_owner_n81) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_tmp_instance_call_argument_2_owner_n82 = (struct hxc_caxecraft_content_RuntimeSchemaErrorKind){ .hxc_tag = hxc_caxecraft_content_RuntimeSchemaErrorKind_SchemaInvalidInvariant, .hxc_payload.hxc_SchemaInvalidInvariant.hxc_path = hxc_l_tmp_enum_payload_0_owner_n81 };
        hxc_caxecraft_content_RuntimeSchemaReader_rejectAt(hxc_l_reader, hxc_l_tmp_class_field_load_result_n236, hxc_l_tmp_class_field_load_result_n238, hxc_l_tmp_instance_call_argument_2_owner_n82);
        hxc_enum_7ebbe54d_destroy(&hxc_l_tmp_instance_call_argument_2_owner_n82);
        if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
        {
          abort();
        }
        return false;
      }
    }
  }
  int32_t hxc_l_g_h4c1d3e37451a = 0;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n242 = hxc_l_g_h4c1d3e37451a;
    int32_t hxc_l_tmp_array_length_result_n243;
    if (hxc_array_ref_length(hxc_l_enemies, &hxc_l_tmp_array_length_result_n243) != HXC_STATUS_OK)
    {
      abort();
    }
    if (!(hxc_l_tmp_load_result_n242 < hxc_l_tmp_array_length_result_n243))
    {
      break;
    }
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEnemyDefinition *hxc_l_tmp_array_get_result_n245;
    if (hxc_array_ref_get_copy(hxc_l_enemies, (size_t)hxc_l_g_h4c1d3e37451a, &hxc_l_tmp_array_get_result_n245) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[121] = (const void *)hxc_l_tmp_array_get_result_n245;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEnemyDefinition *hxc_l_enemy = hxc_l_tmp_array_get_result_n245;
    hxc_l_g_h4c1d3e37451a = hxc_i32_add_wrapping(hxc_l_g_h4c1d3e37451a, 1);
    struct hxc_array_ref *hxc_l_tmp_load_result_n247 = hxc_l_kinds;
    hxc_l_gc_roots[122] = (const void *)hxc_l_tmp_load_result_n247;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEnemyDefinition *hxc_l_tmp_load_result_n248 = hxc_l_enemy;
    hxc_l_gc_roots[123] = (const void *)hxc_l_tmp_load_result_n248;
    if (hxc_l_tmp_load_result_n248 == NULL)
    {
      abort();
    }
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_tmp_class_field_load_result_n249 = (*hxc_l_tmp_load_result_n248).hxc_drop;
    hxc_l_gc_roots[124] = (const void *)hxc_l_tmp_class_field_load_result_n249;
    if (hxc_l_tmp_class_field_load_result_n249 == NULL)
    {
      abort();
    }
    hxc_string hxc_l_tmp_class_field_load_result_n250 = (*hxc_l_tmp_class_field_load_result_n249).hxc_id;
    hxc_string hxc_l_tmp_call_result_n251 = hxc_caxecraft_content_RuntimeContentPack_kindOf(hxc_l_tmp_load_result_n247, hxc_l_tmp_class_field_load_result_n250);
    hxc_l_tmp_string_equality_left_owner_n85 = hxc_l_tmp_call_result_n251;
    bool hxc_l_tmp_string_equality_result_n86 = !(hxc_l_tmp_string_equality_left_owner_n85.data != NULL && (hxc_l_tmp_string_equality_left_owner_n85.byte_length == (hxc_string){ (const uint8_t *)"drop", 4, true, NULL }.byte_length && (hxc_l_tmp_string_equality_left_owner_n85.byte_length == 0 || memcmp(hxc_l_tmp_string_equality_left_owner_n85.data, (hxc_string){ (const uint8_t *)"drop", 4, true, NULL }.data, hxc_l_tmp_string_equality_left_owner_n85.byte_length) == 0)));
    bool hxc_l_tmp_string_equality_result_result_n254 = hxc_l_tmp_string_equality_result_n86;
    bool hxc_l_tmp_short_circuit_result_n87 = hxc_l_tmp_string_equality_result_result_n254;
    if (hxc_l_tmp_string_equality_result_result_n254)
    {
      struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEnemyDefinition *hxc_l_tmp_load_result_n255 = hxc_l_enemy;
      hxc_l_gc_roots[125] = (const void *)hxc_l_tmp_load_result_n255;
      if (hxc_l_tmp_load_result_n255 == NULL)
      {
        abort();
      }
      struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_tmp_class_field_load_result_n256 = (*hxc_l_tmp_load_result_n255).hxc_drop;
      hxc_l_gc_roots[126] = (const void *)hxc_l_tmp_class_field_load_result_n256;
      hxc_l_gc_roots[127] = (const void *)hxc_l_kinds;
      bool hxc_l_tmp_call_result_n258 = hxc_caxecraft_content_RuntimeContentPack_rejectReference(hxc_l_reader, hxc_l_tmp_class_field_load_result_n256, (hxc_string){ (const uint8_t *)"enemy.drop", 10, true, NULL }, (hxc_string){ (const uint8_t *)"drop", 4, true, NULL }, hxc_l_kinds);
      hxc_l_tmp_short_circuit_result_n87 = !hxc_l_tmp_call_result_n258;
    }
    bool hxc_l_tmp_short_circuit_load_result_n259 = hxc_l_tmp_short_circuit_result_n87;
    if (hxc_string_release(&hxc_l_tmp_string_equality_left_owner_n85) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_l_tmp_short_circuit_load_result_n259)
    {
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return false;
    }
  }
  int32_t hxc_l_g_hc4f7af947d1e = 0;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n260 = hxc_l_g_hc4f7af947d1e;
    int32_t hxc_l_tmp_array_length_result_n261;
    if (hxc_array_ref_length(hxc_l_statefulObjects, &hxc_l_tmp_array_length_result_n261) != HXC_STATUS_OK)
    {
      abort();
    }
    if (!(hxc_l_tmp_load_result_n260 < hxc_l_tmp_array_length_result_n261))
    {
      break;
    }
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectDefinition *hxc_l_tmp_array_get_result_n263;
    if (hxc_array_ref_get_copy(hxc_l_statefulObjects, (size_t)hxc_l_g_hc4f7af947d1e, &hxc_l_tmp_array_get_result_n263) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[128] = (const void *)hxc_l_tmp_array_get_result_n263;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectDefinition *hxc_l_object = hxc_l_tmp_array_get_result_n263;
    hxc_l_g_hc4f7af947d1e = hxc_i32_add_wrapping(hxc_l_g_hc4f7af947d1e, 1);
    int32_t hxc_l_g_h022a34b90c43 = 0;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectDefinition *hxc_l_tmp_load_result_n265 = hxc_l_object;
    hxc_l_gc_roots[129] = (const void *)hxc_l_tmp_load_result_n265;
    if (hxc_l_tmp_load_result_n265 == NULL)
    {
      abort();
    }
    struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n266 = (*hxc_l_tmp_load_result_n265).hxc_states;
    hxc_l_gc_roots[130] = (const void *)hxc_l_tmp_class_field_load_result_n266;
    struct hxc_array_ref *hxc_l_g1 = hxc_l_tmp_class_field_load_result_n266;
    while (1)
    {
      int32_t hxc_l_tmp_load_result_n267 = hxc_l_g_h022a34b90c43;
      hxc_l_gc_roots[131] = (const void *)hxc_l_g1;
      int32_t hxc_l_tmp_array_length_result_n269;
      if (hxc_array_ref_length(hxc_l_g1, &hxc_l_tmp_array_length_result_n269) != HXC_STATUS_OK)
      {
        abort();
      }
      if (!(hxc_l_tmp_load_result_n267 < hxc_l_tmp_array_length_result_n269))
      {
        break;
      }
      struct hxc_array_ref *hxc_l_tmp_load_result_n270 = hxc_l_g1;
      hxc_l_gc_roots[132] = (const void *)hxc_l_tmp_load_result_n270;
      struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectState *hxc_l_tmp_array_get_result_n272;
      if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n270, (size_t)hxc_l_g_h022a34b90c43, &hxc_l_tmp_array_get_result_n272) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_l_gc_roots[133] = (const void *)hxc_l_tmp_array_get_result_n272;
      struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectState *hxc_l_state = hxc_l_tmp_array_get_result_n272;
      hxc_l_g_h022a34b90c43 = hxc_i32_add_wrapping(hxc_l_g_h022a34b90c43, 1);
      struct hxc_array_ref *hxc_l_tmp_load_result_n274 = hxc_l_kinds;
      hxc_l_gc_roots[134] = (const void *)hxc_l_tmp_load_result_n274;
      struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectState *hxc_l_tmp_load_result_n275 = hxc_l_state;
      hxc_l_gc_roots[135] = (const void *)hxc_l_tmp_load_result_n275;
      if (hxc_l_tmp_load_result_n275 == NULL)
      {
        abort();
      }
      hxc_string hxc_l_tmp_class_field_load_result_n276 = (*hxc_l_tmp_load_result_n275).hxc_base.hxc_id;
      hxc_string hxc_l_tmp_call_result_n277 = hxc_caxecraft_content_RuntimeContentPack_kindOf(hxc_l_tmp_load_result_n274, hxc_l_tmp_class_field_load_result_n276);
      hxc_l_tmp_string_equality_left_owner_n93 = hxc_l_tmp_call_result_n277;
      bool hxc_l_tmp_string_equality_result_n94 = !(hxc_l_tmp_string_equality_left_owner_n93.data != NULL && (hxc_l_tmp_string_equality_left_owner_n93.byte_length == (hxc_string){ (const uint8_t *)"state", 5, true, NULL }.byte_length && (hxc_l_tmp_string_equality_left_owner_n93.byte_length == 0 || memcmp(hxc_l_tmp_string_equality_left_owner_n93.data, (hxc_string){ (const uint8_t *)"state", 5, true, NULL }.data, hxc_l_tmp_string_equality_left_owner_n93.byte_length) == 0)));
      bool hxc_l_tmp_string_equality_result_result_n280 = hxc_l_tmp_string_equality_result_n94;
      bool hxc_l_tmp_short_circuit_result_n95 = hxc_l_tmp_string_equality_result_result_n280;
      if (hxc_l_tmp_string_equality_result_result_n280)
      {
        struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectState *hxc_l_tmp_load_result_n281 = hxc_l_state;
        hxc_l_gc_roots[136] = (const void *)hxc_l_tmp_load_result_n281;
        if (hxc_l_tmp_load_result_n281 == NULL)
        {
          abort();
        }
        hxc_string hxc_l_tmp_class_field_load_result_n282 = (*hxc_l_tmp_load_result_n281).hxc_base.hxc_id;
        hxc_l_gc_roots[137] = (const void *)hxc_l_state;
        int32_t hxc_l_tmp_class_field_load_result_n284 = (*hxc_l_state).hxc_base.hxc_line;
        hxc_l_gc_roots[138] = (const void *)hxc_l_state;
        int32_t hxc_l_tmp_class_field_load_result_n286 = (*hxc_l_state).hxc_base.hxc_column;
        struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_tmp_managed_class_result_n287 = NULL;
        if (hxc_gc_allocate(&hxc_program_gc, &hxc_caxecraft_content_RuntimeContentPack_RuntimeReference_descriptor, (void **)&hxc_l_tmp_managed_class_result_n287) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_gc_roots[139] = (const void *)hxc_l_tmp_managed_class_result_n287;
        hxc_compiler_constructor_caxecraft_content_RuntimeContentPack_RuntimeReference(hxc_l_tmp_managed_class_result_n287, hxc_l_tmp_class_field_load_result_n282, hxc_l_tmp_class_field_load_result_n284, hxc_l_tmp_class_field_load_result_n286);
        hxc_l_gc_roots[140] = (const void *)hxc_l_tmp_managed_class_result_n287;
        hxc_l_gc_roots[141] = (const void *)hxc_l_kinds;
        bool hxc_l_tmp_call_result_n289 = hxc_caxecraft_content_RuntimeContentPack_rejectReference(hxc_l_reader, hxc_l_tmp_managed_class_result_n287, (hxc_string){ (const uint8_t *)"statefulObject.states", 21, true, NULL }, (hxc_string){ (const uint8_t *)"state", 5, true, NULL }, hxc_l_kinds);
        hxc_l_tmp_short_circuit_result_n95 = !hxc_l_tmp_call_result_n289;
      }
      bool hxc_l_tmp_short_circuit_load_result_n290 = hxc_l_tmp_short_circuit_result_n95;
      if (hxc_string_release(&hxc_l_tmp_string_equality_left_owner_n93) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_l_tmp_short_circuit_load_result_n290)
      {
        if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
        {
          abort();
        }
        return false;
      }
    }
  }
  int32_t hxc_l_g_h94a1d1eb8132 = 0;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n291 = hxc_l_g_h94a1d1eb8132;
    int32_t hxc_l_tmp_array_length_result_n292;
    if (hxc_array_ref_length(hxc_l_editorObjects, &hxc_l_tmp_array_length_result_n292) != HXC_STATUS_OK)
    {
      abort();
    }
    if (!(hxc_l_tmp_load_result_n291 < hxc_l_tmp_array_length_result_n292))
    {
      break;
    }
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectDefinition *hxc_l_tmp_array_get_result_n294;
    if (hxc_array_ref_get_copy(hxc_l_editorObjects, (size_t)hxc_l_g_h94a1d1eb8132, &hxc_l_tmp_array_get_result_n294) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[142] = (const void *)hxc_l_tmp_array_get_result_n294;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectDefinition *hxc_l_entry_haa628f1bd869 = hxc_l_tmp_array_get_result_n294;
    hxc_l_g_h94a1d1eb8132 = hxc_i32_add_wrapping(hxc_l_g_h94a1d1eb8132, 1);
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectDefinition *hxc_l_tmp_load_result_n296 = hxc_l_entry_haa628f1bd869;
    hxc_l_gc_roots[143] = (const void *)hxc_l_tmp_load_result_n296;
    if (hxc_l_tmp_load_result_n296 == NULL)
    {
      abort();
    }
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind hxc_l_tmp_class_field_load_result_n297 = (*hxc_l_tmp_load_result_n296).hxc_recipe;
    hxc_l_gc_roots[144] = hxc_l_tmp_class_field_load_result_n297.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeStatefulEditorObject ? (const void *)hxc_l_tmp_class_field_load_result_n297.hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_objectType : NULL;
    hxc_l_gc_roots[145] = hxc_l_tmp_class_field_load_result_n297.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeStatefulEditorObject ? (const void *)hxc_l_tmp_class_field_load_result_n297.hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_initialState : NULL;
    hxc_l_gc_roots[146] = hxc_l_tmp_class_field_load_result_n297.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_tmp_class_field_load_result_n297.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_source.hxc_activeState : NULL;
    hxc_l_gc_roots[147] = hxc_l_tmp_class_field_load_result_n297.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_tmp_class_field_load_result_n297.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_source.hxc_initialState : NULL;
    hxc_l_gc_roots[148] = hxc_l_tmp_class_field_load_result_n297.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_tmp_class_field_load_result_n297.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_source.hxc_objectType : NULL;
    hxc_l_gc_roots[149] = hxc_l_tmp_class_field_load_result_n297.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_tmp_class_field_load_result_n297.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_target.hxc_activeState : NULL;
    hxc_l_gc_roots[150] = hxc_l_tmp_class_field_load_result_n297.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_tmp_class_field_load_result_n297.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_target.hxc_initialState : NULL;
    hxc_l_gc_roots[151] = hxc_l_tmp_class_field_load_result_n297.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_tmp_class_field_load_result_n297.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_target.hxc_objectType : NULL;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind hxc_l_g_hf6136f1929f7 = hxc_l_tmp_class_field_load_result_n297;
    hxc_l_gc_roots[152] = hxc_l_g_hf6136f1929f7.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeStatefulEditorObject ? (const void *)hxc_l_g_hf6136f1929f7.hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_objectType : NULL;
    hxc_l_gc_roots[153] = hxc_l_g_hf6136f1929f7.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeStatefulEditorObject ? (const void *)hxc_l_g_hf6136f1929f7.hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_initialState : NULL;
    hxc_l_gc_roots[154] = hxc_l_g_hf6136f1929f7.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_g_hf6136f1929f7.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_source.hxc_activeState : NULL;
    hxc_l_gc_roots[155] = hxc_l_g_hf6136f1929f7.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_g_hf6136f1929f7.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_source.hxc_initialState : NULL;
    hxc_l_gc_roots[156] = hxc_l_g_hf6136f1929f7.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_g_hf6136f1929f7.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_source.hxc_objectType : NULL;
    hxc_l_gc_roots[157] = hxc_l_g_hf6136f1929f7.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_g_hf6136f1929f7.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_target.hxc_activeState : NULL;
    hxc_l_gc_roots[158] = hxc_l_g_hf6136f1929f7.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_g_hf6136f1929f7.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_target.hxc_initialState : NULL;
    hxc_l_gc_roots[159] = hxc_l_g_hf6136f1929f7.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_g_hf6136f1929f7.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_target.hxc_objectType : NULL;
    switch (hxc_l_g_hf6136f1929f7.hxc_tag) {
      case hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeStatefulEditorObject:
        {
          hxc_l_gc_roots[160] = hxc_l_g_hf6136f1929f7.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeStatefulEditorObject ? (const void *)hxc_l_g_hf6136f1929f7.hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_objectType : NULL;
          hxc_l_gc_roots[161] = hxc_l_g_hf6136f1929f7.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeStatefulEditorObject ? (const void *)hxc_l_g_hf6136f1929f7.hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_initialState : NULL;
          hxc_l_gc_roots[162] = hxc_l_g_hf6136f1929f7.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_g_hf6136f1929f7.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_source.hxc_activeState : NULL;
          hxc_l_gc_roots[163] = hxc_l_g_hf6136f1929f7.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_g_hf6136f1929f7.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_source.hxc_initialState : NULL;
          hxc_l_gc_roots[164] = hxc_l_g_hf6136f1929f7.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_g_hf6136f1929f7.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_source.hxc_objectType : NULL;
          hxc_l_gc_roots[165] = hxc_l_g_hf6136f1929f7.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_g_hf6136f1929f7.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_target.hxc_activeState : NULL;
          hxc_l_gc_roots[166] = hxc_l_g_hf6136f1929f7.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_g_hf6136f1929f7.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_target.hxc_initialState : NULL;
          hxc_l_gc_roots[167] = hxc_l_g_hf6136f1929f7.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_g_hf6136f1929f7.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_target.hxc_objectType : NULL;
          if (hxc_l_g_hf6136f1929f7.hxc_tag != hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeStatefulEditorObject)
          {
            abort();
          }
          struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_tmp_enum_payload_project_n300 = hxc_l_g_hf6136f1929f7.hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_objectType;
          hxc_l_gc_roots[168] = (const void *)hxc_l_tmp_enum_payload_project_n300;
          struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_objectType = hxc_l_tmp_enum_payload_project_n300;
          hxc_l_gc_roots[169] = hxc_l_g_hf6136f1929f7.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeStatefulEditorObject ? (const void *)hxc_l_g_hf6136f1929f7.hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_objectType : NULL;
          hxc_l_gc_roots[170] = hxc_l_g_hf6136f1929f7.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeStatefulEditorObject ? (const void *)hxc_l_g_hf6136f1929f7.hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_initialState : NULL;
          hxc_l_gc_roots[171] = hxc_l_g_hf6136f1929f7.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_g_hf6136f1929f7.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_source.hxc_activeState : NULL;
          hxc_l_gc_roots[172] = hxc_l_g_hf6136f1929f7.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_g_hf6136f1929f7.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_source.hxc_initialState : NULL;
          hxc_l_gc_roots[173] = hxc_l_g_hf6136f1929f7.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_g_hf6136f1929f7.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_source.hxc_objectType : NULL;
          hxc_l_gc_roots[174] = hxc_l_g_hf6136f1929f7.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_g_hf6136f1929f7.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_target.hxc_activeState : NULL;
          hxc_l_gc_roots[175] = hxc_l_g_hf6136f1929f7.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_g_hf6136f1929f7.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_target.hxc_initialState : NULL;
          hxc_l_gc_roots[176] = hxc_l_g_hf6136f1929f7.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_g_hf6136f1929f7.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_target.hxc_objectType : NULL;
          if (hxc_l_g_hf6136f1929f7.hxc_tag != hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeStatefulEditorObject)
          {
            abort();
          }
          struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_tmp_enum_payload_project_n302 = hxc_l_g_hf6136f1929f7.hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_initialState;
          hxc_l_gc_roots[177] = (const void *)hxc_l_tmp_enum_payload_project_n302;
          struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_initialState = hxc_l_tmp_enum_payload_project_n302;
          struct hxc_array_ref *hxc_l_tmp_load_result_n303 = hxc_l_kinds;
          hxc_l_gc_roots[178] = (const void *)hxc_l_tmp_load_result_n303;
          struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_tmp_load_result_n304 = hxc_l_objectType;
          hxc_l_gc_roots[179] = (const void *)hxc_l_tmp_load_result_n304;
          hxc_l_gc_roots[180] = (const void *)hxc_l_initialState;
          struct hxc_array_ref *hxc_l_tmp_array_create_result_n306 = NULL;
          if (hxc_gc_allocate(&hxc_program_gc, &hxc_array_41c88330_descriptor, (void **)&hxc_l_tmp_array_create_result_n306) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_array_ref_init_in_place(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *), _Alignof(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *), NULL, NULL, NULL, NULL }, hxc_l_tmp_array_create_result_n306) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n306->value, &(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *){ hxc_l_initialState }) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_l_gc_roots[181] = (const void *)hxc_l_tmp_array_create_result_n306;
          bool hxc_l_tmp_call_result_n307 = hxc_caxecraft_content_RuntimeContentPack_validateEditorObjectStates(hxc_l_reader, hxc_l_tmp_load_result_n303, hxc_l_statefulObjects, hxc_l_tmp_load_result_n304, hxc_l_tmp_array_create_result_n306, (hxc_string){ (const uint8_t *)"objectType", 10, true, NULL }, (hxc_string){ (const uint8_t *)"initialState", 12, true, NULL });
          if (!hxc_l_tmp_call_result_n307)
          {
            if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
            {
              abort();
            }
            return false;
          }
          break;
        }
      case hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair:
        {
          hxc_l_gc_roots[182] = hxc_l_g_hf6136f1929f7.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeStatefulEditorObject ? (const void *)hxc_l_g_hf6136f1929f7.hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_objectType : NULL;
          hxc_l_gc_roots[183] = hxc_l_g_hf6136f1929f7.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeStatefulEditorObject ? (const void *)hxc_l_g_hf6136f1929f7.hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_initialState : NULL;
          hxc_l_gc_roots[184] = hxc_l_g_hf6136f1929f7.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_g_hf6136f1929f7.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_source.hxc_activeState : NULL;
          hxc_l_gc_roots[185] = hxc_l_g_hf6136f1929f7.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_g_hf6136f1929f7.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_source.hxc_initialState : NULL;
          hxc_l_gc_roots[186] = hxc_l_g_hf6136f1929f7.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_g_hf6136f1929f7.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_source.hxc_objectType : NULL;
          hxc_l_gc_roots[187] = hxc_l_g_hf6136f1929f7.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_g_hf6136f1929f7.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_target.hxc_activeState : NULL;
          hxc_l_gc_roots[188] = hxc_l_g_hf6136f1929f7.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_g_hf6136f1929f7.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_target.hxc_initialState : NULL;
          hxc_l_gc_roots[189] = hxc_l_g_hf6136f1929f7.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_g_hf6136f1929f7.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_target.hxc_objectType : NULL;
          if (hxc_l_g_hf6136f1929f7.hxc_tag != hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair)
          {
            abort();
          }
          struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulTransitionRecipe hxc_l_tmp_enum_payload_project_n309 = hxc_l_g_hf6136f1929f7.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_source;
          hxc_l_gc_roots[190] = (const void *)hxc_l_tmp_enum_payload_project_n309.hxc_activeState;
          hxc_l_gc_roots[191] = (const void *)hxc_l_tmp_enum_payload_project_n309.hxc_initialState;
          hxc_l_gc_roots[192] = (const void *)hxc_l_tmp_enum_payload_project_n309.hxc_objectType;
          struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulTransitionRecipe hxc_l_source = hxc_l_tmp_enum_payload_project_n309;
          hxc_l_gc_roots[193] = hxc_l_g_hf6136f1929f7.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeStatefulEditorObject ? (const void *)hxc_l_g_hf6136f1929f7.hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_objectType : NULL;
          hxc_l_gc_roots[194] = hxc_l_g_hf6136f1929f7.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeStatefulEditorObject ? (const void *)hxc_l_g_hf6136f1929f7.hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_initialState : NULL;
          hxc_l_gc_roots[195] = hxc_l_g_hf6136f1929f7.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_g_hf6136f1929f7.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_source.hxc_activeState : NULL;
          hxc_l_gc_roots[196] = hxc_l_g_hf6136f1929f7.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_g_hf6136f1929f7.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_source.hxc_initialState : NULL;
          hxc_l_gc_roots[197] = hxc_l_g_hf6136f1929f7.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_g_hf6136f1929f7.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_source.hxc_objectType : NULL;
          hxc_l_gc_roots[198] = hxc_l_g_hf6136f1929f7.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_g_hf6136f1929f7.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_target.hxc_activeState : NULL;
          hxc_l_gc_roots[199] = hxc_l_g_hf6136f1929f7.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_g_hf6136f1929f7.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_target.hxc_initialState : NULL;
          hxc_l_gc_roots[200] = hxc_l_g_hf6136f1929f7.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_g_hf6136f1929f7.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_target.hxc_objectType : NULL;
          if (hxc_l_g_hf6136f1929f7.hxc_tag != hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair)
          {
            abort();
          }
          struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulTransitionRecipe hxc_l_tmp_enum_payload_project_n311 = hxc_l_g_hf6136f1929f7.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_target;
          hxc_l_gc_roots[201] = (const void *)hxc_l_tmp_enum_payload_project_n311.hxc_activeState;
          hxc_l_gc_roots[202] = (const void *)hxc_l_tmp_enum_payload_project_n311.hxc_initialState;
          hxc_l_gc_roots[203] = (const void *)hxc_l_tmp_enum_payload_project_n311.hxc_objectType;
          struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulTransitionRecipe hxc_l_target = hxc_l_tmp_enum_payload_project_n311;
          struct hxc_array_ref *hxc_l_tmp_load_result_n312 = hxc_l_kinds;
          hxc_l_gc_roots[204] = (const void *)hxc_l_tmp_load_result_n312;
          struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_tmp_record_field_load_result_n313 = hxc_l_source.hxc_objectType;
          hxc_l_gc_roots[205] = (const void *)hxc_l_tmp_record_field_load_result_n313;
          struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_tmp_record_field_load_result_n314 = hxc_l_source.hxc_initialState;
          hxc_l_gc_roots[206] = (const void *)hxc_l_tmp_record_field_load_result_n314;
          hxc_l_gc_roots[207] = (const void *)hxc_l_source.hxc_activeState;
          struct hxc_array_ref *hxc_l_tmp_array_create_result_n316 = NULL;
          if (hxc_gc_allocate(&hxc_program_gc, &hxc_array_41c88330_descriptor, (void **)&hxc_l_tmp_array_create_result_n316) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_array_ref_init_in_place(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *), _Alignof(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *), NULL, NULL, NULL, NULL }, hxc_l_tmp_array_create_result_n316) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n316->value, &(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *){ hxc_l_tmp_record_field_load_result_n314 }) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n316->value, &(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *){ hxc_l_source.hxc_activeState }) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_l_gc_roots[208] = (const void *)hxc_l_tmp_array_create_result_n316;
          bool hxc_l_tmp_call_result_n317 = hxc_caxecraft_content_RuntimeContentPack_validateEditorObjectStates(hxc_l_reader, hxc_l_tmp_load_result_n312, hxc_l_statefulObjects, hxc_l_tmp_record_field_load_result_n313, hxc_l_tmp_array_create_result_n316, (hxc_string){ (const uint8_t *)"objectType", 10, true, NULL }, (hxc_string){ (const uint8_t *)"sourceState", 11, true, NULL });
          bool hxc_l_tmp_short_circuit_result_n103 = !hxc_l_tmp_call_result_n317;
          if (!!hxc_l_tmp_call_result_n317)
          {
            struct hxc_array_ref *hxc_l_tmp_load_result_n318 = hxc_l_kinds;
            hxc_l_gc_roots[209] = (const void *)hxc_l_tmp_load_result_n318;
            struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_tmp_record_field_load_result_n319 = hxc_l_target.hxc_objectType;
            hxc_l_gc_roots[210] = (const void *)hxc_l_tmp_record_field_load_result_n319;
            struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_tmp_record_field_load_result_n320 = hxc_l_target.hxc_initialState;
            hxc_l_gc_roots[211] = (const void *)hxc_l_tmp_record_field_load_result_n320;
            hxc_l_gc_roots[212] = (const void *)hxc_l_target.hxc_activeState;
            struct hxc_array_ref *hxc_l_tmp_array_create_result_n322 = NULL;
            if (hxc_gc_allocate(&hxc_program_gc, &hxc_array_41c88330_descriptor, (void **)&hxc_l_tmp_array_create_result_n322) != HXC_STATUS_OK)
            {
              abort();
            }
            if (hxc_array_ref_init_in_place(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *), _Alignof(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *), NULL, NULL, NULL, NULL }, hxc_l_tmp_array_create_result_n322) != HXC_STATUS_OK)
            {
              abort();
            }
            if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n322->value, &(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *){ hxc_l_tmp_record_field_load_result_n320 }) != HXC_STATUS_OK)
            {
              abort();
            }
            if (hxc_array_push_copy(&hxc_l_tmp_array_create_result_n322->value, &(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *){ hxc_l_target.hxc_activeState }) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_gc_roots[213] = (const void *)hxc_l_tmp_array_create_result_n322;
            bool hxc_l_tmp_call_result_n323 = hxc_caxecraft_content_RuntimeContentPack_validateEditorObjectStates(hxc_l_reader, hxc_l_tmp_load_result_n318, hxc_l_statefulObjects, hxc_l_tmp_record_field_load_result_n319, hxc_l_tmp_array_create_result_n322, (hxc_string){ (const uint8_t *)"targetObjectType", 16, true, NULL }, (hxc_string){ (const uint8_t *)"targetState", 11, true, NULL });
            hxc_l_tmp_short_circuit_result_n103 = !hxc_l_tmp_call_result_n323;
          }
          if (hxc_l_tmp_short_circuit_result_n103)
          {
            if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
            {
              abort();
            }
            return false;
          }
          break;
        }
      default:
        {
          abort();
        }
    }
  }
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return true;
}

bool hxc_caxecraft_content_RuntimeContentPack_validatePair(struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_reader, hxc_string hxc_l_path, struct hxc_caxecraft_content_RuntimeContentPack_RuntimeLocatedId *hxc_l_previous, struct hxc_caxecraft_content_RuntimeContentPack_RuntimeLocatedId *hxc_l_current)
{
  const void *volatile hxc_l_gc_roots[2] = { NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_previous;
  hxc_l_gc_roots[1] = (const void *)hxc_l_current;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 2, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_enum_payload_0_owner_n5 = { 0 };
  struct hxc_caxecraft_content_RuntimeSchemaErrorKind hxc_l_tmp_instance_call_argument_2_owner_n6 = { 0 };
  struct hxc_caxecraft_content_RuntimeSchemaErrorKind hxc_l_tmp_instance_call_argument_2_owner_n9 = { 0 };
  if (hxc_l_previous == NULL)
  {
    abort();
  }
  hxc_string hxc_l_tmp_class_field_load_result_n0 = (*hxc_l_previous).hxc_id;
  if (hxc_l_current == NULL)
  {
    abort();
  }
  hxc_string hxc_l_tmp_class_field_load_result_n1 = (*hxc_l_current).hxc_id;
  int32_t hxc_l_tmp_call_result_n2 = hxc_caxecraft_content_RuntimeSchemaReader_compareUtf8(hxc_l_tmp_class_field_load_result_n0, hxc_l_tmp_class_field_load_result_n1);
  int32_t hxc_l_comparison = hxc_l_tmp_call_result_n2;
  if (hxc_l_comparison > 0)
  {
    if (hxc_l_reader == NULL)
    {
      abort();
    }
    int32_t hxc_l_tmp_class_field_load_result_n4 = (*hxc_l_current).hxc_line;
    int32_t hxc_l_tmp_class_field_load_result_n5 = (*hxc_l_current).hxc_column;
    hxc_l_tmp_enum_payload_0_owner_n5 = hxc_l_path;
    if (hxc_string_retain(hxc_l_tmp_enum_payload_0_owner_n5) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_instance_call_argument_2_owner_n6 = (struct hxc_caxecraft_content_RuntimeSchemaErrorKind){ .hxc_tag = hxc_caxecraft_content_RuntimeSchemaErrorKind_SchemaNonCanonicalOrder, .hxc_payload.hxc_SchemaNonCanonicalOrder.hxc_path = hxc_l_tmp_enum_payload_0_owner_n5 };
    hxc_caxecraft_content_RuntimeSchemaReader_rejectAt(hxc_l_reader, hxc_l_tmp_class_field_load_result_n4, hxc_l_tmp_class_field_load_result_n5, hxc_l_tmp_instance_call_argument_2_owner_n6);
    hxc_enum_7ebbe54d_destroy(&hxc_l_tmp_instance_call_argument_2_owner_n6);
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return false;
  }
  if (!(hxc_l_comparison == 0))
  {
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return true;
  }
  if (hxc_l_reader == NULL)
  {
    abort();
  }
  int32_t hxc_l_tmp_class_field_load_result_n10 = (*hxc_l_current).hxc_line;
  int32_t hxc_l_tmp_class_field_load_result_n11 = (*hxc_l_current).hxc_column;
  hxc_string hxc_l_tmp_enum_payload_0_owner_n7 = hxc_l_path;
  if (hxc_string_retain(hxc_l_tmp_enum_payload_0_owner_n7) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_enum_payload_0_owned_load_result_n12 = hxc_l_tmp_enum_payload_0_owner_n7;
  hxc_string hxc_l_tmp_class_field_load_result_n13 = (*hxc_l_current).hxc_id;
  hxc_string hxc_l_tmp_enum_payload_1_owner_n8 = hxc_l_tmp_class_field_load_result_n13;
  if (hxc_string_retain(hxc_l_tmp_enum_payload_1_owner_n8) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_tmp_instance_call_argument_2_owner_n9 = (struct hxc_caxecraft_content_RuntimeSchemaErrorKind){ .hxc_tag = hxc_caxecraft_content_RuntimeSchemaErrorKind_SchemaDuplicateId, .hxc_payload.hxc_SchemaDuplicateId.hxc_path = hxc_l_tmp_enum_payload_0_owned_load_result_n12, .hxc_payload.hxc_SchemaDuplicateId.hxc_id = hxc_l_tmp_enum_payload_1_owner_n8 };
  hxc_caxecraft_content_RuntimeSchemaReader_rejectAt(hxc_l_reader, hxc_l_tmp_class_field_load_result_n10, hxc_l_tmp_class_field_load_result_n11, hxc_l_tmp_instance_call_argument_2_owner_n9);
  hxc_enum_7ebbe54d_destroy(&hxc_l_tmp_instance_call_argument_2_owner_n9);
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return false;
}

bool hxc_caxecraft_content_RuntimeContentPack_validateStatefulObjectOrder(struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_reader, hxc_string hxc_l_path, struct hxc_array_ref *hxc_l_values)
{
  const void *volatile hxc_l_gc_roots[5] = { NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_values;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 5, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_g = 1;
  int32_t hxc_l_tmp_array_length_result_n0;
  if (hxc_array_ref_length(hxc_l_values, &hxc_l_tmp_array_length_result_n0) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_g1 = hxc_l_tmp_array_length_result_n0;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n1 = hxc_l_g;
    if (!(hxc_l_tmp_load_result_n1 < hxc_l_g1))
    {
      break;
    }
    int32_t hxc_l_tmp_increment_load_result_n3 = hxc_l_g;
    hxc_l_g = hxc_i32_add_wrapping(hxc_l_tmp_increment_load_result_n3, 1);
    int32_t hxc_l_index = hxc_l_tmp_increment_load_result_n3;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectDefinition *hxc_l_tmp_array_get_result_n5;
    if (hxc_array_ref_get_copy(hxc_l_values, (size_t)hxc_i32_subtract_wrapping(hxc_l_index, 1), &hxc_l_tmp_array_get_result_n5) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_array_get_result_n5;
    hxc_l_gc_roots[2] = (const void *)(hxc_l_tmp_array_get_result_n5 == NULL ? NULL : &hxc_l_tmp_array_get_result_n5->hxc_base);
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectDefinition *hxc_l_tmp_array_get_result_n7;
    if (hxc_array_ref_get_copy(hxc_l_values, (size_t)hxc_l_index, &hxc_l_tmp_array_get_result_n7) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[3] = (const void *)hxc_l_tmp_array_get_result_n7;
    hxc_l_gc_roots[4] = (const void *)(hxc_l_tmp_array_get_result_n7 == NULL ? NULL : &hxc_l_tmp_array_get_result_n7->hxc_base);
    bool hxc_l_tmp_call_result_n8 = hxc_caxecraft_content_RuntimeContentPack_validatePair(hxc_l_reader, hxc_l_path, hxc_l_tmp_array_get_result_n5 == NULL ? NULL : &hxc_l_tmp_array_get_result_n5->hxc_base, hxc_l_tmp_array_get_result_n7 == NULL ? NULL : &hxc_l_tmp_array_get_result_n7->hxc_base);
    if (!hxc_l_tmp_call_result_n8)
    {
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return false;
    }
  }
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return true;
}

bool hxc_caxecraft_content_RuntimeContentPack_validateStatefulObjectStateOrder(struct hxc_caxecraft_content_RuntimeSchemaReader *hxc_l_reader, hxc_string hxc_l_path, struct hxc_array_ref *hxc_l_values)
{
  const void *volatile hxc_l_gc_roots[5] = { NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_values;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 5, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_g = 1;
  int32_t hxc_l_tmp_array_length_result_n0;
  if (hxc_array_ref_length(hxc_l_values, &hxc_l_tmp_array_length_result_n0) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_g1 = hxc_l_tmp_array_length_result_n0;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n1 = hxc_l_g;
    if (!(hxc_l_tmp_load_result_n1 < hxc_l_g1))
    {
      break;
    }
    int32_t hxc_l_tmp_increment_load_result_n3 = hxc_l_g;
    hxc_l_g = hxc_i32_add_wrapping(hxc_l_tmp_increment_load_result_n3, 1);
    int32_t hxc_l_index = hxc_l_tmp_increment_load_result_n3;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectState *hxc_l_tmp_array_get_result_n5;
    if (hxc_array_ref_get_copy(hxc_l_values, (size_t)hxc_i32_subtract_wrapping(hxc_l_index, 1), &hxc_l_tmp_array_get_result_n5) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_array_get_result_n5;
    hxc_l_gc_roots[2] = (const void *)(hxc_l_tmp_array_get_result_n5 == NULL ? NULL : &hxc_l_tmp_array_get_result_n5->hxc_base);
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectState *hxc_l_tmp_array_get_result_n7;
    if (hxc_array_ref_get_copy(hxc_l_values, (size_t)hxc_l_index, &hxc_l_tmp_array_get_result_n7) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[3] = (const void *)hxc_l_tmp_array_get_result_n7;
    hxc_l_gc_roots[4] = (const void *)(hxc_l_tmp_array_get_result_n7 == NULL ? NULL : &hxc_l_tmp_array_get_result_n7->hxc_base);
    bool hxc_l_tmp_call_result_n8 = hxc_caxecraft_content_RuntimeContentPack_validatePair(hxc_l_reader, hxc_l_path, hxc_l_tmp_array_get_result_n5 == NULL ? NULL : &hxc_l_tmp_array_get_result_n5->hxc_base, hxc_l_tmp_array_get_result_n7 == NULL ? NULL : &hxc_l_tmp_array_get_result_n7->hxc_base);
    if (!hxc_l_tmp_call_result_n8)
    {
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return false;
    }
  }
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return true;
}

hxc_string hxc_caxecraft_content_RuntimeContentRegistry_blockContentIdForStorageCode(struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_self, int32_t hxc_l_code)
{
  const void *volatile hxc_l_gc_roots[7] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 7, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_returned_string_owner_n5 = { 0 };
  int32_t hxc_l_g = 0;
  if (hxc_l_self == NULL)
  {
    abort();
  }
  struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n0 = (*hxc_l_self).hxc_blocks;
  hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_class_field_load_result_n0;
  struct hxc_array_ref *hxc_l_g1 = hxc_l_tmp_class_field_load_result_n0;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n1 = hxc_l_g;
    hxc_l_gc_roots[2] = (const void *)hxc_l_g1;
    int32_t hxc_l_tmp_array_length_result_n3;
    if (hxc_array_ref_length(hxc_l_g1, &hxc_l_tmp_array_length_result_n3) != HXC_STATUS_OK)
    {
      abort();
    }
    if (!(hxc_l_tmp_load_result_n1 < hxc_l_tmp_array_length_result_n3))
    {
      break;
    }
    struct hxc_array_ref *hxc_l_tmp_load_result_n4 = hxc_l_g1;
    hxc_l_gc_roots[3] = (const void *)hxc_l_tmp_load_result_n4;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeBlockDefinition *hxc_l_tmp_array_get_result_n6;
    if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n4, (size_t)hxc_l_g, &hxc_l_tmp_array_get_result_n6) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[4] = (const void *)hxc_l_tmp_array_get_result_n6;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeBlockDefinition *hxc_l_block = hxc_l_tmp_array_get_result_n6;
    hxc_l_g = hxc_i32_add_wrapping(hxc_l_g, 1);
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeBlockDefinition *hxc_l_tmp_load_result_n8 = hxc_l_block;
    hxc_l_gc_roots[5] = (const void *)hxc_l_tmp_load_result_n8;
    if (hxc_l_tmp_load_result_n8 == NULL)
    {
      abort();
    }
    int32_t hxc_l_tmp_class_field_load_result_n9 = (*hxc_l_tmp_load_result_n8).hxc_storageCode;
    if (hxc_l_tmp_class_field_load_result_n9 == hxc_l_code)
    {
      struct hxc_caxecraft_content_RuntimeContentPack_RuntimeBlockDefinition *hxc_l_tmp_load_result_n10 = hxc_l_block;
      hxc_l_gc_roots[6] = (const void *)hxc_l_tmp_load_result_n10;
      if (hxc_l_tmp_load_result_n10 == NULL)
      {
        abort();
      }
      hxc_string hxc_l_tmp_class_field_load_result_n11 = (*hxc_l_tmp_load_result_n10).hxc_base.hxc_id;
      hxc_l_tmp_returned_string_owner_n5 = hxc_l_tmp_class_field_load_result_n11;
      if (hxc_string_retain(hxc_l_tmp_returned_string_owner_n5) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return hxc_l_tmp_returned_string_owner_n5;
    }
  }
  hxc_string hxc_l_tmp_returned_string_owner_n6 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
  if (hxc_string_retain(hxc_l_tmp_returned_string_owner_n6) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return hxc_l_tmp_returned_string_owner_n6;
}

hxc_string hxc_caxecraft_content_RuntimeContentRegistry_blockIdAt(struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_self, int32_t hxc_l_index)
{
  const void *volatile hxc_l_gc_roots[4] = { NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 4, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_returned_string_owner_n4 = { 0 };
  bool hxc_l_tmp_short_circuit_result_n2 = hxc_l_index < 0;
  if (!(hxc_l_index < 0))
  {
    if (hxc_l_self == NULL)
    {
      abort();
    }
    struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n0 = (*hxc_l_self).hxc_blocks;
    hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_class_field_load_result_n0;
    int32_t hxc_l_tmp_array_length_result_n1;
    if (hxc_array_ref_length(hxc_l_tmp_class_field_load_result_n0, &hxc_l_tmp_array_length_result_n1) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_short_circuit_result_n2 = hxc_l_index >= hxc_l_tmp_array_length_result_n1;
  }
  if (!hxc_l_tmp_short_circuit_result_n2)
  {
    if (hxc_l_self == NULL)
    {
      abort();
    }
    struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n4 = (*hxc_l_self).hxc_blocks;
    hxc_l_gc_roots[2] = (const void *)hxc_l_tmp_class_field_load_result_n4;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeBlockDefinition *hxc_l_tmp_array_get_result_n5;
    if (hxc_array_ref_get_copy(hxc_l_tmp_class_field_load_result_n4, (size_t)hxc_l_index, &hxc_l_tmp_array_get_result_n5) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[3] = (const void *)hxc_l_tmp_array_get_result_n5;
    if (hxc_l_tmp_array_get_result_n5 == NULL)
    {
      abort();
    }
    hxc_string hxc_l_tmp_class_field_load_result_n6 = (*hxc_l_tmp_array_get_result_n5).hxc_base.hxc_id;
    hxc_l_tmp_returned_string_owner_n4 = hxc_l_tmp_class_field_load_result_n6;
    if (hxc_string_retain(hxc_l_tmp_returned_string_owner_n4) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return hxc_l_tmp_returned_string_owner_n4;
  }
  hxc_string hxc_l_tmp_returned_string_owner_n3 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
  if (hxc_string_retain(hxc_l_tmp_returned_string_owner_n3) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return hxc_l_tmp_returned_string_owner_n3;
}

int32_t hxc_caxecraft_content_RuntimeContentRegistry_blockStorageCode(struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_self, hxc_string hxc_l_id)
{
  const void *volatile hxc_l_gc_roots[5] = { NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 5, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_l_self == NULL)
  {
    abort();
  }
  struct hxc_caxecraft_content_RuntimeContentPack_RuntimeBlockDefinition *hxc_l_tmp_instance_call_result_n0 = hxc_caxecraft_content_RuntimeContentRegistry_findBlock(hxc_l_self, hxc_l_id);
  hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_instance_call_result_n0;
  struct hxc_caxecraft_content_RuntimeContentPack_RuntimeBlockDefinition *hxc_l_block = hxc_l_tmp_instance_call_result_n0;
  hxc_l_gc_roots[2] = (const void *)hxc_l_block;
  hxc_l_gc_roots[3] = (const void *)NULL;
  if (!(hxc_l_block == NULL))
  {
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeBlockDefinition *hxc_l_tmp_load_result_n2 = hxc_l_block;
    hxc_l_gc_roots[4] = (const void *)hxc_l_tmp_load_result_n2;
    if (hxc_l_tmp_load_result_n2 == NULL)
    {
      abort();
    }
    int32_t hxc_l_tmp_class_field_load_result_n3 = (*hxc_l_tmp_load_result_n2).hxc_storageCode;
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return hxc_l_tmp_class_field_load_result_n3;
  }
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return -1;
}

struct hxc_caxecraft_domain_AquaticProfile hxc_caxecraft_content_RuntimeContentRegistry_defaultAquaticProfile(struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_self)
{
  const void *volatile hxc_l_gc_roots[5] = { NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 5, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_l_self == NULL)
  {
    abort();
  }
  hxc_string hxc_l_tmp_class_field_load_result_n0 = (*hxc_l_self).hxc_defaultAquaticProfileId;
  struct hxc_caxecraft_content_RuntimeContentPack_RuntimeAquaticDefinition *hxc_l_tmp_instance_call_result_n1 = hxc_caxecraft_content_RuntimeContentRegistry_findAquatic(hxc_l_self, hxc_l_tmp_class_field_load_result_n0);
  hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_instance_call_result_n1;
  struct hxc_caxecraft_content_RuntimeContentPack_RuntimeAquaticDefinition *hxc_l_definition = hxc_l_tmp_instance_call_result_n1;
  hxc_l_gc_roots[2] = (const void *)hxc_l_definition;
  hxc_l_gc_roots[3] = (const void *)NULL;
  if (!(hxc_l_definition == NULL))
  {
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeAquaticDefinition *hxc_l_tmp_load_result_n4 = hxc_l_definition;
    hxc_l_gc_roots[4] = (const void *)hxc_l_tmp_load_result_n4;
    if (hxc_l_tmp_load_result_n4 == NULL)
    {
      abort();
    }
    struct hxc_caxecraft_domain_AquaticProfile hxc_l_tmp_instance_call_result_n5 = hxc_caxecraft_content_RuntimeContentPack_RuntimeAquaticDefinition_profile(hxc_l_tmp_load_result_n4);
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return hxc_l_tmp_instance_call_result_n5;
  }
  struct hxc_caxecraft_domain_AquaticProfile hxc_l_tmp_call_result_n3 = hxc_caxecraft_domain_Aquatics_profile(1, 1, 0.0, 0.0, 0.0, 0.0, 0.0, 1, false, false);
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return hxc_l_tmp_call_result_n3;
}

hxc_string hxc_caxecraft_content_RuntimeContentRegistry_defaultEditorBlockId(struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_self)
{
  const void *volatile hxc_l_gc_roots[14] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 14, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_returned_string_owner_n11 = { 0 };
  hxc_string hxc_l_tmp_returned_string_owner_n6 = { 0 };
  int32_t hxc_l_g_h8e9b5a266043 = 0;
  if (hxc_l_self == NULL)
  {
    abort();
  }
  struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n0 = (*hxc_l_self).hxc_blocks;
  hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_class_field_load_result_n0;
  struct hxc_array_ref *hxc_l_g1_hf10215e1e9b5 = hxc_l_tmp_class_field_load_result_n0;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n1 = hxc_l_g_h8e9b5a266043;
    hxc_l_gc_roots[2] = (const void *)hxc_l_g1_hf10215e1e9b5;
    int32_t hxc_l_tmp_array_length_result_n3;
    if (hxc_array_ref_length(hxc_l_g1_hf10215e1e9b5, &hxc_l_tmp_array_length_result_n3) != HXC_STATUS_OK)
    {
      abort();
    }
    if (!(hxc_l_tmp_load_result_n1 < hxc_l_tmp_array_length_result_n3))
    {
      break;
    }
    struct hxc_array_ref *hxc_l_tmp_load_result_n4 = hxc_l_g1_hf10215e1e9b5;
    hxc_l_gc_roots[3] = (const void *)hxc_l_tmp_load_result_n4;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeBlockDefinition *hxc_l_tmp_array_get_result_n6;
    if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n4, (size_t)hxc_l_g_h8e9b5a266043, &hxc_l_tmp_array_get_result_n6) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[4] = (const void *)hxc_l_tmp_array_get_result_n6;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeBlockDefinition *hxc_l_block_h3bd97fb29052 = hxc_l_tmp_array_get_result_n6;
    hxc_l_g_h8e9b5a266043 = hxc_i32_add_wrapping(hxc_l_g_h8e9b5a266043, 1);
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeBlockDefinition *hxc_l_tmp_load_result_n8 = hxc_l_block_h3bd97fb29052;
    hxc_l_gc_roots[5] = (const void *)hxc_l_tmp_load_result_n8;
    if (hxc_l_tmp_load_result_n8 == NULL)
    {
      abort();
    }
    hxc_string hxc_l_tmp_class_field_load_result_n9 = (*hxc_l_tmp_load_result_n8).hxc_base.hxc_id;
    hxc_string hxc_l_tmp_class_field_load_result_n10 = (*hxc_l_self).hxc_airBlock;
    bool hxc_l_tmp_string_equality_result_n4 = !(hxc_l_tmp_class_field_load_result_n9.data == NULL || hxc_l_tmp_class_field_load_result_n10.data == NULL ? hxc_l_tmp_class_field_load_result_n9.data == hxc_l_tmp_class_field_load_result_n10.data : hxc_l_tmp_class_field_load_result_n9.byte_length == hxc_l_tmp_class_field_load_result_n10.byte_length && (hxc_l_tmp_class_field_load_result_n9.byte_length == 0 || memcmp(hxc_l_tmp_class_field_load_result_n9.data, hxc_l_tmp_class_field_load_result_n10.data, hxc_l_tmp_class_field_load_result_n9.byte_length) == 0));
    bool hxc_l_tmp_string_equality_result_result_n12 = hxc_l_tmp_string_equality_result_n4;
    bool hxc_l_tmp_short_circuit_result_n5 = hxc_l_tmp_string_equality_result_result_n12;
    if (hxc_l_tmp_string_equality_result_result_n12)
    {
      struct hxc_caxecraft_content_RuntimeContentPack_RuntimeBlockDefinition *hxc_l_tmp_load_result_n13 = hxc_l_block_h3bd97fb29052;
      hxc_l_gc_roots[7] = (const void *)hxc_l_tmp_load_result_n13;
      if (hxc_l_tmp_load_result_n13 == NULL)
      {
        abort();
      }
      bool hxc_l_tmp_class_field_load_result_n14 = (*hxc_l_tmp_load_result_n13).hxc_collectable;
      hxc_l_tmp_short_circuit_result_n5 = hxc_l_tmp_class_field_load_result_n14;
    }
    if (hxc_l_tmp_short_circuit_result_n5)
    {
      struct hxc_caxecraft_content_RuntimeContentPack_RuntimeBlockDefinition *hxc_l_tmp_load_result_n16 = hxc_l_block_h3bd97fb29052;
      hxc_l_gc_roots[8] = (const void *)hxc_l_tmp_load_result_n16;
      if (hxc_l_tmp_load_result_n16 == NULL)
      {
        abort();
      }
      hxc_string hxc_l_tmp_class_field_load_result_n17 = (*hxc_l_tmp_load_result_n16).hxc_base.hxc_id;
      hxc_l_tmp_returned_string_owner_n6 = hxc_l_tmp_class_field_load_result_n17;
      if (hxc_string_retain(hxc_l_tmp_returned_string_owner_n6) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return hxc_l_tmp_returned_string_owner_n6;
    }
  }
  int32_t hxc_l_g_h33ecc9092dd8 = 0;
  struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n19 = (*hxc_l_self).hxc_blocks;
  hxc_l_gc_roots[6] = (const void *)hxc_l_tmp_class_field_load_result_n19;
  struct hxc_array_ref *hxc_l_g1_h6a9d9697426e = hxc_l_tmp_class_field_load_result_n19;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n20 = hxc_l_g_h33ecc9092dd8;
    hxc_l_gc_roots[9] = (const void *)hxc_l_g1_h6a9d9697426e;
    int32_t hxc_l_tmp_array_length_result_n22;
    if (hxc_array_ref_length(hxc_l_g1_h6a9d9697426e, &hxc_l_tmp_array_length_result_n22) != HXC_STATUS_OK)
    {
      abort();
    }
    if (!(hxc_l_tmp_load_result_n20 < hxc_l_tmp_array_length_result_n22))
    {
      break;
    }
    struct hxc_array_ref *hxc_l_tmp_load_result_n23 = hxc_l_g1_h6a9d9697426e;
    hxc_l_gc_roots[10] = (const void *)hxc_l_tmp_load_result_n23;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeBlockDefinition *hxc_l_tmp_array_get_result_n25;
    if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n23, (size_t)hxc_l_g_h33ecc9092dd8, &hxc_l_tmp_array_get_result_n25) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[11] = (const void *)hxc_l_tmp_array_get_result_n25;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeBlockDefinition *hxc_l_block_h6de5ba344760 = hxc_l_tmp_array_get_result_n25;
    hxc_l_g_h33ecc9092dd8 = hxc_i32_add_wrapping(hxc_l_g_h33ecc9092dd8, 1);
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeBlockDefinition *hxc_l_tmp_load_result_n27 = hxc_l_block_h6de5ba344760;
    hxc_l_gc_roots[12] = (const void *)hxc_l_tmp_load_result_n27;
    if (hxc_l_tmp_load_result_n27 == NULL)
    {
      abort();
    }
    hxc_string hxc_l_tmp_class_field_load_result_n28 = (*hxc_l_tmp_load_result_n27).hxc_base.hxc_id;
    hxc_string hxc_l_tmp_class_field_load_result_n29 = (*hxc_l_self).hxc_airBlock;
    bool hxc_l_tmp_string_equality_result_n10 = !(hxc_l_tmp_class_field_load_result_n28.data == NULL || hxc_l_tmp_class_field_load_result_n29.data == NULL ? hxc_l_tmp_class_field_load_result_n28.data == hxc_l_tmp_class_field_load_result_n29.data : hxc_l_tmp_class_field_load_result_n28.byte_length == hxc_l_tmp_class_field_load_result_n29.byte_length && (hxc_l_tmp_class_field_load_result_n28.byte_length == 0 || memcmp(hxc_l_tmp_class_field_load_result_n28.data, hxc_l_tmp_class_field_load_result_n29.data, hxc_l_tmp_class_field_load_result_n28.byte_length) == 0));
    if (hxc_l_tmp_string_equality_result_n10)
    {
      struct hxc_caxecraft_content_RuntimeContentPack_RuntimeBlockDefinition *hxc_l_tmp_load_result_n32 = hxc_l_block_h6de5ba344760;
      hxc_l_gc_roots[13] = (const void *)hxc_l_tmp_load_result_n32;
      if (hxc_l_tmp_load_result_n32 == NULL)
      {
        abort();
      }
      hxc_string hxc_l_tmp_class_field_load_result_n33 = (*hxc_l_tmp_load_result_n32).hxc_base.hxc_id;
      hxc_l_tmp_returned_string_owner_n11 = hxc_l_tmp_class_field_load_result_n33;
      if (hxc_string_retain(hxc_l_tmp_returned_string_owner_n11) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return hxc_l_tmp_returned_string_owner_n11;
    }
  }
  hxc_string hxc_l_tmp_class_field_load_result_n35 = (*hxc_l_self).hxc_airBlock;
  hxc_string hxc_l_tmp_returned_string_owner_n12 = hxc_l_tmp_class_field_load_result_n35;
  if (hxc_string_retain(hxc_l_tmp_returned_string_owner_n12) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return hxc_l_tmp_returned_string_owner_n12;
}

int32_t hxc_caxecraft_content_RuntimeContentRegistry_dropQuantityById(struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_self, hxc_string hxc_l_id)
{
  const void *volatile hxc_l_gc_roots[7] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 7, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_g = 0;
  if (hxc_l_self == NULL)
  {
    abort();
  }
  struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n0 = (*hxc_l_self).hxc_drops;
  hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_class_field_load_result_n0;
  struct hxc_array_ref *hxc_l_g1 = hxc_l_tmp_class_field_load_result_n0;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n1 = hxc_l_g;
    hxc_l_gc_roots[2] = (const void *)hxc_l_g1;
    int32_t hxc_l_tmp_array_length_result_n3;
    if (hxc_array_ref_length(hxc_l_g1, &hxc_l_tmp_array_length_result_n3) != HXC_STATUS_OK)
    {
      abort();
    }
    if (!(hxc_l_tmp_load_result_n1 < hxc_l_tmp_array_length_result_n3))
    {
      break;
    }
    struct hxc_array_ref *hxc_l_tmp_load_result_n4 = hxc_l_g1;
    hxc_l_gc_roots[3] = (const void *)hxc_l_tmp_load_result_n4;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeDropDefinition *hxc_l_tmp_array_get_result_n6;
    if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n4, (size_t)hxc_l_g, &hxc_l_tmp_array_get_result_n6) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[4] = (const void *)hxc_l_tmp_array_get_result_n6;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeDropDefinition *hxc_l_drop = hxc_l_tmp_array_get_result_n6;
    hxc_l_g = hxc_i32_add_wrapping(hxc_l_g, 1);
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeDropDefinition *hxc_l_tmp_load_result_n8 = hxc_l_drop;
    hxc_l_gc_roots[5] = (const void *)hxc_l_tmp_load_result_n8;
    if (hxc_l_tmp_load_result_n8 == NULL)
    {
      abort();
    }
    hxc_string hxc_l_tmp_class_field_load_result_n9 = (*hxc_l_tmp_load_result_n8).hxc_base.hxc_id;
    bool hxc_l_tmp_string_equality_result_n5 = hxc_l_tmp_class_field_load_result_n9.data == NULL || hxc_l_id.data == NULL ? hxc_l_tmp_class_field_load_result_n9.data == hxc_l_id.data : hxc_l_tmp_class_field_load_result_n9.byte_length == hxc_l_id.byte_length && (hxc_l_tmp_class_field_load_result_n9.byte_length == 0 || memcmp(hxc_l_tmp_class_field_load_result_n9.data, hxc_l_id.data, hxc_l_tmp_class_field_load_result_n9.byte_length) == 0);
    if (hxc_l_tmp_string_equality_result_n5)
    {
      struct hxc_caxecraft_content_RuntimeContentPack_RuntimeDropDefinition *hxc_l_tmp_load_result_n12 = hxc_l_drop;
      hxc_l_gc_roots[6] = (const void *)hxc_l_tmp_load_result_n12;
      if (hxc_l_tmp_load_result_n12 == NULL)
      {
        abort();
      }
      int32_t hxc_l_tmp_class_field_load_result_n13 = (*hxc_l_tmp_load_result_n12).hxc_quantity;
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return hxc_l_tmp_class_field_load_result_n13;
    }
  }
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return 0;
}

struct hxc_caxecraft_content_EditorObjectRecipe *hxc_caxecraft_content_RuntimeContentRegistry_editorObjectAt(struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_self, int32_t hxc_l_index)
{
  const void *volatile hxc_l_gc_roots[75] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 75, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  struct hxc_caxecraft_content_EditorObjectRecipeKind hxc_l_tmp_managed_flow_owner_n18 = { 0 };
  bool hxc_l_tmp_short_circuit_result_n2 = hxc_l_index < 0;
  if (!(hxc_l_index < 0))
  {
    if (hxc_l_self == NULL)
    {
      abort();
    }
    struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n0 = (*hxc_l_self).hxc_editorObjects;
    hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_class_field_load_result_n0;
    int32_t hxc_l_tmp_array_length_result_n1;
    if (hxc_array_ref_length(hxc_l_tmp_class_field_load_result_n0, &hxc_l_tmp_array_length_result_n1) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_short_circuit_result_n2 = hxc_l_index >= hxc_l_tmp_array_length_result_n1;
  }
  if (hxc_l_tmp_short_circuit_result_n2)
  {
    hxc_l_gc_roots[2] = (const void *)NULL;
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return NULL;
  }
  if (hxc_l_self == NULL)
  {
    abort();
  }
  struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n3 = (*hxc_l_self).hxc_editorObjects;
  hxc_l_gc_roots[3] = (const void *)hxc_l_tmp_class_field_load_result_n3;
  struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectDefinition *hxc_l_tmp_array_get_result_n4;
  if (hxc_array_ref_get_copy(hxc_l_tmp_class_field_load_result_n3, (size_t)hxc_l_index, &hxc_l_tmp_array_get_result_n4) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_gc_roots[4] = (const void *)hxc_l_tmp_array_get_result_n4;
  struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectDefinition *hxc_l_entry = hxc_l_tmp_array_get_result_n4;
  struct hxc_caxecraft_content_EditorObjectRecipeKind hxc_l_kind = { 0 };
  struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectDefinition *hxc_l_tmp_load_result_n5 = hxc_l_entry;
  hxc_l_gc_roots[5] = (const void *)hxc_l_tmp_load_result_n5;
  if (hxc_l_tmp_load_result_n5 == NULL)
  {
    abort();
  }
  struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind hxc_l_tmp_class_field_load_result_n6 = (*hxc_l_tmp_load_result_n5).hxc_recipe;
  hxc_l_gc_roots[6] = hxc_l_tmp_class_field_load_result_n6.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeStatefulEditorObject ? (const void *)hxc_l_tmp_class_field_load_result_n6.hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_objectType : NULL;
  hxc_l_gc_roots[7] = hxc_l_tmp_class_field_load_result_n6.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeStatefulEditorObject ? (const void *)hxc_l_tmp_class_field_load_result_n6.hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_initialState : NULL;
  hxc_l_gc_roots[8] = hxc_l_tmp_class_field_load_result_n6.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_tmp_class_field_load_result_n6.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_source.hxc_activeState : NULL;
  hxc_l_gc_roots[9] = hxc_l_tmp_class_field_load_result_n6.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_tmp_class_field_load_result_n6.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_source.hxc_initialState : NULL;
  hxc_l_gc_roots[10] = hxc_l_tmp_class_field_load_result_n6.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_tmp_class_field_load_result_n6.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_source.hxc_objectType : NULL;
  hxc_l_gc_roots[11] = hxc_l_tmp_class_field_load_result_n6.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_tmp_class_field_load_result_n6.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_target.hxc_activeState : NULL;
  hxc_l_gc_roots[12] = hxc_l_tmp_class_field_load_result_n6.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_tmp_class_field_load_result_n6.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_target.hxc_initialState : NULL;
  hxc_l_gc_roots[13] = hxc_l_tmp_class_field_load_result_n6.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_tmp_class_field_load_result_n6.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_target.hxc_objectType : NULL;
  struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind hxc_l_g = hxc_l_tmp_class_field_load_result_n6;
  hxc_l_gc_roots[14] = hxc_l_g.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeStatefulEditorObject ? (const void *)hxc_l_g.hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_objectType : NULL;
  hxc_l_gc_roots[15] = hxc_l_g.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeStatefulEditorObject ? (const void *)hxc_l_g.hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_initialState : NULL;
  hxc_l_gc_roots[16] = hxc_l_g.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_g.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_source.hxc_activeState : NULL;
  hxc_l_gc_roots[17] = hxc_l_g.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_g.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_source.hxc_initialState : NULL;
  hxc_l_gc_roots[18] = hxc_l_g.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_g.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_source.hxc_objectType : NULL;
  hxc_l_gc_roots[19] = hxc_l_g.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_g.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_target.hxc_activeState : NULL;
  hxc_l_gc_roots[20] = hxc_l_g.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_g.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_target.hxc_initialState : NULL;
  hxc_l_gc_roots[21] = hxc_l_g.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_g.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_target.hxc_objectType : NULL;
  switch (hxc_l_g.hxc_tag) {
    case hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeStatefulEditorObject:
      {
        hxc_l_gc_roots[22] = hxc_l_g.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeStatefulEditorObject ? (const void *)hxc_l_g.hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_objectType : NULL;
        hxc_l_gc_roots[23] = hxc_l_g.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeStatefulEditorObject ? (const void *)hxc_l_g.hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_initialState : NULL;
        hxc_l_gc_roots[24] = hxc_l_g.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_g.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_source.hxc_activeState : NULL;
        hxc_l_gc_roots[25] = hxc_l_g.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_g.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_source.hxc_initialState : NULL;
        hxc_l_gc_roots[26] = hxc_l_g.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_g.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_source.hxc_objectType : NULL;
        hxc_l_gc_roots[27] = hxc_l_g.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_g.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_target.hxc_activeState : NULL;
        hxc_l_gc_roots[28] = hxc_l_g.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_g.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_target.hxc_initialState : NULL;
        hxc_l_gc_roots[29] = hxc_l_g.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_g.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_target.hxc_objectType : NULL;
        if (hxc_l_g.hxc_tag != hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeStatefulEditorObject)
        {
          abort();
        }
        struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_tmp_enum_payload_project_n9 = hxc_l_g.hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_objectType;
        hxc_l_gc_roots[30] = (const void *)hxc_l_tmp_enum_payload_project_n9;
        struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_objectType = hxc_l_tmp_enum_payload_project_n9;
        hxc_l_gc_roots[31] = hxc_l_g.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeStatefulEditorObject ? (const void *)hxc_l_g.hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_objectType : NULL;
        hxc_l_gc_roots[32] = hxc_l_g.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeStatefulEditorObject ? (const void *)hxc_l_g.hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_initialState : NULL;
        hxc_l_gc_roots[33] = hxc_l_g.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_g.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_source.hxc_activeState : NULL;
        hxc_l_gc_roots[34] = hxc_l_g.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_g.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_source.hxc_initialState : NULL;
        hxc_l_gc_roots[35] = hxc_l_g.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_g.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_source.hxc_objectType : NULL;
        hxc_l_gc_roots[36] = hxc_l_g.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_g.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_target.hxc_activeState : NULL;
        hxc_l_gc_roots[37] = hxc_l_g.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_g.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_target.hxc_initialState : NULL;
        hxc_l_gc_roots[38] = hxc_l_g.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_g.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_target.hxc_objectType : NULL;
        if (hxc_l_g.hxc_tag != hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeStatefulEditorObject)
        {
          abort();
        }
        struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_tmp_enum_payload_project_n11 = hxc_l_g.hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_initialState;
        hxc_l_gc_roots[39] = (const void *)hxc_l_tmp_enum_payload_project_n11;
        struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_initialState = hxc_l_tmp_enum_payload_project_n11;
        struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_tmp_load_result_n12 = hxc_l_objectType;
        hxc_l_gc_roots[40] = (const void *)hxc_l_tmp_load_result_n12;
        if (hxc_l_tmp_load_result_n12 == NULL)
        {
          abort();
        }
        hxc_string hxc_l_tmp_class_field_load_result_n13 = (*hxc_l_tmp_load_result_n12).hxc_id;
        hxc_string hxc_l_tmp_enum_payload_0_owner_n8 = hxc_l_tmp_class_field_load_result_n13;
        if (hxc_string_retain(hxc_l_tmp_enum_payload_0_owner_n8) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_string hxc_l_tmp_enum_payload_0_owned_load_result_n14 = hxc_l_tmp_enum_payload_0_owner_n8;
        struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_tmp_load_result_n15 = hxc_l_initialState;
        hxc_l_gc_roots[41] = (const void *)hxc_l_tmp_load_result_n15;
        if (hxc_l_tmp_load_result_n15 == NULL)
        {
          abort();
        }
        hxc_string hxc_l_tmp_class_field_load_result_n16 = (*hxc_l_tmp_load_result_n15).hxc_id;
        hxc_string hxc_l_tmp_enum_payload_1_owner_n9 = hxc_l_tmp_class_field_load_result_n16;
        if (hxc_string_retain(hxc_l_tmp_enum_payload_1_owner_n9) != HXC_STATUS_OK)
        {
          abort();
        }
        (void)(struct hxc_caxecraft_content_EditorObjectRecipeKind){ .hxc_tag = hxc_caxecraft_content_EditorObjectRecipeKind_EditorStatefulObject, .hxc_payload.hxc_EditorStatefulObject.hxc_objectType = hxc_l_tmp_enum_payload_0_owned_load_result_n14, .hxc_payload.hxc_EditorStatefulObject.hxc_initialState = hxc_l_tmp_enum_payload_1_owner_n9 };
        hxc_l_kind = (struct hxc_caxecraft_content_EditorObjectRecipeKind){ .hxc_tag = hxc_caxecraft_content_EditorObjectRecipeKind_EditorStatefulObject, .hxc_payload.hxc_EditorStatefulObject.hxc_objectType = hxc_l_tmp_enum_payload_0_owned_load_result_n14, .hxc_payload.hxc_EditorStatefulObject.hxc_initialState = hxc_l_tmp_enum_payload_1_owner_n9 };
        break;
      }
    case hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair:
      {
        hxc_l_gc_roots[42] = hxc_l_g.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeStatefulEditorObject ? (const void *)hxc_l_g.hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_objectType : NULL;
        hxc_l_gc_roots[43] = hxc_l_g.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeStatefulEditorObject ? (const void *)hxc_l_g.hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_initialState : NULL;
        hxc_l_gc_roots[44] = hxc_l_g.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_g.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_source.hxc_activeState : NULL;
        hxc_l_gc_roots[45] = hxc_l_g.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_g.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_source.hxc_initialState : NULL;
        hxc_l_gc_roots[46] = hxc_l_g.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_g.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_source.hxc_objectType : NULL;
        hxc_l_gc_roots[47] = hxc_l_g.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_g.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_target.hxc_activeState : NULL;
        hxc_l_gc_roots[48] = hxc_l_g.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_g.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_target.hxc_initialState : NULL;
        hxc_l_gc_roots[49] = hxc_l_g.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_g.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_target.hxc_objectType : NULL;
        if (hxc_l_g.hxc_tag != hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair)
        {
          abort();
        }
        struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulTransitionRecipe hxc_l_tmp_enum_payload_project_n20 = hxc_l_g.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_source;
        hxc_l_gc_roots[50] = (const void *)hxc_l_tmp_enum_payload_project_n20.hxc_activeState;
        hxc_l_gc_roots[51] = (const void *)hxc_l_tmp_enum_payload_project_n20.hxc_initialState;
        hxc_l_gc_roots[52] = (const void *)hxc_l_tmp_enum_payload_project_n20.hxc_objectType;
        struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulTransitionRecipe hxc_l_source = hxc_l_tmp_enum_payload_project_n20;
        hxc_l_gc_roots[53] = hxc_l_g.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeStatefulEditorObject ? (const void *)hxc_l_g.hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_objectType : NULL;
        hxc_l_gc_roots[54] = hxc_l_g.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeStatefulEditorObject ? (const void *)hxc_l_g.hxc_payload.hxc_RuntimeStatefulEditorObject.hxc_initialState : NULL;
        hxc_l_gc_roots[55] = hxc_l_g.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_g.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_source.hxc_activeState : NULL;
        hxc_l_gc_roots[56] = hxc_l_g.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_g.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_source.hxc_initialState : NULL;
        hxc_l_gc_roots[57] = hxc_l_g.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_g.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_source.hxc_objectType : NULL;
        hxc_l_gc_roots[58] = hxc_l_g.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_g.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_target.hxc_activeState : NULL;
        hxc_l_gc_roots[59] = hxc_l_g.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_g.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_target.hxc_initialState : NULL;
        hxc_l_gc_roots[60] = hxc_l_g.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair ? (const void *)hxc_l_g.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_target.hxc_objectType : NULL;
        if (hxc_l_g.hxc_tag != hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectRecipeKind_RuntimeLinkedStatefulPair)
        {
          abort();
        }
        struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulTransitionRecipe hxc_l_tmp_enum_payload_project_n22 = hxc_l_g.hxc_payload.hxc_RuntimeLinkedStatefulPair.hxc_target;
        hxc_l_gc_roots[61] = (const void *)hxc_l_tmp_enum_payload_project_n22.hxc_activeState;
        hxc_l_gc_roots[62] = (const void *)hxc_l_tmp_enum_payload_project_n22.hxc_initialState;
        hxc_l_gc_roots[63] = (const void *)hxc_l_tmp_enum_payload_project_n22.hxc_objectType;
        struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulTransitionRecipe hxc_l_target = hxc_l_tmp_enum_payload_project_n22;
        struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_tmp_record_field_load_result_n23 = hxc_l_source.hxc_objectType;
        hxc_l_gc_roots[64] = (const void *)hxc_l_tmp_record_field_load_result_n23;
        if (hxc_l_tmp_record_field_load_result_n23 == NULL)
        {
          abort();
        }
        hxc_string hxc_l_tmp_class_field_load_result_n24 = (*hxc_l_tmp_record_field_load_result_n23).hxc_id;
        hxc_string hxc_l_tmp_record_field_objectType_owner_n12 = hxc_l_tmp_class_field_load_result_n24;
        if (hxc_string_retain(hxc_l_tmp_record_field_objectType_owner_n12) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_string hxc_l_tmp_record_field_objectType_owned_load_result_n25 = hxc_l_tmp_record_field_objectType_owner_n12;
        struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_tmp_record_field_load_result_n26 = hxc_l_source.hxc_initialState;
        hxc_l_gc_roots[65] = (const void *)hxc_l_tmp_record_field_load_result_n26;
        if (hxc_l_tmp_record_field_load_result_n26 == NULL)
        {
          abort();
        }
        hxc_string hxc_l_tmp_class_field_load_result_n27 = (*hxc_l_tmp_record_field_load_result_n26).hxc_id;
        hxc_string hxc_l_tmp_record_field_initialState_owner_n13 = hxc_l_tmp_class_field_load_result_n27;
        if (hxc_string_retain(hxc_l_tmp_record_field_initialState_owner_n13) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_string hxc_l_tmp_record_field_initialState_owned_load_result_n28 = hxc_l_tmp_record_field_initialState_owner_n13;
        struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_tmp_record_field_load_result_n29 = hxc_l_source.hxc_activeState;
        hxc_l_gc_roots[66] = (const void *)hxc_l_tmp_record_field_load_result_n29;
        if (hxc_l_tmp_record_field_load_result_n29 == NULL)
        {
          abort();
        }
        hxc_string hxc_l_tmp_class_field_load_result_n30 = (*hxc_l_tmp_record_field_load_result_n29).hxc_id;
        hxc_string hxc_l_tmp_record_field_activeState_owner_n14 = hxc_l_tmp_class_field_load_result_n30;
        if (hxc_string_retain(hxc_l_tmp_record_field_activeState_owner_n14) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_string hxc_l_tmp_record_field_activeState_owned_load_result_n31 = hxc_l_tmp_record_field_activeState_owner_n14;
        struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_tmp_record_field_load_result_n33 = hxc_l_target.hxc_objectType;
        hxc_l_gc_roots[67] = (const void *)hxc_l_tmp_record_field_load_result_n33;
        if (hxc_l_tmp_record_field_load_result_n33 == NULL)
        {
          abort();
        }
        hxc_string hxc_l_tmp_class_field_load_result_n34 = (*hxc_l_tmp_record_field_load_result_n33).hxc_id;
        hxc_string hxc_l_tmp_record_field_objectType_owner_n15 = hxc_l_tmp_class_field_load_result_n34;
        if (hxc_string_retain(hxc_l_tmp_record_field_objectType_owner_n15) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_string hxc_l_tmp_record_field_objectType_owned_load_result_n35 = hxc_l_tmp_record_field_objectType_owner_n15;
        struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_tmp_record_field_load_result_n36 = hxc_l_target.hxc_initialState;
        hxc_l_gc_roots[68] = (const void *)hxc_l_tmp_record_field_load_result_n36;
        if (hxc_l_tmp_record_field_load_result_n36 == NULL)
        {
          abort();
        }
        hxc_string hxc_l_tmp_class_field_load_result_n37 = (*hxc_l_tmp_record_field_load_result_n36).hxc_id;
        hxc_string hxc_l_tmp_record_field_initialState_owner_n16 = hxc_l_tmp_class_field_load_result_n37;
        if (hxc_string_retain(hxc_l_tmp_record_field_initialState_owner_n16) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_string hxc_l_tmp_record_field_initialState_owned_load_result_n38 = hxc_l_tmp_record_field_initialState_owner_n16;
        struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_tmp_record_field_load_result_n39 = hxc_l_target.hxc_activeState;
        hxc_l_gc_roots[69] = (const void *)hxc_l_tmp_record_field_load_result_n39;
        if (hxc_l_tmp_record_field_load_result_n39 == NULL)
        {
          abort();
        }
        hxc_string hxc_l_tmp_class_field_load_result_n40 = (*hxc_l_tmp_record_field_load_result_n39).hxc_id;
        hxc_string hxc_l_tmp_record_field_activeState_owner_n17 = hxc_l_tmp_class_field_load_result_n40;
        if (hxc_string_retain(hxc_l_tmp_record_field_activeState_owner_n17) != HXC_STATUS_OK)
        {
          abort();
        }
        (void)(struct hxc_caxecraft_content_EditorObjectRecipeKind){ .hxc_tag = hxc_caxecraft_content_EditorObjectRecipeKind_EditorLinkedStatefulPair, .hxc_payload.hxc_EditorLinkedStatefulPair.hxc_source = (struct hxc_caxecraft_content_EditorStatefulTransitionRecipe){ .hxc_activeState = hxc_l_tmp_record_field_activeState_owned_load_result_n31, .hxc_initialState = hxc_l_tmp_record_field_initialState_owned_load_result_n28, .hxc_objectType = hxc_l_tmp_record_field_objectType_owned_load_result_n25 }, .hxc_payload.hxc_EditorLinkedStatefulPair.hxc_target = (struct hxc_caxecraft_content_EditorStatefulTransitionRecipe){ .hxc_activeState = hxc_l_tmp_record_field_activeState_owner_n17, .hxc_initialState = hxc_l_tmp_record_field_initialState_owned_load_result_n38, .hxc_objectType = hxc_l_tmp_record_field_objectType_owned_load_result_n35 } };
        hxc_l_kind = (struct hxc_caxecraft_content_EditorObjectRecipeKind){ .hxc_tag = hxc_caxecraft_content_EditorObjectRecipeKind_EditorLinkedStatefulPair, .hxc_payload.hxc_EditorLinkedStatefulPair.hxc_source = (struct hxc_caxecraft_content_EditorStatefulTransitionRecipe){ .hxc_activeState = hxc_l_tmp_record_field_activeState_owned_load_result_n31, .hxc_initialState = hxc_l_tmp_record_field_initialState_owned_load_result_n28, .hxc_objectType = hxc_l_tmp_record_field_objectType_owned_load_result_n25 }, .hxc_payload.hxc_EditorLinkedStatefulPair.hxc_target = (struct hxc_caxecraft_content_EditorStatefulTransitionRecipe){ .hxc_activeState = hxc_l_tmp_record_field_activeState_owner_n17, .hxc_initialState = hxc_l_tmp_record_field_initialState_owned_load_result_n38, .hxc_objectType = hxc_l_tmp_record_field_objectType_owned_load_result_n35 } };
        break;
      }
    default:
      {
        abort();
      }
  }
  struct hxc_caxecraft_content_EditorObjectRecipeKind hxc_l_tmp_managed_flow_carrier_move_result_n44 = hxc_l_kind;
  hxc_l_tmp_managed_flow_owner_n18 = hxc_l_tmp_managed_flow_carrier_move_result_n44;
  struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEditorObjectDefinition *hxc_l_tmp_load_result_n45 = hxc_l_entry;
  hxc_l_gc_roots[70] = (const void *)hxc_l_tmp_load_result_n45;
  if (hxc_l_tmp_load_result_n45 == NULL)
  {
    abort();
  }
  hxc_string hxc_l_tmp_class_field_load_result_n46 = (*hxc_l_tmp_load_result_n45).hxc_base.hxc_id;
  hxc_l_gc_roots[71] = (const void *)hxc_l_entry;
  hxc_string hxc_l_tmp_class_field_load_result_n48 = (*hxc_l_entry).hxc_labelEn;
  hxc_l_gc_roots[72] = (const void *)hxc_l_entry;
  hxc_string hxc_l_tmp_class_field_load_result_n50 = (*hxc_l_entry).hxc_labelEsMx;
  struct hxc_caxecraft_content_EditorObjectRecipeKind hxc_l_tmp_managed_flow_owner_load_result_n51 = hxc_l_tmp_managed_flow_owner_n18;
  struct hxc_caxecraft_content_EditorObjectRecipe *hxc_l_tmp_managed_class_result_n52 = NULL;
  if (hxc_gc_allocate(&hxc_program_gc, &hxc_caxecraft_content_EditorObjectRecipe_descriptor, (void **)&hxc_l_tmp_managed_class_result_n52) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_gc_roots[73] = (const void *)hxc_l_tmp_managed_class_result_n52;
  hxc_compiler_constructor_caxecraft_content_EditorObjectRecipe(hxc_l_tmp_managed_class_result_n52, hxc_l_tmp_class_field_load_result_n46, hxc_l_tmp_class_field_load_result_n48, hxc_l_tmp_class_field_load_result_n50, hxc_l_tmp_managed_flow_owner_load_result_n51);
  hxc_l_gc_roots[74] = (const void *)hxc_l_tmp_managed_class_result_n52;
  hxc_enum_cba8e44a_destroy(&hxc_l_tmp_managed_flow_owner_n18);
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return hxc_l_tmp_managed_class_result_n52;
}

hxc_string hxc_caxecraft_content_RuntimeContentRegistry_effectIdAt(struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_self, int32_t hxc_l_index)
{
  const void *volatile hxc_l_gc_roots[4] = { NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 4, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_returned_string_owner_n4 = { 0 };
  bool hxc_l_tmp_short_circuit_result_n2 = hxc_l_index < 0;
  if (!(hxc_l_index < 0))
  {
    if (hxc_l_self == NULL)
    {
      abort();
    }
    struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n0 = (*hxc_l_self).hxc_effects;
    hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_class_field_load_result_n0;
    int32_t hxc_l_tmp_array_length_result_n1;
    if (hxc_array_ref_length(hxc_l_tmp_class_field_load_result_n0, &hxc_l_tmp_array_length_result_n1) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_short_circuit_result_n2 = hxc_l_index >= hxc_l_tmp_array_length_result_n1;
  }
  if (!hxc_l_tmp_short_circuit_result_n2)
  {
    if (hxc_l_self == NULL)
    {
      abort();
    }
    struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n4 = (*hxc_l_self).hxc_effects;
    hxc_l_gc_roots[2] = (const void *)hxc_l_tmp_class_field_load_result_n4;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEffectDefinition *hxc_l_tmp_array_get_result_n5;
    if (hxc_array_ref_get_copy(hxc_l_tmp_class_field_load_result_n4, (size_t)hxc_l_index, &hxc_l_tmp_array_get_result_n5) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[3] = (const void *)hxc_l_tmp_array_get_result_n5;
    if (hxc_l_tmp_array_get_result_n5 == NULL)
    {
      abort();
    }
    hxc_string hxc_l_tmp_class_field_load_result_n6 = (*hxc_l_tmp_array_get_result_n5).hxc_base.hxc_id;
    hxc_l_tmp_returned_string_owner_n4 = hxc_l_tmp_class_field_load_result_n6;
    if (hxc_string_retain(hxc_l_tmp_returned_string_owner_n4) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return hxc_l_tmp_returned_string_owner_n4;
  }
  hxc_string hxc_l_tmp_returned_string_owner_n3 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
  if (hxc_string_retain(hxc_l_tmp_returned_string_owner_n3) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return hxc_l_tmp_returned_string_owner_n3;
}

hxc_string hxc_caxecraft_content_RuntimeContentRegistry_enemyIdAt(struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_self, int32_t hxc_l_index)
{
  const void *volatile hxc_l_gc_roots[4] = { NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 4, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_returned_string_owner_n4 = { 0 };
  bool hxc_l_tmp_short_circuit_result_n2 = hxc_l_index < 0;
  if (!(hxc_l_index < 0))
  {
    if (hxc_l_self == NULL)
    {
      abort();
    }
    struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n0 = (*hxc_l_self).hxc_enemies;
    hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_class_field_load_result_n0;
    int32_t hxc_l_tmp_array_length_result_n1;
    if (hxc_array_ref_length(hxc_l_tmp_class_field_load_result_n0, &hxc_l_tmp_array_length_result_n1) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_short_circuit_result_n2 = hxc_l_index >= hxc_l_tmp_array_length_result_n1;
  }
  if (!hxc_l_tmp_short_circuit_result_n2)
  {
    if (hxc_l_self == NULL)
    {
      abort();
    }
    struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n4 = (*hxc_l_self).hxc_enemies;
    hxc_l_gc_roots[2] = (const void *)hxc_l_tmp_class_field_load_result_n4;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEnemyDefinition *hxc_l_tmp_array_get_result_n5;
    if (hxc_array_ref_get_copy(hxc_l_tmp_class_field_load_result_n4, (size_t)hxc_l_index, &hxc_l_tmp_array_get_result_n5) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[3] = (const void *)hxc_l_tmp_array_get_result_n5;
    if (hxc_l_tmp_array_get_result_n5 == NULL)
    {
      abort();
    }
    hxc_string hxc_l_tmp_class_field_load_result_n6 = (*hxc_l_tmp_array_get_result_n5).hxc_base.hxc_id;
    hxc_l_tmp_returned_string_owner_n4 = hxc_l_tmp_class_field_load_result_n6;
    if (hxc_string_retain(hxc_l_tmp_returned_string_owner_n4) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return hxc_l_tmp_returned_string_owner_n4;
  }
  hxc_string hxc_l_tmp_returned_string_owner_n3 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
  if (hxc_string_retain(hxc_l_tmp_returned_string_owner_n3) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return hxc_l_tmp_returned_string_owner_n3;
}

struct hxc_caxecraft_content_RuntimeContentPack_RuntimeAquaticDefinition *hxc_caxecraft_content_RuntimeContentRegistry_findAquatic(struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_self, hxc_string hxc_l_id)
{
  const void *volatile hxc_l_gc_roots[8] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 8, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_g = 0;
  if (hxc_l_self == NULL)
  {
    abort();
  }
  struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n0 = (*hxc_l_self).hxc_aquaticProfiles;
  hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_class_field_load_result_n0;
  struct hxc_array_ref *hxc_l_g1 = hxc_l_tmp_class_field_load_result_n0;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n1 = hxc_l_g;
    hxc_l_gc_roots[2] = (const void *)hxc_l_g1;
    int32_t hxc_l_tmp_array_length_result_n3;
    if (hxc_array_ref_length(hxc_l_g1, &hxc_l_tmp_array_length_result_n3) != HXC_STATUS_OK)
    {
      abort();
    }
    if (!(hxc_l_tmp_load_result_n1 < hxc_l_tmp_array_length_result_n3))
    {
      break;
    }
    struct hxc_array_ref *hxc_l_tmp_load_result_n4 = hxc_l_g1;
    hxc_l_gc_roots[3] = (const void *)hxc_l_tmp_load_result_n4;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeAquaticDefinition *hxc_l_tmp_array_get_result_n6;
    if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n4, (size_t)hxc_l_g, &hxc_l_tmp_array_get_result_n6) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[4] = (const void *)hxc_l_tmp_array_get_result_n6;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeAquaticDefinition *hxc_l_profile = hxc_l_tmp_array_get_result_n6;
    hxc_l_g = hxc_i32_add_wrapping(hxc_l_g, 1);
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeAquaticDefinition *hxc_l_tmp_load_result_n8 = hxc_l_profile;
    hxc_l_gc_roots[5] = (const void *)hxc_l_tmp_load_result_n8;
    if (hxc_l_tmp_load_result_n8 == NULL)
    {
      abort();
    }
    hxc_string hxc_l_tmp_class_field_load_result_n9 = (*hxc_l_tmp_load_result_n8).hxc_base.hxc_id;
    bool hxc_l_tmp_string_equality_result_n5 = hxc_l_tmp_class_field_load_result_n9.data == NULL || hxc_l_id.data == NULL ? hxc_l_tmp_class_field_load_result_n9.data == hxc_l_id.data : hxc_l_tmp_class_field_load_result_n9.byte_length == hxc_l_id.byte_length && (hxc_l_tmp_class_field_load_result_n9.byte_length == 0 || memcmp(hxc_l_tmp_class_field_load_result_n9.data, hxc_l_id.data, hxc_l_tmp_class_field_load_result_n9.byte_length) == 0);
    if (hxc_l_tmp_string_equality_result_n5)
    {
      hxc_l_gc_roots[7] = (const void *)hxc_l_profile;
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return hxc_l_profile;
    }
  }
  hxc_l_gc_roots[6] = (const void *)NULL;
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return NULL;
}

struct hxc_caxecraft_content_RuntimeContentPack_RuntimeBlockDefinition *hxc_caxecraft_content_RuntimeContentRegistry_findBlock(struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_self, hxc_string hxc_l_id)
{
  const void *volatile hxc_l_gc_roots[8] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 8, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_g = 0;
  if (hxc_l_self == NULL)
  {
    abort();
  }
  struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n0 = (*hxc_l_self).hxc_blocks;
  hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_class_field_load_result_n0;
  struct hxc_array_ref *hxc_l_g1 = hxc_l_tmp_class_field_load_result_n0;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n1 = hxc_l_g;
    hxc_l_gc_roots[2] = (const void *)hxc_l_g1;
    int32_t hxc_l_tmp_array_length_result_n3;
    if (hxc_array_ref_length(hxc_l_g1, &hxc_l_tmp_array_length_result_n3) != HXC_STATUS_OK)
    {
      abort();
    }
    if (!(hxc_l_tmp_load_result_n1 < hxc_l_tmp_array_length_result_n3))
    {
      break;
    }
    struct hxc_array_ref *hxc_l_tmp_load_result_n4 = hxc_l_g1;
    hxc_l_gc_roots[3] = (const void *)hxc_l_tmp_load_result_n4;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeBlockDefinition *hxc_l_tmp_array_get_result_n6;
    if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n4, (size_t)hxc_l_g, &hxc_l_tmp_array_get_result_n6) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[4] = (const void *)hxc_l_tmp_array_get_result_n6;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeBlockDefinition *hxc_l_block = hxc_l_tmp_array_get_result_n6;
    hxc_l_g = hxc_i32_add_wrapping(hxc_l_g, 1);
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeBlockDefinition *hxc_l_tmp_load_result_n8 = hxc_l_block;
    hxc_l_gc_roots[5] = (const void *)hxc_l_tmp_load_result_n8;
    if (hxc_l_tmp_load_result_n8 == NULL)
    {
      abort();
    }
    hxc_string hxc_l_tmp_class_field_load_result_n9 = (*hxc_l_tmp_load_result_n8).hxc_base.hxc_id;
    bool hxc_l_tmp_string_equality_result_n5 = hxc_l_tmp_class_field_load_result_n9.data == NULL || hxc_l_id.data == NULL ? hxc_l_tmp_class_field_load_result_n9.data == hxc_l_id.data : hxc_l_tmp_class_field_load_result_n9.byte_length == hxc_l_id.byte_length && (hxc_l_tmp_class_field_load_result_n9.byte_length == 0 || memcmp(hxc_l_tmp_class_field_load_result_n9.data, hxc_l_id.data, hxc_l_tmp_class_field_load_result_n9.byte_length) == 0);
    if (hxc_l_tmp_string_equality_result_n5)
    {
      hxc_l_gc_roots[7] = (const void *)hxc_l_block;
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return hxc_l_block;
    }
  }
  hxc_l_gc_roots[6] = (const void *)NULL;
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return NULL;
}

struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEnemyDefinition *hxc_caxecraft_content_RuntimeContentRegistry_findEnemy(struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_self, hxc_string hxc_l_id)
{
  const void *volatile hxc_l_gc_roots[8] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 8, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_g = 0;
  if (hxc_l_self == NULL)
  {
    abort();
  }
  struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n0 = (*hxc_l_self).hxc_enemies;
  hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_class_field_load_result_n0;
  struct hxc_array_ref *hxc_l_g1 = hxc_l_tmp_class_field_load_result_n0;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n1 = hxc_l_g;
    hxc_l_gc_roots[2] = (const void *)hxc_l_g1;
    int32_t hxc_l_tmp_array_length_result_n3;
    if (hxc_array_ref_length(hxc_l_g1, &hxc_l_tmp_array_length_result_n3) != HXC_STATUS_OK)
    {
      abort();
    }
    if (!(hxc_l_tmp_load_result_n1 < hxc_l_tmp_array_length_result_n3))
    {
      break;
    }
    struct hxc_array_ref *hxc_l_tmp_load_result_n4 = hxc_l_g1;
    hxc_l_gc_roots[3] = (const void *)hxc_l_tmp_load_result_n4;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEnemyDefinition *hxc_l_tmp_array_get_result_n6;
    if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n4, (size_t)hxc_l_g, &hxc_l_tmp_array_get_result_n6) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[4] = (const void *)hxc_l_tmp_array_get_result_n6;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEnemyDefinition *hxc_l_enemy = hxc_l_tmp_array_get_result_n6;
    hxc_l_g = hxc_i32_add_wrapping(hxc_l_g, 1);
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEnemyDefinition *hxc_l_tmp_load_result_n8 = hxc_l_enemy;
    hxc_l_gc_roots[5] = (const void *)hxc_l_tmp_load_result_n8;
    if (hxc_l_tmp_load_result_n8 == NULL)
    {
      abort();
    }
    hxc_string hxc_l_tmp_class_field_load_result_n9 = (*hxc_l_tmp_load_result_n8).hxc_base.hxc_id;
    bool hxc_l_tmp_string_equality_result_n5 = hxc_l_tmp_class_field_load_result_n9.data == NULL || hxc_l_id.data == NULL ? hxc_l_tmp_class_field_load_result_n9.data == hxc_l_id.data : hxc_l_tmp_class_field_load_result_n9.byte_length == hxc_l_id.byte_length && (hxc_l_tmp_class_field_load_result_n9.byte_length == 0 || memcmp(hxc_l_tmp_class_field_load_result_n9.data, hxc_l_id.data, hxc_l_tmp_class_field_load_result_n9.byte_length) == 0);
    if (hxc_l_tmp_string_equality_result_n5)
    {
      hxc_l_gc_roots[7] = (const void *)hxc_l_enemy;
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return hxc_l_enemy;
    }
  }
  hxc_l_gc_roots[6] = (const void *)NULL;
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return NULL;
}

struct hxc_caxecraft_content_RuntimeContentPack_RuntimeFluidDefinition *hxc_caxecraft_content_RuntimeContentRegistry_findFluid(struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_self, hxc_string hxc_l_id)
{
  const void *volatile hxc_l_gc_roots[8] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 8, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_g = 0;
  if (hxc_l_self == NULL)
  {
    abort();
  }
  struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n0 = (*hxc_l_self).hxc_fluids;
  hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_class_field_load_result_n0;
  struct hxc_array_ref *hxc_l_g1 = hxc_l_tmp_class_field_load_result_n0;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n1 = hxc_l_g;
    hxc_l_gc_roots[2] = (const void *)hxc_l_g1;
    int32_t hxc_l_tmp_array_length_result_n3;
    if (hxc_array_ref_length(hxc_l_g1, &hxc_l_tmp_array_length_result_n3) != HXC_STATUS_OK)
    {
      abort();
    }
    if (!(hxc_l_tmp_load_result_n1 < hxc_l_tmp_array_length_result_n3))
    {
      break;
    }
    struct hxc_array_ref *hxc_l_tmp_load_result_n4 = hxc_l_g1;
    hxc_l_gc_roots[3] = (const void *)hxc_l_tmp_load_result_n4;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeFluidDefinition *hxc_l_tmp_array_get_result_n6;
    if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n4, (size_t)hxc_l_g, &hxc_l_tmp_array_get_result_n6) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[4] = (const void *)hxc_l_tmp_array_get_result_n6;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeFluidDefinition *hxc_l_fluid = hxc_l_tmp_array_get_result_n6;
    hxc_l_g = hxc_i32_add_wrapping(hxc_l_g, 1);
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeFluidDefinition *hxc_l_tmp_load_result_n8 = hxc_l_fluid;
    hxc_l_gc_roots[5] = (const void *)hxc_l_tmp_load_result_n8;
    if (hxc_l_tmp_load_result_n8 == NULL)
    {
      abort();
    }
    hxc_string hxc_l_tmp_class_field_load_result_n9 = (*hxc_l_tmp_load_result_n8).hxc_base.hxc_id;
    bool hxc_l_tmp_string_equality_result_n5 = hxc_l_tmp_class_field_load_result_n9.data == NULL || hxc_l_id.data == NULL ? hxc_l_tmp_class_field_load_result_n9.data == hxc_l_id.data : hxc_l_tmp_class_field_load_result_n9.byte_length == hxc_l_id.byte_length && (hxc_l_tmp_class_field_load_result_n9.byte_length == 0 || memcmp(hxc_l_tmp_class_field_load_result_n9.data, hxc_l_id.data, hxc_l_tmp_class_field_load_result_n9.byte_length) == 0);
    if (hxc_l_tmp_string_equality_result_n5)
    {
      hxc_l_gc_roots[7] = (const void *)hxc_l_fluid;
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return hxc_l_fluid;
    }
  }
  hxc_l_gc_roots[6] = (const void *)NULL;
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return NULL;
}

struct hxc_caxecraft_content_RuntimeContentPack_RuntimeItemDefinition *hxc_caxecraft_content_RuntimeContentRegistry_findItem(struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_self, hxc_string hxc_l_id)
{
  const void *volatile hxc_l_gc_roots[8] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 8, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_g = 0;
  if (hxc_l_self == NULL)
  {
    abort();
  }
  struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n0 = (*hxc_l_self).hxc_items;
  hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_class_field_load_result_n0;
  struct hxc_array_ref *hxc_l_g1 = hxc_l_tmp_class_field_load_result_n0;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n1 = hxc_l_g;
    hxc_l_gc_roots[2] = (const void *)hxc_l_g1;
    int32_t hxc_l_tmp_array_length_result_n3;
    if (hxc_array_ref_length(hxc_l_g1, &hxc_l_tmp_array_length_result_n3) != HXC_STATUS_OK)
    {
      abort();
    }
    if (!(hxc_l_tmp_load_result_n1 < hxc_l_tmp_array_length_result_n3))
    {
      break;
    }
    struct hxc_array_ref *hxc_l_tmp_load_result_n4 = hxc_l_g1;
    hxc_l_gc_roots[3] = (const void *)hxc_l_tmp_load_result_n4;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeItemDefinition *hxc_l_tmp_array_get_result_n6;
    if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n4, (size_t)hxc_l_g, &hxc_l_tmp_array_get_result_n6) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[4] = (const void *)hxc_l_tmp_array_get_result_n6;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeItemDefinition *hxc_l_item = hxc_l_tmp_array_get_result_n6;
    hxc_l_g = hxc_i32_add_wrapping(hxc_l_g, 1);
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeItemDefinition *hxc_l_tmp_load_result_n8 = hxc_l_item;
    hxc_l_gc_roots[5] = (const void *)hxc_l_tmp_load_result_n8;
    if (hxc_l_tmp_load_result_n8 == NULL)
    {
      abort();
    }
    hxc_string hxc_l_tmp_class_field_load_result_n9 = (*hxc_l_tmp_load_result_n8).hxc_base.hxc_id;
    bool hxc_l_tmp_string_equality_result_n5 = hxc_l_tmp_class_field_load_result_n9.data == NULL || hxc_l_id.data == NULL ? hxc_l_tmp_class_field_load_result_n9.data == hxc_l_id.data : hxc_l_tmp_class_field_load_result_n9.byte_length == hxc_l_id.byte_length && (hxc_l_tmp_class_field_load_result_n9.byte_length == 0 || memcmp(hxc_l_tmp_class_field_load_result_n9.data, hxc_l_id.data, hxc_l_tmp_class_field_load_result_n9.byte_length) == 0);
    if (hxc_l_tmp_string_equality_result_n5)
    {
      hxc_l_gc_roots[7] = (const void *)hxc_l_item;
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return hxc_l_item;
    }
  }
  hxc_l_gc_roots[6] = (const void *)NULL;
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return NULL;
}

struct hxc_caxecraft_content_RuntimeContentPack_RuntimeNpcDefinition *hxc_caxecraft_content_RuntimeContentRegistry_findNpc(struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_self, hxc_string hxc_l_id)
{
  const void *volatile hxc_l_gc_roots[8] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 8, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_g = 0;
  if (hxc_l_self == NULL)
  {
    abort();
  }
  struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n0 = (*hxc_l_self).hxc_npcs;
  hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_class_field_load_result_n0;
  struct hxc_array_ref *hxc_l_g1 = hxc_l_tmp_class_field_load_result_n0;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n1 = hxc_l_g;
    hxc_l_gc_roots[2] = (const void *)hxc_l_g1;
    int32_t hxc_l_tmp_array_length_result_n3;
    if (hxc_array_ref_length(hxc_l_g1, &hxc_l_tmp_array_length_result_n3) != HXC_STATUS_OK)
    {
      abort();
    }
    if (!(hxc_l_tmp_load_result_n1 < hxc_l_tmp_array_length_result_n3))
    {
      break;
    }
    struct hxc_array_ref *hxc_l_tmp_load_result_n4 = hxc_l_g1;
    hxc_l_gc_roots[3] = (const void *)hxc_l_tmp_load_result_n4;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeNpcDefinition *hxc_l_tmp_array_get_result_n6;
    if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n4, (size_t)hxc_l_g, &hxc_l_tmp_array_get_result_n6) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[4] = (const void *)hxc_l_tmp_array_get_result_n6;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeNpcDefinition *hxc_l_npc = hxc_l_tmp_array_get_result_n6;
    hxc_l_g = hxc_i32_add_wrapping(hxc_l_g, 1);
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeNpcDefinition *hxc_l_tmp_load_result_n8 = hxc_l_npc;
    hxc_l_gc_roots[5] = (const void *)hxc_l_tmp_load_result_n8;
    if (hxc_l_tmp_load_result_n8 == NULL)
    {
      abort();
    }
    hxc_string hxc_l_tmp_class_field_load_result_n9 = (*hxc_l_tmp_load_result_n8).hxc_base.hxc_id;
    bool hxc_l_tmp_string_equality_result_n5 = hxc_l_tmp_class_field_load_result_n9.data == NULL || hxc_l_id.data == NULL ? hxc_l_tmp_class_field_load_result_n9.data == hxc_l_id.data : hxc_l_tmp_class_field_load_result_n9.byte_length == hxc_l_id.byte_length && (hxc_l_tmp_class_field_load_result_n9.byte_length == 0 || memcmp(hxc_l_tmp_class_field_load_result_n9.data, hxc_l_id.data, hxc_l_tmp_class_field_load_result_n9.byte_length) == 0);
    if (hxc_l_tmp_string_equality_result_n5)
    {
      hxc_l_gc_roots[7] = (const void *)hxc_l_npc;
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return hxc_l_npc;
    }
  }
  hxc_l_gc_roots[6] = (const void *)NULL;
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return NULL;
}

struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectDefinition *hxc_caxecraft_content_RuntimeContentRegistry_findStatefulObject(struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_self, hxc_string hxc_l_id)
{
  const void *volatile hxc_l_gc_roots[8] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 8, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_g = 0;
  if (hxc_l_self == NULL)
  {
    abort();
  }
  struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n0 = (*hxc_l_self).hxc_statefulObjects;
  hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_class_field_load_result_n0;
  struct hxc_array_ref *hxc_l_g1 = hxc_l_tmp_class_field_load_result_n0;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n1 = hxc_l_g;
    hxc_l_gc_roots[2] = (const void *)hxc_l_g1;
    int32_t hxc_l_tmp_array_length_result_n3;
    if (hxc_array_ref_length(hxc_l_g1, &hxc_l_tmp_array_length_result_n3) != HXC_STATUS_OK)
    {
      abort();
    }
    if (!(hxc_l_tmp_load_result_n1 < hxc_l_tmp_array_length_result_n3))
    {
      break;
    }
    struct hxc_array_ref *hxc_l_tmp_load_result_n4 = hxc_l_g1;
    hxc_l_gc_roots[3] = (const void *)hxc_l_tmp_load_result_n4;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectDefinition *hxc_l_tmp_array_get_result_n6;
    if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n4, (size_t)hxc_l_g, &hxc_l_tmp_array_get_result_n6) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[4] = (const void *)hxc_l_tmp_array_get_result_n6;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectDefinition *hxc_l_object = hxc_l_tmp_array_get_result_n6;
    hxc_l_g = hxc_i32_add_wrapping(hxc_l_g, 1);
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectDefinition *hxc_l_tmp_load_result_n8 = hxc_l_object;
    hxc_l_gc_roots[5] = (const void *)hxc_l_tmp_load_result_n8;
    if (hxc_l_tmp_load_result_n8 == NULL)
    {
      abort();
    }
    hxc_string hxc_l_tmp_class_field_load_result_n9 = (*hxc_l_tmp_load_result_n8).hxc_base.hxc_id;
    bool hxc_l_tmp_string_equality_result_n5 = hxc_l_tmp_class_field_load_result_n9.data == NULL || hxc_l_id.data == NULL ? hxc_l_tmp_class_field_load_result_n9.data == hxc_l_id.data : hxc_l_tmp_class_field_load_result_n9.byte_length == hxc_l_id.byte_length && (hxc_l_tmp_class_field_load_result_n9.byte_length == 0 || memcmp(hxc_l_tmp_class_field_load_result_n9.data, hxc_l_id.data, hxc_l_tmp_class_field_load_result_n9.byte_length) == 0);
    if (hxc_l_tmp_string_equality_result_n5)
    {
      hxc_l_gc_roots[7] = (const void *)hxc_l_object;
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return hxc_l_object;
    }
  }
  hxc_l_gc_roots[6] = (const void *)NULL;
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return NULL;
}

bool hxc_caxecraft_content_RuntimeContentRegistry_hasBlock(struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_self, hxc_string hxc_l_id)
{
  const void *volatile hxc_l_gc_roots[3] = { NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 3, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_l_self == NULL)
  {
    abort();
  }
  struct hxc_caxecraft_content_RuntimeContentPack_RuntimeBlockDefinition *hxc_l_tmp_instance_call_result_n0 = hxc_caxecraft_content_RuntimeContentRegistry_findBlock(hxc_l_self, hxc_l_id);
  hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_instance_call_result_n0;
  hxc_l_gc_roots[2] = (const void *)NULL;
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return hxc_l_tmp_instance_call_result_n0 != NULL;
}

bool hxc_caxecraft_content_RuntimeContentRegistry_hasEffect(struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_self, hxc_string hxc_l_id)
{
  const void *volatile hxc_l_gc_roots[6] = { NULL, NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 6, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_g = 0;
  if (hxc_l_self == NULL)
  {
    abort();
  }
  struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n0 = (*hxc_l_self).hxc_effects;
  hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_class_field_load_result_n0;
  struct hxc_array_ref *hxc_l_g1 = hxc_l_tmp_class_field_load_result_n0;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n1 = hxc_l_g;
    hxc_l_gc_roots[2] = (const void *)hxc_l_g1;
    int32_t hxc_l_tmp_array_length_result_n3;
    if (hxc_array_ref_length(hxc_l_g1, &hxc_l_tmp_array_length_result_n3) != HXC_STATUS_OK)
    {
      abort();
    }
    if (!(hxc_l_tmp_load_result_n1 < hxc_l_tmp_array_length_result_n3))
    {
      break;
    }
    struct hxc_array_ref *hxc_l_tmp_load_result_n4 = hxc_l_g1;
    hxc_l_gc_roots[3] = (const void *)hxc_l_tmp_load_result_n4;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEffectDefinition *hxc_l_tmp_array_get_result_n6;
    if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n4, (size_t)hxc_l_g, &hxc_l_tmp_array_get_result_n6) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[4] = (const void *)hxc_l_tmp_array_get_result_n6;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEffectDefinition *hxc_l_effect = hxc_l_tmp_array_get_result_n6;
    hxc_l_g = hxc_i32_add_wrapping(hxc_l_g, 1);
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEffectDefinition *hxc_l_tmp_load_result_n8 = hxc_l_effect;
    hxc_l_gc_roots[5] = (const void *)hxc_l_tmp_load_result_n8;
    if (hxc_l_tmp_load_result_n8 == NULL)
    {
      abort();
    }
    hxc_string hxc_l_tmp_class_field_load_result_n9 = (*hxc_l_tmp_load_result_n8).hxc_base.hxc_id;
    bool hxc_l_tmp_string_equality_result_n5 = hxc_l_tmp_class_field_load_result_n9.data == NULL || hxc_l_id.data == NULL ? hxc_l_tmp_class_field_load_result_n9.data == hxc_l_id.data : hxc_l_tmp_class_field_load_result_n9.byte_length == hxc_l_id.byte_length && (hxc_l_tmp_class_field_load_result_n9.byte_length == 0 || memcmp(hxc_l_tmp_class_field_load_result_n9.data, hxc_l_id.data, hxc_l_tmp_class_field_load_result_n9.byte_length) == 0);
    if (hxc_l_tmp_string_equality_result_n5)
    {
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return true;
    }
  }
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return false;
}

bool hxc_caxecraft_content_RuntimeContentRegistry_hasEntity(struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_self, hxc_string hxc_l_id)
{
  const void *volatile hxc_l_gc_roots[3] = { NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 3, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_l_self == NULL)
  {
    abort();
  }
  struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEnemyDefinition *hxc_l_tmp_instance_call_result_n0 = hxc_caxecraft_content_RuntimeContentRegistry_findEnemy(hxc_l_self, hxc_l_id);
  hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_instance_call_result_n0;
  hxc_l_gc_roots[2] = (const void *)NULL;
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return hxc_l_tmp_instance_call_result_n0 != NULL;
}

bool hxc_caxecraft_content_RuntimeContentRegistry_hasFluid(struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_self, hxc_string hxc_l_id)
{
  const void *volatile hxc_l_gc_roots[3] = { NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 3, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_l_self == NULL)
  {
    abort();
  }
  struct hxc_caxecraft_content_RuntimeContentPack_RuntimeFluidDefinition *hxc_l_tmp_instance_call_result_n0 = hxc_caxecraft_content_RuntimeContentRegistry_findFluid(hxc_l_self, hxc_l_id);
  hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_instance_call_result_n0;
  hxc_l_gc_roots[2] = (const void *)NULL;
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return hxc_l_tmp_instance_call_result_n0 != NULL;
}

bool hxc_caxecraft_content_RuntimeContentRegistry_hasItem(struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_self, hxc_string hxc_l_id)
{
  const void *volatile hxc_l_gc_roots[3] = { NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 3, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_l_self == NULL)
  {
    abort();
  }
  struct hxc_caxecraft_content_RuntimeContentPack_RuntimeItemDefinition *hxc_l_tmp_instance_call_result_n0 = hxc_caxecraft_content_RuntimeContentRegistry_findItem(hxc_l_self, hxc_l_id);
  hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_instance_call_result_n0;
  hxc_l_gc_roots[2] = (const void *)NULL;
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return hxc_l_tmp_instance_call_result_n0 != NULL;
}

bool hxc_caxecraft_content_RuntimeContentRegistry_hasNpc(struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_self, hxc_string hxc_l_id)
{
  const void *volatile hxc_l_gc_roots[3] = { NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 3, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_l_self == NULL)
  {
    abort();
  }
  struct hxc_caxecraft_content_RuntimeContentPack_RuntimeNpcDefinition *hxc_l_tmp_instance_call_result_n0 = hxc_caxecraft_content_RuntimeContentRegistry_findNpc(hxc_l_self, hxc_l_id);
  hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_instance_call_result_n0;
  hxc_l_gc_roots[2] = (const void *)NULL;
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return hxc_l_tmp_instance_call_result_n0 != NULL;
}

bool hxc_caxecraft_content_RuntimeContentRegistry_hasPrefab(struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_self, hxc_string hxc_l_id)
{
  const void *volatile hxc_l_gc_roots[1] = { NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 1, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  (void)hxc_l_id;
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return false;
}

bool hxc_caxecraft_content_RuntimeContentRegistry_hasSignal(struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_self, hxc_string hxc_l_id)
{
  const void *volatile hxc_l_gc_roots[1] = { NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 1, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  (void)hxc_l_id;
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return false;
}

bool hxc_caxecraft_content_RuntimeContentRegistry_hasState(struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_self, hxc_string hxc_l_id)
{
  const void *volatile hxc_l_gc_roots[6] = { NULL, NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 6, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_g = 0;
  if (hxc_l_self == NULL)
  {
    abort();
  }
  struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n0 = (*hxc_l_self).hxc_states;
  hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_class_field_load_result_n0;
  struct hxc_array_ref *hxc_l_g1 = hxc_l_tmp_class_field_load_result_n0;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n1 = hxc_l_g;
    hxc_l_gc_roots[2] = (const void *)hxc_l_g1;
    int32_t hxc_l_tmp_array_length_result_n3;
    if (hxc_array_ref_length(hxc_l_g1, &hxc_l_tmp_array_length_result_n3) != HXC_STATUS_OK)
    {
      abort();
    }
    if (!(hxc_l_tmp_load_result_n1 < hxc_l_tmp_array_length_result_n3))
    {
      break;
    }
    struct hxc_array_ref *hxc_l_tmp_load_result_n4 = hxc_l_g1;
    hxc_l_gc_roots[3] = (const void *)hxc_l_tmp_load_result_n4;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeLocatedId *hxc_l_tmp_array_get_result_n6;
    if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n4, (size_t)hxc_l_g, &hxc_l_tmp_array_get_result_n6) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[4] = (const void *)hxc_l_tmp_array_get_result_n6;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeLocatedId *hxc_l_state = hxc_l_tmp_array_get_result_n6;
    hxc_l_g = hxc_i32_add_wrapping(hxc_l_g, 1);
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeLocatedId *hxc_l_tmp_load_result_n8 = hxc_l_state;
    hxc_l_gc_roots[5] = (const void *)hxc_l_tmp_load_result_n8;
    if (hxc_l_tmp_load_result_n8 == NULL)
    {
      abort();
    }
    hxc_string hxc_l_tmp_class_field_load_result_n9 = (*hxc_l_tmp_load_result_n8).hxc_id;
    bool hxc_l_tmp_string_equality_result_n5 = hxc_l_tmp_class_field_load_result_n9.data == NULL || hxc_l_id.data == NULL ? hxc_l_tmp_class_field_load_result_n9.data == hxc_l_id.data : hxc_l_tmp_class_field_load_result_n9.byte_length == hxc_l_id.byte_length && (hxc_l_tmp_class_field_load_result_n9.byte_length == 0 || memcmp(hxc_l_tmp_class_field_load_result_n9.data, hxc_l_id.data, hxc_l_tmp_class_field_load_result_n9.byte_length) == 0);
    if (hxc_l_tmp_string_equality_result_n5)
    {
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return true;
    }
  }
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return false;
}

bool hxc_caxecraft_content_RuntimeContentRegistry_hasStatefulObject(struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_self, hxc_string hxc_l_id)
{
  const void *volatile hxc_l_gc_roots[3] = { NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 3, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_l_self == NULL)
  {
    abort();
  }
  struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectDefinition *hxc_l_tmp_instance_call_result_n0 = hxc_caxecraft_content_RuntimeContentRegistry_findStatefulObject(hxc_l_self, hxc_l_id);
  hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_instance_call_result_n0;
  hxc_l_gc_roots[2] = (const void *)NULL;
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return hxc_l_tmp_instance_call_result_n0 != NULL;
}

bool hxc_caxecraft_content_RuntimeContentRegistry_isAirBlock(struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_self, hxc_string hxc_l_id)
{
  const void *volatile hxc_l_gc_roots[1] = { NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 1, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_l_self == NULL)
  {
    abort();
  }
  hxc_string hxc_l_tmp_class_field_load_result_n0 = (*hxc_l_self).hxc_airBlock;
  bool hxc_l_tmp_string_equality_result_n2 = hxc_l_id.data == NULL || hxc_l_tmp_class_field_load_result_n0.data == NULL ? hxc_l_id.data == hxc_l_tmp_class_field_load_result_n0.data : hxc_l_id.byte_length == hxc_l_tmp_class_field_load_result_n0.byte_length && (hxc_l_id.byte_length == 0 || memcmp(hxc_l_id.data, hxc_l_tmp_class_field_load_result_n0.data, hxc_l_id.byte_length) == 0);
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return hxc_l_tmp_string_equality_result_n2;
}

struct hxc_caxecraft_domain_AquaticProfile hxc_caxecraft_content_RuntimeContentRegistry_itemAquaticProfile(struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_self, int32_t hxc_l_code)
{
  const void *volatile hxc_l_gc_roots[13] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 13, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  bool hxc_l_tmp_short_circuit_result_n2 = hxc_l_code >= 0;
  if (hxc_l_code >= 0)
  {
    if (hxc_l_self == NULL)
    {
      abort();
    }
    struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n0 = (*hxc_l_self).hxc_items;
    hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_class_field_load_result_n0;
    int32_t hxc_l_tmp_array_length_result_n1;
    if (hxc_array_ref_length(hxc_l_tmp_class_field_load_result_n0, &hxc_l_tmp_array_length_result_n1) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_short_circuit_result_n2 = hxc_l_code < hxc_l_tmp_array_length_result_n1;
  }
  if (hxc_l_tmp_short_circuit_result_n2)
  {
    if (hxc_l_self == NULL)
    {
      abort();
    }
    struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n3 = (*hxc_l_self).hxc_items;
    hxc_l_gc_roots[2] = (const void *)hxc_l_tmp_class_field_load_result_n3;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeItemDefinition *hxc_l_tmp_array_get_result_n4;
    if (hxc_array_ref_get_copy(hxc_l_tmp_class_field_load_result_n3, (size_t)hxc_l_code, &hxc_l_tmp_array_get_result_n4) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[3] = (const void *)hxc_l_tmp_array_get_result_n4;
    if (hxc_l_tmp_array_get_result_n4 == NULL)
    {
      abort();
    }
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference hxc_l_tmp_class_field_load_result_n5 = (*hxc_l_tmp_array_get_result_n4).hxc_aquaticProfile;
    hxc_l_gc_roots[4] = hxc_l_tmp_class_field_load_result_n5.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference_RuntimeReferenceReady ? (const void *)hxc_l_tmp_class_field_load_result_n5.hxc_payload.hxc_RuntimeReferenceReady.hxc_reference : NULL;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference hxc_l_g = hxc_l_tmp_class_field_load_result_n5;
    hxc_l_gc_roots[5] = hxc_l_g.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference_RuntimeReferenceReady ? (const void *)hxc_l_g.hxc_payload.hxc_RuntimeReferenceReady.hxc_reference : NULL;
    switch (hxc_l_g.hxc_tag) {
      case hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference_NoRuntimeReference:
        {
          break;
        }
      case hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference_RuntimeReferenceReady:
        {
          hxc_l_gc_roots[6] = hxc_l_g.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference_RuntimeReferenceReady ? (const void *)hxc_l_g.hxc_payload.hxc_RuntimeReferenceReady.hxc_reference : NULL;
          if (hxc_l_g.hxc_tag != hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference_RuntimeReferenceReady)
          {
            abort();
          }
          struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_tmp_enum_payload_project_n8 = hxc_l_g.hxc_payload.hxc_RuntimeReferenceReady.hxc_reference;
          hxc_l_gc_roots[7] = (const void *)hxc_l_tmp_enum_payload_project_n8;
          struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_reference = hxc_l_tmp_enum_payload_project_n8;
          struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_tmp_load_result_n9 = hxc_l_reference;
          hxc_l_gc_roots[8] = (const void *)hxc_l_tmp_load_result_n9;
          if (hxc_l_tmp_load_result_n9 == NULL)
          {
            abort();
          }
          hxc_string hxc_l_tmp_class_field_load_result_n10 = (*hxc_l_tmp_load_result_n9).hxc_id;
          struct hxc_caxecraft_content_RuntimeContentPack_RuntimeAquaticDefinition *hxc_l_tmp_instance_call_result_n11 = hxc_caxecraft_content_RuntimeContentRegistry_findAquatic(hxc_l_self, hxc_l_tmp_class_field_load_result_n10);
          hxc_l_gc_roots[9] = (const void *)hxc_l_tmp_instance_call_result_n11;
          struct hxc_caxecraft_content_RuntimeContentPack_RuntimeAquaticDefinition *hxc_l_definition = hxc_l_tmp_instance_call_result_n11;
          hxc_l_gc_roots[10] = (const void *)hxc_l_definition;
          hxc_l_gc_roots[11] = (const void *)NULL;
          if (hxc_l_definition != NULL)
          {
            struct hxc_caxecraft_content_RuntimeContentPack_RuntimeAquaticDefinition *hxc_l_tmp_load_result_n13 = hxc_l_definition;
            hxc_l_gc_roots[12] = (const void *)hxc_l_tmp_load_result_n13;
            if (hxc_l_tmp_load_result_n13 == NULL)
            {
              abort();
            }
            struct hxc_caxecraft_domain_AquaticProfile hxc_l_tmp_instance_call_result_n14 = hxc_caxecraft_content_RuntimeContentPack_RuntimeAquaticDefinition_profile(hxc_l_tmp_load_result_n13);
            if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
            {
              abort();
            }
            return hxc_l_tmp_instance_call_result_n14;
          }
          break;
        }
      default:
        {
          abort();
        }
    }
  }
  if (hxc_l_self == NULL)
  {
    abort();
  }
  struct hxc_caxecraft_domain_AquaticProfile hxc_l_tmp_instance_call_result_n15 = hxc_caxecraft_content_RuntimeContentRegistry_defaultAquaticProfile(hxc_l_self);
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return hxc_l_tmp_instance_call_result_n15;
}

hxc_string hxc_caxecraft_content_RuntimeContentRegistry_itemIdAt(struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_self, int32_t hxc_l_index)
{
  const void *volatile hxc_l_gc_roots[4] = { NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 4, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_returned_string_owner_n4 = { 0 };
  bool hxc_l_tmp_short_circuit_result_n2 = hxc_l_index < 0;
  if (!(hxc_l_index < 0))
  {
    if (hxc_l_self == NULL)
    {
      abort();
    }
    struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n0 = (*hxc_l_self).hxc_items;
    hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_class_field_load_result_n0;
    int32_t hxc_l_tmp_array_length_result_n1;
    if (hxc_array_ref_length(hxc_l_tmp_class_field_load_result_n0, &hxc_l_tmp_array_length_result_n1) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_short_circuit_result_n2 = hxc_l_index >= hxc_l_tmp_array_length_result_n1;
  }
  if (!hxc_l_tmp_short_circuit_result_n2)
  {
    if (hxc_l_self == NULL)
    {
      abort();
    }
    struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n4 = (*hxc_l_self).hxc_items;
    hxc_l_gc_roots[2] = (const void *)hxc_l_tmp_class_field_load_result_n4;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeItemDefinition *hxc_l_tmp_array_get_result_n5;
    if (hxc_array_ref_get_copy(hxc_l_tmp_class_field_load_result_n4, (size_t)hxc_l_index, &hxc_l_tmp_array_get_result_n5) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[3] = (const void *)hxc_l_tmp_array_get_result_n5;
    if (hxc_l_tmp_array_get_result_n5 == NULL)
    {
      abort();
    }
    hxc_string hxc_l_tmp_class_field_load_result_n6 = (*hxc_l_tmp_array_get_result_n5).hxc_base.hxc_id;
    hxc_l_tmp_returned_string_owner_n4 = hxc_l_tmp_class_field_load_result_n6;
    if (hxc_string_retain(hxc_l_tmp_returned_string_owner_n4) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return hxc_l_tmp_returned_string_owner_n4;
  }
  hxc_string hxc_l_tmp_returned_string_owner_n3 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
  if (hxc_string_retain(hxc_l_tmp_returned_string_owner_n3) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return hxc_l_tmp_returned_string_owner_n3;
}

hxc_string hxc_caxecraft_content_RuntimeContentRegistry_itemIdForStorageCode(struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_self, int32_t hxc_l_code)
{
  const void *volatile hxc_l_gc_roots[4] = { NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 4, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_returned_string_owner_n4 = { 0 };
  bool hxc_l_tmp_short_circuit_result_n2 = hxc_l_code >= 0;
  if (hxc_l_code >= 0)
  {
    if (hxc_l_self == NULL)
    {
      abort();
    }
    struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n0 = (*hxc_l_self).hxc_items;
    hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_class_field_load_result_n0;
    int32_t hxc_l_tmp_array_length_result_n1;
    if (hxc_array_ref_length(hxc_l_tmp_class_field_load_result_n0, &hxc_l_tmp_array_length_result_n1) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_short_circuit_result_n2 = hxc_l_code < hxc_l_tmp_array_length_result_n1;
  }
  if (!hxc_l_tmp_short_circuit_result_n2)
  {
    hxc_l_tmp_returned_string_owner_n4 = (hxc_string){ (const uint8_t *)"", 0, true, NULL };
    if (hxc_string_retain(hxc_l_tmp_returned_string_owner_n4) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return hxc_l_tmp_returned_string_owner_n4;
  }
  if (hxc_l_self == NULL)
  {
    abort();
  }
  struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n3 = (*hxc_l_self).hxc_items;
  hxc_l_gc_roots[2] = (const void *)hxc_l_tmp_class_field_load_result_n3;
  struct hxc_caxecraft_content_RuntimeContentPack_RuntimeItemDefinition *hxc_l_tmp_array_get_result_n4;
  if (hxc_array_ref_get_copy(hxc_l_tmp_class_field_load_result_n3, (size_t)hxc_l_code, &hxc_l_tmp_array_get_result_n4) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_gc_roots[3] = (const void *)hxc_l_tmp_array_get_result_n4;
  if (hxc_l_tmp_array_get_result_n4 == NULL)
  {
    abort();
  }
  hxc_string hxc_l_tmp_class_field_load_result_n5 = (*hxc_l_tmp_array_get_result_n4).hxc_base.hxc_id;
  hxc_string hxc_l_tmp_returned_string_owner_n3 = hxc_l_tmp_class_field_load_result_n5;
  if (hxc_string_retain(hxc_l_tmp_returned_string_owner_n3) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return hxc_l_tmp_returned_string_owner_n3;
}

int32_t hxc_caxecraft_content_RuntimeContentRegistry_itemPlacementBlockStorageCode(struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_self, int32_t hxc_l_code)
{
  const void *volatile hxc_l_gc_roots[9] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 9, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_reference = { 0 };
  bool hxc_l_tmp_short_circuit_result_n2 = hxc_l_code >= 0;
  if (hxc_l_code >= 0)
  {
    if (hxc_l_self == NULL)
    {
      abort();
    }
    struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n0 = (*hxc_l_self).hxc_items;
    hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_class_field_load_result_n0;
    int32_t hxc_l_tmp_array_length_result_n1;
    if (hxc_array_ref_length(hxc_l_tmp_class_field_load_result_n0, &hxc_l_tmp_array_length_result_n1) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_short_circuit_result_n2 = hxc_l_code < hxc_l_tmp_array_length_result_n1;
  }
  if (!hxc_l_tmp_short_circuit_result_n2)
  {
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return -1;
  }
  if (hxc_l_self == NULL)
  {
    abort();
  }
  struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n3 = (*hxc_l_self).hxc_items;
  hxc_l_gc_roots[2] = (const void *)hxc_l_tmp_class_field_load_result_n3;
  struct hxc_caxecraft_content_RuntimeContentPack_RuntimeItemDefinition *hxc_l_tmp_array_get_result_n4;
  if (hxc_array_ref_get_copy(hxc_l_tmp_class_field_load_result_n3, (size_t)hxc_l_code, &hxc_l_tmp_array_get_result_n4) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_gc_roots[3] = (const void *)hxc_l_tmp_array_get_result_n4;
  if (hxc_l_tmp_array_get_result_n4 == NULL)
  {
    abort();
  }
  struct hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference hxc_l_tmp_class_field_load_result_n5 = (*hxc_l_tmp_array_get_result_n4).hxc_placementBlock;
  hxc_l_gc_roots[4] = hxc_l_tmp_class_field_load_result_n5.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference_RuntimeReferenceReady ? (const void *)hxc_l_tmp_class_field_load_result_n5.hxc_payload.hxc_RuntimeReferenceReady.hxc_reference : NULL;
  struct hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference hxc_l_g = hxc_l_tmp_class_field_load_result_n5;
  hxc_l_gc_roots[5] = hxc_l_g.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference_RuntimeReferenceReady ? (const void *)hxc_l_g.hxc_payload.hxc_RuntimeReferenceReady.hxc_reference : NULL;
  switch (hxc_l_g.hxc_tag) {
    case hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference_NoRuntimeReference:
      {
        break;
      }
    case hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference_RuntimeReferenceReady:
      {
        hxc_l_gc_roots[6] = hxc_l_g.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference_RuntimeReferenceReady ? (const void *)hxc_l_g.hxc_payload.hxc_RuntimeReferenceReady.hxc_reference : NULL;
        if (hxc_l_g.hxc_tag != hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference_RuntimeReferenceReady)
        {
          abort();
        }
        struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_tmp_enum_payload_project_n8 = hxc_l_g.hxc_payload.hxc_RuntimeReferenceReady.hxc_reference;
        hxc_l_gc_roots[7] = (const void *)hxc_l_tmp_enum_payload_project_n8;
        hxc_l_reference = hxc_l_tmp_enum_payload_project_n8;
        struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_tmp_load_result_n9 = hxc_l_reference;
        hxc_l_gc_roots[8] = (const void *)hxc_l_tmp_load_result_n9;
        if (hxc_l_tmp_load_result_n9 == NULL)
        {
          abort();
        }
        hxc_string hxc_l_tmp_class_field_load_result_n10 = (*hxc_l_tmp_load_result_n9).hxc_id;
        int32_t hxc_l_tmp_instance_call_result_n11 = hxc_caxecraft_content_RuntimeContentRegistry_blockStorageCode(hxc_l_self, hxc_l_tmp_class_field_load_result_n10);
        if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
        {
          abort();
        }
        return hxc_l_tmp_instance_call_result_n11;
      }
    default:
      {
        abort();
      }
  }
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return -1;
}

struct hxc_caxecraft_content_RuntimePresentation *hxc_caxecraft_content_RuntimeContentRegistry_itemPresentation(struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_self, int32_t hxc_l_code)
{
  const void *volatile hxc_l_gc_roots[6] = { NULL, NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 6, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  bool hxc_l_tmp_short_circuit_result_n2 = hxc_l_code >= 0;
  if (hxc_l_code >= 0)
  {
    if (hxc_l_self == NULL)
    {
      abort();
    }
    struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n0 = (*hxc_l_self).hxc_items;
    hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_class_field_load_result_n0;
    int32_t hxc_l_tmp_array_length_result_n1;
    if (hxc_array_ref_length(hxc_l_tmp_class_field_load_result_n0, &hxc_l_tmp_array_length_result_n1) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_short_circuit_result_n2 = hxc_l_code < hxc_l_tmp_array_length_result_n1;
  }
  if (!hxc_l_tmp_short_circuit_result_n2)
  {
    hxc_l_gc_roots[5] = (const void *)NULL;
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return NULL;
  }
  if (hxc_l_self == NULL)
  {
    abort();
  }
  struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n3 = (*hxc_l_self).hxc_items;
  hxc_l_gc_roots[2] = (const void *)hxc_l_tmp_class_field_load_result_n3;
  struct hxc_caxecraft_content_RuntimeContentPack_RuntimeItemDefinition *hxc_l_tmp_array_get_result_n4;
  if (hxc_array_ref_get_copy(hxc_l_tmp_class_field_load_result_n3, (size_t)hxc_l_code, &hxc_l_tmp_array_get_result_n4) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_gc_roots[3] = (const void *)hxc_l_tmp_array_get_result_n4;
  if (hxc_l_tmp_array_get_result_n4 == NULL)
  {
    abort();
  }
  struct hxc_caxecraft_content_RuntimePresentation *hxc_l_tmp_class_field_load_result_n5 = (*hxc_l_tmp_array_get_result_n4).hxc_presentation;
  hxc_l_gc_roots[4] = (const void *)hxc_l_tmp_class_field_load_result_n5;
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return hxc_l_tmp_class_field_load_result_n5;
}

bool hxc_caxecraft_content_RuntimeContentRegistry_itemProvidesAquaticProfile(struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_self, int32_t hxc_l_code)
{
  const void *volatile hxc_l_gc_roots[5] = { NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 5, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  bool hxc_l_tmp_short_circuit_result_n2 = hxc_l_code >= 0;
  if (hxc_l_code >= 0)
  {
    if (hxc_l_self == NULL)
    {
      abort();
    }
    struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n0 = (*hxc_l_self).hxc_items;
    hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_class_field_load_result_n0;
    int32_t hxc_l_tmp_array_length_result_n1;
    if (hxc_array_ref_length(hxc_l_tmp_class_field_load_result_n0, &hxc_l_tmp_array_length_result_n1) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_short_circuit_result_n2 = hxc_l_code < hxc_l_tmp_array_length_result_n1;
  }
  if (!hxc_l_tmp_short_circuit_result_n2)
  {
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return false;
  }
  if (hxc_l_self == NULL)
  {
    abort();
  }
  struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n3 = (*hxc_l_self).hxc_items;
  hxc_l_gc_roots[2] = (const void *)hxc_l_tmp_class_field_load_result_n3;
  struct hxc_caxecraft_content_RuntimeContentPack_RuntimeItemDefinition *hxc_l_tmp_array_get_result_n4;
  if (hxc_array_ref_get_copy(hxc_l_tmp_class_field_load_result_n3, (size_t)hxc_l_code, &hxc_l_tmp_array_get_result_n4) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_gc_roots[3] = (const void *)hxc_l_tmp_array_get_result_n4;
  if (hxc_l_tmp_array_get_result_n4 == NULL)
  {
    abort();
  }
  struct hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference hxc_l_tmp_class_field_load_result_n5 = (*hxc_l_tmp_array_get_result_n4).hxc_aquaticProfile;
  hxc_l_gc_roots[4] = hxc_l_tmp_class_field_load_result_n5.hxc_tag == hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference_RuntimeReferenceReady ? (const void *)hxc_l_tmp_class_field_load_result_n5.hxc_payload.hxc_RuntimeReferenceReady.hxc_reference : NULL;
  switch (hxc_l_tmp_class_field_load_result_n5.hxc_tag) {
    case hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference_NoRuntimeReference:
      {
        break;
      }
    case hxc_caxecraft_content_RuntimeContentPack_RuntimeOptionalReference_RuntimeReferenceReady:
      {
        if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
        {
          abort();
        }
        return true;
      }
    default:
      {
        abort();
      }
  }
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return false;
}

int32_t hxc_caxecraft_content_RuntimeContentRegistry_itemStorageCode(struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_self, hxc_string hxc_l_id)
{
  const void *volatile hxc_l_gc_roots[4] = { NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 4, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_g = 0;
  if (hxc_l_self == NULL)
  {
    abort();
  }
  struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n0 = (*hxc_l_self).hxc_items;
  hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_class_field_load_result_n0;
  int32_t hxc_l_tmp_array_length_result_n1;
  if (hxc_array_ref_length(hxc_l_tmp_class_field_load_result_n0, &hxc_l_tmp_array_length_result_n1) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_g1 = hxc_l_tmp_array_length_result_n1;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n2 = hxc_l_g;
    if (!(hxc_l_tmp_load_result_n2 < hxc_l_g1))
    {
      break;
    }
    int32_t hxc_l_tmp_increment_load_result_n4 = hxc_l_g;
    hxc_l_g = hxc_i32_add_wrapping(hxc_l_tmp_increment_load_result_n4, 1);
    int32_t hxc_l_index = hxc_l_tmp_increment_load_result_n4;
    struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n5 = (*hxc_l_self).hxc_items;
    hxc_l_gc_roots[2] = (const void *)hxc_l_tmp_class_field_load_result_n5;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeItemDefinition *hxc_l_tmp_array_get_result_n7;
    if (hxc_array_ref_get_copy(hxc_l_tmp_class_field_load_result_n5, (size_t)hxc_l_index, &hxc_l_tmp_array_get_result_n7) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[3] = (const void *)hxc_l_tmp_array_get_result_n7;
    if (hxc_l_tmp_array_get_result_n7 == NULL)
    {
      abort();
    }
    hxc_string hxc_l_tmp_class_field_load_result_n8 = (*hxc_l_tmp_array_get_result_n7).hxc_base.hxc_id;
    bool hxc_l_tmp_string_equality_result_n5 = hxc_l_tmp_class_field_load_result_n8.data == NULL || hxc_l_id.data == NULL ? hxc_l_tmp_class_field_load_result_n8.data == hxc_l_id.data : hxc_l_tmp_class_field_load_result_n8.byte_length == hxc_l_id.byte_length && (hxc_l_tmp_class_field_load_result_n8.byte_length == 0 || memcmp(hxc_l_tmp_class_field_load_result_n8.data, hxc_l_id.data, hxc_l_tmp_class_field_load_result_n8.byte_length) == 0);
    if (hxc_l_tmp_string_equality_result_n5)
    {
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return hxc_l_index;
    }
  }
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return -1;
}

enum hxc_caxecraft_content_RuntimeItemUseProfile hxc_caxecraft_content_RuntimeContentRegistry_itemUseProfile(struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_self, int32_t hxc_l_code)
{
  const void *volatile hxc_l_gc_roots[4] = { NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 4, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  bool hxc_l_tmp_short_circuit_result_n2 = hxc_l_code >= 0;
  if (hxc_l_code >= 0)
  {
    if (hxc_l_self == NULL)
    {
      abort();
    }
    struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n0 = (*hxc_l_self).hxc_items;
    hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_class_field_load_result_n0;
    int32_t hxc_l_tmp_array_length_result_n1;
    if (hxc_array_ref_length(hxc_l_tmp_class_field_load_result_n0, &hxc_l_tmp_array_length_result_n1) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_short_circuit_result_n2 = hxc_l_code < hxc_l_tmp_array_length_result_n1;
  }
  if (!hxc_l_tmp_short_circuit_result_n2)
  {
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return hxc_caxecraft_content_RuntimeItemUseProfile_NoItemUse;
  }
  if (hxc_l_self == NULL)
  {
    abort();
  }
  struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n3 = (*hxc_l_self).hxc_items;
  hxc_l_gc_roots[2] = (const void *)hxc_l_tmp_class_field_load_result_n3;
  struct hxc_caxecraft_content_RuntimeContentPack_RuntimeItemDefinition *hxc_l_tmp_array_get_result_n4;
  if (hxc_array_ref_get_copy(hxc_l_tmp_class_field_load_result_n3, (size_t)hxc_l_code, &hxc_l_tmp_array_get_result_n4) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_gc_roots[3] = (const void *)hxc_l_tmp_array_get_result_n4;
  if (hxc_l_tmp_array_get_result_n4 == NULL)
  {
    abort();
  }
  enum hxc_caxecraft_content_RuntimeItemUseProfile hxc_l_tmp_class_field_load_result_n5 = (*hxc_l_tmp_array_get_result_n4).hxc_useProfile;
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return hxc_l_tmp_class_field_load_result_n5;
}

int32_t hxc_caxecraft_content_RuntimeContentRegistry_maximumItemQuantity(struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_self, hxc_string hxc_l_id)
{
  const void *volatile hxc_l_gc_roots[5] = { NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 5, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_l_self == NULL)
  {
    abort();
  }
  struct hxc_caxecraft_content_RuntimeContentPack_RuntimeItemDefinition *hxc_l_tmp_instance_call_result_n0 = hxc_caxecraft_content_RuntimeContentRegistry_findItem(hxc_l_self, hxc_l_id);
  hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_instance_call_result_n0;
  struct hxc_caxecraft_content_RuntimeContentPack_RuntimeItemDefinition *hxc_l_item = hxc_l_tmp_instance_call_result_n0;
  hxc_l_gc_roots[2] = (const void *)hxc_l_item;
  hxc_l_gc_roots[3] = (const void *)NULL;
  if (!(hxc_l_item == NULL))
  {
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeItemDefinition *hxc_l_tmp_load_result_n2 = hxc_l_item;
    hxc_l_gc_roots[4] = (const void *)hxc_l_tmp_load_result_n2;
    if (hxc_l_tmp_load_result_n2 == NULL)
    {
      abort();
    }
    int32_t hxc_l_tmp_class_field_load_result_n3 = (*hxc_l_tmp_load_result_n2).hxc_maximumStack;
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return hxc_l_tmp_class_field_load_result_n3;
  }
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return 0;
}

hxc_string hxc_caxecraft_content_RuntimeContentRegistry_npcIdAt(struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_self, int32_t hxc_l_index)
{
  const void *volatile hxc_l_gc_roots[4] = { NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 4, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_returned_string_owner_n4 = { 0 };
  bool hxc_l_tmp_short_circuit_result_n2 = hxc_l_index < 0;
  if (!(hxc_l_index < 0))
  {
    if (hxc_l_self == NULL)
    {
      abort();
    }
    struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n0 = (*hxc_l_self).hxc_npcs;
    hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_class_field_load_result_n0;
    int32_t hxc_l_tmp_array_length_result_n1;
    if (hxc_array_ref_length(hxc_l_tmp_class_field_load_result_n0, &hxc_l_tmp_array_length_result_n1) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_short_circuit_result_n2 = hxc_l_index >= hxc_l_tmp_array_length_result_n1;
  }
  if (!hxc_l_tmp_short_circuit_result_n2)
  {
    if (hxc_l_self == NULL)
    {
      abort();
    }
    struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n4 = (*hxc_l_self).hxc_npcs;
    hxc_l_gc_roots[2] = (const void *)hxc_l_tmp_class_field_load_result_n4;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeNpcDefinition *hxc_l_tmp_array_get_result_n5;
    if (hxc_array_ref_get_copy(hxc_l_tmp_class_field_load_result_n4, (size_t)hxc_l_index, &hxc_l_tmp_array_get_result_n5) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[3] = (const void *)hxc_l_tmp_array_get_result_n5;
    if (hxc_l_tmp_array_get_result_n5 == NULL)
    {
      abort();
    }
    hxc_string hxc_l_tmp_class_field_load_result_n6 = (*hxc_l_tmp_array_get_result_n5).hxc_base.hxc_id;
    hxc_l_tmp_returned_string_owner_n4 = hxc_l_tmp_class_field_load_result_n6;
    if (hxc_string_retain(hxc_l_tmp_returned_string_owner_n4) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return hxc_l_tmp_returned_string_owner_n4;
  }
  hxc_string hxc_l_tmp_returned_string_owner_n3 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
  if (hxc_string_retain(hxc_l_tmp_returned_string_owner_n3) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return hxc_l_tmp_returned_string_owner_n3;
}

struct hxc_caxecraft_content_ActorPresentationResolution hxc_caxecraft_content_RuntimeContentRegistry_resolveActorPresentation(struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_self, hxc_string hxc_l_id)
{
  const void *volatile hxc_l_gc_roots[15] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 15, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_enum_payload_0_owner_n3 = { 0 };
  hxc_string hxc_l_tmp_enum_payload_0_owner_n5 = { 0 };
  if (hxc_l_self == NULL)
  {
    abort();
  }
  struct hxc_caxecraft_content_RuntimeContentPack_RuntimeNpcDefinition *hxc_l_tmp_instance_call_result_n0 = hxc_caxecraft_content_RuntimeContentRegistry_findNpc(hxc_l_self, hxc_l_id);
  hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_instance_call_result_n0;
  struct hxc_caxecraft_content_RuntimeContentPack_RuntimeNpcDefinition *hxc_l_npc = hxc_l_tmp_instance_call_result_n0;
  hxc_l_gc_roots[2] = (const void *)hxc_l_npc;
  hxc_l_gc_roots[3] = (const void *)NULL;
  if (hxc_l_npc != NULL)
  {
    hxc_l_gc_roots[4] = (const void *)hxc_l_npc;
    struct hxc_caxecraft_content_RuntimePresentation *hxc_l_tmp_class_field_load_result_n3 = (*hxc_l_npc).hxc_presentation;
    hxc_l_gc_roots[5] = (const void *)hxc_l_tmp_class_field_load_result_n3;
    if (hxc_l_tmp_class_field_load_result_n3 == NULL)
    {
      abort();
    }
    hxc_string hxc_l_tmp_class_field_load_result_n4 = (*hxc_l_tmp_class_field_load_result_n3).hxc_asset;
    hxc_l_tmp_enum_payload_0_owner_n3 = hxc_l_tmp_class_field_load_result_n4;
    if (hxc_string_retain(hxc_l_tmp_enum_payload_0_owner_n3) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_string hxc_l_tmp_enum_payload_0_owned_load_result_n5 = hxc_l_tmp_enum_payload_0_owner_n3;
    hxc_l_gc_roots[6] = (const void *)hxc_l_npc;
    struct hxc_caxecraft_content_RuntimePresentation *hxc_l_tmp_class_field_load_result_n7 = (*hxc_l_npc).hxc_presentation;
    hxc_l_gc_roots[7] = (const void *)hxc_l_tmp_class_field_load_result_n7;
    if (hxc_l_tmp_class_field_load_result_n7 == NULL)
    {
      abort();
    }
    int32_t hxc_l_tmp_class_field_load_result_n8 = (*hxc_l_tmp_class_field_load_result_n7).hxc_cellIndex;
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return (struct hxc_caxecraft_content_ActorPresentationResolution){ .hxc_tag = hxc_caxecraft_content_ActorPresentationResolution_ActorPresentationResolved, .hxc_payload.hxc_ActorPresentationResolved.hxc_asset = hxc_l_tmp_enum_payload_0_owned_load_result_n5, .hxc_payload.hxc_ActorPresentationResolved.hxc_cellIndex = hxc_l_tmp_class_field_load_result_n8 };
  }
  struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEnemyDefinition *hxc_l_tmp_instance_call_result_n10 = hxc_caxecraft_content_RuntimeContentRegistry_findEnemy(hxc_l_self, hxc_l_id);
  hxc_l_gc_roots[8] = (const void *)hxc_l_tmp_instance_call_result_n10;
  struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEnemyDefinition *hxc_l_enemy = hxc_l_tmp_instance_call_result_n10;
  hxc_l_gc_roots[9] = (const void *)hxc_l_enemy;
  hxc_l_gc_roots[10] = (const void *)NULL;
  if (!(hxc_l_enemy == NULL))
  {
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEnemyDefinition *hxc_l_tmp_load_result_n13 = hxc_l_enemy;
    hxc_l_gc_roots[11] = (const void *)hxc_l_tmp_load_result_n13;
    if (hxc_l_tmp_load_result_n13 == NULL)
    {
      abort();
    }
    struct hxc_caxecraft_content_RuntimePresentation *hxc_l_tmp_class_field_load_result_n14 = (*hxc_l_tmp_load_result_n13).hxc_presentation;
    hxc_l_gc_roots[12] = (const void *)hxc_l_tmp_class_field_load_result_n14;
    if (hxc_l_tmp_class_field_load_result_n14 == NULL)
    {
      abort();
    }
    hxc_string hxc_l_tmp_class_field_load_result_n15 = (*hxc_l_tmp_class_field_load_result_n14).hxc_asset;
    hxc_l_tmp_enum_payload_0_owner_n5 = hxc_l_tmp_class_field_load_result_n15;
    if (hxc_string_retain(hxc_l_tmp_enum_payload_0_owner_n5) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_string hxc_l_tmp_enum_payload_0_owned_load_result_n16 = hxc_l_tmp_enum_payload_0_owner_n5;
    hxc_l_gc_roots[13] = (const void *)hxc_l_enemy;
    struct hxc_caxecraft_content_RuntimePresentation *hxc_l_tmp_class_field_load_result_n18 = (*hxc_l_enemy).hxc_presentation;
    hxc_l_gc_roots[14] = (const void *)hxc_l_tmp_class_field_load_result_n18;
    if (hxc_l_tmp_class_field_load_result_n18 == NULL)
    {
      abort();
    }
    int32_t hxc_l_tmp_class_field_load_result_n19 = (*hxc_l_tmp_class_field_load_result_n18).hxc_cellIndex;
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return (struct hxc_caxecraft_content_ActorPresentationResolution){ .hxc_tag = hxc_caxecraft_content_ActorPresentationResolution_ActorPresentationResolved, .hxc_payload.hxc_ActorPresentationResolved.hxc_asset = hxc_l_tmp_enum_payload_0_owned_load_result_n16, .hxc_payload.hxc_ActorPresentationResolved.hxc_cellIndex = hxc_l_tmp_class_field_load_result_n19 };
  }
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return (struct hxc_caxecraft_content_ActorPresentationResolution){ .hxc_tag = hxc_caxecraft_content_ActorPresentationResolution_UnknownActorPresentation };
}

struct hxc_caxecraft_content_ActorContentResolution hxc_caxecraft_content_RuntimeContentRegistry_resolveEnemy(struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_self, hxc_string hxc_l_id)
{
  const void *volatile hxc_l_gc_roots[16] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 16, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  struct hxc_caxecraft_domain_WanderChaseMeleeProfile hxc_l_profile = { 0 };
  if (hxc_l_self == NULL)
  {
    abort();
  }
  struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEnemyDefinition *hxc_l_tmp_instance_call_result_n0 = hxc_caxecraft_content_RuntimeContentRegistry_findEnemy(hxc_l_self, hxc_l_id);
  hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_instance_call_result_n0;
  struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEnemyDefinition *hxc_l_enemy = hxc_l_tmp_instance_call_result_n0;
  hxc_l_gc_roots[2] = (const void *)hxc_l_enemy;
  hxc_l_gc_roots[3] = (const void *)NULL;
  if (!(hxc_l_enemy != NULL))
  {
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeNpcDefinition *hxc_l_tmp_instance_call_result_n37 = hxc_caxecraft_content_RuntimeContentRegistry_findNpc(hxc_l_self, hxc_l_id);
    hxc_l_gc_roots[14] = (const void *)hxc_l_tmp_instance_call_result_n37;
    hxc_l_gc_roots[15] = (const void *)NULL;
    if (!(hxc_l_tmp_instance_call_result_n37 != NULL))
    {
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return (struct hxc_caxecraft_content_ActorContentResolution){ .hxc_tag = hxc_caxecraft_content_ActorContentResolution_UnknownActorContent };
    }
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return (struct hxc_caxecraft_content_ActorContentResolution){ .hxc_tag = hxc_caxecraft_content_ActorContentResolution_WrongActorContentKind, .hxc_payload.hxc_WrongActorContentKind.hxc_actual = hxc_caxecraft_content_ActorContentKind_NpcContent };
  }
  hxc_l_gc_roots[4] = (const void *)hxc_l_enemy;
  int32_t hxc_l_tmp_class_field_load_result_n3 = (*hxc_l_enemy).hxc_noticeRadiusMilli;
  hxc_l_gc_roots[5] = (const void *)hxc_l_enemy;
  int32_t hxc_l_tmp_class_field_load_result_n5 = (*hxc_l_enemy).hxc_strikeRadiusMilli;
  hxc_l_gc_roots[6] = (const void *)hxc_l_enemy;
  int32_t hxc_l_tmp_class_field_load_result_n7 = (*hxc_l_enemy).hxc_attackRadiusMilli;
  hxc_l_gc_roots[7] = (const void *)hxc_l_enemy;
  int32_t hxc_l_tmp_class_field_load_result_n9 = (*hxc_l_enemy).hxc_windupTicks;
  hxc_l_gc_roots[8] = (const void *)hxc_l_enemy;
  int32_t hxc_l_tmp_class_field_load_result_n11 = (*hxc_l_enemy).hxc_recoveryTicks;
  hxc_l_gc_roots[9] = (const void *)hxc_l_enemy;
  int32_t hxc_l_tmp_class_field_load_result_n13 = (*hxc_l_enemy).hxc_stepMilli;
  hxc_l_gc_roots[10] = (const void *)hxc_l_enemy;
  struct hxc_caxecraft_content_RuntimeContentPack_RuntimeReference *hxc_l_tmp_class_field_load_result_n15 = (*hxc_l_enemy).hxc_drop;
  hxc_l_gc_roots[11] = (const void *)hxc_l_tmp_class_field_load_result_n15;
  if (hxc_l_tmp_class_field_load_result_n15 == NULL)
  {
    abort();
  }
  hxc_string hxc_l_tmp_class_field_load_result_n16 = (*hxc_l_tmp_class_field_load_result_n15).hxc_id;
  hxc_string hxc_l_tmp_record_field_drop_owner_n4 = hxc_l_tmp_class_field_load_result_n16;
  if (hxc_string_retain(hxc_l_tmp_record_field_drop_owner_n4) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_profile = (struct hxc_caxecraft_domain_WanderChaseMeleeProfile){ .hxc_attackRadiusMilli = hxc_l_tmp_class_field_load_result_n7, .hxc_drop = hxc_l_tmp_record_field_drop_owner_n4, .hxc_noticeRadiusMilli = hxc_l_tmp_class_field_load_result_n3, .hxc_recoveryTicks = hxc_l_tmp_class_field_load_result_n11, .hxc_stepMilli = hxc_l_tmp_class_field_load_result_n13, .hxc_strikeRadiusMilli = hxc_l_tmp_class_field_load_result_n5, .hxc_windupTicks = hxc_l_tmp_class_field_load_result_n9 };
  hxc_l_gc_roots[12] = (const void *)hxc_l_enemy;
  int32_t hxc_l_tmp_class_field_load_result_n20 = (*hxc_l_enemy).hxc_maximumHealth;
  int32_t hxc_l_tmp_record_field_maximumHealth_n5 = hxc_l_tmp_class_field_load_result_n20;
  struct hxc_caxecraft_domain_AquaticProfile hxc_l_tmp_instance_call_result_n21 = hxc_caxecraft_content_RuntimeContentRegistry_defaultAquaticProfile(hxc_l_self);
  struct hxc_caxecraft_domain_AquaticProfile hxc_l_tmp_record_field_aquaticProfile_n6 = hxc_l_tmp_instance_call_result_n21;
  hxc_l_gc_roots[13] = (const void *)hxc_l_enemy;
  hxc_string hxc_l_tmp_class_field_load_result_n23 = (*hxc_l_enemy).hxc_behaviorProfile;
  bool hxc_l_tmp_string_equality_result_n7 = hxc_l_tmp_class_field_load_result_n23.data != NULL && (hxc_l_tmp_class_field_load_result_n23.byte_length == (hxc_string){ (const uint8_t *)"telegraphed-charge", 18, true, NULL }.byte_length && (hxc_l_tmp_class_field_load_result_n23.byte_length == 0 || memcmp(hxc_l_tmp_class_field_load_result_n23.data, (hxc_string){ (const uint8_t *)"telegraphed-charge", 18, true, NULL }.data, hxc_l_tmp_class_field_load_result_n23.byte_length) == 0));
  bool hxc_l_tmp_string_equality_result_result_n25 = hxc_l_tmp_string_equality_result_n7;
  struct hxc_caxecraft_domain_ActorControllerProfile hxc_l_tmp_conditional_managed_result_n8 = { 0 };
  if (hxc_l_tmp_string_equality_result_result_n25)
  {
    struct hxc_caxecraft_domain_WanderChaseMeleeProfile hxc_l_tmp_enum_payload_0_owner_n9 = hxc_l_profile;
    if (hxc_record_daefea2e_retain(&hxc_l_tmp_enum_payload_0_owner_n9) != HXC_STATUS_OK)
    {
      abort();
    }
    (void)(struct hxc_caxecraft_domain_ActorControllerProfile){ .hxc_tag = hxc_caxecraft_domain_ActorControllerProfile_TelegraphedCharge, .hxc_payload.hxc_TelegraphedCharge.hxc_profile = hxc_l_tmp_enum_payload_0_owner_n9 };
    hxc_l_tmp_conditional_managed_result_n8 = (struct hxc_caxecraft_domain_ActorControllerProfile){ .hxc_tag = hxc_caxecraft_domain_ActorControllerProfile_TelegraphedCharge, .hxc_payload.hxc_TelegraphedCharge.hxc_profile = hxc_l_tmp_enum_payload_0_owner_n9 };
  }
  else
  {
    struct hxc_caxecraft_domain_WanderChaseMeleeProfile hxc_l_tmp_enum_payload_0_owner_n10 = hxc_l_profile;
    if (hxc_record_daefea2e_retain(&hxc_l_tmp_enum_payload_0_owner_n10) != HXC_STATUS_OK)
    {
      abort();
    }
    (void)(struct hxc_caxecraft_domain_ActorControllerProfile){ .hxc_tag = hxc_caxecraft_domain_ActorControllerProfile_WanderChaseMelee, .hxc_payload.hxc_WanderChaseMelee.hxc_profile = hxc_l_tmp_enum_payload_0_owner_n10 };
    hxc_l_tmp_conditional_managed_result_n8 = (struct hxc_caxecraft_domain_ActorControllerProfile){ .hxc_tag = hxc_caxecraft_domain_ActorControllerProfile_WanderChaseMelee, .hxc_payload.hxc_WanderChaseMelee.hxc_profile = hxc_l_tmp_enum_payload_0_owner_n10 };
  }
  struct hxc_caxecraft_domain_ActorControllerProfile hxc_l_tmp_conditional_managed_move_result_n32 = hxc_l_tmp_conditional_managed_result_n8;
  struct hxc_caxecraft_domain_AquaticProfile hxc_l_tmp_record_field_aquaticProfile_load_result_n33 = hxc_l_tmp_record_field_aquaticProfile_n6;
  int32_t hxc_l_tmp_record_field_maximumHealth_load_result_n34 = hxc_l_tmp_record_field_maximumHealth_n5;
  hxc_record_daefea2e_destroy(&hxc_l_profile);
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return (struct hxc_caxecraft_content_ActorContentResolution){ .hxc_tag = hxc_caxecraft_content_ActorContentResolution_ActorContentResolved, .hxc_payload.hxc_ActorContentResolved.hxc_profile = (struct hxc_caxecraft_content_ActorMechanicsProfile){ .hxc_aquaticProfile = hxc_l_tmp_record_field_aquaticProfile_load_result_n33, .hxc_controller = hxc_l_tmp_conditional_managed_move_result_n32, .hxc_maximumHealth = hxc_l_tmp_record_field_maximumHealth_load_result_n34 } };
}

struct hxc_caxecraft_content_FluidContentResolution hxc_caxecraft_content_RuntimeContentRegistry_resolveFluid(struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_self, hxc_string hxc_l_id)
{
  const void *volatile hxc_l_gc_roots[6] = { NULL, NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 6, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_l_self == NULL)
  {
    abort();
  }
  struct hxc_caxecraft_content_RuntimeContentPack_RuntimeFluidDefinition *hxc_l_tmp_instance_call_result_n0 = hxc_caxecraft_content_RuntimeContentRegistry_findFluid(hxc_l_self, hxc_l_id);
  hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_instance_call_result_n0;
  struct hxc_caxecraft_content_RuntimeContentPack_RuntimeFluidDefinition *hxc_l_fluid = hxc_l_tmp_instance_call_result_n0;
  hxc_l_gc_roots[2] = (const void *)hxc_l_fluid;
  hxc_l_gc_roots[3] = (const void *)NULL;
  if (!(hxc_l_fluid == NULL))
  {
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeFluidDefinition *hxc_l_tmp_load_result_n4 = hxc_l_fluid;
    hxc_l_gc_roots[4] = (const void *)hxc_l_tmp_load_result_n4;
    if (hxc_l_tmp_load_result_n4 == NULL)
    {
      abort();
    }
    struct hxc_caxecraft_content_RuntimePresentation *hxc_l_tmp_class_field_load_result_n5 = (*hxc_l_tmp_load_result_n4).hxc_presentation;
    hxc_l_gc_roots[5] = (const void *)hxc_l_tmp_class_field_load_result_n5;
    if (hxc_l_tmp_class_field_load_result_n5 == NULL)
    {
      abort();
    }
    int32_t hxc_l_tmp_class_field_load_result_n6 = (*hxc_l_tmp_class_field_load_result_n5).hxc_cellIndex;
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return (struct hxc_caxecraft_content_FluidContentResolution){ .hxc_tag = hxc_caxecraft_content_FluidContentResolution_FluidContentResolved, .hxc_payload.hxc_FluidContentResolved.hxc_simulation = hxc_caxecraft_content_LevelFluidSimulation_BoundedWater, .hxc_payload.hxc_FluidContentResolved.hxc_presentationCell = hxc_l_tmp_class_field_load_result_n6 };
  }
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return (struct hxc_caxecraft_content_FluidContentResolution){ .hxc_tag = hxc_caxecraft_content_FluidContentResolution_UnknownFluidContent };
}

struct hxc_caxecraft_content_ItemContentResolution hxc_caxecraft_content_RuntimeContentRegistry_resolveItem(struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_self, hxc_string hxc_l_id)
{
  const void *volatile hxc_l_gc_roots[1] = { NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 1, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_l_self == NULL)
  {
    abort();
  }
  int32_t hxc_l_tmp_instance_call_result_n0 = hxc_caxecraft_content_RuntimeContentRegistry_itemStorageCode(hxc_l_self, hxc_l_id);
  int32_t hxc_l_code = hxc_l_tmp_instance_call_result_n0;
  if (!(hxc_l_code < 0))
  {
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return (struct hxc_caxecraft_content_ItemContentResolution){ .hxc_tag = hxc_caxecraft_content_ItemContentResolution_ItemContentResolved, .hxc_payload.hxc_ItemContentResolved.hxc_code = hxc_l_code };
  }
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return (struct hxc_caxecraft_content_ItemContentResolution){ .hxc_tag = hxc_caxecraft_content_ItemContentResolution_UnknownItemContent };
}

struct hxc_caxecraft_content_ActorContentResolution hxc_caxecraft_content_RuntimeContentRegistry_resolveNpc(struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_self, hxc_string hxc_l_id)
{
  const void *volatile hxc_l_gc_roots[8] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 8, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_l_self == NULL)
  {
    abort();
  }
  struct hxc_caxecraft_content_RuntimeContentPack_RuntimeNpcDefinition *hxc_l_tmp_instance_call_result_n0 = hxc_caxecraft_content_RuntimeContentRegistry_findNpc(hxc_l_self, hxc_l_id);
  hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_instance_call_result_n0;
  struct hxc_caxecraft_content_RuntimeContentPack_RuntimeNpcDefinition *hxc_l_npc = hxc_l_tmp_instance_call_result_n0;
  hxc_l_gc_roots[2] = (const void *)hxc_l_npc;
  hxc_l_gc_roots[3] = (const void *)NULL;
  if (hxc_l_npc != NULL)
  {
    hxc_l_gc_roots[4] = (const void *)hxc_l_npc;
    int32_t hxc_l_tmp_class_field_load_result_n3 = (*hxc_l_npc).hxc_maximumHealth;
    struct hxc_caxecraft_domain_AquaticProfile hxc_l_tmp_instance_call_result_n4 = hxc_caxecraft_content_RuntimeContentRegistry_defaultAquaticProfile(hxc_l_self);
    hxc_l_gc_roots[5] = (const void *)hxc_l_npc;
    int32_t hxc_l_tmp_class_field_load_result_n6 = (*hxc_l_npc).hxc_interactionRadiusMilli;
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return (struct hxc_caxecraft_content_ActorContentResolution){ .hxc_tag = hxc_caxecraft_content_ActorContentResolution_ActorContentResolved, .hxc_payload.hxc_ActorContentResolved.hxc_profile = (struct hxc_caxecraft_content_ActorMechanicsProfile){ .hxc_aquaticProfile = hxc_l_tmp_instance_call_result_n4, .hxc_controller = (struct hxc_caxecraft_domain_ActorControllerProfile){ .hxc_tag = hxc_caxecraft_domain_ActorControllerProfile_StationaryDialogue, .hxc_payload.hxc_StationaryDialogue.hxc_interactionRadiusMilli = hxc_l_tmp_class_field_load_result_n6 }, .hxc_maximumHealth = hxc_l_tmp_class_field_load_result_n3 } };
  }
  struct hxc_caxecraft_content_RuntimeContentPack_RuntimeEnemyDefinition *hxc_l_tmp_instance_call_result_n10 = hxc_caxecraft_content_RuntimeContentRegistry_findEnemy(hxc_l_self, hxc_l_id);
  hxc_l_gc_roots[6] = (const void *)hxc_l_tmp_instance_call_result_n10;
  hxc_l_gc_roots[7] = (const void *)NULL;
  if (!(hxc_l_tmp_instance_call_result_n10 != NULL))
  {
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return (struct hxc_caxecraft_content_ActorContentResolution){ .hxc_tag = hxc_caxecraft_content_ActorContentResolution_UnknownActorContent };
  }
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return (struct hxc_caxecraft_content_ActorContentResolution){ .hxc_tag = hxc_caxecraft_content_ActorContentResolution_WrongActorContentKind, .hxc_payload.hxc_WrongActorContentKind.hxc_actual = hxc_caxecraft_content_ActorContentKind_EnemyContent };
}

struct hxc_caxecraft_content_StatefulObjectContentResolution hxc_caxecraft_content_RuntimeContentRegistry_resolveStatefulObject(struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_self, hxc_string hxc_l_id, hxc_string hxc_l_state)
{
  const void *volatile hxc_l_gc_roots[13] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 13, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_enum_payload_3_owner_n5 = { 0 };
  if (hxc_l_self == NULL)
  {
    abort();
  }
  struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectDefinition *hxc_l_tmp_instance_call_result_n0 = hxc_caxecraft_content_RuntimeContentRegistry_findStatefulObject(hxc_l_self, hxc_l_id);
  hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_instance_call_result_n0;
  struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectDefinition *hxc_l_object = hxc_l_tmp_instance_call_result_n0;
  hxc_l_gc_roots[2] = (const void *)hxc_l_object;
  hxc_l_gc_roots[3] = (const void *)NULL;
  if (hxc_l_object == NULL)
  {
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return (struct hxc_caxecraft_content_StatefulObjectContentResolution){ .hxc_tag = hxc_caxecraft_content_StatefulObjectContentResolution_UnknownStatefulObjectContent };
  }
  struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectDefinition *hxc_l_tmp_load_result_n3 = hxc_l_object;
  hxc_l_gc_roots[4] = (const void *)hxc_l_tmp_load_result_n3;
  if (hxc_l_tmp_load_result_n3 == NULL)
  {
    abort();
  }
  struct hxc_caxecraft_content_RuntimePresentation *hxc_l_tmp_instance_call_result_n4 = hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectDefinition_presentationFor(hxc_l_tmp_load_result_n3, hxc_l_state);
  hxc_l_gc_roots[5] = (const void *)hxc_l_tmp_instance_call_result_n4;
  struct hxc_caxecraft_content_RuntimePresentation *hxc_l_presentation = hxc_l_tmp_instance_call_result_n4;
  hxc_l_gc_roots[6] = (const void *)hxc_l_presentation;
  hxc_l_gc_roots[7] = (const void *)NULL;
  if (!(hxc_l_presentation == NULL))
  {
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectDefinition *hxc_l_tmp_load_result_n7 = hxc_l_object;
    hxc_l_gc_roots[8] = (const void *)hxc_l_tmp_load_result_n7;
    if (hxc_l_tmp_load_result_n7 == NULL)
    {
      abort();
    }
    int32_t hxc_l_tmp_class_field_load_result_n8 = (*hxc_l_tmp_load_result_n7).hxc_interactionRadiusMilli;
    hxc_l_gc_roots[9] = (const void *)hxc_l_object;
    struct hxc_caxecraft_content_StatefulObjectBounds hxc_l_tmp_instance_call_result_n10 = hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectDefinition_copyBounds(hxc_l_object);
    hxc_l_gc_roots[10] = (const void *)hxc_l_object;
    struct hxc_array_ref *hxc_l_tmp_instance_call_result_n12 = hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectDefinition_copyStateMechanics(hxc_l_object);
    struct hxc_caxecraft_content_RuntimePresentation *hxc_l_tmp_load_result_n13 = hxc_l_presentation;
    hxc_l_gc_roots[11] = (const void *)hxc_l_tmp_load_result_n13;
    if (hxc_l_tmp_load_result_n13 == NULL)
    {
      abort();
    }
    hxc_string hxc_l_tmp_class_field_load_result_n14 = (*hxc_l_tmp_load_result_n13).hxc_asset;
    hxc_l_tmp_enum_payload_3_owner_n5 = hxc_l_tmp_class_field_load_result_n14;
    if (hxc_string_retain(hxc_l_tmp_enum_payload_3_owner_n5) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_string hxc_l_tmp_enum_payload_3_owned_load_result_n15 = hxc_l_tmp_enum_payload_3_owner_n5;
    hxc_l_gc_roots[12] = (const void *)hxc_l_presentation;
    int32_t hxc_l_tmp_class_field_load_result_n17 = (*hxc_l_presentation).hxc_cellIndex;
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return (struct hxc_caxecraft_content_StatefulObjectContentResolution){ .hxc_tag = hxc_caxecraft_content_StatefulObjectContentResolution_StatefulObjectContentResolved, .hxc_payload.hxc_StatefulObjectContentResolved.hxc_interactionRadiusMilli = hxc_l_tmp_class_field_load_result_n8, .hxc_payload.hxc_StatefulObjectContentResolved.hxc_bounds = hxc_l_tmp_instance_call_result_n10, .hxc_payload.hxc_StatefulObjectContentResolved.hxc_states = hxc_l_tmp_instance_call_result_n12, .hxc_payload.hxc_StatefulObjectContentResolved.hxc_presentationAsset = hxc_l_tmp_enum_payload_3_owned_load_result_n15, .hxc_payload.hxc_StatefulObjectContentResolved.hxc_presentationCell = hxc_l_tmp_class_field_load_result_n17 };
  }
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return (struct hxc_caxecraft_content_StatefulObjectContentResolution){ .hxc_tag = hxc_caxecraft_content_StatefulObjectContentResolution_UnknownStatefulObjectContent };
}

struct hxc_caxecraft_content_TerrainContentResolution hxc_caxecraft_content_RuntimeContentRegistry_resolveTerrain(struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_self, hxc_string hxc_l_id)
{
  const void *volatile hxc_l_gc_roots[5] = { NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 5, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_l_self == NULL)
  {
    abort();
  }
  struct hxc_caxecraft_content_RuntimeContentPack_RuntimeBlockDefinition *hxc_l_tmp_instance_call_result_n0 = hxc_caxecraft_content_RuntimeContentRegistry_findBlock(hxc_l_self, hxc_l_id);
  hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_instance_call_result_n0;
  struct hxc_caxecraft_content_RuntimeContentPack_RuntimeBlockDefinition *hxc_l_block = hxc_l_tmp_instance_call_result_n0;
  hxc_l_gc_roots[2] = (const void *)hxc_l_block;
  hxc_l_gc_roots[3] = (const void *)NULL;
  if (!(hxc_l_block == NULL))
  {
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeBlockDefinition *hxc_l_tmp_load_result_n3 = hxc_l_block;
    hxc_l_gc_roots[4] = (const void *)hxc_l_tmp_load_result_n3;
    if (hxc_l_tmp_load_result_n3 == NULL)
    {
      abort();
    }
    int32_t hxc_l_tmp_class_field_load_result_n4 = (*hxc_l_tmp_load_result_n3).hxc_storageCode;
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return (struct hxc_caxecraft_content_TerrainContentResolution){ .hxc_tag = hxc_caxecraft_content_TerrainContentResolution_TerrainContentResolved, .hxc_payload.hxc_TerrainContentResolved.hxc_code = hxc_l_tmp_class_field_load_result_n4 };
  }
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return (struct hxc_caxecraft_content_TerrainContentResolution){ .hxc_tag = hxc_caxecraft_content_TerrainContentResolution_UnknownTerrainContent };
}

hxc_string hxc_caxecraft_content_RuntimeContentRegistry_stateIdAt(struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_self, int32_t hxc_l_index)
{
  const void *volatile hxc_l_gc_roots[4] = { NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 4, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_returned_string_owner_n4 = { 0 };
  bool hxc_l_tmp_short_circuit_result_n2 = hxc_l_index < 0;
  if (!(hxc_l_index < 0))
  {
    if (hxc_l_self == NULL)
    {
      abort();
    }
    struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n0 = (*hxc_l_self).hxc_states;
    hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_class_field_load_result_n0;
    int32_t hxc_l_tmp_array_length_result_n1;
    if (hxc_array_ref_length(hxc_l_tmp_class_field_load_result_n0, &hxc_l_tmp_array_length_result_n1) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_short_circuit_result_n2 = hxc_l_index >= hxc_l_tmp_array_length_result_n1;
  }
  if (!hxc_l_tmp_short_circuit_result_n2)
  {
    if (hxc_l_self == NULL)
    {
      abort();
    }
    struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n4 = (*hxc_l_self).hxc_states;
    hxc_l_gc_roots[2] = (const void *)hxc_l_tmp_class_field_load_result_n4;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeLocatedId *hxc_l_tmp_array_get_result_n5;
    if (hxc_array_ref_get_copy(hxc_l_tmp_class_field_load_result_n4, (size_t)hxc_l_index, &hxc_l_tmp_array_get_result_n5) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[3] = (const void *)hxc_l_tmp_array_get_result_n5;
    if (hxc_l_tmp_array_get_result_n5 == NULL)
    {
      abort();
    }
    hxc_string hxc_l_tmp_class_field_load_result_n6 = (*hxc_l_tmp_array_get_result_n5).hxc_id;
    hxc_l_tmp_returned_string_owner_n4 = hxc_l_tmp_class_field_load_result_n6;
    if (hxc_string_retain(hxc_l_tmp_returned_string_owner_n4) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return hxc_l_tmp_returned_string_owner_n4;
  }
  hxc_string hxc_l_tmp_returned_string_owner_n3 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
  if (hxc_string_retain(hxc_l_tmp_returned_string_owner_n3) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return hxc_l_tmp_returned_string_owner_n3;
}

bool hxc_caxecraft_content_RuntimeContentRegistry_statefulObjectHasState(struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_self, hxc_string hxc_l_objectType, hxc_string hxc_l_state)
{
  const void *volatile hxc_l_gc_roots[7] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 7, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_l_self == NULL)
  {
    abort();
  }
  struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectDefinition *hxc_l_tmp_instance_call_result_n0 = hxc_caxecraft_content_RuntimeContentRegistry_findStatefulObject(hxc_l_self, hxc_l_objectType);
  hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_instance_call_result_n0;
  struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectDefinition *hxc_l_object = hxc_l_tmp_instance_call_result_n0;
  struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectDefinition *hxc_l_tmp_load_result_n1 = hxc_l_object;
  hxc_l_gc_roots[2] = (const void *)hxc_l_tmp_load_result_n1;
  hxc_l_gc_roots[3] = (const void *)NULL;
  bool hxc_l_tmp_short_circuit_result_n4 = hxc_l_tmp_load_result_n1 != NULL;
  if (hxc_l_tmp_load_result_n1 != NULL)
  {
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectDefinition *hxc_l_tmp_load_result_n2 = hxc_l_object;
    hxc_l_gc_roots[4] = (const void *)hxc_l_tmp_load_result_n2;
    if (hxc_l_tmp_load_result_n2 == NULL)
    {
      abort();
    }
    struct hxc_caxecraft_content_RuntimePresentation *hxc_l_tmp_instance_call_result_n3 = hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectDefinition_presentationFor(hxc_l_tmp_load_result_n2, hxc_l_state);
    hxc_l_gc_roots[5] = (const void *)hxc_l_tmp_instance_call_result_n3;
    hxc_l_gc_roots[6] = (const void *)NULL;
    hxc_l_tmp_short_circuit_result_n4 = hxc_l_tmp_instance_call_result_n3 != NULL;
  }
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return hxc_l_tmp_short_circuit_result_n4;
}

struct hxc_caxecraft_content_RuntimePresentation *hxc_caxecraft_content_RuntimeContentRegistry_statefulObjectPresentation(struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_self, hxc_string hxc_l_id, hxc_string hxc_l_state)
{
  const void *volatile hxc_l_gc_roots[7] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 7, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_l_self == NULL)
  {
    abort();
  }
  struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectDefinition *hxc_l_tmp_instance_call_result_n0 = hxc_caxecraft_content_RuntimeContentRegistry_findStatefulObject(hxc_l_self, hxc_l_id);
  hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_instance_call_result_n0;
  struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectDefinition *hxc_l_object = hxc_l_tmp_instance_call_result_n0;
  hxc_l_gc_roots[2] = (const void *)hxc_l_object;
  hxc_l_gc_roots[3] = (const void *)NULL;
  if (!(hxc_l_object == NULL))
  {
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectDefinition *hxc_l_tmp_load_result_n2 = hxc_l_object;
    hxc_l_gc_roots[5] = (const void *)hxc_l_tmp_load_result_n2;
    if (hxc_l_tmp_load_result_n2 == NULL)
    {
      abort();
    }
    struct hxc_caxecraft_content_RuntimePresentation *hxc_l_tmp_instance_call_result_n3 = hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectDefinition_presentationFor(hxc_l_tmp_load_result_n2, hxc_l_state);
    hxc_l_gc_roots[6] = (const void *)hxc_l_tmp_instance_call_result_n3;
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return hxc_l_tmp_instance_call_result_n3;
  }
  hxc_l_gc_roots[4] = (const void *)NULL;
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return NULL;
}

bool hxc_caxecraft_content_RuntimeContentRegistry_statefulObjectVisible(struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_self, hxc_string hxc_l_id, hxc_string hxc_l_state)
{
  const void *volatile hxc_l_gc_roots[5] = { NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 5, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_l_self == NULL)
  {
    abort();
  }
  struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectDefinition *hxc_l_tmp_instance_call_result_n0 = hxc_caxecraft_content_RuntimeContentRegistry_findStatefulObject(hxc_l_self, hxc_l_id);
  hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_instance_call_result_n0;
  struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectDefinition *hxc_l_object = hxc_l_tmp_instance_call_result_n0;
  struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectDefinition *hxc_l_tmp_load_result_n1 = hxc_l_object;
  hxc_l_gc_roots[2] = (const void *)hxc_l_tmp_load_result_n1;
  hxc_l_gc_roots[3] = (const void *)NULL;
  bool hxc_l_tmp_short_circuit_result_n4 = hxc_l_tmp_load_result_n1 != NULL;
  if (hxc_l_tmp_load_result_n1 != NULL)
  {
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectDefinition *hxc_l_tmp_load_result_n2 = hxc_l_object;
    hxc_l_gc_roots[4] = (const void *)hxc_l_tmp_load_result_n2;
    if (hxc_l_tmp_load_result_n2 == NULL)
    {
      abort();
    }
    bool hxc_l_tmp_instance_call_result_n3 = hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectDefinition_visibleFor(hxc_l_tmp_load_result_n2, hxc_l_state);
    hxc_l_tmp_short_circuit_result_n4 = hxc_l_tmp_instance_call_result_n3;
  }
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return hxc_l_tmp_short_circuit_result_n4;
}

bool hxc_caxecraft_content_RuntimeContentRegistry_supportsFeature(struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_self, hxc_string hxc_l_id)
{
  const void *volatile hxc_l_gc_roots[6] = { NULL, NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 6, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_g = 0;
  if (hxc_l_self == NULL)
  {
    abort();
  }
  struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n0 = (*hxc_l_self).hxc_features;
  hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_class_field_load_result_n0;
  struct hxc_array_ref *hxc_l_g1 = hxc_l_tmp_class_field_load_result_n0;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n1 = hxc_l_g;
    hxc_l_gc_roots[2] = (const void *)hxc_l_g1;
    int32_t hxc_l_tmp_array_length_result_n3;
    if (hxc_array_ref_length(hxc_l_g1, &hxc_l_tmp_array_length_result_n3) != HXC_STATUS_OK)
    {
      abort();
    }
    if (!(hxc_l_tmp_load_result_n1 < hxc_l_tmp_array_length_result_n3))
    {
      break;
    }
    struct hxc_array_ref *hxc_l_tmp_load_result_n4 = hxc_l_g1;
    hxc_l_gc_roots[3] = (const void *)hxc_l_tmp_load_result_n4;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeLocatedId *hxc_l_tmp_array_get_result_n6;
    if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n4, (size_t)hxc_l_g, &hxc_l_tmp_array_get_result_n6) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[4] = (const void *)hxc_l_tmp_array_get_result_n6;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeLocatedId *hxc_l_feature = hxc_l_tmp_array_get_result_n6;
    hxc_l_g = hxc_i32_add_wrapping(hxc_l_g, 1);
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeLocatedId *hxc_l_tmp_load_result_n8 = hxc_l_feature;
    hxc_l_gc_roots[5] = (const void *)hxc_l_tmp_load_result_n8;
    if (hxc_l_tmp_load_result_n8 == NULL)
    {
      abort();
    }
    hxc_string hxc_l_tmp_class_field_load_result_n9 = (*hxc_l_tmp_load_result_n8).hxc_id;
    bool hxc_l_tmp_string_equality_result_n5 = hxc_l_tmp_class_field_load_result_n9.data == NULL || hxc_l_id.data == NULL ? hxc_l_tmp_class_field_load_result_n9.data == hxc_l_id.data : hxc_l_tmp_class_field_load_result_n9.byte_length == hxc_l_id.byte_length && (hxc_l_tmp_class_field_load_result_n9.byte_length == 0 || memcmp(hxc_l_tmp_class_field_load_result_n9.data, hxc_l_id.data, hxc_l_tmp_class_field_load_result_n9.byte_length) == 0);
    if (hxc_l_tmp_string_equality_result_n5)
    {
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return true;
    }
  }
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return false;
}

struct hxc_caxecraft_domain_AquaticProfile hxc_caxecraft_content_RuntimeContentPack_RuntimeAquaticDefinition_profile(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeAquaticDefinition *hxc_l_self)
{
  const void *volatile hxc_l_gc_roots[1] = { NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 1, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_l_self == NULL)
  {
    abort();
  }
  int32_t hxc_l_tmp_class_field_load_result_n0 = (*hxc_l_self).hxc_maximumBreathTicks;
  int32_t hxc_l_tmp_class_field_load_result_n1 = (*hxc_l_self).hxc_breathRecoveryPerTick;
  int32_t hxc_l_tmp_class_field_load_result_n2 = (*hxc_l_self).hxc_horizontalControlMilli;
  int32_t hxc_l_tmp_class_field_load_result_n3 = (*hxc_l_self).hxc_ascentAccelerationMilli;
  int32_t hxc_l_tmp_class_field_load_result_n4 = (*hxc_l_self).hxc_descentAccelerationMilli;
  int32_t hxc_l_tmp_class_field_load_result_n5 = (*hxc_l_self).hxc_buoyancyAccelerationMilli;
  int32_t hxc_l_tmp_class_field_load_result_n6 = (*hxc_l_self).hxc_dragPerTickMilli;
  int32_t hxc_l_tmp_class_field_load_result_n7 = (*hxc_l_self).hxc_drowningIntervalTicks;
  bool hxc_l_tmp_class_field_load_result_n8 = (*hxc_l_self).hxc_underwaterMining;
  bool hxc_l_tmp_class_field_load_result_n9 = (*hxc_l_self).hxc_coldProtection;
  struct hxc_caxecraft_domain_AquaticProfile hxc_l_tmp_call_result_n10 = hxc_caxecraft_domain_Aquatics_profile(hxc_l_tmp_class_field_load_result_n0, hxc_l_tmp_class_field_load_result_n1, (double)hxc_l_tmp_class_field_load_result_n2 / 1000.0, (double)hxc_l_tmp_class_field_load_result_n3 / 1000.0, (double)hxc_l_tmp_class_field_load_result_n4 / 1000.0, (double)hxc_l_tmp_class_field_load_result_n5 / 1000.0, (double)hxc_l_tmp_class_field_load_result_n6 / 1000.0, hxc_l_tmp_class_field_load_result_n7, hxc_l_tmp_class_field_load_result_n8, hxc_l_tmp_class_field_load_result_n9);
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return hxc_l_tmp_call_result_n10;
}

struct hxc_caxecraft_content_StatefulObjectBounds hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectDefinition_copyBounds(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectDefinition *hxc_l_self)
{
  const void *volatile hxc_l_gc_roots[1] = { NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 1, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_l_self == NULL)
  {
    abort();
  }
  int32_t hxc_l_tmp_class_field_load_result_n0 = (*hxc_l_self).hxc_widthMilli;
  int32_t hxc_l_tmp_class_field_load_result_n1 = (*hxc_l_self).hxc_heightMilli;
  int32_t hxc_l_tmp_class_field_load_result_n2 = (*hxc_l_self).hxc_depthMilli;
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return (struct hxc_caxecraft_content_StatefulObjectBounds){ .hxc_depthMilli = hxc_l_tmp_class_field_load_result_n2, .hxc_heightMilli = hxc_l_tmp_class_field_load_result_n1, .hxc_widthMilli = hxc_l_tmp_class_field_load_result_n0 };
}

struct hxc_array_ref *hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectDefinition_copyStateMechanics(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectDefinition *hxc_l_self)
{
  const void *volatile hxc_l_gc_roots[8] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 8, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  struct hxc_caxecraft_content_StatefulObjectStateMechanics hxc_l_tmp_array_push_element_owner_n9 = { 0 };
  struct hxc_array_ref *hxc_l_tmp_array_create_result_n0 = NULL;
  if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(struct hxc_caxecraft_content_StatefulObjectStateMechanics), _Alignof(struct hxc_caxecraft_content_StatefulObjectStateMechanics), NULL, hxc_array_aa3a6727_element_copy, hxc_array_aa3a6727_element_assign, hxc_array_aa3a6727_element_destroy }, &hxc_l_tmp_array_create_result_n0) != HXC_STATUS_OK)
  {
    abort();
  }
  struct hxc_array_ref *hxc_l_result = hxc_l_tmp_array_create_result_n0;
  int32_t hxc_l_g = 0;
  if (hxc_l_self == NULL)
  {
    abort();
  }
  struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n1 = (*hxc_l_self).hxc_states;
  hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_class_field_load_result_n1;
  struct hxc_array_ref *hxc_l_g1 = hxc_l_tmp_class_field_load_result_n1;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n2 = hxc_l_g;
    hxc_l_gc_roots[2] = (const void *)hxc_l_g1;
    int32_t hxc_l_tmp_array_length_result_n4;
    if (hxc_array_ref_length(hxc_l_g1, &hxc_l_tmp_array_length_result_n4) != HXC_STATUS_OK)
    {
      abort();
    }
    if (!(hxc_l_tmp_load_result_n2 < hxc_l_tmp_array_length_result_n4))
    {
      break;
    }
    struct hxc_array_ref *hxc_l_tmp_load_result_n5 = hxc_l_g1;
    hxc_l_gc_roots[3] = (const void *)hxc_l_tmp_load_result_n5;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectState *hxc_l_tmp_array_get_result_n7;
    if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n5, (size_t)hxc_l_g, &hxc_l_tmp_array_get_result_n7) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[4] = (const void *)hxc_l_tmp_array_get_result_n7;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectState *hxc_l_state = hxc_l_tmp_array_get_result_n7;
    hxc_l_g = hxc_i32_add_wrapping(hxc_l_g, 1);
    struct hxc_array_ref *hxc_l_tmp_array_push_receiver_n5 = hxc_l_result;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectState *hxc_l_tmp_load_result_n10 = hxc_l_state;
    hxc_l_gc_roots[5] = (const void *)hxc_l_tmp_load_result_n10;
    if (hxc_l_tmp_load_result_n10 == NULL)
    {
      abort();
    }
    hxc_string hxc_l_tmp_class_field_load_result_n11 = (*hxc_l_tmp_load_result_n10).hxc_base.hxc_id;
    hxc_string hxc_l_tmp_record_field_state_owner_n6 = hxc_l_tmp_class_field_load_result_n11;
    if (hxc_string_retain(hxc_l_tmp_record_field_state_owner_n6) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_string hxc_l_tmp_record_field_state_n7 = hxc_l_tmp_record_field_state_owner_n6;
    hxc_l_gc_roots[6] = (const void *)hxc_l_state;
    bool hxc_l_tmp_class_field_load_result_n14 = (*hxc_l_state).hxc_solid;
    enum hxc_caxecraft_content_StatefulObjectCollisionProfile hxc_l_tmp_conditional_result_n8 = { 0 };
    if (hxc_l_tmp_class_field_load_result_n14)
    {
      hxc_l_tmp_conditional_result_n8 = hxc_caxecraft_content_StatefulObjectCollisionProfile_StatefulObjectSolid;
    }
    else
    {
      hxc_l_tmp_conditional_result_n8 = hxc_caxecraft_content_StatefulObjectCollisionProfile_StatefulObjectPassable;
    }
    enum hxc_caxecraft_content_StatefulObjectCollisionProfile hxc_l_tmp_conditional_load_result_n17 = hxc_l_tmp_conditional_result_n8;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectState *hxc_l_tmp_load_result_n18 = hxc_l_state;
    hxc_l_gc_roots[7] = (const void *)hxc_l_tmp_load_result_n18;
    if (hxc_l_tmp_load_result_n18 == NULL)
    {
      abort();
    }
    bool hxc_l_tmp_class_field_load_result_n19 = (*hxc_l_tmp_load_result_n18).hxc_visible;
    hxc_l_tmp_array_push_element_owner_n9 = (struct hxc_caxecraft_content_StatefulObjectStateMechanics){ .hxc_collision = hxc_l_tmp_conditional_load_result_n17, .hxc_state = hxc_l_tmp_record_field_state_n7, .hxc_visible = hxc_l_tmp_class_field_load_result_n19 };
    struct hxc_caxecraft_content_StatefulObjectStateMechanics hxc_l_tmp_array_push_element_borrow_result_n22 = hxc_l_tmp_array_push_element_owner_n9;
    int32_t hxc_l_tmp_array_push_result_n24;
    if (hxc_array_ref_push_copy(hxc_l_tmp_array_push_receiver_n5, &hxc_l_tmp_array_push_element_borrow_result_n22, &hxc_l_tmp_array_push_result_n24) != HXC_STATUS_OK)
    {
      abort();
    }
    (void)hxc_l_tmp_array_push_result_n24;
    hxc_record_c9d282d7_destroy(&hxc_l_tmp_array_push_element_owner_n9);
  }
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return hxc_l_result;
}

struct hxc_caxecraft_content_RuntimePresentation *hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectDefinition_presentationFor(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectDefinition *hxc_l_self, hxc_string hxc_l_stateId)
{
  const void *volatile hxc_l_gc_roots[9] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 9, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_g = 0;
  if (hxc_l_self == NULL)
  {
    abort();
  }
  struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n0 = (*hxc_l_self).hxc_states;
  hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_class_field_load_result_n0;
  struct hxc_array_ref *hxc_l_g1 = hxc_l_tmp_class_field_load_result_n0;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n1 = hxc_l_g;
    hxc_l_gc_roots[2] = (const void *)hxc_l_g1;
    int32_t hxc_l_tmp_array_length_result_n3;
    if (hxc_array_ref_length(hxc_l_g1, &hxc_l_tmp_array_length_result_n3) != HXC_STATUS_OK)
    {
      abort();
    }
    if (!(hxc_l_tmp_load_result_n1 < hxc_l_tmp_array_length_result_n3))
    {
      break;
    }
    struct hxc_array_ref *hxc_l_tmp_load_result_n4 = hxc_l_g1;
    hxc_l_gc_roots[3] = (const void *)hxc_l_tmp_load_result_n4;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectState *hxc_l_tmp_array_get_result_n6;
    if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n4, (size_t)hxc_l_g, &hxc_l_tmp_array_get_result_n6) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[4] = (const void *)hxc_l_tmp_array_get_result_n6;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectState *hxc_l_state = hxc_l_tmp_array_get_result_n6;
    hxc_l_g = hxc_i32_add_wrapping(hxc_l_g, 1);
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectState *hxc_l_tmp_load_result_n8 = hxc_l_state;
    hxc_l_gc_roots[5] = (const void *)hxc_l_tmp_load_result_n8;
    if (hxc_l_tmp_load_result_n8 == NULL)
    {
      abort();
    }
    hxc_string hxc_l_tmp_class_field_load_result_n9 = (*hxc_l_tmp_load_result_n8).hxc_base.hxc_id;
    bool hxc_l_tmp_string_equality_result_n5 = hxc_l_tmp_class_field_load_result_n9.data == NULL || hxc_l_stateId.data == NULL ? hxc_l_tmp_class_field_load_result_n9.data == hxc_l_stateId.data : hxc_l_tmp_class_field_load_result_n9.byte_length == hxc_l_stateId.byte_length && (hxc_l_tmp_class_field_load_result_n9.byte_length == 0 || memcmp(hxc_l_tmp_class_field_load_result_n9.data, hxc_l_stateId.data, hxc_l_tmp_class_field_load_result_n9.byte_length) == 0);
    if (hxc_l_tmp_string_equality_result_n5)
    {
      struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectState *hxc_l_tmp_load_result_n12 = hxc_l_state;
      hxc_l_gc_roots[7] = (const void *)hxc_l_tmp_load_result_n12;
      if (hxc_l_tmp_load_result_n12 == NULL)
      {
        abort();
      }
      struct hxc_caxecraft_content_RuntimePresentation *hxc_l_tmp_class_field_load_result_n13 = (*hxc_l_tmp_load_result_n12).hxc_presentation;
      hxc_l_gc_roots[8] = (const void *)hxc_l_tmp_class_field_load_result_n13;
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return hxc_l_tmp_class_field_load_result_n13;
    }
  }
  hxc_l_gc_roots[6] = (const void *)NULL;
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return NULL;
}

bool hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectDefinition_visibleFor(struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectDefinition *hxc_l_self, hxc_string hxc_l_stateId)
{
  const void *volatile hxc_l_gc_roots[7] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_self;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 7, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_g = 0;
  if (hxc_l_self == NULL)
  {
    abort();
  }
  struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n0 = (*hxc_l_self).hxc_states;
  hxc_l_gc_roots[1] = (const void *)hxc_l_tmp_class_field_load_result_n0;
  struct hxc_array_ref *hxc_l_g1 = hxc_l_tmp_class_field_load_result_n0;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n1 = hxc_l_g;
    hxc_l_gc_roots[2] = (const void *)hxc_l_g1;
    int32_t hxc_l_tmp_array_length_result_n3;
    if (hxc_array_ref_length(hxc_l_g1, &hxc_l_tmp_array_length_result_n3) != HXC_STATUS_OK)
    {
      abort();
    }
    if (!(hxc_l_tmp_load_result_n1 < hxc_l_tmp_array_length_result_n3))
    {
      break;
    }
    struct hxc_array_ref *hxc_l_tmp_load_result_n4 = hxc_l_g1;
    hxc_l_gc_roots[3] = (const void *)hxc_l_tmp_load_result_n4;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectState *hxc_l_tmp_array_get_result_n6;
    if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n4, (size_t)hxc_l_g, &hxc_l_tmp_array_get_result_n6) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[4] = (const void *)hxc_l_tmp_array_get_result_n6;
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectState *hxc_l_state = hxc_l_tmp_array_get_result_n6;
    hxc_l_g = hxc_i32_add_wrapping(hxc_l_g, 1);
    struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectState *hxc_l_tmp_load_result_n8 = hxc_l_state;
    hxc_l_gc_roots[5] = (const void *)hxc_l_tmp_load_result_n8;
    if (hxc_l_tmp_load_result_n8 == NULL)
    {
      abort();
    }
    hxc_string hxc_l_tmp_class_field_load_result_n9 = (*hxc_l_tmp_load_result_n8).hxc_base.hxc_id;
    bool hxc_l_tmp_string_equality_result_n5 = hxc_l_tmp_class_field_load_result_n9.data == NULL || hxc_l_stateId.data == NULL ? hxc_l_tmp_class_field_load_result_n9.data == hxc_l_stateId.data : hxc_l_tmp_class_field_load_result_n9.byte_length == hxc_l_stateId.byte_length && (hxc_l_tmp_class_field_load_result_n9.byte_length == 0 || memcmp(hxc_l_tmp_class_field_load_result_n9.data, hxc_l_stateId.data, hxc_l_tmp_class_field_load_result_n9.byte_length) == 0);
    if (hxc_l_tmp_string_equality_result_n5)
    {
      struct hxc_caxecraft_content_RuntimeContentPack_RuntimeStatefulObjectState *hxc_l_tmp_load_result_n12 = hxc_l_state;
      hxc_l_gc_roots[6] = (const void *)hxc_l_tmp_load_result_n12;
      if (hxc_l_tmp_load_result_n12 == NULL)
      {
        abort();
      }
      bool hxc_l_tmp_class_field_load_result_n13 = (*hxc_l_tmp_load_result_n12).hxc_visible;
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return hxc_l_tmp_class_field_load_result_n13;
    }
  }
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return false;
}
