#include "hxc/program.h"

void hxc_compiler_constructor_caxecraft_app_CaxecraftApp(struct hxc_caxecraft_app_CaxecraftApp *hxc_l_self)
{
  struct hxc_caxecraft_app_WaterRenderer *hxc_l_tmp_owned_class_field_address_n0 = &(*hxc_l_self).hxc_portalWaterRenderer;
  hxc_compiler_constructor_caxecraft_app_WaterRenderer(hxc_l_tmp_owned_class_field_address_n0);
  struct hxc_caxecraft_app_BillboardBatch *hxc_l_tmp_owned_class_field_address_n1 = &(*hxc_l_self).hxc_underwaterSprites;
  hxc_compiler_constructor_caxecraft_app_BillboardBatch(hxc_l_tmp_owned_class_field_address_n1);
  struct hxc_caxecraft_app_WaterRenderer *hxc_l_tmp_owned_class_field_address_n2 = &(*hxc_l_self).hxc_waterRenderer;
  hxc_compiler_constructor_caxecraft_app_WaterRenderer(hxc_l_tmp_owned_class_field_address_n2);
  struct hxc_caxecraft_app_DistantHorizonRenderer *hxc_l_tmp_owned_class_field_address_n3 = &(*hxc_l_self).hxc_distantHorizonRenderer;
  hxc_compiler_constructor_caxecraft_app_DistantHorizonRenderer(hxc_l_tmp_owned_class_field_address_n3);
  struct hxc_caxecraft_app_TerrainRenderer *hxc_l_tmp_owned_class_field_address_n4 = &(*hxc_l_self).hxc_portalTerrainRenderer;
  hxc_compiler_constructor_caxecraft_app_TerrainRenderer(hxc_l_tmp_owned_class_field_address_n4);
  struct hxc_caxecraft_app_TerrainRenderer *hxc_l_tmp_owned_class_field_address_n5 = &(*hxc_l_self).hxc_terrainRenderer;
  hxc_compiler_constructor_caxecraft_app_TerrainRenderer(hxc_l_tmp_owned_class_field_address_n5);
  struct hxc_caxecraft_input_NavigationRepeater *hxc_l_tmp_owned_class_field_address_n6 = &(*hxc_l_self).hxc_editorNavigation;
  hxc_compiler_constructor_caxecraft_input_NavigationRepeater(hxc_l_tmp_owned_class_field_address_n6);
  return;
}

hxc_string hxc_caxecraft_app_CaxecraftApp_campaignLevelLoadFailure(struct hxc_caxecraft_content_CampaignLevelLoadError hxc_l_error)
{
  hxc_string hxc_l_path_h58ce759b9caf = { 0 };
  hxc_string hxc_l_tmp_string_concat_right_owner_n10 = { 0 };
  hxc_string hxc_l_tmp_string_concat_left_owner_n11 = { 0 };
  hxc_string hxc_l_path_h91a2fe8434cc = { 0 };
  hxc_string hxc_l_path_h1f0969577fa7 = { 0 };
  hxc_string hxc_l_path_hd8c174ddef11 = { 0 };
  int32_t hxc_l_expected = { 0 };
  int32_t hxc_l_actual = { 0 };
  hxc_string hxc_l_tmp_string_concat_left_owner_n5 = { 0 };
  hxc_string hxc_l_tmp_string_concat_left_owner_n6 = { 0 };
  hxc_string hxc_l_tmp_string_concat_right_owner_n7 = { 0 };
  hxc_string hxc_l_tmp_string_concat_left_owner_n8 = { 0 };
  hxc_string hxc_l_tmp_string_concat_left_owner_n9 = { 0 };
  switch (hxc_l_error.hxc_tag) {
    case hxc_caxecraft_content_CampaignLevelLoadError_CampaignLevelSourceRejected:
      {
        break;
      }
    case hxc_caxecraft_content_CampaignLevelLoadError_CampaignLevelLengthMismatch:
      {
        if (hxc_l_error.hxc_tag != hxc_caxecraft_content_CampaignLevelLoadError_CampaignLevelLengthMismatch)
        {
          abort();
        }
        hxc_string hxc_l_tmp_enum_payload_project_n3 = hxc_l_error.hxc_payload.hxc_CampaignLevelLengthMismatch.hxc_logicalPath;
        hxc_l_path_hd8c174ddef11 = hxc_l_tmp_enum_payload_project_n3;
        if (hxc_string_retain(hxc_l_path_hd8c174ddef11) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_l_error.hxc_tag != hxc_caxecraft_content_CampaignLevelLoadError_CampaignLevelLengthMismatch)
        {
          abort();
        }
        int32_t hxc_l_tmp_enum_payload_project_n4 = hxc_l_error.hxc_payload.hxc_CampaignLevelLengthMismatch.hxc_expected;
        hxc_l_expected = hxc_l_tmp_enum_payload_project_n4;
        if (hxc_l_error.hxc_tag != hxc_caxecraft_content_CampaignLevelLoadError_CampaignLevelLengthMismatch)
        {
          abort();
        }
        int32_t hxc_l_tmp_enum_payload_project_n5 = hxc_l_error.hxc_payload.hxc_CampaignLevelLengthMismatch.hxc_actual;
        hxc_l_actual = hxc_l_tmp_enum_payload_project_n5;
        hxc_string hxc_l_tmp_string_concat_result_n7 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
        if (hxc_string_concat_ref((hxc_string){ (const uint8_t *)"length changed for ", 19, true, NULL }, hxc_l_path_hd8c174ddef11, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n7) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_tmp_string_concat_left_owner_n5 = hxc_l_tmp_string_concat_result_n7;
        hxc_string hxc_l_tmp_string_concat_result_n9 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
        if (hxc_string_concat_ref(hxc_l_tmp_string_concat_left_owner_n5, (hxc_string){ (const uint8_t *)" (expected ", 11, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n9) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_tmp_string_concat_left_owner_n6 = hxc_l_tmp_string_concat_result_n9;
        hxc_string hxc_l_tmp_string_concat_left_borrow_result_n10 = hxc_l_tmp_string_concat_left_owner_n6;
        hxc_string hxc_l_tmp_std_string_int_result_n12 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
        if (hxc_string_from_int32(hxc_l_expected, hxc_default_allocator(), &hxc_l_tmp_std_string_int_result_n12) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_tmp_string_concat_right_owner_n7 = hxc_l_tmp_std_string_int_result_n12;
        hxc_string hxc_l_tmp_string_concat_result_n14 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
        if (hxc_string_concat_ref(hxc_l_tmp_string_concat_left_borrow_result_n10, hxc_l_tmp_string_concat_right_owner_n7, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n14) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_tmp_string_concat_left_owner_n8 = hxc_l_tmp_string_concat_result_n14;
        hxc_string hxc_l_tmp_string_concat_result_n16 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
        if (hxc_string_concat_ref(hxc_l_tmp_string_concat_left_owner_n8, (hxc_string){ (const uint8_t *)", found ", 8, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n16) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_tmp_string_concat_left_owner_n9 = hxc_l_tmp_string_concat_result_n16;
        hxc_string hxc_l_tmp_string_concat_left_borrow_result_n17 = hxc_l_tmp_string_concat_left_owner_n9;
        hxc_string hxc_l_tmp_std_string_int_result_n19 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
        if (hxc_string_from_int32(hxc_l_actual, hxc_default_allocator(), &hxc_l_tmp_std_string_int_result_n19) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_tmp_string_concat_right_owner_n10 = hxc_l_tmp_std_string_int_result_n19;
        hxc_string hxc_l_tmp_string_concat_result_n21 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
        if (hxc_string_concat_ref(hxc_l_tmp_string_concat_left_borrow_result_n17, hxc_l_tmp_string_concat_right_owner_n10, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n21) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_tmp_string_concat_left_owner_n11 = hxc_l_tmp_string_concat_result_n21;
        hxc_string hxc_l_tmp_string_concat_result_n23 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
        if (hxc_string_concat_ref(hxc_l_tmp_string_concat_left_owner_n11, (hxc_string){ (const uint8_t *)")", 1, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n23) != HXC_STATUS_OK)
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
        if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n9) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n8) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n7) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n6) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n5) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_path_hd8c174ddef11) != HXC_STATUS_OK)
        {
          abort();
        }
        return hxc_l_tmp_string_concat_result_n23;
      }
    case hxc_caxecraft_content_CampaignLevelLoadError_CampaignLevelHashMismatch:
      {
        if (hxc_l_error.hxc_tag != hxc_caxecraft_content_CampaignLevelLoadError_CampaignLevelHashMismatch)
        {
          abort();
        }
        hxc_string hxc_l_tmp_enum_payload_project_n24 = hxc_l_error.hxc_payload.hxc_CampaignLevelHashMismatch.hxc_logicalPath;
        hxc_l_path_h91a2fe8434cc = hxc_l_tmp_enum_payload_project_n24;
        if (hxc_string_retain(hxc_l_path_h91a2fe8434cc) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_string hxc_l_tmp_string_concat_result_n26 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
        if (hxc_string_concat_ref((hxc_string){ (const uint8_t *)"SHA-256 receipt changed for ", 28, true, NULL }, hxc_l_path_h91a2fe8434cc, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n26) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_path_h91a2fe8434cc) != HXC_STATUS_OK)
        {
          abort();
        }
        return hxc_l_tmp_string_concat_result_n26;
      }
    case hxc_caxecraft_content_CampaignLevelLoadError_CampaignLevelRuntimeRejected:
      {
        if (hxc_l_error.hxc_tag != hxc_caxecraft_content_CampaignLevelLoadError_CampaignLevelRuntimeRejected)
        {
          abort();
        }
        hxc_string hxc_l_tmp_enum_payload_project_n27 = hxc_l_error.hxc_payload.hxc_CampaignLevelRuntimeRejected.hxc_logicalPath;
        hxc_l_path_h1f0969577fa7 = hxc_l_tmp_enum_payload_project_n27;
        if (hxc_string_retain(hxc_l_path_h1f0969577fa7) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_string hxc_l_tmp_string_concat_result_n29 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
        if (hxc_string_concat_ref((hxc_string){ (const uint8_t *)"runtime validation failed for ", 30, true, NULL }, hxc_l_path_h1f0969577fa7, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n29) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_path_h1f0969577fa7) != HXC_STATUS_OK)
        {
          abort();
        }
        return hxc_l_tmp_string_concat_result_n29;
      }
    default:
      {
        abort();
      }
  }
  if (hxc_l_error.hxc_tag != hxc_caxecraft_content_CampaignLevelLoadError_CampaignLevelSourceRejected)
  {
    abort();
  }
  hxc_string hxc_l_tmp_enum_payload_project_n0 = hxc_l_error.hxc_payload.hxc_CampaignLevelSourceRejected.hxc_logicalPath;
  hxc_l_path_h58ce759b9caf = hxc_l_tmp_enum_payload_project_n0;
  if (hxc_string_retain(hxc_l_path_h58ce759b9caf) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_string_concat_result_n2 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
  if (hxc_string_concat_ref((hxc_string){ (const uint8_t *)"source read failed for ", 23, true, NULL }, hxc_l_path_h58ce759b9caf, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n2) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_string_release(&hxc_l_path_h58ce759b9caf) != HXC_STATUS_OK)
  {
    abort();
  }
  return hxc_l_tmp_string_concat_result_n2;
}

struct hxc_array_ref *hxc_caxecraft_app_CaxecraftApp_dialogueActorSnapshots(struct hxc_caxecraft_domain_GameSession *hxc_l_session, struct hxc_caxecraft_app_PlayableLevelView *hxc_l_level)
{
  struct hxc_caxecraft_app_PlayableDialogueActor hxc_l_tmp_array_element_owner_n6 = { 0 };
  struct hxc_array_ref *hxc_l_tmp_array_create_result_n0 = NULL;
  if (hxc_array_ref_create_trivial(hxc_default_allocator(), sizeof(struct hxc_caxecraft_domain_Character), _Alignof(struct hxc_caxecraft_domain_Character), &hxc_l_tmp_array_create_result_n0) != HXC_STATUS_OK)
  {
    abort();
  }
  struct hxc_array_ref *hxc_l_actors = hxc_l_tmp_array_create_result_n0;
  int32_t hxc_l_g = 0;
  if (hxc_l_level == NULL)
  {
    abort();
  }
  struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n1 = (*hxc_l_level).hxc_dialogueActors;
  int32_t hxc_l_tmp_array_length_result_n2;
  if (hxc_array_ref_length(hxc_l_tmp_class_field_load_result_n1, &hxc_l_tmp_array_length_result_n2) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_g1 = hxc_l_tmp_array_length_result_n2;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n3 = hxc_l_g;
    if (!(hxc_l_tmp_load_result_n3 < hxc_l_g1))
    {
      break;
    }
    int32_t hxc_l_tmp_increment_load_result_n5 = hxc_l_g;
    hxc_l_g = hxc_i32_add_wrapping(hxc_l_tmp_increment_load_result_n5, 1);
    int32_t hxc_l_index = hxc_l_tmp_increment_load_result_n5;
    struct hxc_array_ref *hxc_l_tmp_load_result_n6 = hxc_l_actors;
    if (hxc_l_session == NULL)
    {
      abort();
    }
    struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n7 = (*hxc_l_level).hxc_dialogueActors;
    struct hxc_caxecraft_app_PlayableDialogueActor hxc_l_tmp_array_get_result_n9;
    if (hxc_array_ref_get_copy(hxc_l_tmp_class_field_load_result_n7, (size_t)hxc_l_index, &hxc_l_tmp_array_get_result_n9) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_array_element_owner_n6 = hxc_l_tmp_array_get_result_n9;
    struct hxc_caxecraft_domain_Character hxc_l_tmp_instance_call_result_n12 = hxc_caxecraft_domain_GameSession_readCharacter(hxc_l_session, hxc_l_tmp_array_element_owner_n6.hxc_entityId);
    int32_t hxc_l_tmp_array_push_result_n13;
    if (hxc_array_ref_push_copy(hxc_l_tmp_load_result_n6, &hxc_l_tmp_instance_call_result_n12, &hxc_l_tmp_array_push_result_n13) != HXC_STATUS_OK)
    {
      abort();
    }
    (void)hxc_l_tmp_array_push_result_n13;
    hxc_array_b0c1cde1_element_destroy(NULL, &hxc_l_tmp_array_element_owner_n6);
  }
  return hxc_l_actors;
}

bool hxc_caxecraft_app_CaxecraftApp_dialogueActorsAreValid(struct hxc_caxecraft_domain_GameSession *hxc_l_session, struct hxc_caxecraft_app_PlayableLevelView *hxc_l_level, struct hxc_array_ref *hxc_l_states)
{
  struct hxc_caxecraft_app_PlayableDialogueActor hxc_l_tmp_array_element_owner_n7 = { 0 };
  int32_t hxc_l_g = 0;
  if (hxc_l_level == NULL)
  {
    abort();
  }
  struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n0 = (*hxc_l_level).hxc_dialogueActors;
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
    struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n5 = (*hxc_l_level).hxc_dialogueActors;
    struct hxc_caxecraft_app_PlayableDialogueActor hxc_l_tmp_array_get_result_n7;
    if (hxc_array_ref_get_copy(hxc_l_tmp_class_field_load_result_n5, (size_t)hxc_l_index, &hxc_l_tmp_array_get_result_n7) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_array_element_owner_n7 = hxc_l_tmp_array_get_result_n7;
    int32_t hxc_l_id = hxc_l_tmp_array_element_owner_n7.hxc_entityId;
    if (hxc_l_session == NULL)
    {
      abort();
    }
    struct hxc_caxecraft_domain_Character hxc_l_tmp_instance_call_result_n11 = hxc_caxecraft_domain_GameSession_readCharacter(hxc_l_session, hxc_l_id);
    bool hxc_l_tmp_short_circuit_result_n8 = hxc_l_tmp_instance_call_result_n11.hxc_id <= 0;
    if (!(hxc_l_tmp_instance_call_result_n11.hxc_id <= 0))
    {
      struct hxc_caxecraft_app_CaxecraftApp_ActorPhaseObservation hxc_l_tmp_call_result_n15 = hxc_caxecraft_app_CaxecraftApp_observeActorPhase(hxc_l_states, hxc_l_id, hxc_caxecraft_domain_ActorControllerPhase_Stationary);
      hxc_l_tmp_short_circuit_result_n8 = !hxc_l_tmp_call_result_n15.hxc_valid;
    }
    if (hxc_l_tmp_short_circuit_result_n8)
    {
      hxc_array_b0c1cde1_element_destroy(NULL, &hxc_l_tmp_array_element_owner_n7);
      return false;
    }
    hxc_array_b0c1cde1_element_destroy(NULL, &hxc_l_tmp_array_element_owner_n7);
  }
  return true;
}

void hxc_caxecraft_app_CaxecraftApp_drawActionNotice(struct hxc_caxecraft_app_UiText *hxc_l_ui, struct hxc_caxecraft_app_HudView hxc_l_view, struct hxc_caxecraft_app_HudLayout hxc_l_layout, struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_uiCatalog, int32_t hxc_l_locale, struct Color hxc_l_color)
{
  const void *volatile hxc_l_gc_roots[16] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_ui;
  hxc_l_gc_roots[1] = (const void *)hxc_l_view.hxc_presentation;
  hxc_l_gc_roots[2] = (const void *)hxc_l_uiCatalog;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 16, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n10 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_0_owner_n12 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n13 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_0_owner_n14 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n15 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_0_owner_n16 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n17 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n21 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_0_owner_n22 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n23 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_0_owner_n24 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n25 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_0_owner_n29 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n30 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_0_owner_n31 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n32 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_0_owner_n33 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n34 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_0_owner_n36 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n37 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_0_owner_n38 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n39 = { 0 };
  hxc_string hxc_l_tmp_string_concat_left_owner_n40 = { 0 };
  hxc_string hxc_l_tmp_static_call_argument_1_owner_n41 = { 0 };
  hxc_string hxc_l_value = (hxc_string){ (const uint8_t *)"", 0, true, NULL };
  if (hxc_string_retain(hxc_l_value) != HXC_STATUS_OK)
  {
    abort();
  }
  struct Color hxc_l_noticeColor = hxc_l_color;
  struct hxc_caxecraft_app_HudFeedbackView hxc_l_feedback = hxc_l_view.hxc_feedback;
  if (hxc_record_4da41fbe_retain(&hxc_l_feedback) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_answerSign = hxc_l_feedback.hxc_answerSign;
  if (hxc_string_retain(hxc_l_answerSign) != HXC_STATUS_OK)
  {
    abort();
  }
  if (!hxc_l_view.hxc_pointerCaptured)
  {
    if (hxc_l_uiCatalog == NULL)
    {
      abort();
    }
    hxc_string hxc_l_tmp_call_result_n4 = hxc_caxecraft_input_ControlPrompts_capturePromptMessage(hxc_l_view.hxc_promptDevice);
    hxc_l_tmp_instance_call_argument_1_owner_n10 = hxc_l_tmp_call_result_n4;
    hxc_string hxc_l_tmp_instance_call_result_n6 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_locale, hxc_l_tmp_instance_call_argument_1_owner_n10);
    if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_value = hxc_l_tmp_instance_call_result_n6;
    if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n10) != HXC_STATUS_OK)
    {
      abort();
    }
  }
  else
  {
    bool hxc_l_tmp_string_null_equality_result_n11 = hxc_l_answerSign.data != NULL;
    if (hxc_l_tmp_string_null_equality_result_n11)
    {
      if (hxc_l_uiCatalog == NULL)
      {
        abort();
      }
      hxc_string hxc_l_tmp_instance_call_result_n10 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_locale, hxc_l_answerSign);
      if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_l_value = hxc_l_tmp_instance_call_result_n10;
    }
    else
    {
      if (hxc_l_feedback.hxc_inventoryFullReason == 1)
      {
        struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_record_field_project_n12 = hxc_l_view.hxc_presentation;
        hxc_l_gc_roots[3] = (const void *)hxc_l_tmp_record_field_project_n12;
        if (hxc_l_tmp_record_field_project_n12 == NULL)
        {
          abort();
        }
        hxc_string hxc_l_tmp_call_result_n13 = hxc_caxecraft_app_GameplayMessage_gameplayMessageId(3);
        hxc_l_tmp_instance_call_argument_0_owner_n12 = hxc_l_tmp_call_result_n13;
        hxc_string hxc_l_tmp_instance_call_argument_0_borrow_result_n14 = hxc_l_tmp_instance_call_argument_0_owner_n12;
        hxc_string hxc_l_tmp_call_result_n15 = hxc_caxecraft_localization_UiTypes_scenarioLocale(hxc_l_locale);
        hxc_l_tmp_instance_call_argument_1_owner_n13 = hxc_l_tmp_call_result_n15;
        hxc_string hxc_l_tmp_instance_call_result_n17 = hxc_caxecraft_content_RuntimeLevelPresentation_message(hxc_l_tmp_record_field_project_n12, hxc_l_tmp_instance_call_argument_0_borrow_result_n14, hxc_l_tmp_instance_call_argument_1_owner_n13);
        if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_value = hxc_l_tmp_instance_call_result_n17;
        hxc_l_noticeColor = (struct Color){ .r = 238, .g = 113, .b = 78, .a = 255 };
        if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n13) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_tmp_instance_call_argument_0_owner_n12) != HXC_STATUS_OK)
        {
          abort();
        }
      }
      else
      {
        if (hxc_l_feedback.hxc_inventoryFullReason == 2)
        {
          struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_record_field_project_n20 = hxc_l_view.hxc_presentation;
          hxc_l_gc_roots[4] = (const void *)hxc_l_tmp_record_field_project_n20;
          if (hxc_l_tmp_record_field_project_n20 == NULL)
          {
            abort();
          }
          hxc_string hxc_l_tmp_call_result_n21 = hxc_caxecraft_app_GameplayMessage_gameplayMessageId(4);
          hxc_l_tmp_instance_call_argument_0_owner_n14 = hxc_l_tmp_call_result_n21;
          hxc_string hxc_l_tmp_instance_call_argument_0_borrow_result_n22 = hxc_l_tmp_instance_call_argument_0_owner_n14;
          hxc_string hxc_l_tmp_call_result_n23 = hxc_caxecraft_localization_UiTypes_scenarioLocale(hxc_l_locale);
          hxc_l_tmp_instance_call_argument_1_owner_n15 = hxc_l_tmp_call_result_n23;
          hxc_string hxc_l_tmp_instance_call_result_n25 = hxc_caxecraft_content_RuntimeLevelPresentation_message(hxc_l_tmp_record_field_project_n20, hxc_l_tmp_instance_call_argument_0_borrow_result_n22, hxc_l_tmp_instance_call_argument_1_owner_n15);
          if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_l_value = hxc_l_tmp_instance_call_result_n25;
          hxc_l_noticeColor = (struct Color){ .r = 238, .g = 113, .b = 78, .a = 255 };
          if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n15) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_instance_call_argument_0_owner_n14) != HXC_STATUS_OK)
          {
            abort();
          }
        }
        else
        {
          if (hxc_l_feedback.hxc_inventoryFullReason == 3)
          {
            struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_record_field_project_n28 = hxc_l_view.hxc_presentation;
            hxc_l_gc_roots[5] = (const void *)hxc_l_tmp_record_field_project_n28;
            if (hxc_l_tmp_record_field_project_n28 == NULL)
            {
              abort();
            }
            hxc_string hxc_l_tmp_call_result_n29 = hxc_caxecraft_app_GameplayMessage_gameplayMessageId(17);
            hxc_l_tmp_instance_call_argument_0_owner_n16 = hxc_l_tmp_call_result_n29;
            hxc_string hxc_l_tmp_instance_call_argument_0_borrow_result_n30 = hxc_l_tmp_instance_call_argument_0_owner_n16;
            hxc_string hxc_l_tmp_call_result_n31 = hxc_caxecraft_localization_UiTypes_scenarioLocale(hxc_l_locale);
            hxc_l_tmp_instance_call_argument_1_owner_n17 = hxc_l_tmp_call_result_n31;
            hxc_string hxc_l_tmp_instance_call_result_n33 = hxc_caxecraft_content_RuntimeLevelPresentation_message(hxc_l_tmp_record_field_project_n28, hxc_l_tmp_instance_call_argument_0_borrow_result_n30, hxc_l_tmp_instance_call_argument_1_owner_n17);
            if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_value = hxc_l_tmp_instance_call_result_n33;
            hxc_l_noticeColor = (struct Color){ .r = 238, .g = 113, .b = 78, .a = 255 };
            if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n17) != HXC_STATUS_OK)
            {
              abort();
            }
            if (hxc_string_release(&hxc_l_tmp_instance_call_argument_0_owner_n16) != HXC_STATUS_OK)
            {
              abort();
            }
          }
          else
          {
            if (hxc_l_feedback.hxc_placementBlocked)
            {
              if (hxc_l_uiCatalog == NULL)
              {
                abort();
              }
              struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_instance_call_receiver_n18 = hxc_l_uiCatalog;
              int32_t hxc_l_tmp_instance_call_argument_0_n19 = hxc_l_locale;
              bool hxc_l_tmp_record_field_load_result_n36 = hxc_l_feedback.hxc_placementAboveLevel;
              hxc_string hxc_l_tmp_conditional_managed_result_n20 = { 0 };
              if (hxc_l_tmp_record_field_load_result_n36)
              {
                hxc_l_tmp_conditional_managed_result_n20 = (hxc_string){ (const uint8_t *)"build_lower", 11, true, NULL };
                if (hxc_string_retain(hxc_l_tmp_conditional_managed_result_n20) != HXC_STATUS_OK)
                {
                  abort();
                }
              }
              else
              {
                hxc_l_tmp_conditional_managed_result_n20 = (hxc_string){ (const uint8_t *)"place_blocked", 13, true, NULL };
                if (hxc_string_retain(hxc_l_tmp_conditional_managed_result_n20) != HXC_STATUS_OK)
                {
                  abort();
                }
              }
              hxc_string hxc_l_tmp_conditional_managed_move_result_n37 = hxc_l_tmp_conditional_managed_result_n20;
              hxc_l_tmp_instance_call_argument_1_owner_n21 = hxc_l_tmp_conditional_managed_move_result_n37;
              hxc_string hxc_l_tmp_instance_call_argument_1_borrow_result_n38 = hxc_l_tmp_instance_call_argument_1_owner_n21;
              struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_instance_call_receiver_load_result_n39 = hxc_l_tmp_instance_call_receiver_n18;
              hxc_l_gc_roots[6] = (const void *)hxc_l_tmp_instance_call_receiver_load_result_n39;
              int32_t hxc_l_tmp_instance_call_argument_0_load_result_n40 = hxc_l_tmp_instance_call_argument_0_n19;
              if (hxc_l_tmp_instance_call_receiver_load_result_n39 == NULL)
              {
                abort();
              }
              hxc_string hxc_l_tmp_instance_call_result_n41 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_tmp_instance_call_receiver_load_result_n39, hxc_l_tmp_instance_call_argument_0_load_result_n40, hxc_l_tmp_instance_call_argument_1_borrow_result_n38);
              if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_l_value = hxc_l_tmp_instance_call_result_n41;
              if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n21) != HXC_STATUS_OK)
              {
                abort();
              }
            }
            else
            {
              if (hxc_l_feedback.hxc_enemyDefeated)
              {
                struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_record_field_project_n43 = hxc_l_view.hxc_presentation;
                hxc_l_gc_roots[7] = (const void *)hxc_l_tmp_record_field_project_n43;
                if (hxc_l_tmp_record_field_project_n43 == NULL)
                {
                  abort();
                }
                hxc_string hxc_l_tmp_call_result_n44 = hxc_caxecraft_app_GameplayMessage_gameplayMessageId(8);
                hxc_l_tmp_instance_call_argument_0_owner_n22 = hxc_l_tmp_call_result_n44;
                hxc_string hxc_l_tmp_instance_call_argument_0_borrow_result_n45 = hxc_l_tmp_instance_call_argument_0_owner_n22;
                hxc_string hxc_l_tmp_call_result_n46 = hxc_caxecraft_localization_UiTypes_scenarioLocale(hxc_l_locale);
                hxc_l_tmp_instance_call_argument_1_owner_n23 = hxc_l_tmp_call_result_n46;
                hxc_string hxc_l_tmp_instance_call_result_n48 = hxc_caxecraft_content_RuntimeLevelPresentation_message(hxc_l_tmp_record_field_project_n43, hxc_l_tmp_instance_call_argument_0_borrow_result_n45, hxc_l_tmp_instance_call_argument_1_owner_n23);
                if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_l_value = hxc_l_tmp_instance_call_result_n48;
                if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n23) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_string_release(&hxc_l_tmp_instance_call_argument_0_owner_n22) != HXC_STATUS_OK)
                {
                  abort();
                }
              }
              else
              {
                if (hxc_l_feedback.hxc_strikeHit)
                {
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_record_field_project_n50 = hxc_l_view.hxc_presentation;
                  hxc_l_gc_roots[8] = (const void *)hxc_l_tmp_record_field_project_n50;
                  if (hxc_l_tmp_record_field_project_n50 == NULL)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_call_result_n51 = hxc_caxecraft_app_GameplayMessage_gameplayMessageId(5);
                  hxc_l_tmp_instance_call_argument_0_owner_n24 = hxc_l_tmp_call_result_n51;
                  hxc_string hxc_l_tmp_instance_call_argument_0_borrow_result_n52 = hxc_l_tmp_instance_call_argument_0_owner_n24;
                  hxc_string hxc_l_tmp_call_result_n53 = hxc_caxecraft_localization_UiTypes_scenarioLocale(hxc_l_locale);
                  hxc_l_tmp_instance_call_argument_1_owner_n25 = hxc_l_tmp_call_result_n53;
                  hxc_string hxc_l_tmp_instance_call_result_n55 = hxc_caxecraft_content_RuntimeLevelPresentation_message(hxc_l_tmp_record_field_project_n50, hxc_l_tmp_instance_call_argument_0_borrow_result_n52, hxc_l_tmp_instance_call_argument_1_owner_n25);
                  if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_l_value = hxc_l_tmp_instance_call_result_n55;
                  if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n25) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  if (hxc_string_release(&hxc_l_tmp_instance_call_argument_0_owner_n24) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                }
                else
                {
                  if (hxc_l_feedback.hxc_pickedUp)
                  {
                    int32_t hxc_l_tmp_record_field_load_result_n57 = hxc_l_feedback.hxc_pickupAmount;
                    hxc_string hxc_l_tmp_conditional_managed_result_n26 = { 0 };
                    if (hxc_l_tmp_record_field_load_result_n57 == 0)
                    {
                      if (hxc_l_uiCatalog == NULL)
                      {
                        abort();
                      }
                      hxc_string hxc_l_tmp_instance_call_result_n58 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_locale, (hxc_string){ (const uint8_t *)"item_taken", 10, true, NULL });
                      hxc_l_tmp_conditional_managed_result_n26 = hxc_l_tmp_instance_call_result_n58;
                    }
                    else
                    {
                      struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_record_field_project_n59 = hxc_l_view.hxc_presentation;
                      hxc_l_gc_roots[9] = (const void *)hxc_l_tmp_record_field_project_n59;
                      if (hxc_l_tmp_record_field_project_n59 == NULL)
                      {
                        abort();
                      }
                      struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_instance_call_receiver_n27 = hxc_l_tmp_record_field_project_n59;
                      int32_t hxc_l_tmp_record_field_load_result_n60 = hxc_l_feedback.hxc_pickupAmount;
                      int32_t hxc_l_tmp_conditional_result_n28 = 0;
                      if (hxc_l_tmp_record_field_load_result_n60 == 1)
                      {
                        hxc_l_tmp_conditional_result_n28 = 0;
                      }
                      else
                      {
                        hxc_l_tmp_conditional_result_n28 = 1;
                      }
                      hxc_string hxc_l_tmp_call_result_n62 = hxc_caxecraft_app_GameplayMessage_gameplayMessageId(hxc_l_tmp_conditional_result_n28);
                      hxc_l_tmp_instance_call_argument_0_owner_n29 = hxc_l_tmp_call_result_n62;
                      hxc_string hxc_l_tmp_instance_call_argument_0_borrow_result_n63 = hxc_l_tmp_instance_call_argument_0_owner_n29;
                      hxc_string hxc_l_tmp_call_result_n64 = hxc_caxecraft_localization_UiTypes_scenarioLocale(hxc_l_locale);
                      hxc_l_tmp_instance_call_argument_1_owner_n30 = hxc_l_tmp_call_result_n64;
                      hxc_string hxc_l_tmp_instance_call_argument_1_borrow_result_n65 = hxc_l_tmp_instance_call_argument_1_owner_n30;
                      struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_instance_call_receiver_load_result_n66 = hxc_l_tmp_instance_call_receiver_n27;
                      hxc_l_gc_roots[10] = (const void *)hxc_l_tmp_instance_call_receiver_load_result_n66;
                      if (hxc_l_tmp_instance_call_receiver_load_result_n66 == NULL)
                      {
                        abort();
                      }
                      hxc_string hxc_l_tmp_instance_call_result_n67 = hxc_caxecraft_content_RuntimeLevelPresentation_message(hxc_l_tmp_instance_call_receiver_load_result_n66, hxc_l_tmp_instance_call_argument_0_borrow_result_n63, hxc_l_tmp_instance_call_argument_1_borrow_result_n65);
                      hxc_l_tmp_conditional_managed_result_n26 = hxc_l_tmp_instance_call_result_n67;
                      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n30) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      if (hxc_string_release(&hxc_l_tmp_instance_call_argument_0_owner_n29) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                    }
                    hxc_string hxc_l_tmp_conditional_managed_move_result_n68 = hxc_l_tmp_conditional_managed_result_n26;
                    if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_l_value = hxc_l_tmp_conditional_managed_move_result_n68;
                  }
                  else
                  {
                    if (hxc_l_feedback.hxc_recoveryVisible)
                    {
                      if (hxc_l_feedback.hxc_recoveryDecision == 1)
                      {
                        struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_record_field_project_n71 = hxc_l_view.hxc_presentation;
                        hxc_l_gc_roots[11] = (const void *)hxc_l_tmp_record_field_project_n71;
                        if (hxc_l_tmp_record_field_project_n71 == NULL)
                        {
                          abort();
                        }
                        hxc_string hxc_l_tmp_call_result_n72 = hxc_caxecraft_app_GameplayMessage_gameplayMessageId(2);
                        hxc_l_tmp_instance_call_argument_0_owner_n31 = hxc_l_tmp_call_result_n72;
                        hxc_string hxc_l_tmp_instance_call_argument_0_borrow_result_n73 = hxc_l_tmp_instance_call_argument_0_owner_n31;
                        hxc_string hxc_l_tmp_call_result_n74 = hxc_caxecraft_localization_UiTypes_scenarioLocale(hxc_l_locale);
                        hxc_l_tmp_instance_call_argument_1_owner_n32 = hxc_l_tmp_call_result_n74;
                        hxc_string hxc_l_tmp_instance_call_result_n76 = hxc_caxecraft_content_RuntimeLevelPresentation_message(hxc_l_tmp_record_field_project_n71, hxc_l_tmp_instance_call_argument_0_borrow_result_n73, hxc_l_tmp_instance_call_argument_1_owner_n32);
                        if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        hxc_l_value = hxc_l_tmp_instance_call_result_n76;
                        if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n32) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        if (hxc_string_release(&hxc_l_tmp_instance_call_argument_0_owner_n31) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                      }
                      else
                      {
                        if (hxc_l_feedback.hxc_recoveryDecision == 2)
                        {
                          if (hxc_l_uiCatalog == NULL)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_instance_call_result_n78 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_locale, (hxc_string){ (const uint8_t *)"health_full", 11, true, NULL });
                          if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_l_value = hxc_l_tmp_instance_call_result_n78;
                        }
                        else
                        {
                          if (hxc_l_feedback.hxc_recoveryDecision == 3)
                          {
                            struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_record_field_project_n80 = hxc_l_view.hxc_presentation;
                            hxc_l_gc_roots[12] = (const void *)hxc_l_tmp_record_field_project_n80;
                            if (hxc_l_tmp_record_field_project_n80 == NULL)
                            {
                              abort();
                            }
                            hxc_string hxc_l_tmp_call_result_n81 = hxc_caxecraft_app_GameplayMessage_gameplayMessageId(13);
                            hxc_l_tmp_instance_call_argument_0_owner_n33 = hxc_l_tmp_call_result_n81;
                            hxc_string hxc_l_tmp_instance_call_argument_0_borrow_result_n82 = hxc_l_tmp_instance_call_argument_0_owner_n33;
                            hxc_string hxc_l_tmp_call_result_n83 = hxc_caxecraft_localization_UiTypes_scenarioLocale(hxc_l_locale);
                            hxc_l_tmp_instance_call_argument_1_owner_n34 = hxc_l_tmp_call_result_n83;
                            hxc_string hxc_l_tmp_instance_call_result_n85 = hxc_caxecraft_content_RuntimeLevelPresentation_message(hxc_l_tmp_record_field_project_n80, hxc_l_tmp_instance_call_argument_0_borrow_result_n82, hxc_l_tmp_instance_call_argument_1_owner_n34);
                            if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            hxc_l_value = hxc_l_tmp_instance_call_result_n85;
                            if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n34) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            if (hxc_string_release(&hxc_l_tmp_instance_call_argument_0_owner_n33) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                          }
                        }
                      }
                    }
                    else
                    {
                      if (hxc_l_view.hxc_character.hxc_aquaticEquipmentVisible)
                      {
                        if (hxc_l_uiCatalog == NULL)
                        {
                          abort();
                        }
                        hxc_string hxc_l_tmp_instance_call_result_n88 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_locale, (hxc_string){ (const uint8_t *)"aquatic_gear_equipped", 21, true, NULL });
                        if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        hxc_l_value = hxc_l_tmp_instance_call_result_n88;
                      }
                      else
                      {
                        if (hxc_l_view.hxc_interactionPrompt != hxc_caxecraft_app_InteractionPrompt_NoInteractionPrompt)
                        {
                          switch (hxc_l_view.hxc_interactionPrompt) {
                            case hxc_caxecraft_app_InteractionPrompt_NoInteractionPrompt:
                              {
                                hxc_string hxc_l_tmp_string_assignment_replacement_owner_n35 = (hxc_string){ (const uint8_t *)"", 0, true, NULL };
                                if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n35) != HXC_STATUS_OK)
                                {
                                  abort();
                                }
                                hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n92 = hxc_l_tmp_string_assignment_replacement_owner_n35;
                                if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
                                {
                                  abort();
                                }
                                hxc_l_value = hxc_l_tmp_string_assignment_replacement_owned_load_result_n92;
                                break;
                              }
                            case hxc_caxecraft_app_InteractionPrompt_TalkInteractionPrompt:
                              {
                                struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_record_field_project_n93 = hxc_l_view.hxc_presentation;
                                hxc_l_gc_roots[13] = (const void *)hxc_l_tmp_record_field_project_n93;
                                if (hxc_l_tmp_record_field_project_n93 == NULL)
                                {
                                  abort();
                                }
                                hxc_string hxc_l_tmp_call_result_n94 = hxc_caxecraft_app_GameplayMessage_gameplayMessageId(11);
                                hxc_l_tmp_instance_call_argument_0_owner_n36 = hxc_l_tmp_call_result_n94;
                                hxc_string hxc_l_tmp_instance_call_argument_0_borrow_result_n95 = hxc_l_tmp_instance_call_argument_0_owner_n36;
                                hxc_string hxc_l_tmp_call_result_n96 = hxc_caxecraft_localization_UiTypes_scenarioLocale(hxc_l_locale);
                                hxc_l_tmp_instance_call_argument_1_owner_n37 = hxc_l_tmp_call_result_n96;
                                hxc_string hxc_l_tmp_instance_call_result_n98 = hxc_caxecraft_content_RuntimeLevelPresentation_message(hxc_l_tmp_record_field_project_n93, hxc_l_tmp_instance_call_argument_0_borrow_result_n95, hxc_l_tmp_instance_call_argument_1_owner_n37);
                                if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
                                {
                                  abort();
                                }
                                hxc_l_value = hxc_l_tmp_instance_call_result_n98;
                                if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n37) != HXC_STATUS_OK)
                                {
                                  abort();
                                }
                                if (hxc_string_release(&hxc_l_tmp_instance_call_argument_0_owner_n36) != HXC_STATUS_OK)
                                {
                                  abort();
                                }
                                break;
                              }
                            case hxc_caxecraft_app_InteractionPrompt_UseInteractionPrompt:
                              {
                                struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_record_field_project_n99 = hxc_l_view.hxc_presentation;
                                hxc_l_gc_roots[14] = (const void *)hxc_l_tmp_record_field_project_n99;
                                if (hxc_l_tmp_record_field_project_n99 == NULL)
                                {
                                  abort();
                                }
                                hxc_string hxc_l_tmp_call_result_n100 = hxc_caxecraft_app_GameplayMessage_gameplayMessageId(12);
                                hxc_l_tmp_instance_call_argument_0_owner_n38 = hxc_l_tmp_call_result_n100;
                                hxc_string hxc_l_tmp_instance_call_argument_0_borrow_result_n101 = hxc_l_tmp_instance_call_argument_0_owner_n38;
                                hxc_string hxc_l_tmp_call_result_n102 = hxc_caxecraft_localization_UiTypes_scenarioLocale(hxc_l_locale);
                                hxc_l_tmp_instance_call_argument_1_owner_n39 = hxc_l_tmp_call_result_n102;
                                hxc_string hxc_l_tmp_instance_call_result_n104 = hxc_caxecraft_content_RuntimeLevelPresentation_message(hxc_l_tmp_record_field_project_n99, hxc_l_tmp_instance_call_argument_0_borrow_result_n101, hxc_l_tmp_instance_call_argument_1_owner_n39);
                                if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
                                {
                                  abort();
                                }
                                hxc_l_value = hxc_l_tmp_instance_call_result_n104;
                                if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n39) != HXC_STATUS_OK)
                                {
                                  abort();
                                }
                                if (hxc_string_release(&hxc_l_tmp_instance_call_argument_0_owner_n38) != HXC_STATUS_OK)
                                {
                                  abort();
                                }
                                break;
                              }
                            case hxc_caxecraft_app_InteractionPrompt_PickupInteractionPrompt:
                              {
                                if (hxc_l_uiCatalog == NULL)
                                {
                                  abort();
                                }
                                hxc_string hxc_l_tmp_instance_call_result_n105 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_locale, (hxc_string){ (const uint8_t *)"pickup_action", 13, true, NULL });
                                if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
                                {
                                  abort();
                                }
                                hxc_l_value = hxc_l_tmp_instance_call_result_n105;
                                break;
                              }
                            default:
                              {
                                abort();
                              }
                          }
                          hxc_string hxc_l_tmp_record_field_project_n106 = hxc_l_view.hxc_interactionName;
                          if (hxc_l_tmp_record_field_project_n106.data == NULL)
                          {
                            abort();
                          }
                          int32_t hxc_l_tmp_string_length_result_n107;
                          if (hxc_string_haxe_length(hxc_l_tmp_record_field_project_n106, &hxc_l_tmp_string_length_result_n107) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          if (hxc_l_tmp_string_length_result_n107 > 0)
                          {
                            hxc_string hxc_l_tmp_string_concat_result_n109 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                            if (hxc_string_concat_ref(hxc_l_value, (hxc_string){ (const uint8_t *)": ", 2, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n109) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            hxc_l_tmp_string_concat_left_owner_n40 = hxc_l_tmp_string_concat_result_n109;
                            hxc_string hxc_l_tmp_string_concat_result_n112 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                            if (hxc_string_concat_ref(hxc_l_tmp_string_concat_left_owner_n40, hxc_l_view.hxc_interactionName, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n112) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            hxc_l_value = hxc_l_tmp_string_concat_result_n112;
                            if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n40) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                          }
                          if (hxc_l_view.hxc_promptDevice == 1)
                          {
                            hxc_string hxc_l_tmp_load_result_n114 = hxc_l_value;
                            if (hxc_l_uiCatalog == NULL)
                            {
                              abort();
                            }
                            hxc_string hxc_l_tmp_instance_call_result_n115 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_locale, (hxc_string){ (const uint8_t *)"interaction_control_gamepad", 27, true, NULL });
                            hxc_l_tmp_static_call_argument_1_owner_n41 = hxc_l_tmp_instance_call_result_n115;
                            hxc_string hxc_l_tmp_call_result_n117 = hxc_caxecraft_input_ControlPrompts_gamepadInteractionPrompt(hxc_l_tmp_load_result_n114, hxc_l_tmp_static_call_argument_1_owner_n41);
                            if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            hxc_l_value = hxc_l_tmp_call_result_n117;
                            if (hxc_string_release(&hxc_l_tmp_static_call_argument_1_owner_n41) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                          }
                        }
                        else
                        {
                          hxc_string hxc_l_tmp_string_assignment_replacement_owner_n42 = hxc_l_view.hxc_companionNotice;
                          if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n42) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n119 = hxc_l_tmp_string_assignment_replacement_owner_n42;
                          if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_l_value = hxc_l_tmp_string_assignment_replacement_owned_load_result_n119;
                        }
                      }
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
  }
  hxc_string hxc_l_tmp_load_result_n120 = hxc_l_value;
  if (hxc_l_tmp_load_result_n120.data == NULL)
  {
    abort();
  }
  int32_t hxc_l_tmp_string_length_result_n121;
  if (hxc_string_haxe_length(hxc_l_tmp_load_result_n120, &hxc_l_tmp_string_length_result_n121) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_l_tmp_string_length_result_n121 > 0)
  {
    struct hxc_caxecraft_app_UiText *hxc_l_tmp_static_call_argument_0_n43 = hxc_l_ui;
    struct hxc_caxecraft_app_HudRectangle hxc_l_tmp_static_call_argument_1_n44 = hxc_l_layout.hxc_action;
    hxc_string hxc_l_tmp_static_call_argument_2_n45 = hxc_l_value;
    int32_t hxc_l_tmp_conditional_result_n46 = 0;
    if (hxc_l_layout.hxc_compact)
    {
      hxc_l_tmp_conditional_result_n46 = 13;
    }
    else
    {
      hxc_l_tmp_conditional_result_n46 = 15;
    }
    int32_t hxc_l_tmp_conditional_load_result_n125 = hxc_l_tmp_conditional_result_n46;
    struct Color hxc_l_tmp_load_result_n126 = hxc_l_noticeColor;
    struct hxc_caxecraft_app_UiText *hxc_l_tmp_static_call_argument_0_load_result_n128 = hxc_l_tmp_static_call_argument_0_n43;
    hxc_l_gc_roots[15] = (const void *)hxc_l_tmp_static_call_argument_0_load_result_n128;
    struct hxc_caxecraft_app_HudRectangle hxc_l_tmp_static_call_argument_1_load_result_n129 = hxc_l_tmp_static_call_argument_1_n44;
    hxc_caxecraft_app_CaxecraftApp_drawNoticePanel(hxc_l_tmp_static_call_argument_0_load_result_n128, hxc_l_tmp_static_call_argument_1_load_result_n129, hxc_l_tmp_static_call_argument_2_n45, hxc_l_tmp_conditional_load_result_n125, hxc_l_tmp_load_result_n126, (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 });
  }
  if (hxc_string_release(&hxc_l_answerSign) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_record_4da41fbe_destroy(&hxc_l_feedback);
  if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return;
}

void hxc_caxecraft_app_CaxecraftApp_drawActors(struct hxc_caxecraft_app_RuntimeTextureAtlasCatalog *hxc_l_runtimeTextures, struct hxc_array_ref *hxc_l_dialogueActors, struct hxc_caxecraft_app_PlayableLevelView *hxc_l_level, struct hxc_array_ref *hxc_l_enemies, struct hxc_array_ref *hxc_l_itemDrops)
{
  const void *volatile hxc_l_gc_roots[2] = { NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_runtimeTextures;
  hxc_l_gc_roots[1] = (const void *)hxc_l_level;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 2, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  struct hxc_caxecraft_app_PlayableDialogueActor hxc_l_tmp_array_element_owner_n13 = { 0 };
  struct hxc_caxecraft_app_PlayableDialogueActor hxc_l_tmp_array_element_owner_n14 = { 0 };
  struct hxc_caxecraft_app_EnemyObservation hxc_l_observed = { 0 };
  struct hxc_caxecraft_app_EnemyObservation hxc_l_tmp_array_element_owner_n23 = { 0 };
  struct hxc_caxecraft_gameplay_ItemDropState hxc_l_berryDrop = { 0 };
  struct hxc_caxecraft_gameplay_ItemDropState hxc_l_tmp_array_element_owner_n26 = { 0 };
  int32_t hxc_l_g_h2561a9e7b169 = 0;
  if (hxc_l_level == NULL)
  {
    abort();
  }
  struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n0 = (*hxc_l_level).hxc_dialogueActors;
  int32_t hxc_l_tmp_array_length_result_n1;
  if (hxc_array_ref_length(hxc_l_tmp_class_field_load_result_n0, &hxc_l_tmp_array_length_result_n1) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_g1 = hxc_l_tmp_array_length_result_n1;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n2 = hxc_l_g_h2561a9e7b169;
    if (!(hxc_l_tmp_load_result_n2 < hxc_l_g1))
    {
      break;
    }
    int32_t hxc_l_tmp_increment_load_result_n4 = hxc_l_g_h2561a9e7b169;
    hxc_l_g_h2561a9e7b169 = hxc_i32_add_wrapping(hxc_l_tmp_increment_load_result_n4, 1);
    int32_t hxc_l_index = hxc_l_tmp_increment_load_result_n4;
    struct hxc_caxecraft_domain_Character hxc_l_tmp_array_get_result_n6;
    if (hxc_array_ref_get_copy(hxc_l_dialogueActors, (size_t)hxc_l_index, &hxc_l_tmp_array_get_result_n6) != HXC_STATUS_OK)
    {
      abort();
    }
    struct hxc_caxecraft_domain_Character hxc_l_actor = hxc_l_tmp_array_get_result_n6;
    double hxc_l_y_hd1e46f99edf7 = hxc_l_actor.hxc_body.hxc_y;
    double hxc_l_z_h10d956eacd76 = hxc_l_actor.hxc_body.hxc_z;
    double hxc_l_tmp_record_field_load_result_n9 = hxc_l_actor.hxc_body.hxc_x;
    double hxc_l_tmp_load_result_n10 = hxc_l_y_hd1e46f99edf7;
    struct Vector3 hxc_l_foot = (struct Vector3){ .x = (float)hxc_l_tmp_record_field_load_result_n9, .y = (float)hxc_l_tmp_load_result_n10, .z = (float)hxc_l_z_h10d956eacd76 };
    struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n13 = (*hxc_l_level).hxc_dialogueActors;
    struct hxc_caxecraft_app_PlayableDialogueActor hxc_l_tmp_array_get_result_n15;
    if (hxc_array_ref_get_copy(hxc_l_tmp_class_field_load_result_n13, (size_t)hxc_l_index, &hxc_l_tmp_array_get_result_n15) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_array_element_owner_n13 = hxc_l_tmp_array_get_result_n15;
    int32_t hxc_l_cell = hxc_l_tmp_array_element_owner_n13.hxc_presentationCellIndex;
    if (hxc_l_runtimeTextures == NULL)
    {
      abort();
    }
    struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n18 = (*hxc_l_level).hxc_dialogueActors;
    struct hxc_caxecraft_app_PlayableDialogueActor hxc_l_tmp_array_get_result_n20;
    if (hxc_array_ref_get_copy(hxc_l_tmp_class_field_load_result_n18, (size_t)hxc_l_index, &hxc_l_tmp_array_get_result_n20) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_array_element_owner_n14 = hxc_l_tmp_array_get_result_n20;
    struct hxc_caxecraft_app_PlayableDialogueActor hxc_l_tmp_array_element_borrow_result_n21 = hxc_l_tmp_array_element_owner_n14;
    int32_t hxc_l_tmp_load_result_n23 = hxc_l_cell;
    int32_t hxc_l_tmp_load_result_n24 = hxc_l_cell;
    bool hxc_l_tmp_instance_call_result_n26 = hxc_caxecraft_app_RuntimeTextureAtlasCatalog_drawActor(hxc_l_runtimeTextures, hxc_l_tmp_array_element_borrow_result_n21.hxc_presentationAsset, hxc_l_tmp_load_result_n23, hxc_l_tmp_load_result_n24, hxc_l_foot, 1.52);
    hxc_array_b0c1cde1_element_destroy(NULL, &hxc_l_tmp_array_element_owner_n14);
    if (!hxc_l_tmp_instance_call_result_n26)
    {
      double hxc_l_y_h2eafafb4fe02 = hxc_l_actor.hxc_body.hxc_y + 0.54;
      double hxc_l_z_hecf4daadb4d4 = hxc_l_actor.hxc_body.hxc_z;
      double hxc_l_tmp_record_field_load_result_n29 = hxc_l_actor.hxc_body.hxc_x;
      double hxc_l_tmp_load_result_n30 = hxc_l_y_h2eafafb4fe02;
      DrawCube((struct Vector3){ .x = (float)hxc_l_tmp_record_field_load_result_n29, .y = (float)hxc_l_tmp_load_result_n30, .z = (float)hxc_l_z_hecf4daadb4d4 }, (float)0.50, (float)0.86, (float)0.42, (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 });
      double hxc_l_y_hc24e6293aff6 = hxc_l_actor.hxc_body.hxc_y + 1.18;
      double hxc_l_z_h7ae8e46e460a = hxc_l_actor.hxc_body.hxc_z;
      double hxc_l_tmp_record_field_load_result_n36 = hxc_l_actor.hxc_body.hxc_x;
      double hxc_l_tmp_load_result_n37 = hxc_l_y_hc24e6293aff6;
      DrawCube((struct Vector3){ .x = (float)hxc_l_tmp_record_field_load_result_n36, .y = (float)hxc_l_tmp_load_result_n37, .z = (float)hxc_l_z_h7ae8e46e460a }, (float)0.44, (float)0.44, (float)0.44, (struct Color){ .r = 228, .g = 239, .b = 227, .a = 255 });
      double hxc_l_y_h563fecddb2d9 = hxc_l_actor.hxc_body.hxc_y + 1.41;
      double hxc_l_z_h6dbdf9a32a65 = hxc_l_actor.hxc_body.hxc_z;
      double hxc_l_tmp_record_field_load_result_n43 = hxc_l_actor.hxc_body.hxc_x;
      double hxc_l_tmp_load_result_n44 = hxc_l_y_h563fecddb2d9;
      DrawCube((struct Vector3){ .x = (float)hxc_l_tmp_record_field_load_result_n43, .y = (float)hxc_l_tmp_load_result_n44, .z = (float)hxc_l_z_h6dbdf9a32a65 }, (float)0.48, (float)0.16, (float)0.48, (struct Color){ .r = 15, .g = 27, .b = 39, .a = 220 });
    }
    hxc_array_b0c1cde1_element_destroy(NULL, &hxc_l_tmp_array_element_owner_n13);
  }
  int32_t hxc_l_g_h6952427b9bb1 = 0;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n48 = hxc_l_g_h6952427b9bb1;
    int32_t hxc_l_tmp_array_length_result_n49;
    if (hxc_array_ref_length(hxc_l_enemies, &hxc_l_tmp_array_length_result_n49) != HXC_STATUS_OK)
    {
      abort();
    }
    if (!(hxc_l_tmp_load_result_n48 < hxc_l_tmp_array_length_result_n49))
    {
      break;
    }
    struct hxc_caxecraft_app_EnemyObservation hxc_l_tmp_array_get_result_n51;
    if (hxc_array_ref_get_copy(hxc_l_enemies, (size_t)hxc_l_g_h6952427b9bb1, &hxc_l_tmp_array_get_result_n51) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_array_element_owner_n23 = hxc_l_tmp_array_get_result_n51;
    hxc_l_observed = hxc_l_tmp_array_element_owner_n23;
    if (hxc_record_a311f575_retain(&hxc_l_observed) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_g_h6952427b9bb1 = hxc_i32_add_wrapping(hxc_l_g_h6952427b9bb1, 1);
    hxc_caxecraft_app_CaxecraftApp_drawEnemy(hxc_l_runtimeTextures, hxc_l_observed);
    hxc_record_a311f575_destroy(&hxc_l_observed);
    hxc_array_f2c6be20_element_destroy(NULL, &hxc_l_tmp_array_element_owner_n23);
  }
  int32_t hxc_l_g_hfbefb40e69c6 = 0;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n55 = hxc_l_g_hfbefb40e69c6;
    int32_t hxc_l_tmp_array_length_result_n56;
    if (hxc_array_ref_length(hxc_l_itemDrops, &hxc_l_tmp_array_length_result_n56) != HXC_STATUS_OK)
    {
      abort();
    }
    if (!(hxc_l_tmp_load_result_n55 < hxc_l_tmp_array_length_result_n56))
    {
      break;
    }
    struct hxc_caxecraft_gameplay_ItemDropState hxc_l_tmp_array_get_result_n58;
    if (hxc_array_ref_get_copy(hxc_l_itemDrops, (size_t)hxc_l_g_hfbefb40e69c6, &hxc_l_tmp_array_get_result_n58) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_array_element_owner_n26 = hxc_l_tmp_array_get_result_n58;
    hxc_l_berryDrop = hxc_l_tmp_array_element_owner_n26;
    if (hxc_record_aadcc2cb_retain(&hxc_l_berryDrop) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_g_hfbefb40e69c6 = hxc_i32_add_wrapping(hxc_l_g_hfbefb40e69c6, 1);
    bool hxc_l_tmp_record_field_load_result_n61 = hxc_l_berryDrop.hxc_active;
    bool hxc_l_tmp_short_circuit_result_n27 = hxc_l_tmp_record_field_load_result_n61;
    if (hxc_l_tmp_record_field_load_result_n61)
    {
      hxc_l_tmp_short_circuit_result_n27 = hxc_l_berryDrop.hxc_item.hxc_use == hxc_caxecraft_gameplay_ItemUse_ConsumeOneHeart;
    }
    if (hxc_l_tmp_short_circuit_result_n27)
    {
      double hxc_l_y_h0495eac26026 = hxc_l_berryDrop.hxc_y;
      double hxc_l_z_h5c7315149523 = hxc_l_berryDrop.hxc_z;
      double hxc_l_tmp_record_field_load_result_n67 = hxc_l_berryDrop.hxc_x;
      double hxc_l_tmp_load_result_n68 = hxc_l_y_h0495eac26026;
      DrawCube((struct Vector3){ .x = (float)(hxc_l_tmp_record_field_load_result_n67 - 0.12), .y = (float)hxc_l_tmp_load_result_n68, .z = (float)hxc_l_z_h5c7315149523 }, (float)0.18, (float)0.18, (float)0.18, (struct Color){ .r = 174, .g = 78, .b = 136, .a = 255 });
      double hxc_l_y_h2136cd41c56a = hxc_l_berryDrop.hxc_y;
      double hxc_l_z_h1abe7274c954 = hxc_l_berryDrop.hxc_z;
      double hxc_l_tmp_record_field_load_result_n74 = hxc_l_berryDrop.hxc_x;
      double hxc_l_tmp_load_result_n75 = hxc_l_y_h2136cd41c56a;
      DrawCube((struct Vector3){ .x = (float)(hxc_l_tmp_record_field_load_result_n74 + 0.12), .y = (float)hxc_l_tmp_load_result_n75, .z = (float)hxc_l_z_h1abe7274c954 }, (float)0.18, (float)0.18, (float)0.18, (struct Color){ .r = 174, .g = 78, .b = 136, .a = 255 });
    }
    hxc_record_aadcc2cb_destroy(&hxc_l_berryDrop);
    hxc_array_7ef113d8_element_destroy(NULL, &hxc_l_tmp_array_element_owner_n26);
  }
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return;
}

void hxc_caxecraft_app_CaxecraftApp_drawBreath(int32_t hxc_l_breathTicks, int32_t hxc_l_maximumBreathTicks, struct hxc_caxecraft_app_HudLayout hxc_l_layout, int32_t hxc_l_width)
{
  int32_t hxc_l_bubbleCount = 10;
  int32_t hxc_l_filled = 0;
  if (hxc_l_maximumBreathTicks > 0)
  {
    hxc_l_filled = hxc_f64_to_i32_saturating(hxc_f64_divide_zero_safe((double)hxc_i32_subtract_wrapping(hxc_i32_add_wrapping(hxc_i32_multiply_wrapping(hxc_l_breathTicks, hxc_l_bubbleCount), hxc_l_maximumBreathTicks), 1), (double)hxc_l_maximumBreathTicks));
  }
  if (hxc_l_filled < 0)
  {
    hxc_l_filled = 0;
  }
  int32_t hxc_l_tmp_load_result_n2 = hxc_l_filled;
  if (hxc_l_tmp_load_result_n2 > hxc_l_bubbleCount)
  {
    hxc_l_filled = hxc_l_bubbleCount;
  }
  int32_t hxc_l_startX = hxc_i32_subtract_wrapping(hxc_l_width, hxc_i32_subtract_wrapping(hxc_i32_multiply_wrapping(hxc_l_bubbleCount, 18), 4)) / 2;
  int32_t hxc_l_y = hxc_i32_add_wrapping(hxc_l_layout.hxc_breath.hxc_y, 6);
  int32_t hxc_l_bubble = 0;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n8 = hxc_l_bubble;
    if (!(hxc_l_tmp_load_result_n8 < hxc_l_bubbleCount))
    {
      break;
    }
    int32_t hxc_l_tmp_load_result_n10 = hxc_l_bubble;
    enum hxc_caxecraft_app_HudBreathGlyph hxc_l_tmp_call_result_n12 = hxc_caxecraft_app_HudLayout_hudBreathGlyph(hxc_l_tmp_load_result_n10, hxc_l_filled);
    switch (hxc_l_tmp_call_result_n12) {
      case hxc_caxecraft_app_HudBreathGlyph_FilledBreath:
        {
          float hxc_l_radius = (float)6.0;
          struct Color hxc_l_this1_h70254534fdcd = (struct Color){ .r = 164, .g = 235, .b = 246, .a = 255 };
          int32_t hxc_l_tmp_load_result_n14 = hxc_l_startX;
          int32_t hxc_l_tmp_load_result_n15 = hxc_l_bubble;
          int32_t hxc_l_tmp_load_result_n16 = hxc_l_y;
          float hxc_l_tmp_load_result_n17 = hxc_l_radius;
          DrawCircle((int32_t)hxc_i32_add_wrapping(hxc_l_tmp_load_result_n14, hxc_i32_multiply_wrapping(hxc_l_tmp_load_result_n15, 18)), (int32_t)hxc_l_tmp_load_result_n16, hxc_l_tmp_load_result_n17, hxc_l_this1_h70254534fdcd);
          break;
        }
      case hxc_caxecraft_app_HudBreathGlyph_DepletedBreath:
        {
          struct Color hxc_l_this1_h5137b12cd47d = (struct Color){ .r = 49, .g = 82, .b = 103, .a = 210 };
          int32_t hxc_l_tmp_load_result_n20 = hxc_l_startX;
          int32_t hxc_l_tmp_load_result_n21 = hxc_l_bubble;
          int32_t hxc_l_tmp_load_result_n22 = hxc_l_y;
          DrawRectangleLines((int32_t)hxc_i32_subtract_wrapping(hxc_i32_add_wrapping(hxc_l_tmp_load_result_n20, hxc_i32_multiply_wrapping(hxc_l_tmp_load_result_n21, 18)), 6), (int32_t)hxc_i32_subtract_wrapping(hxc_l_tmp_load_result_n22, 6), (int32_t)12, (int32_t)12, hxc_l_this1_h5137b12cd47d);
          break;
        }
      default:
        {
          abort();
        }
    }
    hxc_l_bubble = hxc_i32_add_wrapping(hxc_l_bubble, 1);
  }
  return;
}

void hxc_caxecraft_app_CaxecraftApp_drawCampaignLoading(struct hxc_caxecraft_app_UiText *hxc_l_ui, hxc_string hxc_l_destinationLabel, int32_t hxc_l_locale, struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_catalog)
{
  const void *volatile hxc_l_gc_roots[2] = { NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_ui;
  hxc_l_gc_roots[1] = (const void *)hxc_l_catalog;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 2, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_tmp_native_call_result_n0 = GetScreenWidth();
  int32_t hxc_l_width = (int32_t)hxc_l_tmp_native_call_result_n0;
  int32_t hxc_l_tmp_native_call_result_n1 = GetScreenHeight();
  int32_t hxc_l_height = (int32_t)hxc_l_tmp_native_call_result_n1;
  int32_t hxc_l_panelWidth = 460;
  int32_t hxc_l_panelHeight = 150;
  int32_t hxc_l_tmp_load_result_n2 = hxc_l_width;
  int32_t hxc_l_panelX = hxc_i32_subtract_wrapping(hxc_l_tmp_load_result_n2, hxc_l_panelWidth) / 2;
  int32_t hxc_l_tmp_load_result_n4 = hxc_l_height;
  int32_t hxc_l_panelY = hxc_i32_subtract_wrapping(hxc_l_tmp_load_result_n4, hxc_l_panelHeight) / 2;
  ClearBackground((struct Color){ .r = 126, .g = 190, .b = 201, .a = 255 });
  struct Color hxc_l_this1_had5ccc3a6c62 = (struct Color){ .r = 15, .g = 27, .b = 39, .a = 220 };
  int32_t hxc_l_tmp_load_result_n8 = hxc_l_panelX;
  int32_t hxc_l_tmp_load_result_n9 = hxc_l_panelY;
  int32_t hxc_l_tmp_load_result_n10 = hxc_l_panelWidth;
  int32_t hxc_l_tmp_load_result_n11 = hxc_l_panelHeight;
  DrawRectangle((int32_t)hxc_l_tmp_load_result_n8, (int32_t)hxc_l_tmp_load_result_n9, (int32_t)hxc_l_tmp_load_result_n10, (int32_t)hxc_l_tmp_load_result_n11, hxc_l_this1_had5ccc3a6c62);
  struct Color hxc_l_this1_hf15ec90dae23 = (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 };
  int32_t hxc_l_tmp_load_result_n14 = hxc_l_panelX;
  int32_t hxc_l_tmp_load_result_n15 = hxc_l_panelY;
  int32_t hxc_l_tmp_load_result_n16 = hxc_l_panelWidth;
  int32_t hxc_l_tmp_load_result_n17 = hxc_l_panelHeight;
  DrawRectangleLines((int32_t)hxc_l_tmp_load_result_n14, (int32_t)hxc_l_tmp_load_result_n15, (int32_t)hxc_l_tmp_load_result_n16, (int32_t)hxc_l_tmp_load_result_n17, hxc_l_this1_hf15ec90dae23);
  struct Color hxc_l_this1_hc8389ccc1313 = (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 };
  if (hxc_l_ui == NULL)
  {
    abort();
  }
  if (hxc_l_catalog == NULL)
  {
    abort();
  }
  hxc_string hxc_l_tmp_instance_call_result_n20 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_catalog, hxc_l_locale, (hxc_string){ (const uint8_t *)"menu_adventure", 14, true, NULL });
  hxc_string hxc_l_tmp_instance_call_argument_0_owner_n13 = hxc_l_tmp_instance_call_result_n20;
  hxc_string hxc_l_tmp_instance_call_argument_0_borrow_result_n21 = hxc_l_tmp_instance_call_argument_0_owner_n13;
  int32_t hxc_l_tmp_load_result_n22 = hxc_l_panelX;
  int32_t hxc_l_tmp_load_result_n23 = hxc_l_panelY;
  hxc_caxecraft_app_UiText_draw(hxc_l_ui, hxc_l_tmp_instance_call_argument_0_borrow_result_n21, hxc_i32_add_wrapping(hxc_l_tmp_load_result_n22, 28), hxc_i32_add_wrapping(hxc_l_tmp_load_result_n23, 24), 22, hxc_l_this1_hc8389ccc1313);
  int32_t hxc_l_tmp_load_result_n25 = hxc_l_panelX;
  hxc_caxecraft_app_UiText_draw(hxc_l_ui, hxc_l_destinationLabel, hxc_i32_add_wrapping(hxc_l_tmp_load_result_n25, 28), hxc_i32_add_wrapping(hxc_l_panelY, 76), 30, (struct Color){ .r = 228, .g = 239, .b = 227, .a = 255 });
  if (hxc_string_release(&hxc_l_tmp_instance_call_argument_0_owner_n13) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return;
}

void hxc_caxecraft_app_CaxecraftApp_drawCloud(double hxc_l_eyeX, double hxc_l_eyeY, double hxc_l_eyeZ, double hxc_l_simulationSeconds, double hxc_l_baseX, double hxc_l_baseZ, double hxc_l_speed, int32_t hxc_l_variant)
{
  double hxc_l_relativeX = hxc_l_baseX + hxc_l_simulationSeconds * hxc_l_speed;
  while (1)
  {
    if (!(hxc_l_relativeX > 72.0))
    {
      break;
    }
    hxc_l_relativeX = hxc_l_relativeX - 144.0;
  }
  double hxc_l_x = hxc_l_eyeX + hxc_l_relativeX;
  double hxc_l_y = hxc_l_eyeY + 20.0 + (double)hxc_l_variant * 2.2;
  double hxc_l_z = hxc_l_eyeZ + hxc_l_baseZ;
  struct Color hxc_l_bright = (struct Color){ .r = 239, .g = 246, .b = 238, .a = 225 };
  struct Color hxc_l_shade = (struct Color){ .r = 199, .g = 219, .b = 216, .a = 205 };
  double hxc_l_tmp_load_result_n5 = hxc_l_x;
  double hxc_l_tmp_load_result_n6 = hxc_l_y;
  double hxc_l_tmp_load_result_n7 = hxc_l_z;
  DrawCube((struct Vector3){ .x = (float)hxc_l_tmp_load_result_n5, .y = (float)hxc_l_tmp_load_result_n6, .z = (float)hxc_l_tmp_load_result_n7 }, (float)12.0, (float)2.2, (float)5.0, hxc_l_bright);
  double hxc_l_tmp_load_result_n10 = hxc_l_x;
  double hxc_l_tmp_load_result_n11 = hxc_l_y;
  double hxc_l_tmp_load_result_n12 = hxc_l_z;
  DrawCube((struct Vector3){ .x = (float)(hxc_l_tmp_load_result_n10 - 4.0), .y = (float)(hxc_l_tmp_load_result_n11 + 1.3), .z = (float)hxc_l_tmp_load_result_n12 }, (float)5.0, (float)2.0, (float)4.0, hxc_l_bright);
  double hxc_l_tmp_load_result_n15 = hxc_l_x;
  double hxc_l_tmp_load_result_n16 = hxc_l_y;
  double hxc_l_tmp_load_result_n17 = hxc_l_z;
  DrawCube((struct Vector3){ .x = (float)(hxc_l_tmp_load_result_n15 + 3.5), .y = (float)(hxc_l_tmp_load_result_n16 + 1.0), .z = (float)(hxc_l_tmp_load_result_n17 + 0.4) }, (float)6.0, (float)2.5, (float)4.5, hxc_l_bright);
  double hxc_l_tmp_load_result_n20 = hxc_l_x;
  double hxc_l_tmp_load_result_n21 = hxc_l_y;
  double hxc_l_tmp_load_result_n22 = hxc_l_z;
  DrawCube((struct Vector3){ .x = (float)hxc_l_tmp_load_result_n20, .y = (float)(hxc_l_tmp_load_result_n21 - 1.2), .z = (float)hxc_l_tmp_load_result_n22 }, (float)10.0, (float)0.7, (float)4.2, hxc_l_shade);
  return;
}

void hxc_caxecraft_app_CaxecraftApp_drawConversation(struct hxc_caxecraft_app_UiText *hxc_l_ui, struct hxc_caxecraft_app_HudView hxc_l_view, struct hxc_caxecraft_app_HudResources hxc_l_resources, struct hxc_caxecraft_app_RuntimeTextureAtlasCatalog *hxc_l_runtimeTextures, struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_uiCatalog, int32_t hxc_l_locale, int32_t hxc_l_width_h0105b77b509d, int32_t hxc_l_height_he053eaf446d9, struct Color hxc_l_color)
{
  const void *volatile hxc_l_gc_roots[7] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_ui;
  hxc_l_gc_roots[1] = (const void *)hxc_l_view.hxc_presentation;
  hxc_l_gc_roots[2] = (const void *)hxc_l_runtimeTextures;
  hxc_l_gc_roots[3] = (const void *)hxc_l_uiCatalog;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 7, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_instance_call_argument_0_owner_n38 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_0_owner_n41 = { 0 };
  hxc_string hxc_l_source = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_2_owner_n43 = { 0 };
  hxc_string hxc_l_visibleText = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n49 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_0_owner_n50 = { 0 };
  (void)hxc_l_resources;
  struct hxc_optional_caxecraft_app_ConversationState hxc_l_conversation = hxc_l_view.hxc_conversation;
  hxc_string hxc_l_activeDialogue = hxc_l_view.hxc_activeDialogue;
  if (hxc_string_retain(hxc_l_activeDialogue) != HXC_STATUS_OK)
  {
    abort();
  }
  struct hxc_optional_caxecraft_app_ConversationState hxc_l_tmp_load_result_n2 = hxc_l_conversation;
  bool hxc_l_tmp_short_circuit_result_n11 = !hxc_l_tmp_load_result_n2.hxc_has_value;
  if (!!hxc_l_tmp_load_result_n2.hxc_has_value)
  {
    bool hxc_l_tmp_string_null_equality_result_n12 = hxc_l_activeDialogue.data == NULL;
    hxc_l_tmp_short_circuit_result_n11 = hxc_l_tmp_string_null_equality_result_n12;
  }
  if (hxc_l_tmp_short_circuit_result_n11)
  {
    if (hxc_string_release(&hxc_l_activeDialogue) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return;
  }
  struct hxc_caxecraft_app_HudModalLayout hxc_l_tmp_call_result_n6 = hxc_caxecraft_app_HudLayout_hudModalLayout(hxc_l_width_h0105b77b509d, hxc_l_height_he053eaf446d9, false);
  struct hxc_caxecraft_app_HudModalLayout hxc_l_layout = hxc_l_tmp_call_result_n6;
  struct hxc_caxecraft_app_HudRectangle hxc_l_panel = hxc_l_layout.hxc_conversation;
  struct hxc_caxecraft_app_HudRectangle hxc_l_portrait = hxc_l_layout.hxc_conversationPortrait;
  int32_t hxc_l_x_hcdb9d88dce59 = hxc_l_panel.hxc_x;
  int32_t hxc_l_y_h57bbc9f81ceb = hxc_l_panel.hxc_y;
  int32_t hxc_l_width_h45c0ee2af295 = hxc_l_panel.hxc_width;
  int32_t hxc_l_height_h7b03446bd9ad = hxc_l_panel.hxc_height;
  struct Color hxc_l_this1_hfc5407d75c7b = (struct Color){ .r = 15, .g = 27, .b = 39, .a = 220 };
  int32_t hxc_l_tmp_load_result_n14 = hxc_l_x_hcdb9d88dce59;
  int32_t hxc_l_tmp_load_result_n15 = hxc_l_y_h57bbc9f81ceb;
  int32_t hxc_l_tmp_load_result_n16 = hxc_l_width_h45c0ee2af295;
  int32_t hxc_l_tmp_load_result_n17 = hxc_l_height_h7b03446bd9ad;
  DrawRectangle((int32_t)hxc_l_tmp_load_result_n14, (int32_t)hxc_l_tmp_load_result_n15, (int32_t)hxc_l_tmp_load_result_n16, (int32_t)hxc_l_tmp_load_result_n17, hxc_l_this1_hfc5407d75c7b);
  int32_t hxc_l_x_h26100e6ebf0f = hxc_l_panel.hxc_x;
  int32_t hxc_l_y_h14465b6b8747 = hxc_l_panel.hxc_y;
  int32_t hxc_l_width_h429876015836 = hxc_l_panel.hxc_width;
  int32_t hxc_l_height_he985a08c784e = hxc_l_panel.hxc_height;
  struct Color hxc_l_this1_hb5f071fbbf39 = (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 };
  int32_t hxc_l_tmp_load_result_n24 = hxc_l_x_h26100e6ebf0f;
  int32_t hxc_l_tmp_load_result_n25 = hxc_l_y_h14465b6b8747;
  int32_t hxc_l_tmp_load_result_n26 = hxc_l_width_h429876015836;
  int32_t hxc_l_tmp_load_result_n27 = hxc_l_height_he985a08c784e;
  DrawRectangleLines((int32_t)hxc_l_tmp_load_result_n24, (int32_t)hxc_l_tmp_load_result_n25, (int32_t)hxc_l_tmp_load_result_n26, (int32_t)hxc_l_tmp_load_result_n27, hxc_l_this1_hb5f071fbbf39);
  if (hxc_l_runtimeTextures == NULL)
  {
    abort();
  }
  int32_t hxc_l_tmp_record_field_load_result_n31 = hxc_l_portrait.hxc_x;
  int32_t hxc_l_tmp_record_field_load_result_n32 = hxc_l_portrait.hxc_y;
  int32_t hxc_l_tmp_record_field_load_result_n33 = hxc_l_portrait.hxc_width;
  bool hxc_l_tmp_instance_call_result_n35 = hxc_caxecraft_app_RuntimeTextureAtlasCatalog_drawCell(hxc_l_runtimeTextures, hxc_l_view.hxc_conversationPortraitAsset, hxc_l_view.hxc_conversationPortraitCell, hxc_l_tmp_record_field_load_result_n31, hxc_l_tmp_record_field_load_result_n32, hxc_l_tmp_record_field_load_result_n33, hxc_l_portrait.hxc_height);
  bool hxc_l_portraitDrawn = hxc_l_tmp_instance_call_result_n35;
  if (!hxc_l_portraitDrawn)
  {
    int32_t hxc_l_x_hb2c6c510473e = hxc_l_portrait.hxc_x;
    int32_t hxc_l_y_h20333f163a8e = hxc_l_portrait.hxc_y;
    int32_t hxc_l_width_hbae1e8fa149e = hxc_l_portrait.hxc_width;
    int32_t hxc_l_height_hbb6751324567 = hxc_l_portrait.hxc_height;
    struct Color hxc_l_this1_hc3537db856b7 = (struct Color){ .r = 126, .g = 190, .b = 201, .a = 255 };
    int32_t hxc_l_tmp_load_result_n42 = hxc_l_x_hb2c6c510473e;
    int32_t hxc_l_tmp_load_result_n43 = hxc_l_y_h20333f163a8e;
    int32_t hxc_l_tmp_load_result_n44 = hxc_l_width_hbae1e8fa149e;
    int32_t hxc_l_tmp_load_result_n45 = hxc_l_height_hbb6751324567;
    DrawRectangle((int32_t)hxc_l_tmp_load_result_n42, (int32_t)hxc_l_tmp_load_result_n43, (int32_t)hxc_l_tmp_load_result_n44, (int32_t)hxc_l_tmp_load_result_n45, hxc_l_this1_hc3537db856b7);
    int32_t hxc_l_x_hd223cab4e75d = hxc_l_portrait.hxc_x;
    int32_t hxc_l_y_he2befbaf81fc = hxc_l_portrait.hxc_y;
    int32_t hxc_l_width_h48c529f5946d = hxc_l_portrait.hxc_width;
    int32_t hxc_l_height_hb9dff4e029bb = hxc_l_portrait.hxc_height;
    struct Color hxc_l_this1_hf91f80cf984b = (struct Color){ .r = 228, .g = 239, .b = 227, .a = 255 };
    int32_t hxc_l_tmp_load_result_n52 = hxc_l_x_hd223cab4e75d;
    int32_t hxc_l_tmp_load_result_n53 = hxc_l_y_he2befbaf81fc;
    int32_t hxc_l_tmp_load_result_n54 = hxc_l_width_h48c529f5946d;
    int32_t hxc_l_tmp_load_result_n55 = hxc_l_height_hb9dff4e029bb;
    DrawRectangleLines((int32_t)hxc_l_tmp_load_result_n52, (int32_t)hxc_l_tmp_load_result_n53, (int32_t)hxc_l_tmp_load_result_n54, (int32_t)hxc_l_tmp_load_result_n55, hxc_l_this1_hf91f80cf984b);
  }
  bool hxc_l_tmp_string_null_equality_result_n37 = hxc_l_view.hxc_conversationSpeaker.data == NULL;
  if (hxc_l_tmp_string_null_equality_result_n37)
  {
    if (hxc_l_ui == NULL)
    {
      abort();
    }
    if (hxc_l_uiCatalog == NULL)
    {
      abort();
    }
    hxc_string hxc_l_tmp_instance_call_result_n59 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_locale, (hxc_string){ (const uint8_t *)"conversation_narrator", 21, true, NULL });
    hxc_l_tmp_instance_call_argument_0_owner_n38 = hxc_l_tmp_instance_call_result_n59;
    hxc_string hxc_l_tmp_instance_call_argument_0_borrow_result_n60 = hxc_l_tmp_instance_call_argument_0_owner_n38;
    struct hxc_caxecraft_app_HudTextBox hxc_l_tmp_call_result_n62 = hxc_caxecraft_app_HudLayout_hudSpeakerText(hxc_l_layout);
    hxc_caxecraft_app_UiText_drawIn(hxc_l_ui, hxc_l_tmp_instance_call_argument_0_borrow_result_n60, hxc_l_tmp_call_result_n62, (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 });
    if (hxc_string_release(&hxc_l_tmp_instance_call_argument_0_owner_n38) != HXC_STATUS_OK)
    {
      abort();
    }
  }
  else
  {
    if (hxc_l_ui == NULL)
    {
      abort();
    }
    struct hxc_caxecraft_app_UiText *hxc_l_tmp_instance_call_receiver_n39 = hxc_l_ui;
    hxc_string hxc_l_tmp_record_field_project_n64 = hxc_l_view.hxc_conversationSpeakerName;
    if (hxc_l_tmp_record_field_project_n64.data == NULL)
    {
      abort();
    }
    int32_t hxc_l_tmp_string_length_result_n65;
    if (hxc_string_haxe_length(hxc_l_tmp_record_field_project_n64, &hxc_l_tmp_string_length_result_n65) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_string hxc_l_tmp_conditional_managed_result_n40 = { 0 };
    if (hxc_l_tmp_string_length_result_n65 == 0)
    {
      hxc_string hxc_l_tmp_call_result_n67 = hxc_caxecraft_app_ConversationFlow_conversationSpeakerLabel(hxc_l_view.hxc_conversationSpeaker);
      hxc_l_tmp_conditional_managed_result_n40 = hxc_l_tmp_call_result_n67;
    }
    else
    {
      hxc_l_tmp_conditional_managed_result_n40 = hxc_l_view.hxc_conversationSpeakerName;
      if (hxc_string_retain(hxc_l_tmp_conditional_managed_result_n40) != HXC_STATUS_OK)
      {
        abort();
      }
    }
    hxc_string hxc_l_tmp_conditional_managed_move_result_n69 = hxc_l_tmp_conditional_managed_result_n40;
    hxc_l_tmp_instance_call_argument_0_owner_n41 = hxc_l_tmp_conditional_managed_move_result_n69;
    hxc_string hxc_l_tmp_instance_call_argument_0_borrow_result_n70 = hxc_l_tmp_instance_call_argument_0_owner_n41;
    struct hxc_caxecraft_app_HudTextBox hxc_l_tmp_call_result_n72 = hxc_caxecraft_app_HudLayout_hudSpeakerText(hxc_l_layout);
    struct hxc_caxecraft_app_UiText *hxc_l_tmp_instance_call_receiver_load_result_n74 = hxc_l_tmp_instance_call_receiver_n39;
    hxc_l_gc_roots[4] = (const void *)hxc_l_tmp_instance_call_receiver_load_result_n74;
    if (hxc_l_tmp_instance_call_receiver_load_result_n74 == NULL)
    {
      abort();
    }
    hxc_caxecraft_app_UiText_drawIn(hxc_l_tmp_instance_call_receiver_load_result_n74, hxc_l_tmp_instance_call_argument_0_borrow_result_n70, hxc_l_tmp_call_result_n72, (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 });
    if (hxc_string_release(&hxc_l_tmp_instance_call_argument_0_owner_n41) != HXC_STATUS_OK)
    {
      abort();
    }
  }
  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_record_field_project_n75 = hxc_l_view.hxc_presentation;
  hxc_l_gc_roots[5] = (const void *)hxc_l_tmp_record_field_project_n75;
  if (hxc_l_tmp_record_field_project_n75 == NULL)
  {
    abort();
  }
  hxc_string hxc_l_tmp_load_result_n76 = hxc_l_activeDialogue;
  struct hxc_optional_caxecraft_app_ConversationState hxc_l_tmp_load_result_n77 = hxc_l_conversation;
  if (!hxc_l_tmp_load_result_n77.hxc_has_value)
  {
    abort();
  }
  hxc_string hxc_l_tmp_call_result_n80 = hxc_caxecraft_localization_UiTypes_scenarioLocale(hxc_l_locale);
  hxc_l_tmp_instance_call_argument_2_owner_n43 = hxc_l_tmp_call_result_n80;
  hxc_string hxc_l_tmp_instance_call_result_n82 = hxc_caxecraft_content_RuntimeLevelPresentation_dialogueLine(hxc_l_tmp_record_field_project_n75, hxc_l_tmp_load_result_n76, hxc_l_tmp_load_result_n77.hxc_value.hxc_lineIndex, hxc_l_tmp_instance_call_argument_2_owner_n43);
  hxc_l_source = hxc_l_tmp_instance_call_result_n82;
  struct hxc_optional_caxecraft_app_ConversationState hxc_l_tmp_load_result_n83 = hxc_l_conversation;
  if (!hxc_l_tmp_load_result_n83.hxc_has_value)
  {
    abort();
  }
  hxc_string hxc_l_tmp_load_result_n86 = hxc_l_source;
  if (hxc_l_tmp_load_result_n86.data == NULL)
  {
    abort();
  }
  int32_t hxc_l_tmp_string_length_result_n87;
  if (hxc_string_haxe_length(hxc_l_tmp_load_result_n86, &hxc_l_tmp_string_length_result_n87) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_tmp_conditional_result_n45 = 0;
  if (hxc_l_tmp_load_result_n83.hxc_value.hxc_visibleCharacters < hxc_l_tmp_string_length_result_n87)
  {
    struct hxc_optional_caxecraft_app_ConversationState hxc_l_tmp_load_result_n88 = hxc_l_conversation;
    if (!hxc_l_tmp_load_result_n88.hxc_has_value)
    {
      abort();
    }
    hxc_l_tmp_conditional_result_n45 = hxc_l_tmp_load_result_n88.hxc_value.hxc_visibleCharacters;
  }
  else
  {
    hxc_string hxc_l_tmp_load_result_n91 = hxc_l_source;
    if (hxc_l_tmp_load_result_n91.data == NULL)
    {
      abort();
    }
    int32_t hxc_l_tmp_string_length_result_n92;
    if (hxc_string_haxe_length(hxc_l_tmp_load_result_n91, &hxc_l_tmp_string_length_result_n92) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_conditional_result_n45 = hxc_l_tmp_string_length_result_n92;
  }
  int32_t hxc_l_visibleCount = hxc_l_tmp_conditional_result_n45;
  hxc_string hxc_l_tmp_load_result_n94 = hxc_l_source;
  if (hxc_l_tmp_load_result_n94.data == NULL)
  {
    abort();
  }
  hxc_string hxc_l_tmp_string_substring_result_n96 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
  if (hxc_string_substring(hxc_l_tmp_load_result_n94, 0, true, hxc_l_visibleCount, &hxc_l_tmp_string_substring_result_n96) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_string_substring_owner_n47 = { 0 };
  hxc_l_tmp_string_substring_owner_n47 = hxc_l_tmp_string_substring_result_n96;
  if (hxc_string_retain(hxc_l_tmp_string_substring_owner_n47) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_string_substring_owned_result_n97 = hxc_l_tmp_string_substring_owner_n47;
  hxc_l_visibleText = hxc_l_tmp_string_substring_owned_result_n97;
  if (hxc_l_ui == NULL)
  {
    abort();
  }
  hxc_string hxc_l_tmp_load_result_n98 = hxc_l_visibleText;
  struct hxc_caxecraft_app_HudModalLayout hxc_l_tmp_load_result_n99 = hxc_l_layout;
  hxc_string hxc_l_tmp_load_result_n100 = hxc_l_source;
  struct hxc_caxecraft_app_HudTextBox hxc_l_tmp_call_result_n102 = hxc_caxecraft_app_HudLayout_hudDialogueText(hxc_l_layout, false);
  bool hxc_l_tmp_instance_call_result_n103 = hxc_caxecraft_app_UiText_fits(hxc_l_ui, hxc_l_tmp_load_result_n100, hxc_l_tmp_call_result_n102);
  struct hxc_caxecraft_app_HudTextBox hxc_l_tmp_call_result_n104 = hxc_caxecraft_app_HudLayout_hudDialogueText(hxc_l_tmp_load_result_n99, !hxc_l_tmp_instance_call_result_n103);
  hxc_caxecraft_app_UiText_drawIn(hxc_l_ui, hxc_l_tmp_load_result_n98, hxc_l_tmp_call_result_n104, hxc_l_color);
  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_record_field_project_n105 = hxc_l_view.hxc_presentation;
  hxc_l_gc_roots[6] = (const void *)hxc_l_tmp_record_field_project_n105;
  if (hxc_l_tmp_record_field_project_n105 == NULL)
  {
    abort();
  }
  int32_t hxc_l_tmp_instance_call_result_n107 = hxc_caxecraft_content_RuntimeLevelPresentation_dialogueLineCount(hxc_l_tmp_record_field_project_n105, hxc_l_activeDialogue);
  int32_t hxc_l_lineCount = hxc_l_tmp_instance_call_result_n107;
  struct hxc_optional_caxecraft_app_ConversationState hxc_l_tmp_load_result_n108 = hxc_l_conversation;
  if (!hxc_l_tmp_load_result_n108.hxc_has_value)
  {
    abort();
  }
  int32_t hxc_l_tmp_record_field_load_result_n111 = hxc_l_panel.hxc_x;
  int32_t hxc_l_tmp_record_field_load_result_n112 = hxc_l_panel.hxc_width;
  hxc_caxecraft_app_HudDigits_drawNumber(hxc_i32_add_wrapping(hxc_l_tmp_load_result_n108.hxc_value.hxc_lineIndex, 1), hxc_i32_subtract_wrapping(hxc_i32_add_wrapping(hxc_l_tmp_record_field_load_result_n111, hxc_l_tmp_record_field_load_result_n112), 76), hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 17), 1, hxc_l_color);
  int32_t hxc_l_tmp_record_field_load_result_n114 = hxc_l_panel.hxc_x;
  int32_t hxc_l_tmp_record_field_load_result_n115 = hxc_l_panel.hxc_width;
  hxc_caxecraft_app_UiText_draw(hxc_l_ui, (hxc_string){ (const uint8_t *)"/", 1, true, NULL }, hxc_i32_subtract_wrapping(hxc_i32_add_wrapping(hxc_l_tmp_record_field_load_result_n114, hxc_l_tmp_record_field_load_result_n115), 52), hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 18), 14, hxc_l_color);
  int32_t hxc_l_tmp_load_result_n117 = hxc_l_lineCount;
  int32_t hxc_l_tmp_record_field_load_result_n118 = hxc_l_panel.hxc_x;
  int32_t hxc_l_tmp_record_field_load_result_n119 = hxc_l_panel.hxc_width;
  hxc_caxecraft_app_HudDigits_drawNumber(hxc_l_tmp_load_result_n117, hxc_i32_subtract_wrapping(hxc_i32_add_wrapping(hxc_l_tmp_record_field_load_result_n118, hxc_l_tmp_record_field_load_result_n119), 34), hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 17), 1, hxc_l_color);
  if (hxc_l_uiCatalog == NULL)
  {
    abort();
  }
  hxc_string hxc_l_tmp_call_result_n122 = hxc_caxecraft_input_ControlPrompts_conversationHelpMessage(hxc_l_view.hxc_promptDevice);
  hxc_l_tmp_instance_call_argument_1_owner_n49 = hxc_l_tmp_call_result_n122;
  hxc_string hxc_l_tmp_instance_call_result_n124 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_locale, hxc_l_tmp_instance_call_argument_1_owner_n49);
  hxc_l_tmp_instance_call_argument_0_owner_n50 = hxc_l_tmp_instance_call_result_n124;
  hxc_string hxc_l_tmp_instance_call_argument_0_borrow_result_n125 = hxc_l_tmp_instance_call_argument_0_owner_n50;
  struct hxc_caxecraft_app_HudTextBox hxc_l_tmp_call_result_n127 = hxc_caxecraft_app_HudLayout_hudConversationHelpText(hxc_l_layout);
  hxc_caxecraft_app_UiText_drawIn(hxc_l_ui, hxc_l_tmp_instance_call_argument_0_borrow_result_n125, hxc_l_tmp_call_result_n127, hxc_l_color);
  if (hxc_string_release(&hxc_l_tmp_instance_call_argument_0_owner_n50) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n49) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_string_release(&hxc_l_visibleText) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_string_release(&hxc_l_source) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_string_release(&hxc_l_tmp_instance_call_argument_2_owner_n43) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_string_release(&hxc_l_activeDialogue) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return;
}

void hxc_caxecraft_app_CaxecraftApp_drawCrosshair(struct hxc_caxecraft_app_HudLayout hxc_l_layout, struct Texture hxc_l_hudTexture, bool hxc_l_hudTextureReady, int32_t hxc_l_centerX, int32_t hxc_l_centerY, bool hxc_l_targetAvailable, struct Color hxc_l_color)
{
  int32_t hxc_l_size = hxc_l_layout.hxc_crosshairSize;
  if (hxc_l_hudTextureReady)
  {
    int32_t hxc_l_tmp_load_result_n2 = hxc_l_size;
    int32_t hxc_l_tmp_load_result_n3 = hxc_l_size;
    hxc_caxecraft_app_CaxecraftAtlas_drawHudGlyph(hxc_l_hudTexture, hxc_caxecraft_app_HudGlyph_Crosshair, hxc_i32_subtract_wrapping(hxc_l_centerX, hxc_l_tmp_load_result_n2 / 2), hxc_i32_subtract_wrapping(hxc_l_centerY, hxc_l_tmp_load_result_n3 / 2), hxc_l_size);
  }
  else
  {
    int32_t hxc_l_arm = hxc_l_size / 2;
    DrawLine((int32_t)hxc_i32_subtract_wrapping(hxc_l_centerX, hxc_l_arm), (int32_t)hxc_l_centerY, (int32_t)hxc_i32_subtract_wrapping(hxc_l_centerX, 3), (int32_t)hxc_l_centerY, hxc_l_color);
    DrawLine((int32_t)hxc_i32_add_wrapping(hxc_l_centerX, 3), (int32_t)hxc_l_centerY, (int32_t)hxc_i32_add_wrapping(hxc_l_centerX, hxc_l_arm), (int32_t)hxc_l_centerY, hxc_l_color);
    DrawLine((int32_t)hxc_l_centerX, (int32_t)hxc_i32_subtract_wrapping(hxc_l_centerY, hxc_l_arm), (int32_t)hxc_l_centerX, (int32_t)hxc_i32_subtract_wrapping(hxc_l_centerY, 3), hxc_l_color);
    DrawLine((int32_t)hxc_l_centerX, (int32_t)hxc_i32_add_wrapping(hxc_l_centerY, 3), (int32_t)hxc_l_centerX, (int32_t)hxc_i32_add_wrapping(hxc_l_centerY, hxc_l_arm), hxc_l_color);
  }
  if (hxc_l_targetAvailable)
  {
    int32_t hxc_l_ringSize = hxc_i32_add_wrapping(hxc_l_size, 6);
    int32_t hxc_l_x = hxc_i32_subtract_wrapping(hxc_l_centerX, hxc_l_ringSize / 2);
    int32_t hxc_l_y = hxc_i32_subtract_wrapping(hxc_l_centerY, hxc_l_ringSize / 2);
    struct Color hxc_l_this1 = (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 };
    int32_t hxc_l_tmp_load_result_n14 = hxc_l_x;
    int32_t hxc_l_tmp_load_result_n15 = hxc_l_y;
    int32_t hxc_l_tmp_load_result_n16 = hxc_l_ringSize;
    int32_t hxc_l_tmp_load_result_n17 = hxc_l_ringSize;
    DrawRectangleLines((int32_t)hxc_l_tmp_load_result_n14, (int32_t)hxc_l_tmp_load_result_n15, (int32_t)hxc_l_tmp_load_result_n16, (int32_t)hxc_l_tmp_load_result_n17, hxc_l_this1);
  }
  return;
}

void hxc_caxecraft_app_CaxecraftApp_drawDefeat(struct hxc_caxecraft_app_UiText *hxc_l_ui, struct hxc_caxecraft_app_HudView hxc_l_view, struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_uiCatalog, int32_t hxc_l_width_hfd02fee6f67f, int32_t hxc_l_height_h5b8872cd06e3, struct Color hxc_l_color)
{
  const void *volatile hxc_l_gc_roots[3] = { NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_ui;
  hxc_l_gc_roots[1] = (const void *)hxc_l_view.hxc_presentation;
  hxc_l_gc_roots[2] = (const void *)hxc_l_uiCatalog;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 3, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  struct hxc_caxecraft_app_HudModalLayout hxc_l_tmp_call_result_n0 = hxc_caxecraft_app_HudLayout_hudModalLayout(hxc_l_width_hfd02fee6f67f, hxc_l_height_h5b8872cd06e3, false);
  struct hxc_caxecraft_app_HudRectangle hxc_l_panel = hxc_l_tmp_call_result_n0.hxc_defeat;
  int32_t hxc_l_x_hbca036010131 = hxc_l_panel.hxc_x;
  int32_t hxc_l_y_h85327c824913 = hxc_l_panel.hxc_y;
  int32_t hxc_l_width_hbaf4d411d548 = hxc_l_panel.hxc_width;
  int32_t hxc_l_height_hd2a78e0d3352 = hxc_l_panel.hxc_height;
  struct Color hxc_l_this1_h6f600a92789d = (struct Color){ .r = 15, .g = 27, .b = 39, .a = 220 };
  int32_t hxc_l_tmp_load_result_n7 = hxc_l_x_hbca036010131;
  int32_t hxc_l_tmp_load_result_n8 = hxc_l_y_h85327c824913;
  int32_t hxc_l_tmp_load_result_n9 = hxc_l_width_hbaf4d411d548;
  int32_t hxc_l_tmp_load_result_n10 = hxc_l_height_hd2a78e0d3352;
  DrawRectangle((int32_t)hxc_l_tmp_load_result_n7, (int32_t)hxc_l_tmp_load_result_n8, (int32_t)hxc_l_tmp_load_result_n9, (int32_t)hxc_l_tmp_load_result_n10, hxc_l_this1_h6f600a92789d);
  int32_t hxc_l_x_h7a22b851c922 = hxc_l_panel.hxc_x;
  int32_t hxc_l_y_hc6a2f55ab83f = hxc_l_panel.hxc_y;
  int32_t hxc_l_width_h41ef07aa2e00 = hxc_l_panel.hxc_width;
  int32_t hxc_l_height_h2e57a09ac9de = hxc_l_panel.hxc_height;
  struct Color hxc_l_this1_h946ddecaad30 = (struct Color){ .r = 218, .g = 65, .b = 72, .a = 255 };
  int32_t hxc_l_tmp_load_result_n17 = hxc_l_x_h7a22b851c922;
  int32_t hxc_l_tmp_load_result_n18 = hxc_l_y_hc6a2f55ab83f;
  int32_t hxc_l_tmp_load_result_n19 = hxc_l_width_h41ef07aa2e00;
  int32_t hxc_l_tmp_load_result_n20 = hxc_l_height_h2e57a09ac9de;
  DrawRectangleLines((int32_t)hxc_l_tmp_load_result_n17, (int32_t)hxc_l_tmp_load_result_n18, (int32_t)hxc_l_tmp_load_result_n19, (int32_t)hxc_l_tmp_load_result_n20, hxc_l_this1_h946ddecaad30);
  if (hxc_l_ui == NULL)
  {
    abort();
  }
  if (hxc_l_uiCatalog == NULL)
  {
    abort();
  }
  hxc_string hxc_l_tmp_instance_call_result_n23 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_view.hxc_locale, (hxc_string){ (const uint8_t *)"player_fallen", 13, true, NULL });
  hxc_string hxc_l_tmp_instance_call_argument_0_owner_n17 = hxc_l_tmp_instance_call_result_n23;
  hxc_string hxc_l_tmp_instance_call_argument_0_borrow_result_n24 = hxc_l_tmp_instance_call_argument_0_owner_n17;
  struct hxc_caxecraft_app_HudTextBox hxc_l_tmp_call_result_n26 = hxc_caxecraft_app_HudLayout_hudDefeatTitleText(hxc_l_panel);
  hxc_caxecraft_app_UiText_drawIn(hxc_l_ui, hxc_l_tmp_instance_call_argument_0_borrow_result_n24, hxc_l_tmp_call_result_n26, hxc_l_color);
  hxc_string hxc_l_tmp_call_result_n29 = hxc_caxecraft_input_ControlPrompts_returnPromptMessage(hxc_l_view.hxc_promptDevice);
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n18 = hxc_l_tmp_call_result_n29;
  hxc_string hxc_l_tmp_instance_call_result_n31 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_view.hxc_locale, hxc_l_tmp_instance_call_argument_1_owner_n18);
  hxc_string hxc_l_tmp_instance_call_argument_0_owner_n19 = hxc_l_tmp_instance_call_result_n31;
  hxc_string hxc_l_tmp_instance_call_argument_0_borrow_result_n32 = hxc_l_tmp_instance_call_argument_0_owner_n19;
  struct hxc_caxecraft_app_HudTextBox hxc_l_tmp_call_result_n34 = hxc_caxecraft_app_HudLayout_hudDefeatHelpText(hxc_l_panel);
  hxc_caxecraft_app_UiText_drawIn(hxc_l_ui, hxc_l_tmp_instance_call_argument_0_borrow_result_n32, hxc_l_tmp_call_result_n34, (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 });
  if (hxc_string_release(&hxc_l_tmp_instance_call_argument_0_owner_n19) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n18) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_string_release(&hxc_l_tmp_instance_call_argument_0_owner_n17) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return;
}

void hxc_caxecraft_app_CaxecraftApp_drawDiagnostics(struct hxc_caxecraft_app_UiText *hxc_l_ui, struct hxc_caxecraft_app_HudView hxc_l_view, struct hxc_caxecraft_app_HudLayout hxc_l_layout, struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_uiCatalog, int32_t hxc_l_locale, struct Color hxc_l_color)
{
  const void *volatile hxc_l_gc_roots[3] = { NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_ui;
  hxc_l_gc_roots[1] = (const void *)hxc_l_view.hxc_presentation;
  hxc_l_gc_roots[2] = (const void *)hxc_l_uiCatalog;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 3, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  struct hxc_caxecraft_app_HudRectangle hxc_l_panel = hxc_l_layout.hxc_diagnostics;
  struct hxc_caxecraft_app_HudMetricsView hxc_l_metrics = hxc_l_view.hxc_metrics;
  int32_t hxc_l_x_hebc61ec99328 = hxc_l_panel.hxc_x;
  int32_t hxc_l_y_h1fe0b925a861 = hxc_l_panel.hxc_y;
  int32_t hxc_l_width_he80425865012 = hxc_l_panel.hxc_width;
  int32_t hxc_l_height_hf554a99d914a = hxc_l_panel.hxc_height;
  struct Color hxc_l_this1_h1f87252bcb1c = (struct Color){ .r = 15, .g = 27, .b = 39, .a = 220 };
  int32_t hxc_l_tmp_load_result_n7 = hxc_l_x_hebc61ec99328;
  int32_t hxc_l_tmp_load_result_n8 = hxc_l_y_h1fe0b925a861;
  int32_t hxc_l_tmp_load_result_n9 = hxc_l_width_he80425865012;
  int32_t hxc_l_tmp_load_result_n10 = hxc_l_height_hf554a99d914a;
  DrawRectangle((int32_t)hxc_l_tmp_load_result_n7, (int32_t)hxc_l_tmp_load_result_n8, (int32_t)hxc_l_tmp_load_result_n9, (int32_t)hxc_l_tmp_load_result_n10, hxc_l_this1_h1f87252bcb1c);
  int32_t hxc_l_x_h21e1990842c8 = hxc_l_panel.hxc_x;
  int32_t hxc_l_y_haa89d3e2eeca = hxc_l_panel.hxc_y;
  int32_t hxc_l_width_ha1f2b33841d0 = hxc_l_panel.hxc_width;
  int32_t hxc_l_height_h716b0d2dd2a4 = hxc_l_panel.hxc_height;
  struct Color hxc_l_this1_hdd6c0fca1913 = (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 };
  int32_t hxc_l_tmp_load_result_n17 = hxc_l_x_h21e1990842c8;
  int32_t hxc_l_tmp_load_result_n18 = hxc_l_y_haa89d3e2eeca;
  int32_t hxc_l_tmp_load_result_n19 = hxc_l_width_ha1f2b33841d0;
  int32_t hxc_l_tmp_load_result_n20 = hxc_l_height_h716b0d2dd2a4;
  DrawRectangleLines((int32_t)hxc_l_tmp_load_result_n17, (int32_t)hxc_l_tmp_load_result_n18, (int32_t)hxc_l_tmp_load_result_n19, (int32_t)hxc_l_tmp_load_result_n20, hxc_l_this1_hdd6c0fca1913);
  int32_t hxc_l_x_h9918876910e9 = hxc_i32_add_wrapping(hxc_l_panel.hxc_x, 10);
  int32_t hxc_l_y_hf3e742796f68 = hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 8);
  if (hxc_l_ui == NULL)
  {
    abort();
  }
  if (hxc_l_uiCatalog == NULL)
  {
    abort();
  }
  hxc_string hxc_l_tmp_instance_call_result_n24 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_locale, (hxc_string){ (const uint8_t *)"debug_visible", 13, true, NULL });
  hxc_string hxc_l_tmp_instance_call_argument_0_owner_n20 = hxc_l_tmp_instance_call_result_n24;
  hxc_string hxc_l_tmp_instance_call_argument_0_borrow_result_n25 = hxc_l_tmp_instance_call_argument_0_owner_n20;
  int32_t hxc_l_tmp_load_result_n26 = hxc_l_x_h9918876910e9;
  hxc_caxecraft_app_UiText_draw(hxc_l_ui, hxc_l_tmp_instance_call_argument_0_borrow_result_n25, hxc_l_tmp_load_result_n26, hxc_l_y_hf3e742796f68, 12, hxc_l_color);
  int32_t hxc_l_tmp_record_field_load_result_n28 = hxc_l_metrics.hxc_visibleBlocks;
  int32_t hxc_l_tmp_record_field_load_result_n29 = hxc_l_panel.hxc_x;
  hxc_caxecraft_app_HudDigits_drawNumber(hxc_l_tmp_record_field_load_result_n28, hxc_i32_add_wrapping(hxc_l_tmp_record_field_load_result_n29, 76), hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 7), 5, (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 });
  int32_t hxc_l_x_h5edb870293fb = hxc_i32_add_wrapping(hxc_l_panel.hxc_x, 162);
  int32_t hxc_l_y_hb9f6ec57e420 = hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 8);
  hxc_string hxc_l_tmp_instance_call_result_n34 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_locale, (hxc_string){ (const uint8_t *)"debug_draws", 11, true, NULL });
  hxc_string hxc_l_tmp_instance_call_argument_0_owner_n23 = hxc_l_tmp_instance_call_result_n34;
  hxc_string hxc_l_tmp_instance_call_argument_0_borrow_result_n35 = hxc_l_tmp_instance_call_argument_0_owner_n23;
  int32_t hxc_l_tmp_load_result_n36 = hxc_l_x_h5edb870293fb;
  hxc_caxecraft_app_UiText_draw(hxc_l_ui, hxc_l_tmp_instance_call_argument_0_borrow_result_n35, hxc_l_tmp_load_result_n36, hxc_l_y_hb9f6ec57e420, 12, hxc_l_color);
  int32_t hxc_l_tmp_record_field_load_result_n38 = hxc_l_metrics.hxc_drawCalls;
  int32_t hxc_l_tmp_record_field_load_result_n39 = hxc_l_panel.hxc_x;
  hxc_caxecraft_app_HudDigits_drawNumber(hxc_l_tmp_record_field_load_result_n38, hxc_i32_add_wrapping(hxc_l_tmp_record_field_load_result_n39, 214), hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 7), 5, (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 });
  int32_t hxc_l_x_ha12dade35c75 = hxc_i32_add_wrapping(hxc_l_panel.hxc_x, 10);
  int32_t hxc_l_y_hf921f6889f01 = hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 32);
  hxc_string hxc_l_tmp_instance_call_result_n44 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_locale, (hxc_string){ (const uint8_t *)"debug_frame", 11, true, NULL });
  hxc_string hxc_l_tmp_instance_call_argument_0_owner_n26 = hxc_l_tmp_instance_call_result_n44;
  hxc_string hxc_l_tmp_instance_call_argument_0_borrow_result_n45 = hxc_l_tmp_instance_call_argument_0_owner_n26;
  int32_t hxc_l_tmp_load_result_n46 = hxc_l_x_ha12dade35c75;
  hxc_caxecraft_app_UiText_draw(hxc_l_ui, hxc_l_tmp_instance_call_argument_0_borrow_result_n45, hxc_l_tmp_load_result_n46, hxc_l_y_hf921f6889f01, 12, hxc_l_color);
  int32_t hxc_l_tmp_record_field_load_result_n48 = hxc_l_metrics.hxc_renderedFrames;
  int32_t hxc_l_tmp_record_field_load_result_n49 = hxc_l_panel.hxc_x;
  hxc_caxecraft_app_HudDigits_drawNumber(hxc_l_tmp_record_field_load_result_n48, hxc_i32_add_wrapping(hxc_l_tmp_record_field_load_result_n49, 62), hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 31), 6, hxc_l_color);
  int32_t hxc_l_x_h8fb5bda9f0f5 = hxc_i32_add_wrapping(hxc_l_panel.hxc_x, 164);
  int32_t hxc_l_y_h6883a3fce3f9 = hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 32);
  hxc_string hxc_l_tmp_instance_call_result_n53 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_locale, (hxc_string){ (const uint8_t *)"debug_tick", 10, true, NULL });
  hxc_string hxc_l_tmp_instance_call_argument_0_owner_n29 = hxc_l_tmp_instance_call_result_n53;
  hxc_string hxc_l_tmp_instance_call_argument_0_borrow_result_n54 = hxc_l_tmp_instance_call_argument_0_owner_n29;
  int32_t hxc_l_tmp_load_result_n55 = hxc_l_x_h8fb5bda9f0f5;
  hxc_caxecraft_app_UiText_draw(hxc_l_ui, hxc_l_tmp_instance_call_argument_0_borrow_result_n54, hxc_l_tmp_load_result_n55, hxc_l_y_h6883a3fce3f9, 12, hxc_l_color);
  int32_t hxc_l_tmp_record_field_load_result_n57 = hxc_l_metrics.hxc_completedTicks;
  int32_t hxc_l_tmp_record_field_load_result_n58 = hxc_l_panel.hxc_x;
  hxc_caxecraft_app_HudDigits_drawNumber(hxc_l_tmp_record_field_load_result_n57, hxc_i32_add_wrapping(hxc_l_tmp_record_field_load_result_n58, 206), hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 31), 6, hxc_l_color);
  if (hxc_string_release(&hxc_l_tmp_instance_call_argument_0_owner_n29) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_string_release(&hxc_l_tmp_instance_call_argument_0_owner_n26) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_string_release(&hxc_l_tmp_instance_call_argument_0_owner_n23) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_string_release(&hxc_l_tmp_instance_call_argument_0_owner_n20) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return;
}

void hxc_caxecraft_app_CaxecraftApp_drawEnemy(struct hxc_caxecraft_app_RuntimeTextureAtlasCatalog *hxc_l_runtimeTextures, struct hxc_caxecraft_app_EnemyObservation hxc_l_observed)
{
  const void *volatile hxc_l_gc_roots[1] = { NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_runtimeTextures;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 1, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  struct hxc_caxecraft_domain_Character hxc_l_enemy = hxc_l_observed.hxc_character;
  enum hxc_caxecraft_domain_ActorControllerPhase hxc_l_enemyPhase = hxc_l_observed.hxc_phase;
  hxc_string hxc_l_enemyAsset = hxc_l_observed.hxc_presentationAsset;
  if (hxc_string_retain(hxc_l_enemyAsset) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_enemyCell = hxc_l_observed.hxc_presentationCellIndex;
  if (hxc_l_enemy.hxc_vitals.hxc_health > 0)
  {
    int32_t hxc_l_phaseCell = { 0 };
    switch (hxc_l_enemyPhase) {
      case hxc_caxecraft_domain_ActorControllerPhase_Roaring:
        {
          hxc_l_phaseCell = hxc_i32_add_wrapping(hxc_l_enemyCell, 4);
          break;
        }
      case hxc_caxecraft_domain_ActorControllerPhase_Charging:
        {
          hxc_l_phaseCell = hxc_i32_add_wrapping(hxc_l_enemyCell, 5);
          break;
        }
      case hxc_caxecraft_domain_ActorControllerPhase_TailSweep:
        {
          hxc_l_phaseCell = hxc_i32_add_wrapping(hxc_l_enemyCell, 6);
          break;
        }
      case hxc_caxecraft_domain_ActorControllerPhase_Stunned:
        {
          hxc_l_phaseCell = hxc_i32_add_wrapping(hxc_l_enemyCell, 7);
          break;
        }
      default:
        {
          hxc_l_phaseCell = hxc_l_enemyCell;
          break;
        }
    }
    double hxc_l_y_h8dd3fb70298a = hxc_l_enemy.hxc_body.hxc_y;
    double hxc_l_z_h15fcd7468a62 = hxc_l_enemy.hxc_body.hxc_z;
    double hxc_l_tmp_record_field_load_result_n13 = hxc_l_enemy.hxc_body.hxc_x;
    double hxc_l_tmp_load_result_n14 = hxc_l_y_h8dd3fb70298a;
    struct Vector3 hxc_l_foot = (struct Vector3){ .x = (float)hxc_l_tmp_record_field_load_result_n13, .y = (float)hxc_l_tmp_load_result_n14, .z = (float)hxc_l_z_h15fcd7468a62 };
    if (hxc_l_runtimeTextures == NULL)
    {
      abort();
    }
    hxc_string hxc_l_tmp_load_result_n17 = hxc_l_enemyAsset;
    int32_t hxc_l_tmp_load_result_n18 = hxc_l_enemyCell;
    int32_t hxc_l_tmp_load_result_n19 = hxc_l_phaseCell;
    bool hxc_l_tmp_instance_call_result_n22 = hxc_caxecraft_app_RuntimeTextureAtlasCatalog_drawActor(hxc_l_runtimeTextures, hxc_l_tmp_load_result_n17, hxc_l_tmp_load_result_n18, hxc_l_tmp_load_result_n19, hxc_l_foot, hxc_l_observed.hxc_standingHeight);
    if (!hxc_l_tmp_instance_call_result_n22)
    {
      bool hxc_l_largeEncounter = hxc_l_observed.hxc_standingHeight > 1.52;
      bool hxc_l_tmp_load_result_n24 = hxc_l_largeEncounter;
      double hxc_l_tmp_conditional_result_n12 = 0.0;
      if (hxc_l_tmp_load_result_n24)
      {
        hxc_l_tmp_conditional_result_n12 = 1.8;
      }
      else
      {
        hxc_l_tmp_conditional_result_n12 = 0.70;
      }
      double hxc_l_fallbackWidth = hxc_l_tmp_conditional_result_n12;
      bool hxc_l_tmp_load_result_n26 = hxc_l_largeEncounter;
      double hxc_l_tmp_conditional_result_n14 = 0.0;
      if (hxc_l_tmp_load_result_n26)
      {
        hxc_l_tmp_conditional_result_n14 = 1.8;
      }
      else
      {
        hxc_l_tmp_conditional_result_n14 = 0.54;
      }
      double hxc_l_fallbackHeight = hxc_l_tmp_conditional_result_n14;
      double hxc_l_tmp_record_field_load_result_n28 = hxc_l_enemy.hxc_body.hxc_y;
      double hxc_l_y_h80ddec8ab4fb = hxc_l_tmp_record_field_load_result_n28 + hxc_l_fallbackHeight * 0.5;
      double hxc_l_z_hd3119331436d = hxc_l_enemy.hxc_body.hxc_z;
      double hxc_l_tmp_record_field_load_result_n31 = hxc_l_enemy.hxc_body.hxc_x;
      double hxc_l_tmp_load_result_n32 = hxc_l_y_h80ddec8ab4fb;
      double hxc_l_tmp_load_result_n33 = hxc_l_z_hd3119331436d;
      double hxc_l_tmp_load_result_n35 = hxc_l_fallbackWidth;
      double hxc_l_tmp_load_result_n36 = hxc_l_fallbackHeight;
      DrawCube((struct Vector3){ .x = (float)hxc_l_tmp_record_field_load_result_n31, .y = (float)hxc_l_tmp_load_result_n32, .z = (float)hxc_l_tmp_load_result_n33 }, (float)hxc_l_tmp_load_result_n35, (float)hxc_l_tmp_load_result_n36, (float)hxc_l_fallbackWidth, (struct Color){ .r = 218, .g = 65, .b = 72, .a = 255 });
      double hxc_l_y_h3888ce15a8fa = hxc_l_enemy.hxc_body.hxc_y + 0.66;
      double hxc_l_z_h9ae0df64b344 = hxc_l_enemy.hxc_body.hxc_z;
      double hxc_l_tmp_record_field_load_result_n41 = hxc_l_enemy.hxc_body.hxc_x;
      double hxc_l_tmp_load_result_n42 = hxc_l_y_h3888ce15a8fa;
      DrawCube((struct Vector3){ .x = (float)hxc_l_tmp_record_field_load_result_n41, .y = (float)hxc_l_tmp_load_result_n42, .z = (float)hxc_l_z_h9ae0df64b344 }, (float)0.50, (float)0.34, (float)0.50, (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 });
    }
    enum hxc_caxecraft_domain_ActorControllerPhase hxc_l_tmp_load_result_n46 = hxc_l_enemyPhase;
    bool hxc_l_tmp_short_circuit_result_n19 = hxc_l_tmp_load_result_n46 == hxc_caxecraft_domain_ActorControllerPhase_Windup;
    if (!(hxc_l_tmp_load_result_n46 == hxc_caxecraft_domain_ActorControllerPhase_Windup))
    {
      hxc_l_tmp_short_circuit_result_n19 = hxc_l_enemyPhase == hxc_caxecraft_domain_ActorControllerPhase_Roaring;
    }
    bool hxc_l_tmp_short_circuit_load_result_n50 = hxc_l_tmp_short_circuit_result_n19;
    bool hxc_l_tmp_short_circuit_result_n20 = hxc_l_tmp_short_circuit_load_result_n50;
    if (!hxc_l_tmp_short_circuit_load_result_n50)
    {
      hxc_l_tmp_short_circuit_result_n20 = hxc_l_enemyPhase == hxc_caxecraft_domain_ActorControllerPhase_TailSweep;
    }
    if (hxc_l_tmp_short_circuit_result_n20)
    {
      double hxc_l_y_h03083190f0ed = hxc_l_enemy.hxc_body.hxc_y + 1.02;
      double hxc_l_z_hb8715051cead = hxc_l_enemy.hxc_body.hxc_z;
      double hxc_l_tmp_record_field_load_result_n56 = hxc_l_enemy.hxc_body.hxc_x;
      double hxc_l_tmp_load_result_n57 = hxc_l_y_h03083190f0ed;
      DrawCube((struct Vector3){ .x = (float)hxc_l_tmp_record_field_load_result_n56, .y = (float)hxc_l_tmp_load_result_n57, .z = (float)hxc_l_z_hb8715051cead }, (float)0.20, (float)0.20, (float)0.20, (struct Color){ .r = 218, .g = 65, .b = 72, .a = 255 });
    }
  }
  if (hxc_string_release(&hxc_l_enemyAsset) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return;
}

void hxc_caxecraft_app_CaxecraftApp_drawEnemyAlert(struct hxc_caxecraft_app_UiText *hxc_l_ui, struct hxc_caxecraft_app_HudView hxc_l_view, struct hxc_caxecraft_app_HudLayout hxc_l_layout, struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_uiCatalog, int32_t hxc_l_locale, struct Color hxc_l_color)
{
  const void *volatile hxc_l_gc_roots[4] = { NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_ui;
  hxc_l_gc_roots[1] = (const void *)hxc_l_view.hxc_presentation;
  hxc_l_gc_roots[2] = (const void *)hxc_l_uiCatalog;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 4, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_words = { 0 };
  hxc_string hxc_l_goalSign = hxc_l_view.hxc_feedback.hxc_goalSign;
  if (hxc_string_retain(hxc_l_goalSign) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_record_field_project_n2 = hxc_l_view.hxc_enemyAlertText;
  if (hxc_l_tmp_record_field_project_n2.data == NULL)
  {
    abort();
  }
  int32_t hxc_l_tmp_string_length_result_n3;
  if (hxc_string_haxe_length(hxc_l_tmp_record_field_project_n2, &hxc_l_tmp_string_length_result_n3) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_conditional_managed_result_n8 = { 0 };
  if (hxc_l_tmp_string_length_result_n3 > 0)
  {
    hxc_l_tmp_conditional_managed_result_n8 = hxc_l_view.hxc_enemyAlertText;
    if (hxc_string_retain(hxc_l_tmp_conditional_managed_result_n8) != HXC_STATUS_OK)
    {
      abort();
    }
  }
  else
  {
    bool hxc_l_tmp_string_null_equality_result_n9 = hxc_l_goalSign.data != NULL;
    bool hxc_l_tmp_string_null_equality_result_result_n6 = hxc_l_tmp_string_null_equality_result_n9;
    hxc_string hxc_l_tmp_conditional_managed_result_n10 = { 0 };
    if (hxc_l_tmp_string_null_equality_result_result_n6)
    {
      if (hxc_l_uiCatalog == NULL)
      {
        abort();
      }
      hxc_string hxc_l_tmp_instance_call_result_n8 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_locale, hxc_l_goalSign);
      hxc_l_tmp_conditional_managed_result_n10 = hxc_l_tmp_instance_call_result_n8;
    }
    else
    {
      hxc_l_tmp_conditional_managed_result_n10 = (hxc_string){ (const uint8_t *)"", 0, true, NULL };
      if (hxc_string_retain(hxc_l_tmp_conditional_managed_result_n10) != HXC_STATUS_OK)
      {
        abort();
      }
    }
    hxc_string hxc_l_tmp_conditional_managed_move_result_n9 = hxc_l_tmp_conditional_managed_result_n10;
    hxc_l_tmp_conditional_managed_result_n8 = hxc_l_tmp_conditional_managed_move_result_n9;
  }
  hxc_string hxc_l_tmp_conditional_managed_move_result_n10 = hxc_l_tmp_conditional_managed_result_n8;
  hxc_l_words = hxc_l_tmp_conditional_managed_move_result_n10;
  hxc_string hxc_l_tmp_load_result_n11 = hxc_l_words;
  if (hxc_l_tmp_load_result_n11.data == NULL)
  {
    abort();
  }
  int32_t hxc_l_tmp_string_length_result_n12;
  if (hxc_string_haxe_length(hxc_l_tmp_load_result_n11, &hxc_l_tmp_string_length_result_n12) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_l_tmp_string_length_result_n12 == 0)
  {
    if (hxc_string_release(&hxc_l_words) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_goalSign) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return;
  }
  struct Color hxc_l_border = { 0 };
  switch (hxc_l_view.hxc_enemyAlert) {
    case hxc_caxecraft_app_EnemyAlert_WindingUp:
    case hxc_caxecraft_app_EnemyAlert_Attacking:
      {
        hxc_string hxc_l_tmp_record_field_project_n14 = hxc_l_view.hxc_enemyAlertText;
        if (hxc_l_tmp_record_field_project_n14.data == NULL)
        {
          abort();
        }
        int32_t hxc_l_tmp_string_length_result_n15;
        if (hxc_string_haxe_length(hxc_l_tmp_record_field_project_n14, &hxc_l_tmp_string_length_result_n15) != HXC_STATUS_OK)
        {
          abort();
        }
        struct Color hxc_l_tmp_conditional_result_n12 = { 0 };
        if (hxc_l_tmp_string_length_result_n15 > 0)
        {
          hxc_l_tmp_conditional_result_n12 = (struct Color){ .r = 218, .g = 65, .b = 72, .a = 255 };
        }
        else
        {
          hxc_l_tmp_conditional_result_n12 = (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 };
        }
        hxc_l_border = hxc_l_tmp_conditional_result_n12;
        break;
      }
    default:
      {
        hxc_l_border = (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 };
        break;
      }
  }
  struct hxc_caxecraft_app_UiText *hxc_l_tmp_static_call_argument_0_n13 = hxc_l_ui;
  struct hxc_caxecraft_app_HudRectangle hxc_l_tmp_static_call_argument_1_n14 = hxc_l_layout.hxc_alert;
  hxc_string hxc_l_tmp_static_call_argument_2_n15 = hxc_l_words;
  int32_t hxc_l_tmp_conditional_result_n16 = 0;
  if (hxc_l_layout.hxc_compact)
  {
    hxc_l_tmp_conditional_result_n16 = 13;
  }
  else
  {
    hxc_l_tmp_conditional_result_n16 = 15;
  }
  int32_t hxc_l_tmp_conditional_load_result_n23 = hxc_l_tmp_conditional_result_n16;
  struct Color hxc_l_tmp_load_result_n24 = hxc_l_border;
  struct hxc_caxecraft_app_UiText *hxc_l_tmp_static_call_argument_0_load_result_n25 = hxc_l_tmp_static_call_argument_0_n13;
  hxc_l_gc_roots[3] = (const void *)hxc_l_tmp_static_call_argument_0_load_result_n25;
  struct hxc_caxecraft_app_HudRectangle hxc_l_tmp_static_call_argument_1_load_result_n26 = hxc_l_tmp_static_call_argument_1_n14;
  hxc_caxecraft_app_CaxecraftApp_drawNoticePanel(hxc_l_tmp_static_call_argument_0_load_result_n25, hxc_l_tmp_static_call_argument_1_load_result_n26, hxc_l_tmp_static_call_argument_2_n15, hxc_l_tmp_conditional_load_result_n23, hxc_l_color, hxc_l_tmp_load_result_n24);
  if (hxc_string_release(&hxc_l_words) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_string_release(&hxc_l_goalSign) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return;
}

void hxc_caxecraft_app_CaxecraftApp_drawHealth(struct hxc_caxecraft_domain_VitalsState hxc_l_vitals, struct Texture hxc_l_hudTexture, bool hxc_l_hudTextureReady, struct hxc_caxecraft_app_HudLayout hxc_l_layout)
{
  int32_t hxc_l_heart = 0;
  while (1)
  {
    if (!(hxc_l_heart < 3))
    {
      break;
    }
    int32_t hxc_l_x = hxc_i32_add_wrapping(hxc_l_layout.hxc_health.hxc_x, hxc_i32_multiply_wrapping(hxc_l_heart, hxc_i32_add_wrapping(hxc_l_layout.hxc_heartSize, hxc_l_layout.hxc_heartGap)));
    int32_t hxc_l_points = hxc_i32_subtract_wrapping(hxc_l_vitals.hxc_health, hxc_i32_multiply_wrapping(hxc_l_heart, 2));
    if (hxc_l_hudTextureReady)
    {
      if (hxc_l_points >= 2)
      {
        hxc_caxecraft_app_CaxecraftAtlas_drawHudGlyph(hxc_l_hudTexture, hxc_caxecraft_app_HudGlyph_HealthFull, hxc_l_x, hxc_l_layout.hxc_health.hxc_y, hxc_l_layout.hxc_heartSize);
      }
      else
      {
        if (hxc_l_points == 1)
        {
          hxc_caxecraft_app_CaxecraftAtlas_drawHudGlyph(hxc_l_hudTexture, hxc_caxecraft_app_HudGlyph_HealthHalf, hxc_l_x, hxc_l_layout.hxc_health.hxc_y, hxc_l_layout.hxc_heartSize);
        }
        else
        {
          hxc_caxecraft_app_CaxecraftAtlas_drawHudGlyph(hxc_l_hudTexture, hxc_caxecraft_app_HudGlyph_HealthEmpty, hxc_l_x, hxc_l_layout.hxc_health.hxc_y, hxc_l_layout.hxc_heartSize);
        }
      }
    }
    else
    {
      if (hxc_l_points > 0)
      {
        int32_t hxc_l_y_he8e6e2682612 = hxc_i32_add_wrapping(hxc_l_layout.hxc_health.hxc_y, 4);
        int32_t hxc_l_width_h9770ef3072d2 = hxc_i32_subtract_wrapping(hxc_l_layout.hxc_heartSize, 8);
        int32_t hxc_l_height_he87dd2a6a356 = hxc_i32_subtract_wrapping(hxc_l_layout.hxc_heartSize, 12);
        struct Color hxc_l_this1_h7e8f3b772d72 = (struct Color){ .r = 218, .g = 65, .b = 72, .a = 255 };
        int32_t hxc_l_tmp_load_result_n31 = hxc_l_x;
        int32_t hxc_l_tmp_load_result_n32 = hxc_l_y_he8e6e2682612;
        int32_t hxc_l_tmp_load_result_n33 = hxc_l_width_h9770ef3072d2;
        int32_t hxc_l_tmp_load_result_n34 = hxc_l_height_he87dd2a6a356;
        DrawRectangle((int32_t)hxc_l_tmp_load_result_n31, (int32_t)hxc_l_tmp_load_result_n32, (int32_t)hxc_l_tmp_load_result_n33, (int32_t)hxc_l_tmp_load_result_n34, hxc_l_this1_h7e8f3b772d72);
      }
      else
      {
        int32_t hxc_l_y_h41da201135b8 = hxc_i32_add_wrapping(hxc_l_layout.hxc_health.hxc_y, 4);
        int32_t hxc_l_width_h9806806bf2d7 = hxc_i32_subtract_wrapping(hxc_l_layout.hxc_heartSize, 8);
        int32_t hxc_l_height_h71b4808f837b = hxc_i32_subtract_wrapping(hxc_l_layout.hxc_heartSize, 12);
        struct Color hxc_l_this1_h0a057ba098c9 = (struct Color){ .r = 228, .g = 239, .b = 227, .a = 255 };
        int32_t hxc_l_tmp_load_result_n41 = hxc_l_x;
        int32_t hxc_l_tmp_load_result_n42 = hxc_l_y_h41da201135b8;
        int32_t hxc_l_tmp_load_result_n43 = hxc_l_width_h9806806bf2d7;
        int32_t hxc_l_tmp_load_result_n44 = hxc_l_height_h71b4808f837b;
        DrawRectangleLines((int32_t)hxc_l_tmp_load_result_n41, (int32_t)hxc_l_tmp_load_result_n42, (int32_t)hxc_l_tmp_load_result_n43, (int32_t)hxc_l_tmp_load_result_n44, hxc_l_this1_h0a057ba098c9);
      }
    }
    hxc_l_heart = hxc_i32_add_wrapping(hxc_l_heart, 1);
  }
  return;
}

void hxc_caxecraft_app_CaxecraftApp_drawHotbar(struct hxc_caxecraft_gameplay_InventoryState hxc_l_inventory, struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_contentRegistry, struct Texture hxc_l_hudTexture, bool hxc_l_hudTextureReady, struct Texture hxc_l_itemTexture, bool hxc_l_itemTextureReady, struct Texture hxc_l_adventureItemTexture, bool hxc_l_adventureItemTextureReady, struct hxc_caxecraft_app_RuntimeTextureAtlasCatalog *hxc_l_runtimeTextures, struct hxc_caxecraft_app_HudLayout hxc_l_layout)
{
  const void *volatile hxc_l_gc_roots[2] = { NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_contentRegistry;
  hxc_l_gc_roots[1] = (const void *)hxc_l_runtimeTextures;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 2, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_item = { 0 };
  int32_t hxc_l_slotSize = hxc_l_layout.hxc_slotSize;
  int32_t hxc_l_gap = hxc_l_layout.hxc_slotGap;
  int32_t hxc_l_startX = hxc_l_layout.hxc_hotbar.hxc_x;
  int32_t hxc_l_y = hxc_l_layout.hxc_hotbar.hxc_y;
  int32_t hxc_l_slot = 0;
  while (1)
  {
    if (!(hxc_l_slot < 9))
    {
      break;
    }
    int32_t hxc_l_tmp_load_result_n7 = hxc_l_startX;
    int32_t hxc_l_tmp_load_result_n8 = hxc_l_slot;
    int32_t hxc_l_tmp_load_result_n9 = hxc_l_slotSize;
    int32_t hxc_l_x = hxc_i32_add_wrapping(hxc_l_tmp_load_result_n7, hxc_i32_multiply_wrapping(hxc_l_tmp_load_result_n8, hxc_i32_add_wrapping(hxc_l_tmp_load_result_n9, hxc_l_gap)));
    if (hxc_l_hudTextureReady)
    {
      if (hxc_l_slot == hxc_l_inventory.hxc_selected)
      {
        int32_t hxc_l_tmp_load_result_n14 = hxc_l_x;
        int32_t hxc_l_tmp_load_result_n15 = hxc_l_y;
        hxc_caxecraft_app_CaxecraftAtlas_drawHotbarFrame(hxc_l_hudTexture, hxc_caxecraft_app_HotbarFrame_Selected, hxc_l_tmp_load_result_n14, hxc_l_tmp_load_result_n15, hxc_l_slotSize);
      }
      else
      {
        int32_t hxc_l_tmp_load_result_n18 = hxc_l_x;
        int32_t hxc_l_tmp_load_result_n19 = hxc_l_y;
        hxc_caxecraft_app_CaxecraftAtlas_drawHotbarFrame(hxc_l_hudTexture, hxc_caxecraft_app_HotbarFrame_Normal, hxc_l_tmp_load_result_n18, hxc_l_tmp_load_result_n19, hxc_l_slotSize);
      }
    }
    else
    {
      struct Color hxc_l_this1 = (struct Color){ .r = 15, .g = 27, .b = 39, .a = 220 };
      int32_t hxc_l_tmp_load_result_n22 = hxc_l_x;
      int32_t hxc_l_tmp_load_result_n23 = hxc_l_y;
      int32_t hxc_l_tmp_load_result_n24 = hxc_l_slotSize;
      int32_t hxc_l_tmp_load_result_n25 = hxc_l_slotSize;
      DrawRectangle((int32_t)hxc_l_tmp_load_result_n22, (int32_t)hxc_l_tmp_load_result_n23, (int32_t)hxc_l_tmp_load_result_n24, (int32_t)hxc_l_tmp_load_result_n25, hxc_l_this1);
      int32_t hxc_l_tmp_load_result_n27 = hxc_l_slot;
      struct Color hxc_l_tmp_conditional_result_n18 = { 0 };
      if (hxc_l_tmp_load_result_n27 == hxc_l_inventory.hxc_selected)
      {
        hxc_l_tmp_conditional_result_n18 = (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 };
      }
      else
      {
        hxc_l_tmp_conditional_result_n18 = (struct Color){ .r = 228, .g = 239, .b = 227, .a = 255 };
      }
      struct Color hxc_l_color = hxc_l_tmp_conditional_result_n18;
      int32_t hxc_l_tmp_load_result_n32 = hxc_l_x;
      int32_t hxc_l_tmp_load_result_n33 = hxc_l_y;
      int32_t hxc_l_tmp_load_result_n34 = hxc_l_slotSize;
      int32_t hxc_l_tmp_load_result_n35 = hxc_l_slotSize;
      DrawRectangleLines((int32_t)hxc_l_tmp_load_result_n32, (int32_t)hxc_l_tmp_load_result_n33, (int32_t)hxc_l_tmp_load_result_n34, (int32_t)hxc_l_tmp_load_result_n35, hxc_l_color);
    }
    struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_tmp_call_result_n38 = hxc_caxecraft_gameplay_Inventory_itemAt(hxc_l_inventory, hxc_l_slot);
    hxc_l_item = hxc_l_tmp_call_result_n38;
    if (hxc_l_item.hxc_has_value)
    {
      if (hxc_l_contentRegistry == NULL)
      {
        abort();
      }
      struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_tmp_load_result_n40 = hxc_l_item;
      if (!hxc_l_tmp_load_result_n40.hxc_has_value)
      {
        abort();
      }
      int32_t hxc_l_tmp_instance_call_result_n43 = hxc_caxecraft_content_RuntimeContentRegistry_itemStorageCode(hxc_l_contentRegistry, hxc_l_tmp_load_result_n40.hxc_value.hxc_id);
      int32_t hxc_l_tmp_load_result_n44 = hxc_l_x;
      int32_t hxc_l_tmp_load_result_n45 = hxc_l_y;
      hxc_caxecraft_app_AuthoredItemRenderer_drawItemIcon(hxc_l_contentRegistry, hxc_l_tmp_instance_call_result_n43, hxc_l_itemTexture, hxc_l_itemTextureReady, hxc_l_adventureItemTexture, hxc_l_adventureItemTextureReady, hxc_l_runtimeTextures, hxc_i32_add_wrapping(hxc_l_tmp_load_result_n44, 6), hxc_i32_add_wrapping(hxc_l_tmp_load_result_n45, 4), hxc_i32_subtract_wrapping(hxc_l_slotSize, 12));
      int32_t hxc_l_tmp_call_result_n48 = hxc_caxecraft_gameplay_Inventory_countAt(hxc_l_inventory, hxc_l_slot);
      int32_t hxc_l_tmp_load_result_n49 = hxc_l_x;
      int32_t hxc_l_tmp_load_result_n50 = hxc_l_slotSize;
      int32_t hxc_l_tmp_load_result_n51 = hxc_l_y;
      hxc_caxecraft_app_HudDigits_drawNumber(hxc_l_tmp_call_result_n48, hxc_i32_subtract_wrapping(hxc_i32_add_wrapping(hxc_l_tmp_load_result_n49, hxc_l_tmp_load_result_n50), 25), hxc_i32_subtract_wrapping(hxc_i32_add_wrapping(hxc_l_tmp_load_result_n51, hxc_l_slotSize), 20), 2, (struct Color){ .r = 228, .g = 239, .b = 227, .a = 255 });
    }
    hxc_l_slot = hxc_i32_add_wrapping(hxc_l_slot, 1);
    hxc_optional_455d283d_destroy(&hxc_l_item);
  }
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return;
}

void hxc_caxecraft_app_CaxecraftApp_drawHud(struct hxc_caxecraft_app_UiText *hxc_l_ui, struct hxc_caxecraft_app_HudView hxc_l_view, struct hxc_caxecraft_app_HudResources hxc_l_resources, struct hxc_caxecraft_app_RuntimeTextureAtlasCatalog *hxc_l_runtimeTextures, struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_contentRegistry, struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_uiCatalog)
{
  const void *volatile hxc_l_gc_roots[8] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_ui;
  hxc_l_gc_roots[1] = (const void *)hxc_l_view.hxc_presentation;
  hxc_l_gc_roots[2] = (const void *)hxc_l_runtimeTextures;
  hxc_l_gc_roots[3] = (const void *)hxc_l_contentRegistry;
  hxc_l_gc_roots[4] = (const void *)hxc_l_uiCatalog;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 8, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  bool hxc_l_paused = hxc_l_view.hxc_paused;
  int32_t hxc_l_mode = hxc_l_view.hxc_mode;
  int32_t hxc_l_locale = hxc_l_view.hxc_locale;
  struct hxc_caxecraft_gameplay_InventoryState hxc_l_inventory = hxc_l_view.hxc_inventory;
  if (hxc_record_87f21908_retain(&hxc_l_inventory) != HXC_STATUS_OK)
  {
    abort();
  }
  struct hxc_optional_caxecraft_app_ConversationState hxc_l_conversation = hxc_l_view.hxc_conversation;
  struct hxc_caxecraft_domain_VitalsState hxc_l_vitals = hxc_l_view.hxc_character.hxc_vitals;
  struct Texture hxc_l_hudTexture = hxc_l_resources.hxc_hudTexture;
  bool hxc_l_hudTextureReady = hxc_l_resources.hxc_hudTextureReady;
  struct Texture hxc_l_itemTexture = hxc_l_resources.hxc_itemTexture;
  bool hxc_l_itemTextureReady = hxc_l_resources.hxc_itemTextureReady;
  struct Texture hxc_l_adventureItemTexture = hxc_l_resources.hxc_adventureItemTexture;
  bool hxc_l_adventureItemTextureReady = hxc_l_resources.hxc_adventureItemTextureReady;
  int32_t hxc_l_aquaticEquipmentCode = hxc_l_view.hxc_character.hxc_aquaticEquipmentCode;
  bool hxc_l_headSubmerged = hxc_l_view.hxc_character.hxc_headSubmerged;
  int32_t hxc_l_breathTicks = hxc_l_view.hxc_character.hxc_breathTicks;
  int32_t hxc_l_maximumBreathTicks = hxc_l_view.hxc_character.hxc_maximumBreathTicks;
  hxc_l_gc_roots[5] = (const void *)hxc_l_view.hxc_presentation;
  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_presentation = hxc_l_view.hxc_presentation;
  (void)hxc_l_presentation;
  int32_t hxc_l_tmp_native_call_result_n22 = GetScreenWidth();
  int32_t hxc_l_width = (int32_t)hxc_l_tmp_native_call_result_n22;
  int32_t hxc_l_tmp_native_call_result_n23 = GetScreenHeight();
  int32_t hxc_l_height = (int32_t)hxc_l_tmp_native_call_result_n23;
  int32_t hxc_l_centerX = hxc_l_width / 2;
  int32_t hxc_l_centerY = hxc_l_height / 2;
  int32_t hxc_l_tmp_load_result_n26 = hxc_l_width;
  struct hxc_caxecraft_app_HudLayout hxc_l_tmp_call_result_n28 = hxc_caxecraft_app_HudLayout_hudLayout(hxc_l_tmp_load_result_n26, hxc_l_height, 9);
  struct hxc_caxecraft_app_HudLayout hxc_l_layout = hxc_l_tmp_call_result_n28;
  struct Color hxc_l_text = (struct Color){ .r = 228, .g = 239, .b = 227, .a = 255 };
  int32_t hxc_l_tmp_record_field_load_result_n30 = hxc_l_vitals.hxc_health;
  bool hxc_l_tmp_load_result_n31 = hxc_l_paused;
  enum hxc_caxecraft_app_HudReplacementState hxc_l_tmp_call_result_n33 = hxc_caxecraft_app_HudLayout_hudReplacementState(hxc_l_tmp_record_field_load_result_n30 <= 0, hxc_l_tmp_load_result_n31, hxc_l_conversation.hxc_has_value);
  switch (hxc_l_tmp_call_result_n33) {
    case hxc_caxecraft_app_HudReplacementState_NormalHud:
      {
        bool hxc_l_tmp_record_field_project_n35 = hxc_l_view.hxc_hit.hxc_hit;
        bool hxc_l_tmp_short_circuit_result_n30 = hxc_l_tmp_record_field_project_n35;
        if (!hxc_l_tmp_record_field_project_n35)
        {
          hxc_l_tmp_short_circuit_result_n30 = hxc_l_view.hxc_interactionPrompt != hxc_caxecraft_app_InteractionPrompt_NoInteractionPrompt;
        }
        bool hxc_l_targetAvailable = hxc_l_tmp_short_circuit_result_n30;
        struct hxc_caxecraft_app_HudLayout hxc_l_tmp_load_result_n39 = hxc_l_layout;
        struct Texture hxc_l_tmp_load_result_n40 = hxc_l_hudTexture;
        bool hxc_l_tmp_load_result_n41 = hxc_l_hudTextureReady;
        int32_t hxc_l_tmp_load_result_n42 = hxc_l_centerX;
        int32_t hxc_l_tmp_load_result_n43 = hxc_l_centerY;
        bool hxc_l_tmp_load_result_n44 = hxc_l_targetAvailable;
        hxc_caxecraft_app_CaxecraftApp_drawCrosshair(hxc_l_tmp_load_result_n39, hxc_l_tmp_load_result_n40, hxc_l_tmp_load_result_n41, hxc_l_tmp_load_result_n42, hxc_l_tmp_load_result_n43, hxc_l_tmp_load_result_n44, hxc_l_text);
        int32_t hxc_l_tmp_load_result_n46 = hxc_l_mode;
        bool hxc_l_tmp_short_circuit_result_n31 = hxc_l_tmp_load_result_n46 == 1;
        if (hxc_l_tmp_load_result_n46 == 1)
        {
          hxc_string hxc_l_tmp_record_field_project_n47 = hxc_l_view.hxc_objectiveTitle;
          if (hxc_l_tmp_record_field_project_n47.data == NULL)
          {
            abort();
          }
          int32_t hxc_l_tmp_string_length_result_n48;
          if (hxc_string_haxe_length(hxc_l_tmp_record_field_project_n47, &hxc_l_tmp_string_length_result_n48) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_l_tmp_short_circuit_result_n31 = hxc_l_tmp_string_length_result_n48 > 0;
        }
        if (hxc_l_tmp_short_circuit_result_n31)
        {
          struct hxc_caxecraft_app_HudLayout hxc_l_tmp_load_result_n50 = hxc_l_layout;
          struct Texture hxc_l_tmp_load_result_n53 = hxc_l_hudTexture;
          bool hxc_l_tmp_load_result_n54 = hxc_l_hudTextureReady;
          hxc_caxecraft_app_CaxecraftApp_drawObjective(hxc_l_ui, hxc_l_tmp_load_result_n50, hxc_l_view.hxc_levelTitle, hxc_l_view.hxc_objectiveTitle, hxc_l_tmp_load_result_n53, hxc_l_tmp_load_result_n54, hxc_l_text);
        }
        struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_load_result_n56 = hxc_l_inventory;
        struct Texture hxc_l_tmp_load_result_n57 = hxc_l_hudTexture;
        bool hxc_l_tmp_load_result_n58 = hxc_l_hudTextureReady;
        struct Texture hxc_l_tmp_load_result_n59 = hxc_l_itemTexture;
        bool hxc_l_tmp_load_result_n60 = hxc_l_itemTextureReady;
        struct Texture hxc_l_tmp_load_result_n61 = hxc_l_adventureItemTexture;
        bool hxc_l_tmp_load_result_n62 = hxc_l_adventureItemTextureReady;
        hxc_caxecraft_app_CaxecraftApp_drawHotbar(hxc_l_tmp_load_result_n56, hxc_l_contentRegistry, hxc_l_tmp_load_result_n57, hxc_l_tmp_load_result_n58, hxc_l_tmp_load_result_n59, hxc_l_tmp_load_result_n60, hxc_l_tmp_load_result_n61, hxc_l_tmp_load_result_n62, hxc_l_runtimeTextures, hxc_l_layout);
        if (hxc_l_view.hxc_character.hxc_flying)
        {
          if (hxc_l_runtimeTextures == NULL)
          {
            abort();
          }
          int32_t hxc_l_tmp_record_field_load_result_n66 = hxc_l_layout.hxc_movementMark.hxc_x;
          int32_t hxc_l_tmp_record_field_load_result_n67 = hxc_l_layout.hxc_movementMark.hxc_y;
          int32_t hxc_l_tmp_record_field_load_result_n68 = hxc_l_layout.hxc_movementMark.hxc_width;
          hxc_caxecraft_app_RuntimeTextureAtlasCatalog_drawCell(hxc_l_runtimeTextures, (hxc_string){ (const uint8_t *)"flying-wing", 11, true, NULL }, 0, hxc_l_tmp_record_field_load_result_n66, hxc_l_tmp_record_field_load_result_n67, hxc_l_tmp_record_field_load_result_n68, hxc_l_layout.hxc_movementMark.hxc_height);
        }
        else
        {
          if (hxc_l_view.hxc_character.hxc_running)
          {
            if (hxc_l_runtimeTextures == NULL)
            {
              abort();
            }
            int32_t hxc_l_tmp_record_field_load_result_n72 = hxc_l_layout.hxc_movementMark.hxc_x;
            int32_t hxc_l_tmp_record_field_load_result_n73 = hxc_l_layout.hxc_movementMark.hxc_y;
            int32_t hxc_l_tmp_record_field_load_result_n74 = hxc_l_layout.hxc_movementMark.hxc_width;
            hxc_caxecraft_app_RuntimeTextureAtlasCatalog_drawCell(hxc_l_runtimeTextures, (hxc_string){ (const uint8_t *)"running-boot", 12, true, NULL }, 0, hxc_l_tmp_record_field_load_result_n72, hxc_l_tmp_record_field_load_result_n73, hxc_l_tmp_record_field_load_result_n74, hxc_l_layout.hxc_movementMark.hxc_height);
          }
        }
        struct hxc_caxecraft_domain_VitalsState hxc_l_tmp_load_result_n76 = hxc_l_vitals;
        struct Texture hxc_l_tmp_load_result_n77 = hxc_l_hudTexture;
        bool hxc_l_tmp_load_result_n78 = hxc_l_hudTextureReady;
        hxc_caxecraft_app_CaxecraftApp_drawHealth(hxc_l_tmp_load_result_n76, hxc_l_tmp_load_result_n77, hxc_l_tmp_load_result_n78, hxc_l_layout);
        if (hxc_l_aquaticEquipmentCode >= 0)
        {
          int32_t hxc_l_tmp_load_result_n81 = hxc_l_aquaticEquipmentCode;
          struct Texture hxc_l_tmp_load_result_n82 = hxc_l_itemTexture;
          bool hxc_l_tmp_load_result_n83 = hxc_l_itemTextureReady;
          struct Texture hxc_l_tmp_load_result_n84 = hxc_l_adventureItemTexture;
          bool hxc_l_tmp_load_result_n85 = hxc_l_adventureItemTextureReady;
          int32_t hxc_l_tmp_record_field_load_result_n86 = hxc_l_layout.hxc_equipment.hxc_x;
          int32_t hxc_l_tmp_record_field_load_result_n87 = hxc_l_layout.hxc_equipment.hxc_y;
          hxc_caxecraft_app_AuthoredItemRenderer_drawItemIcon(hxc_l_contentRegistry, hxc_l_tmp_load_result_n81, hxc_l_tmp_load_result_n82, hxc_l_tmp_load_result_n83, hxc_l_tmp_load_result_n84, hxc_l_tmp_load_result_n85, hxc_l_runtimeTextures, hxc_l_tmp_record_field_load_result_n86, hxc_l_tmp_record_field_load_result_n87, hxc_l_layout.hxc_equipment.hxc_width);
        }
        if (hxc_l_headSubmerged)
        {
          int32_t hxc_l_tmp_load_result_n90 = hxc_l_breathTicks;
          int32_t hxc_l_tmp_load_result_n91 = hxc_l_maximumBreathTicks;
          struct hxc_caxecraft_app_HudLayout hxc_l_tmp_load_result_n92 = hxc_l_layout;
          hxc_caxecraft_app_CaxecraftApp_drawBreath(hxc_l_tmp_load_result_n90, hxc_l_tmp_load_result_n91, hxc_l_tmp_load_result_n92, hxc_l_width);
        }
        struct hxc_caxecraft_app_HudLayout hxc_l_tmp_load_result_n94 = hxc_l_layout;
        int32_t hxc_l_tmp_load_result_n95 = hxc_l_locale;
        hxc_caxecraft_app_CaxecraftApp_drawEnemyAlert(hxc_l_ui, hxc_l_view, hxc_l_tmp_load_result_n94, hxc_l_uiCatalog, hxc_l_tmp_load_result_n95, hxc_l_text);
        struct hxc_caxecraft_app_HudLayout hxc_l_tmp_load_result_n97 = hxc_l_layout;
        int32_t hxc_l_tmp_load_result_n98 = hxc_l_locale;
        hxc_caxecraft_app_CaxecraftApp_drawActionNotice(hxc_l_ui, hxc_l_view, hxc_l_tmp_load_result_n97, hxc_l_uiCatalog, hxc_l_tmp_load_result_n98, hxc_l_text);
        struct hxc_caxecraft_app_UiText *hxc_l_tmp_static_call_argument_0_n32 = hxc_l_ui;
        struct hxc_caxecraft_app_HudRectangle hxc_l_tmp_static_call_argument_1_n33 = hxc_l_layout.hxc_problem;
        bool hxc_l_tmp_record_field_load_result_n101 = hxc_l_layout.hxc_compact;
        int32_t hxc_l_tmp_conditional_result_n34 = 0;
        if (hxc_l_tmp_record_field_load_result_n101)
        {
          hxc_l_tmp_conditional_result_n34 = 13;
        }
        else
        {
          hxc_l_tmp_conditional_result_n34 = 18;
        }
        int32_t hxc_l_tmp_conditional_load_result_n102 = hxc_l_tmp_conditional_result_n34;
        struct hxc_caxecraft_app_UiText *hxc_l_tmp_static_call_argument_0_load_result_n105 = hxc_l_tmp_static_call_argument_0_n32;
        hxc_l_gc_roots[6] = (const void *)hxc_l_tmp_static_call_argument_0_load_result_n105;
        hxc_caxecraft_app_CaxecraftApp_drawLevelProblem(hxc_l_tmp_static_call_argument_0_load_result_n105, hxc_l_tmp_static_call_argument_1_n33, hxc_l_tmp_conditional_load_result_n102, hxc_l_view.hxc_feedback.hxc_levelProblem);
        hxc_string hxc_l_tmp_record_field_project_n108 = hxc_l_view.hxc_feedback.hxc_stoppedLevelSign;
        if (hxc_l_tmp_record_field_project_n108.data == NULL)
        {
          abort();
        }
        int32_t hxc_l_tmp_string_length_result_n109;
        if (hxc_string_haxe_length(hxc_l_tmp_record_field_project_n108, &hxc_l_tmp_string_length_result_n109) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_l_tmp_string_length_result_n109 > 0)
        {
          struct hxc_caxecraft_app_UiText *hxc_l_tmp_static_call_argument_0_n35 = hxc_l_ui;
          struct hxc_caxecraft_app_HudRectangle hxc_l_tmp_static_call_argument_1_n36 = hxc_l_layout.hxc_stoppedSign;
          hxc_string hxc_l_tmp_static_call_argument_2_n37 = hxc_l_view.hxc_feedback.hxc_stoppedLevelSign;
          bool hxc_l_tmp_record_field_load_result_n113 = hxc_l_layout.hxc_compact;
          int32_t hxc_l_tmp_conditional_result_n38 = 0;
          if (hxc_l_tmp_record_field_load_result_n113)
          {
            hxc_l_tmp_conditional_result_n38 = 13;
          }
          else
          {
            hxc_l_tmp_conditional_result_n38 = 15;
          }
          int32_t hxc_l_tmp_conditional_load_result_n114 = hxc_l_tmp_conditional_result_n38;
          struct Color hxc_l_tmp_load_result_n115 = hxc_l_text;
          struct hxc_caxecraft_app_UiText *hxc_l_tmp_static_call_argument_0_load_result_n117 = hxc_l_tmp_static_call_argument_0_n35;
          hxc_l_gc_roots[7] = (const void *)hxc_l_tmp_static_call_argument_0_load_result_n117;
          struct hxc_caxecraft_app_HudRectangle hxc_l_tmp_static_call_argument_1_load_result_n118 = hxc_l_tmp_static_call_argument_1_n36;
          hxc_caxecraft_app_CaxecraftApp_drawNoticePanel(hxc_l_tmp_static_call_argument_0_load_result_n117, hxc_l_tmp_static_call_argument_1_load_result_n118, hxc_l_tmp_static_call_argument_2_n37, hxc_l_tmp_conditional_load_result_n114, hxc_l_tmp_load_result_n115, (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 });
        }
        if (hxc_l_view.hxc_debugMetricsVisible)
        {
          struct hxc_caxecraft_app_HudLayout hxc_l_tmp_load_result_n121 = hxc_l_layout;
          int32_t hxc_l_tmp_load_result_n122 = hxc_l_locale;
          hxc_caxecraft_app_CaxecraftApp_drawDiagnostics(hxc_l_ui, hxc_l_view, hxc_l_tmp_load_result_n121, hxc_l_uiCatalog, hxc_l_tmp_load_result_n122, hxc_l_text);
        }
        if (hxc_l_vitals.hxc_safeTicks > 15)
        {
          struct Color hxc_l_this1 = (struct Color){ .r = 218, .g = 65, .b = 72, .a = 255 };
          int32_t hxc_l_tmp_load_result_n126 = hxc_l_width;
          int32_t hxc_l_tmp_load_result_n127 = hxc_l_height;
          DrawRectangleLines((int32_t)4, (int32_t)4, (int32_t)hxc_i32_subtract_wrapping(hxc_l_tmp_load_result_n126, 8), (int32_t)hxc_i32_subtract_wrapping(hxc_l_tmp_load_result_n127, 8), hxc_l_this1);
        }
        break;
      }
    case hxc_caxecraft_app_HudReplacementState_ConversationHud:
      {
        int32_t hxc_l_tmp_load_result_n129 = hxc_l_locale;
        int32_t hxc_l_tmp_load_result_n130 = hxc_l_width;
        int32_t hxc_l_tmp_load_result_n131 = hxc_l_height;
        hxc_caxecraft_app_CaxecraftApp_drawConversation(hxc_l_ui, hxc_l_view, hxc_l_resources, hxc_l_runtimeTextures, hxc_l_uiCatalog, hxc_l_tmp_load_result_n129, hxc_l_tmp_load_result_n130, hxc_l_tmp_load_result_n131, hxc_l_text);
        break;
      }
    case hxc_caxecraft_app_HudReplacementState_PausedHud:
      {
        int32_t hxc_l_tmp_load_result_n133 = hxc_l_width;
        int32_t hxc_l_tmp_load_result_n134 = hxc_l_height;
        hxc_caxecraft_app_CaxecraftApp_drawPause(hxc_l_ui, hxc_l_view, hxc_l_uiCatalog, hxc_l_tmp_load_result_n133, hxc_l_tmp_load_result_n134, hxc_l_text);
        break;
      }
    case hxc_caxecraft_app_HudReplacementState_DefeatedHud:
      {
        int32_t hxc_l_tmp_load_result_n136 = hxc_l_width;
        int32_t hxc_l_tmp_load_result_n137 = hxc_l_height;
        hxc_caxecraft_app_CaxecraftApp_drawDefeat(hxc_l_ui, hxc_l_view, hxc_l_uiCatalog, hxc_l_tmp_load_result_n136, hxc_l_tmp_load_result_n137, hxc_l_text);
        break;
      }
    default:
      {
        abort();
      }
  }
  hxc_record_87f21908_destroy(&hxc_l_inventory);
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return;
}

void hxc_caxecraft_app_CaxecraftApp_drawLevelProblem(struct hxc_caxecraft_app_UiText *hxc_l_ui, struct hxc_caxecraft_app_HudRectangle hxc_l_panel, int32_t hxc_l_fontSize, hxc_string hxc_l_value)
{
  const void *volatile hxc_l_gc_roots[1] = { NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_ui;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 1, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_l_value.data == NULL)
  {
    abort();
  }
  int32_t hxc_l_tmp_string_length_result_n0;
  if (hxc_string_haxe_length(hxc_l_value, &hxc_l_tmp_string_length_result_n0) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_l_tmp_string_length_result_n0 > 0)
  {
    hxc_caxecraft_app_CaxecraftApp_drawNoticePanel(hxc_l_ui, hxc_l_panel, hxc_l_value, hxc_l_fontSize, (struct Color){ .r = 228, .g = 239, .b = 227, .a = 255 }, (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 });
  }
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return;
}

void hxc_caxecraft_app_CaxecraftApp_drawNoticePanel(struct hxc_caxecraft_app_UiText *hxc_l_ui, struct hxc_caxecraft_app_HudRectangle hxc_l_panel, hxc_string hxc_l_value, int32_t hxc_l_fontSize, struct Color hxc_l_color, struct Color hxc_l_border)
{
  const void *volatile hxc_l_gc_roots[1] = { NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_ui;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 1, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_x = hxc_l_panel.hxc_x;
  int32_t hxc_l_y_h613307ae4a2d = hxc_l_panel.hxc_y;
  int32_t hxc_l_width_h658efa9f622f = hxc_l_panel.hxc_width;
  int32_t hxc_l_height_hff8077d7faab = hxc_l_panel.hxc_height;
  struct Color hxc_l_this1 = (struct Color){ .r = 15, .g = 27, .b = 39, .a = 220 };
  int32_t hxc_l_tmp_load_result_n5 = hxc_l_x;
  int32_t hxc_l_tmp_load_result_n6 = hxc_l_y_h613307ae4a2d;
  int32_t hxc_l_tmp_load_result_n7 = hxc_l_width_h658efa9f622f;
  int32_t hxc_l_tmp_load_result_n8 = hxc_l_height_hff8077d7faab;
  DrawRectangle((int32_t)hxc_l_tmp_load_result_n5, (int32_t)hxc_l_tmp_load_result_n6, (int32_t)hxc_l_tmp_load_result_n7, (int32_t)hxc_l_tmp_load_result_n8, hxc_l_this1);
  int32_t hxc_l_y_hc3b109fc1d07 = hxc_l_panel.hxc_y;
  int32_t hxc_l_width_h71f7a58af25e = hxc_l_panel.hxc_width;
  int32_t hxc_l_height_hbb7d7d672333 = hxc_l_panel.hxc_height;
  int32_t hxc_l_tmp_load_result_n14 = hxc_l_y_hc3b109fc1d07;
  int32_t hxc_l_tmp_load_result_n15 = hxc_l_width_h71f7a58af25e;
  DrawRectangleLines((int32_t)hxc_l_panel.hxc_x, (int32_t)hxc_l_tmp_load_result_n14, (int32_t)hxc_l_tmp_load_result_n15, (int32_t)hxc_l_height_hbb7d7d672333, hxc_l_border);
  if (hxc_l_ui == NULL)
  {
    abort();
  }
  struct hxc_caxecraft_app_HudTextBox hxc_l_tmp_call_result_n17 = hxc_caxecraft_app_HudLayout_hudNoticeText(hxc_l_panel, hxc_l_fontSize);
  hxc_caxecraft_app_UiText_drawIn(hxc_l_ui, hxc_l_value, hxc_l_tmp_call_result_n17, hxc_l_color);
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return;
}

void hxc_caxecraft_app_CaxecraftApp_drawObjective(struct hxc_caxecraft_app_UiText *hxc_l_ui, struct hxc_caxecraft_app_HudLayout hxc_l_layout, hxc_string hxc_l_levelLabel, hxc_string hxc_l_objectiveTitle, struct Texture hxc_l_hudTexture, bool hxc_l_hudTextureReady, struct Color hxc_l_color)
{
  const void *volatile hxc_l_gc_roots[1] = { NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_ui;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 1, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  struct hxc_caxecraft_app_HudRectangle hxc_l_panel = hxc_l_layout.hxc_objective;
  int32_t hxc_l_x_h273ef652c5fa = hxc_l_panel.hxc_x;
  int32_t hxc_l_y_hedaf60f6010c = hxc_l_panel.hxc_y;
  int32_t hxc_l_width_hc4575a874642 = hxc_l_panel.hxc_width;
  int32_t hxc_l_height_h82ea0b69f062 = hxc_l_panel.hxc_height;
  struct Color hxc_l_this1_he76b1009b3c1 = (struct Color){ .r = 15, .g = 27, .b = 39, .a = 220 };
  int32_t hxc_l_tmp_load_result_n6 = hxc_l_x_h273ef652c5fa;
  int32_t hxc_l_tmp_load_result_n7 = hxc_l_y_hedaf60f6010c;
  int32_t hxc_l_tmp_load_result_n8 = hxc_l_width_hc4575a874642;
  int32_t hxc_l_tmp_load_result_n9 = hxc_l_height_h82ea0b69f062;
  DrawRectangle((int32_t)hxc_l_tmp_load_result_n6, (int32_t)hxc_l_tmp_load_result_n7, (int32_t)hxc_l_tmp_load_result_n8, (int32_t)hxc_l_tmp_load_result_n9, hxc_l_this1_he76b1009b3c1);
  int32_t hxc_l_x_hdc57c9cf71b8 = hxc_l_panel.hxc_x;
  int32_t hxc_l_y_hb61e3843f9ec = hxc_l_panel.hxc_y;
  int32_t hxc_l_width_hd60b13bb3da8 = hxc_l_panel.hxc_width;
  int32_t hxc_l_height_h217c77434b5e = hxc_l_panel.hxc_height;
  struct Color hxc_l_this1_h7683b3117af3 = (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 };
  int32_t hxc_l_tmp_load_result_n16 = hxc_l_x_hdc57c9cf71b8;
  int32_t hxc_l_tmp_load_result_n17 = hxc_l_y_hb61e3843f9ec;
  int32_t hxc_l_tmp_load_result_n18 = hxc_l_width_hd60b13bb3da8;
  int32_t hxc_l_tmp_load_result_n19 = hxc_l_height_h217c77434b5e;
  DrawRectangleLines((int32_t)hxc_l_tmp_load_result_n16, (int32_t)hxc_l_tmp_load_result_n17, (int32_t)hxc_l_tmp_load_result_n18, (int32_t)hxc_l_tmp_load_result_n19, hxc_l_this1_h7683b3117af3);
  if (hxc_l_hudTextureReady)
  {
    struct Texture hxc_l_tmp_static_call_argument_0_n18 = hxc_l_hudTexture;
    enum hxc_caxecraft_app_HudGlyph hxc_l_tmp_static_call_argument_1_n19 = hxc_caxecraft_app_HudGlyph_QuestMarker;
    int32_t hxc_l_tmp_static_call_argument_2_n20 = hxc_i32_add_wrapping(hxc_l_panel.hxc_x, 9);
    int32_t hxc_l_tmp_static_call_argument_3_n21 = hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 9);
    int32_t hxc_l_tmp_conditional_result_n22 = 0;
    if (hxc_l_layout.hxc_compact)
    {
      hxc_l_tmp_conditional_result_n22 = 34;
    }
    else
    {
      hxc_l_tmp_conditional_result_n22 = 44;
    }
    int32_t hxc_l_tmp_conditional_load_result_n25 = hxc_l_tmp_conditional_result_n22;
    struct Texture hxc_l_tmp_static_call_argument_0_load_result_n26 = hxc_l_tmp_static_call_argument_0_n18;
    enum hxc_caxecraft_app_HudGlyph hxc_l_tmp_static_call_argument_1_load_result_n27 = hxc_l_tmp_static_call_argument_1_n19;
    int32_t hxc_l_tmp_static_call_argument_2_load_result_n28 = hxc_l_tmp_static_call_argument_2_n20;
    hxc_caxecraft_app_CaxecraftAtlas_drawHudGlyph(hxc_l_tmp_static_call_argument_0_load_result_n26, hxc_l_tmp_static_call_argument_1_load_result_n27, hxc_l_tmp_static_call_argument_2_load_result_n28, hxc_l_tmp_static_call_argument_3_n21, hxc_l_tmp_conditional_load_result_n25);
  }
  if (hxc_l_ui == NULL)
  {
    abort();
  }
  struct hxc_caxecraft_app_HudTextBox hxc_l_tmp_call_result_n30 = hxc_caxecraft_app_HudLayout_hudLevelTitleText(hxc_l_layout);
  hxc_caxecraft_app_UiText_drawIn(hxc_l_ui, hxc_l_levelLabel, hxc_l_tmp_call_result_n30, (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 });
  struct hxc_caxecraft_app_HudTextBox hxc_l_tmp_call_result_n32 = hxc_caxecraft_app_HudLayout_hudObjectiveText(hxc_l_layout);
  hxc_caxecraft_app_UiText_drawIn(hxc_l_ui, hxc_l_objectiveTitle, hxc_l_tmp_call_result_n32, hxc_l_color);
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return;
}

void hxc_caxecraft_app_CaxecraftApp_drawPause(struct hxc_caxecraft_app_UiText *hxc_l_ui, struct hxc_caxecraft_app_HudView hxc_l_view, struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_uiCatalog, int32_t hxc_l_width, int32_t hxc_l_height, struct Color hxc_l_color)
{
  const void *volatile hxc_l_gc_roots[3] = { NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_ui;
  hxc_l_gc_roots[1] = (const void *)hxc_l_view.hxc_presentation;
  hxc_l_gc_roots[2] = (const void *)hxc_l_uiCatalog;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 3, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_instance_call_argument_0_owner_n21 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n22 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_0_owner_n23 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n24 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_0_owner_n25 = { 0 };
  bool hxc_l_hasJournal = hxc_l_view.hxc_hasJournal;
  if (hxc_l_view.hxc_pauseMenu.hxc_question.hxc_has_value)
  {
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return;
  }
  struct hxc_caxecraft_app_HudModalLayout hxc_l_tmp_call_result_n4 = hxc_caxecraft_app_HudLayout_hudModalLayout(hxc_l_width, hxc_l_height, hxc_l_hasJournal);
  struct hxc_caxecraft_app_HudModalLayout hxc_l_modal = hxc_l_tmp_call_result_n4;
  struct hxc_caxecraft_app_HudRectangle hxc_l_panel = hxc_l_modal.hxc_pause;
  int32_t hxc_l_x_h7e12461a2034 = hxc_l_panel.hxc_x;
  int32_t hxc_l_y_h43cd9338c241 = hxc_l_panel.hxc_y;
  int32_t hxc_l_width1_hc71fd15eb6d0 = hxc_l_panel.hxc_width;
  int32_t hxc_l_height1_h37a12cbd9e76 = hxc_l_panel.hxc_height;
  struct Color hxc_l_this1_h33d550c95ef6 = (struct Color){ .r = 15, .g = 27, .b = 39, .a = 220 };
  int32_t hxc_l_tmp_load_result_n11 = hxc_l_x_h7e12461a2034;
  int32_t hxc_l_tmp_load_result_n12 = hxc_l_y_h43cd9338c241;
  int32_t hxc_l_tmp_load_result_n13 = hxc_l_width1_hc71fd15eb6d0;
  int32_t hxc_l_tmp_load_result_n14 = hxc_l_height1_h37a12cbd9e76;
  DrawRectangle((int32_t)hxc_l_tmp_load_result_n11, (int32_t)hxc_l_tmp_load_result_n12, (int32_t)hxc_l_tmp_load_result_n13, (int32_t)hxc_l_tmp_load_result_n14, hxc_l_this1_h33d550c95ef6);
  int32_t hxc_l_x_h2b1f44812b06 = hxc_l_panel.hxc_x;
  int32_t hxc_l_y_h0590ea6677a7 = hxc_l_panel.hxc_y;
  int32_t hxc_l_width1_h71aed596a878 = hxc_l_panel.hxc_width;
  int32_t hxc_l_height1_h5f1c5770dd94 = hxc_l_panel.hxc_height;
  struct Color hxc_l_this1_h6eb32b9385fc = (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 };
  int32_t hxc_l_tmp_load_result_n21 = hxc_l_x_h2b1f44812b06;
  int32_t hxc_l_tmp_load_result_n22 = hxc_l_y_h0590ea6677a7;
  int32_t hxc_l_tmp_load_result_n23 = hxc_l_width1_h71aed596a878;
  int32_t hxc_l_tmp_load_result_n24 = hxc_l_height1_h5f1c5770dd94;
  DrawRectangleLines((int32_t)hxc_l_tmp_load_result_n21, (int32_t)hxc_l_tmp_load_result_n22, (int32_t)hxc_l_tmp_load_result_n23, (int32_t)hxc_l_tmp_load_result_n24, hxc_l_this1_h6eb32b9385fc);
  int32_t hxc_l_x_h7dd4534e54eb = hxc_i32_add_wrapping(hxc_l_panel.hxc_x, 30);
  int32_t hxc_l_y_h64b2e6d5c596 = hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 18);
  if (hxc_l_ui == NULL)
  {
    abort();
  }
  if (hxc_l_uiCatalog == NULL)
  {
    abort();
  }
  hxc_string hxc_l_tmp_instance_call_result_n29 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_view.hxc_locale, (hxc_string){ (const uint8_t *)"pause_title", 11, true, NULL });
  hxc_l_tmp_instance_call_argument_0_owner_n21 = hxc_l_tmp_instance_call_result_n29;
  hxc_string hxc_l_tmp_instance_call_argument_0_borrow_result_n30 = hxc_l_tmp_instance_call_argument_0_owner_n21;
  int32_t hxc_l_tmp_load_result_n31 = hxc_l_x_h7dd4534e54eb;
  hxc_caxecraft_app_UiText_draw(hxc_l_ui, hxc_l_tmp_instance_call_argument_0_borrow_result_n30, hxc_l_tmp_load_result_n31, hxc_l_y_h64b2e6d5c596, 24, hxc_l_color);
  hxc_string hxc_l_tmp_call_result_n35 = hxc_caxecraft_input_ControlPrompts_soundMessage(hxc_l_view.hxc_soundStatus);
  hxc_l_tmp_instance_call_argument_1_owner_n22 = hxc_l_tmp_call_result_n35;
  hxc_string hxc_l_tmp_instance_call_result_n37 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_view.hxc_locale, hxc_l_tmp_instance_call_argument_1_owner_n22);
  hxc_l_tmp_instance_call_argument_0_owner_n23 = hxc_l_tmp_instance_call_result_n37;
  hxc_string hxc_l_tmp_instance_call_argument_0_borrow_result_n38 = hxc_l_tmp_instance_call_argument_0_owner_n23;
  struct hxc_caxecraft_app_HudTextBox hxc_l_tmp_call_result_n40 = hxc_caxecraft_app_HudLayout_hudSoundText(hxc_l_panel);
  hxc_caxecraft_app_UiText_drawIn(hxc_l_ui, hxc_l_tmp_instance_call_argument_0_borrow_result_n38, hxc_l_tmp_call_result_n40, (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 });
  if (hxc_l_hasJournal)
  {
    struct hxc_caxecraft_app_HudTextBox hxc_l_tmp_call_result_n45 = hxc_caxecraft_app_HudLayout_hudJournalTitleText(hxc_l_panel);
    hxc_caxecraft_app_UiText_drawIn(hxc_l_ui, hxc_l_view.hxc_journalTitle, hxc_l_tmp_call_result_n45, (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 });
    struct hxc_caxecraft_app_HudTextBox hxc_l_tmp_call_result_n49 = hxc_caxecraft_app_HudLayout_hudJournalBodyText(hxc_l_panel);
    hxc_caxecraft_app_UiText_drawIn(hxc_l_ui, hxc_l_view.hxc_journalBody, hxc_l_tmp_call_result_n49, hxc_l_color);
  }
  hxc_string hxc_l_tmp_call_result_n52 = hxc_caxecraft_input_ControlPrompts_pauseHelpMessage(hxc_l_view.hxc_promptDevice);
  hxc_l_tmp_instance_call_argument_1_owner_n24 = hxc_l_tmp_call_result_n52;
  hxc_string hxc_l_tmp_instance_call_result_n54 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_view.hxc_locale, hxc_l_tmp_instance_call_argument_1_owner_n24);
  hxc_l_tmp_instance_call_argument_0_owner_n25 = hxc_l_tmp_instance_call_result_n54;
  hxc_string hxc_l_tmp_instance_call_argument_0_borrow_result_n55 = hxc_l_tmp_instance_call_argument_0_owner_n25;
  struct hxc_caxecraft_app_HudTextBox hxc_l_tmp_call_result_n57 = hxc_caxecraft_app_HudLayout_hudPauseHelpText(hxc_l_panel);
  hxc_caxecraft_app_UiText_drawIn(hxc_l_ui, hxc_l_tmp_instance_call_argument_0_borrow_result_n55, hxc_l_tmp_call_result_n57, hxc_l_color);
  hxc_caxecraft_app_ChoiceButtons_drawPauseButtons(hxc_l_ui, hxc_l_uiCatalog, hxc_l_view.hxc_locale, hxc_l_view.hxc_pauseMenu, hxc_l_width, hxc_l_modal.hxc_pauseButtonsTop);
  hxc_caxecraft_app_CaxecraftApp_drawPauseControls(hxc_l_ui, hxc_l_view, hxc_l_uiCatalog, hxc_l_width, hxc_l_height, hxc_l_color);
  if (hxc_string_release(&hxc_l_tmp_instance_call_argument_0_owner_n25) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n24) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_string_release(&hxc_l_tmp_instance_call_argument_0_owner_n23) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n22) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_string_release(&hxc_l_tmp_instance_call_argument_0_owner_n21) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return;
}

void hxc_caxecraft_app_CaxecraftApp_drawPauseControls(struct hxc_caxecraft_app_UiText *hxc_l_ui, struct hxc_caxecraft_app_HudView hxc_l_view, struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_uiCatalog, int32_t hxc_l_width, int32_t hxc_l_height, struct Color hxc_l_color)
{
  const void *volatile hxc_l_gc_roots[3] = { NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_ui;
  hxc_l_gc_roots[1] = (const void *)hxc_l_view.hxc_presentation;
  hxc_l_gc_roots[2] = (const void *)hxc_l_uiCatalog;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 3, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n10 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_0_owner_n11 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n12 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_0_owner_n13 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n8 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_0_owner_n9 = { 0 };
  int32_t hxc_l_top = hxc_i32_subtract_wrapping(hxc_l_height, 80);
  struct Color hxc_l_this1 = (struct Color){ .r = 15, .g = 27, .b = 39, .a = 220 };
  int32_t hxc_l_tmp_load_result_n1 = hxc_l_top;
  DrawRectangle((int32_t)0, (int32_t)hxc_l_tmp_load_result_n1, (int32_t)hxc_l_width, (int32_t)80, hxc_l_this1);
  if (hxc_l_view.hxc_mode == 0)
  {
    if (hxc_l_ui == NULL)
    {
      abort();
    }
    if (hxc_l_uiCatalog == NULL)
    {
      abort();
    }
    hxc_string hxc_l_tmp_call_result_n6 = hxc_caxecraft_input_ControlPrompts_flightControlsMessage(hxc_l_view.hxc_promptDevice);
    hxc_l_tmp_instance_call_argument_1_owner_n8 = hxc_l_tmp_call_result_n6;
    hxc_string hxc_l_tmp_instance_call_result_n8 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_view.hxc_locale, hxc_l_tmp_instance_call_argument_1_owner_n8);
    hxc_l_tmp_instance_call_argument_0_owner_n9 = hxc_l_tmp_instance_call_result_n8;
    hxc_string hxc_l_tmp_instance_call_argument_0_borrow_result_n9 = hxc_l_tmp_instance_call_argument_0_owner_n9;
    struct hxc_caxecraft_app_HudTextBox hxc_l_tmp_call_result_n10 = hxc_caxecraft_app_HudLayout_hudFlightControlsText(hxc_l_width, hxc_l_height);
    hxc_caxecraft_app_UiText_drawIn(hxc_l_ui, hxc_l_tmp_instance_call_argument_0_borrow_result_n9, hxc_l_tmp_call_result_n10, (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 });
    if (hxc_string_release(&hxc_l_tmp_instance_call_argument_0_owner_n9) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n8) != HXC_STATUS_OK)
    {
      abort();
    }
  }
  if (hxc_l_ui == NULL)
  {
    abort();
  }
  if (hxc_l_uiCatalog == NULL)
  {
    abort();
  }
  hxc_string hxc_l_tmp_call_result_n14 = hxc_caxecraft_input_ControlPrompts_controlsMessage(hxc_l_view.hxc_promptDevice);
  hxc_l_tmp_instance_call_argument_1_owner_n10 = hxc_l_tmp_call_result_n14;
  hxc_string hxc_l_tmp_instance_call_result_n16 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_view.hxc_locale, hxc_l_tmp_instance_call_argument_1_owner_n10);
  hxc_l_tmp_instance_call_argument_0_owner_n11 = hxc_l_tmp_instance_call_result_n16;
  hxc_string hxc_l_tmp_instance_call_argument_0_borrow_result_n17 = hxc_l_tmp_instance_call_argument_0_owner_n11;
  struct hxc_caxecraft_app_HudTextBox hxc_l_tmp_call_result_n18 = hxc_caxecraft_app_TitleMenu_controlsText(hxc_l_width, hxc_l_height);
  hxc_caxecraft_app_UiText_drawIn(hxc_l_ui, hxc_l_tmp_instance_call_argument_0_borrow_result_n17, hxc_l_tmp_call_result_n18, hxc_l_color);
  hxc_string hxc_l_tmp_call_result_n21 = hxc_caxecraft_input_ControlPrompts_waterControlsMessage(hxc_l_view.hxc_promptDevice);
  hxc_l_tmp_instance_call_argument_1_owner_n12 = hxc_l_tmp_call_result_n21;
  hxc_string hxc_l_tmp_instance_call_result_n23 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_view.hxc_locale, hxc_l_tmp_instance_call_argument_1_owner_n12);
  hxc_l_tmp_instance_call_argument_0_owner_n13 = hxc_l_tmp_instance_call_result_n23;
  hxc_string hxc_l_tmp_instance_call_argument_0_borrow_result_n24 = hxc_l_tmp_instance_call_argument_0_owner_n13;
  struct hxc_caxecraft_app_HudTextBox hxc_l_tmp_call_result_n25 = hxc_caxecraft_app_TitleMenu_waterControlsText(hxc_l_width, hxc_l_height);
  hxc_caxecraft_app_UiText_drawIn(hxc_l_ui, hxc_l_tmp_instance_call_argument_0_borrow_result_n24, hxc_l_tmp_call_result_n25, hxc_l_color);
  if (hxc_string_release(&hxc_l_tmp_instance_call_argument_0_owner_n13) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n12) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_string_release(&hxc_l_tmp_instance_call_argument_0_owner_n11) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n10) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return;
}

void hxc_caxecraft_app_CaxecraftApp_drawPlayerAvatar(struct hxc_caxecraft_app_RuntimeTextureAtlasCatalog *hxc_l_runtimeTextures, double hxc_l_x, double hxc_l_y, double hxc_l_z)
{
  const void *volatile hxc_l_gc_roots[1] = { NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_runtimeTextures;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 1, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_l_runtimeTextures == NULL)
  {
    abort();
  }
  bool hxc_l_tmp_instance_call_result_n1 = hxc_caxecraft_app_RuntimeTextureAtlasCatalog_drawActor(hxc_l_runtimeTextures, (hxc_string){ (const uint8_t *)"adventure-characters", 20, true, NULL }, 3, 3, (struct Vector3){ .x = (float)hxc_l_x, .y = (float)hxc_l_y, .z = (float)hxc_l_z }, 1.42);
  if (!hxc_l_tmp_instance_call_result_n1)
  {
    DrawCube((struct Vector3){ .x = (float)hxc_l_x, .y = (float)(hxc_l_y + 0.48), .z = (float)hxc_l_z }, (float)0.52, (float)0.96, (float)0.34, (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 });
    DrawCube((struct Vector3){ .x = (float)hxc_l_x, .y = (float)(hxc_l_y + 1.16), .z = (float)hxc_l_z }, (float)0.38, (float)0.36, (float)0.36, (struct Color){ .r = 228, .g = 239, .b = 227, .a = 255 });
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return;
  }
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return;
}

void hxc_caxecraft_app_CaxecraftApp_drawWorldSunAndClouds(bool hxc_l_hasSun, int32_t hxc_l_sunX, int32_t hxc_l_sunY, int32_t hxc_l_sunZ, int32_t hxc_l_sunRadiusMilli, int32_t hxc_l_cloudCount, int32_t hxc_l_cloudSpeedMilli, int32_t hxc_l_cloudSeed, double hxc_l_eyeX, double hxc_l_eyeY, double hxc_l_eyeZ, double hxc_l_simulationSeconds)
{
  if (hxc_l_hasSun)
  {
    struct Vector3 hxc_l_center = (struct Vector3){ .x = (float)(hxc_l_eyeX + (double)hxc_l_sunX), .y = (float)(hxc_l_eyeY + (double)hxc_l_sunY), .z = (float)(hxc_l_eyeZ + (double)hxc_l_sunZ) };
    double hxc_l_radius = (double)hxc_l_sunRadiusMilli / 1000.0;
    struct Vector3 hxc_l_tmp_load_result_n1 = hxc_l_center;
    DrawSphere(hxc_l_tmp_load_result_n1, (float)hxc_l_radius, (struct Color){ .r = 255, .g = 246, .b = 205, .a = 255 });
    struct Vector3 hxc_l_tmp_load_result_n4 = hxc_l_center;
    DrawSphere(hxc_l_tmp_load_result_n4, (float)(hxc_l_radius * 1.4), (struct Color){ .r = 255, .g = 226, .b = 136, .a = 88 });
  }
  double hxc_l_cloudSpeed = (double)hxc_l_cloudSpeedMilli / 1000.0;
  int32_t hxc_l_index = 0;
  while (1)
  {
    if (!(hxc_l_index < hxc_l_cloudCount))
    {
      break;
    }
    int32_t hxc_l_noise = hxc_i32_bit_and(hxc_i32_add_wrapping(hxc_i32_add_wrapping(hxc_i32_multiply_wrapping(hxc_l_cloudSeed, 1103515245), hxc_i32_multiply_wrapping(hxc_l_index, 12345)), 1013904223), 2147483647);
    double hxc_l_along = (double)hxc_i32_modulo_zero_safe(hxc_l_noise, 101) - 50.0;
    double hxc_l_distance = 48.0 + (double)hxc_i32_modulo_zero_safe(hxc_l_noise / 101, 25);
    double hxc_l_baseX = { 0 };
    switch (hxc_i32_modulo_zero_safe(hxc_l_index, 4)) {
      case 1:
        {
          hxc_l_baseX = hxc_l_distance;
          break;
        }
      case 0:
      case 2:
        {
          hxc_l_baseX = hxc_l_along;
          break;
        }
      default:
        {
          hxc_l_baseX = -hxc_l_distance;
          break;
        }
    }
    double hxc_l_baseZ = { 0 };
    switch (hxc_i32_modulo_zero_safe(hxc_l_index, 4)) {
      case 0:
        {
          hxc_l_baseZ = -hxc_l_distance;
          break;
        }
      case 1:
      case 3:
        {
          hxc_l_baseZ = hxc_l_along;
          break;
        }
      default:
        {
          hxc_l_baseZ = hxc_l_distance;
          break;
        }
    }
    double hxc_l_tmp_load_result_n19 = hxc_l_baseX;
    double hxc_l_tmp_load_result_n20 = hxc_l_baseZ;
    double hxc_l_tmp_load_result_n21 = hxc_l_cloudSpeed;
    hxc_caxecraft_app_CaxecraftApp_drawCloud(hxc_l_eyeX, hxc_l_eyeY, hxc_l_eyeZ, hxc_l_simulationSeconds, hxc_l_tmp_load_result_n19, hxc_l_tmp_load_result_n20, hxc_l_tmp_load_result_n21, hxc_i32_modulo_zero_safe(hxc_l_noise, 3));
    hxc_l_index = hxc_i32_add_wrapping(hxc_l_index, 1);
  }
  return;
}

void hxc_caxecraft_app_CaxecraftApp_finishEditorScreenTest(struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_editor, bool hxc_l_started, struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_failure, bool hxc_l_stoppedItself)
{
  if (hxc_l_editor != NULL)
  {
    if (hxc_l_editor == NULL)
    {
      abort();
    }
    hxc_caxecraft_app_CaxecraftEditorScreen_finishTestPlay(hxc_l_editor, hxc_l_started, hxc_l_failure, hxc_l_stoppedItself);
  }
  return;
}

struct hxc_caxecraft_app_CaxecraftApp_ActorPhaseObservation hxc_caxecraft_app_CaxecraftApp_observeActorPhase(struct hxc_array_ref *hxc_l_states, int32_t hxc_l_id, enum hxc_caxecraft_domain_ActorControllerPhase hxc_l_fallback)
{
  struct hxc_caxecraft_domain_ActorControllerState hxc_l_state = { 0 };
  struct hxc_caxecraft_domain_ActorControllerState hxc_l_tmp_array_element_owner_n5 = { 0 };
  int32_t hxc_l_g = 0;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n0 = hxc_l_g;
    int32_t hxc_l_tmp_array_length_result_n1;
    if (hxc_array_ref_length(hxc_l_states, &hxc_l_tmp_array_length_result_n1) != HXC_STATUS_OK)
    {
      abort();
    }
    if (!(hxc_l_tmp_load_result_n0 < hxc_l_tmp_array_length_result_n1))
    {
      break;
    }
    struct hxc_caxecraft_domain_ActorControllerState hxc_l_tmp_array_get_result_n3;
    if (hxc_array_ref_get_copy(hxc_l_states, (size_t)hxc_l_g, &hxc_l_tmp_array_get_result_n3) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_array_element_owner_n5 = hxc_l_tmp_array_get_result_n3;
    hxc_l_state = hxc_l_tmp_array_element_owner_n5;
    if (hxc_record_50dff1c7_retain(&hxc_l_state) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_g = hxc_i32_add_wrapping(hxc_l_g, 1);
    if (hxc_l_state.hxc_characterId == hxc_l_id)
    {
      enum hxc_caxecraft_domain_ActorControllerPhase hxc_l_tmp_record_field_load_result_n7 = hxc_l_state.hxc_phase;
      hxc_record_50dff1c7_destroy(&hxc_l_state);
      hxc_array_3767ae6c_element_destroy(NULL, &hxc_l_tmp_array_element_owner_n5);
      return (struct hxc_caxecraft_app_CaxecraftApp_ActorPhaseObservation){ .hxc_phase = hxc_l_tmp_record_field_load_result_n7, .hxc_valid = true };
    }
    hxc_record_50dff1c7_destroy(&hxc_l_state);
    hxc_array_3767ae6c_element_destroy(NULL, &hxc_l_tmp_array_element_owner_n5);
  }
  return (struct hxc_caxecraft_app_CaxecraftApp_ActorPhaseObservation){ .hxc_phase = hxc_l_fallback, .hxc_valid = false };
}

void hxc_caxecraft_app_CaxecraftApp_showLevelProblem(struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_board, struct hxc_caxecraft_app_LevelProblem hxc_l_problem, hxc_string hxc_l_level, struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_catalog)
{
  hxc_string hxc_l_tmp_sys_println_string_argument_owner_n4 = { 0 };
  if (hxc_l_board == NULL)
  {
    abort();
  }
  bool hxc_l_tmp_instance_call_result_n0 = hxc_caxecraft_app_LevelProblemBoard_report(hxc_l_board, hxc_l_problem);
  if (hxc_l_tmp_instance_call_result_n0)
  {
    hxc_string hxc_l_tmp_call_result_n1 = hxc_caxecraft_app_LevelProblem_levelProblemLog(hxc_l_catalog, hxc_l_level, hxc_l_problem);
    hxc_l_tmp_sys_println_string_argument_owner_n4 = hxc_l_tmp_call_result_n1;
    if (hxc_io_println(hxc_l_tmp_sys_println_string_argument_owner_n4) != HXC_STATUS_OK)
    {
      if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n4) != HXC_STATUS_OK)
      {
        abort();
      }
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n4) != HXC_STATUS_OK)
    {
      abort();
    }
  }
  return;
}

struct hxc_caxecraft_domain_CharacterBody hxc_caxecraft_app_CaxecraftApp_spawnPlayer(const uint8_t *hxc_l_cells, size_t hxc_l_length, struct hxc_caxecraft_scenario_ScenarioTransform hxc_l_transform)
{
  const uint8_t *hxc_l_borrow = hxc_l_cells;
  size_t hxc_l_tmp_length_n2 = hxc_l_length;
  (void)hxc_l_borrow;
  (void)hxc_l_tmp_length_n2;
  double hxc_l_spawnX = (double)hxc_l_transform.hxc_xMilli / 1000.0;
  double hxc_l_spawnY = (double)hxc_l_transform.hxc_yMilli / 1000.0;
  double hxc_l_spawnZ = (double)hxc_l_transform.hxc_zMilli / 1000.0;
  double hxc_l_tmp_load_result_n3 = hxc_l_spawnX;
  double hxc_l_tmp_load_result_n4 = hxc_l_spawnY;
  struct hxc_caxecraft_domain_CharacterBody hxc_l_tmp_call_result_n6 = hxc_caxecraft_domain_CharacterPhysics_body(hxc_l_tmp_load_result_n3, hxc_l_tmp_load_result_n4, hxc_l_spawnZ);
  struct hxc_caxecraft_domain_CharacterBody hxc_l_tmp_call_result_n7 = hxc_caxecraft_domain_CharacterPhysics_recoverSpawn(hxc_l_cells, hxc_l_length, hxc_l_tmp_call_result_n6);
  return hxc_l_tmp_call_result_n7;
}

void hxc_caxecraft_app_CaxecraftApp_run(struct hxc_caxecraft_app_CaxecraftApp *hxc_l_self)
{
  const void *volatile hxc_l_gc_roots[876] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 876, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  struct hxc_array_ref *hxc_l_itemDrops = { 0 };
  struct hxc_caxecraft_domain_LevelStart hxc_l_presentStart = { 0 };
  struct hxc_caxecraft_domain_GameView hxc_l_tmp_static_call_argument_0_owner_n102 = { 0 };
  struct hxc_caxecraft_domain_LevelStart hxc_l_adventureStart = { 0 };
  struct hxc_caxecraft_app_CampaignPortalPreloadResult hxc_l_g_h4971a50beea4 = { 0 };
  hxc_string hxc_l_tmp_sys_println_string_argument_owner_n121 = { 0 };
  struct hxc_caxecraft_content_RuntimeLevelReceipt hxc_l_tmp_record_field_logicalPath_receiver_owner_n16 = { 0 };
  struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_run_h5ee6269764a7 = { 0 };
  struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_run_hcc3857f18398 = { 0 };
  struct hxc_caxecraft_domain_GameView hxc_l_initialView = { 0 };
  struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_run_h7aa4c383db08 = { 0 };
  struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_activeEditorTestPlay = { 0 };
  struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_tmp_static_call_argument_2_owner_n210 = { 0 };
  struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_ruleFailure = { 0 };
  struct hxc_caxecraft_app_CaxecraftApp_EditorTestPlayShellSnapshot hxc_l_saved = { 0 };
  hxc_string hxc_l_tmp_sys_println_string_argument_owner_n236 = { 0 };
  hxc_string hxc_l_pendingCampaignLabel = { 0 };
  struct hxc_caxecraft_content_CampaignPackageLoadResult hxc_l_g_h9bff203efd84 = { 0 };
  hxc_string hxc_l_loadProblem = { 0 };
  struct hxc_caxecraft_content_CampaignLevelLoadResult hxc_l_g_ha6ba807aaec9 = { 0 };
  struct hxc_caxecraft_content_RuntimeLevelReceipt hxc_l_tmp_record_field_logicalPath_receiver_owner_n31 = { 0 };
  struct hxc_caxecraft_content_CampaignLevelLoadError hxc_l_error = { 0 };
  struct hxc_caxecraft_domain_LevelStart hxc_l_nextStart = { 0 };
  struct hxc_caxecraft_content_CampaignPackageLoadError hxc_l_gerror = { 0 };
  struct hxc_caxecraft_domain_PlayerArrival hxc_l_arrival = { 0 };
  struct hxc_caxecraft_app_AvailableInteractionTarget hxc_l_tmp_static_call_argument_0_owner_n339 = { 0 };
  hxc_string hxc_l_levelLabel = { 0 };
  struct hxc_array_ref *hxc_l_phases = { 0 };
  struct hxc_array_ref *hxc_l_publishedEnemies = { 0 };
  struct hxc_caxecraft_app_CampaignPortalPreloadResult hxc_l_g_h5130aedeeb7d = { 0 };
  hxc_string hxc_l_tmp_sys_println_string_argument_owner_n354 = { 0 };
  hxc_string hxc_l_tmp_string_concat_left_owner_n355 = { 0 };
  hxc_string hxc_l_tmp_string_concat_left_owner_n356 = { 0 };
  hxc_string hxc_l_tmp_string_concat_right_owner_n357 = { 0 };
  hxc_string hxc_l_tmp_sys_println_string_argument_owner_n358 = { 0 };
  struct hxc_caxecraft_content_RuntimeLevelReceipt hxc_l_tmp_record_field_logicalPath_receiver_owner_n36 = { 0 };
  struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_owner_n365 = { 0 };
  hxc_string hxc_l_line = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_2_owner_n375 = { 0 };
  struct hxc_caxecraft_app_AvailableInteractionTarget hxc_l_g_h2a146584a899 = { 0 };
  struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_owner_n388 = { 0 };
  hxc_string hxc_l_id_h97e25aaeef62 = { 0 };
  struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_owner_n390 = { 0 };
  struct hxc_caxecraft_app_PlacedPickup hxc_l_g_h5f342e5c1037 = { 0 };
  struct hxc_caxecraft_gameplay_InventoryState hxc_l_updated_hc5e292845d68 = { 0 };
  struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_owner_n396 = { 0 };
  struct hxc_caxecraft_gameplay_DropCollection hxc_l_collection_h6b95ef68407b = { 0 };
  struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_stopped = { 0 };
  struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_instance_call_argument_0_owner_n404 = { 0 };
  struct hxc_caxecraft_app_EditorScreenAction hxc_l_editorActionForFrame = { 0 };
  struct hxc_caxecraft_domain_GameTickResult hxc_l_gameTick = { 0 };
  struct hxc_caxecraft_domain_GameTickInput hxc_l_tmp_instance_call_argument_0_owner_n446 = { 0 };
  struct hxc_array_ref *hxc_l_g1_h54ce03870f48 = { 0 };
  struct hxc_caxecraft_content_RuntimeLevelReceipt hxc_l_receipt = { 0 };
  struct hxc_caxecraft_gameplay_ItemDropState hxc_l_drop_hd060de421a4d = { 0 };
  struct hxc_caxecraft_gameplay_ItemDropState hxc_l_tmp_array_element_owner_n451 = { 0 };
  struct hxc_optional_caxecraft_scenario_FlowTickResult hxc_l_flow = { 0 };
  struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_failure = { 0 };
  struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_owner_n457 = { 0 };
  hxc_string hxc_l_tmp_sys_println_string_argument_owner_n46 = { 0 };
  hxc_string hxc_l_tmp_static_call_argument_2_owner_n460 = { 0 };
  struct hxc_array_ref *hxc_l_g1_hcba985d10133 = { 0 };
  struct hxc_caxecraft_scenario_FlowPresentationEvent hxc_l_event_h637f802f2be1 = { 0 };
  struct hxc_caxecraft_scenario_FlowPresentationEvent hxc_l_tmp_array_element_owner_n464 = { 0 };
  hxc_string hxc_l_id_h61895ee9706c = { 0 };
  hxc_string hxc_l_tmp_string_concat_left_owner_n467 = { 0 };
  hxc_string hxc_l_tmp_sys_println_string_argument_owner_n468 = { 0 };
  hxc_string hxc_l_id_hed13a2e19e9b = { 0 };
  hxc_string hxc_l_tmp_string_concat_right_owner_n47 = { 0 };
  hxc_string hxc_l_effect = { 0 };
  hxc_string hxc_l_exit = { 0 };
  struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_owner_n478 = { 0 };
  hxc_string hxc_l_tmp_sys_println_string_argument_owner_n479 = { 0 };
  hxc_string hxc_l_tmp_sys_println_string_argument_owner_n48 = { 0 };
  struct hxc_caxecraft_app_CampaignExitResolution hxc_l_g_h364937db2be8 = { 0 };
  hxc_string hxc_l_tmp_string_concat_right_owner_n49 = { 0 };
  hxc_string hxc_l_detail = { 0 };
  struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_owner_n493 = { 0 };
  struct hxc_caxecraft_app_PlacedPickup hxc_l_g_h2775556a8fb9 = { 0 };
  struct hxc_caxecraft_gameplay_InventoryState hxc_l_updated_hc15ee89c42d9 = { 0 };
  hxc_string hxc_l_tmp_sys_println_string_argument_owner_n50 = { 0 };
  struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_owner_n501 = { 0 };
  struct hxc_array_ref *hxc_l_g1_had31b6e6d988 = { 0 };
  struct hxc_caxecraft_domain_ActorControllerEvent hxc_l_event_h592daabe8e8a = { 0 };
  struct hxc_caxecraft_domain_ActorControllerEvent hxc_l_tmp_array_element_owner_n506 = { 0 };
  hxc_string hxc_l_drop_ha0c58c15b3fc = { 0 };
  struct hxc_array_ref *hxc_l_initialActorPhases = { 0 };
  struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_dropItem = { 0 };
  struct hxc_caxecraft_gameplay_ItemDropState hxc_l_tmp_static_call_argument_1_owner_n515 = { 0 };
  struct hxc_array_ref *hxc_l_actorPhases = { 0 };
  struct hxc_array_ref *hxc_l_tickEnemies = { 0 };
  struct hxc_array_ref *hxc_l_initialEnemies = { 0 };
  struct hxc_array_ref *hxc_l_tmp_static_call_argument_3_owner_n524 = { 0 };
  struct hxc_caxecraft_app_EnemyObservation hxc_l_tmp_array_element_owner_n527 = { 0 };
  struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_swordItem = { 0 };
  struct hxc_caxecraft_domain_CharacterDamageCommand hxc_l_tmp_instance_call_argument_0_owner_n532 = { 0 };
  struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_owner_n534 = { 0 };
  struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_minedItem = { 0 };
  struct hxc_caxecraft_gameplay_MiningResult hxc_l_mining = { 0 };
  struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_owner_n547 = { 0 };
  struct hxc_caxecraft_domain_GameView hxc_l_initialPresentation = { 0 };
  struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_owner_n550 = { 0 };
  struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_selectedItem = { 0 };
  hxc_string hxc_l_selectedItemType = { 0 };
  struct hxc_caxecraft_domain_LocalRecoveryResult hxc_l_recovery = { 0 };
  struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_owner_n558 = { 0 };
  hxc_string hxc_l_placementItemType = { 0 };
  struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_owner_n572 = { 0 };
  struct hxc_caxecraft_gameplay_DropCollection hxc_l_collection_h68880e2650e8 = { 0 };
  struct hxc_caxecraft_domain_GameView hxc_l_committedView = { 0 };
  struct hxc_optional_caxecraft_domain_AquaticEquipment hxc_l_wornEquipment = { 0 };
  struct hxc_caxecraft_app_AvailableInteractionTarget hxc_l_tmp_static_call_argument_0_owner_n580 = { 0 };
  struct hxc_array_ref *hxc_l_presentationActorPhases = { 0 };
  struct hxc_array_ref *hxc_l_presentationEnemies = { 0 };
  struct hxc_array_ref *hxc_l_dialogueActors = { 0 };
  hxc_string hxc_l_locale1_h6eb1c828c211 = { 0 };
  hxc_string hxc_l_adventureTagline = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_0_owner_n624 = { 0 };
  hxc_string hxc_l_tmp_static_call_argument_4_owner_n629 = { 0 };
  hxc_string hxc_l_tmp_static_call_argument_4_owner_n636 = { 0 };
  hxc_string hxc_l_tmp_static_call_argument_4_owner_n639 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n640 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_0_owner_n641 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n642 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_0_owner_n643 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n644 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_0_owner_n645 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n649 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_0_owner_n650 = { 0 };
  hxc_string hxc_l_locale1_hfb7f17aa0b0d = { 0 };
  hxc_string hxc_l_tmp = { 0 };
  hxc_string hxc_l_locale1_hd6fd1cfecb28 = { 0 };
  hxc_string hxc_l_tmp_static_call_argument_10_owner_n656 = { 0 };
  hxc_string hxc_l_tmp_static_call_argument_3_owner_n661 = { 0 };
  hxc_string hxc_l_locale1_h26a92cd12daf = { 0 };
  hxc_string hxc_l_copiedTitle = { 0 };
  struct hxc_caxecraft_content_RuntimeContentLoadResult hxc_l_g_h14daa0fd57c5 = { 0 };
  hxc_string hxc_l_conversationSpeaker = { 0 };
  hxc_string hxc_l_enemyAlertWords = { 0 };
  hxc_string hxc_l_tmp_static_call_argument_2_owner_n720 = { 0 };
  hxc_string hxc_l_hudView1 = { 0 };
  hxc_string hxc_l_hudView2 = { 0 };
  hxc_string hxc_l_hudView3 = { 0 };
  hxc_string hxc_l_hudView4 = { 0 };
  struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_tmp_optional_null_equality_owner_n730 = { 0 };
  struct hxc_optional_caxecraft_app_LevelProblem hxc_l_tmp_optional_null_equality_owner_n732 = { 0 };
  hxc_string hxc_l_hudView7 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n737 = { 0 };
  hxc_string hxc_l_hudView8 = { 0 };
  hxc_string hxc_l_hudView10 = { 0 };
  hxc_string hxc_l_tmp_static_call_argument_2_owner_n742 = { 0 };
  hxc_string hxc_l_hudView11 = { 0 };
  hxc_string hxc_l_locale1_he33084db4aeb = { 0 };
  hxc_string hxc_l_hudView12 = { 0 };
  hxc_string hxc_l_locale1_h8bfb4a9596d6 = { 0 };
  hxc_string hxc_l_hudView13 = { 0 };
  hxc_string hxc_l_hudView14 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n752 = { 0 };
  hxc_string hxc_l_hudView15 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n756 = { 0 };
  struct hxc_caxecraft_app_HudView hxc_l_hudView_h418d9d3280ca = { 0 };
  struct hxc_bytes_ref *hxc_l_canonical = { 0 };
  struct hxc_caxecraft_gameplay_InventoryState hxc_l_testKit = { 0 };
  struct hxc_caxecraft_domain_GameView hxc_l_tmp_record_field_localPlayer_receiver_owner_n783 = { 0 };
  struct hxc_caxecraft_app_EditorTestPlayRequest hxc_l_tmp_instance_call_argument_0_owner_n786 = { 0 };
  struct hxc_caxecraft_app_EditorTestPlayStartResult hxc_l_tmp_enum_switch_subject_owner_n787 = { 0 };
  struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_tmp_static_call_argument_2_owner_n789 = { 0 };
  struct hxc_caxecraft_domain_GameView hxc_l_testView = { 0 };
  struct hxc_array_ref *hxc_l_testPhases = { 0 };
  struct hxc_array_ref *hxc_l_testEnemies = { 0 };
  struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_tmp_static_call_argument_2_owner_n798 = { 0 };
  struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_tmp_static_call_argument_2_owner_n800 = { 0 };
  struct hxc_caxecraft_app_CaxecraftApp_EditorTestPlayShellSnapshot hxc_l_snapshot = { 0 };
  struct hxc_caxecraft_app_AvailableInteractionTarget hxc_l_tmp_static_call_argument_0_owner_n816 = { 0 };
  struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_tmp_static_call_argument_2_owner_n819 = { 0 };
  struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_unfinishedEditorTestPlay = { 0 };
  struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_tmp_static_call_argument_2_owner_n821 = { 0 };
  struct hxc_caxecraft_gameplay_InventoryState hxc_l_inventory = { 0 };
  hxc_string hxc_l_activeDialogue = { 0 };
  struct hxc_array_ref *hxc_l_waitingTalks = { 0 };
  hxc_string hxc_l_latestJournalId = { 0 };
  hxc_string hxc_l_currentObjectiveId = { 0 };
  struct hxc_caxecraft_app_AvailableInteractionTarget hxc_l_tmp_static_call_argument_0_owner_n97 = { 0 };
  struct hxc_array_ref *hxc_l_enemies = { 0 };
  int32_t hxc_l_initialHealth = 6;
  hxc_l_gc_roots[0] = (const void *)NULL;
  struct hxc_caxecraft_content_ContentPackageStore *hxc_l_contentStore = NULL;
  struct hxc_caxecraft_content_ContentPackageOpenResult hxc_l_tmp_call_result_n0 = hxc_caxecraft_content_ContentPackageStore_open((hxc_string){ (const uint8_t *)"content", 7, true, NULL }, (hxc_string){ (const uint8_t *)"staged-content", 14, true, NULL }, 16777216);
  hxc_l_gc_roots[1] = hxc_l_tmp_call_result_n0.hxc_tag == hxc_caxecraft_content_ContentPackageOpenResult_PackageStoreOpened ? (const void *)hxc_l_tmp_call_result_n0.hxc_payload.hxc_PackageStoreOpened.hxc_store : NULL;
  struct hxc_caxecraft_content_ContentPackageOpenResult hxc_l_g_h0b6eadae1b17 = hxc_l_tmp_call_result_n0;
  hxc_l_gc_roots[2] = hxc_l_g_h0b6eadae1b17.hxc_tag == hxc_caxecraft_content_ContentPackageOpenResult_PackageStoreOpened ? (const void *)hxc_l_g_h0b6eadae1b17.hxc_payload.hxc_PackageStoreOpened.hxc_store : NULL;
  switch (hxc_l_g_h0b6eadae1b17.hxc_tag) {
    case hxc_caxecraft_content_ContentPackageOpenResult_PackageStoreOpened:
      {
        break;
      }
    case hxc_caxecraft_content_ContentPackageOpenResult_PackageStoreRejected:
      {
        if (hxc_io_println((hxc_string){ (const uint8_t *)"caxecraft: runtime content root rejected", 40, true, NULL }) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
        {
          abort();
        }
        return;
      }
    default:
      {
        abort();
      }
  }
  hxc_l_gc_roots[3] = hxc_l_g_h0b6eadae1b17.hxc_tag == hxc_caxecraft_content_ContentPackageOpenResult_PackageStoreOpened ? (const void *)hxc_l_g_h0b6eadae1b17.hxc_payload.hxc_PackageStoreOpened.hxc_store : NULL;
  if (hxc_l_g_h0b6eadae1b17.hxc_tag != hxc_caxecraft_content_ContentPackageOpenResult_PackageStoreOpened)
  {
    abort();
  }
  struct hxc_caxecraft_content_ContentPackageStore *hxc_l_tmp_enum_payload_project_n3 = hxc_l_g_h0b6eadae1b17.hxc_payload.hxc_PackageStoreOpened.hxc_store;
  hxc_l_gc_roots[4] = (const void *)hxc_l_tmp_enum_payload_project_n3;
  struct hxc_caxecraft_content_ContentPackageStore *hxc_l_store = hxc_l_tmp_enum_payload_project_n3;
  hxc_l_gc_roots[5] = (const void *)hxc_l_store;
  hxc_l_contentStore = hxc_l_store;
  struct hxc_caxecraft_content_ContentGenerationSequence *hxc_l_tmp_managed_class_result_n5 = NULL;
  if (hxc_gc_allocate(&hxc_program_gc, &hxc_caxecraft_content_ContentGenerationSequence_descriptor, (void **)&hxc_l_tmp_managed_class_result_n5) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_gc_roots[6] = (const void *)hxc_l_tmp_managed_class_result_n5;
  hxc_compiler_constructor_caxecraft_content_ContentGenerationSequence(hxc_l_tmp_managed_class_result_n5);
  hxc_l_gc_roots[7] = (const void *)hxc_l_tmp_managed_class_result_n5;
  struct hxc_caxecraft_content_ContentGenerationSequence *hxc_l_generationSequence = hxc_l_tmp_managed_class_result_n5;
  hxc_l_gc_roots[8] = (const void *)NULL;
  struct hxc_caxecraft_content_RuntimeContentGeneration *hxc_l_completeCandidate = NULL;
  struct hxc_caxecraft_content_ContentPackageStore *hxc_l_tmp_load_result_n6 = hxc_l_contentStore;
  hxc_l_gc_roots[9] = (const void *)hxc_l_tmp_load_result_n6;
  struct hxc_caxecraft_content_ContentGenerationSequence *hxc_l_tmp_load_result_n7 = hxc_l_generationSequence;
  hxc_l_gc_roots[10] = (const void *)hxc_l_tmp_load_result_n7;
  if (hxc_l_tmp_load_result_n7 == NULL)
  {
    abort();
  }
  int32_t hxc_l_tmp_instance_call_result_n8 = hxc_caxecraft_content_ContentGenerationSequence_allocate(hxc_l_tmp_load_result_n7);
  struct hxc_caxecraft_content_RuntimeContentLoadResult hxc_l_tmp_call_result_n11 = hxc_caxecraft_content_RuntimeContentGeneration_loadRuntimeContent(hxc_l_tmp_load_result_n6, hxc_l_tmp_instance_call_result_n8, (struct hxc_caxecraft_content_RuntimeContentPlayerOptions){ .hxc_entityId = 1, .hxc_initialHealth = hxc_l_initialHealth });
  hxc_l_gc_roots[11] = hxc_l_tmp_call_result_n11.hxc_tag == hxc_caxecraft_content_RuntimeContentLoadResult_RuntimeContentReady ? (const void *)hxc_l_tmp_call_result_n11.hxc_payload.hxc_RuntimeContentReady.hxc_candidate : NULL;
  hxc_l_g_h14daa0fd57c5 = hxc_l_tmp_call_result_n11;
  hxc_l_gc_roots[12] = hxc_l_g_h14daa0fd57c5.hxc_tag == hxc_caxecraft_content_RuntimeContentLoadResult_RuntimeContentReady ? (const void *)hxc_l_g_h14daa0fd57c5.hxc_payload.hxc_RuntimeContentReady.hxc_candidate : NULL;
  switch (hxc_l_g_h14daa0fd57c5.hxc_tag) {
    case hxc_caxecraft_content_RuntimeContentLoadResult_RuntimeContentReady:
      {
        break;
      }
    case hxc_caxecraft_content_RuntimeContentLoadResult_RuntimeContentRejected:
      {
        if (hxc_io_println((hxc_string){ (const uint8_t *)"caxecraft: runtime content rejected", 35, true, NULL }) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_enum_fcb4401b_destroy(&hxc_l_g_h14daa0fd57c5);
        if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
        {
          abort();
        }
        return;
      }
    default:
      {
        abort();
      }
  }
  hxc_l_gc_roots[13] = hxc_l_g_h14daa0fd57c5.hxc_tag == hxc_caxecraft_content_RuntimeContentLoadResult_RuntimeContentReady ? (const void *)hxc_l_g_h14daa0fd57c5.hxc_payload.hxc_RuntimeContentReady.hxc_candidate : NULL;
  if (hxc_l_g_h14daa0fd57c5.hxc_tag != hxc_caxecraft_content_RuntimeContentLoadResult_RuntimeContentReady)
  {
    abort();
  }
  struct hxc_caxecraft_content_RuntimeContentGeneration *hxc_l_tmp_enum_payload_project_n14 = hxc_l_g_h14daa0fd57c5.hxc_payload.hxc_RuntimeContentReady.hxc_candidate;
  hxc_l_gc_roots[14] = (const void *)hxc_l_tmp_enum_payload_project_n14;
  struct hxc_caxecraft_content_RuntimeContentGeneration *hxc_l_candidate_haa37e6ad944f = hxc_l_tmp_enum_payload_project_n14;
  hxc_l_gc_roots[15] = (const void *)hxc_l_candidate_haa37e6ad944f;
  hxc_l_completeCandidate = hxc_l_candidate_haa37e6ad944f;
  struct hxc_caxecraft_content_RuntimeContentGeneration *hxc_l_tmp_load_result_n16 = hxc_l_completeCandidate;
  hxc_l_gc_roots[16] = (const void *)hxc_l_tmp_load_result_n16;
  struct hxc_caxecraft_content_ActiveRuntimeContent *hxc_l_tmp_managed_class_result_n17 = NULL;
  if (hxc_gc_allocate(&hxc_program_gc, &hxc_caxecraft_content_ActiveRuntimeContent_descriptor, (void **)&hxc_l_tmp_managed_class_result_n17) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_gc_roots[17] = (const void *)hxc_l_tmp_managed_class_result_n17;
  hxc_compiler_constructor_caxecraft_content_ActiveRuntimeContent(hxc_l_tmp_managed_class_result_n17, hxc_l_tmp_load_result_n16);
  hxc_l_gc_roots[18] = (const void *)hxc_l_tmp_managed_class_result_n17;
  struct hxc_caxecraft_content_ActiveRuntimeContent *hxc_l_activeRuntimeContent = hxc_l_tmp_managed_class_result_n17;
  struct hxc_caxecraft_content_ActiveRuntimeContent *hxc_l_tmp_load_result_n18 = hxc_l_activeRuntimeContent;
  hxc_l_gc_roots[19] = (const void *)hxc_l_tmp_load_result_n18;
  if (hxc_l_tmp_load_result_n18 == NULL)
  {
    abort();
  }
  struct hxc_caxecraft_content_RuntimeContentGeneration *hxc_l_tmp_class_field_load_result_n19 = (*hxc_l_tmp_load_result_n18).hxc_active;
  hxc_l_gc_roots[20] = (const void *)hxc_l_tmp_class_field_load_result_n19;
  struct hxc_caxecraft_content_RuntimeContentGeneration *hxc_l_runtimeContent = hxc_l_tmp_class_field_load_result_n19;
  struct hxc_caxecraft_content_RuntimeContentGeneration *hxc_l_tmp_load_result_n20 = hxc_l_runtimeContent;
  hxc_l_gc_roots[21] = (const void *)hxc_l_tmp_load_result_n20;
  if (hxc_l_tmp_load_result_n20 == NULL)
  {
    abort();
  }
  struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_class_field_load_result_n21 = (*hxc_l_tmp_load_result_n20).hxc_contentRegistry;
  hxc_l_gc_roots[22] = (const void *)hxc_l_tmp_class_field_load_result_n21;
  struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_contentRegistry = hxc_l_tmp_class_field_load_result_n21;
  hxc_l_gc_roots[23] = (const void *)hxc_l_runtimeContent;
  struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_class_field_load_result_n23 = (*hxc_l_runtimeContent).hxc_uiCatalog;
  hxc_l_gc_roots[24] = (const void *)hxc_l_tmp_class_field_load_result_n23;
  struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_uiCatalog = hxc_l_tmp_class_field_load_result_n23;
  hxc_l_gc_roots[25] = (const void *)hxc_l_runtimeContent;
  struct hxc_caxecraft_content_RuntimeLevelCandidate *hxc_l_tmp_class_field_load_result_n25 = (*hxc_l_runtimeContent).hxc_loadedLevel;
  hxc_l_gc_roots[26] = (const void *)hxc_l_tmp_class_field_load_result_n25;
  struct hxc_caxecraft_content_RuntimeLevelCandidate *hxc_l_loadedCandidate = hxc_l_tmp_class_field_load_result_n25;
  struct hxc_caxecraft_app_UiText *hxc_l_tmp_call_result_n26 = hxc_caxecraft_app_UiText_open((hxc_string){ (const uint8_t *)"assets/caxecraft-runtime-assets.json", 36, true, NULL });
  hxc_l_gc_roots[27] = (const void *)hxc_l_tmp_call_result_n26;
  struct hxc_caxecraft_app_UiText *hxc_l_ui = hxc_l_tmp_call_result_n26;
  struct hxc_caxecraft_content_CreatorWorldStore *hxc_l_tmp_call_result_n27 = hxc_caxecraft_content_CreatorWorldFolder_openCreatorWorldFolder((hxc_string){ (const uint8_t *)".", 1, true, NULL });
  hxc_l_gc_roots[28] = (const void *)hxc_l_tmp_call_result_n27;
  struct hxc_caxecraft_content_ContentPackageStore *hxc_l_tmp_load_result_n28 = hxc_l_contentStore;
  hxc_l_gc_roots[29] = (const void *)hxc_l_tmp_load_result_n28;
  struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n29 = hxc_l_contentRegistry;
  hxc_l_gc_roots[30] = (const void *)hxc_l_tmp_load_result_n29;
  struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n30 = hxc_l_uiCatalog;
  hxc_l_gc_roots[31] = (const void *)hxc_l_tmp_load_result_n30;
  struct hxc_caxecraft_app_UiText *hxc_l_tmp_load_result_n31 = hxc_l_ui;
  hxc_l_gc_roots[32] = (const void *)hxc_l_tmp_load_result_n31;
  struct hxc_caxecraft_content_RuntimeLevelCandidate *hxc_l_tmp_load_result_n32 = hxc_l_loadedCandidate;
  hxc_l_gc_roots[33] = (const void *)hxc_l_tmp_load_result_n32;
  if (hxc_l_tmp_load_result_n32 == NULL)
  {
    abort();
  }
  struct hxc_caxecraft_content_RuntimeLevelReceipt hxc_l_tmp_instance_call_result_n33 = hxc_caxecraft_content_RuntimeLevelCandidate_receipt(hxc_l_tmp_load_result_n32);
  hxc_l_tmp_record_field_logicalPath_receiver_owner_n16 = hxc_l_tmp_instance_call_result_n33;
  struct hxc_caxecraft_content_RuntimeLevelReceipt hxc_l_tmp_record_field_logicalPath_receiver_borrow_result_n34 = hxc_l_tmp_record_field_logicalPath_receiver_owner_n16;
  struct hxc_caxecraft_app_MyWorldsScreen *hxc_l_tmp_managed_class_result_n36 = NULL;
  if (hxc_gc_allocate(&hxc_program_gc, &hxc_caxecraft_app_MyWorldsScreen_descriptor, (void **)&hxc_l_tmp_managed_class_result_n36) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_gc_roots[34] = (const void *)hxc_l_tmp_managed_class_result_n36;
  hxc_compiler_constructor_caxecraft_app_MyWorldsScreen(hxc_l_tmp_managed_class_result_n36, hxc_l_tmp_call_result_n27, hxc_l_tmp_load_result_n28, hxc_l_tmp_load_result_n29, hxc_l_tmp_load_result_n30, hxc_l_tmp_load_result_n31, hxc_l_tmp_record_field_logicalPath_receiver_borrow_result_n34.hxc_logicalPath);
  hxc_l_gc_roots[35] = (const void *)hxc_l_tmp_managed_class_result_n36;
  struct hxc_caxecraft_app_MyWorldsScreen *hxc_l_myWorlds = hxc_l_tmp_managed_class_result_n36;
  hxc_l_gc_roots[36] = (const void *)NULL;
  struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_editorScreen = NULL;
  hxc_l_gc_roots[37] = (const void *)NULL;
  struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_activeLevel = NULL;
  hxc_l_gc_roots[38] = (const void *)hxc_l_loadedCandidate;
  struct hxc_caxecraft_app_PlayableLevelCreationResult hxc_l_tmp_call_result_n38 = hxc_caxecraft_app_ActivePlayableLevel_create(hxc_l_loadedCandidate);
  hxc_l_gc_roots[39] = hxc_l_tmp_call_result_n38.hxc_tag == hxc_caxecraft_app_PlayableLevelCreationResult_PlayableLevelCreated ? (const void *)hxc_l_tmp_call_result_n38.hxc_payload.hxc_PlayableLevelCreated.hxc_owner : NULL;
  struct hxc_caxecraft_app_PlayableLevelCreationResult hxc_l_g_h6904c3060e30 = hxc_l_tmp_call_result_n38;
  hxc_l_gc_roots[40] = hxc_l_g_h6904c3060e30.hxc_tag == hxc_caxecraft_app_PlayableLevelCreationResult_PlayableLevelCreated ? (const void *)hxc_l_g_h6904c3060e30.hxc_payload.hxc_PlayableLevelCreated.hxc_owner : NULL;
  switch (hxc_l_g_h6904c3060e30.hxc_tag) {
    case hxc_caxecraft_app_PlayableLevelCreationResult_PlayableLevelCreated:
      {
        break;
      }
    case hxc_caxecraft_app_PlayableLevelCreationResult_PlayableLevelCreationRejected:
      {
        if (hxc_io_println((hxc_string){ (const uint8_t *)"caxecraft: initial level lacks required playable bindings", 57, true, NULL }) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_record_f6127605_destroy(&hxc_l_tmp_record_field_logicalPath_receiver_owner_n16);
        hxc_enum_fcb4401b_destroy(&hxc_l_g_h14daa0fd57c5);
        if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
        {
          abort();
        }
        return;
      }
    default:
      {
        abort();
      }
  }
  hxc_l_gc_roots[41] = hxc_l_g_h6904c3060e30.hxc_tag == hxc_caxecraft_app_PlayableLevelCreationResult_PlayableLevelCreated ? (const void *)hxc_l_g_h6904c3060e30.hxc_payload.hxc_PlayableLevelCreated.hxc_owner : NULL;
  if (hxc_l_g_h6904c3060e30.hxc_tag != hxc_caxecraft_app_PlayableLevelCreationResult_PlayableLevelCreated)
  {
    abort();
  }
  struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_enum_payload_project_n41 = hxc_l_g_h6904c3060e30.hxc_payload.hxc_PlayableLevelCreated.hxc_owner;
  hxc_l_gc_roots[42] = (const void *)hxc_l_tmp_enum_payload_project_n41;
  struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_value = hxc_l_tmp_enum_payload_project_n41;
  hxc_l_gc_roots[43] = (const void *)hxc_l_value;
  hxc_l_activeLevel = hxc_l_value;
  hxc_l_gc_roots[44] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_runtime : NULL;
  hxc_l_gc_roots[45] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
  hxc_l_gc_roots[46] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
  hxc_l_gc_roots[47] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
  hxc_l_gc_roots[48] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
  hxc_l_activeEditorTestPlay = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false };
  hxc_l_gc_roots[49] = (const void *)NULL;
  struct hxc_caxecraft_content_CampaignManifest *hxc_l_campaign = NULL;
  hxc_l_gc_roots[50] = (const void *)NULL;
  struct hxc_caxecraft_content_CampaignLevel *hxc_l_campaignLevel = NULL;
  hxc_l_gc_roots[51] = (const void *)NULL;
  struct hxc_caxecraft_content_CampaignLevel *hxc_l_pendingCampaignLevel = NULL;
  hxc_l_gc_roots[52] = (const void *)NULL;
  struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_pendingCampaignPortal = NULL;
  hxc_l_pendingCampaignLabel = (hxc_string){ (const uint8_t *)"", 0, true, NULL };
  if (hxc_string_retain(hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
  {
    abort();
  }
  bool hxc_l_loadingFramePresented = false;
  hxc_l_gc_roots[53] = (const void *)hxc_l_contentStore;
  struct hxc_caxecraft_content_CampaignPackageLoadResult hxc_l_tmp_call_result_n44 = hxc_caxecraft_content_CampaignRuntime_loadCampaignManifest(hxc_l_contentStore, (hxc_string){ (const uint8_t *)"campaigns/first-adventure/campaign.json", 39, true, NULL });
  hxc_l_gc_roots[54] = hxc_l_tmp_call_result_n44.hxc_tag == hxc_caxecraft_content_CampaignPackageLoadResult_CampaignPackageReady ? (const void *)hxc_l_tmp_call_result_n44.hxc_payload.hxc_CampaignPackageReady.hxc_manifest : NULL;
  hxc_l_g_h9bff203efd84 = hxc_l_tmp_call_result_n44;
  hxc_l_gc_roots[55] = hxc_l_g_h9bff203efd84.hxc_tag == hxc_caxecraft_content_CampaignPackageLoadResult_CampaignPackageReady ? (const void *)hxc_l_g_h9bff203efd84.hxc_payload.hxc_CampaignPackageReady.hxc_manifest : NULL;
  switch (hxc_l_g_h9bff203efd84.hxc_tag) {
    case hxc_caxecraft_content_CampaignPackageLoadResult_CampaignPackageReady:
      {
        hxc_l_gc_roots[56] = hxc_l_g_h9bff203efd84.hxc_tag == hxc_caxecraft_content_CampaignPackageLoadResult_CampaignPackageReady ? (const void *)hxc_l_g_h9bff203efd84.hxc_payload.hxc_CampaignPackageReady.hxc_manifest : NULL;
        if (hxc_l_g_h9bff203efd84.hxc_tag != hxc_caxecraft_content_CampaignPackageLoadResult_CampaignPackageReady)
        {
          abort();
        }
        struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_enum_payload_project_n47 = hxc_l_g_h9bff203efd84.hxc_payload.hxc_CampaignPackageReady.hxc_manifest;
        hxc_l_gc_roots[57] = (const void *)hxc_l_tmp_enum_payload_project_n47;
        struct hxc_caxecraft_content_CampaignManifest *hxc_l_manifest = hxc_l_tmp_enum_payload_project_n47;
        struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n48 = hxc_l_manifest;
        hxc_l_gc_roots[58] = (const void *)hxc_l_tmp_load_result_n48;
        if (hxc_l_tmp_load_result_n48 == NULL)
        {
          abort();
        }
        struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n49 = (*hxc_l_tmp_load_result_n48).hxc_admittedLevels;
        hxc_l_gc_roots[59] = (const void *)hxc_l_tmp_class_field_load_result_n49;
        hxc_l_gc_roots[60] = (const void *)hxc_l_manifest;
        int32_t hxc_l_tmp_class_field_load_result_n51 = (*hxc_l_manifest).hxc_entryIndexValue;
        struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_array_get_result_n52;
        if (hxc_array_ref_get_copy(hxc_l_tmp_class_field_load_result_n49, (size_t)hxc_l_tmp_class_field_load_result_n51, &hxc_l_tmp_array_get_result_n52) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_gc_roots[61] = (const void *)hxc_l_tmp_array_get_result_n52;
        struct hxc_caxecraft_content_CampaignLevel *hxc_l_entry = hxc_l_tmp_array_get_result_n52;
        struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n53 = hxc_l_entry;
        hxc_l_gc_roots[62] = (const void *)hxc_l_tmp_load_result_n53;
        if (hxc_l_tmp_load_result_n53 == NULL)
        {
          abort();
        }
        hxc_string hxc_l_tmp_class_field_load_result_n54 = (*hxc_l_tmp_load_result_n53).hxc_logicalPath;
        struct hxc_caxecraft_content_RuntimeLevelCandidate *hxc_l_tmp_load_result_n55 = hxc_l_loadedCandidate;
        hxc_l_gc_roots[63] = (const void *)hxc_l_tmp_load_result_n55;
        if (hxc_l_tmp_load_result_n55 == NULL)
        {
          abort();
        }
        struct hxc_caxecraft_content_RuntimeLevelReceipt hxc_l_tmp_instance_call_result_n56 = hxc_caxecraft_content_RuntimeLevelCandidate_receipt(hxc_l_tmp_load_result_n55);
        hxc_l_tmp_record_field_logicalPath_receiver_owner_n31 = hxc_l_tmp_instance_call_result_n56;
        bool hxc_l_tmp_string_equality_result_n32 = !(hxc_l_tmp_class_field_load_result_n54.data == NULL || hxc_l_tmp_record_field_logicalPath_receiver_owner_n31.hxc_logicalPath.data == NULL ? hxc_l_tmp_class_field_load_result_n54.data == hxc_l_tmp_record_field_logicalPath_receiver_owner_n31.hxc_logicalPath.data : hxc_l_tmp_class_field_load_result_n54.byte_length == hxc_l_tmp_record_field_logicalPath_receiver_owner_n31.hxc_logicalPath.byte_length && (hxc_l_tmp_class_field_load_result_n54.byte_length == 0 || memcmp(hxc_l_tmp_class_field_load_result_n54.data, hxc_l_tmp_record_field_logicalPath_receiver_owner_n31.hxc_logicalPath.data, hxc_l_tmp_class_field_load_result_n54.byte_length) == 0));
        bool hxc_l_tmp_string_equality_result_result_n60 = hxc_l_tmp_string_equality_result_n32;
        hxc_record_f6127605_destroy(&hxc_l_tmp_record_field_logicalPath_receiver_owner_n31);
        if (hxc_l_tmp_string_equality_result_result_n60)
        {
          if (hxc_io_println((hxc_string){ (const uint8_t *)"caxecraft: campaign entry does not match the active map", 55, true, NULL }) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_enum_4b68fff2_destroy(&hxc_l_g_h9bff203efd84);
          if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_optional_8b5f84c1_destroy(&hxc_l_activeEditorTestPlay);
          hxc_record_f6127605_destroy(&hxc_l_tmp_record_field_logicalPath_receiver_owner_n16);
          hxc_enum_fcb4401b_destroy(&hxc_l_g_h14daa0fd57c5);
          if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
          {
            abort();
          }
          return;
        }
        else
        {
          hxc_l_gc_roots[65] = (const void *)hxc_l_manifest;
          hxc_l_campaign = hxc_l_manifest;
          hxc_l_gc_roots[66] = (const void *)hxc_l_entry;
          hxc_l_campaignLevel = hxc_l_entry;
        }
        break;
      }
    case hxc_caxecraft_content_CampaignPackageLoadResult_CampaignPackageRejected:
      {
        hxc_l_gc_roots[64] = hxc_l_g_h9bff203efd84.hxc_tag == hxc_caxecraft_content_CampaignPackageLoadResult_CampaignPackageReady ? (const void *)hxc_l_g_h9bff203efd84.hxc_payload.hxc_CampaignPackageReady.hxc_manifest : NULL;
        if (hxc_l_g_h9bff203efd84.hxc_tag != hxc_caxecraft_content_CampaignPackageLoadResult_CampaignPackageRejected)
        {
          abort();
        }
        struct hxc_caxecraft_content_CampaignPackageLoadError hxc_l_tmp_enum_payload_project_n64 = hxc_l_g_h9bff203efd84.hxc_payload.hxc_CampaignPackageRejected.hxc_error;
        hxc_l_gerror = hxc_l_tmp_enum_payload_project_n64;
        if (hxc_enum_7e02e9cb_retain(&hxc_l_gerror) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_l_gerror.hxc_tag == hxc_caxecraft_content_CampaignPackageLoadError_CampaignManifestSourceRejected)
        {
          if (hxc_l_gerror.hxc_tag != hxc_caxecraft_content_CampaignPackageLoadError_CampaignManifestSourceRejected)
          {
            abort();
          }
          struct hxc_caxecraft_content_ContentPackageError hxc_l_tmp_enum_payload_project_n67 = hxc_l_gerror.hxc_payload.hxc_CampaignManifestSourceRejected.hxc_error;
          if (hxc_l_tmp_enum_payload_project_n67.hxc_tag == hxc_caxecraft_content_ContentPackageError_EntryMissing)
          {
            if (hxc_io_println((hxc_string){ (const uint8_t *)"caxecraft: campaign-source=standalone-map", 41, true, NULL }) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_enum_7e02e9cb_destroy(&hxc_l_gerror);
          }
          else
          {
            if (hxc_io_println((hxc_string){ (const uint8_t *)"caxecraft: campaign manifest rejected: campaigns/first-adventure/campaign.json", 78, true, NULL }) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_enum_7e02e9cb_destroy(&hxc_l_gerror);
            hxc_enum_4b68fff2_destroy(&hxc_l_g_h9bff203efd84);
            if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_optional_8b5f84c1_destroy(&hxc_l_activeEditorTestPlay);
            hxc_record_f6127605_destroy(&hxc_l_tmp_record_field_logicalPath_receiver_owner_n16);
            hxc_enum_fcb4401b_destroy(&hxc_l_g_h14daa0fd57c5);
            if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
            {
              abort();
            }
            return;
          }
        }
        else
        {
          if (hxc_io_println((hxc_string){ (const uint8_t *)"caxecraft: campaign manifest rejected: campaigns/first-adventure/campaign.json", 78, true, NULL }) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_enum_7e02e9cb_destroy(&hxc_l_gerror);
          hxc_enum_4b68fff2_destroy(&hxc_l_g_h9bff203efd84);
          if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_optional_8b5f84c1_destroy(&hxc_l_activeEditorTestPlay);
          hxc_record_f6127605_destroy(&hxc_l_tmp_record_field_logicalPath_receiver_owner_n16);
          hxc_enum_fcb4401b_destroy(&hxc_l_g_h14daa0fd57c5);
          if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
          {
            abort();
          }
          return;
        }
        break;
      }
    default:
      {
        abort();
      }
  }
  struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n68 = hxc_l_campaignLevel;
  hxc_l_gc_roots[67] = (const void *)hxc_l_tmp_load_result_n68;
  hxc_l_gc_roots[68] = (const void *)NULL;
  hxc_string hxc_l_tmp_conditional_managed_result_n35 = { 0 };
  if (hxc_l_tmp_load_result_n68 == NULL)
  {
    struct hxc_caxecraft_content_RuntimeLevelCandidate *hxc_l_tmp_load_result_n69 = hxc_l_loadedCandidate;
    hxc_l_gc_roots[69] = (const void *)hxc_l_tmp_load_result_n69;
    if (hxc_l_tmp_load_result_n69 == NULL)
    {
      abort();
    }
    struct hxc_caxecraft_content_RuntimeLevelReceipt hxc_l_tmp_instance_call_result_n70 = hxc_caxecraft_content_RuntimeLevelCandidate_receipt(hxc_l_tmp_load_result_n69);
    hxc_l_tmp_record_field_logicalPath_receiver_owner_n36 = hxc_l_tmp_instance_call_result_n70;
    hxc_l_tmp_conditional_managed_result_n35 = hxc_l_tmp_record_field_logicalPath_receiver_owner_n36.hxc_logicalPath;
    if (hxc_string_retain(hxc_l_tmp_conditional_managed_result_n35) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_record_f6127605_destroy(&hxc_l_tmp_record_field_logicalPath_receiver_owner_n36);
  }
  else
  {
    struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n73 = hxc_l_campaignLevel;
    hxc_l_gc_roots[70] = (const void *)hxc_l_tmp_load_result_n73;
    if (hxc_l_tmp_load_result_n73 == NULL)
    {
      abort();
    }
    hxc_string hxc_l_tmp_class_field_load_result_n74 = (*hxc_l_tmp_load_result_n73).hxc_id;
    hxc_l_tmp_conditional_managed_result_n35 = hxc_l_tmp_class_field_load_result_n74;
    if (hxc_string_retain(hxc_l_tmp_conditional_managed_result_n35) != HXC_STATUS_OK)
    {
      abort();
    }
  }
  hxc_string hxc_l_tmp_conditional_managed_move_result_n75 = hxc_l_tmp_conditional_managed_result_n35;
  hxc_l_levelLabel = hxc_l_tmp_conditional_managed_move_result_n75;
  int32_t hxc_l_selectedCampaignLevelIndex = 0;
  struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n76 = hxc_l_campaign;
  hxc_l_gc_roots[71] = (const void *)hxc_l_tmp_load_result_n76;
  hxc_l_gc_roots[72] = (const void *)NULL;
  bool hxc_l_tmp_short_circuit_result_n38 = hxc_l_tmp_load_result_n76 != NULL;
  if (hxc_l_tmp_load_result_n76 != NULL)
  {
    hxc_l_gc_roots[73] = (const void *)hxc_l_campaignLevel;
    hxc_l_gc_roots[74] = (const void *)NULL;
    hxc_l_tmp_short_circuit_result_n38 = hxc_l_campaignLevel != NULL;
  }
  if (hxc_l_tmp_short_circuit_result_n38)
  {
    int32_t hxc_l_g_hccea2de18028 = 0;
    struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n79 = hxc_l_campaign;
    hxc_l_gc_roots[75] = (const void *)hxc_l_tmp_load_result_n79;
    if (hxc_l_tmp_load_result_n79 == NULL)
    {
      abort();
    }
    struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n80 = (*hxc_l_tmp_load_result_n79).hxc_admittedLevels;
    hxc_l_gc_roots[76] = (const void *)hxc_l_tmp_class_field_load_result_n80;
    int32_t hxc_l_tmp_array_length_result_n81;
    if (hxc_array_ref_length(hxc_l_tmp_class_field_load_result_n80, &hxc_l_tmp_array_length_result_n81) != HXC_STATUS_OK)
    {
      abort();
    }
    int32_t hxc_l_g1_hfe9c43b0e06b = hxc_l_tmp_array_length_result_n81;
    while (1)
    {
      int32_t hxc_l_tmp_load_result_n82 = hxc_l_g_hccea2de18028;
      if (!(hxc_l_tmp_load_result_n82 < hxc_l_g1_hfe9c43b0e06b))
      {
        break;
      }
      int32_t hxc_l_tmp_increment_load_result_n84 = hxc_l_g_hccea2de18028;
      hxc_l_g_hccea2de18028 = hxc_i32_add_wrapping(hxc_l_tmp_increment_load_result_n84, 1);
      int32_t hxc_l_index_ha97e289e496c = hxc_l_tmp_increment_load_result_n84;
      struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n85 = hxc_l_campaign;
      hxc_l_gc_roots[92] = (const void *)hxc_l_tmp_load_result_n85;
      if (hxc_l_tmp_load_result_n85 == NULL)
      {
        abort();
      }
      struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n86 = (*hxc_l_tmp_load_result_n85).hxc_admittedLevels;
      hxc_l_gc_roots[93] = (const void *)hxc_l_tmp_class_field_load_result_n86;
      struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_array_get_result_n88;
      if (hxc_array_ref_get_copy(hxc_l_tmp_class_field_load_result_n86, (size_t)hxc_l_index_ha97e289e496c, &hxc_l_tmp_array_get_result_n88) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_l_gc_roots[94] = (const void *)hxc_l_tmp_array_get_result_n88;
      if (hxc_l_tmp_array_get_result_n88 == NULL)
      {
        abort();
      }
      hxc_string hxc_l_tmp_class_field_load_result_n89 = (*hxc_l_tmp_array_get_result_n88).hxc_id;
      struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n90 = hxc_l_campaignLevel;
      hxc_l_gc_roots[95] = (const void *)hxc_l_tmp_load_result_n90;
      if (hxc_l_tmp_load_result_n90 == NULL)
      {
        abort();
      }
      hxc_string hxc_l_tmp_class_field_load_result_n91 = (*hxc_l_tmp_load_result_n90).hxc_id;
      bool hxc_l_tmp_string_equality_result_n42 = hxc_l_tmp_class_field_load_result_n89.data == NULL || hxc_l_tmp_class_field_load_result_n91.data == NULL ? hxc_l_tmp_class_field_load_result_n89.data == hxc_l_tmp_class_field_load_result_n91.data : hxc_l_tmp_class_field_load_result_n89.byte_length == hxc_l_tmp_class_field_load_result_n91.byte_length && (hxc_l_tmp_class_field_load_result_n89.byte_length == 0 || memcmp(hxc_l_tmp_class_field_load_result_n89.data, hxc_l_tmp_class_field_load_result_n91.data, hxc_l_tmp_class_field_load_result_n89.byte_length) == 0);
      if (hxc_l_tmp_string_equality_result_n42)
      {
        hxc_l_selectedCampaignLevelIndex = hxc_l_index_ha97e289e496c;
      }
    }
  }
  struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_load_result_n95 = hxc_l_activeLevel;
  hxc_l_gc_roots[77] = (const void *)hxc_l_tmp_load_result_n95;
  if (hxc_l_tmp_load_result_n95 == NULL)
  {
    abort();
  }
  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_class_field_load_result_n96 = (*hxc_l_tmp_load_result_n95).hxc_activeView;
  hxc_l_gc_roots[78] = (const void *)hxc_l_tmp_class_field_load_result_n96;
  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_initialLevel = hxc_l_tmp_class_field_load_result_n96;
  hxc_l_gc_roots[79] = (const void *)hxc_l_activeLevel;
  struct hxc_caxecraft_content_ActiveContent *hxc_l_tmp_class_field_load_result_n98 = (*hxc_l_activeLevel).hxc_content;
  hxc_l_gc_roots[80] = (const void *)hxc_l_tmp_class_field_load_result_n98;
  if (hxc_l_tmp_class_field_load_result_n98 == NULL)
  {
    abort();
  }
  struct hxc_caxecraft_content_LoadedContentGeneration *hxc_l_tmp_class_field_load_result_n99 = (*hxc_l_tmp_class_field_load_result_n98).hxc_active;
  hxc_l_gc_roots[81] = (const void *)hxc_l_tmp_class_field_load_result_n99;
  if (hxc_l_tmp_class_field_load_result_n99 == NULL)
  {
    abort();
  }
  struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_class_field_load_result_n100 = (*hxc_l_tmp_class_field_load_result_n99).hxc_ownedSession;
  hxc_l_gc_roots[82] = (const void *)hxc_l_tmp_class_field_load_result_n100;
  struct hxc_caxecraft_domain_GameSession *hxc_l_initialSession = hxc_l_tmp_class_field_load_result_n100;
  struct hxc_caxecraft_content_RuntimeLevelCandidate *hxc_l_tmp_load_result_n101 = hxc_l_loadedCandidate;
  hxc_l_gc_roots[83] = (const void *)hxc_l_tmp_load_result_n101;
  if (hxc_l_tmp_load_result_n101 == NULL)
  {
    abort();
  }
  struct hxc_caxecraft_content_RuntimeLevelReceipt hxc_l_tmp_instance_call_result_n102 = hxc_caxecraft_content_RuntimeLevelCandidate_receipt(hxc_l_tmp_load_result_n101);
  hxc_l_receipt = hxc_l_tmp_instance_call_result_n102;
  if (hxc_io_println((hxc_string){ (const uint8_t *)"caxecraft: content-source=runtime-package", 41, true, NULL }) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_string_concat_result_n104 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
  if (hxc_string_concat_ref((hxc_string){ (const uint8_t *)"caxecraft: content-path=", 24, true, NULL }, hxc_l_receipt.hxc_logicalPath, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n104) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_tmp_sys_println_string_argument_owner_n46 = hxc_l_tmp_string_concat_result_n104;
  if (hxc_io_println(hxc_l_tmp_sys_println_string_argument_owner_n46) != HXC_STATUS_OK)
  {
    if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n46) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_record_f6127605_destroy(&hxc_l_receipt);
    if (hxc_string_release(&hxc_l_levelLabel) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_enum_4b68fff2_destroy(&hxc_l_g_h9bff203efd84);
    if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_optional_8b5f84c1_destroy(&hxc_l_activeEditorTestPlay);
    hxc_record_f6127605_destroy(&hxc_l_tmp_record_field_logicalPath_receiver_owner_n16);
    hxc_enum_fcb4401b_destroy(&hxc_l_g_h14daa0fd57c5);
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    abort();
  }
  if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n46) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_std_string_int_result_n107 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
  if (hxc_string_from_int32(hxc_l_receipt.hxc_inputHash, hxc_default_allocator(), &hxc_l_tmp_std_string_int_result_n107) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_tmp_string_concat_right_owner_n47 = hxc_l_tmp_std_string_int_result_n107;
  hxc_string hxc_l_tmp_string_concat_result_n109 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
  if (hxc_string_concat_ref((hxc_string){ (const uint8_t *)"caxecraft: content-input-hash=", 30, true, NULL }, hxc_l_tmp_string_concat_right_owner_n47, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n109) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_tmp_sys_println_string_argument_owner_n48 = hxc_l_tmp_string_concat_result_n109;
  if (hxc_io_println(hxc_l_tmp_sys_println_string_argument_owner_n48) != HXC_STATUS_OK)
  {
    if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n48) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n47) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_record_f6127605_destroy(&hxc_l_receipt);
    if (hxc_string_release(&hxc_l_levelLabel) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_enum_4b68fff2_destroy(&hxc_l_g_h9bff203efd84);
    if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_optional_8b5f84c1_destroy(&hxc_l_activeEditorTestPlay);
    hxc_record_f6127605_destroy(&hxc_l_tmp_record_field_logicalPath_receiver_owner_n16);
    hxc_enum_fcb4401b_destroy(&hxc_l_g_h14daa0fd57c5);
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    abort();
  }
  if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n48) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n47) != HXC_STATUS_OK)
  {
    abort();
  }
  struct hxc_caxecraft_content_RuntimeContentGeneration *hxc_l_tmp_load_result_n111 = hxc_l_runtimeContent;
  hxc_l_gc_roots[84] = (const void *)hxc_l_tmp_load_result_n111;
  if (hxc_l_tmp_load_result_n111 == NULL)
  {
    abort();
  }
  struct hxc_caxecraft_content_RuntimeLevelCandidate *hxc_l_tmp_class_field_load_result_n112 = (*hxc_l_tmp_load_result_n111).hxc_loadedLevel;
  hxc_l_gc_roots[85] = (const void *)hxc_l_tmp_class_field_load_result_n112;
  if (hxc_l_tmp_class_field_load_result_n112 == NULL)
  {
    abort();
  }
  struct hxc_caxecraft_content_LoadedContentGeneration *hxc_l_tmp_class_field_load_result_n113 = (*hxc_l_tmp_class_field_load_result_n112).hxc_loadedGeneration;
  hxc_l_gc_roots[86] = (const void *)hxc_l_tmp_class_field_load_result_n113;
  if (hxc_l_tmp_class_field_load_result_n113 == NULL)
  {
    abort();
  }
  int32_t hxc_l_tmp_class_field_load_result_n114 = (*hxc_l_tmp_class_field_load_result_n113).hxc_generationIdValue;
  hxc_string hxc_l_tmp_std_string_int_result_n115 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
  if (hxc_string_from_int32(hxc_l_tmp_class_field_load_result_n114, hxc_default_allocator(), &hxc_l_tmp_std_string_int_result_n115) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_tmp_string_concat_right_owner_n49 = hxc_l_tmp_std_string_int_result_n115;
  hxc_string hxc_l_tmp_string_concat_result_n117 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
  if (hxc_string_concat_ref((hxc_string){ (const uint8_t *)"caxecraft: content-generation=", 30, true, NULL }, hxc_l_tmp_string_concat_right_owner_n49, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n117) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_tmp_sys_println_string_argument_owner_n50 = hxc_l_tmp_string_concat_result_n117;
  if (hxc_io_println(hxc_l_tmp_sys_println_string_argument_owner_n50) != HXC_STATUS_OK)
  {
    if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n50) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n49) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_record_f6127605_destroy(&hxc_l_receipt);
    if (hxc_string_release(&hxc_l_levelLabel) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_enum_4b68fff2_destroy(&hxc_l_g_h9bff203efd84);
    if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_optional_8b5f84c1_destroy(&hxc_l_activeEditorTestPlay);
    hxc_record_f6127605_destroy(&hxc_l_tmp_record_field_logicalPath_receiver_owner_n16);
    hxc_enum_fcb4401b_destroy(&hxc_l_g_h14daa0fd57c5);
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    abort();
  }
  if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n50) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n49) != HXC_STATUS_OK)
  {
    abort();
  }
  struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n119 = hxc_l_initialSession;
  hxc_l_gc_roots[87] = (const void *)hxc_l_tmp_load_result_n119;
  if (hxc_l_tmp_load_result_n119 == NULL)
  {
    abort();
  }
  struct hxc_array_ref *hxc_l_tmp_instance_call_result_n120 = hxc_caxecraft_domain_GameSession_actorControllerStateSnapshots(hxc_l_tmp_load_result_n119);
  hxc_l_initialActorPhases = hxc_l_tmp_instance_call_result_n120;
  struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n121 = hxc_l_initialSession;
  hxc_l_gc_roots[88] = (const void *)hxc_l_tmp_load_result_n121;
  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n122 = hxc_l_initialLevel;
  hxc_l_gc_roots[89] = (const void *)hxc_l_tmp_load_result_n122;
  struct hxc_array_ref *hxc_l_tmp_call_result_n124 = hxc_caxecraft_app_EnemyRoster_observeEnemies(hxc_l_tmp_load_result_n121, hxc_l_tmp_load_result_n122, hxc_l_initialActorPhases);
  hxc_l_initialEnemies = hxc_l_tmp_call_result_n124;
  struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n125 = hxc_l_initialSession;
  hxc_l_gc_roots[90] = (const void *)hxc_l_tmp_load_result_n125;
  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n126 = hxc_l_initialLevel;
  hxc_l_gc_roots[91] = (const void *)hxc_l_tmp_load_result_n126;
  bool hxc_l_tmp_call_result_n128 = hxc_caxecraft_app_CaxecraftApp_dialogueActorsAreValid(hxc_l_tmp_load_result_n125, hxc_l_tmp_load_result_n126, hxc_l_initialActorPhases);
  bool hxc_l_tmp_short_circuit_result_n53 = !hxc_l_tmp_call_result_n128;
  if (!!hxc_l_tmp_call_result_n128)
  {
    bool hxc_l_tmp_array_reference_equality_result_n54 = hxc_l_initialEnemies == NULL;
    hxc_l_tmp_short_circuit_result_n53 = hxc_l_tmp_array_reference_equality_result_n54;
  }
  if (hxc_l_tmp_short_circuit_result_n53)
  {
    if (hxc_io_println((hxc_string){ (const uint8_t *)"caxecraft: first level rejected: an actor or enemy has no valid state", 69, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_ref_release(hxc_l_initialEnemies) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_ref_release(hxc_l_initialActorPhases) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_record_f6127605_destroy(&hxc_l_receipt);
    if (hxc_string_release(&hxc_l_levelLabel) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_enum_4b68fff2_destroy(&hxc_l_g_h9bff203efd84);
    if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_optional_8b5f84c1_destroy(&hxc_l_activeEditorTestPlay);
    hxc_record_f6127605_destroy(&hxc_l_tmp_record_field_logicalPath_receiver_owner_n16);
    hxc_enum_fcb4401b_destroy(&hxc_l_g_h14daa0fd57c5);
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return;
  }
  struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n132 = hxc_l_initialSession;
  hxc_l_gc_roots[96] = (const void *)hxc_l_tmp_load_result_n132;
  if (hxc_l_tmp_load_result_n132 == NULL)
  {
    abort();
  }
  struct hxc_caxecraft_domain_GameView hxc_l_tmp_instance_call_result_n133 = hxc_caxecraft_domain_GameSession_view(hxc_l_tmp_load_result_n132);
  hxc_l_initialPresentation = hxc_l_tmp_instance_call_result_n133;
  if (!hxc_l_initialPresentation.hxc_valid)
  {
    if (hxc_io_println((hxc_string){ (const uint8_t *)"caxecraft: first level rejected: the player has no valid state", 62, true, NULL }) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_record_afcab840_destroy(&hxc_l_initialPresentation);
    if (hxc_array_ref_release(hxc_l_initialEnemies) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_ref_release(hxc_l_initialActorPhases) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_record_f6127605_destroy(&hxc_l_receipt);
    if (hxc_string_release(&hxc_l_levelLabel) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_enum_4b68fff2_destroy(&hxc_l_g_h9bff203efd84);
    if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_optional_8b5f84c1_destroy(&hxc_l_activeEditorTestPlay);
    hxc_record_f6127605_destroy(&hxc_l_tmp_record_field_logicalPath_receiver_owner_n16);
    hxc_enum_fcb4401b_destroy(&hxc_l_g_h14daa0fd57c5);
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return;
  }
  int32_t hxc_l_windowFlags = hxc_i32_bit_or(64, 4);
  hxc_l_windowFlags = hxc_i32_bit_or(hxc_l_windowFlags, 8192);
  SetConfigFlags((uint32_t)hxc_l_windowFlags);
  InitWindow((int32_t)1280, (int32_t)720, "Caxecraft \342\200\224 Haxe shaped into careful C");
  bool hxc_l_tmp_native_call_result_n137 = IsWindowReady();
  if (!hxc_l_tmp_native_call_result_n137)
  {
    hxc_record_afcab840_destroy(&hxc_l_initialPresentation);
    if (hxc_array_ref_release(hxc_l_initialEnemies) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_ref_release(hxc_l_initialActorPhases) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_record_f6127605_destroy(&hxc_l_receipt);
    if (hxc_string_release(&hxc_l_levelLabel) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_enum_4b68fff2_destroy(&hxc_l_g_h9bff203efd84);
    if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_optional_8b5f84c1_destroy(&hxc_l_activeEditorTestPlay);
    hxc_record_f6127605_destroy(&hxc_l_tmp_record_field_logicalPath_receiver_owner_n16);
    hxc_enum_fcb4401b_destroy(&hxc_l_g_h14daa0fd57c5);
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return;
  }
  SetWindowMinSize((int32_t)800, (int32_t)450);
  SetExitKey((int32_t)0);
  SetTargetFPS((int32_t)120);
  EnableCursor();
  struct hxc_caxecraft_app_UiText *hxc_l_tmp_load_result_n138 = hxc_l_ui;
  hxc_l_gc_roots[97] = (const void *)hxc_l_tmp_load_result_n138;
  if (hxc_l_tmp_load_result_n138 == NULL)
  {
    abort();
  }
  hxc_caxecraft_app_UiText_styleEditorControls(hxc_l_tmp_load_result_n138);
  hxc_string hxc_l_tmp_cstring_ref_constant_owner_n58 = (hxc_string){ (const uint8_t *)"assets/showcase/title-panorama.png", 34, true, NULL };
  hxc_borrowed_cstring hxc_l_tmp_string_borrow_cstring_result_n140 = HXC_BORROWED_CSTRING_INITIALIZER;
  if (hxc_string_borrow_cstring(&hxc_l_tmp_cstring_ref_constant_owner_n58, &hxc_l_tmp_string_borrow_cstring_result_n140) != HXC_STATUS_OK)
  {
    abort();
  }
  struct Texture hxc_l_tmp_native_call_result_n141 = LoadTexture(hxc_l_tmp_string_borrow_cstring_result_n140.data);
  struct Texture hxc_l_titleTexture = hxc_l_tmp_native_call_result_n141;
  bool hxc_l_tmp_native_call_result_n143 = IsTextureValid(hxc_l_titleTexture);
  bool hxc_l_titleTextureReady = hxc_l_tmp_native_call_result_n143;
  hxc_string hxc_l_tmp_cstring_ref_constant_owner_n61 = (hxc_string){ (const uint8_t *)"assets/branding/caxecraft-wordmark.png", 38, true, NULL };
  hxc_borrowed_cstring hxc_l_tmp_string_borrow_cstring_result_n145 = HXC_BORROWED_CSTRING_INITIALIZER;
  if (hxc_string_borrow_cstring(&hxc_l_tmp_cstring_ref_constant_owner_n61, &hxc_l_tmp_string_borrow_cstring_result_n145) != HXC_STATUS_OK)
  {
    abort();
  }
  struct Texture hxc_l_tmp_native_call_result_n146 = LoadTexture(hxc_l_tmp_string_borrow_cstring_result_n145.data);
  struct Texture hxc_l_wordmarkTexture = hxc_l_tmp_native_call_result_n146;
  bool hxc_l_tmp_native_call_result_n148 = IsTextureValid(hxc_l_wordmarkTexture);
  bool hxc_l_wordmarkTextureReady = hxc_l_tmp_native_call_result_n148;
  hxc_string hxc_l_tmp_cstring_ref_constant_owner_n64 = (hxc_string){ (const uint8_t *)"assets/atlases/hud.png", 22, true, NULL };
  hxc_borrowed_cstring hxc_l_tmp_string_borrow_cstring_result_n150 = HXC_BORROWED_CSTRING_INITIALIZER;
  if (hxc_string_borrow_cstring(&hxc_l_tmp_cstring_ref_constant_owner_n64, &hxc_l_tmp_string_borrow_cstring_result_n150) != HXC_STATUS_OK)
  {
    abort();
  }
  struct Texture hxc_l_tmp_native_call_result_n151 = LoadTexture(hxc_l_tmp_string_borrow_cstring_result_n150.data);
  struct Texture hxc_l_hudTexture = hxc_l_tmp_native_call_result_n151;
  bool hxc_l_tmp_native_call_result_n153 = IsTextureValid(hxc_l_hudTexture);
  bool hxc_l_hudTextureReady = hxc_l_tmp_native_call_result_n153;
  hxc_string hxc_l_tmp_cstring_ref_constant_owner_n67 = (hxc_string){ (const uint8_t *)"assets/atlases/items.png", 24, true, NULL };
  hxc_borrowed_cstring hxc_l_tmp_string_borrow_cstring_result_n155 = HXC_BORROWED_CSTRING_INITIALIZER;
  if (hxc_string_borrow_cstring(&hxc_l_tmp_cstring_ref_constant_owner_n67, &hxc_l_tmp_string_borrow_cstring_result_n155) != HXC_STATUS_OK)
  {
    abort();
  }
  struct Texture hxc_l_tmp_native_call_result_n156 = LoadTexture(hxc_l_tmp_string_borrow_cstring_result_n155.data);
  struct Texture hxc_l_itemTexture = hxc_l_tmp_native_call_result_n156;
  bool hxc_l_tmp_native_call_result_n158 = IsTextureValid(hxc_l_itemTexture);
  bool hxc_l_itemTextureReady = hxc_l_tmp_native_call_result_n158;
  hxc_string hxc_l_tmp_cstring_ref_constant_owner_n70 = (hxc_string){ (const uint8_t *)"assets/atlases/adventure-items.png", 34, true, NULL };
  hxc_borrowed_cstring hxc_l_tmp_string_borrow_cstring_result_n160 = HXC_BORROWED_CSTRING_INITIALIZER;
  if (hxc_string_borrow_cstring(&hxc_l_tmp_cstring_ref_constant_owner_n70, &hxc_l_tmp_string_borrow_cstring_result_n160) != HXC_STATUS_OK)
  {
    abort();
  }
  struct Texture hxc_l_tmp_native_call_result_n161 = LoadTexture(hxc_l_tmp_string_borrow_cstring_result_n160.data);
  struct Texture hxc_l_adventureItemTexture = hxc_l_tmp_native_call_result_n161;
  bool hxc_l_tmp_native_call_result_n163 = IsTextureValid(hxc_l_adventureItemTexture);
  bool hxc_l_adventureItemTextureReady = hxc_l_tmp_native_call_result_n163;
  hxc_string hxc_l_tmp_cstring_ref_constant_owner_n73 = (hxc_string){ (const uint8_t *)"assets/atlases/entities.png", 27, true, NULL };
  hxc_borrowed_cstring hxc_l_tmp_string_borrow_cstring_result_n165 = HXC_BORROWED_CSTRING_INITIALIZER;
  if (hxc_string_borrow_cstring(&hxc_l_tmp_cstring_ref_constant_owner_n73, &hxc_l_tmp_string_borrow_cstring_result_n165) != HXC_STATUS_OK)
  {
    abort();
  }
  struct Texture hxc_l_tmp_native_call_result_n166 = LoadTexture(hxc_l_tmp_string_borrow_cstring_result_n165.data);
  struct Texture hxc_l_entityTexture = hxc_l_tmp_native_call_result_n166;
  bool hxc_l_tmp_native_call_result_n168 = IsTextureValid(hxc_l_entityTexture);
  bool hxc_l_entityTextureReady = hxc_l_tmp_native_call_result_n168;
  struct Texture hxc_l_tmp_load_result_n169 = hxc_l_hudTexture;
  bool hxc_l_tmp_load_result_n170 = hxc_l_hudTextureReady;
  struct Texture hxc_l_tmp_load_result_n171 = hxc_l_itemTexture;
  bool hxc_l_tmp_load_result_n172 = hxc_l_itemTextureReady;
  struct Texture hxc_l_tmp_load_result_n173 = hxc_l_adventureItemTexture;
  bool hxc_l_tmp_load_result_n174 = hxc_l_adventureItemTextureReady;
  struct Texture hxc_l_tmp_load_result_n175 = hxc_l_entityTexture;
  struct hxc_caxecraft_app_HudResources hxc_l_hudResources = (struct hxc_caxecraft_app_HudResources){ .hxc_adventureItemTexture = hxc_l_tmp_load_result_n173, .hxc_adventureItemTextureReady = hxc_l_tmp_load_result_n174, .hxc_entityTexture = hxc_l_tmp_load_result_n175, .hxc_entityTextureReady = hxc_l_entityTextureReady, .hxc_hudTexture = hxc_l_tmp_load_result_n169, .hxc_hudTextureReady = hxc_l_tmp_load_result_n170, .hxc_itemTexture = hxc_l_tmp_load_result_n171, .hxc_itemTextureReady = hxc_l_tmp_load_result_n172 };
  hxc_string hxc_l_tmp_cstring_ref_constant_owner_n77 = (hxc_string){ (const uint8_t *)"assets/atlases/terrain.png", 26, true, NULL };
  hxc_borrowed_cstring hxc_l_tmp_string_borrow_cstring_result_n179 = HXC_BORROWED_CSTRING_INITIALIZER;
  if (hxc_string_borrow_cstring(&hxc_l_tmp_cstring_ref_constant_owner_n77, &hxc_l_tmp_string_borrow_cstring_result_n179) != HXC_STATUS_OK)
  {
    abort();
  }
  struct Texture hxc_l_tmp_native_call_result_n180 = LoadTexture(hxc_l_tmp_string_borrow_cstring_result_n179.data);
  struct Texture hxc_l_terrainTexture = hxc_l_tmp_native_call_result_n180;
  bool hxc_l_tmp_native_call_result_n182 = IsTextureValid(hxc_l_terrainTexture);
  bool hxc_l_terrainTextureReady = hxc_l_tmp_native_call_result_n182;
  hxc_string hxc_l_tmp_cstring_ref_constant_owner_n80 = (hxc_string){ (const uint8_t *)"assets/atlases/adventure-terrain.png", 36, true, NULL };
  hxc_borrowed_cstring hxc_l_tmp_string_borrow_cstring_result_n184 = HXC_BORROWED_CSTRING_INITIALIZER;
  if (hxc_string_borrow_cstring(&hxc_l_tmp_cstring_ref_constant_owner_n80, &hxc_l_tmp_string_borrow_cstring_result_n184) != HXC_STATUS_OK)
  {
    abort();
  }
  struct Texture hxc_l_tmp_native_call_result_n185 = LoadTexture(hxc_l_tmp_string_borrow_cstring_result_n184.data);
  struct Texture hxc_l_adventureTerrainTexture = hxc_l_tmp_native_call_result_n185;
  bool hxc_l_tmp_native_call_result_n187 = IsTextureValid(hxc_l_adventureTerrainTexture);
  bool hxc_l_adventureTerrainTextureReady = hxc_l_tmp_native_call_result_n187;
  struct hxc_caxecraft_app_RuntimeTextureAtlasCatalog *hxc_l_tmp_call_result_n189 = hxc_caxecraft_app_RuntimeTextureAtlasCatalog_load((hxc_string){ (const uint8_t *)"assets/caxecraft-runtime-assets.json", 36, true, NULL }, hxc_l_entityTexture);
  hxc_l_gc_roots[98] = (const void *)hxc_l_tmp_call_result_n189;
  struct hxc_caxecraft_app_RuntimeTextureAtlasCatalog *hxc_l_loadedRuntimeTextures = hxc_l_tmp_call_result_n189;
  hxc_l_gc_roots[99] = (const void *)hxc_l_loadedRuntimeTextures;
  hxc_l_gc_roots[100] = (const void *)NULL;
  if (!(hxc_l_loadedRuntimeTextures == NULL))
  {
    hxc_l_gc_roots[101] = (const void *)hxc_l_loadedRuntimeTextures;
    struct hxc_caxecraft_app_RuntimeTextureAtlasCatalog *hxc_l_runtimeTextures = hxc_l_loadedRuntimeTextures;
    struct hxc_caxecraft_app_RuntimeVoxelModelCatalog *hxc_l_tmp_managed_class_result_n209 = NULL;
    if (hxc_gc_allocate(&hxc_program_gc, &hxc_caxecraft_app_RuntimeVoxelModelCatalog_descriptor, (void **)&hxc_l_tmp_managed_class_result_n209) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[102] = (const void *)hxc_l_tmp_managed_class_result_n209;
    hxc_compiler_constructor_caxecraft_app_RuntimeVoxelModelCatalog(hxc_l_tmp_managed_class_result_n209);
    hxc_l_gc_roots[103] = (const void *)hxc_l_tmp_managed_class_result_n209;
    struct hxc_caxecraft_app_RuntimeVoxelModelCatalog *hxc_l_runtimeModels = hxc_l_tmp_managed_class_result_n209;
    struct hxc_caxecraft_app_VoxelFrameAnimationPlayer hxc_l_tmp_object_storage_n86 = { 0 };
    struct hxc_caxecraft_app_VoxelFrameAnimationPlayer *hxc_l_tmp_class_object_address_n210 = &hxc_l_tmp_object_storage_n86;
    hxc_compiler_constructor_caxecraft_app_VoxelFrameAnimationPlayer(hxc_l_tmp_class_object_address_n210);
    struct hxc_caxecraft_app_VoxelFrameAnimationPlayer *hxc_l_modelAnimations = hxc_l_tmp_class_object_address_n210;
    double hxc_l_cameraWaterBlend = 0.0;
    enum hxc_caxecraft_domain_PlayerCameraMode hxc_l_cameraMode = hxc_caxecraft_domain_PlayerCameraMode_FirstPerson;
    bool hxc_l_debugHudVisible = false;
    struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n212 = hxc_l_contentRegistry;
    hxc_l_gc_roots[104] = (const void *)hxc_l_tmp_load_result_n212;
    if (hxc_l_tmp_load_result_n212 == NULL)
    {
      abort();
    }
    struct hxc_compiler_interface_dispatch_caxecraft_scenario_ScenarioContentRegistry_value hxc_l_tmp_interface_value_n213 = (struct hxc_compiler_interface_dispatch_caxecraft_scenario_ScenarioContentRegistry_value){ .object = hxc_l_tmp_load_result_n212, .table = &hxc_itable_compiler_interface_dispatch_caxecraft_content_RuntimeContentRegistry_itable_layout_caxecraf_hb3f384641e1a61bf };
    hxc_l_gc_roots[105] = (const void *)hxc_l_tmp_interface_value_n213.object;
    struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_call_result_n214 = hxc_caxecraft_gameplay_StarterKit_starterInventory(hxc_l_tmp_interface_value_n213);
    hxc_l_inventory = hxc_l_tmp_call_result_n214;
    struct hxc_optional_caxecraft_app_ConversationState hxc_l_conversation = (struct hxc_optional_caxecraft_app_ConversationState){ .hxc_has_value = false };
    hxc_l_activeDialogue = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_retain(hxc_l_activeDialogue) != HXC_STATUS_OK)
    {
      abort();
    }
    struct hxc_array_ref *hxc_l_tmp_array_create_result_n215 = NULL;
    if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(hxc_string), _Alignof(hxc_string), NULL, hxc_array_4c9e169c_element_copy, hxc_array_4c9e169c_element_assign, hxc_array_4c9e169c_element_destroy }, &hxc_l_tmp_array_create_result_n215) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_waitingTalks = hxc_l_tmp_array_create_result_n215;
    hxc_l_latestJournalId = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_retain(hxc_l_latestJournalId) != HXC_STATUS_OK)
    {
      abort();
    }
    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n216 = hxc_l_initialLevel;
    hxc_l_gc_roots[106] = (const void *)hxc_l_tmp_load_result_n216;
    if (hxc_l_tmp_load_result_n216 == NULL)
    {
      abort();
    }
    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n217 = (*hxc_l_tmp_load_result_n216).hxc_levelPresentation;
    hxc_l_gc_roots[107] = (const void *)hxc_l_tmp_class_field_load_result_n217;
    if (hxc_l_tmp_class_field_load_result_n217 == NULL)
    {
      abort();
    }
    hxc_string hxc_l_tmp_class_field_load_result_n218 = (*hxc_l_tmp_class_field_load_result_n217).hxc_startingObjective;
    hxc_l_currentObjectiveId = hxc_l_tmp_class_field_load_result_n218;
    if (hxc_string_retain(hxc_l_currentObjectiveId) != HXC_STATUS_OK)
    {
      abort();
    }
    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n219 = hxc_l_initialSession;
    hxc_l_gc_roots[108] = (const void *)hxc_l_tmp_load_result_n219;
    hxc_l_gc_roots[109] = (const void *)hxc_l_initialLevel;
    struct hxc_caxecraft_app_AvailableInteractionTarget hxc_l_tmp_call_result_n221 = hxc_caxecraft_app_AvailableInteraction_nearestAvailableInteraction(hxc_l_tmp_load_result_n219, hxc_l_initialLevel);
    hxc_l_tmp_static_call_argument_0_owner_n97 = hxc_l_tmp_call_result_n221;
    enum hxc_caxecraft_app_InteractionPrompt hxc_l_tmp_call_result_n223 = hxc_caxecraft_app_AvailableInteraction_promptForAvailableInteraction(hxc_l_tmp_static_call_argument_0_owner_n97);
    enum hxc_caxecraft_app_InteractionPrompt hxc_l_availableInteractionPrompt = hxc_l_tmp_call_result_n223;
    hxc_l_enemies = hxc_l_initialEnemies;
    if (hxc_array_ref_retain(hxc_l_enemies) != HXC_STATUS_OK)
    {
      abort();
    }
    struct hxc_caxecraft_gameplay_SwordCombatState hxc_l_swordCombat = (struct hxc_caxecraft_gameplay_SwordCombatState){ .hxc_cooldownTicks = 0 };
    struct hxc_array_ref *hxc_l_tmp_array_create_result_n226 = NULL;
    if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(struct hxc_caxecraft_gameplay_ItemDropState), _Alignof(struct hxc_caxecraft_gameplay_ItemDropState), NULL, hxc_array_7ef113d8_element_copy, hxc_array_7ef113d8_element_assign, hxc_array_7ef113d8_element_destroy }, &hxc_l_tmp_array_create_result_n226) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_itemDrops = hxc_l_tmp_array_create_result_n226;
    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n227 = hxc_l_initialSession;
    hxc_l_gc_roots[110] = (const void *)hxc_l_tmp_load_result_n227;
    if (hxc_l_tmp_load_result_n227 == NULL)
    {
      abort();
    }
    struct hxc_caxecraft_domain_GameView hxc_l_tmp_instance_call_result_n228 = hxc_caxecraft_domain_GameSession_view(hxc_l_tmp_load_result_n227);
    hxc_l_tmp_static_call_argument_0_owner_n102 = hxc_l_tmp_instance_call_result_n228;
    struct hxc_caxecraft_domain_GameView hxc_l_tmp_static_call_argument_0_borrow_result_n229 = hxc_l_tmp_static_call_argument_0_owner_n102;
    struct hxc_array_ref *hxc_l_tmp_load_result_n230 = hxc_l_itemDrops;
    struct hxc_caxecraft_domain_LevelStart hxc_l_tmp_call_result_n232 = hxc_caxecraft_domain_PlayerBelongings_levelStart(hxc_l_tmp_static_call_argument_0_borrow_result_n229, hxc_l_tmp_load_result_n230, hxc_l_inventory);
    hxc_l_presentStart = hxc_l_tmp_call_result_n232;
    hxc_l_adventureStart = hxc_l_presentStart;
    if (hxc_record_c4001759_retain(&hxc_l_adventureStart) != HXC_STATUS_OK)
    {
      abort();
    }
    struct hxc_caxecraft_app_UnsavedBuilding hxc_l_tmp_object_storage_n105 = { 0 };
    struct hxc_caxecraft_app_UnsavedBuilding *hxc_l_tmp_class_object_address_n234 = &hxc_l_tmp_object_storage_n105;
    hxc_compiler_constructor_caxecraft_app_UnsavedBuilding(hxc_l_tmp_class_object_address_n234);
    struct hxc_caxecraft_app_UnsavedBuilding *hxc_l_unsavedBuilding = hxc_l_tmp_class_object_address_n234;
    struct hxc_caxecraft_app_PauseMenu hxc_l_tmp_object_storage_n107 = { 0 };
    struct hxc_caxecraft_app_PauseMenu *hxc_l_tmp_class_object_address_n235 = &hxc_l_tmp_object_storage_n107;
    hxc_compiler_constructor_caxecraft_app_PauseMenu(hxc_l_tmp_class_object_address_n235);
    struct hxc_caxecraft_app_PauseMenu *hxc_l_pauseMenu = hxc_l_tmp_class_object_address_n235;
    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n236 = hxc_l_initialLevel;
    hxc_l_gc_roots[111] = (const void *)hxc_l_tmp_load_result_n236;
    if (hxc_l_tmp_load_result_n236 == NULL)
    {
      abort();
    }
    struct hxc_caxecraft_scenario_ScenarioTransform hxc_l_tmp_class_field_load_result_n237 = (*hxc_l_tmp_load_result_n236).hxc_playerSpawn;
    struct hxc_caxecraft_domain_CompanionPoint hxc_l_tmp_call_result_n238 = hxc_caxecraft_app_SpawnCameraHeading_headingForSpawn(hxc_l_tmp_class_field_load_result_n237);
    struct hxc_caxecraft_domain_CompanionPoint hxc_l_initialHeading = hxc_l_tmp_call_result_n238;
    double hxc_l_lookX = hxc_l_initialHeading.hxc_x;
    double hxc_l_lookY = hxc_l_initialHeading.hxc_y;
    double hxc_l_lookZ = hxc_l_initialHeading.hxc_z;
    double hxc_l_accumulator = 0.0;
    struct hxc_caxecraft_app_MotionHistory hxc_l_tmp_call_result_n243 = hxc_caxecraft_app_MotionInterpolation_start(hxc_l_initialPresentation.hxc_localPlayer.hxc_body);
    struct hxc_caxecraft_app_MotionHistory hxc_l_motionHistory = hxc_l_tmp_call_result_n243;
    hxc_l_gc_roots[112] = (const void *)NULL;
    struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_preparedPortal = NULL;
    hxc_l_gc_roots[113] = (const void *)hxc_l_campaign;
    struct hxc_caxecraft_content_CampaignManifest *hxc_l_initialCampaign = hxc_l_campaign;
    hxc_l_gc_roots[114] = (const void *)hxc_l_campaignLevel;
    struct hxc_caxecraft_content_CampaignLevel *hxc_l_initialCampaignLevel = hxc_l_campaignLevel;
    struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n246 = hxc_l_initialCampaign;
    hxc_l_gc_roots[115] = (const void *)hxc_l_tmp_load_result_n246;
    hxc_l_gc_roots[116] = (const void *)NULL;
    bool hxc_l_tmp_short_circuit_result_n117 = hxc_l_tmp_load_result_n246 != NULL;
    if (hxc_l_tmp_load_result_n246 != NULL)
    {
      hxc_l_gc_roots[118] = (const void *)hxc_l_initialCampaignLevel;
      hxc_l_gc_roots[119] = (const void *)NULL;
      hxc_l_tmp_short_circuit_result_n117 = hxc_l_initialCampaignLevel != NULL;
    }
    if (hxc_l_tmp_short_circuit_result_n117)
    {
      int32_t hxc_l_tmp_record_field_load_result_n249 = hxc_l_initialPresentation.hxc_localPlayer.hxc_id;
      int32_t hxc_l_tmp_record_field_load_result_n250 = hxc_l_initialPresentation.hxc_localPlayer.hxc_vitals.hxc_health;
      struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n251 = hxc_l_contentRegistry;
      hxc_l_gc_roots[120] = (const void *)hxc_l_tmp_load_result_n251;
      if (hxc_l_tmp_load_result_n251 == NULL)
      {
        abort();
      }
      struct hxc_caxecraft_domain_AquaticProfile hxc_l_tmp_instance_call_result_n252 = hxc_caxecraft_content_RuntimeContentRegistry_defaultAquaticProfile(hxc_l_tmp_load_result_n251);
      struct hxc_caxecraft_content_LevelPlayerOptions hxc_l_portalPlayer = (struct hxc_caxecraft_content_LevelPlayerOptions){ .hxc_aquaticProfile = hxc_l_tmp_instance_call_result_n252, .hxc_entityId = hxc_l_tmp_record_field_load_result_n249, .hxc_initialHealth = hxc_l_tmp_record_field_load_result_n250 };
      struct hxc_caxecraft_content_ContentPackageStore *hxc_l_tmp_load_result_n254 = hxc_l_contentStore;
      hxc_l_gc_roots[121] = (const void *)hxc_l_tmp_load_result_n254;
      struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n255 = hxc_l_initialCampaign;
      hxc_l_gc_roots[122] = (const void *)hxc_l_tmp_load_result_n255;
      struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n256 = hxc_l_initialCampaignLevel;
      hxc_l_gc_roots[123] = (const void *)hxc_l_tmp_load_result_n256;
      struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n257 = hxc_l_initialLevel;
      hxc_l_gc_roots[124] = (const void *)hxc_l_tmp_load_result_n257;
      struct hxc_caxecraft_content_ContentGenerationSequence *hxc_l_tmp_load_result_n258 = hxc_l_generationSequence;
      hxc_l_gc_roots[125] = (const void *)hxc_l_tmp_load_result_n258;
      if (hxc_l_tmp_load_result_n258 == NULL)
      {
        abort();
      }
      int32_t hxc_l_tmp_instance_call_result_n259 = hxc_caxecraft_content_ContentGenerationSequence_allocate(hxc_l_tmp_load_result_n258);
      struct hxc_caxecraft_content_LevelPlayerOptions hxc_l_tmp_load_result_n260 = hxc_l_portalPlayer;
      hxc_l_gc_roots[126] = (const void *)(struct hxc_caxecraft_app_CampaignPortalPreloadRequest){ .hxc_campaign = hxc_l_tmp_load_result_n255, .hxc_nextGeneration = hxc_l_tmp_instance_call_result_n259, .hxc_playerOptions = hxc_l_tmp_load_result_n260, .hxc_sourceLevel = hxc_l_tmp_load_result_n256, .hxc_sourceView = hxc_l_tmp_load_result_n257, .hxc_store = hxc_l_tmp_load_result_n254 }.hxc_campaign;
      hxc_l_gc_roots[127] = (const void *)(struct hxc_caxecraft_app_CampaignPortalPreloadRequest){ .hxc_campaign = hxc_l_tmp_load_result_n255, .hxc_nextGeneration = hxc_l_tmp_instance_call_result_n259, .hxc_playerOptions = hxc_l_tmp_load_result_n260, .hxc_sourceLevel = hxc_l_tmp_load_result_n256, .hxc_sourceView = hxc_l_tmp_load_result_n257, .hxc_store = hxc_l_tmp_load_result_n254 }.hxc_sourceLevel;
      hxc_l_gc_roots[128] = (const void *)(struct hxc_caxecraft_app_CampaignPortalPreloadRequest){ .hxc_campaign = hxc_l_tmp_load_result_n255, .hxc_nextGeneration = hxc_l_tmp_instance_call_result_n259, .hxc_playerOptions = hxc_l_tmp_load_result_n260, .hxc_sourceLevel = hxc_l_tmp_load_result_n256, .hxc_sourceView = hxc_l_tmp_load_result_n257, .hxc_store = hxc_l_tmp_load_result_n254 }.hxc_sourceView;
      hxc_l_gc_roots[129] = (const void *)(struct hxc_caxecraft_app_CampaignPortalPreloadRequest){ .hxc_campaign = hxc_l_tmp_load_result_n255, .hxc_nextGeneration = hxc_l_tmp_instance_call_result_n259, .hxc_playerOptions = hxc_l_tmp_load_result_n260, .hxc_sourceLevel = hxc_l_tmp_load_result_n256, .hxc_sourceView = hxc_l_tmp_load_result_n257, .hxc_store = hxc_l_tmp_load_result_n254 }.hxc_store;
      hxc_l_gc_roots[130] = (const void *)hxc_l_contentRegistry;
      struct hxc_compiler_interface_dispatch_caxecraft_scenario_ScenarioContentRegistry_value hxc_l_tmp_interface_value_n263 = (struct hxc_compiler_interface_dispatch_caxecraft_scenario_ScenarioContentRegistry_value){ .object = hxc_l_contentRegistry, .table = &hxc_itable_compiler_interface_dispatch_caxecraft_content_RuntimeContentRegistry_itable_layout_caxecraf_hb3f384641e1a61bf };
      hxc_l_gc_roots[131] = (const void *)hxc_l_tmp_interface_value_n263.object;
      hxc_l_gc_roots[132] = (const void *)hxc_l_contentRegistry;
      struct hxc_compiler_interface_dispatch_caxecraft_content_LevelContentResolver_value hxc_l_tmp_interface_value_n265 = (struct hxc_compiler_interface_dispatch_caxecraft_content_LevelContentResolver_value){ .object = hxc_l_contentRegistry, .table = &hxc_itable_compiler_interface_dispatch_caxecraft_content_RuntimeContentRegistry_itable_layout_caxecraf_h82ca4f24ca7a7b5a };
      hxc_l_gc_roots[133] = (const void *)hxc_l_tmp_interface_value_n265.object;
      struct hxc_caxecraft_app_CampaignPortalPreloadResult hxc_l_tmp_call_result_n266 = hxc_caxecraft_app_CampaignPortal_preloadCampaignPortal((struct hxc_caxecraft_app_CampaignPortalPreloadRequest){ .hxc_campaign = hxc_l_tmp_load_result_n255, .hxc_nextGeneration = hxc_l_tmp_instance_call_result_n259, .hxc_playerOptions = hxc_l_tmp_load_result_n260, .hxc_sourceLevel = hxc_l_tmp_load_result_n256, .hxc_sourceView = hxc_l_tmp_load_result_n257, .hxc_store = hxc_l_tmp_load_result_n254 }, hxc_l_tmp_interface_value_n263, hxc_l_tmp_interface_value_n265);
      hxc_l_gc_roots[134] = hxc_l_tmp_call_result_n266.hxc_tag == hxc_caxecraft_app_CampaignPortalPreloadResult_CampaignPortalReady ? (const void *)hxc_l_tmp_call_result_n266.hxc_payload.hxc_CampaignPortalReady.hxc_portal : NULL;
      hxc_l_g_h4971a50beea4 = hxc_l_tmp_call_result_n266;
      hxc_l_gc_roots[135] = hxc_l_g_h4971a50beea4.hxc_tag == hxc_caxecraft_app_CampaignPortalPreloadResult_CampaignPortalReady ? (const void *)hxc_l_g_h4971a50beea4.hxc_payload.hxc_CampaignPortalReady.hxc_portal : NULL;
      switch (hxc_l_g_h4971a50beea4.hxc_tag) {
        case hxc_caxecraft_app_CampaignPortalPreloadResult_CampaignPortalNotDeclared:
          {
            break;
          }
        case hxc_caxecraft_app_CampaignPortalPreloadResult_CampaignPortalReady:
          {
            hxc_l_gc_roots[136] = hxc_l_g_h4971a50beea4.hxc_tag == hxc_caxecraft_app_CampaignPortalPreloadResult_CampaignPortalReady ? (const void *)hxc_l_g_h4971a50beea4.hxc_payload.hxc_CampaignPortalReady.hxc_portal : NULL;
            if (hxc_l_g_h4971a50beea4.hxc_tag != hxc_caxecraft_app_CampaignPortalPreloadResult_CampaignPortalReady)
            {
              abort();
            }
            struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_tmp_enum_payload_project_n269 = hxc_l_g_h4971a50beea4.hxc_payload.hxc_CampaignPortalReady.hxc_portal;
            hxc_l_gc_roots[137] = (const void *)hxc_l_tmp_enum_payload_project_n269;
            struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_portal_h423f874430b6 = hxc_l_tmp_enum_payload_project_n269;
            hxc_l_gc_roots[138] = (const void *)hxc_l_portal_h423f874430b6;
            hxc_l_preparedPortal = hxc_l_portal_h423f874430b6;
            struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_tmp_load_result_n271 = hxc_l_portal_h423f874430b6;
            hxc_l_gc_roots[139] = (const void *)hxc_l_tmp_load_result_n271;
            if (hxc_l_tmp_load_result_n271 == NULL)
            {
              abort();
            }
            struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_class_field_load_result_n272 = (*hxc_l_tmp_load_result_n271).hxc_destinationValue;
            hxc_l_gc_roots[140] = (const void *)hxc_l_tmp_class_field_load_result_n272;
            if (hxc_l_tmp_class_field_load_result_n272 == NULL)
            {
              abort();
            }
            hxc_string hxc_l_tmp_class_field_load_result_n273 = (*hxc_l_tmp_class_field_load_result_n272).hxc_id;
            hxc_string hxc_l_tmp_string_concat_result_n274 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
            if (hxc_string_concat_ref((hxc_string){ (const uint8_t *)"caxecraft: campaign-portal=", 27, true, NULL }, hxc_l_tmp_class_field_load_result_n273, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n274) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_tmp_sys_println_string_argument_owner_n121 = hxc_l_tmp_string_concat_result_n274;
            if (hxc_io_println(hxc_l_tmp_sys_println_string_argument_owner_n121) != HXC_STATUS_OK)
            {
              if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n121) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_enum_9b450cfc_destroy(&hxc_l_g_h4971a50beea4);
              hxc_record_c4001759_destroy(&hxc_l_adventureStart);
              hxc_record_c4001759_destroy(&hxc_l_presentStart);
              hxc_record_afcab840_destroy(&hxc_l_tmp_static_call_argument_0_owner_n102);
              if (hxc_array_ref_release(hxc_l_itemDrops) != HXC_STATUS_OK)
              {
                abort();
              }
              if (hxc_array_ref_release(hxc_l_enemies) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_enum_e13ea882_destroy(&hxc_l_tmp_static_call_argument_0_owner_n97);
              if (hxc_string_release(&hxc_l_currentObjectiveId) != HXC_STATUS_OK)
              {
                abort();
              }
              if (hxc_string_release(&hxc_l_latestJournalId) != HXC_STATUS_OK)
              {
                abort();
              }
              if (hxc_array_ref_release(hxc_l_waitingTalks) != HXC_STATUS_OK)
              {
                abort();
              }
              if (hxc_string_release(&hxc_l_activeDialogue) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_record_87f21908_destroy(&hxc_l_inventory);
              if (hxc_array_ref_release(hxc_l_tmp_object_storage_n86.hxc_stateStartTicks) != HXC_STATUS_OK)
              {
                abort();
              }
              if (hxc_array_ref_release(hxc_l_tmp_object_storage_n86.hxc_stateIds) != HXC_STATUS_OK)
              {
                abort();
              }
              if (hxc_array_ref_release(hxc_l_tmp_object_storage_n86.hxc_objectIds) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_record_afcab840_destroy(&hxc_l_initialPresentation);
              if (hxc_array_ref_release(hxc_l_initialEnemies) != HXC_STATUS_OK)
              {
                abort();
              }
              if (hxc_array_ref_release(hxc_l_initialActorPhases) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_record_f6127605_destroy(&hxc_l_receipt);
              if (hxc_string_release(&hxc_l_levelLabel) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_enum_4b68fff2_destroy(&hxc_l_g_h9bff203efd84);
              if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_optional_8b5f84c1_destroy(&hxc_l_activeEditorTestPlay);
              hxc_record_f6127605_destroy(&hxc_l_tmp_record_field_logicalPath_receiver_owner_n16);
              hxc_enum_fcb4401b_destroy(&hxc_l_g_h14daa0fd57c5);
              if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
              {
                abort();
              }
              abort();
            }
            if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n121) != HXC_STATUS_OK)
            {
              abort();
            }
            break;
          }
        case hxc_caxecraft_app_CampaignPortalPreloadResult_CampaignPortalPreloadRejected:
          {
            if (hxc_io_println((hxc_string){ (const uint8_t *)"caxecraft: campaign portal rejected; ordinary loading remains available", 71, true, NULL }) != HXC_STATUS_OK)
            {
              abort();
            }
            break;
          }
        default:
          {
            abort();
          }
      }
      hxc_enum_9b450cfc_destroy(&hxc_l_g_h4971a50beea4);
    }
    bool hxc_l_jumpQueued = false;
    bool hxc_l_swordQueued = false;
    bool hxc_l_workQueued = false;
    int32_t hxc_l_selectedMode = 0;
    int32_t hxc_l_locale = 0;
    bool hxc_l_showInitialTitle = true;
    enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n277 = hxc_caxecraft_app_AppScreen_initialScreen(hxc_l_showInitialTitle);
    enum hxc_caxecraft_app_AppScreen hxc_l_screen = hxc_l_tmp_call_result_n277;
    bool hxc_l_tmp_call_result_n279 = hxc_caxecraft_app_AppScreen_capturesPointer(hxc_l_screen);
    if (hxc_l_tmp_call_result_n279)
    {
      DisableCursor();
    }
    bool hxc_l_quit = false;
    bool hxc_l_levelFault = false;
    bool hxc_l_myWorldsHighlighted = false;
    int32_t hxc_l_frameCount = 0;
    int32_t hxc_l_placementBlockedFrames = 0;
    bool hxc_l_placementAboveLevel = false;
    int32_t hxc_l_strikeHitFrames = 0;
    int32_t hxc_l_enemyDefeatedFrames = 0;
    int32_t hxc_l_pickupFrames = 0;
    int32_t hxc_l_pickupAmount = 0;
    int32_t hxc_l_inventoryFullFrames = 0;
    int32_t hxc_l_inventoryFullReason = 0;
    int32_t hxc_l_recoveryFeedback = 0;
    int32_t hxc_l_recoveryFeedbackFrames = 0;
    int32_t hxc_l_aquaticEquipmentFrames = 0;
    bool hxc_l_running = false;
    struct hxc_caxecraft_app_FlightControl hxc_l_tmp_object_storage_n146 = { 0 };
    struct hxc_caxecraft_app_FlightControl *hxc_l_tmp_class_object_address_n280 = &hxc_l_tmp_object_storage_n146;
    hxc_compiler_constructor_caxecraft_app_FlightControl(hxc_l_tmp_class_object_address_n280);
    struct hxc_caxecraft_app_FlightControl *hxc_l_flightControl = hxc_l_tmp_class_object_address_n280;
    bool hxc_l_stickRan = false;
    struct hxc_caxecraft_app_LevelProblemBoard hxc_l_tmp_object_storage_n149 = { 0 };
    struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_class_object_address_n281 = &hxc_l_tmp_object_storage_n149;
    hxc_compiler_constructor_caxecraft_app_LevelProblemBoard(hxc_l_tmp_class_object_address_n281);
    struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_levelProblems = hxc_l_tmp_class_object_address_n281;
    struct hxc_caxecraft_app_ShortSigns hxc_l_tmp_object_storage_n151 = { 0 };
    struct hxc_caxecraft_app_ShortSigns *hxc_l_tmp_class_object_address_n282 = &hxc_l_tmp_object_storage_n151;
    hxc_compiler_constructor_caxecraft_app_ShortSigns(hxc_l_tmp_class_object_address_n282);
    struct hxc_caxecraft_app_ShortSigns *hxc_l_shortSigns = hxc_l_tmp_class_object_address_n282;
    bool hxc_l_enemyAlertIsShown = false;
    struct hxc_caxecraft_audio_GameAudio *hxc_l_tmp_call_result_n283 = hxc_caxecraft_app_GameSound_openGameAudio();
    hxc_l_gc_roots[141] = (const void *)hxc_l_tmp_call_result_n283;
    struct hxc_caxecraft_audio_GameAudio *hxc_l_audio = hxc_l_tmp_call_result_n283;
    bool hxc_l_closeRequested = false;
    while (1)
    {
      if (!!hxc_l_quit)
      {
        break;
      }
      bool hxc_l_tmp_native_call_result_n285 = WindowShouldClose();
      if (hxc_l_tmp_native_call_result_n285)
      {
        hxc_l_closeRequested = true;
      }
      bool hxc_l_tmp_load_result_n286 = hxc_l_closeRequested;
      bool hxc_l_tmp_short_circuit_result_n155 = hxc_l_tmp_load_result_n286;
      if (hxc_l_tmp_load_result_n286)
      {
        hxc_l_tmp_short_circuit_result_n155 = hxc_l_screen != hxc_caxecraft_app_AppScreen_EditorTestPlay;
      }
      if (hxc_l_tmp_short_circuit_result_n155)
      {
        hxc_l_gc_roots[152] = (const void *)hxc_l_editorScreen;
        struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_openWorld = hxc_l_editorScreen;
        struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n291 = hxc_l_openWorld;
        hxc_l_gc_roots[153] = (const void *)hxc_l_tmp_load_result_n291;
        hxc_l_gc_roots[154] = (const void *)NULL;
        bool hxc_l_tmp_short_circuit_result_n157 = hxc_l_tmp_load_result_n291 == NULL;
        if (!(hxc_l_tmp_load_result_n291 == NULL))
        {
          bool hxc_l_tmp_call_result_n293 = hxc_caxecraft_app_AppScreen_showsEditor(hxc_l_screen);
          hxc_l_tmp_short_circuit_result_n157 = !hxc_l_tmp_call_result_n293;
        }
        bool hxc_l_tmp_short_circuit_load_result_n294 = hxc_l_tmp_short_circuit_result_n157;
        bool hxc_l_tmp_short_circuit_result_n158 = hxc_l_tmp_short_circuit_load_result_n294;
        if (!hxc_l_tmp_short_circuit_load_result_n294)
        {
          struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n295 = hxc_l_openWorld;
          hxc_l_gc_roots[155] = (const void *)hxc_l_tmp_load_result_n295;
          if (hxc_l_tmp_load_result_n295 == NULL)
          {
            abort();
          }
          bool hxc_l_tmp_instance_call_result_n296 = hxc_caxecraft_app_CaxecraftEditorScreen_mayCloseGame(hxc_l_tmp_load_result_n295);
          hxc_l_tmp_short_circuit_result_n158 = hxc_l_tmp_instance_call_result_n296;
        }
        if (hxc_l_tmp_short_circuit_result_n158)
        {
          break;
        }
        else
        {
          hxc_l_closeRequested = false;
        }
      }
      bool hxc_l_tmp_call_result_n299 = hxc_caxecraft_app_AppScreen_showsMyWorlds(hxc_l_screen);
      bool hxc_l_myWorldsAtFrameStart = hxc_l_tmp_call_result_n299;
      if (hxc_l_screen == hxc_caxecraft_app_AppScreen_EditorTestPlay)
      {
        hxc_l_gc_roots[156] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_runtime : NULL;
        hxc_l_gc_roots[157] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
        hxc_l_gc_roots[158] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
        hxc_l_gc_roots[159] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
        hxc_l_gc_roots[160] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
        hxc_l_run_h5ee6269764a7 = hxc_l_activeEditorTestPlay;
        if (hxc_optional_8b5f84c1_retain(&hxc_l_run_h5ee6269764a7) != HXC_STATUS_OK)
        {
          abort();
        }
        struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_tmp_load_result_n303 = hxc_l_run_h5ee6269764a7;
        hxc_l_gc_roots[161] = hxc_l_tmp_load_result_n303.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n303.hxc_value.hxc_runtime : NULL;
        hxc_l_gc_roots[162] = hxc_l_tmp_load_result_n303.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n303.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
        hxc_l_gc_roots[163] = hxc_l_tmp_load_result_n303.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n303.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
        hxc_l_gc_roots[164] = hxc_l_tmp_load_result_n303.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n303.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
        hxc_l_gc_roots[165] = hxc_l_tmp_load_result_n303.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n303.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
        bool hxc_l_tmp_short_circuit_result_n161 = !hxc_l_tmp_load_result_n303.hxc_has_value;
        if (!!hxc_l_tmp_load_result_n303.hxc_has_value)
        {
          struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_tmp_load_result_n304 = hxc_l_run_h5ee6269764a7;
          hxc_l_gc_roots[171] = hxc_l_tmp_load_result_n304.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n304.hxc_value.hxc_runtime : NULL;
          hxc_l_gc_roots[172] = hxc_l_tmp_load_result_n304.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n304.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
          hxc_l_gc_roots[173] = hxc_l_tmp_load_result_n304.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n304.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
          hxc_l_gc_roots[174] = hxc_l_tmp_load_result_n304.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n304.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
          hxc_l_gc_roots[175] = hxc_l_tmp_load_result_n304.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n304.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
          if (!hxc_l_tmp_load_result_n304.hxc_has_value)
          {
            abort();
          }
          hxc_l_gc_roots[176] = (const void *)hxc_l_tmp_load_result_n304.hxc_value.hxc_runtime;
          hxc_l_gc_roots[177] = (const void *)hxc_l_tmp_load_result_n304.hxc_value.hxc_snapshot.hxc_campaignLevel;
          hxc_l_gc_roots[178] = (const void *)hxc_l_tmp_load_result_n304.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel;
          hxc_l_gc_roots[179] = (const void *)hxc_l_tmp_load_result_n304.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal;
          hxc_l_gc_roots[180] = (const void *)hxc_l_tmp_load_result_n304.hxc_value.hxc_snapshot.hxc_preparedPortal;
          struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_optional_record_field_project_n306 = hxc_l_tmp_load_result_n304.hxc_value.hxc_runtime;
          hxc_l_gc_roots[181] = (const void *)hxc_l_tmp_optional_record_field_project_n306;
          if (hxc_l_tmp_optional_record_field_project_n306 == NULL)
          {
            abort();
          }
          struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_class_field_load_result_n307 = (*hxc_l_tmp_optional_record_field_project_n306).hxc_active;
          hxc_l_gc_roots[182] = (const void *)hxc_l_tmp_class_field_load_result_n307;
          hxc_l_gc_roots[183] = (const void *)NULL;
          hxc_l_tmp_short_circuit_result_n161 = hxc_l_tmp_class_field_load_result_n307 == NULL;
        }
        if (hxc_l_tmp_short_circuit_result_n161)
        {
          if (hxc_io_println((hxc_string){ (const uint8_t *)"caxecraft: editor Test Play lost its disposable runtime", 55, true, NULL }) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_l_levelFault = true;
        }
        hxc_optional_8b5f84c1_destroy(&hxc_l_run_h5ee6269764a7);
      }
      else
      {
        hxc_l_gc_roots[166] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_runtime : NULL;
        hxc_l_gc_roots[167] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
        hxc_l_gc_roots[168] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
        hxc_l_gc_roots[169] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
        hxc_l_gc_roots[170] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
        if (hxc_l_activeEditorTestPlay.hxc_has_value)
        {
          if (hxc_io_println((hxc_string){ (const uint8_t *)"caxecraft: editor Test Play runtime escaped its screen", 54, true, NULL }) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_l_screen = hxc_caxecraft_app_AppScreen_EditorTestPlay;
          hxc_l_levelFault = true;
        }
      }
      bool hxc_l_tmp_call_result_n312 = hxc_caxecraft_app_AppScreen_showsLoading(hxc_l_screen);
      bool hxc_l_loadingAtFrameStart = hxc_l_tmp_call_result_n312;
      hxc_l_gc_roots[184] = (const void *)hxc_l_activeLevel;
      struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_frameLevelOwner = hxc_l_activeLevel;
      if (hxc_l_screen == hxc_caxecraft_app_AppScreen_EditorTestPlay)
      {
        hxc_l_gc_roots[185] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_runtime : NULL;
        hxc_l_gc_roots[186] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
        hxc_l_gc_roots[187] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
        hxc_l_gc_roots[188] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
        hxc_l_gc_roots[189] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
        hxc_l_run_hcc3857f18398 = hxc_l_activeEditorTestPlay;
        if (hxc_optional_8b5f84c1_retain(&hxc_l_run_hcc3857f18398) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_gc_roots[190] = hxc_l_run_hcc3857f18398.hxc_has_value ? (const void *)hxc_l_run_hcc3857f18398.hxc_value.hxc_runtime : NULL;
        hxc_l_gc_roots[191] = hxc_l_run_hcc3857f18398.hxc_has_value ? (const void *)hxc_l_run_hcc3857f18398.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
        hxc_l_gc_roots[192] = hxc_l_run_hcc3857f18398.hxc_has_value ? (const void *)hxc_l_run_hcc3857f18398.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
        hxc_l_gc_roots[193] = hxc_l_run_hcc3857f18398.hxc_has_value ? (const void *)hxc_l_run_hcc3857f18398.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
        hxc_l_gc_roots[194] = hxc_l_run_hcc3857f18398.hxc_has_value ? (const void *)hxc_l_run_hcc3857f18398.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
        if (hxc_l_run_hcc3857f18398.hxc_has_value)
        {
          struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_tmp_load_result_n318 = hxc_l_run_hcc3857f18398;
          hxc_l_gc_roots[202] = hxc_l_tmp_load_result_n318.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n318.hxc_value.hxc_runtime : NULL;
          hxc_l_gc_roots[203] = hxc_l_tmp_load_result_n318.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n318.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
          hxc_l_gc_roots[204] = hxc_l_tmp_load_result_n318.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n318.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
          hxc_l_gc_roots[205] = hxc_l_tmp_load_result_n318.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n318.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
          hxc_l_gc_roots[206] = hxc_l_tmp_load_result_n318.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n318.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
          if (!hxc_l_tmp_load_result_n318.hxc_has_value)
          {
            abort();
          }
          hxc_l_gc_roots[207] = (const void *)hxc_l_tmp_load_result_n318.hxc_value.hxc_runtime;
          hxc_l_gc_roots[208] = (const void *)hxc_l_tmp_load_result_n318.hxc_value.hxc_snapshot.hxc_campaignLevel;
          hxc_l_gc_roots[209] = (const void *)hxc_l_tmp_load_result_n318.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel;
          hxc_l_gc_roots[210] = (const void *)hxc_l_tmp_load_result_n318.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal;
          hxc_l_gc_roots[211] = (const void *)hxc_l_tmp_load_result_n318.hxc_value.hxc_snapshot.hxc_preparedPortal;
          struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_optional_record_field_project_n320 = hxc_l_tmp_load_result_n318.hxc_value.hxc_runtime;
          hxc_l_gc_roots[212] = (const void *)hxc_l_tmp_optional_record_field_project_n320;
          if (hxc_l_tmp_optional_record_field_project_n320 == NULL)
          {
            abort();
          }
          struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_class_field_load_result_n321 = (*hxc_l_tmp_optional_record_field_project_n320).hxc_active;
          hxc_l_gc_roots[213] = (const void *)hxc_l_tmp_class_field_load_result_n321;
          struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_testLevel_h500652ac2cb6 = hxc_l_tmp_class_field_load_result_n321;
          hxc_l_gc_roots[214] = (const void *)hxc_l_testLevel_h500652ac2cb6;
          hxc_l_gc_roots[215] = (const void *)NULL;
          if (hxc_l_testLevel_h500652ac2cb6 != NULL)
          {
            hxc_l_gc_roots[216] = (const void *)hxc_l_testLevel_h500652ac2cb6;
            hxc_l_frameLevelOwner = hxc_l_testLevel_h500652ac2cb6;
          }
        }
        hxc_optional_8b5f84c1_destroy(&hxc_l_run_hcc3857f18398);
      }
      struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_load_result_n324 = hxc_l_frameLevelOwner;
      hxc_l_gc_roots[195] = (const void *)hxc_l_tmp_load_result_n324;
      if (hxc_l_tmp_load_result_n324 == NULL)
      {
        abort();
      }
      struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_class_field_load_result_n325 = (*hxc_l_tmp_load_result_n324).hxc_activeView;
      hxc_l_gc_roots[196] = (const void *)hxc_l_tmp_class_field_load_result_n325;
      struct hxc_caxecraft_app_PlayableLevelView *hxc_l_levelView = hxc_l_tmp_class_field_load_result_n325;
      hxc_l_gc_roots[197] = (const void *)hxc_l_frameLevelOwner;
      struct hxc_caxecraft_content_ActiveContent *hxc_l_tmp_class_field_load_result_n327 = (*hxc_l_frameLevelOwner).hxc_content;
      hxc_l_gc_roots[198] = (const void *)hxc_l_tmp_class_field_load_result_n327;
      if (hxc_l_tmp_class_field_load_result_n327 == NULL)
      {
        abort();
      }
      struct hxc_caxecraft_content_LoadedContentGeneration *hxc_l_tmp_class_field_load_result_n328 = (*hxc_l_tmp_class_field_load_result_n327).hxc_active;
      hxc_l_gc_roots[199] = (const void *)hxc_l_tmp_class_field_load_result_n328;
      if (hxc_l_tmp_class_field_load_result_n328 == NULL)
      {
        abort();
      }
      struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_class_field_load_result_n329 = (*hxc_l_tmp_class_field_load_result_n328).hxc_ownedSession;
      hxc_l_gc_roots[200] = (const void *)hxc_l_tmp_class_field_load_result_n329;
      struct hxc_caxecraft_domain_GameSession *hxc_l_session = hxc_l_tmp_class_field_load_result_n329;
      struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n330 = hxc_l_session;
      hxc_l_gc_roots[201] = (const void *)hxc_l_tmp_load_result_n330;
      if (hxc_l_tmp_load_result_n330 == NULL)
      {
        abort();
      }
      struct hxc_caxecraft_domain_GameView hxc_l_tmp_instance_call_result_n331 = hxc_caxecraft_domain_GameSession_view(hxc_l_tmp_load_result_n330);
      hxc_l_initialView = hxc_l_tmp_instance_call_result_n331;
      if (!hxc_l_initialView.hxc_valid)
      {
        hxc_l_levelFault = true;
      }
      struct hxc_caxecraft_domain_Character hxc_l_character = hxc_l_initialView.hxc_localPlayer;
      bool hxc_l_recapturedThisFrame = false;
      bool hxc_l_resetMotionThisFrame = false;
      float hxc_l_tmp_native_call_result_n334 = GetFrameTime();
      double hxc_l_frameSeconds = (double)hxc_l_tmp_native_call_result_n334;
      if (hxc_l_frameSeconds > 0.25)
      {
        hxc_l_frameSeconds = 0.25;
      }
      struct hxc_caxecraft_audio_GameAudio *hxc_l_tmp_load_result_n336 = hxc_l_audio;
      hxc_l_gc_roots[217] = (const void *)hxc_l_tmp_load_result_n336;
      if (hxc_l_tmp_load_result_n336 == NULL)
      {
        abort();
      }
      hxc_caxecraft_audio_GameAudio_advance(hxc_l_tmp_load_result_n336, hxc_l_frameSeconds);
      bool hxc_l_tmp_native_call_result_n338 = IsWindowFocused();
      bool hxc_l_focused = hxc_l_tmp_native_call_result_n338;
      bool hxc_l_tmp_call_result_n340 = hxc_caxecraft_app_AppScreen_capturesPointer(hxc_l_screen);
      bool hxc_l_tmp_call_result_n342 = hxc_caxecraft_app_AppScreen_pausesSimulation(hxc_l_screen);
      bool hxc_l_tmp_load_result_n343 = hxc_l_focused;
      bool hxc_l_tmp_load_result_n344 = hxc_l_stickRan;
      struct hxc_caxecraft_app_RaylibGameInputSample hxc_l_tmp_call_result_n346 = hxc_caxecraft_app_RaylibGameInput_sampleGameInput(hxc_l_tmp_call_result_n340, hxc_l_tmp_call_result_n342, hxc_l_tmp_load_result_n343, hxc_l_tmp_load_result_n344, hxc_l_frameSeconds);
      struct hxc_caxecraft_app_RaylibGameInputSample hxc_l_realInput = hxc_l_tmp_call_result_n346;
      hxc_l_stickRan = hxc_l_realInput.hxc_stickRan;
      struct hxc_caxecraft_pilot_GameInputFrame hxc_l_frameInput = hxc_l_realInput.hxc_frame;
      int32_t hxc_l_promptDevice = hxc_l_realInput.hxc_promptDevice;
      enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n350 = hxc_l_screen;
      bool hxc_l_tmp_load_result_n351 = hxc_l_focused;
      bool hxc_l_tmp_native_call_result_n352 = IsKeyPressed((int32_t)77);
      bool hxc_l_tmp_call_result_n353 = hxc_caxecraft_app_AppScreen_togglesSound(hxc_l_tmp_load_result_n350, hxc_l_tmp_load_result_n351, hxc_l_tmp_native_call_result_n352);
      if (hxc_l_tmp_call_result_n353)
      {
        struct hxc_caxecraft_audio_GameAudio *hxc_l_tmp_load_result_n354 = hxc_l_audio;
        hxc_l_gc_roots[218] = (const void *)hxc_l_tmp_load_result_n354;
        if (hxc_l_tmp_load_result_n354 == NULL)
        {
          abort();
        }
        hxc_caxecraft_audio_GameAudio_toggle(hxc_l_tmp_load_result_n354);
        hxc_l_gc_roots[219] = (const void *)hxc_l_audio;
        hxc_caxecraft_audio_GameAudio_play(hxc_l_audio, (hxc_string){ (const uint8_t *)"menu", 4, true, NULL });
        enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n356 = hxc_l_screen;
        int32_t hxc_l_tmp_record_field_load_result_n357 = hxc_l_character.hxc_vitals.hxc_health;
        bool hxc_l_tmp_call_result_n359 = hxc_caxecraft_app_LevelProblem_stoppedSignIsVisible(hxc_l_tmp_load_result_n356, hxc_l_tmp_record_field_load_result_n357 <= 0, hxc_l_conversation.hxc_has_value);
        if (hxc_l_tmp_call_result_n359)
        {
          struct hxc_caxecraft_app_ShortSigns *hxc_l_tmp_load_result_n360 = hxc_l_shortSigns;
          if (hxc_l_tmp_load_result_n360 == NULL)
          {
            abort();
          }
          struct hxc_caxecraft_audio_GameAudio *hxc_l_tmp_load_result_n361 = hxc_l_audio;
          hxc_l_gc_roots[220] = (const void *)hxc_l_tmp_load_result_n361;
          if (hxc_l_tmp_load_result_n361 == NULL)
          {
            abort();
          }
          enum hxc_caxecraft_audio_SoundStatus hxc_l_tmp_instance_call_result_n362 = hxc_caxecraft_audio_GameAudio_status(hxc_l_tmp_load_result_n361);
          hxc_caxecraft_app_ShortSigns_soundChanged(hxc_l_tmp_load_result_n360, hxc_l_tmp_instance_call_result_n362);
        }
      }
      bool hxc_l_tmp_call_result_n363 = hxc_caxecraft_app_RaylibGameInput_debugHudTogglePressed();
      if (hxc_l_tmp_call_result_n363)
      {
        hxc_l_debugHudVisible = !hxc_l_debugHudVisible;
      }
      double hxc_l_moveForward = hxc_l_frameInput.hxc_moveForward;
      double hxc_l_moveRight = hxc_l_frameInput.hxc_moveRight;
      double hxc_l_lookYaw = hxc_l_frameInput.hxc_lookYaw;
      double hxc_l_lookPitch = hxc_l_frameInput.hxc_lookPitch;
      bool hxc_l_jumpPressed = hxc_l_frameInput.hxc_jumpPressed;
      bool hxc_l_riseHeld = hxc_l_frameInput.hxc_riseHeld;
      bool hxc_l_primaryPressed = hxc_l_frameInput.hxc_primaryPressed;
      bool hxc_l_secondaryPressed = hxc_l_frameInput.hxc_secondaryPressed;
      bool hxc_l_interactPressed = hxc_l_frameInput.hxc_interactPressed;
      bool hxc_l_travelPressed = hxc_l_frameInput.hxc_travelPressed;
      bool hxc_l_pausePressed = hxc_l_frameInput.hxc_pausePressed;
      bool hxc_l_capturePressed = hxc_l_frameInput.hxc_capturePressed;
      bool hxc_l_quitPressed = false;
      bool hxc_l_tmp_record_field_load_result_n377 = hxc_l_frameInput.hxc_quitPressed;
      bool hxc_l_tmp_short_circuit_result_n191 = hxc_l_tmp_record_field_load_result_n377;
      if (hxc_l_tmp_record_field_load_result_n377)
      {
        bool hxc_l_tmp_call_result_n379 = hxc_caxecraft_app_AppScreen_quitKeyCloses(hxc_l_screen);
        hxc_l_tmp_short_circuit_result_n191 = hxc_l_tmp_call_result_n379;
      }
      bool hxc_l_closeAsked = hxc_l_tmp_short_circuit_result_n191;
      int32_t hxc_l_hotbarSelection = hxc_l_frameInput.hxc_hotbarSelection;
      int32_t hxc_l_hotbarCycle = hxc_l_frameInput.hxc_hotbarCycle;
      bool hxc_l_menuNextPressed = hxc_l_frameInput.hxc_menuNextPressed;
      bool hxc_l_menuConfirmPressed = hxc_l_frameInput.hxc_menuConfirmPressed;
      bool hxc_l_tmp_native_call_result_n385 = IsKeyPressed((int32_t)76);
      bool hxc_l_languagePressed = hxc_l_tmp_native_call_result_n385;
      bool hxc_l_descendHeld = hxc_l_frameInput.hxc_descendHeld;
      bool hxc_l_runHeld = hxc_l_frameInput.hxc_runHeld;
      bool hxc_l_flyPressed = hxc_l_frameInput.hxc_flyPressed;
      bool hxc_l_inputAllowsFlight = true;
      bool hxc_l_tmp_call_result_n390 = hxc_caxecraft_app_AppScreen_capturesPointer(hxc_l_screen);
      bool hxc_l_tmp_call_result_n391 = hxc_caxecraft_app_RaylibGameInput_cameraTogglePressed(hxc_l_tmp_call_result_n390);
      bool hxc_l_cameraTogglePressed = hxc_l_tmp_call_result_n391;
      bool hxc_l_tmp_load_result_n392 = hxc_l_focused;
      bool hxc_l_tmp_short_circuit_result_n203 = hxc_l_tmp_load_result_n392;
      if (hxc_l_tmp_load_result_n392)
      {
        bool hxc_l_tmp_call_result_n393 = hxc_caxecraft_app_RaylibGameInput_backPressed();
        hxc_l_tmp_short_circuit_result_n203 = hxc_l_tmp_call_result_n393;
      }
      bool hxc_l_backPressed = hxc_l_tmp_short_circuit_result_n203;
      bool hxc_l_defeated = hxc_l_character.hxc_vitals.hxc_health <= 0;
      struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n396 = hxc_l_levelProblems;
      if (hxc_l_tmp_load_result_n396 == NULL)
      {
        abort();
      }
      double hxc_l_tmp_load_result_n397 = hxc_l_frameSeconds;
      enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n398 = hxc_l_screen;
      bool hxc_l_tmp_load_result_n399 = hxc_l_defeated;
      bool hxc_l_tmp_call_result_n401 = hxc_caxecraft_app_LevelProblem_levelProblemIsVisible(hxc_l_tmp_load_result_n398, hxc_l_tmp_load_result_n399, hxc_l_conversation.hxc_has_value);
      hxc_caxecraft_app_LevelProblemBoard_advance(hxc_l_tmp_load_result_n396, hxc_l_tmp_load_result_n397, hxc_l_tmp_call_result_n401);
      struct hxc_caxecraft_app_ShortSigns *hxc_l_tmp_load_result_n402 = hxc_l_shortSigns;
      if (hxc_l_tmp_load_result_n402 == NULL)
      {
        abort();
      }
      double hxc_l_tmp_load_result_n403 = hxc_l_frameSeconds;
      enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n404 = hxc_l_screen;
      bool hxc_l_tmp_load_result_n405 = hxc_l_defeated;
      bool hxc_l_tmp_call_result_n407 = hxc_caxecraft_app_LevelProblem_stoppedSignIsVisible(hxc_l_tmp_load_result_n404, hxc_l_tmp_load_result_n405, hxc_l_conversation.hxc_has_value);
      hxc_caxecraft_app_ShortSigns_advance(hxc_l_tmp_load_result_n402, hxc_l_tmp_load_result_n403, hxc_l_tmp_call_result_n407, hxc_l_enemyAlertIsShown);
      enum hxc_caxecraft_app_AppScreen hxc_l_tmp_static_call_argument_0_n205 = hxc_l_screen;
      bool hxc_l_tmp_static_call_argument_1_n206 = hxc_l_focused;
      bool hxc_l_tmp_load_result_n411 = hxc_l_pausePressed;
      bool hxc_l_tmp_short_circuit_result_n207 = hxc_l_tmp_load_result_n411;
      if (!hxc_l_tmp_load_result_n411)
      {
        hxc_l_tmp_short_circuit_result_n207 = hxc_l_closeRequested;
      }
      bool hxc_l_tmp_short_circuit_load_result_n413 = hxc_l_tmp_short_circuit_result_n207;
      bool hxc_l_tmp_short_circuit_result_n208 = hxc_l_tmp_short_circuit_load_result_n413;
      if (!hxc_l_tmp_short_circuit_load_result_n413)
      {
        hxc_l_tmp_short_circuit_result_n208 = hxc_l_levelFault;
      }
      bool hxc_l_tmp_short_circuit_load_result_n415 = hxc_l_tmp_short_circuit_result_n208;
      enum hxc_caxecraft_app_AppScreen hxc_l_tmp_static_call_argument_0_load_result_n416 = hxc_l_tmp_static_call_argument_0_n205;
      bool hxc_l_tmp_call_result_n418 = hxc_caxecraft_app_AppScreen_stopsEditorTestPlay(hxc_l_tmp_static_call_argument_0_load_result_n416, hxc_l_tmp_static_call_argument_1_n206, hxc_l_tmp_short_circuit_load_result_n415);
      if (!hxc_l_tmp_call_result_n418)
      {
        hxc_l_gc_roots[231] = (const void *)NULL;
        struct hxc_caxecraft_content_CampaignLevel *hxc_l_requestedCampaignLevel = NULL;
        hxc_l_gc_roots[232] = (const void *)NULL;
        struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_requestedCampaignPortal = NULL;
        if (hxc_l_screen == hxc_caxecraft_app_AppScreen_Playing)
        {
          hxc_l_gc_roots[287] = (const void *)hxc_l_pendingCampaignPortal;
          hxc_l_requestedCampaignPortal = hxc_l_pendingCampaignPortal;
          hxc_l_gc_roots[288] = (const void *)NULL;
          hxc_l_pendingCampaignPortal = NULL;
        }
        bool hxc_l_tmp_load_result_n504 = hxc_l_loadingAtFrameStart;
        bool hxc_l_tmp_short_circuit_result_n226 = hxc_l_tmp_load_result_n504;
        if (hxc_l_tmp_load_result_n504)
        {
          hxc_l_tmp_short_circuit_result_n226 = hxc_l_loadingFramePresented;
        }
        if (hxc_l_tmp_short_circuit_result_n226)
        {
          hxc_l_gc_roots[289] = (const void *)hxc_l_pendingCampaignLevel;
          hxc_l_requestedCampaignLevel = hxc_l_pendingCampaignLevel;
        }
        bool hxc_l_requestedFromCampaignMenu = false;
        struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n508 = hxc_l_requestedCampaignLevel;
        hxc_l_gc_roots[290] = (const void *)hxc_l_tmp_load_result_n508;
        hxc_l_gc_roots[291] = (const void *)NULL;
        bool hxc_l_tmp_short_circuit_result_n229 = hxc_l_tmp_load_result_n508 != NULL;
        if (hxc_l_tmp_load_result_n508 != NULL)
        {
          hxc_l_tmp_short_circuit_result_n229 = hxc_l_loadingAtFrameStart;
        }
        bool hxc_l_requestedFromAuthoredExit = hxc_l_tmp_short_circuit_result_n229;
        bool hxc_l_tmp_load_result_n511 = hxc_l_levelFault;
        bool hxc_l_tmp_short_circuit_result_n230 = !hxc_l_tmp_load_result_n511;
        if (!hxc_l_tmp_load_result_n511)
        {
          enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n512 = hxc_l_screen;
          bool hxc_l_tmp_call_result_n514 = hxc_caxecraft_app_TitleMenuFlow_allowsCampaignTravel(hxc_l_tmp_load_result_n512, hxc_l_selectedMode);
          hxc_l_tmp_short_circuit_result_n230 = hxc_l_tmp_call_result_n514;
        }
        bool hxc_l_tmp_short_circuit_load_result_n515 = hxc_l_tmp_short_circuit_result_n230;
        bool hxc_l_tmp_short_circuit_result_n231 = hxc_l_tmp_short_circuit_load_result_n515;
        if (hxc_l_tmp_short_circuit_load_result_n515)
        {
          hxc_l_tmp_short_circuit_result_n231 = hxc_l_travelPressed;
        }
        if (hxc_l_tmp_short_circuit_result_n231)
        {
          hxc_l_gc_roots[292] = (const void *)hxc_l_campaign;
          struct hxc_caxecraft_content_CampaignManifest *hxc_l_selectedCampaign_h488580c4784b = hxc_l_campaign;
          hxc_l_gc_roots[293] = (const void *)hxc_l_campaignLevel;
          struct hxc_caxecraft_content_CampaignLevel *hxc_l_sourceLevel = hxc_l_campaignLevel;
          struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n520 = hxc_l_selectedCampaign_h488580c4784b;
          hxc_l_gc_roots[294] = (const void *)hxc_l_tmp_load_result_n520;
          hxc_l_gc_roots[295] = (const void *)NULL;
          bool hxc_l_tmp_short_circuit_result_n234 = hxc_l_tmp_load_result_n520 != NULL;
          if (hxc_l_tmp_load_result_n520 != NULL)
          {
            hxc_l_gc_roots[296] = (const void *)hxc_l_sourceLevel;
            hxc_l_gc_roots[297] = (const void *)NULL;
            hxc_l_tmp_short_circuit_result_n234 = hxc_l_sourceLevel != NULL;
          }
          if (hxc_l_tmp_short_circuit_result_n234)
          {
            struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n523 = hxc_l_selectedCampaign_h488580c4784b;
            hxc_l_gc_roots[298] = (const void *)hxc_l_tmp_load_result_n523;
            if (hxc_l_tmp_load_result_n523 == NULL)
            {
              abort();
            }
            struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n524 = hxc_l_sourceLevel;
            hxc_l_gc_roots[299] = (const void *)hxc_l_tmp_load_result_n524;
            if (hxc_l_tmp_load_result_n524 == NULL)
            {
              abort();
            }
            hxc_string hxc_l_tmp_class_field_load_result_n525 = (*hxc_l_tmp_load_result_n524).hxc_id;
            struct hxc_caxecraft_content_CampaignTransition *hxc_l_tmp_instance_call_result_n526 = hxc_caxecraft_content_CampaignManifest_unambiguousTransitionFrom(hxc_l_tmp_load_result_n523, hxc_l_tmp_class_field_load_result_n525);
            hxc_l_gc_roots[300] = (const void *)hxc_l_tmp_instance_call_result_n526;
            struct hxc_caxecraft_content_CampaignTransition *hxc_l_transition_h8aff4cd438d1 = hxc_l_tmp_instance_call_result_n526;
            hxc_l_gc_roots[301] = (const void *)hxc_l_transition_h8aff4cd438d1;
            hxc_l_gc_roots[302] = (const void *)NULL;
            if (hxc_l_transition_h8aff4cd438d1 == NULL)
            {
              struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n528 = hxc_l_sourceLevel;
              hxc_l_gc_roots[303] = (const void *)hxc_l_tmp_load_result_n528;
              if (hxc_l_tmp_load_result_n528 == NULL)
              {
                abort();
              }
              hxc_string hxc_l_tmp_class_field_load_result_n529 = (*hxc_l_tmp_load_result_n528).hxc_id;
              hxc_string hxc_l_tmp_string_concat_result_n530 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
              if (hxc_string_concat_ref((hxc_string){ (const uint8_t *)"caxecraft: campaign travel requires exactly one outgoing transition from ", 73, true, NULL }, hxc_l_tmp_class_field_load_result_n529, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n530) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_l_tmp_sys_println_string_argument_owner_n236 = hxc_l_tmp_string_concat_result_n530;
              if (hxc_io_println(hxc_l_tmp_sys_println_string_argument_owner_n236) != HXC_STATUS_OK)
              {
                if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n236) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_record_afcab840_destroy(&hxc_l_initialView);
                if (hxc_string_release(&hxc_l_tmp_object_storage_n151.hxc_answer) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_optional_ec65b701_destroy(&hxc_l_tmp_object_storage_n149.hxc_shown);
                hxc_record_c4001759_destroy(&hxc_l_adventureStart);
                hxc_record_c4001759_destroy(&hxc_l_presentStart);
                hxc_record_afcab840_destroy(&hxc_l_tmp_static_call_argument_0_owner_n102);
                if (hxc_array_ref_release(hxc_l_itemDrops) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_array_ref_release(hxc_l_enemies) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_enum_e13ea882_destroy(&hxc_l_tmp_static_call_argument_0_owner_n97);
                if (hxc_string_release(&hxc_l_currentObjectiveId) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_string_release(&hxc_l_latestJournalId) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_array_ref_release(hxc_l_waitingTalks) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_string_release(&hxc_l_activeDialogue) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_record_87f21908_destroy(&hxc_l_inventory);
                if (hxc_array_ref_release(hxc_l_tmp_object_storage_n86.hxc_stateStartTicks) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_array_ref_release(hxc_l_tmp_object_storage_n86.hxc_stateIds) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_array_ref_release(hxc_l_tmp_object_storage_n86.hxc_objectIds) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_record_afcab840_destroy(&hxc_l_initialPresentation);
                if (hxc_array_ref_release(hxc_l_initialEnemies) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_array_ref_release(hxc_l_initialActorPhases) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_record_f6127605_destroy(&hxc_l_receipt);
                if (hxc_string_release(&hxc_l_levelLabel) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_enum_4b68fff2_destroy(&hxc_l_g_h9bff203efd84);
                if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_optional_8b5f84c1_destroy(&hxc_l_activeEditorTestPlay);
                hxc_record_f6127605_destroy(&hxc_l_tmp_record_field_logicalPath_receiver_owner_n16);
                hxc_enum_fcb4401b_destroy(&hxc_l_g_h14daa0fd57c5);
                if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
                {
                  abort();
                }
                abort();
              }
              if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n236) != HXC_STATUS_OK)
              {
                abort();
              }
            }
            else
            {
              struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n532 = hxc_l_selectedCampaign_h488580c4784b;
              hxc_l_gc_roots[304] = (const void *)hxc_l_tmp_load_result_n532;
              if (hxc_l_tmp_load_result_n532 == NULL)
              {
                abort();
              }
              struct hxc_caxecraft_content_CampaignTransition *hxc_l_tmp_load_result_n533 = hxc_l_transition_h8aff4cd438d1;
              hxc_l_gc_roots[305] = (const void *)hxc_l_tmp_load_result_n533;
              if (hxc_l_tmp_load_result_n533 == NULL)
              {
                abort();
              }
              hxc_string hxc_l_tmp_class_field_load_result_n534 = (*hxc_l_tmp_load_result_n533).hxc_destinationLevel;
              struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_instance_call_result_n535 = hxc_caxecraft_content_CampaignManifest_level(hxc_l_tmp_load_result_n532, hxc_l_tmp_class_field_load_result_n534);
              hxc_l_gc_roots[306] = (const void *)hxc_l_tmp_instance_call_result_n535;
              struct hxc_caxecraft_content_CampaignLevel *hxc_l_destination_hb7c56e7efd53 = hxc_l_tmp_instance_call_result_n535;
              hxc_l_gc_roots[307] = (const void *)hxc_l_destination_hb7c56e7efd53;
              hxc_l_gc_roots[308] = (const void *)NULL;
              if (hxc_l_destination_hb7c56e7efd53 == NULL)
              {
                if (hxc_io_println((hxc_string){ (const uint8_t *)"caxecraft: campaign destination disappeared after manifest validation", 69, true, NULL }) != HXC_STATUS_OK)
                {
                  abort();
                }
              }
              else
              {
                hxc_l_gc_roots[309] = (const void *)hxc_l_destination_hb7c56e7efd53;
                hxc_l_requestedCampaignLevel = hxc_l_destination_hb7c56e7efd53;
              }
            }
          }
        }
        enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n538 = hxc_l_screen;
        bool hxc_l_tmp_short_circuit_result_n239 = hxc_l_tmp_load_result_n538 == hxc_caxecraft_app_AppScreen_Paused;
        if (!(hxc_l_tmp_load_result_n538 == hxc_caxecraft_app_AppScreen_Paused))
        {
          struct hxc_caxecraft_app_PauseMenu *hxc_l_tmp_load_result_n540 = hxc_l_pauseMenu;
          if (hxc_l_tmp_load_result_n540 == NULL)
          {
            abort();
          }
          struct hxc_optional_caxecraft_app_PlayQuestion hxc_l_tmp_class_field_load_result_n541 = (*hxc_l_tmp_load_result_n540).hxc_asked;
          hxc_l_tmp_short_circuit_result_n239 = hxc_l_tmp_class_field_load_result_n541.hxc_has_value;
        }
        bool hxc_l_menuUsesInput = hxc_l_tmp_short_circuit_result_n239;
        bool hxc_l_resumeRequested = false;
        bool hxc_l_questionOpened = false;
        bool hxc_l_tmp_load_result_n543 = hxc_l_closeAsked;
        bool hxc_l_tmp_short_circuit_result_n242 = hxc_l_tmp_load_result_n543;
        if (hxc_l_tmp_load_result_n543)
        {
          struct hxc_caxecraft_app_PauseMenu *hxc_l_tmp_load_result_n544 = hxc_l_pauseMenu;
          if (hxc_l_tmp_load_result_n544 == NULL)
          {
            abort();
          }
          struct hxc_optional_caxecraft_app_PlayQuestion hxc_l_tmp_class_field_load_result_n545 = (*hxc_l_tmp_load_result_n544).hxc_asked;
          hxc_l_tmp_short_circuit_result_n242 = !hxc_l_tmp_class_field_load_result_n545.hxc_has_value;
        }
        if (hxc_l_tmp_short_circuit_result_n242)
        {
          bool hxc_l_tmp_call_result_n548 = hxc_caxecraft_app_AppScreen_isPlaying(hxc_l_screen);
          bool hxc_l_tmp_short_circuit_result_n244 = hxc_l_tmp_call_result_n548;
          if (!hxc_l_tmp_call_result_n548)
          {
            hxc_l_tmp_short_circuit_result_n244 = hxc_l_screen == hxc_caxecraft_app_AppScreen_Paused;
          }
          bool hxc_l_tmp_static_call_argument_0_n245 = hxc_l_tmp_short_circuit_result_n244;
          int32_t hxc_l_tmp_static_call_argument_1_n246 = hxc_l_selectedMode;
          struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n553 = hxc_l_session;
          hxc_l_gc_roots[310] = (const void *)hxc_l_tmp_load_result_n553;
          if (hxc_l_tmp_load_result_n553 == NULL)
          {
            abort();
          }
          bool hxc_l_tmp_instance_call_result_n554 = hxc_caxecraft_domain_GameSession_playerChangedBlocks(hxc_l_tmp_load_result_n553);
          bool hxc_l_tmp_short_circuit_result_n247 = hxc_l_tmp_instance_call_result_n554;
          if (hxc_l_tmp_instance_call_result_n554)
          {
            struct hxc_caxecraft_app_UnsavedBuilding *hxc_l_tmp_load_result_n555 = hxc_l_unsavedBuilding;
            if (hxc_l_tmp_load_result_n555 == NULL)
            {
              abort();
            }
            bool hxc_l_tmp_class_field_load_result_n556 = (*hxc_l_tmp_load_result_n555).hxc_lossAccepted;
            hxc_l_tmp_short_circuit_result_n247 = !hxc_l_tmp_class_field_load_result_n556;
          }
          bool hxc_l_tmp_short_circuit_load_result_n557 = hxc_l_tmp_short_circuit_result_n247;
          bool hxc_l_tmp_static_call_argument_0_load_result_n558 = hxc_l_tmp_static_call_argument_0_n245;
          struct hxc_optional_caxecraft_app_PlayQuestion hxc_l_tmp_call_result_n560 = hxc_caxecraft_app_PauseMenu_closingQuestion(hxc_l_tmp_static_call_argument_0_load_result_n558, hxc_l_tmp_static_call_argument_1_n246, hxc_l_tmp_short_circuit_load_result_n557);
          struct hxc_optional_caxecraft_app_PlayQuestion hxc_l_closing = hxc_l_tmp_call_result_n560;
          if (!hxc_l_closing.hxc_has_value)
          {
            hxc_l_quit = true;
          }
          else
          {
            struct hxc_caxecraft_app_PauseMenu *hxc_l_tmp_load_result_n562 = hxc_l_pauseMenu;
            if (hxc_l_tmp_load_result_n562 == NULL)
            {
              abort();
            }
            struct hxc_optional_caxecraft_app_PlayQuestion hxc_l_tmp_load_result_n563 = hxc_l_closing;
            if (!hxc_l_tmp_load_result_n563.hxc_has_value)
            {
              abort();
            }
            hxc_caxecraft_app_PauseMenu_ask(hxc_l_tmp_load_result_n562, hxc_l_tmp_load_result_n563.hxc_value);
            hxc_l_questionOpened = true;
          }
        }
        else
        {
          bool hxc_l_tmp_load_result_n565 = hxc_l_menuUsesInput;
          bool hxc_l_tmp_short_circuit_result_n248 = hxc_l_tmp_load_result_n565;
          if (hxc_l_tmp_load_result_n565)
          {
            hxc_l_tmp_short_circuit_result_n248 = hxc_l_focused;
          }
          if (hxc_l_tmp_short_circuit_result_n248)
          {
            struct Vector2 hxc_l_tmp_native_call_result_n568 = GetMousePosition();
            struct Vector2 hxc_l_pauseMouse = hxc_l_tmp_native_call_result_n568;
            int32_t hxc_l_tmp_native_call_result_n569 = GetScreenWidth();
            int32_t hxc_l_pauseWidth = (int32_t)hxc_l_tmp_native_call_result_n569;
            int32_t hxc_l_tmp_native_call_result_n570 = GetScreenHeight();
            int32_t hxc_l_pauseHeight = (int32_t)hxc_l_tmp_native_call_result_n570;
            struct hxc_caxecraft_app_PauseMenu *hxc_l_tmp_load_result_n571 = hxc_l_pauseMenu;
            if (hxc_l_tmp_load_result_n571 == NULL)
            {
              abort();
            }
            struct hxc_optional_caxecraft_app_PlayQuestion hxc_l_tmp_class_field_load_result_n572 = (*hxc_l_tmp_load_result_n571).hxc_asked;
            int32_t hxc_l_tmp_conditional_result_n253 = 0;
            if (hxc_l_tmp_class_field_load_result_n572.hxc_has_value)
            {
              int32_t hxc_l_tmp_load_result_n573 = hxc_l_pauseWidth;
              struct hxc_caxecraft_app_QuestionLayout hxc_l_tmp_call_result_n575 = hxc_caxecraft_app_PauseMenu_questionLayout(hxc_l_tmp_load_result_n573, hxc_l_pauseHeight);
              hxc_l_tmp_conditional_result_n253 = hxc_l_tmp_call_result_n575.hxc_buttonsTop;
            }
            else
            {
              int32_t hxc_l_tmp_load_result_n577 = hxc_l_pauseWidth;
              int32_t hxc_l_tmp_load_result_n578 = hxc_l_pauseHeight;
              bool hxc_l_tmp_string_null_equality_result_n254 = hxc_l_latestJournalId.data != NULL;
              struct hxc_caxecraft_app_HudModalLayout hxc_l_tmp_call_result_n581 = hxc_caxecraft_app_HudLayout_hudModalLayout(hxc_l_tmp_load_result_n577, hxc_l_tmp_load_result_n578, hxc_l_tmp_string_null_equality_result_n254);
              hxc_l_tmp_conditional_result_n253 = hxc_l_tmp_call_result_n581.hxc_pauseButtonsTop;
            }
            int32_t hxc_l_pauseButtonsTop = hxc_l_tmp_conditional_result_n253;
            int32_t hxc_l_tmp_load_result_n584 = hxc_l_pauseWidth;
            int32_t hxc_l_tmp_load_result_n585 = hxc_l_pauseButtonsTop;
            struct Vector2 hxc_l_tmp_load_result_n586 = hxc_l_pauseMouse;
            int32_t hxc_l_tmp_call_result_n590 = hxc_caxecraft_app_ChoiceButton_choiceButtonAt(hxc_l_tmp_load_result_n584, hxc_l_tmp_load_result_n585, 2, (double)hxc_l_tmp_load_result_n586.x, (double)hxc_l_pauseMouse.y);
            int32_t hxc_l_pauseChoice = hxc_l_tmp_call_result_n590;
            bool hxc_l_tmp_native_call_result_n591 = IsMouseButtonPressed((int32_t)0);
            bool hxc_l_pausePointerPressed = hxc_l_tmp_native_call_result_n591;
            struct Vector2 hxc_l_tmp_native_call_result_n592 = GetMouseDelta();
            struct Vector2 hxc_l_pauseMouseMove = hxc_l_tmp_native_call_result_n592;
            struct Vector2 hxc_l_tmp_load_result_n593 = hxc_l_pauseMouseMove;
            bool hxc_l_tmp_short_circuit_result_n259 = (double)hxc_l_tmp_load_result_n593.x != 0.0;
            if (!((double)hxc_l_tmp_load_result_n593.x != 0.0))
            {
              hxc_l_tmp_short_circuit_result_n259 = (double)hxc_l_pauseMouseMove.y != 0.0;
            }
            bool hxc_l_pausePointerMoved = hxc_l_tmp_short_circuit_result_n259;
            double hxc_l_questionSeconds = hxc_l_frameSeconds;
            struct hxc_caxecraft_app_PauseMenu *hxc_l_tmp_load_result_n599 = hxc_l_pauseMenu;
            if (hxc_l_tmp_load_result_n599 == NULL)
            {
              abort();
            }
            struct hxc_optional_caxecraft_app_PlayQuestion hxc_l_tmp_class_field_load_result_n600 = (*hxc_l_tmp_load_result_n599).hxc_asked;
            bool hxc_l_questionWasOpen = hxc_l_tmp_class_field_load_result_n600.hxc_has_value;
            struct hxc_caxecraft_app_PauseMenu *hxc_l_tmp_instance_call_receiver_n263 = hxc_l_pauseMenu;
            bool hxc_l_tmp_record_field_next_n264 = hxc_l_menuNextPressed;
            bool hxc_l_tmp_record_field_confirm_n265 = hxc_l_menuConfirmPressed;
            bool hxc_l_tmp_load_result_n604 = hxc_l_pausePressed;
            bool hxc_l_tmp_short_circuit_result_n266 = hxc_l_tmp_load_result_n604;
            if (!hxc_l_tmp_load_result_n604)
            {
              hxc_l_tmp_short_circuit_result_n266 = hxc_l_capturePressed;
            }
            bool hxc_l_tmp_short_circuit_load_result_n606 = hxc_l_tmp_short_circuit_result_n266;
            bool hxc_l_tmp_short_circuit_result_n267 = hxc_l_tmp_short_circuit_load_result_n606;
            if (!hxc_l_tmp_short_circuit_load_result_n606)
            {
              hxc_l_tmp_short_circuit_result_n267 = hxc_l_backPressed;
            }
            bool hxc_l_tmp_short_circuit_load_result_n608 = hxc_l_tmp_short_circuit_result_n267;
            int32_t hxc_l_tmp_load_result_n609 = hxc_l_pauseChoice;
            bool hxc_l_tmp_load_result_n610 = hxc_l_pausePointerMoved;
            bool hxc_l_tmp_load_result_n611 = hxc_l_pausePointerPressed;
            int32_t hxc_l_tmp_load_result_n612 = hxc_l_selectedMode;
            double hxc_l_tmp_load_result_n613 = hxc_l_questionSeconds;
            bool hxc_l_tmp_record_field_confirm_load_result_n614 = hxc_l_tmp_record_field_confirm_n265;
            bool hxc_l_tmp_record_field_next_load_result_n615 = hxc_l_tmp_record_field_next_n264;
            struct hxc_caxecraft_app_PauseMenu *hxc_l_tmp_instance_call_receiver_load_result_n617 = hxc_l_tmp_instance_call_receiver_n263;
            if (hxc_l_tmp_instance_call_receiver_load_result_n617 == NULL)
            {
              abort();
            }
            enum hxc_caxecraft_app_PauseAnswer hxc_l_tmp_instance_call_result_n618 = hxc_caxecraft_app_PauseMenu_advance(hxc_l_tmp_instance_call_receiver_load_result_n617, (struct hxc_caxecraft_app_PauseMenuInput){ .hxc_cancel = hxc_l_tmp_short_circuit_load_result_n608, .hxc_confirm = hxc_l_tmp_record_field_confirm_load_result_n614, .hxc_elapsed = hxc_l_tmp_load_result_n613, .hxc_mode = hxc_l_tmp_load_result_n612, .hxc_next = hxc_l_tmp_record_field_next_load_result_n615, .hxc_pointer = hxc_l_tmp_load_result_n609, .hxc_pointerMoved = hxc_l_tmp_load_result_n610, .hxc_pointerPressed = hxc_l_tmp_load_result_n611 });
            enum hxc_caxecraft_app_PauseAnswer hxc_l_answer = hxc_l_tmp_instance_call_result_n618;
            enum hxc_caxecraft_app_PauseAnswer hxc_l_tmp_load_result_n619 = hxc_l_answer;
            bool hxc_l_tmp_short_circuit_result_n268 = hxc_l_tmp_load_result_n619 != hxc_caxecraft_app_PauseAnswer_NoAnswer;
            if (!(hxc_l_tmp_load_result_n619 != hxc_caxecraft_app_PauseAnswer_NoAnswer))
            {
              hxc_l_tmp_short_circuit_result_n268 = hxc_l_menuNextPressed;
            }
            bool hxc_l_tmp_short_circuit_load_result_n622 = hxc_l_tmp_short_circuit_result_n268;
            bool hxc_l_tmp_short_circuit_result_n269 = hxc_l_tmp_short_circuit_load_result_n622;
            if (!hxc_l_tmp_short_circuit_load_result_n622)
            {
              bool hxc_l_tmp_load_result_n623 = hxc_l_questionWasOpen;
              bool hxc_l_tmp_short_circuit_result_n270 = !hxc_l_tmp_load_result_n623;
              if (!hxc_l_tmp_load_result_n623)
              {
                struct hxc_caxecraft_app_PauseMenu *hxc_l_tmp_load_result_n624 = hxc_l_pauseMenu;
                if (hxc_l_tmp_load_result_n624 == NULL)
                {
                  abort();
                }
                struct hxc_optional_caxecraft_app_PlayQuestion hxc_l_tmp_class_field_load_result_n625 = (*hxc_l_tmp_load_result_n624).hxc_asked;
                hxc_l_tmp_short_circuit_result_n270 = hxc_l_tmp_class_field_load_result_n625.hxc_has_value;
              }
              hxc_l_tmp_short_circuit_result_n269 = hxc_l_tmp_short_circuit_result_n270;
            }
            if (hxc_l_tmp_short_circuit_result_n269)
            {
              struct hxc_caxecraft_audio_GameAudio *hxc_l_tmp_load_result_n628 = hxc_l_audio;
              hxc_l_gc_roots[311] = (const void *)hxc_l_tmp_load_result_n628;
              if (hxc_l_tmp_load_result_n628 == NULL)
              {
                abort();
              }
              hxc_caxecraft_audio_GameAudio_play(hxc_l_tmp_load_result_n628, (hxc_string){ (const uint8_t *)"menu", 4, true, NULL });
            }
            switch (hxc_l_answer) {
              case hxc_caxecraft_app_PauseAnswer_NoAnswer:
                {
                  break;
                }
              case hxc_caxecraft_app_PauseAnswer_KeepPlaying:
                {
                  hxc_l_resumeRequested = true;
                  break;
                }
              case hxc_caxecraft_app_PauseAnswer_GoToMenu:
                {
                  if (hxc_l_selectedMode == 1)
                  {
                    struct hxc_caxecraft_app_UnsavedBuilding *hxc_l_tmp_load_result_n631 = hxc_l_unsavedBuilding;
                    if (hxc_l_tmp_load_result_n631 == NULL)
                    {
                      abort();
                    }
                    hxc_caxecraft_app_UnsavedBuilding_acceptLoss(hxc_l_tmp_load_result_n631);
                  }
                  enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n633 = hxc_caxecraft_app_AppScreen_leavePausedLevel(hxc_l_screen);
                  hxc_l_screen = hxc_l_tmp_call_result_n633;
                  struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n634 = hxc_l_levelProblems;
                  if (hxc_l_tmp_load_result_n634 == NULL)
                  {
                    abort();
                  }
                  hxc_caxecraft_app_LevelProblemBoard_clear(hxc_l_tmp_load_result_n634);
                  break;
                }
              case hxc_caxecraft_app_PauseAnswer_CloseTheGame:
                {
                  hxc_l_quit = true;
                  break;
                }
              case hxc_caxecraft_app_PauseAnswer_KeepBuilding:
                {
                  enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n636 = hxc_caxecraft_app_AppScreen_closeCampaignSelection(hxc_l_screen);
                  hxc_l_screen = hxc_l_tmp_call_result_n636;
                  hxc_l_selectedMode = 0;
                  hxc_l_myWorldsHighlighted = false;
                  break;
                }
              case hxc_caxecraft_app_PauseAnswer_EraseAndStart:
                {
                  hxc_l_gc_roots[312] = (const void *)hxc_l_campaign;
                  struct hxc_caxecraft_content_CampaignManifest *hxc_l_chosenCampaign = hxc_l_campaign;
                  hxc_l_gc_roots[313] = (const void *)hxc_l_chosenCampaign;
                  hxc_l_gc_roots[314] = (const void *)NULL;
                  if (hxc_l_chosenCampaign != NULL)
                  {
                    struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n639 = hxc_l_chosenCampaign;
                    hxc_l_gc_roots[315] = (const void *)hxc_l_tmp_load_result_n639;
                    if (hxc_l_tmp_load_result_n639 == NULL)
                    {
                      abort();
                    }
                    struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n640 = (*hxc_l_tmp_load_result_n639).hxc_admittedLevels;
                    hxc_l_gc_roots[316] = (const void *)hxc_l_tmp_class_field_load_result_n640;
                    struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_array_get_result_n642;
                    if (hxc_array_ref_get_copy(hxc_l_tmp_class_field_load_result_n640, (size_t)hxc_l_selectedCampaignLevelIndex, &hxc_l_tmp_array_get_result_n642) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_l_gc_roots[317] = (const void *)hxc_l_tmp_array_get_result_n642;
                    hxc_l_requestedCampaignLevel = hxc_l_tmp_array_get_result_n642;
                    hxc_l_requestedFromCampaignMenu = true;
                  }
                  break;
                }
              default:
                {
                  abort();
                }
            }
          }
        }
        bool hxc_l_tmp_call_result_n644 = hxc_caxecraft_app_AppScreen_showsCampaignSelection(hxc_l_screen);
        bool hxc_l_tmp_short_circuit_result_n272 = hxc_l_tmp_call_result_n644;
        if (hxc_l_tmp_call_result_n644)
        {
          hxc_l_tmp_short_circuit_result_n272 = hxc_l_focused;
        }
        bool hxc_l_tmp_short_circuit_load_result_n646 = hxc_l_tmp_short_circuit_result_n272;
        bool hxc_l_tmp_short_circuit_result_n273 = hxc_l_tmp_short_circuit_load_result_n646;
        if (hxc_l_tmp_short_circuit_load_result_n646)
        {
          hxc_l_tmp_short_circuit_result_n273 = !hxc_l_menuUsesInput;
        }
        bool hxc_l_tmp_short_circuit_load_result_n648 = hxc_l_tmp_short_circuit_result_n273;
        bool hxc_l_tmp_short_circuit_result_n274 = hxc_l_tmp_short_circuit_load_result_n648;
        if (hxc_l_tmp_short_circuit_load_result_n648)
        {
          hxc_l_tmp_short_circuit_result_n274 = !hxc_l_questionOpened;
        }
        if (hxc_l_tmp_short_circuit_result_n274)
        {
          if (hxc_l_languagePressed)
          {
            struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n652 = hxc_l_uiCatalog;
            hxc_l_gc_roots[318] = (const void *)hxc_l_tmp_load_result_n652;
            if (hxc_l_tmp_load_result_n652 == NULL)
            {
              abort();
            }
            int32_t hxc_l_tmp_instance_call_result_n654 = hxc_caxecraft_localization_RuntimeUiCatalog_nextLocale(hxc_l_tmp_load_result_n652, hxc_l_locale);
            hxc_l_locale = hxc_l_tmp_instance_call_result_n654;
          }
          struct Vector2 hxc_l_tmp_native_call_result_n655 = GetMousePosition();
          struct Vector2 hxc_l_campaignMouse = hxc_l_tmp_native_call_result_n655;
          double hxc_l_tmp_static_call_argument_0_n277 = (double)hxc_l_campaignMouse.x;
          double hxc_l_tmp_static_call_argument_1_n278 = (double)hxc_l_campaignMouse.y;
          int32_t hxc_l_tmp_native_call_result_n660 = GetScreenWidth();
          int32_t hxc_l_tmp_static_call_argument_2_n279 = (int32_t)hxc_l_tmp_native_call_result_n660;
          int32_t hxc_l_tmp_native_call_result_n661 = GetScreenHeight();
          int32_t hxc_l_tmp_static_call_argument_3_n280 = (int32_t)hxc_l_tmp_native_call_result_n661;
          struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n662 = hxc_l_campaign;
          hxc_l_gc_roots[319] = (const void *)hxc_l_tmp_load_result_n662;
          hxc_l_gc_roots[320] = (const void *)NULL;
          int32_t hxc_l_tmp_conditional_result_n281 = 0;
          if (hxc_l_tmp_load_result_n662 == NULL)
          {
            hxc_l_tmp_conditional_result_n281 = 0;
          }
          else
          {
            struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n663 = hxc_l_campaign;
            hxc_l_gc_roots[321] = (const void *)hxc_l_tmp_load_result_n663;
            if (hxc_l_tmp_load_result_n663 == NULL)
            {
              abort();
            }
            struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n664 = (*hxc_l_tmp_load_result_n663).hxc_admittedLevels;
            hxc_l_gc_roots[322] = (const void *)hxc_l_tmp_class_field_load_result_n664;
            int32_t hxc_l_tmp_array_length_result_n665;
            if (hxc_array_ref_length(hxc_l_tmp_class_field_load_result_n664, &hxc_l_tmp_array_length_result_n665) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_tmp_conditional_result_n281 = hxc_l_tmp_array_length_result_n665;
          }
          int32_t hxc_l_tmp_conditional_load_result_n666 = hxc_l_tmp_conditional_result_n281;
          int32_t hxc_l_tmp_load_result_n667 = hxc_l_selectedCampaignLevelIndex;
          double hxc_l_tmp_static_call_argument_0_load_result_n668 = hxc_l_tmp_static_call_argument_0_n277;
          double hxc_l_tmp_static_call_argument_1_load_result_n669 = hxc_l_tmp_static_call_argument_1_n278;
          int32_t hxc_l_tmp_static_call_argument_2_load_result_n670 = hxc_l_tmp_static_call_argument_2_n279;
          struct hxc_caxecraft_app_CampaignMenuHit hxc_l_tmp_call_result_n672 = hxc_caxecraft_app_CampaignMenu_selectionAt(hxc_l_tmp_static_call_argument_0_load_result_n668, hxc_l_tmp_static_call_argument_1_load_result_n669, hxc_l_tmp_static_call_argument_2_load_result_n670, hxc_l_tmp_static_call_argument_3_n280, hxc_l_tmp_conditional_load_result_n666, hxc_l_tmp_load_result_n667);
          struct hxc_caxecraft_app_CampaignMenuHit hxc_l_campaignChoice = hxc_l_tmp_call_result_n672;
          bool hxc_l_tmp_native_call_result_n673 = IsMouseButtonPressed((int32_t)0);
          bool hxc_l_campaignPointerPressed = hxc_l_tmp_native_call_result_n673;
          int32_t hxc_l_tmp_record_field_selectedLevelIndex_n284 = hxc_l_selectedCampaignLevelIndex;
          struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n675 = hxc_l_campaign;
          hxc_l_gc_roots[323] = (const void *)hxc_l_tmp_load_result_n675;
          hxc_l_gc_roots[324] = (const void *)NULL;
          int32_t hxc_l_tmp_conditional_result_n285 = 0;
          if (hxc_l_tmp_load_result_n675 == NULL)
          {
            hxc_l_tmp_conditional_result_n285 = 0;
          }
          else
          {
            struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n676 = hxc_l_campaign;
            hxc_l_gc_roots[325] = (const void *)hxc_l_tmp_load_result_n676;
            if (hxc_l_tmp_load_result_n676 == NULL)
            {
              abort();
            }
            struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n677 = (*hxc_l_tmp_load_result_n676).hxc_admittedLevels;
            hxc_l_gc_roots[326] = (const void *)hxc_l_tmp_class_field_load_result_n677;
            int32_t hxc_l_tmp_array_length_result_n678;
            if (hxc_array_ref_length(hxc_l_tmp_class_field_load_result_n677, &hxc_l_tmp_array_length_result_n678) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_tmp_conditional_result_n285 = hxc_l_tmp_array_length_result_n678;
          }
          int32_t hxc_l_tmp_conditional_load_result_n679 = hxc_l_tmp_conditional_result_n285;
          bool hxc_l_tmp_load_result_n680 = hxc_l_menuNextPressed;
          bool hxc_l_tmp_load_result_n681 = hxc_l_menuConfirmPressed;
          bool hxc_l_tmp_load_result_n682 = hxc_l_pausePressed;
          struct hxc_caxecraft_app_CampaignMenuHit hxc_l_tmp_load_result_n683 = hxc_l_campaignChoice;
          bool hxc_l_tmp_load_result_n684 = hxc_l_campaignPointerPressed;
          struct hxc_caxecraft_app_CampaignMenuFrameOutcome hxc_l_tmp_call_result_n687 = hxc_caxecraft_app_CampaignMenuFlow_advanceCampaignMenuFrame((struct hxc_caxecraft_app_CampaignMenuFrameInput){ .hxc_cancelSelection = hxc_l_tmp_load_result_n682, .hxc_confirmSelection = hxc_l_tmp_load_result_n681, .hxc_cycleSelection = hxc_l_tmp_load_result_n680, .hxc_levelCount = hxc_l_tmp_conditional_load_result_n679, .hxc_pointerHit = hxc_l_tmp_load_result_n683, .hxc_pointerPressed = hxc_l_tmp_load_result_n684, .hxc_selectedLevelIndex = hxc_l_tmp_record_field_selectedLevelIndex_n284, .hxc_selectionEnabled = true });
          struct hxc_caxecraft_app_CampaignMenuFrameOutcome hxc_l_campaignFrame = hxc_l_tmp_call_result_n687;
          int32_t hxc_l_tmp_record_field_load_result_n688 = hxc_l_campaignFrame.hxc_selectedLevelIndex;
          int32_t hxc_l_tmp_load_result_n689 = hxc_l_selectedCampaignLevelIndex;
          bool hxc_l_tmp_short_circuit_result_n286 = hxc_l_tmp_record_field_load_result_n688 != hxc_l_tmp_load_result_n689;
          if (!(hxc_l_tmp_record_field_load_result_n688 != hxc_l_tmp_load_result_n689))
          {
            hxc_l_tmp_short_circuit_result_n286 = hxc_l_campaignFrame.hxc_backRequested;
          }
          bool hxc_l_tmp_short_circuit_load_result_n691 = hxc_l_tmp_short_circuit_result_n286;
          bool hxc_l_tmp_short_circuit_result_n287 = hxc_l_tmp_short_circuit_load_result_n691;
          if (!hxc_l_tmp_short_circuit_load_result_n691)
          {
            hxc_l_tmp_short_circuit_result_n287 = hxc_l_campaignFrame.hxc_launchRequested;
          }
          if (hxc_l_tmp_short_circuit_result_n287)
          {
            struct hxc_caxecraft_audio_GameAudio *hxc_l_tmp_load_result_n694 = hxc_l_audio;
            hxc_l_gc_roots[327] = (const void *)hxc_l_tmp_load_result_n694;
            if (hxc_l_tmp_load_result_n694 == NULL)
            {
              abort();
            }
            hxc_caxecraft_audio_GameAudio_play(hxc_l_tmp_load_result_n694, (hxc_string){ (const uint8_t *)"menu", 4, true, NULL });
          }
          hxc_l_selectedCampaignLevelIndex = hxc_l_campaignFrame.hxc_selectedLevelIndex;
          if (hxc_l_campaignFrame.hxc_backRequested)
          {
            enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n698 = hxc_caxecraft_app_AppScreen_closeCampaignSelection(hxc_l_screen);
            hxc_l_screen = hxc_l_tmp_call_result_n698;
            hxc_l_accumulator = 0.0;
            hxc_l_resetMotionThisFrame = true;
          }
          else
          {
            struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n699 = hxc_l_campaign;
            hxc_l_gc_roots[328] = (const void *)hxc_l_tmp_load_result_n699;
            hxc_l_gc_roots[329] = (const void *)NULL;
            bool hxc_l_tmp_short_circuit_result_n288 = hxc_l_tmp_load_result_n699 != NULL;
            if (hxc_l_tmp_load_result_n699 != NULL)
            {
              hxc_l_tmp_short_circuit_result_n288 = hxc_l_campaignFrame.hxc_launchRequested;
            }
            if (hxc_l_tmp_short_circuit_result_n288)
            {
              struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n702 = hxc_l_session;
              hxc_l_gc_roots[330] = (const void *)hxc_l_tmp_load_result_n702;
              if (hxc_l_tmp_load_result_n702 == NULL)
              {
                abort();
              }
              bool hxc_l_tmp_instance_call_result_n703 = hxc_caxecraft_domain_GameSession_playerChangedBlocks(hxc_l_tmp_load_result_n702);
              bool hxc_l_tmp_short_circuit_result_n289 = hxc_l_tmp_instance_call_result_n703;
              if (hxc_l_tmp_instance_call_result_n703)
              {
                struct hxc_caxecraft_app_UnsavedBuilding *hxc_l_tmp_load_result_n704 = hxc_l_unsavedBuilding;
                if (hxc_l_tmp_load_result_n704 == NULL)
                {
                  abort();
                }
                bool hxc_l_tmp_class_field_load_result_n705 = (*hxc_l_tmp_load_result_n704).hxc_lossAccepted;
                hxc_l_tmp_short_circuit_result_n289 = !hxc_l_tmp_class_field_load_result_n705;
              }
              if (hxc_l_tmp_short_circuit_result_n289)
              {
                struct hxc_caxecraft_app_PauseMenu *hxc_l_tmp_load_result_n707 = hxc_l_pauseMenu;
                if (hxc_l_tmp_load_result_n707 == NULL)
                {
                  abort();
                }
                hxc_caxecraft_app_PauseMenu_ask(hxc_l_tmp_load_result_n707, (struct hxc_caxecraft_app_PlayQuestion){ .hxc_tag = hxc_caxecraft_app_PlayQuestion_EraseBuilding });
              }
              else
              {
                struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n709 = hxc_l_campaign;
                hxc_l_gc_roots[331] = (const void *)hxc_l_tmp_load_result_n709;
                if (hxc_l_tmp_load_result_n709 == NULL)
                {
                  abort();
                }
                struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n710 = (*hxc_l_tmp_load_result_n709).hxc_admittedLevels;
                hxc_l_gc_roots[332] = (const void *)hxc_l_tmp_class_field_load_result_n710;
                struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_array_get_result_n712;
                if (hxc_array_ref_get_copy(hxc_l_tmp_class_field_load_result_n710, (size_t)hxc_l_selectedCampaignLevelIndex, &hxc_l_tmp_array_get_result_n712) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_l_gc_roots[333] = (const void *)hxc_l_tmp_array_get_result_n712;
                hxc_l_requestedCampaignLevel = hxc_l_tmp_array_get_result_n712;
                hxc_l_requestedFromCampaignMenu = true;
              }
            }
          }
        }
        bool hxc_l_tmp_call_result_n714 = hxc_caxecraft_app_AppScreen_showsTitle(hxc_l_screen);
        bool hxc_l_tmp_short_circuit_result_n290 = hxc_l_tmp_call_result_n714;
        if (hxc_l_tmp_call_result_n714)
        {
          hxc_l_tmp_short_circuit_result_n290 = hxc_l_focused;
        }
        bool hxc_l_tmp_short_circuit_load_result_n716 = hxc_l_tmp_short_circuit_result_n290;
        bool hxc_l_tmp_short_circuit_result_n291 = hxc_l_tmp_short_circuit_load_result_n716;
        if (hxc_l_tmp_short_circuit_load_result_n716)
        {
          hxc_l_tmp_short_circuit_result_n291 = !hxc_l_menuUsesInput;
        }
        bool hxc_l_tmp_short_circuit_load_result_n718 = hxc_l_tmp_short_circuit_result_n291;
        bool hxc_l_tmp_short_circuit_result_n292 = hxc_l_tmp_short_circuit_load_result_n718;
        if (hxc_l_tmp_short_circuit_load_result_n718)
        {
          hxc_l_tmp_short_circuit_result_n292 = !hxc_l_questionOpened;
        }
        if (hxc_l_tmp_short_circuit_result_n292)
        {
          enum hxc_caxecraft_app_AppScreen hxc_l_screenBeforeMenu = hxc_l_screen;
          int32_t hxc_l_modeBeforeMenu = hxc_l_selectedMode;
          if (hxc_l_languagePressed)
          {
            struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n724 = hxc_l_uiCatalog;
            hxc_l_gc_roots[337] = (const void *)hxc_l_tmp_load_result_n724;
            if (hxc_l_tmp_load_result_n724 == NULL)
            {
              abort();
            }
            int32_t hxc_l_tmp_instance_call_result_n726 = hxc_caxecraft_localization_RuntimeUiCatalog_nextLocale(hxc_l_tmp_load_result_n724, hxc_l_locale);
            hxc_l_locale = hxc_l_tmp_instance_call_result_n726;
          }
          struct Vector2 hxc_l_tmp_native_call_result_n727 = GetMousePosition();
          struct Vector2 hxc_l_menuMouse = hxc_l_tmp_native_call_result_n727;
          struct Vector2 hxc_l_tmp_load_result_n728 = hxc_l_menuMouse;
          struct Vector2 hxc_l_tmp_load_result_n730 = hxc_l_menuMouse;
          int32_t hxc_l_tmp_native_call_result_n732 = GetScreenWidth();
          int32_t hxc_l_tmp_native_call_result_n733 = GetScreenHeight();
          int32_t hxc_l_tmp_call_result_n734 = hxc_caxecraft_app_TitleMenu_selectionAt((double)hxc_l_tmp_load_result_n728.x, (double)hxc_l_tmp_load_result_n730.y, (int32_t)hxc_l_tmp_native_call_result_n732, (int32_t)hxc_l_tmp_native_call_result_n733);
          int32_t hxc_l_hovered = hxc_l_tmp_call_result_n734;
          int32_t hxc_l_tmp_load_result_n735 = hxc_l_hovered;
          bool hxc_l_tmp_short_circuit_result_n298 = hxc_l_tmp_load_result_n735 >= 0;
          if (hxc_l_tmp_load_result_n735 >= 0)
          {
            bool hxc_l_tmp_native_call_result_n736 = IsMouseButtonPressed((int32_t)0);
            hxc_l_tmp_short_circuit_result_n298 = hxc_l_tmp_native_call_result_n736;
          }
          bool hxc_l_pointerPressed = hxc_l_tmp_short_circuit_result_n298;
          enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n738 = hxc_l_screen;
          int32_t hxc_l_tmp_load_result_n739 = hxc_l_selectedMode;
          struct hxc_caxecraft_app_TitleMenuState hxc_l_tmp_call_result_n741 = hxc_caxecraft_app_TitleMenuFlow_titleMenuState(hxc_l_tmp_load_result_n738, hxc_l_tmp_load_result_n739, hxc_l_myWorldsHighlighted);
          struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n742 = hxc_l_campaign;
          hxc_l_gc_roots[338] = (const void *)hxc_l_tmp_load_result_n742;
          hxc_l_gc_roots[339] = (const void *)NULL;
          bool hxc_l_tmp_load_result_n743 = hxc_l_menuNextPressed;
          bool hxc_l_tmp_load_result_n744 = hxc_l_menuConfirmPressed;
          int32_t hxc_l_tmp_load_result_n745 = hxc_l_hovered;
          struct hxc_caxecraft_app_TitleMenuState hxc_l_tmp_call_result_n748 = hxc_caxecraft_app_TitleMenuFlow_advanceTitleMenuFrame((struct hxc_caxecraft_app_TitleMenuFrameInput){ .hxc_campaignAvailable = hxc_l_tmp_load_result_n742 != NULL, .hxc_confirmMode = hxc_l_tmp_load_result_n744, .hxc_cycleMode = hxc_l_tmp_load_result_n743, .hxc_pointerChoice = hxc_l_tmp_load_result_n745, .hxc_pointerPressed = hxc_l_pointerPressed, .hxc_state = hxc_l_tmp_call_result_n741 });
          struct hxc_caxecraft_app_TitleMenuState hxc_l_menuState = hxc_l_tmp_call_result_n748;
          enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n749 = hxc_l_screen;
          int32_t hxc_l_tmp_load_result_n750 = hxc_l_selectedMode;
          struct hxc_caxecraft_app_TitleMenuState hxc_l_tmp_call_result_n752 = hxc_caxecraft_app_TitleMenuFlow_titleMenuState(hxc_l_tmp_load_result_n749, hxc_l_tmp_load_result_n750, hxc_l_myWorldsHighlighted);
          bool hxc_l_tmp_call_result_n754 = hxc_caxecraft_app_TitleMenuFlow_titleMenuChanged(hxc_l_tmp_call_result_n752, hxc_l_menuState);
          if (hxc_l_tmp_call_result_n754)
          {
            struct hxc_caxecraft_audio_GameAudio *hxc_l_tmp_load_result_n755 = hxc_l_audio;
            hxc_l_gc_roots[340] = (const void *)hxc_l_tmp_load_result_n755;
            if (hxc_l_tmp_load_result_n755 == NULL)
            {
              abort();
            }
            hxc_caxecraft_audio_GameAudio_play(hxc_l_tmp_load_result_n755, (hxc_string){ (const uint8_t *)"menu", 4, true, NULL });
          }
          hxc_l_screen = hxc_l_menuState.hxc_screen;
          hxc_l_selectedMode = hxc_l_menuState.hxc_mode;
          hxc_l_myWorldsHighlighted = hxc_l_menuState.hxc_myWorldsHighlighted;
          enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n759 = hxc_l_screen;
          enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n760 = hxc_l_screenBeforeMenu;
          bool hxc_l_tmp_short_circuit_result_n300 = hxc_l_tmp_load_result_n759 != hxc_l_tmp_load_result_n760;
          if (!(hxc_l_tmp_load_result_n759 != hxc_l_tmp_load_result_n760))
          {
            int32_t hxc_l_tmp_load_result_n761 = hxc_l_selectedMode;
            hxc_l_tmp_short_circuit_result_n300 = hxc_l_tmp_load_result_n761 != hxc_l_modeBeforeMenu;
          }
          if (hxc_l_tmp_short_circuit_result_n300)
          {
            hxc_l_accumulator = 0.0;
            hxc_l_resetMotionThisFrame = true;
          }
          enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n764 = hxc_l_screenBeforeMenu;
          bool hxc_l_tmp_short_circuit_result_n301 = hxc_l_tmp_load_result_n764 == hxc_caxecraft_app_AppScreen_Title;
          if (hxc_l_tmp_load_result_n764 == hxc_caxecraft_app_AppScreen_Title)
          {
            bool hxc_l_tmp_call_result_n767 = hxc_caxecraft_app_AppScreen_isPlaying(hxc_l_screen);
            hxc_l_tmp_short_circuit_result_n301 = hxc_l_tmp_call_result_n767;
          }
          if (hxc_l_tmp_short_circuit_result_n301)
          {
            struct hxc_caxecraft_app_UnsavedBuilding *hxc_l_tmp_load_result_n769 = hxc_l_unsavedBuilding;
            if (hxc_l_tmp_load_result_n769 == NULL)
            {
              abort();
            }
            hxc_caxecraft_app_UnsavedBuilding_playBegan(hxc_l_tmp_load_result_n769);
            hxc_l_recapturedThisFrame = true;
            DisableCursor();
          }
          else
          {
            bool hxc_l_tmp_call_result_n771 = hxc_caxecraft_app_AppScreen_showsMyWorlds(hxc_l_screen);
            if (hxc_l_tmp_call_result_n771)
            {
              struct hxc_caxecraft_app_MyWorldsScreen *hxc_l_tmp_load_result_n772 = hxc_l_myWorlds;
              hxc_l_gc_roots[341] = (const void *)hxc_l_tmp_load_result_n772;
              if (hxc_l_tmp_load_result_n772 == NULL)
              {
                abort();
              }
              hxc_caxecraft_app_MyWorldsScreen_enter(hxc_l_tmp_load_result_n772, hxc_l_locale);
              EnableCursor();
            }
          }
        }
        hxc_l_gc_roots[334] = (const void *)hxc_l_requestedCampaignLevel;
        struct hxc_caxecraft_content_CampaignLevel *hxc_l_destination_ha5bf98da884a = hxc_l_requestedCampaignLevel;
        hxc_l_gc_roots[335] = (const void *)hxc_l_requestedCampaignPortal;
        hxc_l_gc_roots[336] = (const void *)NULL;
        if (hxc_l_requestedCampaignPortal != NULL)
        {
          hxc_l_gc_roots[342] = (const void *)hxc_l_requestedCampaignPortal;
          struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_class_field_load_result_n777 = (*hxc_l_requestedCampaignPortal).hxc_destinationValue;
          hxc_l_gc_roots[343] = (const void *)hxc_l_tmp_class_field_load_result_n777;
          hxc_l_destination_ha5bf98da884a = hxc_l_tmp_class_field_load_result_n777;
        }
        hxc_l_gc_roots[344] = (const void *)hxc_l_destination_ha5bf98da884a;
        hxc_l_gc_roots[345] = (const void *)NULL;
        if (hxc_l_destination_ha5bf98da884a != NULL)
        {
          int32_t hxc_l_tmp_record_field_load_result_n779 = hxc_l_character.hxc_id;
          int32_t hxc_l_tmp_record_field_load_result_n780 = hxc_l_character.hxc_vitals.hxc_health;
          struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n781 = hxc_l_contentRegistry;
          hxc_l_gc_roots[346] = (const void *)hxc_l_tmp_load_result_n781;
          if (hxc_l_tmp_load_result_n781 == NULL)
          {
            abort();
          }
          struct hxc_caxecraft_domain_AquaticProfile hxc_l_tmp_instance_call_result_n782 = hxc_caxecraft_content_RuntimeContentRegistry_defaultAquaticProfile(hxc_l_tmp_load_result_n781);
          struct hxc_caxecraft_content_LevelPlayerOptions hxc_l_playerOptions = (struct hxc_caxecraft_content_LevelPlayerOptions){ .hxc_aquaticProfile = hxc_l_tmp_instance_call_result_n782, .hxc_entityId = hxc_l_tmp_record_field_load_result_n779, .hxc_initialHealth = hxc_l_tmp_record_field_load_result_n780 };
          struct hxc_caxecraft_content_ContentGenerationSequence *hxc_l_tmp_load_result_n784 = hxc_l_generationSequence;
          hxc_l_gc_roots[347] = (const void *)hxc_l_tmp_load_result_n784;
          if (hxc_l_tmp_load_result_n784 == NULL)
          {
            abort();
          }
          int32_t hxc_l_tmp_instance_call_result_n785 = hxc_caxecraft_content_ContentGenerationSequence_allocate(hxc_l_tmp_load_result_n784);
          int32_t hxc_l_nextGeneration = hxc_l_tmp_instance_call_result_n785;
          hxc_l_gc_roots[348] = (const void *)NULL;
          struct hxc_caxecraft_app_StagedPlayableLevel *hxc_l_stagedDestination = NULL;
          hxc_l_loadProblem = (hxc_string){ (const uint8_t *)"the prepared level could not replace the active level", 53, true, NULL };
          if (hxc_string_retain(hxc_l_loadProblem) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_l_gc_roots[349] = (const void *)hxc_l_requestedCampaignPortal;
          hxc_l_gc_roots[350] = (const void *)NULL;
          if (hxc_l_requestedCampaignPortal != NULL)
          {
            hxc_l_gc_roots[352] = (const void *)hxc_l_requestedCampaignPortal;
            struct hxc_caxecraft_app_StagedPlayableLevel *hxc_l_tmp_class_field_load_result_n788 = (*hxc_l_requestedCampaignPortal).hxc_stagedValue;
            hxc_l_gc_roots[353] = (const void *)hxc_l_tmp_class_field_load_result_n788;
            hxc_l_stagedDestination = hxc_l_tmp_class_field_load_result_n788;
          }
          hxc_l_gc_roots[354] = (const void *)hxc_l_stagedDestination;
          hxc_l_gc_roots[355] = (const void *)NULL;
          if (hxc_l_stagedDestination == NULL)
          {
            struct hxc_caxecraft_content_ContentPackageStore *hxc_l_tmp_load_result_n790 = hxc_l_contentStore;
            hxc_l_gc_roots[356] = (const void *)hxc_l_tmp_load_result_n790;
            struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n791 = hxc_l_destination_ha5bf98da884a;
            hxc_l_gc_roots[357] = (const void *)hxc_l_tmp_load_result_n791;
            int32_t hxc_l_tmp_load_result_n792 = hxc_l_nextGeneration;
            struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n793 = hxc_l_contentRegistry;
            hxc_l_gc_roots[358] = (const void *)hxc_l_tmp_load_result_n793;
            if (hxc_l_tmp_load_result_n793 == NULL)
            {
              abort();
            }
            struct hxc_compiler_interface_dispatch_caxecraft_scenario_ScenarioContentRegistry_value hxc_l_tmp_interface_value_n794 = (struct hxc_compiler_interface_dispatch_caxecraft_scenario_ScenarioContentRegistry_value){ .object = hxc_l_tmp_load_result_n793, .table = &hxc_itable_compiler_interface_dispatch_caxecraft_content_RuntimeContentRegistry_itable_layout_caxecraf_hb3f384641e1a61bf };
            hxc_l_gc_roots[359] = (const void *)hxc_l_tmp_interface_value_n794.object;
            hxc_l_gc_roots[360] = (const void *)hxc_l_contentRegistry;
            struct hxc_compiler_interface_dispatch_caxecraft_content_LevelContentResolver_value hxc_l_tmp_interface_value_n796 = (struct hxc_compiler_interface_dispatch_caxecraft_content_LevelContentResolver_value){ .object = hxc_l_contentRegistry, .table = &hxc_itable_compiler_interface_dispatch_caxecraft_content_RuntimeContentRegistry_itable_layout_caxecraf_h82ca4f24ca7a7b5a };
            hxc_l_gc_roots[361] = (const void *)hxc_l_tmp_interface_value_n796.object;
            struct hxc_caxecraft_content_CampaignLevelLoadResult hxc_l_tmp_call_result_n798 = hxc_caxecraft_content_CampaignRuntime_loadCampaignLevel(hxc_l_tmp_load_result_n790, hxc_l_tmp_load_result_n791, hxc_l_tmp_load_result_n792, hxc_l_tmp_interface_value_n794, hxc_l_tmp_interface_value_n796, hxc_l_playerOptions);
            hxc_l_gc_roots[362] = hxc_l_tmp_call_result_n798.hxc_tag == hxc_caxecraft_content_CampaignLevelLoadResult_CampaignLevelReady ? (const void *)hxc_l_tmp_call_result_n798.hxc_payload.hxc_CampaignLevelReady.hxc_candidate : NULL;
            hxc_l_g_ha6ba807aaec9 = hxc_l_tmp_call_result_n798;
            hxc_l_gc_roots[363] = hxc_l_g_ha6ba807aaec9.hxc_tag == hxc_caxecraft_content_CampaignLevelLoadResult_CampaignLevelReady ? (const void *)hxc_l_g_ha6ba807aaec9.hxc_payload.hxc_CampaignLevelReady.hxc_candidate : NULL;
            switch (hxc_l_g_ha6ba807aaec9.hxc_tag) {
              case hxc_caxecraft_content_CampaignLevelLoadResult_CampaignLevelReady:
                {
                  hxc_l_gc_roots[367] = hxc_l_g_ha6ba807aaec9.hxc_tag == hxc_caxecraft_content_CampaignLevelLoadResult_CampaignLevelReady ? (const void *)hxc_l_g_ha6ba807aaec9.hxc_payload.hxc_CampaignLevelReady.hxc_candidate : NULL;
                  if (hxc_l_g_ha6ba807aaec9.hxc_tag != hxc_caxecraft_content_CampaignLevelLoadResult_CampaignLevelReady)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_RuntimeLevelCandidate *hxc_l_tmp_enum_payload_project_n801 = hxc_l_g_ha6ba807aaec9.hxc_payload.hxc_CampaignLevelReady.hxc_candidate;
                  hxc_l_gc_roots[368] = (const void *)hxc_l_tmp_enum_payload_project_n801;
                  struct hxc_caxecraft_content_RuntimeLevelCandidate *hxc_l_candidate_h55e33302a2d5 = hxc_l_tmp_enum_payload_project_n801;
                  hxc_l_gc_roots[369] = (const void *)hxc_l_candidate_h55e33302a2d5;
                  struct hxc_caxecraft_app_PlayableLevelStageResult hxc_l_tmp_call_result_n803 = hxc_caxecraft_app_ActivePlayableLevel_stage(hxc_l_candidate_h55e33302a2d5);
                  hxc_l_gc_roots[370] = hxc_l_tmp_call_result_n803.hxc_tag == hxc_caxecraft_app_PlayableLevelStageResult_PlayableLevelStaged ? (const void *)hxc_l_tmp_call_result_n803.hxc_payload.hxc_PlayableLevelStaged.hxc_stage : NULL;
                  struct hxc_caxecraft_app_PlayableLevelStageResult hxc_l_g_h3775a39b2379 = hxc_l_tmp_call_result_n803;
                  hxc_l_gc_roots[371] = hxc_l_g_h3775a39b2379.hxc_tag == hxc_caxecraft_app_PlayableLevelStageResult_PlayableLevelStaged ? (const void *)hxc_l_g_h3775a39b2379.hxc_payload.hxc_PlayableLevelStaged.hxc_stage : NULL;
                  switch (hxc_l_g_h3775a39b2379.hxc_tag) {
                    case hxc_caxecraft_app_PlayableLevelStageResult_PlayableLevelStaged:
                      {
                        hxc_l_gc_roots[373] = hxc_l_g_h3775a39b2379.hxc_tag == hxc_caxecraft_app_PlayableLevelStageResult_PlayableLevelStaged ? (const void *)hxc_l_g_h3775a39b2379.hxc_payload.hxc_PlayableLevelStaged.hxc_stage : NULL;
                        if (hxc_l_g_h3775a39b2379.hxc_tag != hxc_caxecraft_app_PlayableLevelStageResult_PlayableLevelStaged)
                        {
                          abort();
                        }
                        struct hxc_caxecraft_app_StagedPlayableLevel *hxc_l_tmp_enum_payload_project_n806 = hxc_l_g_h3775a39b2379.hxc_payload.hxc_PlayableLevelStaged.hxc_stage;
                        hxc_l_gc_roots[374] = (const void *)hxc_l_tmp_enum_payload_project_n806;
                        struct hxc_caxecraft_app_StagedPlayableLevel *hxc_l_staged = hxc_l_tmp_enum_payload_project_n806;
                        hxc_l_gc_roots[375] = (const void *)hxc_l_staged;
                        hxc_l_stagedDestination = hxc_l_staged;
                        break;
                      }
                    case hxc_caxecraft_app_PlayableLevelStageResult_PlayableLevelStageRejected:
                      {
                        struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n808 = hxc_l_destination_ha5bf98da884a;
                        hxc_l_gc_roots[376] = (const void *)hxc_l_tmp_load_result_n808;
                        if (hxc_l_tmp_load_result_n808 == NULL)
                        {
                          abort();
                        }
                        hxc_string hxc_l_tmp_class_field_load_result_n809 = (*hxc_l_tmp_load_result_n808).hxc_id;
                        hxc_string hxc_l_tmp_string_concat_result_n810 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                        if (hxc_string_concat_ref(hxc_l_tmp_class_field_load_result_n809, (hxc_string){ (const uint8_t *)" lacks required playable bindings", 33, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n810) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        if (hxc_string_release(&hxc_l_loadProblem) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        hxc_l_loadProblem = hxc_l_tmp_string_concat_result_n810;
                        break;
                      }
                    default:
                      {
                        abort();
                      }
                  }
                  break;
                }
              case hxc_caxecraft_content_CampaignLevelLoadResult_CampaignLevelRejected:
                {
                  hxc_l_gc_roots[372] = hxc_l_g_ha6ba807aaec9.hxc_tag == hxc_caxecraft_content_CampaignLevelLoadResult_CampaignLevelReady ? (const void *)hxc_l_g_ha6ba807aaec9.hxc_payload.hxc_CampaignLevelReady.hxc_candidate : NULL;
                  if (hxc_l_g_ha6ba807aaec9.hxc_tag != hxc_caxecraft_content_CampaignLevelLoadResult_CampaignLevelRejected)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_CampaignLevelLoadError hxc_l_tmp_enum_payload_project_n812 = hxc_l_g_ha6ba807aaec9.hxc_payload.hxc_CampaignLevelRejected.hxc_error;
                  hxc_l_error = hxc_l_tmp_enum_payload_project_n812;
                  if (hxc_enum_40863044_retain(&hxc_l_error) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_call_result_n814 = hxc_caxecraft_app_CaxecraftApp_campaignLevelLoadFailure(hxc_l_error);
                  if (hxc_string_release(&hxc_l_loadProblem) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_l_loadProblem = hxc_l_tmp_call_result_n814;
                  hxc_enum_40863044_destroy(&hxc_l_error);
                  break;
                }
              default:
                {
                  abort();
                }
            }
            hxc_enum_5543d34a_destroy(&hxc_l_g_ha6ba807aaec9);
          }
          hxc_l_gc_roots[364] = (const void *)hxc_l_stagedDestination;
          struct hxc_caxecraft_app_StagedPlayableLevel *hxc_l_readyDestination = hxc_l_stagedDestination;
          hxc_l_gc_roots[365] = (const void *)hxc_l_campaignLevel;
          struct hxc_caxecraft_content_CampaignLevel *hxc_l_startedFrom = hxc_l_campaignLevel;
          hxc_l_gc_roots[366] = (const void *)hxc_l_campaign;
          struct hxc_caxecraft_content_CampaignManifest *hxc_l_startedIn = hxc_l_campaign;
          bool hxc_l_tmp_load_result_n818 = hxc_l_requestedFromCampaignMenu;
          struct hxc_caxecraft_domain_LevelStart hxc_l_tmp_conditional_managed_result_n316 = { 0 };
          if (hxc_l_tmp_load_result_n818)
          {
            struct hxc_caxecraft_domain_LevelStart hxc_l_tmp_static_call_argument_0_n317 = hxc_l_presentStart;
            struct hxc_caxecraft_domain_LevelStart hxc_l_tmp_static_call_argument_1_n318 = hxc_l_adventureStart;
            struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n821 = hxc_l_startedFrom;
            hxc_l_gc_roots[377] = (const void *)hxc_l_tmp_load_result_n821;
            hxc_l_gc_roots[378] = (const void *)NULL;
            bool hxc_l_tmp_short_circuit_result_n319 = hxc_l_tmp_load_result_n821 != NULL;
            if (hxc_l_tmp_load_result_n821 != NULL)
            {
              hxc_l_gc_roots[381] = (const void *)hxc_l_startedFrom;
              hxc_string hxc_l_tmp_class_field_load_result_n823 = (*hxc_l_startedFrom).hxc_id;
              struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n824 = hxc_l_destination_ha5bf98da884a;
              hxc_l_gc_roots[382] = (const void *)hxc_l_tmp_load_result_n824;
              if (hxc_l_tmp_load_result_n824 == NULL)
              {
                abort();
              }
              hxc_string hxc_l_tmp_class_field_load_result_n825 = (*hxc_l_tmp_load_result_n824).hxc_id;
              bool hxc_l_tmp_string_equality_result_n320 = hxc_l_tmp_class_field_load_result_n823.data == NULL || hxc_l_tmp_class_field_load_result_n825.data == NULL ? hxc_l_tmp_class_field_load_result_n823.data == hxc_l_tmp_class_field_load_result_n825.data : hxc_l_tmp_class_field_load_result_n823.byte_length == hxc_l_tmp_class_field_load_result_n825.byte_length && (hxc_l_tmp_class_field_load_result_n823.byte_length == 0 || memcmp(hxc_l_tmp_class_field_load_result_n823.data, hxc_l_tmp_class_field_load_result_n825.data, hxc_l_tmp_class_field_load_result_n823.byte_length) == 0);
              hxc_l_tmp_short_circuit_result_n319 = hxc_l_tmp_string_equality_result_n320;
            }
            bool hxc_l_tmp_static_call_argument_2_n321 = hxc_l_tmp_short_circuit_result_n319;
            struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n829 = hxc_l_startedIn;
            hxc_l_gc_roots[383] = (const void *)hxc_l_tmp_load_result_n829;
            hxc_l_gc_roots[384] = (const void *)NULL;
            bool hxc_l_tmp_short_circuit_result_n322 = hxc_l_tmp_load_result_n829 != NULL;
            if (hxc_l_tmp_load_result_n829 != NULL)
            {
              hxc_l_gc_roots[385] = (const void *)hxc_l_startedIn;
              hxc_string hxc_l_tmp_class_field_load_result_n831 = (*hxc_l_startedIn).hxc_entryId;
              struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n832 = hxc_l_destination_ha5bf98da884a;
              hxc_l_gc_roots[386] = (const void *)hxc_l_tmp_load_result_n832;
              if (hxc_l_tmp_load_result_n832 == NULL)
              {
                abort();
              }
              hxc_string hxc_l_tmp_class_field_load_result_n833 = (*hxc_l_tmp_load_result_n832).hxc_id;
              bool hxc_l_tmp_string_equality_result_n323 = hxc_l_tmp_class_field_load_result_n831.data == NULL || hxc_l_tmp_class_field_load_result_n833.data == NULL ? hxc_l_tmp_class_field_load_result_n831.data == hxc_l_tmp_class_field_load_result_n833.data : hxc_l_tmp_class_field_load_result_n831.byte_length == hxc_l_tmp_class_field_load_result_n833.byte_length && (hxc_l_tmp_class_field_load_result_n831.byte_length == 0 || memcmp(hxc_l_tmp_class_field_load_result_n831.data, hxc_l_tmp_class_field_load_result_n833.data, hxc_l_tmp_class_field_load_result_n831.byte_length) == 0);
              hxc_l_tmp_short_circuit_result_n322 = hxc_l_tmp_string_equality_result_n323;
            }
            bool hxc_l_tmp_short_circuit_load_result_n836 = hxc_l_tmp_short_circuit_result_n322;
            struct hxc_caxecraft_domain_LevelStart hxc_l_tmp_static_call_argument_0_load_result_n837 = hxc_l_tmp_static_call_argument_0_n317;
            struct hxc_caxecraft_domain_LevelStart hxc_l_tmp_static_call_argument_1_load_result_n838 = hxc_l_tmp_static_call_argument_1_n318;
            struct hxc_caxecraft_domain_LevelStart hxc_l_tmp_call_result_n840 = hxc_caxecraft_domain_PlayerBelongings_menuStart(hxc_l_tmp_static_call_argument_0_load_result_n837, hxc_l_tmp_static_call_argument_1_load_result_n838, hxc_l_tmp_static_call_argument_2_n321, hxc_l_tmp_short_circuit_load_result_n836);
            hxc_l_tmp_conditional_managed_result_n316 = hxc_l_tmp_call_result_n840;
          }
          else
          {
            struct hxc_caxecraft_domain_GameView hxc_l_tmp_load_result_n841 = hxc_l_initialView;
            struct hxc_array_ref *hxc_l_tmp_load_result_n842 = hxc_l_itemDrops;
            struct hxc_caxecraft_domain_LevelStart hxc_l_tmp_call_result_n844 = hxc_caxecraft_domain_PlayerBelongings_levelStart(hxc_l_tmp_load_result_n841, hxc_l_tmp_load_result_n842, hxc_l_inventory);
            hxc_l_tmp_conditional_managed_result_n316 = hxc_l_tmp_call_result_n844;
          }
          struct hxc_caxecraft_domain_LevelStart hxc_l_tmp_conditional_managed_move_result_n845 = hxc_l_tmp_conditional_managed_result_n316;
          hxc_l_nextStart = hxc_l_tmp_conditional_managed_move_result_n845;
          bool hxc_l_destinationPublished = false;
          hxc_l_gc_roots[379] = (const void *)hxc_l_readyDestination;
          hxc_l_gc_roots[380] = (const void *)NULL;
          if (hxc_l_readyDestination != NULL)
          {
            struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_load_result_n847 = hxc_l_activeLevel;
            hxc_l_gc_roots[387] = (const void *)hxc_l_tmp_load_result_n847;
            if (hxc_l_tmp_load_result_n847 == NULL)
            {
              abort();
            }
            hxc_l_gc_roots[388] = (const void *)hxc_l_readyDestination;
            struct hxc_caxecraft_app_PlayableLevelPublicationResult hxc_l_tmp_instance_call_result_n849 = hxc_caxecraft_app_ActivePlayableLevel_publishStaged(hxc_l_tmp_load_result_n847, hxc_l_readyDestination);
            struct hxc_caxecraft_app_PlayableLevelPublicationResult hxc_l_g_hfd99ff1a7910 = hxc_l_tmp_instance_call_result_n849;
            switch (hxc_l_g_hfd99ff1a7910.hxc_tag) {
              case hxc_caxecraft_app_PlayableLevelPublicationResult_PlayableLevelPublished:
                {
                  if (hxc_l_g_hfd99ff1a7910.hxc_tag != hxc_caxecraft_app_PlayableLevelPublicationResult_PlayableLevelPublished)
                  {
                    abort();
                  }
                  int32_t hxc_l_tmp_enum_payload_project_n852 = hxc_l_g_hfd99ff1a7910.hxc_payload.hxc_PlayableLevelPublished.hxc_active;
                  int32_t hxc_l_selected = hxc_l_tmp_enum_payload_project_n852;
                  hxc_l_destinationPublished = true;
                  struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n853 = hxc_l_levelProblems;
                  if (hxc_l_tmp_load_result_n853 == NULL)
                  {
                    abort();
                  }
                  hxc_caxecraft_app_LevelProblemBoard_clear(hxc_l_tmp_load_result_n853);
                  if (hxc_l_requestedFromCampaignMenu)
                  {
                    struct hxc_caxecraft_app_ShortSigns *hxc_l_tmp_load_result_n855 = hxc_l_shortSigns;
                    if (hxc_l_tmp_load_result_n855 == NULL)
                    {
                      abort();
                    }
                    hxc_caxecraft_app_ShortSigns_clear(hxc_l_tmp_load_result_n855);
                  }
                  hxc_l_gc_roots[391] = (const void *)hxc_l_destination_ha5bf98da884a;
                  hxc_l_campaignLevel = hxc_l_destination_ha5bf98da884a;
                  struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n857 = hxc_l_destination_ha5bf98da884a;
                  hxc_l_gc_roots[392] = (const void *)hxc_l_tmp_load_result_n857;
                  if (hxc_l_tmp_load_result_n857 == NULL)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_class_field_load_result_n858 = (*hxc_l_tmp_load_result_n857).hxc_id;
                  hxc_string hxc_l_tmp_string_assignment_replacement_owner_n327 = hxc_l_tmp_class_field_load_result_n858;
                  if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n327) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n859 = hxc_l_tmp_string_assignment_replacement_owner_n327;
                  if (hxc_string_release(&hxc_l_levelLabel) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_l_levelLabel = hxc_l_tmp_string_assignment_replacement_owned_load_result_n859;
                  hxc_l_gc_roots[393] = (const void *)hxc_l_campaign;
                  struct hxc_caxecraft_content_CampaignManifest *hxc_l_selectedCampaign_h90441bf67f75 = hxc_l_campaign;
                  hxc_l_gc_roots[394] = (const void *)hxc_l_selectedCampaign_h90441bf67f75;
                  hxc_l_gc_roots[395] = (const void *)NULL;
                  if (hxc_l_selectedCampaign_h90441bf67f75 != NULL)
                  {
                    int32_t hxc_l_g_h257eff8dcb77 = 0;
                    struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n862 = hxc_l_selectedCampaign_h90441bf67f75;
                    hxc_l_gc_roots[396] = (const void *)hxc_l_tmp_load_result_n862;
                    if (hxc_l_tmp_load_result_n862 == NULL)
                    {
                      abort();
                    }
                    struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n863 = (*hxc_l_tmp_load_result_n862).hxc_admittedLevels;
                    hxc_l_gc_roots[397] = (const void *)hxc_l_tmp_class_field_load_result_n863;
                    int32_t hxc_l_tmp_array_length_result_n864;
                    if (hxc_array_ref_length(hxc_l_tmp_class_field_load_result_n863, &hxc_l_tmp_array_length_result_n864) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    int32_t hxc_l_g1_h39f22523f041 = hxc_l_tmp_array_length_result_n864;
                    while (1)
                    {
                      int32_t hxc_l_tmp_load_result_n865 = hxc_l_g_h257eff8dcb77;
                      if (!(hxc_l_tmp_load_result_n865 < hxc_l_g1_h39f22523f041))
                      {
                        break;
                      }
                      int32_t hxc_l_tmp_increment_load_result_n867 = hxc_l_g_h257eff8dcb77;
                      hxc_l_g_h257eff8dcb77 = hxc_i32_add_wrapping(hxc_l_tmp_increment_load_result_n867, 1);
                      int32_t hxc_l_index_h7950064fe7e8 = hxc_l_tmp_increment_load_result_n867;
                      struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n868 = hxc_l_selectedCampaign_h90441bf67f75;
                      hxc_l_gc_roots[405] = (const void *)hxc_l_tmp_load_result_n868;
                      if (hxc_l_tmp_load_result_n868 == NULL)
                      {
                        abort();
                      }
                      struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n869 = (*hxc_l_tmp_load_result_n868).hxc_admittedLevels;
                      hxc_l_gc_roots[406] = (const void *)hxc_l_tmp_class_field_load_result_n869;
                      struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_array_get_result_n871;
                      if (hxc_array_ref_get_copy(hxc_l_tmp_class_field_load_result_n869, (size_t)hxc_l_index_h7950064fe7e8, &hxc_l_tmp_array_get_result_n871) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_l_gc_roots[407] = (const void *)hxc_l_tmp_array_get_result_n871;
                      if (hxc_l_tmp_array_get_result_n871 == NULL)
                      {
                        abort();
                      }
                      hxc_string hxc_l_tmp_class_field_load_result_n872 = (*hxc_l_tmp_array_get_result_n871).hxc_id;
                      struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n873 = hxc_l_destination_ha5bf98da884a;
                      hxc_l_gc_roots[408] = (const void *)hxc_l_tmp_load_result_n873;
                      if (hxc_l_tmp_load_result_n873 == NULL)
                      {
                        abort();
                      }
                      hxc_string hxc_l_tmp_class_field_load_result_n874 = (*hxc_l_tmp_load_result_n873).hxc_id;
                      bool hxc_l_tmp_string_equality_result_n332 = hxc_l_tmp_class_field_load_result_n872.data == NULL || hxc_l_tmp_class_field_load_result_n874.data == NULL ? hxc_l_tmp_class_field_load_result_n872.data == hxc_l_tmp_class_field_load_result_n874.data : hxc_l_tmp_class_field_load_result_n872.byte_length == hxc_l_tmp_class_field_load_result_n874.byte_length && (hxc_l_tmp_class_field_load_result_n872.byte_length == 0 || memcmp(hxc_l_tmp_class_field_load_result_n872.data, hxc_l_tmp_class_field_load_result_n874.data, hxc_l_tmp_class_field_load_result_n872.byte_length) == 0);
                      if (hxc_l_tmp_string_equality_result_n332)
                      {
                        hxc_l_selectedCampaignLevelIndex = hxc_l_index_h7950064fe7e8;
                      }
                    }
                  }
                  struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_load_result_n878 = hxc_l_activeLevel;
                  hxc_l_gc_roots[398] = (const void *)hxc_l_tmp_load_result_n878;
                  if (hxc_l_tmp_load_result_n878 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_class_field_load_result_n879 = (*hxc_l_tmp_load_result_n878).hxc_activeView;
                  hxc_l_gc_roots[399] = (const void *)hxc_l_tmp_class_field_load_result_n879;
                  hxc_l_levelView = hxc_l_tmp_class_field_load_result_n879;
                  hxc_l_gc_roots[400] = (const void *)hxc_l_activeLevel;
                  struct hxc_caxecraft_content_ActiveContent *hxc_l_tmp_class_field_load_result_n881 = (*hxc_l_activeLevel).hxc_content;
                  hxc_l_gc_roots[401] = (const void *)hxc_l_tmp_class_field_load_result_n881;
                  if (hxc_l_tmp_class_field_load_result_n881 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_LoadedContentGeneration *hxc_l_tmp_class_field_load_result_n882 = (*hxc_l_tmp_class_field_load_result_n881).hxc_active;
                  hxc_l_gc_roots[402] = (const void *)hxc_l_tmp_class_field_load_result_n882;
                  if (hxc_l_tmp_class_field_load_result_n882 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_class_field_load_result_n883 = (*hxc_l_tmp_class_field_load_result_n882).hxc_ownedSession;
                  hxc_l_gc_roots[403] = (const void *)hxc_l_tmp_class_field_load_result_n883;
                  hxc_l_session = hxc_l_tmp_class_field_load_result_n883;
                  struct hxc_caxecraft_domain_LevelStart hxc_l_tmp_record_assignment_replacement_owner_n333 = hxc_l_nextStart;
                  if (hxc_record_c4001759_retain(&hxc_l_tmp_record_assignment_replacement_owner_n333) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_domain_LevelStart hxc_l_tmp_record_assignment_replacement_owned_load_result_n885 = hxc_l_tmp_record_assignment_replacement_owner_n333;
                  hxc_record_c4001759_destroy(&hxc_l_presentStart);
                  hxc_l_presentStart = hxc_l_tmp_record_assignment_replacement_owned_load_result_n885;
                  struct hxc_caxecraft_app_UnsavedBuilding *hxc_l_tmp_load_result_n886 = hxc_l_unsavedBuilding;
                  if (hxc_l_tmp_load_result_n886 == NULL)
                  {
                    abort();
                  }
                  hxc_caxecraft_app_UnsavedBuilding_playBegan(hxc_l_tmp_load_result_n886);
                  struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owner_n334 = hxc_l_nextStart.hxc_hotbar;
                  if (hxc_record_87f21908_retain(&hxc_l_tmp_record_assignment_replacement_owner_n334) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owned_load_result_n888 = hxc_l_tmp_record_assignment_replacement_owner_n334;
                  hxc_record_87f21908_destroy(&hxc_l_inventory);
                  hxc_l_inventory = hxc_l_tmp_record_assignment_replacement_owned_load_result_n888;
                  struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n889 = hxc_l_session;
                  hxc_l_gc_roots[404] = (const void *)hxc_l_tmp_load_result_n889;
                  struct hxc_caxecraft_domain_PlayerArrival hxc_l_tmp_call_result_n891 = hxc_caxecraft_domain_PlayerBelongings_unpackBelongings(hxc_l_tmp_load_result_n889, hxc_l_nextStart.hxc_belongings);
                  hxc_l_arrival = hxc_l_tmp_call_result_n891;
                  if (!hxc_l_arrival.hxc_resolved)
                  {
                    hxc_l_quit = true;
                  }
                  struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n893 = hxc_l_session;
                  hxc_l_gc_roots[409] = (const void *)hxc_l_tmp_load_result_n893;
                  if (hxc_l_tmp_load_result_n893 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_domain_GameView hxc_l_tmp_instance_call_result_n894 = hxc_caxecraft_domain_GameSession_view(hxc_l_tmp_load_result_n893);
                  hxc_record_afcab840_destroy(&hxc_l_initialView);
                  hxc_l_initialView = hxc_l_tmp_instance_call_result_n894;
                  if (!hxc_l_initialView.hxc_valid)
                  {
                    hxc_l_quit = true;
                  }
                  else
                  {
                    hxc_l_character = hxc_l_initialView.hxc_localPlayer;
                    hxc_l_conversation = (struct hxc_optional_caxecraft_app_ConversationState){ .hxc_has_value = false };
                    hxc_string hxc_l_tmp_string_assignment_replacement_owner_n336 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                    if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n336) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n897 = hxc_l_tmp_string_assignment_replacement_owner_n336;
                    if (hxc_string_release(&hxc_l_activeDialogue) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_l_activeDialogue = hxc_l_tmp_string_assignment_replacement_owned_load_result_n897;
                    struct hxc_array_ref *hxc_l_tmp_array_create_result_n898 = NULL;
                    if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(hxc_string), _Alignof(hxc_string), NULL, hxc_array_4c9e169c_element_copy, hxc_array_4c9e169c_element_assign, hxc_array_4c9e169c_element_destroy }, &hxc_l_tmp_array_create_result_n898) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    if (hxc_array_ref_release(hxc_l_waitingTalks) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_l_waitingTalks = hxc_l_tmp_array_create_result_n898;
                    hxc_string hxc_l_tmp_string_assignment_replacement_owner_n337 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                    if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n337) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n899 = hxc_l_tmp_string_assignment_replacement_owner_n337;
                    if (hxc_string_release(&hxc_l_latestJournalId) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_l_latestJournalId = hxc_l_tmp_string_assignment_replacement_owned_load_result_n899;
                    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n900 = hxc_l_levelView;
                    hxc_l_gc_roots[410] = (const void *)hxc_l_tmp_load_result_n900;
                    if (hxc_l_tmp_load_result_n900 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n901 = (*hxc_l_tmp_load_result_n900).hxc_levelPresentation;
                    hxc_l_gc_roots[411] = (const void *)hxc_l_tmp_class_field_load_result_n901;
                    if (hxc_l_tmp_class_field_load_result_n901 == NULL)
                    {
                      abort();
                    }
                    hxc_string hxc_l_tmp_class_field_load_result_n902 = (*hxc_l_tmp_class_field_load_result_n901).hxc_startingObjective;
                    hxc_string hxc_l_tmp_string_assignment_replacement_owner_n338 = hxc_l_tmp_class_field_load_result_n902;
                    if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n338) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n903 = hxc_l_tmp_string_assignment_replacement_owner_n338;
                    if (hxc_string_release(&hxc_l_currentObjectiveId) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_l_currentObjectiveId = hxc_l_tmp_string_assignment_replacement_owned_load_result_n903;
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n904 = hxc_l_session;
                    hxc_l_gc_roots[412] = (const void *)hxc_l_tmp_load_result_n904;
                    hxc_l_gc_roots[413] = (const void *)hxc_l_levelView;
                    struct hxc_caxecraft_app_AvailableInteractionTarget hxc_l_tmp_call_result_n906 = hxc_caxecraft_app_AvailableInteraction_nearestAvailableInteraction(hxc_l_tmp_load_result_n904, hxc_l_levelView);
                    hxc_l_tmp_static_call_argument_0_owner_n339 = hxc_l_tmp_call_result_n906;
                    enum hxc_caxecraft_app_InteractionPrompt hxc_l_tmp_call_result_n908 = hxc_caxecraft_app_AvailableInteraction_promptForAvailableInteraction(hxc_l_tmp_static_call_argument_0_owner_n339);
                    hxc_l_availableInteractionPrompt = hxc_l_tmp_call_result_n908;
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n909 = hxc_l_session;
                    hxc_l_gc_roots[414] = (const void *)hxc_l_tmp_load_result_n909;
                    if (hxc_l_tmp_load_result_n909 == NULL)
                    {
                      abort();
                    }
                    struct hxc_array_ref *hxc_l_tmp_instance_call_result_n910 = hxc_caxecraft_domain_GameSession_actorControllerStateSnapshots(hxc_l_tmp_load_result_n909);
                    hxc_l_phases = hxc_l_tmp_instance_call_result_n910;
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n911 = hxc_l_session;
                    hxc_l_gc_roots[415] = (const void *)hxc_l_tmp_load_result_n911;
                    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n912 = hxc_l_levelView;
                    hxc_l_gc_roots[416] = (const void *)hxc_l_tmp_load_result_n912;
                    struct hxc_array_ref *hxc_l_tmp_call_result_n914 = hxc_caxecraft_app_EnemyRoster_observeEnemies(hxc_l_tmp_load_result_n911, hxc_l_tmp_load_result_n912, hxc_l_phases);
                    hxc_l_publishedEnemies = hxc_l_tmp_call_result_n914;
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n915 = hxc_l_session;
                    hxc_l_gc_roots[417] = (const void *)hxc_l_tmp_load_result_n915;
                    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n916 = hxc_l_levelView;
                    hxc_l_gc_roots[418] = (const void *)hxc_l_tmp_load_result_n916;
                    bool hxc_l_tmp_call_result_n918 = hxc_caxecraft_app_CaxecraftApp_dialogueActorsAreValid(hxc_l_tmp_load_result_n915, hxc_l_tmp_load_result_n916, hxc_l_phases);
                    bool hxc_l_tmp_short_circuit_result_n342 = !hxc_l_tmp_call_result_n918;
                    if (!!hxc_l_tmp_call_result_n918)
                    {
                      bool hxc_l_tmp_array_reference_equality_result_n343 = hxc_l_publishedEnemies == NULL;
                      hxc_l_tmp_short_circuit_result_n342 = hxc_l_tmp_array_reference_equality_result_n343;
                    }
                    if (hxc_l_tmp_short_circuit_result_n342)
                    {
                      hxc_l_quit = true;
                    }
                    bool hxc_l_tmp_array_reference_equality_result_n344 = hxc_l_publishedEnemies == NULL;
                    bool hxc_l_tmp_array_reference_equality_result_result_n923 = hxc_l_tmp_array_reference_equality_result_n344;
                    struct hxc_array_ref *hxc_l_tmp_conditional_managed_result_n345 = { 0 };
                    if (hxc_l_tmp_array_reference_equality_result_result_n923)
                    {
                      struct hxc_array_ref *hxc_l_tmp_array_create_result_n924 = NULL;
                      if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(struct hxc_caxecraft_app_EnemyObservation), _Alignof(struct hxc_caxecraft_app_EnemyObservation), NULL, hxc_array_f2c6be20_element_copy, hxc_array_f2c6be20_element_assign, hxc_array_f2c6be20_element_destroy }, &hxc_l_tmp_array_create_result_n924) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_l_tmp_conditional_managed_result_n345 = hxc_l_tmp_array_create_result_n924;
                    }
                    else
                    {
                      hxc_l_tmp_conditional_managed_result_n345 = hxc_l_publishedEnemies;
                      if (hxc_array_ref_retain(hxc_l_tmp_conditional_managed_result_n345) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                    }
                    struct hxc_array_ref *hxc_l_tmp_conditional_managed_move_result_n926 = hxc_l_tmp_conditional_managed_result_n345;
                    if (hxc_array_ref_release(hxc_l_enemies) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_l_enemies = hxc_l_tmp_conditional_managed_move_result_n926;
                    hxc_l_swordCombat = (struct hxc_caxecraft_gameplay_SwordCombatState){ .hxc_cooldownTicks = 0 };
                    struct hxc_array_ref *hxc_l_tmp_array_local_assignment_replacement_owner_n346 = hxc_l_arrival.hxc_itemDrops;
                    if (hxc_array_ref_retain(hxc_l_tmp_array_local_assignment_replacement_owner_n346) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    struct hxc_array_ref *hxc_l_tmp_array_local_assignment_replacement_owned_load_result_n929 = hxc_l_tmp_array_local_assignment_replacement_owner_n346;
                    if (hxc_array_ref_release(hxc_l_itemDrops) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_l_itemDrops = hxc_l_tmp_array_local_assignment_replacement_owned_load_result_n929;
                    hxc_l_cameraWaterBlend = 0.0;
                    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n930 = hxc_l_levelView;
                    hxc_l_gc_roots[419] = (const void *)hxc_l_tmp_load_result_n930;
                    if (hxc_l_tmp_load_result_n930 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_scenario_ScenarioTransform hxc_l_tmp_class_field_load_result_n931 = (*hxc_l_tmp_load_result_n930).hxc_playerSpawn;
                    struct hxc_caxecraft_domain_CompanionPoint hxc_l_tmp_call_result_n932 = hxc_caxecraft_app_SpawnCameraHeading_headingForSpawn(hxc_l_tmp_class_field_load_result_n931);
                    struct hxc_caxecraft_domain_CompanionPoint hxc_l_publishedHeading = hxc_l_tmp_call_result_n932;
                    hxc_l_lookX = hxc_l_publishedHeading.hxc_x;
                    hxc_l_lookY = hxc_l_publishedHeading.hxc_y;
                    hxc_l_lookZ = hxc_l_publishedHeading.hxc_z;
                    hxc_l_accumulator = 0.0;
                    struct hxc_caxecraft_app_MotionHistory hxc_l_tmp_call_result_n937 = hxc_caxecraft_app_MotionInterpolation_start(hxc_l_character.hxc_body);
                    hxc_l_motionHistory = hxc_l_tmp_call_result_n937;
                    hxc_l_jumpQueued = false;
                    hxc_l_swordQueued = false;
                    hxc_l_placementBlockedFrames = 0;
                    hxc_l_strikeHitFrames = 0;
                    hxc_l_enemyDefeatedFrames = 0;
                    hxc_l_pickupFrames = 0;
                    hxc_l_inventoryFullFrames = 0;
                    hxc_l_inventoryFullReason = 0;
                    hxc_l_recoveryFeedbackFrames = 0;
                    hxc_l_aquaticEquipmentFrames = 0;
                    if (hxc_l_self == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_app_TerrainRenderer *hxc_l_tmp_owned_class_field_address_n938 = &(*hxc_l_self).hxc_terrainRenderer;
                    struct hxc_caxecraft_app_TerrainChunkCache *hxc_l_tmp_owned_class_field_address_n939 = &(*hxc_l_tmp_owned_class_field_address_n938).hxc_cache;
                    hxc_caxecraft_app_TerrainChunkCache_invalidateAll(hxc_l_tmp_owned_class_field_address_n939);
                    hxc_l_gc_roots[420] = (const void *)NULL;
                    hxc_l_preparedPortal = NULL;
                    if (hxc_l_self == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_app_TerrainRenderer *hxc_l_tmp_owned_class_field_address_n940 = &(*hxc_l_self).hxc_portalTerrainRenderer;
                    struct hxc_caxecraft_app_TerrainChunkCache *hxc_l_tmp_owned_class_field_address_n941 = &(*hxc_l_tmp_owned_class_field_address_n940).hxc_cache;
                    hxc_caxecraft_app_TerrainChunkCache_invalidateAll(hxc_l_tmp_owned_class_field_address_n941);
                    hxc_l_gc_roots[421] = (const void *)hxc_l_campaign;
                    struct hxc_caxecraft_content_CampaignManifest *hxc_l_nextCampaign = hxc_l_campaign;
                    hxc_l_gc_roots[422] = (const void *)hxc_l_campaignLevel;
                    struct hxc_caxecraft_content_CampaignLevel *hxc_l_nextCampaignLevel = hxc_l_campaignLevel;
                    struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n944 = hxc_l_nextCampaign;
                    hxc_l_gc_roots[423] = (const void *)hxc_l_tmp_load_result_n944;
                    hxc_l_gc_roots[424] = (const void *)NULL;
                    bool hxc_l_tmp_short_circuit_result_n350 = hxc_l_tmp_load_result_n944 != NULL;
                    if (hxc_l_tmp_load_result_n944 != NULL)
                    {
                      hxc_l_gc_roots[425] = (const void *)hxc_l_nextCampaignLevel;
                      hxc_l_gc_roots[426] = (const void *)NULL;
                      hxc_l_tmp_short_circuit_result_n350 = hxc_l_nextCampaignLevel != NULL;
                    }
                    if (hxc_l_tmp_short_circuit_result_n350)
                    {
                      int32_t hxc_l_tmp_record_field_load_result_n947 = hxc_l_character.hxc_id;
                      int32_t hxc_l_tmp_record_field_load_result_n948 = hxc_l_character.hxc_vitals.hxc_health;
                      struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n949 = hxc_l_contentRegistry;
                      hxc_l_gc_roots[427] = (const void *)hxc_l_tmp_load_result_n949;
                      if (hxc_l_tmp_load_result_n949 == NULL)
                      {
                        abort();
                      }
                      struct hxc_caxecraft_domain_AquaticProfile hxc_l_tmp_instance_call_result_n950 = hxc_caxecraft_content_RuntimeContentRegistry_defaultAquaticProfile(hxc_l_tmp_load_result_n949);
                      struct hxc_caxecraft_content_LevelPlayerOptions hxc_l_nextPortalPlayer = (struct hxc_caxecraft_content_LevelPlayerOptions){ .hxc_aquaticProfile = hxc_l_tmp_instance_call_result_n950, .hxc_entityId = hxc_l_tmp_record_field_load_result_n947, .hxc_initialHealth = hxc_l_tmp_record_field_load_result_n948 };
                      struct hxc_caxecraft_content_ContentPackageStore *hxc_l_tmp_load_result_n952 = hxc_l_contentStore;
                      hxc_l_gc_roots[428] = (const void *)hxc_l_tmp_load_result_n952;
                      struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n953 = hxc_l_nextCampaign;
                      hxc_l_gc_roots[429] = (const void *)hxc_l_tmp_load_result_n953;
                      struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n954 = hxc_l_nextCampaignLevel;
                      hxc_l_gc_roots[430] = (const void *)hxc_l_tmp_load_result_n954;
                      struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n955 = hxc_l_levelView;
                      hxc_l_gc_roots[431] = (const void *)hxc_l_tmp_load_result_n955;
                      struct hxc_caxecraft_content_ContentGenerationSequence *hxc_l_tmp_load_result_n956 = hxc_l_generationSequence;
                      hxc_l_gc_roots[432] = (const void *)hxc_l_tmp_load_result_n956;
                      if (hxc_l_tmp_load_result_n956 == NULL)
                      {
                        abort();
                      }
                      int32_t hxc_l_tmp_instance_call_result_n957 = hxc_caxecraft_content_ContentGenerationSequence_allocate(hxc_l_tmp_load_result_n956);
                      struct hxc_caxecraft_content_LevelPlayerOptions hxc_l_tmp_load_result_n958 = hxc_l_nextPortalPlayer;
                      hxc_l_gc_roots[433] = (const void *)(struct hxc_caxecraft_app_CampaignPortalPreloadRequest){ .hxc_campaign = hxc_l_tmp_load_result_n953, .hxc_nextGeneration = hxc_l_tmp_instance_call_result_n957, .hxc_playerOptions = hxc_l_tmp_load_result_n958, .hxc_sourceLevel = hxc_l_tmp_load_result_n954, .hxc_sourceView = hxc_l_tmp_load_result_n955, .hxc_store = hxc_l_tmp_load_result_n952 }.hxc_campaign;
                      hxc_l_gc_roots[434] = (const void *)(struct hxc_caxecraft_app_CampaignPortalPreloadRequest){ .hxc_campaign = hxc_l_tmp_load_result_n953, .hxc_nextGeneration = hxc_l_tmp_instance_call_result_n957, .hxc_playerOptions = hxc_l_tmp_load_result_n958, .hxc_sourceLevel = hxc_l_tmp_load_result_n954, .hxc_sourceView = hxc_l_tmp_load_result_n955, .hxc_store = hxc_l_tmp_load_result_n952 }.hxc_sourceLevel;
                      hxc_l_gc_roots[435] = (const void *)(struct hxc_caxecraft_app_CampaignPortalPreloadRequest){ .hxc_campaign = hxc_l_tmp_load_result_n953, .hxc_nextGeneration = hxc_l_tmp_instance_call_result_n957, .hxc_playerOptions = hxc_l_tmp_load_result_n958, .hxc_sourceLevel = hxc_l_tmp_load_result_n954, .hxc_sourceView = hxc_l_tmp_load_result_n955, .hxc_store = hxc_l_tmp_load_result_n952 }.hxc_sourceView;
                      hxc_l_gc_roots[436] = (const void *)(struct hxc_caxecraft_app_CampaignPortalPreloadRequest){ .hxc_campaign = hxc_l_tmp_load_result_n953, .hxc_nextGeneration = hxc_l_tmp_instance_call_result_n957, .hxc_playerOptions = hxc_l_tmp_load_result_n958, .hxc_sourceLevel = hxc_l_tmp_load_result_n954, .hxc_sourceView = hxc_l_tmp_load_result_n955, .hxc_store = hxc_l_tmp_load_result_n952 }.hxc_store;
                      hxc_l_gc_roots[437] = (const void *)hxc_l_contentRegistry;
                      struct hxc_compiler_interface_dispatch_caxecraft_scenario_ScenarioContentRegistry_value hxc_l_tmp_interface_value_n961 = (struct hxc_compiler_interface_dispatch_caxecraft_scenario_ScenarioContentRegistry_value){ .object = hxc_l_contentRegistry, .table = &hxc_itable_compiler_interface_dispatch_caxecraft_content_RuntimeContentRegistry_itable_layout_caxecraf_hb3f384641e1a61bf };
                      hxc_l_gc_roots[438] = (const void *)hxc_l_tmp_interface_value_n961.object;
                      hxc_l_gc_roots[439] = (const void *)hxc_l_contentRegistry;
                      struct hxc_compiler_interface_dispatch_caxecraft_content_LevelContentResolver_value hxc_l_tmp_interface_value_n963 = (struct hxc_compiler_interface_dispatch_caxecraft_content_LevelContentResolver_value){ .object = hxc_l_contentRegistry, .table = &hxc_itable_compiler_interface_dispatch_caxecraft_content_RuntimeContentRegistry_itable_layout_caxecraf_h82ca4f24ca7a7b5a };
                      hxc_l_gc_roots[440] = (const void *)hxc_l_tmp_interface_value_n963.object;
                      struct hxc_caxecraft_app_CampaignPortalPreloadResult hxc_l_tmp_call_result_n964 = hxc_caxecraft_app_CampaignPortal_preloadCampaignPortal((struct hxc_caxecraft_app_CampaignPortalPreloadRequest){ .hxc_campaign = hxc_l_tmp_load_result_n953, .hxc_nextGeneration = hxc_l_tmp_instance_call_result_n957, .hxc_playerOptions = hxc_l_tmp_load_result_n958, .hxc_sourceLevel = hxc_l_tmp_load_result_n954, .hxc_sourceView = hxc_l_tmp_load_result_n955, .hxc_store = hxc_l_tmp_load_result_n952 }, hxc_l_tmp_interface_value_n961, hxc_l_tmp_interface_value_n963);
                      hxc_l_gc_roots[441] = hxc_l_tmp_call_result_n964.hxc_tag == hxc_caxecraft_app_CampaignPortalPreloadResult_CampaignPortalReady ? (const void *)hxc_l_tmp_call_result_n964.hxc_payload.hxc_CampaignPortalReady.hxc_portal : NULL;
                      hxc_l_g_h5130aedeeb7d = hxc_l_tmp_call_result_n964;
                      hxc_l_gc_roots[442] = hxc_l_g_h5130aedeeb7d.hxc_tag == hxc_caxecraft_app_CampaignPortalPreloadResult_CampaignPortalReady ? (const void *)hxc_l_g_h5130aedeeb7d.hxc_payload.hxc_CampaignPortalReady.hxc_portal : NULL;
                      switch (hxc_l_g_h5130aedeeb7d.hxc_tag) {
                        case hxc_caxecraft_app_CampaignPortalPreloadResult_CampaignPortalNotDeclared:
                          {
                            break;
                          }
                        case hxc_caxecraft_app_CampaignPortalPreloadResult_CampaignPortalReady:
                          {
                            hxc_l_gc_roots[443] = hxc_l_g_h5130aedeeb7d.hxc_tag == hxc_caxecraft_app_CampaignPortalPreloadResult_CampaignPortalReady ? (const void *)hxc_l_g_h5130aedeeb7d.hxc_payload.hxc_CampaignPortalReady.hxc_portal : NULL;
                            if (hxc_l_g_h5130aedeeb7d.hxc_tag != hxc_caxecraft_app_CampaignPortalPreloadResult_CampaignPortalReady)
                            {
                              abort();
                            }
                            struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_tmp_enum_payload_project_n967 = hxc_l_g_h5130aedeeb7d.hxc_payload.hxc_CampaignPortalReady.hxc_portal;
                            hxc_l_gc_roots[444] = (const void *)hxc_l_tmp_enum_payload_project_n967;
                            struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_portal_hc79a33779f3d = hxc_l_tmp_enum_payload_project_n967;
                            hxc_l_gc_roots[445] = (const void *)hxc_l_portal_hc79a33779f3d;
                            hxc_l_preparedPortal = hxc_l_portal_hc79a33779f3d;
                            struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_tmp_load_result_n969 = hxc_l_portal_hc79a33779f3d;
                            hxc_l_gc_roots[446] = (const void *)hxc_l_tmp_load_result_n969;
                            if (hxc_l_tmp_load_result_n969 == NULL)
                            {
                              abort();
                            }
                            struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_class_field_load_result_n970 = (*hxc_l_tmp_load_result_n969).hxc_destinationValue;
                            hxc_l_gc_roots[447] = (const void *)hxc_l_tmp_class_field_load_result_n970;
                            if (hxc_l_tmp_class_field_load_result_n970 == NULL)
                            {
                              abort();
                            }
                            hxc_string hxc_l_tmp_class_field_load_result_n971 = (*hxc_l_tmp_class_field_load_result_n970).hxc_id;
                            hxc_string hxc_l_tmp_string_concat_result_n972 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                            if (hxc_string_concat_ref((hxc_string){ (const uint8_t *)"caxecraft: campaign-portal=", 27, true, NULL }, hxc_l_tmp_class_field_load_result_n971, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n972) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            hxc_l_tmp_sys_println_string_argument_owner_n354 = hxc_l_tmp_string_concat_result_n972;
                            if (hxc_io_println(hxc_l_tmp_sys_println_string_argument_owner_n354) != HXC_STATUS_OK)
                            {
                              if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n354) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              hxc_enum_9b450cfc_destroy(&hxc_l_g_h5130aedeeb7d);
                              if (hxc_array_ref_release(hxc_l_publishedEnemies) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              if (hxc_array_ref_release(hxc_l_phases) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              hxc_enum_e13ea882_destroy(&hxc_l_tmp_static_call_argument_0_owner_n339);
                              hxc_record_b103f3ac_destroy(&hxc_l_arrival);
                              hxc_record_c4001759_destroy(&hxc_l_nextStart);
                              if (hxc_string_release(&hxc_l_loadProblem) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              hxc_record_afcab840_destroy(&hxc_l_initialView);
                              if (hxc_string_release(&hxc_l_tmp_object_storage_n151.hxc_answer) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              hxc_optional_ec65b701_destroy(&hxc_l_tmp_object_storage_n149.hxc_shown);
                              hxc_record_c4001759_destroy(&hxc_l_adventureStart);
                              hxc_record_c4001759_destroy(&hxc_l_presentStart);
                              hxc_record_afcab840_destroy(&hxc_l_tmp_static_call_argument_0_owner_n102);
                              if (hxc_array_ref_release(hxc_l_itemDrops) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              if (hxc_array_ref_release(hxc_l_enemies) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              hxc_enum_e13ea882_destroy(&hxc_l_tmp_static_call_argument_0_owner_n97);
                              if (hxc_string_release(&hxc_l_currentObjectiveId) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              if (hxc_string_release(&hxc_l_latestJournalId) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              if (hxc_array_ref_release(hxc_l_waitingTalks) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              if (hxc_string_release(&hxc_l_activeDialogue) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              hxc_record_87f21908_destroy(&hxc_l_inventory);
                              if (hxc_array_ref_release(hxc_l_tmp_object_storage_n86.hxc_stateStartTicks) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              if (hxc_array_ref_release(hxc_l_tmp_object_storage_n86.hxc_stateIds) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              if (hxc_array_ref_release(hxc_l_tmp_object_storage_n86.hxc_objectIds) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              hxc_record_afcab840_destroy(&hxc_l_initialPresentation);
                              if (hxc_array_ref_release(hxc_l_initialEnemies) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              if (hxc_array_ref_release(hxc_l_initialActorPhases) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              hxc_record_f6127605_destroy(&hxc_l_receipt);
                              if (hxc_string_release(&hxc_l_levelLabel) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              hxc_enum_4b68fff2_destroy(&hxc_l_g_h9bff203efd84);
                              if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              hxc_optional_8b5f84c1_destroy(&hxc_l_activeEditorTestPlay);
                              hxc_record_f6127605_destroy(&hxc_l_tmp_record_field_logicalPath_receiver_owner_n16);
                              hxc_enum_fcb4401b_destroy(&hxc_l_g_h14daa0fd57c5);
                              if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              abort();
                            }
                            if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n354) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            break;
                          }
                        case hxc_caxecraft_app_CampaignPortalPreloadResult_CampaignPortalPreloadRejected:
                          {
                            if (hxc_io_println((hxc_string){ (const uint8_t *)"caxecraft: campaign portal rejected; ordinary loading remains available", 71, true, NULL }) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            break;
                          }
                        default:
                          {
                            abort();
                          }
                      }
                      hxc_enum_9b450cfc_destroy(&hxc_l_g_h5130aedeeb7d);
                    }
                    hxc_l_resetMotionThisFrame = true;
                    if (hxc_l_requestedFromCampaignMenu)
                    {
                      enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n976 = hxc_caxecraft_app_AppScreen_startSelectedCampaign(hxc_l_screen);
                      hxc_l_screen = hxc_l_tmp_call_result_n976;
                      hxc_l_recapturedThisFrame = true;
                      DisableCursor();
                    }
                    hxc_string hxc_l_tmp_string_concat_result_n978 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                    if (hxc_string_concat_ref((hxc_string){ (const uint8_t *)"caxecraft: campaign-level=", 26, true, NULL }, hxc_l_levelLabel, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n978) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_l_tmp_string_concat_left_owner_n355 = hxc_l_tmp_string_concat_result_n978;
                    hxc_string hxc_l_tmp_string_concat_result_n980 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                    if (hxc_string_concat_ref(hxc_l_tmp_string_concat_left_owner_n355, (hxc_string){ (const uint8_t *)" generation=", 12, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n980) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_l_tmp_string_concat_left_owner_n356 = hxc_l_tmp_string_concat_result_n980;
                    hxc_string hxc_l_tmp_string_concat_left_borrow_result_n981 = hxc_l_tmp_string_concat_left_owner_n356;
                    hxc_string hxc_l_tmp_std_string_int_result_n983 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                    if (hxc_string_from_int32(hxc_l_selected, hxc_default_allocator(), &hxc_l_tmp_std_string_int_result_n983) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_l_tmp_string_concat_right_owner_n357 = hxc_l_tmp_std_string_int_result_n983;
                    hxc_string hxc_l_tmp_string_concat_result_n985 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                    if (hxc_string_concat_ref(hxc_l_tmp_string_concat_left_borrow_result_n981, hxc_l_tmp_string_concat_right_owner_n357, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n985) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_l_tmp_sys_println_string_argument_owner_n358 = hxc_l_tmp_string_concat_result_n985;
                    if (hxc_io_println(hxc_l_tmp_sys_println_string_argument_owner_n358) != HXC_STATUS_OK)
                    {
                      if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n358) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n357) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n356) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n355) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      if (hxc_array_ref_release(hxc_l_publishedEnemies) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      if (hxc_array_ref_release(hxc_l_phases) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_enum_e13ea882_destroy(&hxc_l_tmp_static_call_argument_0_owner_n339);
                      hxc_record_b103f3ac_destroy(&hxc_l_arrival);
                      hxc_record_c4001759_destroy(&hxc_l_nextStart);
                      if (hxc_string_release(&hxc_l_loadProblem) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_record_afcab840_destroy(&hxc_l_initialView);
                      if (hxc_string_release(&hxc_l_tmp_object_storage_n151.hxc_answer) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_optional_ec65b701_destroy(&hxc_l_tmp_object_storage_n149.hxc_shown);
                      hxc_record_c4001759_destroy(&hxc_l_adventureStart);
                      hxc_record_c4001759_destroy(&hxc_l_presentStart);
                      hxc_record_afcab840_destroy(&hxc_l_tmp_static_call_argument_0_owner_n102);
                      if (hxc_array_ref_release(hxc_l_itemDrops) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      if (hxc_array_ref_release(hxc_l_enemies) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_enum_e13ea882_destroy(&hxc_l_tmp_static_call_argument_0_owner_n97);
                      if (hxc_string_release(&hxc_l_currentObjectiveId) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      if (hxc_string_release(&hxc_l_latestJournalId) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      if (hxc_array_ref_release(hxc_l_waitingTalks) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      if (hxc_string_release(&hxc_l_activeDialogue) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_record_87f21908_destroy(&hxc_l_inventory);
                      if (hxc_array_ref_release(hxc_l_tmp_object_storage_n86.hxc_stateStartTicks) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      if (hxc_array_ref_release(hxc_l_tmp_object_storage_n86.hxc_stateIds) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      if (hxc_array_ref_release(hxc_l_tmp_object_storage_n86.hxc_objectIds) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_record_afcab840_destroy(&hxc_l_initialPresentation);
                      if (hxc_array_ref_release(hxc_l_initialEnemies) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      if (hxc_array_ref_release(hxc_l_initialActorPhases) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_record_f6127605_destroy(&hxc_l_receipt);
                      if (hxc_string_release(&hxc_l_levelLabel) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_enum_4b68fff2_destroy(&hxc_l_g_h9bff203efd84);
                      if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_optional_8b5f84c1_destroy(&hxc_l_activeEditorTestPlay);
                      hxc_record_f6127605_destroy(&hxc_l_tmp_record_field_logicalPath_receiver_owner_n16);
                      hxc_enum_fcb4401b_destroy(&hxc_l_g_h14daa0fd57c5);
                      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      abort();
                    }
                    if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n358) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n357) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n356) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n355) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    if (hxc_array_ref_release(hxc_l_publishedEnemies) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    if (hxc_array_ref_release(hxc_l_phases) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_enum_e13ea882_destroy(&hxc_l_tmp_static_call_argument_0_owner_n339);
                  }
                  hxc_record_b103f3ac_destroy(&hxc_l_arrival);
                  break;
                }
              case hxc_caxecraft_app_PlayableLevelPublicationResult_PlayableLevelPublicationRejected:
                {
                  break;
                }
              default:
                {
                  abort();
                }
            }
          }
          struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_tmp_load_result_n987 = hxc_l_requestedCampaignPortal;
          hxc_l_gc_roots[389] = (const void *)hxc_l_tmp_load_result_n987;
          hxc_l_gc_roots[390] = (const void *)NULL;
          bool hxc_l_tmp_short_circuit_result_n359 = hxc_l_tmp_load_result_n987 != NULL;
          if (hxc_l_tmp_load_result_n987 != NULL)
          {
            hxc_l_tmp_short_circuit_result_n359 = !hxc_l_destinationPublished;
          }
          if (hxc_l_tmp_short_circuit_result_n359)
          {
            hxc_l_gc_roots[448] = (const void *)NULL;
            hxc_l_preparedPortal = NULL;
            hxc_l_gc_roots[449] = (const void *)hxc_l_destination_ha5bf98da884a;
            hxc_l_pendingCampaignLevel = hxc_l_destination_ha5bf98da884a;
            struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n991 = hxc_l_destination_ha5bf98da884a;
            hxc_l_gc_roots[450] = (const void *)hxc_l_tmp_load_result_n991;
            if (hxc_l_tmp_load_result_n991 == NULL)
            {
              abort();
            }
            hxc_string hxc_l_tmp_class_field_load_result_n992 = (*hxc_l_tmp_load_result_n991).hxc_id;
            hxc_string hxc_l_tmp_string_assignment_replacement_owner_n360 = hxc_l_tmp_class_field_load_result_n992;
            if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n360) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n993 = hxc_l_tmp_string_assignment_replacement_owner_n360;
            if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_pendingCampaignLabel = hxc_l_tmp_string_assignment_replacement_owned_load_result_n993;
            hxc_l_loadingFramePresented = false;
            enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n995 = hxc_caxecraft_app_AppScreen_beginLoading(hxc_l_screen);
            hxc_l_screen = hxc_l_tmp_call_result_n995;
            EnableCursor();
          }
          else
          {
            if (!hxc_l_destinationPublished)
            {
              if (hxc_l_requestedFromAuthoredExit)
              {
                struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n998 = hxc_l_session;
                hxc_l_gc_roots[451] = (const void *)hxc_l_tmp_load_result_n998;
                if (hxc_l_tmp_load_result_n998 == NULL)
                {
                  abort();
                }
                hxc_caxecraft_domain_GameSession_keepExitOpen(hxc_l_tmp_load_result_n998);
              }
              struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_static_call_argument_0_n361 = hxc_l_levelProblems;
              bool hxc_l_tmp_load_result_n1000 = hxc_l_requestedFromAuthoredExit;
              struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_conditional_managed_result_n362 = { 0 };
              if (hxc_l_tmp_load_result_n1000)
              {
                hxc_string hxc_l_tmp_enum_payload_0_owner_n363 = hxc_l_loadProblem;
                if (hxc_string_retain(hxc_l_tmp_enum_payload_0_owner_n363) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_l_tmp_conditional_managed_result_n362 = (struct hxc_caxecraft_app_LevelProblem){ .hxc_tag = hxc_caxecraft_app_LevelProblem_NextLevelUnavailable, .hxc_payload.hxc_NextLevelUnavailable.hxc_detail = hxc_l_tmp_enum_payload_0_owner_n363 };
              }
              else
              {
                hxc_string hxc_l_tmp_enum_payload_0_owner_n364 = hxc_l_loadProblem;
                if (hxc_string_retain(hxc_l_tmp_enum_payload_0_owner_n364) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_l_tmp_conditional_managed_result_n362 = (struct hxc_caxecraft_app_LevelProblem){ .hxc_tag = hxc_caxecraft_app_LevelProblem_ChosenLevelUnavailable, .hxc_payload.hxc_ChosenLevelUnavailable.hxc_detail = hxc_l_tmp_enum_payload_0_owner_n364 };
              }
              struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_conditional_managed_move_result_n1007 = hxc_l_tmp_conditional_managed_result_n362;
              hxc_l_tmp_static_call_argument_1_owner_n365 = hxc_l_tmp_conditional_managed_move_result_n1007;
              struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_borrow_result_n1008 = hxc_l_tmp_static_call_argument_1_owner_n365;
              hxc_string hxc_l_tmp_load_result_n1009 = hxc_l_levelLabel;
              struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n1010 = hxc_l_uiCatalog;
              hxc_l_gc_roots[452] = (const void *)hxc_l_tmp_load_result_n1010;
              hxc_caxecraft_app_CaxecraftApp_showLevelProblem(hxc_l_tmp_static_call_argument_0_n361, hxc_l_tmp_static_call_argument_1_borrow_result_n1008, hxc_l_tmp_load_result_n1009, hxc_l_tmp_load_result_n1010);
              hxc_enum_d1b7194a_destroy(&hxc_l_tmp_static_call_argument_1_owner_n365);
            }
          }
          if (hxc_l_requestedFromAuthoredExit)
          {
            hxc_l_gc_roots[453] = (const void *)NULL;
            hxc_l_pendingCampaignLevel = NULL;
            hxc_string hxc_l_tmp_string_assignment_replacement_owner_n366 = (hxc_string){ (const uint8_t *)"", 0, true, NULL };
            if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n366) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n1013 = hxc_l_tmp_string_assignment_replacement_owner_n366;
            if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_pendingCampaignLabel = hxc_l_tmp_string_assignment_replacement_owned_load_result_n1013;
            hxc_l_loadingFramePresented = false;
            enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n1015 = hxc_caxecraft_app_AppScreen_finishLoading(hxc_l_screen);
            hxc_l_screen = hxc_l_tmp_call_result_n1015;
            hxc_l_recapturedThisFrame = true;
            DisableCursor();
          }
          hxc_record_c4001759_destroy(&hxc_l_nextStart);
          if (hxc_string_release(&hxc_l_loadProblem) != HXC_STATUS_OK)
          {
            abort();
          }
        }
        struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1016 = hxc_l_levelView;
        hxc_l_gc_roots[351] = (const void *)hxc_l_tmp_load_result_n1016;
        if (hxc_l_tmp_load_result_n1016 == NULL)
        {
          abort();
        }
        struct hxc_caxecraft_scenario_ScenarioTransform hxc_l_tmp_class_field_load_result_n1017 = (*hxc_l_tmp_load_result_n1016).hxc_playerSpawn;
        struct hxc_caxecraft_scenario_ScenarioTransform hxc_l_spawnTransform = hxc_l_tmp_class_field_load_result_n1017;
        if (hxc_l_quitPressed)
        {
          hxc_l_quit = true;
        }
        if (hxc_l_hotbarSelection >= 0)
        {
          struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_load_result_n1020 = hxc_l_inventory;
          struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_call_result_n1022 = hxc_caxecraft_gameplay_Inventory_select(hxc_l_tmp_load_result_n1020, hxc_l_hotbarSelection);
          hxc_record_87f21908_destroy(&hxc_l_inventory);
          hxc_l_inventory = hxc_l_tmp_call_result_n1022;
        }
        if (hxc_l_hotbarCycle != 0)
        {
          struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_load_result_n1024 = hxc_l_inventory;
          struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_call_result_n1026 = hxc_caxecraft_gameplay_Inventory_cycle(hxc_l_tmp_load_result_n1024, hxc_l_hotbarCycle);
          hxc_record_87f21908_destroy(&hxc_l_inventory);
          hxc_l_inventory = hxc_l_tmp_call_result_n1026;
        }
        bool hxc_l_conversationOwnedInput = false;
        struct hxc_optional_caxecraft_app_ConversationState hxc_l_openConversation = hxc_l_conversation;
        bool hxc_l_tmp_call_result_n1029 = hxc_caxecraft_app_AppScreen_isPlaying(hxc_l_screen);
        bool hxc_l_tmp_short_circuit_result_n370 = hxc_l_tmp_call_result_n1029;
        if (hxc_l_tmp_call_result_n1029)
        {
          hxc_l_tmp_short_circuit_result_n370 = hxc_l_openConversation.hxc_has_value;
        }
        bool hxc_l_tmp_short_circuit_load_result_n1031 = hxc_l_tmp_short_circuit_result_n370;
        bool hxc_l_tmp_short_circuit_result_n371 = hxc_l_tmp_short_circuit_load_result_n1031;
        if (hxc_l_tmp_short_circuit_load_result_n1031)
        {
          bool hxc_l_tmp_string_null_equality_result_n372 = hxc_l_activeDialogue.data != NULL;
          hxc_l_tmp_short_circuit_result_n371 = hxc_l_tmp_string_null_equality_result_n372;
        }
        bool hxc_l_tmp_short_circuit_load_result_n1034 = hxc_l_tmp_short_circuit_result_n371;
        bool hxc_l_tmp_short_circuit_result_n373 = hxc_l_tmp_short_circuit_load_result_n1034;
        if (hxc_l_tmp_short_circuit_load_result_n1034)
        {
          hxc_l_tmp_short_circuit_result_n373 = hxc_l_character.hxc_vitals.hxc_health > 0;
        }
        if (hxc_l_tmp_short_circuit_result_n373)
        {
          hxc_l_conversationOwnedInput = true;
          struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1037 = hxc_l_levelView;
          hxc_l_gc_roots[454] = (const void *)hxc_l_tmp_load_result_n1037;
          if (hxc_l_tmp_load_result_n1037 == NULL)
          {
            abort();
          }
          struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n1038 = (*hxc_l_tmp_load_result_n1037).hxc_levelPresentation;
          hxc_l_gc_roots[455] = (const void *)hxc_l_tmp_class_field_load_result_n1038;
          if (hxc_l_tmp_class_field_load_result_n1038 == NULL)
          {
            abort();
          }
          hxc_string hxc_l_tmp_load_result_n1039 = hxc_l_activeDialogue;
          struct hxc_optional_caxecraft_app_ConversationState hxc_l_tmp_load_result_n1040 = hxc_l_openConversation;
          if (!hxc_l_tmp_load_result_n1040.hxc_has_value)
          {
            abort();
          }
          hxc_string hxc_l_tmp_call_result_n1044 = hxc_caxecraft_localization_UiTypes_scenarioLocale(hxc_l_locale);
          hxc_l_tmp_instance_call_argument_2_owner_n375 = hxc_l_tmp_call_result_n1044;
          hxc_string hxc_l_tmp_instance_call_result_n1046 = hxc_caxecraft_content_RuntimeLevelPresentation_dialogueLine(hxc_l_tmp_class_field_load_result_n1038, hxc_l_tmp_load_result_n1039, hxc_l_tmp_load_result_n1040.hxc_value.hxc_lineIndex, hxc_l_tmp_instance_call_argument_2_owner_n375);
          hxc_l_line = hxc_l_tmp_instance_call_result_n1046;
          hxc_l_gc_roots[456] = (const void *)hxc_l_levelView;
          struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n1048 = (*hxc_l_levelView).hxc_levelPresentation;
          hxc_l_gc_roots[457] = (const void *)hxc_l_tmp_class_field_load_result_n1048;
          if (hxc_l_tmp_class_field_load_result_n1048 == NULL)
          {
            abort();
          }
          int32_t hxc_l_tmp_instance_call_result_n1050 = hxc_caxecraft_content_RuntimeLevelPresentation_dialogueLineCount(hxc_l_tmp_class_field_load_result_n1048, hxc_l_activeDialogue);
          int32_t hxc_l_lineCount = hxc_l_tmp_instance_call_result_n1050;
          struct hxc_optional_caxecraft_app_ConversationState hxc_l_tmp_load_result_n1051 = hxc_l_openConversation;
          if (!hxc_l_tmp_load_result_n1051.hxc_has_value)
          {
            abort();
          }
          hxc_string hxc_l_tmp_load_result_n1053 = hxc_l_line;
          if (hxc_l_tmp_load_result_n1053.data == NULL)
          {
            abort();
          }
          int32_t hxc_l_tmp_string_length_result_n1054;
          if (hxc_string_haxe_length(hxc_l_tmp_load_result_n1053, &hxc_l_tmp_string_length_result_n1054) != HXC_STATUS_OK)
          {
            abort();
          }
          int32_t hxc_l_tmp_load_result_n1055 = hxc_l_lineCount;
          double hxc_l_tmp_load_result_n1056 = hxc_l_frameSeconds;
          bool hxc_l_tmp_load_result_n1057 = hxc_l_interactPressed;
          struct hxc_caxecraft_app_ConversationAdvance hxc_l_tmp_call_result_n1059 = hxc_caxecraft_app_ConversationFlow_advanceConversation(hxc_l_tmp_load_result_n1051.hxc_value, hxc_l_tmp_string_length_result_n1054, hxc_l_tmp_load_result_n1055, hxc_f64_to_i32_saturating(hxc_l_tmp_load_result_n1056 * 1000.0), hxc_l_tmp_load_result_n1057, hxc_l_riseHeld);
          struct hxc_caxecraft_app_ConversationAdvance hxc_l_g_h3dbbc689995e = hxc_l_tmp_call_result_n1059;
          switch (hxc_l_g_h3dbbc689995e.hxc_tag) {
            case hxc_caxecraft_app_ConversationAdvance_ConversationContinues:
              {
                if (hxc_l_g_h3dbbc689995e.hxc_tag != hxc_caxecraft_app_ConversationAdvance_ConversationContinues)
                {
                  abort();
                }
                struct hxc_caxecraft_app_ConversationState hxc_l_tmp_enum_payload_project_n1062 = hxc_l_g_h3dbbc689995e.hxc_payload.hxc_ConversationContinues.hxc_state;
                struct hxc_caxecraft_app_ConversationState hxc_l_next = hxc_l_tmp_enum_payload_project_n1062;
                hxc_l_conversation = (struct hxc_optional_caxecraft_app_ConversationState){ .hxc_has_value = true, .hxc_value = hxc_l_next };
                break;
              }
            case hxc_caxecraft_app_ConversationAdvance_ConversationCloses:
              {
                hxc_string hxc_l_tmp_array_shift_result_n1066 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                if (hxc_array_ref_shift_move(hxc_l_waitingTalks, &hxc_l_tmp_array_shift_result_n1066, NULL) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_string_release(&hxc_l_activeDialogue) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_l_activeDialogue = hxc_l_tmp_array_shift_result_n1066;
                bool hxc_l_tmp_string_null_equality_result_n379 = hxc_l_activeDialogue.data == NULL;
                bool hxc_l_tmp_string_null_equality_result_result_n1068 = hxc_l_tmp_string_null_equality_result_n379;
                struct hxc_optional_caxecraft_app_ConversationState hxc_l_tmp_conditional_result_n380 = (struct hxc_optional_caxecraft_app_ConversationState){ .hxc_has_value = false };
                if (hxc_l_tmp_string_null_equality_result_result_n1068)
                {
                  hxc_l_tmp_conditional_result_n380 = (struct hxc_optional_caxecraft_app_ConversationState){ .hxc_has_value = false };
                }
                else
                {
                  struct hxc_caxecraft_app_ConversationState hxc_l_tmp_call_result_n1069 = hxc_caxecraft_app_ConversationFlow_beginConversation();
                  hxc_l_tmp_conditional_result_n380 = (struct hxc_optional_caxecraft_app_ConversationState){ .hxc_has_value = true, .hxc_value = hxc_l_tmp_call_result_n1069 };
                }
                hxc_l_conversation = hxc_l_tmp_conditional_result_n380;
                break;
              }
            default:
              {
                abort();
              }
          }
          hxc_l_accumulator = 0.0;
          hxc_l_jumpQueued = false;
          hxc_l_swordQueued = false;
          if (hxc_string_release(&hxc_l_line) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_instance_call_argument_2_owner_n375) != HXC_STATUS_OK)
          {
            abort();
          }
        }
        else
        {
          bool hxc_l_tmp_call_result_n1073 = hxc_caxecraft_app_AppScreen_isPlaying(hxc_l_screen);
          bool hxc_l_tmp_short_circuit_result_n381 = hxc_l_tmp_call_result_n1073;
          if (hxc_l_tmp_call_result_n1073)
          {
            hxc_l_tmp_short_circuit_result_n381 = hxc_l_interactPressed;
          }
          if (hxc_l_tmp_short_circuit_result_n381)
          {
            if (hxc_l_character.hxc_vitals.hxc_health <= 0)
            {
              struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1077 = hxc_l_session;
              hxc_l_gc_roots[458] = (const void *)hxc_l_tmp_load_result_n1077;
              if (hxc_l_tmp_load_result_n1077 == NULL)
              {
                abort();
              }
              hxc_l_gc_roots[459] = (const void *)hxc_l_session;
              size_t hxc_l_tmp_length_n1080;
              const uint8_t *hxc_l_tmp_instance_call_result_n1079 = hxc_caxecraft_domain_GameSession_worldView(hxc_l_session, &hxc_l_tmp_length_n1080);
              struct hxc_caxecraft_domain_CharacterBody hxc_l_tmp_call_result_n1082 = hxc_caxecraft_app_CaxecraftApp_spawnPlayer(hxc_l_tmp_instance_call_result_n1079, hxc_l_tmp_length_n1080, hxc_l_spawnTransform);
              struct hxc_caxecraft_domain_LocalCharacterCommandResult hxc_l_tmp_instance_call_result_n1083 = hxc_caxecraft_domain_GameSession_reviveLocalPlayerAt(hxc_l_tmp_load_result_n1077, hxc_l_tmp_call_result_n1082);
              struct hxc_caxecraft_domain_LocalCharacterCommandResult hxc_l_revival = hxc_l_tmp_instance_call_result_n1083;
              hxc_l_character = hxc_l_revival.hxc_character;
              if (!hxc_l_revival.hxc_resolved)
              {
                hxc_l_levelFault = true;
              }
              else
              {
                struct hxc_caxecraft_domain_CompanionPoint hxc_l_tmp_call_result_n1087 = hxc_caxecraft_app_SpawnCameraHeading_headingForSpawn(hxc_l_spawnTransform);
                struct hxc_caxecraft_domain_CompanionPoint hxc_l_revivedHeading = hxc_l_tmp_call_result_n1087;
                hxc_l_lookX = hxc_l_revivedHeading.hxc_x;
                hxc_l_lookY = hxc_l_revivedHeading.hxc_y;
                hxc_l_lookZ = hxc_l_revivedHeading.hxc_z;
                hxc_l_cameraWaterBlend = 0.0;
                hxc_l_accumulator = 0.0;
                hxc_l_resetMotionThisFrame = true;
              }
            }
            else
            {
              struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1091 = hxc_l_session;
              hxc_l_gc_roots[460] = (const void *)hxc_l_tmp_load_result_n1091;
              if (hxc_l_tmp_load_result_n1091 == NULL)
              {
                abort();
              }
              struct hxc_caxecraft_domain_CharacterBody hxc_l_tmp_record_field_load_result_n1093 = hxc_l_character.hxc_body;
              double hxc_l_tmp_load_result_n1094 = hxc_l_lookX;
              double hxc_l_tmp_load_result_n1095 = hxc_l_lookY;
              struct hxc_caxecraft_domain_PlayerCameraView hxc_l_tmp_instance_call_result_n1097 = hxc_caxecraft_domain_GameSession_playerCamera(hxc_l_tmp_load_result_n1091, hxc_caxecraft_domain_PlayerCameraMode_FirstPerson, hxc_l_tmp_record_field_load_result_n1093, hxc_l_tmp_load_result_n1094, hxc_l_tmp_load_result_n1095, hxc_l_lookZ);
              struct hxc_caxecraft_domain_PlayerCameraView hxc_l_view = hxc_l_tmp_instance_call_result_n1097;
              struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1098 = hxc_l_session;
              hxc_l_gc_roots[461] = (const void *)hxc_l_tmp_load_result_n1098;
              struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1099 = hxc_l_levelView;
              hxc_l_gc_roots[462] = (const void *)hxc_l_tmp_load_result_n1099;
              struct hxc_array_ref *hxc_l_tmp_load_result_n1100 = hxc_l_itemDrops;
              struct hxc_caxecraft_app_PickupTarget hxc_l_tmp_call_result_n1102 = hxc_caxecraft_app_PickupTarget_aimedPickup(hxc_l_tmp_load_result_n1098, hxc_l_tmp_load_result_n1099, hxc_l_tmp_load_result_n1100, hxc_l_view);
              struct hxc_caxecraft_app_PickupTarget hxc_l_g_hf12c9453fdf4 = hxc_l_tmp_call_result_n1102;
              switch (hxc_l_g_hf12c9453fdf4.hxc_tag) {
                case hxc_caxecraft_app_PickupTarget_NoPickup:
                  {
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1104 = hxc_l_session;
                    hxc_l_gc_roots[463] = (const void *)hxc_l_tmp_load_result_n1104;
                    hxc_l_gc_roots[464] = (const void *)hxc_l_levelView;
                    struct hxc_caxecraft_app_AvailableInteractionTarget hxc_l_tmp_call_result_n1106 = hxc_caxecraft_app_AvailableInteraction_nearestAvailableInteraction(hxc_l_tmp_load_result_n1104, hxc_l_levelView);
                    hxc_l_g_h2a146584a899 = hxc_l_tmp_call_result_n1106;
                    switch (hxc_l_g_h2a146584a899.hxc_tag) {
                      case hxc_caxecraft_app_AvailableInteractionTarget_NoAvailableInteraction:
                        {
                          struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1108 = hxc_l_session;
                          hxc_l_gc_roots[468] = (const void *)hxc_l_tmp_load_result_n1108;
                          if (hxc_l_tmp_load_result_n1108 == NULL)
                          {
                            abort();
                          }
                          double hxc_l_tmp_load_result_n1109 = hxc_l_lookX;
                          hxc_caxecraft_domain_GameSession_askCompanion(hxc_l_tmp_load_result_n1108, hxc_l_tmp_load_result_n1109, hxc_l_lookZ);
                          break;
                        }
                      case hxc_caxecraft_app_AvailableInteractionTarget_DialogueInteraction:
                        {
                          if (hxc_l_g_h2a146584a899.hxc_tag != hxc_caxecraft_app_AvailableInteractionTarget_DialogueInteraction)
                          {
                            abort();
                          }
                          int32_t hxc_l_tmp_enum_payload_project_n1112 = hxc_l_g_h2a146584a899.hxc_payload.hxc_DialogueInteraction.hxc_id;
                          int32_t hxc_l_id_hf7869aca0167 = hxc_l_tmp_enum_payload_project_n1112;
                          struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1113 = hxc_l_session;
                          hxc_l_gc_roots[469] = (const void *)hxc_l_tmp_load_result_n1113;
                          if (hxc_l_tmp_load_result_n1113 == NULL)
                          {
                            abort();
                          }
                          bool hxc_l_tmp_instance_call_result_n1115 = hxc_caxecraft_domain_GameSession_interactWithActor(hxc_l_tmp_load_result_n1113, hxc_l_id_hf7869aca0167);
                          if (!hxc_l_tmp_instance_call_result_n1115)
                          {
                            struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n1116 = hxc_l_levelProblems;
                            hxc_l_tmp_static_call_argument_1_owner_n388 = (struct hxc_caxecraft_app_LevelProblem){ .hxc_tag = hxc_caxecraft_app_LevelProblem_RulesBusy };
                            struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_borrow_result_n1118 = hxc_l_tmp_static_call_argument_1_owner_n388;
                            hxc_string hxc_l_tmp_load_result_n1119 = hxc_l_levelLabel;
                            hxc_l_gc_roots[471] = (const void *)hxc_l_uiCatalog;
                            hxc_caxecraft_app_CaxecraftApp_showLevelProblem(hxc_l_tmp_load_result_n1116, hxc_l_tmp_static_call_argument_1_borrow_result_n1118, hxc_l_tmp_load_result_n1119, hxc_l_uiCatalog);
                            hxc_enum_d1b7194a_destroy(&hxc_l_tmp_static_call_argument_1_owner_n388);
                          }
                          break;
                        }
                      case hxc_caxecraft_app_AvailableInteractionTarget_StatefulObjectInteraction:
                        {
                          if (hxc_l_g_h2a146584a899.hxc_tag != hxc_caxecraft_app_AvailableInteractionTarget_StatefulObjectInteraction)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_enum_payload_project_n1122 = hxc_l_g_h2a146584a899.hxc_payload.hxc_StatefulObjectInteraction.hxc_id;
                          hxc_l_id_h97e25aaeef62 = hxc_l_tmp_enum_payload_project_n1122;
                          if (hxc_string_retain(hxc_l_id_h97e25aaeef62) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1123 = hxc_l_session;
                          hxc_l_gc_roots[470] = (const void *)hxc_l_tmp_load_result_n1123;
                          if (hxc_l_tmp_load_result_n1123 == NULL)
                          {
                            abort();
                          }
                          bool hxc_l_tmp_instance_call_result_n1125 = hxc_caxecraft_domain_GameSession_interactWithStatefulObject(hxc_l_tmp_load_result_n1123, hxc_l_id_h97e25aaeef62);
                          if (!hxc_l_tmp_instance_call_result_n1125)
                          {
                            struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n1126 = hxc_l_levelProblems;
                            hxc_l_tmp_static_call_argument_1_owner_n390 = (struct hxc_caxecraft_app_LevelProblem){ .hxc_tag = hxc_caxecraft_app_LevelProblem_RulesBusy };
                            struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_borrow_result_n1128 = hxc_l_tmp_static_call_argument_1_owner_n390;
                            hxc_string hxc_l_tmp_load_result_n1129 = hxc_l_levelLabel;
                            hxc_l_gc_roots[472] = (const void *)hxc_l_uiCatalog;
                            hxc_caxecraft_app_CaxecraftApp_showLevelProblem(hxc_l_tmp_load_result_n1126, hxc_l_tmp_static_call_argument_1_borrow_result_n1128, hxc_l_tmp_load_result_n1129, hxc_l_uiCatalog);
                            hxc_enum_d1b7194a_destroy(&hxc_l_tmp_static_call_argument_1_owner_n390);
                          }
                          if (hxc_string_release(&hxc_l_id_h97e25aaeef62) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          break;
                        }
                      default:
                        {
                          abort();
                        }
                    }
                    hxc_enum_e13ea882_destroy(&hxc_l_g_h2a146584a899);
                    break;
                  }
                case hxc_caxecraft_app_PickupTarget_PlacedItem:
                  {
                    if (hxc_l_g_hf12c9453fdf4.hxc_tag != hxc_caxecraft_app_PickupTarget_PlacedItem)
                    {
                      abort();
                    }
                    int32_t hxc_l_tmp_enum_payload_project_n1132 = hxc_l_g_hf12c9453fdf4.hxc_payload.hxc_PlacedItem.hxc_index;
                    int32_t hxc_l_index_hc945e075c24f = hxc_l_tmp_enum_payload_project_n1132;
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1133 = hxc_l_session;
                    hxc_l_gc_roots[465] = (const void *)hxc_l_tmp_load_result_n1133;
                    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1134 = hxc_l_levelView;
                    hxc_l_gc_roots[466] = (const void *)hxc_l_tmp_load_result_n1134;
                    struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n1135 = hxc_l_contentRegistry;
                    hxc_l_gc_roots[467] = (const void *)hxc_l_tmp_load_result_n1135;
                    struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_load_result_n1136 = hxc_l_inventory;
                    struct hxc_caxecraft_app_PlacedPickup hxc_l_tmp_call_result_n1138 = hxc_caxecraft_app_PickupTarget_takePlaced(hxc_l_tmp_load_result_n1133, hxc_l_tmp_load_result_n1134, hxc_l_tmp_load_result_n1135, hxc_l_tmp_load_result_n1136, hxc_l_index_hc945e075c24f);
                    hxc_l_g_h5f342e5c1037 = hxc_l_tmp_call_result_n1138;
                    switch (hxc_l_g_h5f342e5c1037.hxc_tag) {
                      case hxc_caxecraft_app_PlacedPickup_Stored:
                        {
                          if (hxc_l_g_h5f342e5c1037.hxc_tag != hxc_caxecraft_app_PlacedPickup_Stored)
                          {
                            abort();
                          }
                          struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_enum_payload_project_n1141 = hxc_l_g_h5f342e5c1037.hxc_payload.hxc_Stored.hxc_updated;
                          hxc_l_updated_hc5e292845d68 = hxc_l_tmp_enum_payload_project_n1141;
                          if (hxc_record_87f21908_retain(&hxc_l_updated_hc5e292845d68) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owner_n394 = hxc_l_updated_hc5e292845d68;
                          if (hxc_record_87f21908_retain(&hxc_l_tmp_record_assignment_replacement_owner_n394) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owned_load_result_n1143 = hxc_l_tmp_record_assignment_replacement_owner_n394;
                          hxc_record_87f21908_destroy(&hxc_l_inventory);
                          hxc_l_inventory = hxc_l_tmp_record_assignment_replacement_owned_load_result_n1143;
                          hxc_l_pickupAmount = 0;
                          hxc_l_pickupFrames = 90;
                          struct hxc_caxecraft_audio_GameAudio *hxc_l_tmp_load_result_n1144 = hxc_l_audio;
                          hxc_l_gc_roots[473] = (const void *)hxc_l_tmp_load_result_n1144;
                          if (hxc_l_tmp_load_result_n1144 == NULL)
                          {
                            abort();
                          }
                          hxc_caxecraft_audio_GameAudio_play(hxc_l_tmp_load_result_n1144, (hxc_string){ (const uint8_t *)"pick-up", 7, true, NULL });
                          hxc_record_87f21908_destroy(&hxc_l_updated_hc5e292845d68);
                          break;
                        }
                      case hxc_caxecraft_app_PlacedPickup_Equipped:
                        {
                          if (hxc_l_g_h5f342e5c1037.hxc_tag != hxc_caxecraft_app_PlacedPickup_Equipped)
                          {
                            abort();
                          }
                          struct hxc_caxecraft_domain_Character hxc_l_tmp_enum_payload_project_n1146 = hxc_l_g_h5f342e5c1037.hxc_payload.hxc_Equipped.hxc_wearer;
                          struct hxc_caxecraft_domain_Character hxc_l_wearer_hb965bef937ac = hxc_l_tmp_enum_payload_project_n1146;
                          hxc_l_character = hxc_l_wearer_hb965bef937ac;
                          hxc_l_aquaticEquipmentFrames = 120;
                          struct hxc_caxecraft_audio_GameAudio *hxc_l_tmp_load_result_n1148 = hxc_l_audio;
                          hxc_l_gc_roots[474] = (const void *)hxc_l_tmp_load_result_n1148;
                          if (hxc_l_tmp_load_result_n1148 == NULL)
                          {
                            abort();
                          }
                          hxc_caxecraft_audio_GameAudio_play(hxc_l_tmp_load_result_n1148, (hxc_string){ (const uint8_t *)"pick-up", 7, true, NULL });
                          break;
                        }
                      case hxc_caxecraft_app_PlacedPickup_NoRoom:
                        {
                          hxc_l_inventoryFullReason = 3;
                          hxc_l_inventoryFullFrames = 90;
                          break;
                        }
                      case hxc_caxecraft_app_PlacedPickup_EventRejected:
                        {
                          struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n1149 = hxc_l_levelProblems;
                          hxc_l_tmp_static_call_argument_1_owner_n396 = (struct hxc_caxecraft_app_LevelProblem){ .hxc_tag = hxc_caxecraft_app_LevelProblem_RulesBusy };
                          struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_borrow_result_n1151 = hxc_l_tmp_static_call_argument_1_owner_n396;
                          hxc_string hxc_l_tmp_load_result_n1152 = hxc_l_levelLabel;
                          hxc_l_gc_roots[475] = (const void *)hxc_l_uiCatalog;
                          hxc_caxecraft_app_CaxecraftApp_showLevelProblem(hxc_l_tmp_load_result_n1149, hxc_l_tmp_static_call_argument_1_borrow_result_n1151, hxc_l_tmp_load_result_n1152, hxc_l_uiCatalog);
                          hxc_enum_d1b7194a_destroy(&hxc_l_tmp_static_call_argument_1_owner_n396);
                          break;
                        }
                      default:
                        {
                          abort();
                        }
                    }
                    hxc_enum_4d46efbc_destroy(&hxc_l_g_h5f342e5c1037);
                    break;
                  }
                case hxc_caxecraft_app_PickupTarget_LooseItem:
                  {
                    if (hxc_l_g_hf12c9453fdf4.hxc_tag != hxc_caxecraft_app_PickupTarget_LooseItem)
                    {
                      abort();
                    }
                    int32_t hxc_l_tmp_enum_payload_project_n1155 = hxc_l_g_hf12c9453fdf4.hxc_payload.hxc_LooseItem.hxc_index;
                    int32_t hxc_l_index_h7ed415089ed9 = hxc_l_tmp_enum_payload_project_n1155;
                    struct hxc_array_ref *hxc_l_tmp_load_result_n1156 = hxc_l_itemDrops;
                    struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_load_result_n1157 = hxc_l_inventory;
                    struct hxc_caxecraft_gameplay_DropCollection hxc_l_tmp_call_result_n1159 = hxc_caxecraft_gameplay_ItemDrop_collectAimed(hxc_l_tmp_load_result_n1156, hxc_l_tmp_load_result_n1157, hxc_l_index_h7ed415089ed9);
                    hxc_l_collection_h6b95ef68407b = hxc_l_tmp_call_result_n1159;
                    struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owner_n399 = hxc_l_collection_h6b95ef68407b.hxc_inventory;
                    if (hxc_record_87f21908_retain(&hxc_l_tmp_record_assignment_replacement_owner_n399) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owned_load_result_n1161 = hxc_l_tmp_record_assignment_replacement_owner_n399;
                    hxc_record_87f21908_destroy(&hxc_l_inventory);
                    hxc_l_inventory = hxc_l_tmp_record_assignment_replacement_owned_load_result_n1161;
                    struct hxc_array_ref *hxc_l_tmp_array_local_assignment_replacement_owner_n400 = hxc_l_collection_h6b95ef68407b.hxc_remaining;
                    if (hxc_array_ref_retain(hxc_l_tmp_array_local_assignment_replacement_owner_n400) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    struct hxc_array_ref *hxc_l_tmp_array_local_assignment_replacement_owned_load_result_n1163 = hxc_l_tmp_array_local_assignment_replacement_owner_n400;
                    if (hxc_array_ref_release(hxc_l_itemDrops) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_l_itemDrops = hxc_l_tmp_array_local_assignment_replacement_owned_load_result_n1163;
                    if (hxc_l_collection_h6b95ef68407b.hxc_collected > 0)
                    {
                      struct hxc_caxecraft_audio_GameAudio *hxc_l_tmp_load_result_n1165 = hxc_l_audio;
                      hxc_l_gc_roots[476] = (const void *)hxc_l_tmp_load_result_n1165;
                      if (hxc_l_tmp_load_result_n1165 == NULL)
                      {
                        abort();
                      }
                      hxc_caxecraft_audio_GameAudio_play(hxc_l_tmp_load_result_n1165, (hxc_string){ (const uint8_t *)"pick-up", 7, true, NULL });
                      hxc_l_pickupAmount = hxc_l_collection_h6b95ef68407b.hxc_healingCollected;
                      hxc_l_pickupFrames = 90;
                    }
                    if (hxc_l_collection_h6b95ef68407b.hxc_refused != 0)
                    {
                      hxc_l_inventoryFullReason = hxc_l_collection_h6b95ef68407b.hxc_refused;
                      hxc_l_inventoryFullFrames = 90;
                    }
                    hxc_record_b8a35c99_destroy(&hxc_l_collection_h6b95ef68407b);
                    break;
                  }
                default:
                  {
                    abort();
                  }
              }
              struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1169 = hxc_l_session;
              hxc_l_gc_roots[477] = (const void *)hxc_l_tmp_load_result_n1169;
              if (hxc_l_tmp_load_result_n1169 == NULL)
              {
                abort();
              }
              struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_tmp_instance_call_result_n1170 = hxc_caxecraft_domain_GameSession_ruleFailure(hxc_l_tmp_load_result_n1169);
              hxc_l_stopped = hxc_l_tmp_instance_call_result_n1170;
              struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_tmp_load_result_n1171 = hxc_l_stopped;
              bool hxc_l_tmp_short_circuit_result_n402 = hxc_l_tmp_load_result_n1171.hxc_has_value;
              if (hxc_l_tmp_load_result_n1171.hxc_has_value)
              {
                hxc_l_tmp_short_circuit_result_n402 = hxc_l_availableInteractionPrompt != hxc_caxecraft_app_InteractionPrompt_NoInteractionPrompt;
              }
              if (hxc_l_tmp_short_circuit_result_n402)
              {
                struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n1175 = hxc_l_levelProblems;
                if (hxc_l_tmp_load_result_n1175 == NULL)
                {
                  abort();
                }
                struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_tmp_load_result_n1176 = hxc_l_stopped;
                if (!hxc_l_tmp_load_result_n1176.hxc_has_value)
                {
                  abort();
                }
                struct hxc_caxecraft_scenario_FlowFailure hxc_l_tmp_enum_payload_0_owner_n403 = hxc_l_tmp_load_result_n1176.hxc_value;
                if (hxc_record_74cb1b98_retain(&hxc_l_tmp_enum_payload_0_owner_n403) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_l_tmp_instance_call_argument_0_owner_n404 = (struct hxc_caxecraft_app_LevelProblem){ .hxc_tag = hxc_caxecraft_app_LevelProblem_RulesStopped, .hxc_payload.hxc_RulesStopped.hxc_failure = hxc_l_tmp_enum_payload_0_owner_n403 };
                hxc_caxecraft_app_LevelProblemBoard_report(hxc_l_tmp_load_result_n1175, hxc_l_tmp_instance_call_argument_0_owner_n404);
                hxc_enum_d1b7194a_destroy(&hxc_l_tmp_instance_call_argument_0_owner_n404);
              }
              hxc_optional_6514a383_destroy(&hxc_l_stopped);
            }
          }
        }
        enum hxc_caxecraft_app_AppScreen hxc_l_tmp_record_field_screen_n406 = hxc_l_screen;
        bool hxc_l_tmp_record_field_focused_n407 = hxc_l_focused;
        bool hxc_l_tmp_record_field_playerDefeated_n408 = hxc_l_character.hxc_vitals.hxc_health <= 0;
        bool hxc_l_tmp_load_result_n1184 = hxc_l_pausePressed;
        bool hxc_l_tmp_short_circuit_result_n409 = hxc_l_tmp_load_result_n1184;
        if (hxc_l_tmp_load_result_n1184)
        {
          hxc_l_tmp_short_circuit_result_n409 = !hxc_l_menuUsesInput;
        }
        bool hxc_l_tmp_short_circuit_load_result_n1186 = hxc_l_tmp_short_circuit_result_n409;
        bool hxc_l_tmp_load_result_n1187 = hxc_l_resumeRequested;
        bool hxc_l_tmp_load_result_n1188 = hxc_l_questionOpened;
        bool hxc_l_tmp_record_field_focused_load_result_n1189 = hxc_l_tmp_record_field_focused_n407;
        bool hxc_l_tmp_record_field_playerDefeated_load_result_n1190 = hxc_l_tmp_record_field_playerDefeated_n408;
        struct hxc_caxecraft_app_PlayScreenFrameOutcome hxc_l_tmp_call_result_n1193 = hxc_caxecraft_app_AppScreen_advancePlayScreenFrame((struct hxc_caxecraft_app_PlayScreenFrameInput){ .hxc_focused = hxc_l_tmp_record_field_focused_load_result_n1189, .hxc_pausePressed = hxc_l_tmp_short_circuit_load_result_n1186, .hxc_playerDefeated = hxc_l_tmp_record_field_playerDefeated_load_result_n1190, .hxc_questionOpened = hxc_l_tmp_load_result_n1188, .hxc_resumeRequested = hxc_l_tmp_load_result_n1187, .hxc_screen = hxc_l_tmp_record_field_screen_n406 });
        struct hxc_caxecraft_app_PlayScreenFrameOutcome hxc_l_playScreenFrame = hxc_l_tmp_call_result_n1193;
        hxc_l_screen = hxc_l_playScreenFrame.hxc_screen;
        if (hxc_l_playScreenFrame.hxc_clearQueuedJump)
        {
          hxc_l_jumpQueued = false;
        }
        if (hxc_l_playScreenFrame.hxc_resetSimulationClock)
        {
          hxc_l_accumulator = 0.0;
        }
        if (hxc_l_playScreenFrame.hxc_resetMotion)
        {
          hxc_l_resetMotionThisFrame = true;
        }
        if (hxc_l_playScreenFrame.hxc_recapturedThisFrame)
        {
          hxc_l_recapturedThisFrame = true;
        }
        switch (hxc_l_playScreenFrame.hxc_pointer) {
          case hxc_caxecraft_app_AppPointerDirective_PreservePointer:
            {
              break;
            }
          case hxc_caxecraft_app_AppPointerDirective_CapturePointer:
            {
              DisableCursor();
              break;
            }
          case hxc_caxecraft_app_AppPointerDirective_ReleasePointer:
            {
              EnableCursor();
              break;
            }
          default:
            {
              abort();
            }
        }
        bool hxc_l_tmp_call_result_n1201 = hxc_caxecraft_app_AppScreen_showsTitle(hxc_l_screen);
        bool hxc_l_onTitle = hxc_l_tmp_call_result_n1201;
        bool hxc_l_tmp_call_result_n1203 = hxc_caxecraft_app_AppScreen_showsCampaignSelection(hxc_l_screen);
        bool hxc_l_onCampaignSelect = hxc_l_tmp_call_result_n1203;
        bool hxc_l_tmp_call_result_n1205 = hxc_caxecraft_app_AppScreen_showsLoading(hxc_l_screen);
        bool hxc_l_onLoading = hxc_l_tmp_call_result_n1205;
        bool hxc_l_tmp_call_result_n1207 = hxc_caxecraft_app_AppScreen_showsMyWorlds(hxc_l_screen);
        bool hxc_l_onMyWorlds = hxc_l_tmp_call_result_n1207;
        bool hxc_l_tmp_call_result_n1209 = hxc_caxecraft_app_AppScreen_showsEditor(hxc_l_screen);
        bool hxc_l_onEditor = hxc_l_tmp_call_result_n1209;
        bool hxc_l_tmp_call_result_n1211 = hxc_caxecraft_app_AppScreen_pausesSimulation(hxc_l_screen);
        bool hxc_l_paused = hxc_l_tmp_call_result_n1211;
        bool hxc_l_tmp_call_result_n1213 = hxc_caxecraft_app_AppScreen_capturesPointer(hxc_l_screen);
        bool hxc_l_captured = hxc_l_tmp_call_result_n1213;
        int32_t hxc_l_editorNavigationCommand = 0;
        hxc_l_editorActionForFrame = (struct hxc_caxecraft_app_EditorScreenAction){ .hxc_tag = hxc_caxecraft_app_EditorScreenAction_StayInEditor };
        hxc_l_gc_roots[478] = NULL;
        struct hxc_caxecraft_app_MyWorldsAction hxc_l_myWorldsActionForFrame = (struct hxc_caxecraft_app_MyWorldsAction){ .hxc_tag = hxc_caxecraft_app_MyWorldsAction_StayInMyWorlds };
        bool hxc_l_tmp_load_result_n1216 = hxc_l_onEditor;
        bool hxc_l_tmp_short_circuit_result_n420 = hxc_l_tmp_load_result_n1216;
        if (!hxc_l_tmp_load_result_n1216)
        {
          hxc_l_tmp_short_circuit_result_n420 = hxc_l_onMyWorlds;
        }
        if (hxc_l_tmp_short_circuit_result_n420)
        {
          if (hxc_l_self == NULL)
          {
            abort();
          }
          struct hxc_caxecraft_input_NavigationRepeater *hxc_l_tmp_owned_class_field_address_n1219 = &(*hxc_l_self).hxc_editorNavigation;
          struct hxc_caxecraft_input_NavigationSample hxc_l_tmp_call_result_n1220 = hxc_caxecraft_app_RaylibNavigationInput_samplePrimaryGamepad();
          int32_t hxc_l_tmp_instance_call_result_n1222 = hxc_caxecraft_input_NavigationRepeater_advance(hxc_l_tmp_owned_class_field_address_n1219, hxc_l_tmp_call_result_n1220, hxc_l_frameSeconds);
          hxc_l_editorNavigationCommand = hxc_l_tmp_instance_call_result_n1222;
        }
        else
        {
          if (hxc_l_self == NULL)
          {
            abort();
          }
          struct hxc_caxecraft_input_NavigationRepeater *hxc_l_tmp_owned_class_field_address_n1223 = &(*hxc_l_self).hxc_editorNavigation;
          hxc_caxecraft_input_NavigationRepeater_release(hxc_l_tmp_owned_class_field_address_n1223);
        }
        enum hxc_caxecraft_domain_PlayerCameraMode hxc_l_tmp_load_result_n1224 = hxc_l_cameraMode;
        double hxc_l_tmp_load_result_n1225 = hxc_l_lookX;
        double hxc_l_tmp_load_result_n1226 = hxc_l_lookY;
        double hxc_l_tmp_load_result_n1227 = hxc_l_lookZ;
        bool hxc_l_tmp_load_result_n1228 = hxc_l_captured;
        bool hxc_l_tmp_load_result_n1229 = hxc_l_conversationOwnedInput;
        bool hxc_l_tmp_load_result_n1230 = hxc_l_cameraTogglePressed;
        double hxc_l_tmp_load_result_n1231 = hxc_l_lookYaw;
        double hxc_l_tmp_load_result_n1232 = hxc_l_lookPitch;
        bool hxc_l_tmp_load_result_n1233 = hxc_l_jumpPressed;
        struct hxc_caxecraft_domain_PlayerLookFrameOutcome hxc_l_tmp_call_result_n1236 = hxc_caxecraft_domain_PlayerCamera_advancePlayerLookFrame((struct hxc_caxecraft_domain_PlayerLookFrameInput){ .hxc_blockedByConversation = hxc_l_tmp_load_result_n1229, .hxc_captured = hxc_l_tmp_load_result_n1228, .hxc_jumpPressed = hxc_l_tmp_load_result_n1233, .hxc_jumpQueued = hxc_l_jumpQueued, .hxc_lookX = hxc_l_tmp_load_result_n1225, .hxc_lookY = hxc_l_tmp_load_result_n1226, .hxc_lookZ = hxc_l_tmp_load_result_n1227, .hxc_mode = hxc_l_tmp_load_result_n1224, .hxc_pitchDelta = hxc_l_tmp_load_result_n1232, .hxc_togglePressed = hxc_l_tmp_load_result_n1230, .hxc_yawDelta = hxc_l_tmp_load_result_n1231 });
        struct hxc_caxecraft_domain_PlayerLookFrameOutcome hxc_l_lookFrame = hxc_l_tmp_call_result_n1236;
        hxc_l_cameraMode = hxc_l_lookFrame.hxc_mode;
        hxc_l_lookX = hxc_l_lookFrame.hxc_lookX;
        hxc_l_lookY = hxc_l_lookFrame.hxc_lookY;
        hxc_l_lookZ = hxc_l_lookFrame.hxc_lookZ;
        hxc_l_jumpQueued = hxc_l_lookFrame.hxc_jumpQueued;
        bool hxc_l_tmp_load_result_n1242 = hxc_l_captured;
        bool hxc_l_tmp_short_circuit_result_n422 = hxc_l_tmp_load_result_n1242;
        if (hxc_l_tmp_load_result_n1242)
        {
          hxc_l_tmp_short_circuit_result_n422 = !hxc_l_conversationOwnedInput;
        }
        bool hxc_l_tmp_short_circuit_load_result_n1244 = hxc_l_tmp_short_circuit_result_n422;
        bool hxc_l_tmp_short_circuit_result_n423 = hxc_l_tmp_short_circuit_load_result_n1244;
        if (hxc_l_tmp_short_circuit_load_result_n1244)
        {
          hxc_l_tmp_short_circuit_result_n423 = !hxc_l_recapturedThisFrame;
        }
        if (hxc_l_tmp_short_circuit_result_n423)
        {
          struct hxc_caxecraft_app_FlightControl *hxc_l_tmp_load_result_n1247 = hxc_l_flightControl;
          if (hxc_l_tmp_load_result_n1247 == NULL)
          {
            abort();
          }
          bool hxc_l_tmp_load_result_n1248 = hxc_l_flyPressed;
          bool hxc_l_tmp_load_result_n1249 = hxc_l_jumpPressed;
          hxc_caxecraft_app_FlightControl_noteInput(hxc_l_tmp_load_result_n1247, hxc_l_tmp_load_result_n1248, hxc_l_tmp_load_result_n1249, hxc_l_descendHeld);
        }
        else
        {
          struct hxc_caxecraft_app_FlightControl *hxc_l_tmp_load_result_n1251 = hxc_l_flightControl;
          if (hxc_l_tmp_load_result_n1251 == NULL)
          {
            abort();
          }
          hxc_caxecraft_app_FlightControl_forgetInput(hxc_l_tmp_load_result_n1251);
        }
        int32_t hxc_l_tmp_load_result_n1252 = hxc_l_selectedMode;
        enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n1253 = hxc_l_screen;
        int32_t hxc_l_tmp_call_result_n1256 = hxc_caxecraft_app_FlightControl_playerMovementPolicy(hxc_l_tmp_load_result_n1252, hxc_l_tmp_load_result_n1253 == hxc_caxecraft_app_AppScreen_EditorTestPlay, hxc_l_inputAllowsFlight);
        int32_t hxc_l_movementPolicy = hxc_l_tmp_call_result_n1256;
        bool hxc_l_tmp_load_result_n1257 = hxc_l_captured;
        bool hxc_l_tmp_short_circuit_result_n425 = hxc_l_tmp_load_result_n1257;
        if (hxc_l_tmp_load_result_n1257)
        {
          hxc_l_tmp_short_circuit_result_n425 = !hxc_l_conversationOwnedInput;
        }
        bool hxc_l_tmp_short_circuit_load_result_n1259 = hxc_l_tmp_short_circuit_result_n425;
        bool hxc_l_tmp_short_circuit_result_n426 = hxc_l_tmp_short_circuit_load_result_n1259;
        if (hxc_l_tmp_short_circuit_load_result_n1259)
        {
          hxc_l_tmp_short_circuit_result_n426 = !hxc_l_recapturedThisFrame;
        }
        bool hxc_l_tmp_short_circuit_load_result_n1261 = hxc_l_tmp_short_circuit_result_n426;
        bool hxc_l_tmp_short_circuit_result_n427 = hxc_l_tmp_short_circuit_load_result_n1261;
        if (hxc_l_tmp_short_circuit_load_result_n1261)
        {
          hxc_l_tmp_short_circuit_result_n427 = hxc_l_primaryPressed;
        }
        bool hxc_l_tmp_short_circuit_load_result_n1263 = hxc_l_tmp_short_circuit_result_n427;
        bool hxc_l_tmp_short_circuit_result_n428 = hxc_l_tmp_short_circuit_load_result_n1263;
        if (hxc_l_tmp_short_circuit_load_result_n1263)
        {
          hxc_l_tmp_short_circuit_result_n428 = hxc_l_selectedMode == 1;
        }
        bool hxc_l_tmp_short_circuit_load_result_n1265 = hxc_l_tmp_short_circuit_result_n428;
        bool hxc_l_tmp_short_circuit_result_n429 = hxc_l_tmp_short_circuit_load_result_n1265;
        if (hxc_l_tmp_short_circuit_load_result_n1265)
        {
          enum hxc_caxecraft_gameplay_ItemUse hxc_l_tmp_call_result_n1267 = hxc_caxecraft_gameplay_Inventory_selectedUse(hxc_l_inventory);
          hxc_l_tmp_short_circuit_result_n429 = hxc_l_tmp_call_result_n1267 == hxc_caxecraft_gameplay_ItemUse_MeleeSword;
        }
        if (hxc_l_tmp_short_circuit_result_n429)
        {
          hxc_l_swordQueued = true;
        }
        bool hxc_l_tmp_load_result_n1270 = hxc_l_captured;
        bool hxc_l_tmp_short_circuit_result_n430 = hxc_l_tmp_load_result_n1270;
        if (hxc_l_tmp_load_result_n1270)
        {
          hxc_l_tmp_short_circuit_result_n430 = !hxc_l_conversationOwnedInput;
        }
        bool hxc_l_tmp_short_circuit_load_result_n1272 = hxc_l_tmp_short_circuit_result_n430;
        bool hxc_l_tmp_short_circuit_result_n431 = hxc_l_tmp_short_circuit_load_result_n1272;
        if (hxc_l_tmp_short_circuit_load_result_n1272)
        {
          hxc_l_tmp_short_circuit_result_n431 = !hxc_l_recapturedThisFrame;
        }
        bool hxc_l_tmp_short_circuit_load_result_n1274 = hxc_l_tmp_short_circuit_result_n431;
        bool hxc_l_tmp_short_circuit_result_n432 = hxc_l_tmp_short_circuit_load_result_n1274;
        if (hxc_l_tmp_short_circuit_load_result_n1274)
        {
          bool hxc_l_tmp_load_result_n1275 = hxc_l_primaryPressed;
          bool hxc_l_tmp_short_circuit_result_n433 = hxc_l_tmp_load_result_n1275;
          if (!hxc_l_tmp_load_result_n1275)
          {
            hxc_l_tmp_short_circuit_result_n433 = hxc_l_secondaryPressed;
          }
          hxc_l_tmp_short_circuit_result_n432 = hxc_l_tmp_short_circuit_result_n433;
        }
        if (hxc_l_tmp_short_circuit_result_n432)
        {
          hxc_l_workQueued = true;
        }
        bool hxc_l_tmp_load_result_n1279 = hxc_l_paused;
        bool hxc_l_tmp_short_circuit_result_n434 = !hxc_l_tmp_load_result_n1279;
        if (!hxc_l_tmp_load_result_n1279)
        {
          hxc_l_tmp_short_circuit_result_n434 = !hxc_l_conversationOwnedInput;
        }
        if (hxc_l_tmp_short_circuit_result_n434)
        {
          double hxc_l_tmp_compound_load_result_n1282 = hxc_l_accumulator;
          hxc_l_accumulator = hxc_l_tmp_compound_load_result_n1282 + hxc_l_frameSeconds;
        }
        bool hxc_l_tmp_call_result_n1285 = hxc_caxecraft_app_AppScreen_pausesSimulation(hxc_l_screen);
        bool hxc_l_tmp_short_circuit_result_n435 = hxc_l_tmp_call_result_n1285;
        if (!hxc_l_tmp_call_result_n1285)
        {
          hxc_l_tmp_short_circuit_result_n435 = hxc_l_conversation.hxc_has_value;
        }
        if (hxc_l_tmp_short_circuit_result_n435)
        {
          hxc_l_running = false;
        }
        while (1)
        {
          bool hxc_l_tmp_load_result_n1288 = hxc_l_levelFault;
          bool hxc_l_tmp_short_circuit_result_n436 = !hxc_l_tmp_load_result_n1288;
          if (!hxc_l_tmp_load_result_n1288)
          {
            bool hxc_l_tmp_call_result_n1290 = hxc_caxecraft_app_AppScreen_pausesSimulation(hxc_l_screen);
            hxc_l_tmp_short_circuit_result_n436 = !hxc_l_tmp_call_result_n1290;
          }
          bool hxc_l_tmp_short_circuit_load_result_n1291 = hxc_l_tmp_short_circuit_result_n436;
          bool hxc_l_tmp_short_circuit_result_n437 = hxc_l_tmp_short_circuit_load_result_n1291;
          if (hxc_l_tmp_short_circuit_load_result_n1291)
          {
            hxc_l_tmp_short_circuit_result_n437 = !hxc_l_conversation.hxc_has_value;
          }
          bool hxc_l_tmp_short_circuit_load_result_n1293 = hxc_l_tmp_short_circuit_result_n437;
          bool hxc_l_tmp_short_circuit_result_n438 = hxc_l_tmp_short_circuit_load_result_n1293;
          if (hxc_l_tmp_short_circuit_load_result_n1293)
          {
            hxc_l_tmp_short_circuit_result_n438 = hxc_l_accumulator >= 0.05;
          }
          if (!hxc_l_tmp_short_circuit_result_n438)
          {
            break;
          }
          double hxc_l_tmp_load_result_n1296 = hxc_l_moveForward;
          double hxc_l_tmp_load_result_n1297 = hxc_l_moveRight;
          double hxc_l_tmp_load_result_n1298 = hxc_l_lookX;
          struct hxc_caxecraft_input_WorldDirection hxc_l_tmp_call_result_n1300 = hxc_caxecraft_input_MoveDirection_worldDirection(hxc_l_tmp_load_result_n1296, hxc_l_tmp_load_result_n1297, hxc_l_tmp_load_result_n1298, hxc_l_lookZ);
          struct hxc_caxecraft_input_WorldDirection hxc_l_direction = hxc_l_tmp_call_result_n1300;
          int32_t hxc_l_tmp_load_result_n1301 = hxc_l_selectedMode;
          int32_t hxc_l_tmp_conditional_result_n441 = 0;
          if (hxc_l_tmp_load_result_n1301 == 1)
          {
            hxc_l_tmp_conditional_result_n441 = 1;
          }
          else
          {
            hxc_l_tmp_conditional_result_n441 = 0;
          }
          int32_t hxc_l_damagePolicy = hxc_l_tmp_conditional_result_n441;
          struct hxc_caxecraft_app_FlightControl *hxc_l_tmp_load_result_n1303 = hxc_l_flightControl;
          if (hxc_l_tmp_load_result_n1303 == NULL)
          {
            abort();
          }
          struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1304 = hxc_l_session;
          hxc_l_gc_roots[483] = (const void *)hxc_l_tmp_load_result_n1304;
          hxc_caxecraft_app_FlightControl_prepareTick(hxc_l_tmp_load_result_n1303, hxc_l_tmp_load_result_n1304, hxc_l_movementPolicy);
          bool hxc_l_inWater = hxc_l_character.hxc_aquatic.hxc_medium != 0;
          struct hxc_caxecraft_app_FlightControl *hxc_l_tmp_load_result_n1307 = hxc_l_flightControl;
          struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1308 = hxc_l_session;
          hxc_l_gc_roots[484] = (const void *)hxc_l_tmp_load_result_n1308;
          if (hxc_l_tmp_load_result_n1308 == NULL)
          {
            abort();
          }
          bool hxc_l_tmp_class_field_load_result_n1309 = (*hxc_l_tmp_load_result_n1308).hxc_playerFlies;
          double hxc_l_tmp_record_field_load_result_n1310 = hxc_l_direction.hxc_x;
          double hxc_l_tmp_record_field_load_result_n1311 = hxc_l_direction.hxc_z;
          bool hxc_l_tmp_load_result_n1312 = hxc_l_jumpQueued;
          bool hxc_l_tmp_load_result_n1313 = hxc_l_inWater;
          bool hxc_l_tmp_load_result_n1314 = hxc_l_riseHeld;
          bool hxc_l_tmp_load_result_n1315 = hxc_l_descendHeld;
          struct hxc_caxecraft_domain_CharacterIntent hxc_l_tmp_instance_call_result_n1317 = hxc_caxecraft_app_FlightControl_tickIntent(hxc_l_tmp_load_result_n1307, hxc_l_tmp_class_field_load_result_n1309, hxc_l_tmp_record_field_load_result_n1310, hxc_l_tmp_record_field_load_result_n1311, hxc_l_tmp_load_result_n1312, hxc_l_tmp_load_result_n1313, hxc_l_tmp_load_result_n1314, hxc_l_tmp_load_result_n1315, hxc_l_runHeld);
          struct hxc_caxecraft_domain_CharacterIntent hxc_l_intent = hxc_l_tmp_instance_call_result_n1317;
          struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1318 = hxc_l_session;
          hxc_l_gc_roots[485] = (const void *)hxc_l_tmp_load_result_n1318;
          struct hxc_caxecraft_domain_CharacterIntent hxc_l_tmp_load_result_n1319 = hxc_l_intent;
          int32_t hxc_l_tmp_load_result_n1320 = hxc_l_damagePolicy;
          struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_field_inventory_owner_n445 = hxc_l_inventory;
          if (hxc_record_87f21908_retain(&hxc_l_tmp_record_field_inventory_owner_n445) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_l_tmp_instance_call_argument_0_owner_n446 = (struct hxc_caxecraft_domain_GameTickInput){ .hxc_damagePolicy = hxc_l_tmp_load_result_n1320, .hxc_intent = hxc_l_tmp_load_result_n1319, .hxc_inventory = hxc_l_tmp_record_field_inventory_owner_n445, .hxc_waterUpdateBudget = 64 };
          struct hxc_caxecraft_domain_GameTickResult hxc_l_tmp_instance_call_result_n1325 = hxc_caxecraft_domain_GameSession_tick(hxc_l_tmp_load_result_n1318, hxc_l_tmp_instance_call_argument_0_owner_n446);
          hxc_l_gameTick = hxc_l_tmp_instance_call_result_n1325;
          struct hxc_caxecraft_domain_Character hxc_l_tmp_load_result_n1326 = hxc_l_character;
          struct hxc_caxecraft_domain_CharacterIntent hxc_l_tmp_load_result_n1327 = hxc_l_intent;
          bool hxc_l_tmp_call_result_n1329 = hxc_caxecraft_domain_Character_ranOnDryGround(hxc_l_tmp_load_result_n1326, hxc_l_tmp_load_result_n1327, hxc_l_gameTick.hxc_character);
          hxc_l_running = hxc_l_tmp_call_result_n1329;
          hxc_l_character = hxc_l_gameTick.hxc_character;
          struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owner_n447 = hxc_l_gameTick.hxc_inventory;
          if (hxc_record_87f21908_retain(&hxc_l_tmp_record_assignment_replacement_owner_n447) != HXC_STATUS_OK)
          {
            abort();
          }
          struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owned_load_result_n1332 = hxc_l_tmp_record_assignment_replacement_owner_n447;
          hxc_record_87f21908_destroy(&hxc_l_inventory);
          hxc_l_inventory = hxc_l_tmp_record_assignment_replacement_owned_load_result_n1332;
          int32_t hxc_l_g_h93053433d5c1 = 0;
          hxc_l_g1_h54ce03870f48 = hxc_l_gameTick.hxc_itemDrops;
          if (hxc_array_ref_retain(hxc_l_g1_h54ce03870f48) != HXC_STATUS_OK)
          {
            abort();
          }
          while (1)
          {
            int32_t hxc_l_tmp_load_result_n1334 = hxc_l_g_h93053433d5c1;
            int32_t hxc_l_tmp_array_length_result_n1336;
            if (hxc_array_ref_length(hxc_l_g1_h54ce03870f48, &hxc_l_tmp_array_length_result_n1336) != HXC_STATUS_OK)
            {
              abort();
            }
            if (!(hxc_l_tmp_load_result_n1334 < hxc_l_tmp_array_length_result_n1336))
            {
              break;
            }
            struct hxc_array_ref *hxc_l_tmp_load_result_n1337 = hxc_l_g1_h54ce03870f48;
            struct hxc_caxecraft_gameplay_ItemDropState hxc_l_tmp_array_get_result_n1339;
            if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n1337, (size_t)hxc_l_g_h93053433d5c1, &hxc_l_tmp_array_get_result_n1339) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_tmp_array_element_owner_n451 = hxc_l_tmp_array_get_result_n1339;
            hxc_l_drop_hd060de421a4d = hxc_l_tmp_array_element_owner_n451;
            if (hxc_record_aadcc2cb_retain(&hxc_l_drop_hd060de421a4d) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_g_h93053433d5c1 = hxc_i32_add_wrapping(hxc_l_g_h93053433d5c1, 1);
            struct hxc_array_ref *hxc_l_tmp_load_result_n1342 = hxc_l_itemDrops;
            struct hxc_array_ref *hxc_l_tmp_call_result_n1344 = hxc_caxecraft_gameplay_ItemDrop_withDrop(hxc_l_tmp_load_result_n1342, hxc_l_drop_hd060de421a4d);
            if (hxc_array_ref_release(hxc_l_itemDrops) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_itemDrops = hxc_l_tmp_call_result_n1344;
            hxc_record_aadcc2cb_destroy(&hxc_l_drop_hd060de421a4d);
            hxc_array_7ef113d8_element_destroy(NULL, &hxc_l_tmp_array_element_owner_n451);
          }
          struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1345 = hxc_l_session;
          hxc_l_gc_roots[486] = (const void *)hxc_l_tmp_load_result_n1345;
          if (hxc_l_tmp_load_result_n1345 == NULL)
          {
            abort();
          }
          struct hxc_array_ref *hxc_l_tmp_instance_call_result_n1347 = hxc_caxecraft_domain_GameSession_settleGifts(hxc_l_tmp_load_result_n1345, hxc_l_itemDrops);
          if (hxc_array_ref_release(hxc_l_itemDrops) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_l_itemDrops = hxc_l_tmp_instance_call_result_n1347;
          struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1348 = hxc_l_session;
          hxc_l_gc_roots[487] = (const void *)hxc_l_tmp_load_result_n1348;
          double hxc_l_tmp_load_result_n1349 = hxc_l_lookX;
          double hxc_l_tmp_load_result_n1350 = hxc_l_lookZ;
          hxc_caxecraft_domain_GameSession_stepCompanion(hxc_l_tmp_load_result_n1348, hxc_l_tmp_load_result_n1349, hxc_l_tmp_load_result_n1350, hxc_l_workQueued);
          hxc_l_workQueued = false;
          hxc_l_flow = hxc_l_gameTick.hxc_flow;
          if (hxc_optional_34701df8_retain(&hxc_l_flow) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_l_flow.hxc_has_value)
          {
            enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n1354 = hxc_l_screen;
            bool hxc_l_tmp_short_circuit_result_n453 = hxc_l_tmp_load_result_n1354 == hxc_caxecraft_app_AppScreen_EditorTestPlay;
            if (hxc_l_tmp_load_result_n1354 == hxc_caxecraft_app_AppScreen_EditorTestPlay)
            {
              hxc_l_gc_roots[488] = (const void *)hxc_l_editorScreen;
              hxc_l_gc_roots[489] = (const void *)NULL;
              hxc_l_tmp_short_circuit_result_n453 = hxc_l_editorScreen != NULL;
            }
            if (hxc_l_tmp_short_circuit_result_n453)
            {
              struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n1358 = hxc_l_editorScreen;
              hxc_l_gc_roots[490] = (const void *)hxc_l_tmp_load_result_n1358;
              if (hxc_l_tmp_load_result_n1358 == NULL)
              {
                abort();
              }
              struct hxc_optional_caxecraft_scenario_FlowTickResult hxc_l_tmp_load_result_n1359 = hxc_l_flow;
              if (!hxc_l_tmp_load_result_n1359.hxc_has_value)
              {
                abort();
              }
              hxc_caxecraft_app_CaxecraftEditorScreen_observeFlowTrace(hxc_l_tmp_load_result_n1358, hxc_l_tmp_load_result_n1359.hxc_value.hxc_trace);
            }
            struct hxc_optional_caxecraft_scenario_FlowTickResult hxc_l_tmp_load_result_n1362 = hxc_l_flow;
            if (!hxc_l_tmp_load_result_n1362.hxc_has_value)
            {
              abort();
            }
            hxc_l_failure = hxc_l_tmp_load_result_n1362.hxc_value.hxc_failure;
            if (hxc_optional_6514a383_retain(&hxc_l_failure) != HXC_STATUS_OK)
            {
              abort();
            }
            if (hxc_l_failure.hxc_has_value)
            {
              struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_static_call_argument_0_n455 = hxc_l_levelProblems;
              struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_tmp_load_result_n1367 = hxc_l_failure;
              if (!hxc_l_tmp_load_result_n1367.hxc_has_value)
              {
                abort();
              }
              struct hxc_caxecraft_scenario_FlowFailure hxc_l_tmp_enum_payload_0_owner_n456 = hxc_l_tmp_load_result_n1367.hxc_value;
              if (hxc_record_74cb1b98_retain(&hxc_l_tmp_enum_payload_0_owner_n456) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_l_tmp_static_call_argument_1_owner_n457 = (struct hxc_caxecraft_app_LevelProblem){ .hxc_tag = hxc_caxecraft_app_LevelProblem_RulesStopped, .hxc_payload.hxc_RulesStopped.hxc_failure = hxc_l_tmp_enum_payload_0_owner_n456 };
              struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_n458 = hxc_l_tmp_static_call_argument_1_owner_n457;
              enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n1372 = hxc_l_screen;
              hxc_string hxc_l_tmp_conditional_managed_result_n459 = { 0 };
              if (hxc_l_tmp_load_result_n1372 == hxc_caxecraft_app_AppScreen_EditorTestPlay)
              {
                hxc_l_tmp_conditional_managed_result_n459 = (hxc_string){ (const uint8_t *)"editor Test Play", 16, true, NULL };
                if (hxc_string_retain(hxc_l_tmp_conditional_managed_result_n459) != HXC_STATUS_OK)
                {
                  abort();
                }
              }
              else
              {
                hxc_l_tmp_conditional_managed_result_n459 = hxc_l_levelLabel;
                if (hxc_string_retain(hxc_l_tmp_conditional_managed_result_n459) != HXC_STATUS_OK)
                {
                  abort();
                }
              }
              hxc_string hxc_l_tmp_conditional_managed_move_result_n1375 = hxc_l_tmp_conditional_managed_result_n459;
              hxc_l_tmp_static_call_argument_2_owner_n460 = hxc_l_tmp_conditional_managed_move_result_n1375;
              hxc_string hxc_l_tmp_static_call_argument_2_borrow_result_n1376 = hxc_l_tmp_static_call_argument_2_owner_n460;
              struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n1377 = hxc_l_uiCatalog;
              hxc_l_gc_roots[491] = (const void *)hxc_l_tmp_load_result_n1377;
              struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_static_call_argument_0_load_result_n1378 = hxc_l_tmp_static_call_argument_0_n455;
              hxc_caxecraft_app_CaxecraftApp_showLevelProblem(hxc_l_tmp_static_call_argument_0_load_result_n1378, hxc_l_tmp_static_call_argument_1_n458, hxc_l_tmp_static_call_argument_2_borrow_result_n1376, hxc_l_tmp_load_result_n1377);
              if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n460) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_enum_d1b7194a_destroy(&hxc_l_tmp_static_call_argument_1_owner_n457);
            }
            struct hxc_optional_caxecraft_scenario_FlowTickResult hxc_l_tmp_load_result_n1380 = hxc_l_flow;
            if (!hxc_l_tmp_load_result_n1380.hxc_has_value)
            {
              abort();
            }
            int32_t hxc_l_tmp_array_length_result_n1383;
            if (hxc_array_ref_length(hxc_l_tmp_load_result_n1380.hxc_value.hxc_diagnostics, &hxc_l_tmp_array_length_result_n1383) != HXC_STATUS_OK)
            {
              abort();
            }
            if (hxc_l_tmp_array_length_result_n1383 == 0)
            {
              int32_t hxc_l_g_hac3fa085d468 = 0;
              struct hxc_optional_caxecraft_scenario_FlowTickResult hxc_l_tmp_load_result_n1384 = hxc_l_flow;
              if (!hxc_l_tmp_load_result_n1384.hxc_has_value)
              {
                abort();
              }
              hxc_l_g1_hcba985d10133 = hxc_l_tmp_load_result_n1384.hxc_value.hxc_presentation;
              if (hxc_array_ref_retain(hxc_l_g1_hcba985d10133) != HXC_STATUS_OK)
              {
                abort();
              }
              while (1)
              {
                int32_t hxc_l_tmp_load_result_n1387 = hxc_l_g_hac3fa085d468;
                int32_t hxc_l_tmp_array_length_result_n1389;
                if (hxc_array_ref_length(hxc_l_g1_hcba985d10133, &hxc_l_tmp_array_length_result_n1389) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (!(hxc_l_tmp_load_result_n1387 < hxc_l_tmp_array_length_result_n1389))
                {
                  break;
                }
                struct hxc_array_ref *hxc_l_tmp_load_result_n1390 = hxc_l_g1_hcba985d10133;
                struct hxc_caxecraft_scenario_FlowPresentationEvent hxc_l_tmp_array_get_result_n1392;
                if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n1390, (size_t)hxc_l_g_hac3fa085d468, &hxc_l_tmp_array_get_result_n1392) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_l_tmp_array_element_owner_n464 = hxc_l_tmp_array_get_result_n1392;
                hxc_l_event_h637f802f2be1 = hxc_l_tmp_array_element_owner_n464;
                if (hxc_enum_147eda7c_retain(&hxc_l_event_h637f802f2be1) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_l_g_hac3fa085d468 = hxc_i32_add_wrapping(hxc_l_g_hac3fa085d468, 1);
                switch (hxc_l_event_h637f802f2be1.hxc_tag) {
                  case hxc_caxecraft_scenario_FlowPresentationEvent_DialogueRequested:
                    {
                      if (hxc_l_event_h637f802f2be1.hxc_tag != hxc_caxecraft_scenario_FlowPresentationEvent_DialogueRequested)
                      {
                        abort();
                      }
                      hxc_string hxc_l_tmp_enum_payload_project_n1397 = hxc_l_event_h637f802f2be1.hxc_payload.hxc_DialogueRequested.hxc_id;
                      hxc_l_id_h61895ee9706c = hxc_l_tmp_enum_payload_project_n1397;
                      if (hxc_string_retain(hxc_l_id_h61895ee9706c) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      if (!hxc_l_conversation.hxc_has_value)
                      {
                        hxc_string hxc_l_tmp_string_assignment_replacement_owner_n466 = hxc_l_id_h61895ee9706c;
                        if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n466) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n1400 = hxc_l_tmp_string_assignment_replacement_owner_n466;
                        if (hxc_string_release(&hxc_l_activeDialogue) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        hxc_l_activeDialogue = hxc_l_tmp_string_assignment_replacement_owned_load_result_n1400;
                        struct hxc_caxecraft_app_ConversationState hxc_l_tmp_call_result_n1401 = hxc_caxecraft_app_ConversationFlow_beginConversation();
                        hxc_l_conversation = (struct hxc_optional_caxecraft_app_ConversationState){ .hxc_has_value = true, .hxc_value = hxc_l_tmp_call_result_n1401 };
                      }
                      else
                      {
                        struct hxc_array_ref *hxc_l_tmp_load_result_n1403 = hxc_l_waitingTalks;
                        bool hxc_l_tmp_call_result_n1405 = hxc_caxecraft_app_ConversationFlow_queueTalk(hxc_l_tmp_load_result_n1403, hxc_l_id_h61895ee9706c);
                        if (!hxc_l_tmp_call_result_n1405)
                        {
                          hxc_string hxc_l_tmp_string_concat_result_n1407 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                          if (hxc_string_concat_ref((hxc_string){ (const uint8_t *)"caxecraft: too many talks at once; ", 35, true, NULL }, hxc_l_id_h61895ee9706c, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n1407) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_l_tmp_string_concat_left_owner_n467 = hxc_l_tmp_string_concat_result_n1407;
                          hxc_string hxc_l_tmp_string_concat_result_n1409 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                          if (hxc_string_concat_ref(hxc_l_tmp_string_concat_left_owner_n467, (hxc_string){ (const uint8_t *)" is not shown", 13, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n1409) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_l_tmp_sys_println_string_argument_owner_n468 = hxc_l_tmp_string_concat_result_n1409;
                          if (hxc_io_println(hxc_l_tmp_sys_println_string_argument_owner_n468) != HXC_STATUS_OK)
                          {
                            if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n468) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n467) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            if (hxc_string_release(&hxc_l_id_h61895ee9706c) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            hxc_enum_147eda7c_destroy(&hxc_l_event_h637f802f2be1);
                            hxc_array_ce94fc36_element_destroy(NULL, &hxc_l_tmp_array_element_owner_n464);
                            if (hxc_array_ref_release(hxc_l_g1_hcba985d10133) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            hxc_optional_6514a383_destroy(&hxc_l_failure);
                            hxc_optional_34701df8_destroy(&hxc_l_flow);
                            if (hxc_array_ref_release(hxc_l_g1_h54ce03870f48) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            hxc_record_e2727b0d_destroy(&hxc_l_gameTick);
                            hxc_record_db16878f_destroy(&hxc_l_tmp_instance_call_argument_0_owner_n446);
                            hxc_enum_59188943_destroy(&hxc_l_editorActionForFrame);
                            hxc_record_afcab840_destroy(&hxc_l_initialView);
                            if (hxc_string_release(&hxc_l_tmp_object_storage_n151.hxc_answer) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            hxc_optional_ec65b701_destroy(&hxc_l_tmp_object_storage_n149.hxc_shown);
                            hxc_record_c4001759_destroy(&hxc_l_adventureStart);
                            hxc_record_c4001759_destroy(&hxc_l_presentStart);
                            hxc_record_afcab840_destroy(&hxc_l_tmp_static_call_argument_0_owner_n102);
                            if (hxc_array_ref_release(hxc_l_itemDrops) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            if (hxc_array_ref_release(hxc_l_enemies) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            hxc_enum_e13ea882_destroy(&hxc_l_tmp_static_call_argument_0_owner_n97);
                            if (hxc_string_release(&hxc_l_currentObjectiveId) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            if (hxc_string_release(&hxc_l_latestJournalId) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            if (hxc_array_ref_release(hxc_l_waitingTalks) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            if (hxc_string_release(&hxc_l_activeDialogue) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            hxc_record_87f21908_destroy(&hxc_l_inventory);
                            if (hxc_array_ref_release(hxc_l_tmp_object_storage_n86.hxc_stateStartTicks) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            if (hxc_array_ref_release(hxc_l_tmp_object_storage_n86.hxc_stateIds) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            if (hxc_array_ref_release(hxc_l_tmp_object_storage_n86.hxc_objectIds) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            hxc_record_afcab840_destroy(&hxc_l_initialPresentation);
                            if (hxc_array_ref_release(hxc_l_initialEnemies) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            if (hxc_array_ref_release(hxc_l_initialActorPhases) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            hxc_record_f6127605_destroy(&hxc_l_receipt);
                            if (hxc_string_release(&hxc_l_levelLabel) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            hxc_enum_4b68fff2_destroy(&hxc_l_g_h9bff203efd84);
                            if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            hxc_optional_8b5f84c1_destroy(&hxc_l_activeEditorTestPlay);
                            hxc_record_f6127605_destroy(&hxc_l_tmp_record_field_logicalPath_receiver_owner_n16);
                            hxc_enum_fcb4401b_destroy(&hxc_l_g_h14daa0fd57c5);
                            if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            abort();
                          }
                          if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n468) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n467) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                        }
                      }
                      if (hxc_string_release(&hxc_l_id_h61895ee9706c) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      break;
                    }
                  case hxc_caxecraft_scenario_FlowPresentationEvent_JournalAdded:
                    {
                      if (hxc_l_event_h637f802f2be1.hxc_tag != hxc_caxecraft_scenario_FlowPresentationEvent_JournalAdded)
                      {
                        abort();
                      }
                      hxc_string hxc_l_tmp_enum_payload_project_n1412 = hxc_l_event_h637f802f2be1.hxc_payload.hxc_JournalAdded.hxc_id;
                      hxc_l_id_hed13a2e19e9b = hxc_l_tmp_enum_payload_project_n1412;
                      if (hxc_string_retain(hxc_l_id_hed13a2e19e9b) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_string hxc_l_tmp_string_assignment_replacement_owner_n470 = hxc_l_id_hed13a2e19e9b;
                      if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n470) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n1414 = hxc_l_tmp_string_assignment_replacement_owner_n470;
                      if (hxc_string_release(&hxc_l_latestJournalId) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_l_latestJournalId = hxc_l_tmp_string_assignment_replacement_owned_load_result_n1414;
                      if (hxc_string_release(&hxc_l_id_hed13a2e19e9b) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      break;
                    }
                  case hxc_caxecraft_scenario_FlowPresentationEvent_ObjectiveChanged:
                    {
                      if (hxc_l_event_h637f802f2be1.hxc_tag != hxc_caxecraft_scenario_FlowPresentationEvent_ObjectiveChanged)
                      {
                        abort();
                      }
                      enum hxc_caxecraft_scenario_ObjectiveState hxc_l_tmp_enum_payload_project_n1416 = hxc_l_event_h637f802f2be1.hxc_payload.hxc_ObjectiveChanged.hxc_value;
                      if (hxc_l_tmp_enum_payload_project_n1416 == hxc_caxecraft_scenario_ObjectiveState_Complete)
                      {
                        struct hxc_caxecraft_audio_GameAudio *hxc_l_tmp_load_result_n1417 = hxc_l_audio;
                        hxc_l_gc_roots[493] = (const void *)hxc_l_tmp_load_result_n1417;
                        if (hxc_l_tmp_load_result_n1417 == NULL)
                        {
                          abort();
                        }
                        hxc_caxecraft_audio_GameAudio_play(hxc_l_tmp_load_result_n1417, (hxc_string){ (const uint8_t *)"goal", 4, true, NULL });
                        struct hxc_caxecraft_app_ShortSigns *hxc_l_tmp_load_result_n1418 = hxc_l_shortSigns;
                        if (hxc_l_tmp_load_result_n1418 == NULL)
                        {
                          abort();
                        }
                        hxc_caxecraft_app_ShortSigns_goalReached(hxc_l_tmp_load_result_n1418);
                      }
                      break;
                    }
                  case hxc_caxecraft_scenario_FlowPresentationEvent_EffectRequested:
                    {
                      if (hxc_l_event_h637f802f2be1.hxc_tag != hxc_caxecraft_scenario_FlowPresentationEvent_EffectRequested)
                      {
                        abort();
                      }
                      hxc_string hxc_l_tmp_enum_payload_project_n1420 = hxc_l_event_h637f802f2be1.hxc_payload.hxc_EffectRequested.hxc_effect;
                      hxc_l_effect = hxc_l_tmp_enum_payload_project_n1420;
                      if (hxc_string_retain(hxc_l_effect) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      struct hxc_caxecraft_audio_GameAudio *hxc_l_tmp_load_result_n1421 = hxc_l_audio;
                      hxc_l_gc_roots[492] = (const void *)hxc_l_tmp_load_result_n1421;
                      if (hxc_l_tmp_load_result_n1421 == NULL)
                      {
                        abort();
                      }
                      hxc_caxecraft_audio_GameAudio_playEffect(hxc_l_tmp_load_result_n1421, hxc_l_effect);
                      if (hxc_string_release(&hxc_l_effect) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      break;
                    }
                  default:
                    {
                      break;
                    }
                }
                hxc_enum_147eda7c_destroy(&hxc_l_event_h637f802f2be1);
                hxc_array_ce94fc36_element_destroy(NULL, &hxc_l_tmp_array_element_owner_n464);
              }
              bool hxc_l_tmp_string_null_equality_result_n472 = hxc_l_gameTick.hxc_exitRequest.data == NULL;
              bool hxc_l_tmp_string_null_equality_result_result_n1424 = hxc_l_tmp_string_null_equality_result_n472;
              bool hxc_l_tmp_short_circuit_result_n473 = hxc_l_tmp_string_null_equality_result_result_n1424;
              if (hxc_l_tmp_string_null_equality_result_result_n1424)
              {
                struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1425 = hxc_l_session;
                hxc_l_gc_roots[494] = (const void *)hxc_l_tmp_load_result_n1425;
                if (hxc_l_tmp_load_result_n1425 == NULL)
                {
                  abort();
                }
                bool hxc_l_tmp_instance_call_result_n1426 = hxc_caxecraft_domain_GameSession_exitWaitsForTalk(hxc_l_tmp_load_result_n1425);
                hxc_l_tmp_short_circuit_result_n473 = !hxc_l_tmp_instance_call_result_n1426;
              }
              if (hxc_l_tmp_short_circuit_result_n473)
              {
                struct hxc_optional_caxecraft_scenario_FlowTickResult hxc_l_tmp_load_result_n1428 = hxc_l_flow;
                if (!hxc_l_tmp_load_result_n1428.hxc_has_value)
                {
                  abort();
                }
                hxc_string hxc_l_tmp_string_assignment_replacement_owner_n474 = hxc_l_tmp_load_result_n1428.hxc_value.hxc_activeObjective;
                if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n474) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n1431 = hxc_l_tmp_string_assignment_replacement_owner_n474;
                if (hxc_string_release(&hxc_l_currentObjectiveId) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_l_currentObjectiveId = hxc_l_tmp_string_assignment_replacement_owned_load_result_n1431;
              }
              if (hxc_array_ref_release(hxc_l_g1_hcba985d10133) != HXC_STATUS_OK)
              {
                abort();
              }
            }
            hxc_optional_6514a383_destroy(&hxc_l_failure);
          }
          hxc_l_exit = hxc_l_gameTick.hxc_exitRequest;
          if (hxc_string_retain(hxc_l_exit) != HXC_STATUS_OK)
          {
            abort();
          }
          bool hxc_l_tmp_string_null_equality_result_n476 = hxc_l_exit.data != NULL;
          if (hxc_l_tmp_string_null_equality_result_n476)
          {
            if (hxc_l_screen == hxc_caxecraft_app_AppScreen_EditorTestPlay)
            {
              struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n1437 = hxc_l_levelProblems;
              hxc_string hxc_l_tmp_enum_payload_0_owner_n477 = hxc_l_exit;
              if (hxc_string_retain(hxc_l_tmp_enum_payload_0_owner_n477) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_l_tmp_static_call_argument_1_owner_n478 = (struct hxc_caxecraft_app_LevelProblem){ .hxc_tag = hxc_caxecraft_app_LevelProblem_ExitInTestPlay, .hxc_payload.hxc_ExitInTestPlay.hxc_exit = hxc_l_tmp_enum_payload_0_owner_n477 };
              struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_borrow_result_n1441 = hxc_l_tmp_static_call_argument_1_owner_n478;
              hxc_l_gc_roots[495] = (const void *)hxc_l_uiCatalog;
              hxc_caxecraft_app_CaxecraftApp_showLevelProblem(hxc_l_tmp_load_result_n1437, hxc_l_tmp_static_call_argument_1_borrow_result_n1441, (hxc_string){ (const uint8_t *)"editor Test Play", 16, true, NULL }, hxc_l_uiCatalog);
              hxc_enum_d1b7194a_destroy(&hxc_l_tmp_static_call_argument_1_owner_n478);
            }
            else
            {
              if (hxc_l_selectedMode != 1)
              {
                struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1444 = hxc_l_session;
                hxc_l_gc_roots[496] = (const void *)hxc_l_tmp_load_result_n1444;
                if (hxc_l_tmp_load_result_n1444 == NULL)
                {
                  abort();
                }
                hxc_caxecraft_domain_GameSession_keepExitOpen(hxc_l_tmp_load_result_n1444);
                struct hxc_caxecraft_app_ShortSigns *hxc_l_tmp_load_result_n1445 = hxc_l_shortSigns;
                if (hxc_l_tmp_load_result_n1445 == NULL)
                {
                  abort();
                }
                hxc_caxecraft_app_ShortSigns_exitStaysClosed(hxc_l_tmp_load_result_n1445);
              }
              else
              {
                bool hxc_l_tmp_call_result_n1447 = hxc_caxecraft_app_AppScreen_acceptsCampaignExit(hxc_l_screen);
                if (!hxc_l_tmp_call_result_n1447)
                {
                  hxc_string hxc_l_tmp_string_concat_result_n1449 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                  if (hxc_string_concat_ref((hxc_string){ (const uint8_t *)"caxecraft: ignored campaign exit outside active Adventure play: ", 64, true, NULL }, hxc_l_exit, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n1449) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_l_tmp_sys_println_string_argument_owner_n479 = hxc_l_tmp_string_concat_result_n1449;
                  if (hxc_io_println(hxc_l_tmp_sys_println_string_argument_owner_n479) != HXC_STATUS_OK)
                  {
                    if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n479) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    if (hxc_string_release(&hxc_l_exit) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_optional_34701df8_destroy(&hxc_l_flow);
                    if (hxc_array_ref_release(hxc_l_g1_h54ce03870f48) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_record_e2727b0d_destroy(&hxc_l_gameTick);
                    hxc_record_db16878f_destroy(&hxc_l_tmp_instance_call_argument_0_owner_n446);
                    hxc_enum_59188943_destroy(&hxc_l_editorActionForFrame);
                    hxc_record_afcab840_destroy(&hxc_l_initialView);
                    if (hxc_string_release(&hxc_l_tmp_object_storage_n151.hxc_answer) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_optional_ec65b701_destroy(&hxc_l_tmp_object_storage_n149.hxc_shown);
                    hxc_record_c4001759_destroy(&hxc_l_adventureStart);
                    hxc_record_c4001759_destroy(&hxc_l_presentStart);
                    hxc_record_afcab840_destroy(&hxc_l_tmp_static_call_argument_0_owner_n102);
                    if (hxc_array_ref_release(hxc_l_itemDrops) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    if (hxc_array_ref_release(hxc_l_enemies) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_enum_e13ea882_destroy(&hxc_l_tmp_static_call_argument_0_owner_n97);
                    if (hxc_string_release(&hxc_l_currentObjectiveId) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    if (hxc_string_release(&hxc_l_latestJournalId) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    if (hxc_array_ref_release(hxc_l_waitingTalks) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    if (hxc_string_release(&hxc_l_activeDialogue) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_record_87f21908_destroy(&hxc_l_inventory);
                    if (hxc_array_ref_release(hxc_l_tmp_object_storage_n86.hxc_stateStartTicks) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    if (hxc_array_ref_release(hxc_l_tmp_object_storage_n86.hxc_stateIds) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    if (hxc_array_ref_release(hxc_l_tmp_object_storage_n86.hxc_objectIds) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_record_afcab840_destroy(&hxc_l_initialPresentation);
                    if (hxc_array_ref_release(hxc_l_initialEnemies) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    if (hxc_array_ref_release(hxc_l_initialActorPhases) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_record_f6127605_destroy(&hxc_l_receipt);
                    if (hxc_string_release(&hxc_l_levelLabel) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_enum_4b68fff2_destroy(&hxc_l_g_h9bff203efd84);
                    if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_optional_8b5f84c1_destroy(&hxc_l_activeEditorTestPlay);
                    hxc_record_f6127605_destroy(&hxc_l_tmp_record_field_logicalPath_receiver_owner_n16);
                    hxc_enum_fcb4401b_destroy(&hxc_l_g_h14daa0fd57c5);
                    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    abort();
                  }
                  if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n479) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                }
                else
                {
                  struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n1451 = hxc_l_campaign;
                  hxc_l_gc_roots[497] = (const void *)hxc_l_tmp_load_result_n1451;
                  struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n1452 = hxc_l_campaignLevel;
                  hxc_l_gc_roots[498] = (const void *)hxc_l_tmp_load_result_n1452;
                  struct hxc_caxecraft_app_CampaignExitResolution hxc_l_tmp_call_result_n1454 = hxc_caxecraft_app_LevelProblem_resolveCampaignExit(hxc_l_tmp_load_result_n1451, hxc_l_tmp_load_result_n1452, hxc_l_exit);
                  hxc_l_gc_roots[499] = hxc_l_tmp_call_result_n1454.hxc_tag == hxc_caxecraft_app_CampaignExitResolution_ExitLeadsTo ? (const void *)hxc_l_tmp_call_result_n1454.hxc_payload.hxc_ExitLeadsTo.hxc_transition : NULL;
                  hxc_l_gc_roots[500] = hxc_l_tmp_call_result_n1454.hxc_tag == hxc_caxecraft_app_CampaignExitResolution_ExitLeadsTo ? (const void *)hxc_l_tmp_call_result_n1454.hxc_payload.hxc_ExitLeadsTo.hxc_level : NULL;
                  hxc_l_g_h364937db2be8 = hxc_l_tmp_call_result_n1454;
                  hxc_l_gc_roots[501] = hxc_l_g_h364937db2be8.hxc_tag == hxc_caxecraft_app_CampaignExitResolution_ExitLeadsTo ? (const void *)hxc_l_g_h364937db2be8.hxc_payload.hxc_ExitLeadsTo.hxc_transition : NULL;
                  hxc_l_gc_roots[502] = hxc_l_g_h364937db2be8.hxc_tag == hxc_caxecraft_app_CampaignExitResolution_ExitLeadsTo ? (const void *)hxc_l_g_h364937db2be8.hxc_payload.hxc_ExitLeadsTo.hxc_level : NULL;
                  switch (hxc_l_g_h364937db2be8.hxc_tag) {
                    case hxc_caxecraft_app_CampaignExitResolution_ExitLeadsTo:
                      {
                        hxc_l_gc_roots[503] = hxc_l_g_h364937db2be8.hxc_tag == hxc_caxecraft_app_CampaignExitResolution_ExitLeadsTo ? (const void *)hxc_l_g_h364937db2be8.hxc_payload.hxc_ExitLeadsTo.hxc_transition : NULL;
                        hxc_l_gc_roots[504] = hxc_l_g_h364937db2be8.hxc_tag == hxc_caxecraft_app_CampaignExitResolution_ExitLeadsTo ? (const void *)hxc_l_g_h364937db2be8.hxc_payload.hxc_ExitLeadsTo.hxc_level : NULL;
                        if (hxc_l_g_h364937db2be8.hxc_tag != hxc_caxecraft_app_CampaignExitResolution_ExitLeadsTo)
                        {
                          abort();
                        }
                        struct hxc_caxecraft_content_CampaignTransition *hxc_l_tmp_enum_payload_project_n1457 = hxc_l_g_h364937db2be8.hxc_payload.hxc_ExitLeadsTo.hxc_transition;
                        hxc_l_gc_roots[505] = (const void *)hxc_l_tmp_enum_payload_project_n1457;
                        struct hxc_caxecraft_content_CampaignTransition *hxc_l_transition_hf476d50b3e60 = hxc_l_tmp_enum_payload_project_n1457;
                        hxc_l_gc_roots[506] = hxc_l_g_h364937db2be8.hxc_tag == hxc_caxecraft_app_CampaignExitResolution_ExitLeadsTo ? (const void *)hxc_l_g_h364937db2be8.hxc_payload.hxc_ExitLeadsTo.hxc_transition : NULL;
                        hxc_l_gc_roots[507] = hxc_l_g_h364937db2be8.hxc_tag == hxc_caxecraft_app_CampaignExitResolution_ExitLeadsTo ? (const void *)hxc_l_g_h364937db2be8.hxc_payload.hxc_ExitLeadsTo.hxc_level : NULL;
                        if (hxc_l_g_h364937db2be8.hxc_tag != hxc_caxecraft_app_CampaignExitResolution_ExitLeadsTo)
                        {
                          abort();
                        }
                        struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_enum_payload_project_n1459 = hxc_l_g_h364937db2be8.hxc_payload.hxc_ExitLeadsTo.hxc_level;
                        hxc_l_gc_roots[508] = (const void *)hxc_l_tmp_enum_payload_project_n1459;
                        struct hxc_caxecraft_content_CampaignLevel *hxc_l_nextLevel = hxc_l_tmp_enum_payload_project_n1459;
                        hxc_l_gc_roots[509] = (const void *)hxc_l_preparedPortal;
                        struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_portal_h1525484911e7 = hxc_l_preparedPortal;
                        struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_tmp_load_result_n1461 = hxc_l_portal_h1525484911e7;
                        hxc_l_gc_roots[510] = (const void *)hxc_l_tmp_load_result_n1461;
                        hxc_l_gc_roots[511] = (const void *)NULL;
                        bool hxc_l_tmp_short_circuit_result_n484 = hxc_l_tmp_load_result_n1461 != NULL;
                        if (hxc_l_tmp_load_result_n1461 != NULL)
                        {
                          hxc_l_gc_roots[516] = (const void *)hxc_l_portal_h1525484911e7;
                          struct hxc_caxecraft_content_CampaignTransition *hxc_l_tmp_class_field_load_result_n1463 = (*hxc_l_portal_h1525484911e7).hxc_transitionValue;
                          hxc_l_gc_roots[517] = (const void *)hxc_l_tmp_class_field_load_result_n1463;
                          if (hxc_l_tmp_class_field_load_result_n1463 == NULL)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_class_field_load_result_n1464 = (*hxc_l_tmp_class_field_load_result_n1463).hxc_exit;
                          struct hxc_caxecraft_content_CampaignTransition *hxc_l_tmp_load_result_n1465 = hxc_l_transition_hf476d50b3e60;
                          hxc_l_gc_roots[518] = (const void *)hxc_l_tmp_load_result_n1465;
                          if (hxc_l_tmp_load_result_n1465 == NULL)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_class_field_load_result_n1466 = (*hxc_l_tmp_load_result_n1465).hxc_exit;
                          bool hxc_l_tmp_string_equality_result_n485 = hxc_l_tmp_class_field_load_result_n1464.data == NULL || hxc_l_tmp_class_field_load_result_n1466.data == NULL ? hxc_l_tmp_class_field_load_result_n1464.data == hxc_l_tmp_class_field_load_result_n1466.data : hxc_l_tmp_class_field_load_result_n1464.byte_length == hxc_l_tmp_class_field_load_result_n1466.byte_length && (hxc_l_tmp_class_field_load_result_n1464.byte_length == 0 || memcmp(hxc_l_tmp_class_field_load_result_n1464.data, hxc_l_tmp_class_field_load_result_n1466.data, hxc_l_tmp_class_field_load_result_n1464.byte_length) == 0);
                          bool hxc_l_tmp_string_equality_result_result_n1468 = hxc_l_tmp_string_equality_result_n485;
                          bool hxc_l_tmp_short_circuit_result_n486 = hxc_l_tmp_string_equality_result_result_n1468;
                          if (hxc_l_tmp_string_equality_result_result_n1468)
                          {
                            hxc_l_gc_roots[519] = (const void *)hxc_l_portal_h1525484911e7;
                            struct hxc_caxecraft_content_CampaignTransition *hxc_l_tmp_class_field_load_result_n1470 = (*hxc_l_portal_h1525484911e7).hxc_transitionValue;
                            hxc_l_gc_roots[520] = (const void *)hxc_l_tmp_class_field_load_result_n1470;
                            if (hxc_l_tmp_class_field_load_result_n1470 == NULL)
                            {
                              abort();
                            }
                            hxc_string hxc_l_tmp_class_field_load_result_n1471 = (*hxc_l_tmp_class_field_load_result_n1470).hxc_sourceLevel;
                            struct hxc_caxecraft_content_CampaignTransition *hxc_l_tmp_load_result_n1472 = hxc_l_transition_hf476d50b3e60;
                            hxc_l_gc_roots[521] = (const void *)hxc_l_tmp_load_result_n1472;
                            if (hxc_l_tmp_load_result_n1472 == NULL)
                            {
                              abort();
                            }
                            hxc_string hxc_l_tmp_class_field_load_result_n1473 = (*hxc_l_tmp_load_result_n1472).hxc_sourceLevel;
                            bool hxc_l_tmp_string_equality_result_n487 = hxc_l_tmp_class_field_load_result_n1471.data == NULL || hxc_l_tmp_class_field_load_result_n1473.data == NULL ? hxc_l_tmp_class_field_load_result_n1471.data == hxc_l_tmp_class_field_load_result_n1473.data : hxc_l_tmp_class_field_load_result_n1471.byte_length == hxc_l_tmp_class_field_load_result_n1473.byte_length && (hxc_l_tmp_class_field_load_result_n1471.byte_length == 0 || memcmp(hxc_l_tmp_class_field_load_result_n1471.data, hxc_l_tmp_class_field_load_result_n1473.data, hxc_l_tmp_class_field_load_result_n1471.byte_length) == 0);
                            hxc_l_tmp_short_circuit_result_n486 = hxc_l_tmp_string_equality_result_n487;
                          }
                          bool hxc_l_tmp_short_circuit_load_result_n1476 = hxc_l_tmp_short_circuit_result_n486;
                          bool hxc_l_tmp_short_circuit_result_n488 = hxc_l_tmp_short_circuit_load_result_n1476;
                          if (hxc_l_tmp_short_circuit_load_result_n1476)
                          {
                            hxc_l_gc_roots[522] = (const void *)hxc_l_portal_h1525484911e7;
                            struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_class_field_load_result_n1478 = (*hxc_l_portal_h1525484911e7).hxc_destinationValue;
                            hxc_l_gc_roots[523] = (const void *)hxc_l_tmp_class_field_load_result_n1478;
                            if (hxc_l_tmp_class_field_load_result_n1478 == NULL)
                            {
                              abort();
                            }
                            hxc_string hxc_l_tmp_class_field_load_result_n1479 = (*hxc_l_tmp_class_field_load_result_n1478).hxc_id;
                            struct hxc_caxecraft_content_CampaignTransition *hxc_l_tmp_load_result_n1480 = hxc_l_transition_hf476d50b3e60;
                            hxc_l_gc_roots[524] = (const void *)hxc_l_tmp_load_result_n1480;
                            if (hxc_l_tmp_load_result_n1480 == NULL)
                            {
                              abort();
                            }
                            hxc_string hxc_l_tmp_class_field_load_result_n1481 = (*hxc_l_tmp_load_result_n1480).hxc_destinationLevel;
                            bool hxc_l_tmp_string_equality_result_n489 = hxc_l_tmp_class_field_load_result_n1479.data == NULL || hxc_l_tmp_class_field_load_result_n1481.data == NULL ? hxc_l_tmp_class_field_load_result_n1479.data == hxc_l_tmp_class_field_load_result_n1481.data : hxc_l_tmp_class_field_load_result_n1479.byte_length == hxc_l_tmp_class_field_load_result_n1481.byte_length && (hxc_l_tmp_class_field_load_result_n1479.byte_length == 0 || memcmp(hxc_l_tmp_class_field_load_result_n1479.data, hxc_l_tmp_class_field_load_result_n1481.data, hxc_l_tmp_class_field_load_result_n1479.byte_length) == 0);
                            hxc_l_tmp_short_circuit_result_n488 = hxc_l_tmp_string_equality_result_n489;
                          }
                          hxc_l_tmp_short_circuit_result_n484 = hxc_l_tmp_short_circuit_result_n488;
                        }
                        if (hxc_l_tmp_short_circuit_result_n484)
                        {
                          hxc_l_gc_roots[525] = (const void *)hxc_l_portal_h1525484911e7;
                          hxc_l_pendingCampaignPortal = hxc_l_portal_h1525484911e7;
                        }
                        else
                        {
                          hxc_l_gc_roots[526] = (const void *)hxc_l_nextLevel;
                          hxc_l_pendingCampaignLevel = hxc_l_nextLevel;
                          struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n1488 = hxc_l_nextLevel;
                          hxc_l_gc_roots[527] = (const void *)hxc_l_tmp_load_result_n1488;
                          if (hxc_l_tmp_load_result_n1488 == NULL)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_class_field_load_result_n1489 = (*hxc_l_tmp_load_result_n1488).hxc_id;
                          hxc_string hxc_l_tmp_string_assignment_replacement_owner_n490 = hxc_l_tmp_class_field_load_result_n1489;
                          if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n490) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n1490 = hxc_l_tmp_string_assignment_replacement_owner_n490;
                          if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_l_pendingCampaignLabel = hxc_l_tmp_string_assignment_replacement_owned_load_result_n1490;
                          hxc_l_loadingFramePresented = false;
                          enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n1492 = hxc_caxecraft_app_AppScreen_beginLoading(hxc_l_screen);
                          hxc_l_screen = hxc_l_tmp_call_result_n1492;
                          EnableCursor();
                        }
                        hxc_l_accumulator = 0.0;
                        hxc_l_jumpQueued = false;
                        break;
                      }
                    case hxc_caxecraft_app_CampaignExitResolution_ExitUnavailable:
                      {
                        hxc_l_gc_roots[512] = hxc_l_g_h364937db2be8.hxc_tag == hxc_caxecraft_app_CampaignExitResolution_ExitLeadsTo ? (const void *)hxc_l_g_h364937db2be8.hxc_payload.hxc_ExitLeadsTo.hxc_transition : NULL;
                        hxc_l_gc_roots[513] = hxc_l_g_h364937db2be8.hxc_tag == hxc_caxecraft_app_CampaignExitResolution_ExitLeadsTo ? (const void *)hxc_l_g_h364937db2be8.hxc_payload.hxc_ExitLeadsTo.hxc_level : NULL;
                        if (hxc_l_g_h364937db2be8.hxc_tag != hxc_caxecraft_app_CampaignExitResolution_ExitUnavailable)
                        {
                          abort();
                        }
                        hxc_string hxc_l_tmp_enum_payload_project_n1494 = hxc_l_g_h364937db2be8.hxc_payload.hxc_ExitUnavailable.hxc_detail;
                        hxc_l_detail = hxc_l_tmp_enum_payload_project_n1494;
                        if (hxc_string_retain(hxc_l_detail) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1495 = hxc_l_session;
                        hxc_l_gc_roots[514] = (const void *)hxc_l_tmp_load_result_n1495;
                        if (hxc_l_tmp_load_result_n1495 == NULL)
                        {
                          abort();
                        }
                        hxc_caxecraft_domain_GameSession_keepExitOpen(hxc_l_tmp_load_result_n1495);
                        struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n1496 = hxc_l_levelProblems;
                        hxc_string hxc_l_tmp_enum_payload_0_owner_n492 = hxc_l_detail;
                        if (hxc_string_retain(hxc_l_tmp_enum_payload_0_owner_n492) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        hxc_l_tmp_static_call_argument_1_owner_n493 = (struct hxc_caxecraft_app_LevelProblem){ .hxc_tag = hxc_caxecraft_app_LevelProblem_NextLevelUnavailable, .hxc_payload.hxc_NextLevelUnavailable.hxc_detail = hxc_l_tmp_enum_payload_0_owner_n492 };
                        struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_borrow_result_n1500 = hxc_l_tmp_static_call_argument_1_owner_n493;
                        hxc_string hxc_l_tmp_load_result_n1501 = hxc_l_levelLabel;
                        hxc_l_gc_roots[515] = (const void *)hxc_l_uiCatalog;
                        hxc_caxecraft_app_CaxecraftApp_showLevelProblem(hxc_l_tmp_load_result_n1496, hxc_l_tmp_static_call_argument_1_borrow_result_n1500, hxc_l_tmp_load_result_n1501, hxc_l_uiCatalog);
                        hxc_enum_d1b7194a_destroy(&hxc_l_tmp_static_call_argument_1_owner_n493);
                        if (hxc_string_release(&hxc_l_detail) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        break;
                      }
                    default:
                      {
                        abort();
                      }
                  }
                  hxc_enum_177414fb_destroy(&hxc_l_g_h364937db2be8);
                }
              }
            }
          }
          if (hxc_l_gameTick.hxc_committed)
          {
            struct hxc_caxecraft_app_MotionHistory hxc_l_tmp_load_result_n1504 = hxc_l_motionHistory;
            struct hxc_caxecraft_app_MotionHistory hxc_l_tmp_call_result_n1506 = hxc_caxecraft_app_MotionInterpolation_advance(hxc_l_tmp_load_result_n1504, hxc_l_character.hxc_body);
            hxc_l_motionHistory = hxc_l_tmp_call_result_n1506;
          }
          hxc_l_cameraWaterBlend = hxc_l_gameTick.hxc_immersion.hxc_cameraBlend;
          if (!hxc_l_gameTick.hxc_committed)
          {
            hxc_l_levelFault = true;
          }
          if (hxc_l_character.hxc_vitals.hxc_health > 0)
          {
            int32_t hxc_l_pickupIndex = 0;
            while (1)
            {
              int32_t hxc_l_tmp_load_result_n1510 = hxc_l_pickupIndex;
              struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1511 = hxc_l_levelView;
              hxc_l_gc_roots[528] = (const void *)hxc_l_tmp_load_result_n1511;
              if (hxc_l_tmp_load_result_n1511 == NULL)
              {
                abort();
              }
              struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n1512 = (*hxc_l_tmp_load_result_n1511).hxc_items;
              int32_t hxc_l_tmp_array_length_result_n1513;
              if (hxc_array_ref_length(hxc_l_tmp_class_field_load_result_n1512, &hxc_l_tmp_array_length_result_n1513) != HXC_STATUS_OK)
              {
                abort();
              }
              if (!(hxc_l_tmp_load_result_n1510 < hxc_l_tmp_array_length_result_n1513))
              {
                break;
              }
              struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1514 = hxc_l_levelView;
              hxc_l_gc_roots[529] = (const void *)hxc_l_tmp_load_result_n1514;
              if (hxc_l_tmp_load_result_n1514 == NULL)
              {
                abort();
              }
              struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n1515 = (*hxc_l_tmp_load_result_n1514).hxc_items;
              struct hxc_caxecraft_app_LoadedWorldItem hxc_l_tmp_array_get_result_n1517;
              if (hxc_array_ref_get_copy(hxc_l_tmp_class_field_load_result_n1515, (size_t)hxc_l_pickupIndex, &hxc_l_tmp_array_get_result_n1517) != HXC_STATUS_OK)
              {
                abort();
              }
              struct hxc_caxecraft_app_LoadedWorldItem hxc_l_loadedItem = hxc_l_tmp_array_get_result_n1517;
              struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1518 = hxc_l_session;
              hxc_l_gc_roots[530] = (const void *)hxc_l_tmp_load_result_n1518;
              if (hxc_l_tmp_load_result_n1518 == NULL)
              {
                abort();
              }
              bool hxc_l_tmp_instance_call_result_n1520 = hxc_caxecraft_domain_GameSession_authoredItemIsActive(hxc_l_tmp_load_result_n1518, hxc_l_pickupIndex);
              bool hxc_l_tmp_short_circuit_result_n496 = hxc_l_tmp_instance_call_result_n1520;
              if (hxc_l_tmp_instance_call_result_n1520)
              {
                double hxc_l_tmp_record_field_load_result_n1521 = hxc_l_character.hxc_body.hxc_x;
                double hxc_l_tmp_record_field_load_result_n1522 = hxc_l_character.hxc_body.hxc_y;
                double hxc_l_tmp_record_field_load_result_n1523 = hxc_l_character.hxc_body.hxc_z;
                int32_t hxc_l_tmp_record_field_load_result_n1524 = hxc_l_loadedItem.hxc_xMilli;
                int32_t hxc_l_tmp_record_field_load_result_n1525 = hxc_l_loadedItem.hxc_yMilli;
                bool hxc_l_tmp_call_result_n1527 = hxc_caxecraft_gameplay_WorldItemPickup_isInRange(hxc_l_tmp_record_field_load_result_n1521, hxc_l_tmp_record_field_load_result_n1522, hxc_l_tmp_record_field_load_result_n1523, hxc_l_tmp_record_field_load_result_n1524, hxc_l_tmp_record_field_load_result_n1525, hxc_l_loadedItem.hxc_zMilli);
                hxc_l_tmp_short_circuit_result_n496 = hxc_l_tmp_call_result_n1527;
              }
              if (hxc_l_tmp_short_circuit_result_n496)
              {
                struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1529 = hxc_l_session;
                hxc_l_gc_roots[531] = (const void *)hxc_l_tmp_load_result_n1529;
                struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1530 = hxc_l_levelView;
                hxc_l_gc_roots[532] = (const void *)hxc_l_tmp_load_result_n1530;
                struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n1531 = hxc_l_contentRegistry;
                hxc_l_gc_roots[533] = (const void *)hxc_l_tmp_load_result_n1531;
                struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_load_result_n1532 = hxc_l_inventory;
                struct hxc_caxecraft_app_PlacedPickup hxc_l_tmp_call_result_n1534 = hxc_caxecraft_app_PickupTarget_takePlaced(hxc_l_tmp_load_result_n1529, hxc_l_tmp_load_result_n1530, hxc_l_tmp_load_result_n1531, hxc_l_tmp_load_result_n1532, hxc_l_pickupIndex);
                hxc_l_g_h2775556a8fb9 = hxc_l_tmp_call_result_n1534;
                switch (hxc_l_g_h2775556a8fb9.hxc_tag) {
                  case hxc_caxecraft_app_PlacedPickup_Stored:
                    {
                      if (hxc_l_g_h2775556a8fb9.hxc_tag != hxc_caxecraft_app_PlacedPickup_Stored)
                      {
                        abort();
                      }
                      struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_enum_payload_project_n1537 = hxc_l_g_h2775556a8fb9.hxc_payload.hxc_Stored.hxc_updated;
                      hxc_l_updated_hc15ee89c42d9 = hxc_l_tmp_enum_payload_project_n1537;
                      if (hxc_record_87f21908_retain(&hxc_l_updated_hc15ee89c42d9) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owner_n499 = hxc_l_updated_hc15ee89c42d9;
                      if (hxc_record_87f21908_retain(&hxc_l_tmp_record_assignment_replacement_owner_n499) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owned_load_result_n1539 = hxc_l_tmp_record_assignment_replacement_owner_n499;
                      hxc_record_87f21908_destroy(&hxc_l_inventory);
                      hxc_l_inventory = hxc_l_tmp_record_assignment_replacement_owned_load_result_n1539;
                      hxc_l_pickupAmount = 0;
                      hxc_l_pickupFrames = 90;
                      struct hxc_caxecraft_audio_GameAudio *hxc_l_tmp_load_result_n1540 = hxc_l_audio;
                      hxc_l_gc_roots[534] = (const void *)hxc_l_tmp_load_result_n1540;
                      if (hxc_l_tmp_load_result_n1540 == NULL)
                      {
                        abort();
                      }
                      hxc_caxecraft_audio_GameAudio_play(hxc_l_tmp_load_result_n1540, (hxc_string){ (const uint8_t *)"pick-up", 7, true, NULL });
                      hxc_record_87f21908_destroy(&hxc_l_updated_hc15ee89c42d9);
                      break;
                    }
                  case hxc_caxecraft_app_PlacedPickup_Equipped:
                    {
                      if (hxc_l_g_h2775556a8fb9.hxc_tag != hxc_caxecraft_app_PlacedPickup_Equipped)
                      {
                        abort();
                      }
                      struct hxc_caxecraft_domain_Character hxc_l_tmp_enum_payload_project_n1542 = hxc_l_g_h2775556a8fb9.hxc_payload.hxc_Equipped.hxc_wearer;
                      struct hxc_caxecraft_domain_Character hxc_l_wearer_h3a2bdd1d0a3e = hxc_l_tmp_enum_payload_project_n1542;
                      hxc_l_character = hxc_l_wearer_h3a2bdd1d0a3e;
                      hxc_l_aquaticEquipmentFrames = 120;
                      struct hxc_caxecraft_audio_GameAudio *hxc_l_tmp_load_result_n1544 = hxc_l_audio;
                      hxc_l_gc_roots[535] = (const void *)hxc_l_tmp_load_result_n1544;
                      if (hxc_l_tmp_load_result_n1544 == NULL)
                      {
                        abort();
                      }
                      hxc_caxecraft_audio_GameAudio_play(hxc_l_tmp_load_result_n1544, (hxc_string){ (const uint8_t *)"pick-up", 7, true, NULL });
                      break;
                    }
                  case hxc_caxecraft_app_PlacedPickup_NoRoom:
                    {
                      break;
                    }
                  case hxc_caxecraft_app_PlacedPickup_EventRejected:
                    {
                      struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n1545 = hxc_l_levelProblems;
                      hxc_l_tmp_static_call_argument_1_owner_n501 = (struct hxc_caxecraft_app_LevelProblem){ .hxc_tag = hxc_caxecraft_app_LevelProblem_RulesBusy };
                      struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_borrow_result_n1547 = hxc_l_tmp_static_call_argument_1_owner_n501;
                      hxc_string hxc_l_tmp_load_result_n1548 = hxc_l_levelLabel;
                      hxc_l_gc_roots[536] = (const void *)hxc_l_uiCatalog;
                      hxc_caxecraft_app_CaxecraftApp_showLevelProblem(hxc_l_tmp_load_result_n1545, hxc_l_tmp_static_call_argument_1_borrow_result_n1547, hxc_l_tmp_load_result_n1548, hxc_l_uiCatalog);
                      hxc_enum_d1b7194a_destroy(&hxc_l_tmp_static_call_argument_1_owner_n501);
                      break;
                    }
                  default:
                    {
                      abort();
                    }
                }
                hxc_enum_4d46efbc_destroy(&hxc_l_g_h2775556a8fb9);
              }
              hxc_l_pickupIndex = hxc_i32_add_wrapping(hxc_l_pickupIndex, 1);
            }
          }
          if (hxc_l_selectedMode == 1)
          {
            if (hxc_l_character.hxc_vitals.hxc_health > 0)
            {
              struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1553 = hxc_l_session;
              hxc_l_gc_roots[537] = (const void *)hxc_l_tmp_load_result_n1553;
              if (hxc_l_tmp_load_result_n1553 == NULL)
              {
                abort();
              }
              int32_t hxc_l_tmp_record_field_load_result_n1554 = hxc_l_gameTick.hxc_tickIndex;
              struct hxc_caxecraft_domain_ActorControllerTickResult hxc_l_tmp_instance_call_result_n1556 = hxc_caxecraft_domain_GameSession_stepAuthoredActorControllers(hxc_l_tmp_load_result_n1553, hxc_l_tmp_record_field_load_result_n1554, hxc_l_damagePolicy);
              struct hxc_caxecraft_domain_ActorControllerTickResult hxc_l_actorTick = hxc_l_tmp_instance_call_result_n1556;
              switch (hxc_l_actorTick.hxc_status.hxc_tag) {
                case hxc_caxecraft_domain_ActorControllerTickStatus_ControllersAdvanced:
                  {
                    hxc_l_availableInteractionPrompt = hxc_caxecraft_app_InteractionPrompt_NoInteractionPrompt;
                    int32_t hxc_l_g_hd40af30bea2a = 0;
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1559 = hxc_l_session;
                    hxc_l_gc_roots[543] = (const void *)hxc_l_tmp_load_result_n1559;
                    if (hxc_l_tmp_load_result_n1559 == NULL)
                    {
                      abort();
                    }
                    struct hxc_array_ref *hxc_l_tmp_instance_call_result_n1560 = hxc_caxecraft_domain_GameSession_actorControllerEventSnapshots(hxc_l_tmp_load_result_n1559);
                    hxc_l_g1_had31b6e6d988 = hxc_l_tmp_instance_call_result_n1560;
                    while (1)
                    {
                      int32_t hxc_l_tmp_load_result_n1561 = hxc_l_g_hd40af30bea2a;
                      int32_t hxc_l_tmp_array_length_result_n1563;
                      if (hxc_array_ref_length(hxc_l_g1_had31b6e6d988, &hxc_l_tmp_array_length_result_n1563) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      if (!(hxc_l_tmp_load_result_n1561 < hxc_l_tmp_array_length_result_n1563))
                      {
                        break;
                      }
                      struct hxc_array_ref *hxc_l_tmp_load_result_n1564 = hxc_l_g1_had31b6e6d988;
                      struct hxc_caxecraft_domain_ActorControllerEvent hxc_l_tmp_array_get_result_n1566;
                      if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n1564, (size_t)hxc_l_g_hd40af30bea2a, &hxc_l_tmp_array_get_result_n1566) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_l_tmp_array_element_owner_n506 = hxc_l_tmp_array_get_result_n1566;
                      hxc_l_event_h592daabe8e8a = hxc_l_tmp_array_element_owner_n506;
                      if (hxc_enum_8b2a26b8_retain(&hxc_l_event_h592daabe8e8a) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_l_g_hd40af30bea2a = hxc_i32_add_wrapping(hxc_l_g_hd40af30bea2a, 1);
                      switch (hxc_l_event_h592daabe8e8a.hxc_tag) {
                        case hxc_caxecraft_domain_ActorControllerEvent_NoControllerEvent:
                          {
                            break;
                          }
                        case hxc_caxecraft_domain_ActorControllerEvent_InteractionAvailable:
                          {
                            if (hxc_l_event_h592daabe8e8a.hxc_tag != hxc_caxecraft_domain_ActorControllerEvent_InteractionAvailable)
                            {
                              abort();
                            }
                            int32_t hxc_l_tmp_enum_payload_project_n1571 = hxc_l_event_h592daabe8e8a.hxc_payload.hxc_InteractionAvailable.hxc_characterId;
                            int32_t hxc_l_source_h5e28f7f9d56c = hxc_l_tmp_enum_payload_project_n1571;
                            struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1572 = hxc_l_levelView;
                            hxc_l_gc_roots[544] = (const void *)hxc_l_tmp_load_result_n1572;
                            if (hxc_l_tmp_load_result_n1572 == NULL)
                            {
                              abort();
                            }
                            bool hxc_l_tmp_instance_call_result_n1574 = hxc_caxecraft_app_PlayableLevelView_hasDialogueActor(hxc_l_tmp_load_result_n1572, hxc_l_source_h5e28f7f9d56c);
                            if (hxc_l_tmp_instance_call_result_n1574)
                            {
                              hxc_l_availableInteractionPrompt = hxc_caxecraft_app_InteractionPrompt_TalkInteractionPrompt;
                            }
                            break;
                          }
                        case hxc_caxecraft_domain_ActorControllerEvent_LocalPlayerAttack:
                          {
                            break;
                          }
                        case hxc_caxecraft_domain_ActorControllerEvent_DropRequested:
                          {
                            if (hxc_l_event_h592daabe8e8a.hxc_tag != hxc_caxecraft_domain_ActorControllerEvent_DropRequested)
                            {
                              abort();
                            }
                            int32_t hxc_l_tmp_enum_payload_project_n1577 = hxc_l_event_h592daabe8e8a.hxc_payload.hxc_DropRequested.hxc_characterId;
                            int32_t hxc_l_source_h1901c73a5917 = hxc_l_tmp_enum_payload_project_n1577;
                            if (hxc_l_event_h592daabe8e8a.hxc_tag != hxc_caxecraft_domain_ActorControllerEvent_DropRequested)
                            {
                              abort();
                            }
                            hxc_string hxc_l_tmp_enum_payload_project_n1579 = hxc_l_event_h592daabe8e8a.hxc_payload.hxc_DropRequested.hxc_drop;
                            hxc_l_drop_ha0c58c15b3fc = hxc_l_tmp_enum_payload_project_n1579;
                            if (hxc_string_retain(hxc_l_drop_ha0c58c15b3fc) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n1580 = hxc_l_contentRegistry;
                            hxc_l_gc_roots[545] = (const void *)hxc_l_tmp_load_result_n1580;
                            if (hxc_l_tmp_load_result_n1580 == NULL)
                            {
                              abort();
                            }
                            struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_tmp_instance_call_result_n1582 = hxc_caxecraft_content_RuntimeContentRegistry_dropItemById(hxc_l_tmp_load_result_n1580, hxc_l_drop_ha0c58c15b3fc);
                            hxc_l_dropItem = hxc_l_tmp_instance_call_result_n1582;
                            struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n1583 = hxc_l_contentRegistry;
                            hxc_l_gc_roots[546] = (const void *)hxc_l_tmp_load_result_n1583;
                            int32_t hxc_l_tmp_instance_call_result_n1585 = hxc_caxecraft_content_RuntimeContentRegistry_dropQuantityById(hxc_l_tmp_load_result_n1583, hxc_l_drop_ha0c58c15b3fc);
                            int32_t hxc_l_quantity = hxc_l_tmp_instance_call_result_n1585;
                            struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1586 = hxc_l_session;
                            hxc_l_gc_roots[547] = (const void *)hxc_l_tmp_load_result_n1586;
                            if (hxc_l_tmp_load_result_n1586 == NULL)
                            {
                              abort();
                            }
                            struct hxc_caxecraft_domain_Character hxc_l_tmp_instance_call_result_n1588 = hxc_caxecraft_domain_GameSession_readCharacter(hxc_l_tmp_load_result_n1586, hxc_l_source_h1901c73a5917);
                            struct hxc_caxecraft_domain_Character hxc_l_defeatedActor = hxc_l_tmp_instance_call_result_n1588;
                            struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_tmp_load_result_n1589 = hxc_l_dropItem;
                            bool hxc_l_tmp_short_circuit_result_n513 = !hxc_l_tmp_load_result_n1589.hxc_has_value;
                            if (!!hxc_l_tmp_load_result_n1589.hxc_has_value)
                            {
                              hxc_l_tmp_short_circuit_result_n513 = hxc_l_quantity <= 0;
                            }
                            bool hxc_l_tmp_short_circuit_load_result_n1591 = hxc_l_tmp_short_circuit_result_n513;
                            bool hxc_l_tmp_short_circuit_result_n514 = hxc_l_tmp_short_circuit_load_result_n1591;
                            if (!hxc_l_tmp_short_circuit_load_result_n1591)
                            {
                              hxc_l_tmp_short_circuit_result_n514 = hxc_l_defeatedActor.hxc_id <= 0;
                            }
                            if (hxc_l_tmp_short_circuit_result_n514)
                            {
                              hxc_l_levelFault = true;
                            }
                            else
                            {
                              struct hxc_array_ref *hxc_l_tmp_load_result_n1594 = hxc_l_itemDrops;
                              struct hxc_caxecraft_domain_Character hxc_l_tmp_load_result_n1595 = hxc_l_defeatedActor;
                              struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_tmp_load_result_n1596 = hxc_l_dropItem;
                              if (!hxc_l_tmp_load_result_n1596.hxc_has_value)
                              {
                                abort();
                              }
                              struct hxc_caxecraft_gameplay_ItemDropState hxc_l_tmp_call_result_n1599 = hxc_caxecraft_gameplay_ItemDrop_fromDefeatedCharacter(hxc_l_tmp_load_result_n1595, hxc_l_tmp_load_result_n1596.hxc_value, hxc_l_quantity);
                              hxc_l_tmp_static_call_argument_1_owner_n515 = hxc_l_tmp_call_result_n1599;
                              struct hxc_array_ref *hxc_l_tmp_call_result_n1601 = hxc_caxecraft_gameplay_ItemDrop_withDrop(hxc_l_tmp_load_result_n1594, hxc_l_tmp_static_call_argument_1_owner_n515);
                              if (hxc_array_ref_release(hxc_l_itemDrops) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              hxc_l_itemDrops = hxc_l_tmp_call_result_n1601;
                              hxc_l_enemyDefeatedFrames = 120;
                              hxc_record_aadcc2cb_destroy(&hxc_l_tmp_static_call_argument_1_owner_n515);
                            }
                            hxc_optional_455d283d_destroy(&hxc_l_dropItem);
                            if (hxc_string_release(&hxc_l_drop_ha0c58c15b3fc) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            break;
                          }
                        default:
                          {
                            abort();
                          }
                      }
                      hxc_enum_8b2a26b8_destroy(&hxc_l_event_h592daabe8e8a);
                      hxc_array_43e9f8ca_element_destroy(NULL, &hxc_l_tmp_array_element_owner_n506);
                    }
                    if (hxc_array_ref_release(hxc_l_g1_had31b6e6d988) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    break;
                  }
                case hxc_caxecraft_domain_ActorControllerTickStatus_ControllerModelRejected:
                  {
                    hxc_l_levelFault = true;
                    break;
                  }
                case hxc_caxecraft_domain_ActorControllerTickStatus_ControlledCharacterMissing:
                  {
                    hxc_l_levelFault = true;
                    break;
                  }
                case hxc_caxecraft_domain_ActorControllerTickStatus_CharacterCommandRejected:
                  {
                    hxc_l_levelFault = true;
                    break;
                  }
                case hxc_caxecraft_domain_ActorControllerTickStatus_LocalAttackCommandRejected:
                  {
                    hxc_l_levelFault = true;
                    break;
                  }
                default:
                  {
                    abort();
                  }
              }
            }
            struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1602 = hxc_l_session;
            hxc_l_gc_roots[538] = (const void *)hxc_l_tmp_load_result_n1602;
            if (hxc_l_tmp_load_result_n1602 == NULL)
            {
              abort();
            }
            struct hxc_array_ref *hxc_l_tmp_instance_call_result_n1603 = hxc_caxecraft_domain_GameSession_actorControllerStateSnapshots(hxc_l_tmp_load_result_n1602);
            hxc_l_actorPhases = hxc_l_tmp_instance_call_result_n1603;
            struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1604 = hxc_l_session;
            hxc_l_gc_roots[539] = (const void *)hxc_l_tmp_load_result_n1604;
            struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1605 = hxc_l_levelView;
            hxc_l_gc_roots[540] = (const void *)hxc_l_tmp_load_result_n1605;
            struct hxc_array_ref *hxc_l_tmp_call_result_n1607 = hxc_caxecraft_app_EnemyRoster_observeEnemies(hxc_l_tmp_load_result_n1604, hxc_l_tmp_load_result_n1605, hxc_l_actorPhases);
            hxc_l_tickEnemies = hxc_l_tmp_call_result_n1607;
            struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1608 = hxc_l_session;
            hxc_l_gc_roots[541] = (const void *)hxc_l_tmp_load_result_n1608;
            struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1609 = hxc_l_levelView;
            hxc_l_gc_roots[542] = (const void *)hxc_l_tmp_load_result_n1609;
            bool hxc_l_tmp_call_result_n1611 = hxc_caxecraft_app_CaxecraftApp_dialogueActorsAreValid(hxc_l_tmp_load_result_n1608, hxc_l_tmp_load_result_n1609, hxc_l_actorPhases);
            bool hxc_l_tmp_short_circuit_result_n518 = !hxc_l_tmp_call_result_n1611;
            if (!!hxc_l_tmp_call_result_n1611)
            {
              bool hxc_l_tmp_array_reference_equality_result_n519 = hxc_l_tickEnemies == NULL;
              hxc_l_tmp_short_circuit_result_n518 = hxc_l_tmp_array_reference_equality_result_n519;
            }
            if (hxc_l_tmp_short_circuit_result_n518)
            {
              hxc_l_levelFault = true;
            }
            bool hxc_l_tmp_array_reference_equality_result_n520 = hxc_l_tickEnemies == NULL;
            bool hxc_l_tmp_array_reference_equality_result_result_n1616 = hxc_l_tmp_array_reference_equality_result_n520;
            struct hxc_array_ref *hxc_l_tmp_conditional_managed_result_n521 = { 0 };
            if (hxc_l_tmp_array_reference_equality_result_result_n1616)
            {
              struct hxc_array_ref *hxc_l_tmp_array_create_result_n1617 = NULL;
              if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(struct hxc_caxecraft_app_EnemyObservation), _Alignof(struct hxc_caxecraft_app_EnemyObservation), NULL, hxc_array_f2c6be20_element_copy, hxc_array_f2c6be20_element_assign, hxc_array_f2c6be20_element_destroy }, &hxc_l_tmp_array_create_result_n1617) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_l_tmp_conditional_managed_result_n521 = hxc_l_tmp_array_create_result_n1617;
            }
            else
            {
              hxc_l_tmp_conditional_managed_result_n521 = hxc_l_tickEnemies;
              if (hxc_array_ref_retain(hxc_l_tmp_conditional_managed_result_n521) != HXC_STATUS_OK)
              {
                abort();
              }
            }
            struct hxc_array_ref *hxc_l_tmp_conditional_managed_move_result_n1619 = hxc_l_tmp_conditional_managed_result_n521;
            if (hxc_array_ref_release(hxc_l_enemies) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_enemies = hxc_l_tmp_conditional_managed_move_result_n1619;
            struct hxc_caxecraft_gameplay_SwordCombatState hxc_l_tmp_call_result_n1621 = hxc_caxecraft_gameplay_SwordCombat_step(hxc_l_swordCombat);
            hxc_l_swordCombat = hxc_l_tmp_call_result_n1621;
            bool hxc_l_tmp_load_result_n1622 = hxc_l_swordQueued;
            bool hxc_l_tmp_short_circuit_result_n522 = hxc_l_tmp_load_result_n1622;
            if (hxc_l_tmp_load_result_n1622)
            {
              hxc_l_tmp_short_circuit_result_n522 = !hxc_l_conversation.hxc_has_value;
            }
            if (hxc_l_tmp_short_circuit_result_n522)
            {
              struct hxc_caxecraft_gameplay_SwordCombatState hxc_l_tmp_load_result_n1625 = hxc_l_swordCombat;
              struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_load_result_n1626 = hxc_l_inventory;
              struct hxc_caxecraft_domain_VitalsState hxc_l_tmp_record_field_load_result_n1627 = hxc_l_character.hxc_vitals;
              struct hxc_array_ref *hxc_l_tmp_call_result_n1629 = hxc_caxecraft_app_EnemyRoster_enemyCharacters(hxc_l_enemies);
              hxc_l_tmp_static_call_argument_3_owner_n524 = hxc_l_tmp_call_result_n1629;
              struct hxc_array_ref *hxc_l_tmp_static_call_argument_3_borrow_result_n1630 = hxc_l_tmp_static_call_argument_3_owner_n524;
              double hxc_l_tmp_record_field_load_result_n1631 = hxc_l_character.hxc_body.hxc_x;
              double hxc_l_tmp_record_field_load_result_n1632 = hxc_l_character.hxc_body.hxc_z;
              double hxc_l_tmp_load_result_n1633 = hxc_l_lookX;
              struct hxc_caxecraft_gameplay_SwordStrike hxc_l_tmp_call_result_n1635 = hxc_caxecraft_gameplay_SwordCombat_decideAmong(hxc_l_tmp_load_result_n1625, hxc_l_tmp_load_result_n1626, hxc_l_tmp_record_field_load_result_n1627, hxc_l_tmp_static_call_argument_3_borrow_result_n1630, hxc_l_tmp_record_field_load_result_n1631, hxc_l_tmp_record_field_load_result_n1632, hxc_l_tmp_load_result_n1633, hxc_l_lookZ);
              struct hxc_caxecraft_gameplay_SwordStrike hxc_l_swordStrike = hxc_l_tmp_call_result_n1635;
              switch (hxc_l_swordStrike.hxc_tag) {
                case hxc_caxecraft_gameplay_SwordStrike_Struck:
                  {
                    if (hxc_l_swordStrike.hxc_tag != hxc_caxecraft_gameplay_SwordStrike_Struck)
                    {
                      abort();
                    }
                    int32_t hxc_l_tmp_enum_payload_project_n1638 = hxc_l_swordStrike.hxc_payload.hxc_Struck.hxc_targetIndex;
                    int32_t hxc_l_targetIndex = hxc_l_tmp_enum_payload_project_n1638;
                    struct hxc_array_ref *hxc_l_tmp_load_result_n1639 = hxc_l_enemies;
                    struct hxc_caxecraft_app_EnemyObservation hxc_l_tmp_array_get_result_n1641;
                    if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n1639, (size_t)hxc_l_targetIndex, &hxc_l_tmp_array_get_result_n1641) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_l_tmp_array_element_owner_n527 = hxc_l_tmp_array_get_result_n1641;
                    int32_t hxc_l_struckEnemyId = hxc_l_tmp_array_element_owner_n527.hxc_entityId;
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1644 = hxc_l_session;
                    hxc_l_gc_roots[548] = (const void *)hxc_l_tmp_load_result_n1644;
                    if (hxc_l_tmp_load_result_n1644 == NULL)
                    {
                      abort();
                    }
                    bool hxc_l_tmp_instance_call_result_n1646 = hxc_caxecraft_domain_GameSession_characterAcceptsMeleeDamage(hxc_l_tmp_load_result_n1644, hxc_l_struckEnemyId);
                    if (hxc_l_tmp_instance_call_result_n1646)
                    {
                      struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_tmp_call_result_n1648 = hxc_caxecraft_gameplay_Inventory_selectedItem(hxc_l_inventory);
                      hxc_l_swordItem = hxc_l_tmp_call_result_n1648;
                      struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_tmp_load_result_n1649 = hxc_l_swordItem;
                      struct hxc_optional_caxecraft_domain_CharacterDamageResult hxc_l_tmp_conditional_result_n530 = (struct hxc_optional_caxecraft_domain_CharacterDamageResult){ .hxc_has_value = false };
                      if (!hxc_l_tmp_load_result_n1649.hxc_has_value)
                      {
                        hxc_l_tmp_conditional_result_n530 = (struct hxc_optional_caxecraft_domain_CharacterDamageResult){ .hxc_has_value = false };
                      }
                      else
                      {
                        struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1650 = hxc_l_session;
                        hxc_l_gc_roots[549] = (const void *)hxc_l_tmp_load_result_n1650;
                        if (hxc_l_tmp_load_result_n1650 == NULL)
                        {
                          abort();
                        }
                        int32_t hxc_l_tmp_load_result_n1651 = hxc_l_struckEnemyId;
                        struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_tmp_load_result_n1652 = hxc_l_swordItem;
                        if (!hxc_l_tmp_load_result_n1652.hxc_has_value)
                        {
                          abort();
                        }
                        hxc_string hxc_l_tmp_enum_payload_0_owner_n531 = hxc_l_tmp_load_result_n1652.hxc_value.hxc_id;
                        if (hxc_string_retain(hxc_l_tmp_enum_payload_0_owner_n531) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        hxc_l_tmp_instance_call_argument_0_owner_n532 = (struct hxc_caxecraft_domain_CharacterDamageCommand){ .hxc_amount = 1, .hxc_cause = (struct hxc_caxecraft_domain_CharacterDamageCause){ .hxc_tag = hxc_caxecraft_domain_CharacterDamageCause_LocalPlayerItem, .hxc_payload.hxc_LocalPlayerItem.hxc_itemType = hxc_l_tmp_enum_payload_0_owner_n531 }, .hxc_target = hxc_l_tmp_load_result_n1651 };
                        struct hxc_caxecraft_domain_CharacterDamageResult hxc_l_tmp_instance_call_result_n1659 = hxc_caxecraft_domain_GameSession_damageCharacter(hxc_l_tmp_load_result_n1650, hxc_l_tmp_instance_call_argument_0_owner_n532);
                        hxc_l_tmp_conditional_result_n530 = (struct hxc_optional_caxecraft_domain_CharacterDamageResult){ .hxc_has_value = true, .hxc_value = hxc_l_tmp_instance_call_result_n1659 };
                        hxc_record_d86f2bdc_destroy(&hxc_l_tmp_instance_call_argument_0_owner_n532);
                      }
                      struct hxc_optional_caxecraft_domain_CharacterDamageResult hxc_l_damage = hxc_l_tmp_conditional_result_n530;
                      struct hxc_optional_caxecraft_domain_CharacterDamageResult hxc_l_tmp_load_result_n1662 = hxc_l_damage;
                      bool hxc_l_tmp_short_circuit_result_n533 = !hxc_l_tmp_load_result_n1662.hxc_has_value;
                      if (!!hxc_l_tmp_load_result_n1662.hxc_has_value)
                      {
                        struct hxc_optional_caxecraft_domain_CharacterDamageResult hxc_l_tmp_load_result_n1663 = hxc_l_damage;
                        if (!hxc_l_tmp_load_result_n1663.hxc_has_value)
                        {
                          abort();
                        }
                        hxc_l_tmp_short_circuit_result_n533 = !hxc_l_tmp_load_result_n1663.hxc_value.hxc_resolved;
                      }
                      if (hxc_l_tmp_short_circuit_result_n533)
                      {
                        struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n1667 = hxc_l_levelProblems;
                        hxc_l_tmp_static_call_argument_1_owner_n534 = (struct hxc_caxecraft_app_LevelProblem){ .hxc_tag = hxc_caxecraft_app_LevelProblem_RulesBusy };
                        struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_borrow_result_n1669 = hxc_l_tmp_static_call_argument_1_owner_n534;
                        hxc_string hxc_l_tmp_load_result_n1670 = hxc_l_levelLabel;
                        hxc_l_gc_roots[550] = (const void *)hxc_l_uiCatalog;
                        hxc_caxecraft_app_CaxecraftApp_showLevelProblem(hxc_l_tmp_load_result_n1667, hxc_l_tmp_static_call_argument_1_borrow_result_n1669, hxc_l_tmp_load_result_n1670, hxc_l_uiCatalog);
                        hxc_enum_d1b7194a_destroy(&hxc_l_tmp_static_call_argument_1_owner_n534);
                      }
                      else
                      {
                        struct hxc_optional_caxecraft_domain_CharacterDamageResult hxc_l_tmp_load_result_n1672 = hxc_l_damage;
                        if (!hxc_l_tmp_load_result_n1672.hxc_has_value)
                        {
                          abort();
                        }
                        if (hxc_l_tmp_load_result_n1672.hxc_value.hxc_damageApplied > 0)
                        {
                          hxc_l_strikeHitFrames = 16;
                        }
                      }
                      hxc_optional_455d283d_destroy(&hxc_l_swordItem);
                    }
                    hxc_array_f2c6be20_element_destroy(NULL, &hxc_l_tmp_array_element_owner_n527);
                    break;
                  }
                case hxc_caxecraft_gameplay_SwordStrike_NotStruck:
                  {
                    break;
                  }
                default:
                  {
                    abort();
                  }
              }
              int32_t hxc_l_tmp_call_result_n1676 = hxc_caxecraft_gameplay_SwordCombat_strikeDecision(hxc_l_swordStrike);
              struct hxc_caxecraft_gameplay_SwordCombatState hxc_l_tmp_call_result_n1678 = hxc_caxecraft_gameplay_SwordCombat_after(hxc_l_tmp_call_result_n1676, hxc_l_swordCombat);
              hxc_l_swordCombat = hxc_l_tmp_call_result_n1678;
              hxc_l_swordQueued = false;
              if (hxc_array_ref_release(hxc_l_tmp_static_call_argument_3_owner_n524) != HXC_STATUS_OK)
              {
                abort();
              }
            }
            if (hxc_array_ref_release(hxc_l_tickEnemies) != HXC_STATUS_OK)
            {
              abort();
            }
            if (hxc_array_ref_release(hxc_l_actorPhases) != HXC_STATUS_OK)
            {
              abort();
            }
          }
          hxc_l_jumpQueued = false;
          hxc_l_accumulator = hxc_l_accumulator - 0.05;
          if (hxc_string_release(&hxc_l_exit) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_optional_34701df8_destroy(&hxc_l_flow);
          if (hxc_array_ref_release(hxc_l_g1_h54ce03870f48) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_record_e2727b0d_destroy(&hxc_l_gameTick);
          hxc_record_db16878f_destroy(&hxc_l_tmp_instance_call_argument_0_owner_n446);
        }
        struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1680 = hxc_l_session;
        hxc_l_gc_roots[479] = (const void *)hxc_l_tmp_load_result_n1680;
        if (hxc_l_tmp_load_result_n1680 == NULL)
        {
          abort();
        }
        struct hxc_caxecraft_domain_CharacterBody hxc_l_tmp_record_field_load_result_n1682 = hxc_l_character.hxc_body;
        double hxc_l_tmp_load_result_n1683 = hxc_l_lookX;
        double hxc_l_tmp_load_result_n1684 = hxc_l_lookY;
        struct hxc_caxecraft_domain_PlayerCameraView hxc_l_tmp_instance_call_result_n1686 = hxc_caxecraft_domain_GameSession_playerCamera(hxc_l_tmp_load_result_n1680, hxc_caxecraft_domain_PlayerCameraMode_FirstPerson, hxc_l_tmp_record_field_load_result_n1682, hxc_l_tmp_load_result_n1683, hxc_l_tmp_load_result_n1684, hxc_l_lookZ);
        struct hxc_caxecraft_domain_PlayerCameraView hxc_l_interactionView = hxc_l_tmp_instance_call_result_n1686;
        hxc_l_gc_roots[480] = (const void *)hxc_l_session;
        size_t hxc_l_tmp_length_n1689;
        const uint8_t *hxc_l_tmp_instance_call_result_n1688 = hxc_caxecraft_domain_GameSession_worldView(hxc_l_session, &hxc_l_tmp_length_n1689);
        double hxc_l_tmp_record_field_load_result_n1690 = hxc_l_interactionView.hxc_interactionOriginX;
        double hxc_l_tmp_record_field_load_result_n1691 = hxc_l_interactionView.hxc_interactionOriginY;
        double hxc_l_tmp_record_field_load_result_n1692 = hxc_l_interactionView.hxc_interactionOriginZ;
        double hxc_l_tmp_record_field_load_result_n1693 = hxc_l_interactionView.hxc_interactionDirectionX;
        double hxc_l_tmp_record_field_load_result_n1694 = hxc_l_interactionView.hxc_interactionDirectionY;
        double hxc_l_tmp_record_field_load_result_n1695 = hxc_l_interactionView.hxc_interactionDirectionZ;
        hxc_l_gc_roots[481] = (const void *)hxc_l_session;
        int32_t hxc_l_tmp_instance_call_result_n1697 = hxc_caxecraft_domain_GameSession_freeSkyHeight(hxc_l_session);
        hxc_l_gc_roots[482] = (const void *)hxc_l_session;
        int32_t hxc_l_tmp_class_field_load_result_n1699 = (*hxc_l_session).hxc_authoredWidth;
        struct hxc_caxecraft_domain_RaycastHit hxc_l_tmp_call_result_n1700 = hxc_caxecraft_domain_VoxelRaycast_trace(hxc_l_tmp_instance_call_result_n1688, hxc_l_tmp_length_n1689, hxc_l_tmp_record_field_load_result_n1690, hxc_l_tmp_record_field_load_result_n1691, hxc_l_tmp_record_field_load_result_n1692, hxc_l_tmp_record_field_load_result_n1693, hxc_l_tmp_record_field_load_result_n1694, hxc_l_tmp_record_field_load_result_n1695, 7.0, hxc_l_tmp_instance_call_result_n1697, hxc_l_tmp_class_field_load_result_n1699);
        struct hxc_caxecraft_domain_RaycastHit hxc_l_hit = hxc_l_tmp_call_result_n1700;
        bool hxc_l_tmp_call_result_n1702 = hxc_caxecraft_app_AppScreen_capturesPointer(hxc_l_screen);
        bool hxc_l_tmp_short_circuit_result_n537 = hxc_l_tmp_call_result_n1702;
        if (hxc_l_tmp_call_result_n1702)
        {
          hxc_l_tmp_short_circuit_result_n537 = !hxc_l_conversation.hxc_has_value;
        }
        bool hxc_l_tmp_short_circuit_load_result_n1704 = hxc_l_tmp_short_circuit_result_n537;
        bool hxc_l_tmp_short_circuit_result_n538 = hxc_l_tmp_short_circuit_load_result_n1704;
        if (hxc_l_tmp_short_circuit_load_result_n1704)
        {
          hxc_l_tmp_short_circuit_result_n538 = !hxc_l_conversationOwnedInput;
        }
        bool hxc_l_tmp_short_circuit_load_result_n1706 = hxc_l_tmp_short_circuit_result_n538;
        bool hxc_l_tmp_short_circuit_result_n539 = hxc_l_tmp_short_circuit_load_result_n1706;
        if (hxc_l_tmp_short_circuit_load_result_n1706)
        {
          hxc_l_tmp_short_circuit_result_n539 = !hxc_l_recapturedThisFrame;
        }
        bool hxc_l_tmp_short_circuit_load_result_n1708 = hxc_l_tmp_short_circuit_result_n539;
        bool hxc_l_tmp_short_circuit_result_n540 = hxc_l_tmp_short_circuit_load_result_n1708;
        if (hxc_l_tmp_short_circuit_load_result_n1708)
        {
          hxc_l_tmp_short_circuit_result_n540 = hxc_l_primaryPressed;
        }
        if (hxc_l_tmp_short_circuit_result_n540)
        {
          if (hxc_l_character.hxc_vitals.hxc_health > 0)
          {
            if (hxc_l_selectedMode == 1)
            {
              enum hxc_caxecraft_gameplay_ItemUse hxc_l_tmp_call_result_n1714 = hxc_caxecraft_gameplay_Inventory_selectedUse(hxc_l_inventory);
              bool hxc_l_tmp_short_circuit_result_n541 = hxc_l_tmp_call_result_n1714 != hxc_caxecraft_gameplay_ItemUse_MeleeSword;
              if (hxc_l_tmp_call_result_n1714 != hxc_caxecraft_gameplay_ItemUse_MeleeSword)
              {
                hxc_l_tmp_short_circuit_result_n541 = hxc_l_hit.hxc_hit;
              }
              bool hxc_l_tmp_short_circuit_load_result_n1717 = hxc_l_tmp_short_circuit_result_n541;
              bool hxc_l_tmp_short_circuit_result_n542 = hxc_l_tmp_short_circuit_load_result_n1717;
              if (hxc_l_tmp_short_circuit_load_result_n1717)
              {
                struct hxc_caxecraft_domain_AquaticState hxc_l_tmp_record_field_load_result_n1718 = hxc_l_character.hxc_aquatic;
                bool hxc_l_tmp_call_result_n1720 = hxc_caxecraft_domain_Aquatics_canMine(hxc_l_tmp_record_field_load_result_n1718, hxc_l_character.hxc_aquaticProfile);
                hxc_l_tmp_short_circuit_result_n542 = hxc_l_tmp_call_result_n1720;
              }
              if (hxc_l_tmp_short_circuit_result_n542)
              {
                int32_t hxc_l_tmp_record_field_load_result_n1722 = hxc_l_hit.hxc_cellX;
                int32_t hxc_l_tmp_record_field_load_result_n1723 = hxc_l_hit.hxc_cellY;
                struct hxc_caxecraft_scenario_VoxelPoint hxc_l_tmp_call_result_n1725 = hxc_caxecraft_domain_World_coord(hxc_l_tmp_record_field_load_result_n1722, hxc_l_tmp_record_field_load_result_n1723, hxc_l_hit.hxc_cellZ);
                struct hxc_caxecraft_scenario_VoxelPoint hxc_l_minedCoordinate = hxc_l_tmp_call_result_n1725;
                struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n1726 = hxc_l_contentRegistry;
                hxc_l_gc_roots[551] = (const void *)hxc_l_tmp_load_result_n1726;
                if (hxc_l_tmp_load_result_n1726 == NULL)
                {
                  abort();
                }
                struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1727 = hxc_l_session;
                hxc_l_gc_roots[552] = (const void *)hxc_l_tmp_load_result_n1727;
                if (hxc_l_tmp_load_result_n1727 == NULL)
                {
                  abort();
                }
                size_t hxc_l_tmp_length_n1729;
                const uint8_t *hxc_l_tmp_instance_call_result_n1728 = hxc_caxecraft_domain_GameSession_worldView(hxc_l_tmp_load_result_n1727, &hxc_l_tmp_length_n1729);
                enum hxc_caxecraft_domain_BlockKind hxc_l_tmp_call_result_n1731 = hxc_caxecraft_domain_WorldRead_query(hxc_l_tmp_instance_call_result_n1728, hxc_l_tmp_length_n1729, hxc_l_minedCoordinate);
                struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_tmp_instance_call_result_n1732 = hxc_caxecraft_content_RuntimeContentRegistry_itemDroppedByBlock(hxc_l_tmp_load_result_n1726, hxc_l_tmp_call_result_n1731);
                hxc_l_minedItem = hxc_l_tmp_instance_call_result_n1732;
                struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1733 = hxc_l_session;
                hxc_l_gc_roots[553] = (const void *)hxc_l_tmp_load_result_n1733;
                struct hxc_caxecraft_scenario_VoxelPoint hxc_l_tmp_load_result_n1734 = hxc_l_minedCoordinate;
                struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_load_result_n1735 = hxc_l_inventory;
                struct hxc_caxecraft_gameplay_MiningResult hxc_l_tmp_instance_call_result_n1737 = hxc_caxecraft_domain_GameSession_mineTerrain(hxc_l_tmp_load_result_n1733, hxc_l_tmp_load_result_n1734, hxc_l_tmp_load_result_n1735, hxc_l_minedItem);
                hxc_l_mining = hxc_l_tmp_instance_call_result_n1737;
                struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owner_n546 = hxc_l_mining.hxc_inventory;
                if (hxc_record_87f21908_retain(&hxc_l_tmp_record_assignment_replacement_owner_n546) != HXC_STATUS_OK)
                {
                  abort();
                }
                struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owned_load_result_n1739 = hxc_l_tmp_record_assignment_replacement_owner_n546;
                hxc_record_87f21908_destroy(&hxc_l_inventory);
                hxc_l_inventory = hxc_l_tmp_record_assignment_replacement_owned_load_result_n1739;
                if (hxc_l_mining.hxc_outcome == 2)
                {
                  if (hxc_l_self == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_app_TerrainRenderer *hxc_l_tmp_owned_class_field_address_n1741 = &(*hxc_l_self).hxc_terrainRenderer;
                  struct hxc_caxecraft_app_TerrainChunkCache *hxc_l_tmp_owned_class_field_address_n1742 = &(*hxc_l_tmp_owned_class_field_address_n1741).hxc_cache;
                  hxc_caxecraft_app_TerrainChunkCache_invalidate(hxc_l_tmp_owned_class_field_address_n1742, hxc_l_minedCoordinate);
                  struct hxc_caxecraft_audio_GameAudio *hxc_l_tmp_load_result_n1744 = hxc_l_audio;
                  hxc_l_gc_roots[554] = (const void *)hxc_l_tmp_load_result_n1744;
                  if (hxc_l_tmp_load_result_n1744 == NULL)
                  {
                    abort();
                  }
                  hxc_caxecraft_audio_GameAudio_play(hxc_l_tmp_load_result_n1744, (hxc_string){ (const uint8_t *)"mine", 4, true, NULL });
                }
                if (hxc_l_mining.hxc_outcome == 1)
                {
                  hxc_l_inventoryFullReason = 2;
                  hxc_l_inventoryFullFrames = 90;
                }
                if (hxc_l_mining.hxc_outcome == 3)
                {
                  struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n1747 = hxc_l_levelProblems;
                  hxc_l_tmp_static_call_argument_1_owner_n547 = (struct hxc_caxecraft_app_LevelProblem){ .hxc_tag = hxc_caxecraft_app_LevelProblem_RulesBusy };
                  struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_borrow_result_n1749 = hxc_l_tmp_static_call_argument_1_owner_n547;
                  hxc_string hxc_l_tmp_load_result_n1750 = hxc_l_levelLabel;
                  hxc_l_gc_roots[555] = (const void *)hxc_l_uiCatalog;
                  hxc_caxecraft_app_CaxecraftApp_showLevelProblem(hxc_l_tmp_load_result_n1747, hxc_l_tmp_static_call_argument_1_borrow_result_n1749, hxc_l_tmp_load_result_n1750, hxc_l_uiCatalog);
                  hxc_enum_d1b7194a_destroy(&hxc_l_tmp_static_call_argument_1_owner_n547);
                }
                hxc_record_7e1579c7_destroy(&hxc_l_mining);
                hxc_optional_455d283d_destroy(&hxc_l_minedItem);
              }
            }
            else
            {
              if (hxc_l_hit.hxc_hit)
              {
                int32_t hxc_l_tmp_record_field_load_result_n1753 = hxc_l_hit.hxc_cellX;
                int32_t hxc_l_tmp_record_field_load_result_n1754 = hxc_l_hit.hxc_cellY;
                struct hxc_caxecraft_scenario_VoxelPoint hxc_l_tmp_call_result_n1756 = hxc_caxecraft_domain_World_coord(hxc_l_tmp_record_field_load_result_n1753, hxc_l_tmp_record_field_load_result_n1754, hxc_l_hit.hxc_cellZ);
                struct hxc_caxecraft_scenario_VoxelPoint hxc_l_removedCoordinate = hxc_l_tmp_call_result_n1756;
                struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1757 = hxc_l_session;
                hxc_l_gc_roots[556] = (const void *)hxc_l_tmp_load_result_n1757;
                if (hxc_l_tmp_load_result_n1757 == NULL)
                {
                  abort();
                }
                bool hxc_l_tmp_instance_call_result_n1759 = hxc_caxecraft_domain_GameSession_removeTerrain(hxc_l_tmp_load_result_n1757, hxc_l_removedCoordinate);
                bool hxc_l_removed = hxc_l_tmp_instance_call_result_n1759;
                if (hxc_l_removed)
                {
                  if (hxc_l_self == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_app_TerrainRenderer *hxc_l_tmp_owned_class_field_address_n1761 = &(*hxc_l_self).hxc_terrainRenderer;
                  struct hxc_caxecraft_app_TerrainChunkCache *hxc_l_tmp_owned_class_field_address_n1762 = &(*hxc_l_tmp_owned_class_field_address_n1761).hxc_cache;
                  hxc_caxecraft_app_TerrainChunkCache_invalidate(hxc_l_tmp_owned_class_field_address_n1762, hxc_l_removedCoordinate);
                  struct hxc_caxecraft_audio_GameAudio *hxc_l_tmp_load_result_n1764 = hxc_l_audio;
                  hxc_l_gc_roots[557] = (const void *)hxc_l_tmp_load_result_n1764;
                  if (hxc_l_tmp_load_result_n1764 == NULL)
                  {
                    abort();
                  }
                  hxc_caxecraft_audio_GameAudio_play(hxc_l_tmp_load_result_n1764, (hxc_string){ (const uint8_t *)"mine", 4, true, NULL });
                }
                else
                {
                  struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1765 = hxc_l_session;
                  hxc_l_gc_roots[558] = (const void *)hxc_l_tmp_load_result_n1765;
                  if (hxc_l_tmp_load_result_n1765 == NULL)
                  {
                    abort();
                  }
                  bool hxc_l_tmp_instance_call_result_n1768 = hxc_caxecraft_domain_GameSession_rulesHaveRoomForBlockChange(hxc_l_tmp_load_result_n1765, hxc_l_removedCoordinate, hxc_caxecraft_domain_BlockKind_Air, (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL });
                  if (!hxc_l_tmp_instance_call_result_n1768)
                  {
                    struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n1769 = hxc_l_levelProblems;
                    hxc_l_tmp_static_call_argument_1_owner_n550 = (struct hxc_caxecraft_app_LevelProblem){ .hxc_tag = hxc_caxecraft_app_LevelProblem_RulesBusy };
                    struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_borrow_result_n1771 = hxc_l_tmp_static_call_argument_1_owner_n550;
                    hxc_string hxc_l_tmp_load_result_n1772 = hxc_l_levelLabel;
                    hxc_l_gc_roots[559] = (const void *)hxc_l_uiCatalog;
                    hxc_caxecraft_app_CaxecraftApp_showLevelProblem(hxc_l_tmp_load_result_n1769, hxc_l_tmp_static_call_argument_1_borrow_result_n1771, hxc_l_tmp_load_result_n1772, hxc_l_uiCatalog);
                    hxc_enum_d1b7194a_destroy(&hxc_l_tmp_static_call_argument_1_owner_n550);
                  }
                }
              }
            }
          }
        }
        bool hxc_l_tmp_call_result_n1775 = hxc_caxecraft_app_AppScreen_capturesPointer(hxc_l_screen);
        bool hxc_l_tmp_short_circuit_result_n551 = hxc_l_tmp_call_result_n1775;
        if (hxc_l_tmp_call_result_n1775)
        {
          hxc_l_tmp_short_circuit_result_n551 = !hxc_l_conversation.hxc_has_value;
        }
        bool hxc_l_tmp_short_circuit_load_result_n1777 = hxc_l_tmp_short_circuit_result_n551;
        bool hxc_l_tmp_short_circuit_result_n552 = hxc_l_tmp_short_circuit_load_result_n1777;
        if (hxc_l_tmp_short_circuit_load_result_n1777)
        {
          hxc_l_tmp_short_circuit_result_n552 = !hxc_l_conversationOwnedInput;
        }
        bool hxc_l_tmp_short_circuit_load_result_n1779 = hxc_l_tmp_short_circuit_result_n552;
        bool hxc_l_tmp_short_circuit_result_n553 = hxc_l_tmp_short_circuit_load_result_n1779;
        if (hxc_l_tmp_short_circuit_load_result_n1779)
        {
          hxc_l_tmp_short_circuit_result_n553 = hxc_l_secondaryPressed;
        }
        if (hxc_l_tmp_short_circuit_result_n553)
        {
          if (hxc_l_character.hxc_vitals.hxc_health > 0)
          {
            struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_tmp_call_result_n1784 = hxc_caxecraft_gameplay_Inventory_selectedItem(hxc_l_inventory);
            hxc_l_selectedItem = hxc_l_tmp_call_result_n1784;
            struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_tmp_load_result_n1785 = hxc_l_selectedItem;
            hxc_string hxc_l_tmp_conditional_managed_result_n556 = { 0 };
            if (!hxc_l_tmp_load_result_n1785.hxc_has_value)
            {
              hxc_l_tmp_conditional_managed_result_n556 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
              if (hxc_string_retain(hxc_l_tmp_conditional_managed_result_n556) != HXC_STATUS_OK)
              {
                abort();
              }
            }
            else
            {
              struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_tmp_load_result_n1786 = hxc_l_selectedItem;
              if (!hxc_l_tmp_load_result_n1786.hxc_has_value)
              {
                abort();
              }
              hxc_l_tmp_conditional_managed_result_n556 = hxc_l_tmp_load_result_n1786.hxc_value.hxc_id;
              if (hxc_string_retain(hxc_l_tmp_conditional_managed_result_n556) != HXC_STATUS_OK)
              {
                abort();
              }
            }
            hxc_string hxc_l_tmp_conditional_managed_move_result_n1789 = hxc_l_tmp_conditional_managed_result_n556;
            hxc_l_selectedItemType = hxc_l_tmp_conditional_managed_move_result_n1789;
            struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1790 = hxc_l_session;
            hxc_l_gc_roots[560] = (const void *)hxc_l_tmp_load_result_n1790;
            if (hxc_l_tmp_load_result_n1790 == NULL)
            {
              abort();
            }
            struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_load_result_n1791 = hxc_l_inventory;
            struct hxc_caxecraft_domain_LocalRecoveryResult hxc_l_tmp_instance_call_result_n1793 = hxc_caxecraft_domain_GameSession_useSelectedRecovery(hxc_l_tmp_load_result_n1790, hxc_l_tmp_load_result_n1791, hxc_l_selectedItemType);
            hxc_l_recovery = hxc_l_tmp_instance_call_result_n1793;
            hxc_l_character = hxc_l_recovery.hxc_character;
            if (!hxc_l_recovery.hxc_resolved)
            {
              struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n1796 = hxc_l_levelProblems;
              hxc_l_tmp_static_call_argument_1_owner_n558 = (struct hxc_caxecraft_app_LevelProblem){ .hxc_tag = hxc_caxecraft_app_LevelProblem_RulesBusy };
              struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_borrow_result_n1798 = hxc_l_tmp_static_call_argument_1_owner_n558;
              hxc_string hxc_l_tmp_load_result_n1799 = hxc_l_levelLabel;
              hxc_l_gc_roots[561] = (const void *)hxc_l_uiCatalog;
              hxc_caxecraft_app_CaxecraftApp_showLevelProblem(hxc_l_tmp_load_result_n1796, hxc_l_tmp_static_call_argument_1_borrow_result_n1798, hxc_l_tmp_load_result_n1799, hxc_l_uiCatalog);
              hxc_enum_d1b7194a_destroy(&hxc_l_tmp_static_call_argument_1_owner_n558);
            }
            else
            {
              if (hxc_l_recovery.hxc_decision != 0)
              {
                hxc_l_recoveryFeedback = hxc_l_recovery.hxc_decision;
                hxc_l_recoveryFeedbackFrames = 90;
                struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owner_n559 = hxc_l_recovery.hxc_inventory;
                if (hxc_record_87f21908_retain(&hxc_l_tmp_record_assignment_replacement_owner_n559) != HXC_STATUS_OK)
                {
                  abort();
                }
                struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owned_load_result_n1804 = hxc_l_tmp_record_assignment_replacement_owner_n559;
                hxc_record_87f21908_destroy(&hxc_l_inventory);
                hxc_l_inventory = hxc_l_tmp_record_assignment_replacement_owned_load_result_n1804;
              }
              else
              {
                if (hxc_l_hit.hxc_hit)
                {
                  int32_t hxc_l_tmp_record_field_load_result_n1806 = hxc_l_hit.hxc_previousX;
                  int32_t hxc_l_tmp_record_field_load_result_n1807 = hxc_l_hit.hxc_previousY;
                  struct hxc_caxecraft_scenario_VoxelPoint hxc_l_tmp_call_result_n1809 = hxc_caxecraft_domain_World_coord(hxc_l_tmp_record_field_load_result_n1806, hxc_l_tmp_record_field_load_result_n1807, hxc_l_hit.hxc_previousZ);
                  struct hxc_caxecraft_scenario_VoxelPoint hxc_l_placement = hxc_l_tmp_call_result_n1809;
                  enum hxc_caxecraft_domain_BlockKind hxc_l_tmp_call_result_n1811 = hxc_caxecraft_gameplay_Inventory_selectedBlock(hxc_l_inventory);
                  enum hxc_caxecraft_domain_BlockKind hxc_l_selectedBlock = hxc_l_tmp_call_result_n1811;
                  struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_load_result_n1812 = hxc_l_inventory;
                  int32_t hxc_l_tmp_call_result_n1814 = hxc_caxecraft_gameplay_Inventory_countAt(hxc_l_tmp_load_result_n1812, hxc_l_inventory.hxc_selected);
                  bool hxc_l_hasItem = hxc_l_tmp_call_result_n1814 > 0;
                  int32_t hxc_l_tmp_load_result_n1815 = hxc_l_selectedMode;
                  hxc_string hxc_l_tmp_conditional_managed_result_n564 = { 0 };
                  if (hxc_l_tmp_load_result_n1815 == 1)
                  {
                    hxc_l_tmp_conditional_managed_result_n564 = hxc_l_selectedItemType;
                    if (hxc_string_retain(hxc_l_tmp_conditional_managed_result_n564) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                  }
                  else
                  {
                    hxc_l_tmp_conditional_managed_result_n564 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                    if (hxc_string_retain(hxc_l_tmp_conditional_managed_result_n564) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                  }
                  hxc_string hxc_l_tmp_conditional_managed_move_result_n1817 = hxc_l_tmp_conditional_managed_result_n564;
                  hxc_l_placementItemType = hxc_l_tmp_conditional_managed_move_result_n1817;
                  bool hxc_l_tmp_load_result_n1818 = hxc_l_hasItem;
                  bool hxc_l_tmp_short_circuit_result_n565 = !hxc_l_tmp_load_result_n1818;
                  if (!!hxc_l_tmp_load_result_n1818)
                  {
                    bool hxc_l_tmp_call_result_n1820 = hxc_caxecraft_domain_World_isPlaceable(hxc_l_selectedBlock);
                    hxc_l_tmp_short_circuit_result_n565 = !hxc_l_tmp_call_result_n1820;
                  }
                  bool hxc_l_tmp_short_circuit_load_result_n1821 = hxc_l_tmp_short_circuit_result_n565;
                  bool hxc_l_tmp_short_circuit_result_n566 = hxc_l_tmp_short_circuit_load_result_n1821;
                  if (!hxc_l_tmp_short_circuit_load_result_n1821)
                  {
                    struct hxc_caxecraft_domain_CharacterBody hxc_l_tmp_record_field_load_result_n1822 = hxc_l_character.hxc_body;
                    bool hxc_l_tmp_call_result_n1824 = hxc_caxecraft_domain_CharacterPhysics_canPlaceAt(hxc_l_tmp_record_field_load_result_n1822, hxc_l_placement);
                    hxc_l_tmp_short_circuit_result_n566 = !hxc_l_tmp_call_result_n1824;
                  }
                  bool hxc_l_tmp_short_circuit_load_result_n1825 = hxc_l_tmp_short_circuit_result_n566;
                  bool hxc_l_tmp_short_circuit_result_n567 = hxc_l_tmp_short_circuit_load_result_n1825;
                  if (!hxc_l_tmp_short_circuit_load_result_n1825)
                  {
                    int32_t hxc_l_tmp_load_result_n1826 = hxc_l_selectedMode;
                    bool hxc_l_tmp_short_circuit_result_n568 = hxc_l_tmp_load_result_n1826 == 1;
                    if (hxc_l_tmp_load_result_n1826 == 1)
                    {
                      bool hxc_l_tmp_string_null_equality_result_n569 = hxc_l_placementItemType.data == NULL;
                      hxc_l_tmp_short_circuit_result_n568 = hxc_l_tmp_string_null_equality_result_n569;
                    }
                    hxc_l_tmp_short_circuit_result_n567 = hxc_l_tmp_short_circuit_result_n568;
                  }
                  bool hxc_l_tmp_short_circuit_load_result_n1830 = hxc_l_tmp_short_circuit_result_n567;
                  bool hxc_l_tmp_short_circuit_result_n570 = hxc_l_tmp_short_circuit_load_result_n1830;
                  if (!hxc_l_tmp_short_circuit_load_result_n1830)
                  {
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1831 = hxc_l_session;
                    hxc_l_gc_roots[562] = (const void *)hxc_l_tmp_load_result_n1831;
                    if (hxc_l_tmp_load_result_n1831 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_scenario_VoxelPoint hxc_l_tmp_load_result_n1832 = hxc_l_placement;
                    enum hxc_caxecraft_domain_BlockKind hxc_l_tmp_load_result_n1833 = hxc_l_selectedBlock;
                    bool hxc_l_tmp_instance_call_result_n1835 = hxc_caxecraft_domain_GameSession_placeTerrain(hxc_l_tmp_load_result_n1831, hxc_l_tmp_load_result_n1832, hxc_l_tmp_load_result_n1833, hxc_l_placementItemType);
                    hxc_l_tmp_short_circuit_result_n570 = !hxc_l_tmp_instance_call_result_n1835;
                  }
                  if (hxc_l_tmp_short_circuit_result_n570)
                  {
                    bool hxc_l_tmp_load_result_n1837 = hxc_l_hasItem;
                    bool hxc_l_tmp_short_circuit_result_n571 = hxc_l_tmp_load_result_n1837;
                    if (hxc_l_tmp_load_result_n1837)
                    {
                      struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1838 = hxc_l_session;
                      hxc_l_gc_roots[564] = (const void *)hxc_l_tmp_load_result_n1838;
                      if (hxc_l_tmp_load_result_n1838 == NULL)
                      {
                        abort();
                      }
                      struct hxc_caxecraft_scenario_VoxelPoint hxc_l_tmp_load_result_n1839 = hxc_l_placement;
                      enum hxc_caxecraft_domain_BlockKind hxc_l_tmp_load_result_n1840 = hxc_l_selectedBlock;
                      bool hxc_l_tmp_instance_call_result_n1842 = hxc_caxecraft_domain_GameSession_rulesHaveRoomForBlockChange(hxc_l_tmp_load_result_n1838, hxc_l_tmp_load_result_n1839, hxc_l_tmp_load_result_n1840, hxc_l_placementItemType);
                      hxc_l_tmp_short_circuit_result_n571 = !hxc_l_tmp_instance_call_result_n1842;
                    }
                    if (hxc_l_tmp_short_circuit_result_n571)
                    {
                      struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n1844 = hxc_l_levelProblems;
                      hxc_l_tmp_static_call_argument_1_owner_n572 = (struct hxc_caxecraft_app_LevelProblem){ .hxc_tag = hxc_caxecraft_app_LevelProblem_RulesBusy };
                      struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_borrow_result_n1846 = hxc_l_tmp_static_call_argument_1_owner_n572;
                      hxc_string hxc_l_tmp_load_result_n1847 = hxc_l_levelLabel;
                      hxc_l_gc_roots[565] = (const void *)hxc_l_uiCatalog;
                      hxc_caxecraft_app_CaxecraftApp_showLevelProblem(hxc_l_tmp_load_result_n1844, hxc_l_tmp_static_call_argument_1_borrow_result_n1846, hxc_l_tmp_load_result_n1847, hxc_l_uiCatalog);
                      hxc_enum_d1b7194a_destroy(&hxc_l_tmp_static_call_argument_1_owner_n572);
                    }
                    else
                    {
                      hxc_l_placementBlockedFrames = 60;
                      hxc_l_placementAboveLevel = hxc_l_placement.hxc_y >= 16;
                    }
                  }
                  else
                  {
                    if (hxc_l_self == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_app_TerrainRenderer *hxc_l_tmp_owned_class_field_address_n1850 = &(*hxc_l_self).hxc_terrainRenderer;
                    struct hxc_caxecraft_app_TerrainChunkCache *hxc_l_tmp_owned_class_field_address_n1851 = &(*hxc_l_tmp_owned_class_field_address_n1850).hxc_cache;
                    hxc_caxecraft_app_TerrainChunkCache_invalidate(hxc_l_tmp_owned_class_field_address_n1851, hxc_l_placement);
                    struct hxc_caxecraft_audio_GameAudio *hxc_l_tmp_load_result_n1853 = hxc_l_audio;
                    hxc_l_gc_roots[563] = (const void *)hxc_l_tmp_load_result_n1853;
                    if (hxc_l_tmp_load_result_n1853 == NULL)
                    {
                      abort();
                    }
                    hxc_caxecraft_audio_GameAudio_play(hxc_l_tmp_load_result_n1853, (hxc_string){ (const uint8_t *)"place", 5, true, NULL });
                    if (hxc_l_selectedMode == 1)
                    {
                      struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_call_result_n1856 = hxc_caxecraft_gameplay_Inventory_consumeSelected(hxc_l_inventory);
                      hxc_record_87f21908_destroy(&hxc_l_inventory);
                      hxc_l_inventory = hxc_l_tmp_call_result_n1856;
                    }
                  }
                  if (hxc_string_release(&hxc_l_placementItemType) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                }
              }
            }
            hxc_record_e0ea4e01_destroy(&hxc_l_recovery);
            if (hxc_string_release(&hxc_l_selectedItemType) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_optional_455d283d_destroy(&hxc_l_selectedItem);
          }
        }
        if (hxc_l_placementBlockedFrames > 0)
        {
          hxc_l_placementBlockedFrames = hxc_i32_subtract_wrapping(hxc_l_placementBlockedFrames, 1);
        }
        bool hxc_l_tmp_call_result_n1860 = hxc_caxecraft_app_AppScreen_pausesSimulation(hxc_l_screen);
        if (!hxc_l_tmp_call_result_n1860)
        {
          struct hxc_array_ref *hxc_l_tmp_load_result_n1861 = hxc_l_itemDrops;
          double hxc_l_tmp_record_field_load_result_n1862 = hxc_l_character.hxc_body.hxc_x;
          double hxc_l_tmp_record_field_load_result_n1863 = hxc_l_character.hxc_body.hxc_y;
          bool hxc_l_tmp_call_result_n1865 = hxc_caxecraft_gameplay_ItemDrop_anyInRange(hxc_l_tmp_load_result_n1861, hxc_l_tmp_record_field_load_result_n1862, hxc_l_tmp_record_field_load_result_n1863, hxc_l_character.hxc_body.hxc_z);
          if (hxc_l_tmp_call_result_n1865)
          {
            struct hxc_array_ref *hxc_l_tmp_load_result_n1866 = hxc_l_itemDrops;
            struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_load_result_n1867 = hxc_l_inventory;
            double hxc_l_tmp_record_field_load_result_n1868 = hxc_l_character.hxc_body.hxc_x;
            double hxc_l_tmp_record_field_load_result_n1869 = hxc_l_character.hxc_body.hxc_y;
            struct hxc_caxecraft_gameplay_DropCollection hxc_l_tmp_call_result_n1871 = hxc_caxecraft_gameplay_ItemDrop_collectInRange(hxc_l_tmp_load_result_n1866, hxc_l_tmp_load_result_n1867, hxc_l_tmp_record_field_load_result_n1868, hxc_l_tmp_record_field_load_result_n1869, hxc_l_character.hxc_body.hxc_z);
            hxc_l_collection_h68880e2650e8 = hxc_l_tmp_call_result_n1871;
            struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owner_n574 = hxc_l_collection_h68880e2650e8.hxc_inventory;
            if (hxc_record_87f21908_retain(&hxc_l_tmp_record_assignment_replacement_owner_n574) != HXC_STATUS_OK)
            {
              abort();
            }
            struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owned_load_result_n1873 = hxc_l_tmp_record_assignment_replacement_owner_n574;
            hxc_record_87f21908_destroy(&hxc_l_inventory);
            hxc_l_inventory = hxc_l_tmp_record_assignment_replacement_owned_load_result_n1873;
            struct hxc_array_ref *hxc_l_tmp_array_local_assignment_replacement_owner_n575 = hxc_l_collection_h68880e2650e8.hxc_remaining;
            if (hxc_array_ref_retain(hxc_l_tmp_array_local_assignment_replacement_owner_n575) != HXC_STATUS_OK)
            {
              abort();
            }
            struct hxc_array_ref *hxc_l_tmp_array_local_assignment_replacement_owned_load_result_n1875 = hxc_l_tmp_array_local_assignment_replacement_owner_n575;
            if (hxc_array_ref_release(hxc_l_itemDrops) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_itemDrops = hxc_l_tmp_array_local_assignment_replacement_owned_load_result_n1875;
            if (hxc_l_collection_h68880e2650e8.hxc_collected > 0)
            {
              struct hxc_caxecraft_audio_GameAudio *hxc_l_tmp_load_result_n1877 = hxc_l_audio;
              hxc_l_gc_roots[566] = (const void *)hxc_l_tmp_load_result_n1877;
              if (hxc_l_tmp_load_result_n1877 == NULL)
              {
                abort();
              }
              hxc_caxecraft_audio_GameAudio_play(hxc_l_tmp_load_result_n1877, (hxc_string){ (const uint8_t *)"pick-up", 7, true, NULL });
              hxc_l_pickupAmount = hxc_l_collection_h68880e2650e8.hxc_healingCollected;
              hxc_l_pickupFrames = 90;
            }
            if (hxc_l_collection_h68880e2650e8.hxc_refused != 0)
            {
              hxc_l_inventoryFullReason = hxc_l_collection_h68880e2650e8.hxc_refused;
              hxc_l_inventoryFullFrames = 90;
            }
            hxc_record_b8a35c99_destroy(&hxc_l_collection_h68880e2650e8);
          }
        }
        if (hxc_l_strikeHitFrames > 0)
        {
          hxc_l_strikeHitFrames = hxc_i32_subtract_wrapping(hxc_l_strikeHitFrames, 1);
        }
        if (hxc_l_enemyDefeatedFrames > 0)
        {
          hxc_l_enemyDefeatedFrames = hxc_i32_subtract_wrapping(hxc_l_enemyDefeatedFrames, 1);
        }
        if (hxc_l_pickupFrames > 0)
        {
          hxc_l_pickupFrames = hxc_i32_subtract_wrapping(hxc_l_pickupFrames, 1);
        }
        if (hxc_l_inventoryFullFrames > 0)
        {
          hxc_l_inventoryFullFrames = hxc_i32_subtract_wrapping(hxc_l_inventoryFullFrames, 1);
          if (hxc_l_inventoryFullFrames == 0)
          {
            hxc_l_inventoryFullReason = 0;
          }
        }
        if (hxc_l_recoveryFeedbackFrames > 0)
        {
          hxc_l_recoveryFeedbackFrames = hxc_i32_subtract_wrapping(hxc_l_recoveryFeedbackFrames, 1);
        }
        if (hxc_l_aquaticEquipmentFrames > 0)
        {
          hxc_l_aquaticEquipmentFrames = hxc_i32_subtract_wrapping(hxc_l_aquaticEquipmentFrames, 1);
        }
        struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1894 = hxc_l_session;
        hxc_l_gc_roots[567] = (const void *)hxc_l_tmp_load_result_n1894;
        if (hxc_l_tmp_load_result_n1894 == NULL)
        {
          abort();
        }
        struct hxc_caxecraft_domain_GameView hxc_l_tmp_instance_call_result_n1895 = hxc_caxecraft_domain_GameSession_view(hxc_l_tmp_load_result_n1894);
        hxc_l_committedView = hxc_l_tmp_instance_call_result_n1895;
        if (!hxc_l_committedView.hxc_valid)
        {
          hxc_l_levelFault = true;
        }
        else
        {
          hxc_l_character = hxc_l_committedView.hxc_localPlayer;
        }
        hxc_l_wornEquipment = hxc_l_committedView.hxc_aquaticEquipment;
        if (hxc_optional_9b155619_retain(&hxc_l_wornEquipment) != HXC_STATUS_OK)
        {
          abort();
        }
        struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1899 = hxc_l_session;
        hxc_l_gc_roots[568] = (const void *)hxc_l_tmp_load_result_n1899;
        struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1900 = hxc_l_levelView;
        hxc_l_gc_roots[569] = (const void *)hxc_l_tmp_load_result_n1900;
        struct hxc_array_ref *hxc_l_tmp_load_result_n1901 = hxc_l_itemDrops;
        struct hxc_caxecraft_app_PickupTarget hxc_l_tmp_call_result_n1903 = hxc_caxecraft_app_PickupTarget_aimedPickup(hxc_l_tmp_load_result_n1899, hxc_l_tmp_load_result_n1900, hxc_l_tmp_load_result_n1901, hxc_l_interactionView);
        struct hxc_caxecraft_app_PickupTarget hxc_l_aimed = hxc_l_tmp_call_result_n1903;
        struct hxc_caxecraft_app_PickupTarget hxc_l_tmp_load_result_n1904 = hxc_l_aimed;
        enum hxc_caxecraft_app_InteractionPrompt hxc_l_tmp_conditional_result_n579 = { 0 };
        if (hxc_l_tmp_load_result_n1904.hxc_tag == hxc_caxecraft_app_PickupTarget_NoPickup)
        {
          struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1905 = hxc_l_session;
          hxc_l_gc_roots[570] = (const void *)hxc_l_tmp_load_result_n1905;
          hxc_l_gc_roots[571] = (const void *)hxc_l_levelView;
          struct hxc_caxecraft_app_AvailableInteractionTarget hxc_l_tmp_call_result_n1907 = hxc_caxecraft_app_AvailableInteraction_nearestAvailableInteraction(hxc_l_tmp_load_result_n1905, hxc_l_levelView);
          hxc_l_tmp_static_call_argument_0_owner_n580 = hxc_l_tmp_call_result_n1907;
          enum hxc_caxecraft_app_InteractionPrompt hxc_l_tmp_call_result_n1909 = hxc_caxecraft_app_AvailableInteraction_promptForAvailableInteraction(hxc_l_tmp_static_call_argument_0_owner_n580);
          hxc_l_tmp_conditional_result_n579 = hxc_l_tmp_call_result_n1909;
          hxc_enum_e13ea882_destroy(&hxc_l_tmp_static_call_argument_0_owner_n580);
        }
        else
        {
          hxc_l_tmp_conditional_result_n579 = hxc_caxecraft_app_InteractionPrompt_PickupInteractionPrompt;
        }
        hxc_l_availableInteractionPrompt = hxc_l_tmp_conditional_result_n579;
        struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1912 = hxc_l_session;
        hxc_l_gc_roots[572] = (const void *)hxc_l_tmp_load_result_n1912;
        if (hxc_l_tmp_load_result_n1912 == NULL)
        {
          abort();
        }
        struct hxc_array_ref *hxc_l_tmp_instance_call_result_n1913 = hxc_caxecraft_domain_GameSession_actorControllerStateSnapshots(hxc_l_tmp_load_result_n1912);
        hxc_l_presentationActorPhases = hxc_l_tmp_instance_call_result_n1913;
        struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1914 = hxc_l_session;
        hxc_l_gc_roots[573] = (const void *)hxc_l_tmp_load_result_n1914;
        struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1915 = hxc_l_levelView;
        hxc_l_gc_roots[574] = (const void *)hxc_l_tmp_load_result_n1915;
        struct hxc_array_ref *hxc_l_tmp_call_result_n1917 = hxc_caxecraft_app_EnemyRoster_observeEnemies(hxc_l_tmp_load_result_n1914, hxc_l_tmp_load_result_n1915, hxc_l_presentationActorPhases);
        hxc_l_presentationEnemies = hxc_l_tmp_call_result_n1917;
        struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1918 = hxc_l_session;
        hxc_l_gc_roots[575] = (const void *)hxc_l_tmp_load_result_n1918;
        struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1919 = hxc_l_levelView;
        hxc_l_gc_roots[576] = (const void *)hxc_l_tmp_load_result_n1919;
        bool hxc_l_tmp_call_result_n1921 = hxc_caxecraft_app_CaxecraftApp_dialogueActorsAreValid(hxc_l_tmp_load_result_n1918, hxc_l_tmp_load_result_n1919, hxc_l_presentationActorPhases);
        bool hxc_l_tmp_short_circuit_result_n583 = !hxc_l_tmp_call_result_n1921;
        if (!!hxc_l_tmp_call_result_n1921)
        {
          bool hxc_l_tmp_array_reference_equality_result_n584 = hxc_l_presentationEnemies == NULL;
          hxc_l_tmp_short_circuit_result_n583 = hxc_l_tmp_array_reference_equality_result_n584;
        }
        if (hxc_l_tmp_short_circuit_result_n583)
        {
          hxc_l_levelFault = true;
        }
        bool hxc_l_tmp_array_reference_equality_result_n585 = hxc_l_presentationEnemies == NULL;
        bool hxc_l_tmp_array_reference_equality_result_result_n1926 = hxc_l_tmp_array_reference_equality_result_n585;
        struct hxc_array_ref *hxc_l_tmp_conditional_managed_result_n586 = { 0 };
        if (hxc_l_tmp_array_reference_equality_result_result_n1926)
        {
          struct hxc_array_ref *hxc_l_tmp_array_create_result_n1927 = NULL;
          if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(struct hxc_caxecraft_app_EnemyObservation), _Alignof(struct hxc_caxecraft_app_EnemyObservation), NULL, hxc_array_f2c6be20_element_copy, hxc_array_f2c6be20_element_assign, hxc_array_f2c6be20_element_destroy }, &hxc_l_tmp_array_create_result_n1927) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_l_tmp_conditional_managed_result_n586 = hxc_l_tmp_array_create_result_n1927;
        }
        else
        {
          hxc_l_tmp_conditional_managed_result_n586 = hxc_l_presentationEnemies;
          if (hxc_array_ref_retain(hxc_l_tmp_conditional_managed_result_n586) != HXC_STATUS_OK)
          {
            abort();
          }
        }
        struct hxc_array_ref *hxc_l_tmp_conditional_managed_move_result_n1929 = hxc_l_tmp_conditional_managed_result_n586;
        if (hxc_array_ref_release(hxc_l_enemies) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_enemies = hxc_l_tmp_conditional_managed_move_result_n1929;
        struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1930 = hxc_l_session;
        hxc_l_gc_roots[577] = (const void *)hxc_l_tmp_load_result_n1930;
        hxc_l_gc_roots[578] = (const void *)hxc_l_levelView;
        struct hxc_array_ref *hxc_l_tmp_call_result_n1932 = hxc_caxecraft_app_CaxecraftApp_dialogueActorSnapshots(hxc_l_tmp_load_result_n1930, hxc_l_levelView);
        hxc_l_dialogueActors = hxc_l_tmp_call_result_n1932;
        int32_t hxc_l_completedTicks = hxc_l_committedView.hxc_completedTicks;
        if (hxc_l_resetMotionThisFrame)
        {
          struct hxc_caxecraft_app_MotionHistory hxc_l_tmp_call_result_n1936 = hxc_caxecraft_app_MotionInterpolation_start(hxc_l_character.hxc_body);
          hxc_l_motionHistory = hxc_l_tmp_call_result_n1936;
        }
        struct hxc_caxecraft_app_MotionHistory hxc_l_tmp_load_result_n1937 = hxc_l_motionHistory;
        struct hxc_caxecraft_domain_CompanionPoint hxc_l_tmp_call_result_n1939 = hxc_caxecraft_app_MotionInterpolation_sample(hxc_l_tmp_load_result_n1937, hxc_l_accumulator, 0.05);
        struct hxc_caxecraft_domain_CompanionPoint hxc_l_renderPosition = hxc_l_tmp_call_result_n1939;
        double hxc_l_tmp_record_field_load_result_n1940 = hxc_l_renderPosition.hxc_x;
        double hxc_l_tmp_record_field_load_result_n1941 = hxc_l_renderPosition.hxc_y;
        struct hxc_caxecraft_domain_CharacterBody hxc_l_tmp_call_result_n1943 = hxc_caxecraft_domain_CharacterPhysics_body(hxc_l_tmp_record_field_load_result_n1940, hxc_l_tmp_record_field_load_result_n1941, hxc_l_renderPosition.hxc_z);
        struct hxc_caxecraft_domain_CharacterBody hxc_l_presentationBody = hxc_l_tmp_call_result_n1943;
        struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1944 = hxc_l_session;
        hxc_l_gc_roots[579] = (const void *)hxc_l_tmp_load_result_n1944;
        if (hxc_l_tmp_load_result_n1944 == NULL)
        {
          abort();
        }
        enum hxc_caxecraft_domain_PlayerCameraMode hxc_l_tmp_load_result_n1945 = hxc_l_cameraMode;
        struct hxc_caxecraft_domain_CharacterBody hxc_l_tmp_load_result_n1946 = hxc_l_presentationBody;
        double hxc_l_tmp_load_result_n1947 = hxc_l_lookX;
        double hxc_l_tmp_load_result_n1948 = hxc_l_lookY;
        struct hxc_caxecraft_domain_PlayerCameraView hxc_l_tmp_instance_call_result_n1950 = hxc_caxecraft_domain_GameSession_playerCamera(hxc_l_tmp_load_result_n1944, hxc_l_tmp_load_result_n1945, hxc_l_tmp_load_result_n1946, hxc_l_tmp_load_result_n1947, hxc_l_tmp_load_result_n1948, hxc_l_lookZ);
        struct hxc_caxecraft_domain_PlayerCameraView hxc_l_cameraView = hxc_l_tmp_instance_call_result_n1950;
        double hxc_l_eyeX = hxc_l_cameraView.hxc_positionX;
        double hxc_l_eyeY = hxc_l_cameraView.hxc_positionY;
        double hxc_l_eyeZ = hxc_l_cameraView.hxc_positionZ;
        double hxc_l_tmp_load_result_n1954 = hxc_l_eyeX;
        double hxc_l_tmp_load_result_n1955 = hxc_l_eyeY;
        struct Vector3 hxc_l_this1_h98cfbf97da99 = (struct Vector3){ .x = (float)hxc_l_tmp_load_result_n1954, .y = (float)hxc_l_tmp_load_result_n1955, .z = (float)hxc_l_eyeZ };
        double hxc_l_y_hc5d14c9fa5e8 = hxc_l_cameraView.hxc_targetY;
        double hxc_l_z_h9bdb650bf235 = hxc_l_cameraView.hxc_targetZ;
        struct Vector3 hxc_l_tmp_load_result_n1960 = hxc_l_this1_h98cfbf97da99;
        double hxc_l_tmp_record_field_load_result_n1961 = hxc_l_cameraView.hxc_targetX;
        double hxc_l_tmp_load_result_n1962 = hxc_l_y_hc5d14c9fa5e8;
        struct Camera3D hxc_l_camera = (struct Camera3D){ .position = hxc_l_tmp_load_result_n1960, .target = (struct Vector3){ .x = (float)hxc_l_tmp_record_field_load_result_n1961, .y = (float)hxc_l_tmp_load_result_n1962, .z = (float)hxc_l_z_h9bdb650bf235 }, .up = (struct Vector3){ .x = (float)0.0, .y = (float)1.0, .z = (float)0.0 }, .fovy = (float)70.0, .projection = 0 };
        BeginDrawing();
        if (hxc_l_onTitle)
        {
          hxc_string hxc_l_tmp_call_result_n1969 = hxc_caxecraft_localization_UiTypes_scenarioLocale(hxc_l_locale);
          hxc_l_locale1_h6eb1c828c211 = hxc_l_tmp_call_result_n1969;
          struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1970 = hxc_l_levelView;
          hxc_l_gc_roots[580] = (const void *)hxc_l_tmp_load_result_n1970;
          if (hxc_l_tmp_load_result_n1970 == NULL)
          {
            abort();
          }
          struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n1971 = (*hxc_l_tmp_load_result_n1970).hxc_levelPresentation;
          hxc_l_gc_roots[581] = (const void *)hxc_l_tmp_class_field_load_result_n1971;
          if (hxc_l_tmp_class_field_load_result_n1971 == NULL)
          {
            abort();
          }
          hxc_string hxc_l_tmp_instance_call_result_n1973 = hxc_caxecraft_content_RuntimeLevelPresentation_message(hxc_l_tmp_class_field_load_result_n1971, (hxc_string){ (const uint8_t *)"adventure_tagline", 17, true, NULL }, hxc_l_locale1_h6eb1c828c211);
          hxc_l_adventureTagline = hxc_l_tmp_instance_call_result_n1973;
          int32_t hxc_l_tmp_native_call_result_n1974 = GetScreenWidth();
          int32_t hxc_l_width_hf3064da73e1c = (int32_t)hxc_l_tmp_native_call_result_n1974;
          int32_t hxc_l_tmp_native_call_result_n1975 = GetScreenHeight();
          int32_t hxc_l_height_h5b62a97e473a = (int32_t)hxc_l_tmp_native_call_result_n1975;
          if (hxc_l_titleTextureReady)
          {
            struct Color hxc_l_this1_h3d5f6d3e3e00 = (struct Color){ .r = 255, .g = 255, .b = 255, .a = 255 };
            struct Texture hxc_l_tmp_load_result_n1978 = hxc_l_titleTexture;
            double hxc_l_imageAspect = hxc_f64_divide_zero_safe((double)(int32_t)hxc_l_tmp_load_result_n1978.width, (double)(int32_t)hxc_l_titleTexture.height);
            int32_t hxc_l_tmp_load_result_n1982 = hxc_l_width_hf3064da73e1c;
            double hxc_l_screenAspect = hxc_f64_divide_zero_safe((double)hxc_l_tmp_load_result_n1982, (double)hxc_l_height_h5b62a97e473a);
            double hxc_l_sourceX = 0.0;
            double hxc_l_sourceY = 0.0;
            double hxc_l_sourceWidth = (double)(int32_t)hxc_l_titleTexture.width;
            double hxc_l_sourceHeight = (double)(int32_t)hxc_l_titleTexture.height;
            double hxc_l_tmp_load_result_n1988 = hxc_l_screenAspect;
            if (hxc_l_tmp_load_result_n1988 > hxc_l_imageAspect)
            {
              struct Texture hxc_l_tmp_load_result_n1990 = hxc_l_titleTexture;
              hxc_l_sourceHeight = hxc_f64_divide_zero_safe((double)(int32_t)hxc_l_tmp_load_result_n1990.width, hxc_l_screenAspect);
              struct Texture hxc_l_tmp_load_result_n1993 = hxc_l_titleTexture;
              hxc_l_sourceY = ((double)(int32_t)hxc_l_tmp_load_result_n1993.height - hxc_l_sourceHeight) * 0.5;
            }
            else
            {
              struct Texture hxc_l_tmp_load_result_n1996 = hxc_l_titleTexture;
              hxc_l_sourceWidth = (double)(int32_t)hxc_l_tmp_load_result_n1996.height * hxc_l_screenAspect;
              struct Texture hxc_l_tmp_load_result_n1999 = hxc_l_titleTexture;
              hxc_l_sourceX = ((double)(int32_t)hxc_l_tmp_load_result_n1999.width - hxc_l_sourceWidth) * 0.5;
            }
            struct Texture hxc_l_tmp_load_result_n2002 = hxc_l_titleTexture;
            double hxc_l_tmp_load_result_n2003 = hxc_l_sourceX;
            double hxc_l_tmp_load_result_n2004 = hxc_l_sourceY;
            double hxc_l_tmp_load_result_n2005 = hxc_l_sourceWidth;
            double hxc_l_tmp_load_result_n2006 = hxc_l_sourceHeight;
            int32_t hxc_l_tmp_load_result_n2008 = hxc_l_width_hf3064da73e1c;
            int32_t hxc_l_tmp_load_result_n2009 = hxc_l_height_h5b62a97e473a;
            DrawTexturePro(hxc_l_tmp_load_result_n2002, (struct Rectangle){ .x = (float)hxc_l_tmp_load_result_n2003, .y = (float)hxc_l_tmp_load_result_n2004, .width = (float)hxc_l_tmp_load_result_n2005, .height = (float)hxc_l_tmp_load_result_n2006 }, (struct Rectangle){ .x = (float)0.0, .y = (float)0.0, .width = (float)((double)hxc_l_tmp_load_result_n2008 + 0.0), .height = (float)((double)hxc_l_tmp_load_result_n2009 + 0.0) }, (struct Vector2){ .x = (float)0.0, .y = (float)0.0 }, (float)0.0, hxc_l_this1_h3d5f6d3e3e00);
          }
          else
          {
            ClearBackground((struct Color){ .r = 126, .g = 190, .b = 201, .a = 255 });
          }
          struct Color hxc_l_this1_hdb4de7da02a1 = (struct Color){ .r = 4, .g = 14, .b = 23, .a = 132 };
          int32_t hxc_l_tmp_load_result_n2015 = hxc_l_width_hf3064da73e1c;
          int32_t hxc_l_tmp_load_result_n2016 = hxc_l_height_h5b62a97e473a;
          DrawRectangle((int32_t)0, (int32_t)0, (int32_t)hxc_l_tmp_load_result_n2015, (int32_t)hxc_l_tmp_load_result_n2016, hxc_l_this1_hdb4de7da02a1);
          if (hxc_l_wordmarkTextureReady)
          {
            int32_t hxc_l_centerX = hxc_l_width_hf3064da73e1c / 2;
            int32_t hxc_l_tmp_call_result_n2021 = hxc_caxecraft_app_TitleMenu_wordmarkHeight(hxc_l_height_h5b62a97e473a);
            int32_t hxc_l_maximumHeight = hxc_l_tmp_call_result_n2021;
            struct Color hxc_l_this1_hfd772d799f26 = (struct Color){ .r = 255, .g = 255, .b = 255, .a = 255 };
            double hxc_l_widthScale = hxc_f64_divide_zero_safe((double)560, (double)(int32_t)hxc_l_wordmarkTexture.width);
            int32_t hxc_l_tmp_load_result_n2025 = hxc_l_maximumHeight;
            double hxc_l_heightScale = hxc_f64_divide_zero_safe((double)hxc_l_tmp_load_result_n2025, (double)(int32_t)hxc_l_wordmarkTexture.height);
            double hxc_l_tmp_load_result_n2028 = hxc_l_heightScale;
            double hxc_l_tmp_load_result_n2029 = hxc_l_widthScale;
            double hxc_l_tmp_conditional_result_n617 = 0.0;
            if (hxc_l_tmp_load_result_n2028 < hxc_l_tmp_load_result_n2029)
            {
              hxc_l_tmp_conditional_result_n617 = hxc_l_heightScale;
            }
            else
            {
              hxc_l_tmp_conditional_result_n617 = hxc_l_widthScale;
            }
            double hxc_l_scale = hxc_l_tmp_conditional_result_n617;
            struct Texture hxc_l_tmp_load_result_n2033 = hxc_l_wordmarkTexture;
            double hxc_l_width_h167291496bb8 = (double)(int32_t)hxc_l_tmp_load_result_n2033.width * hxc_l_scale;
            struct Texture hxc_l_tmp_load_result_n2036 = hxc_l_wordmarkTexture;
            double hxc_l_height_h053ceb40b5d3 = (double)(int32_t)hxc_l_tmp_load_result_n2036.height * hxc_l_scale;
            double hxc_l_width1 = (double)(int32_t)hxc_l_wordmarkTexture.width + 0.0;
            double hxc_l_height1 = (double)(int32_t)hxc_l_wordmarkTexture.height + 0.0;
            struct Texture hxc_l_tmp_load_result_n2043 = hxc_l_wordmarkTexture;
            double hxc_l_tmp_load_result_n2044 = hxc_l_width1;
            double hxc_l_tmp_load_result_n2045 = hxc_l_height1;
            int32_t hxc_l_tmp_load_result_n2047 = hxc_l_centerX;
            double hxc_l_tmp_load_result_n2048 = hxc_l_width_h167291496bb8;
            double hxc_l_tmp_load_result_n2049 = hxc_l_width_h167291496bb8;
            double hxc_l_tmp_load_result_n2050 = hxc_l_height_h053ceb40b5d3;
            DrawTexturePro(hxc_l_tmp_load_result_n2043, (struct Rectangle){ .x = (float)0.0, .y = (float)0.0, .width = (float)hxc_l_tmp_load_result_n2044, .height = (float)hxc_l_tmp_load_result_n2045 }, (struct Rectangle){ .x = (float)((double)hxc_l_tmp_load_result_n2047 - hxc_l_tmp_load_result_n2048 * 0.5), .y = (float)28.0, .width = (float)hxc_l_tmp_load_result_n2049, .height = (float)hxc_l_tmp_load_result_n2050 }, (struct Vector2){ .x = (float)0.0, .y = (float)0.0 }, (float)0.0, hxc_l_this1_hfd772d799f26);
          }
          else
          {
            int32_t hxc_l_x = hxc_i32_subtract_wrapping(hxc_l_width_hf3064da73e1c / 2, 92);
            struct Color hxc_l_this1_hc8c3720203d0 = (struct Color){ .r = 242, .g = 249, .b = 245, .a = 255 };
            struct hxc_caxecraft_app_UiText *hxc_l_tmp_load_result_n2056 = hxc_l_ui;
            hxc_l_gc_roots[582] = (const void *)hxc_l_tmp_load_result_n2056;
            if (hxc_l_tmp_load_result_n2056 == NULL)
            {
              abort();
            }
            struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n2057 = hxc_l_uiCatalog;
            hxc_l_gc_roots[583] = (const void *)hxc_l_tmp_load_result_n2057;
            if (hxc_l_tmp_load_result_n2057 == NULL)
            {
              abort();
            }
            hxc_string hxc_l_tmp_instance_call_result_n2059 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_tmp_load_result_n2057, hxc_l_locale, (hxc_string){ (const uint8_t *)"title_fallback", 14, true, NULL });
            hxc_l_tmp_instance_call_argument_0_owner_n624 = hxc_l_tmp_instance_call_result_n2059;
            hxc_string hxc_l_tmp_instance_call_argument_0_borrow_result_n2060 = hxc_l_tmp_instance_call_argument_0_owner_n624;
            int32_t hxc_l_tmp_load_result_n2061 = hxc_l_x;
            hxc_caxecraft_app_UiText_draw(hxc_l_tmp_load_result_n2056, hxc_l_tmp_instance_call_argument_0_borrow_result_n2060, hxc_l_tmp_load_result_n2061, 52, 34, hxc_l_this1_hc8c3720203d0);
            if (hxc_string_release(&hxc_l_tmp_instance_call_argument_0_owner_n624) != HXC_STATUS_OK)
            {
              abort();
            }
          }
          hxc_l_gc_roots[584] = (const void *)hxc_l_ui;
          struct hxc_caxecraft_app_UiText *hxc_l_tmp_static_call_argument_0_n625 = hxc_l_ui;
          int32_t hxc_l_tmp_static_call_argument_1_n626 = hxc_l_width_hf3064da73e1c;
          int32_t hxc_l_tmp_static_call_argument_2_n627 = hxc_i32_subtract_wrapping(hxc_l_height_h5b62a97e473a, 293);
          int32_t hxc_l_tmp_static_call_argument_3_n628 = 0;
          struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n2066 = hxc_l_uiCatalog;
          hxc_l_gc_roots[585] = (const void *)hxc_l_tmp_load_result_n2066;
          if (hxc_l_tmp_load_result_n2066 == NULL)
          {
            abort();
          }
          hxc_string hxc_l_tmp_instance_call_result_n2068 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_tmp_load_result_n2066, hxc_l_locale, (hxc_string){ (const uint8_t *)"menu_creative", 13, true, NULL });
          hxc_l_tmp_static_call_argument_4_owner_n629 = hxc_l_tmp_instance_call_result_n2068;
          hxc_string hxc_l_tmp_static_call_argument_4_n630 = hxc_l_tmp_static_call_argument_4_owner_n629;
          bool hxc_l_tmp_load_result_n2070 = hxc_l_myWorldsHighlighted;
          bool hxc_l_tmp_short_circuit_result_n631 = !hxc_l_tmp_load_result_n2070;
          if (!hxc_l_tmp_load_result_n2070)
          {
            hxc_l_tmp_short_circuit_result_n631 = hxc_l_selectedMode == 0;
          }
          bool hxc_l_tmp_short_circuit_load_result_n2072 = hxc_l_tmp_short_circuit_result_n631;
          struct hxc_caxecraft_app_UiText *hxc_l_tmp_static_call_argument_0_load_result_n2073 = hxc_l_tmp_static_call_argument_0_n625;
          hxc_l_gc_roots[586] = (const void *)hxc_l_tmp_static_call_argument_0_load_result_n2073;
          int32_t hxc_l_tmp_static_call_argument_1_load_result_n2074 = hxc_l_tmp_static_call_argument_1_n626;
          int32_t hxc_l_tmp_static_call_argument_2_load_result_n2075 = hxc_l_tmp_static_call_argument_2_n627;
          int32_t hxc_l_tmp_static_call_argument_3_load_result_n2076 = hxc_l_tmp_static_call_argument_3_n628;
          hxc_caxecraft_app_ChoiceButtons_drawChoiceButton(hxc_l_tmp_static_call_argument_0_load_result_n2073, hxc_l_tmp_static_call_argument_1_load_result_n2074, hxc_l_tmp_static_call_argument_2_load_result_n2075, hxc_l_tmp_static_call_argument_3_load_result_n2076, hxc_l_tmp_static_call_argument_4_n630, hxc_l_tmp_short_circuit_load_result_n2072, true);
          hxc_l_gc_roots[587] = (const void *)hxc_l_ui;
          struct hxc_caxecraft_app_UiText *hxc_l_tmp_static_call_argument_0_n632 = hxc_l_ui;
          int32_t hxc_l_tmp_static_call_argument_1_n633 = hxc_l_width_hf3064da73e1c;
          int32_t hxc_l_tmp_static_call_argument_2_n634 = hxc_i32_subtract_wrapping(hxc_l_height_h5b62a97e473a, 293);
          int32_t hxc_l_tmp_static_call_argument_3_n635 = 1;
          struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n2081 = hxc_l_uiCatalog;
          hxc_l_gc_roots[588] = (const void *)hxc_l_tmp_load_result_n2081;
          if (hxc_l_tmp_load_result_n2081 == NULL)
          {
            abort();
          }
          hxc_string hxc_l_tmp_instance_call_result_n2083 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_tmp_load_result_n2081, hxc_l_locale, (hxc_string){ (const uint8_t *)"menu_adventure", 14, true, NULL });
          hxc_l_tmp_static_call_argument_4_owner_n636 = hxc_l_tmp_instance_call_result_n2083;
          hxc_string hxc_l_tmp_static_call_argument_4_n637 = hxc_l_tmp_static_call_argument_4_owner_n636;
          bool hxc_l_tmp_load_result_n2085 = hxc_l_myWorldsHighlighted;
          bool hxc_l_tmp_short_circuit_result_n638 = !hxc_l_tmp_load_result_n2085;
          if (!hxc_l_tmp_load_result_n2085)
          {
            hxc_l_tmp_short_circuit_result_n638 = hxc_l_selectedMode == 1;
          }
          bool hxc_l_tmp_short_circuit_load_result_n2087 = hxc_l_tmp_short_circuit_result_n638;
          struct hxc_caxecraft_app_UiText *hxc_l_tmp_static_call_argument_0_load_result_n2088 = hxc_l_tmp_static_call_argument_0_n632;
          hxc_l_gc_roots[589] = (const void *)hxc_l_tmp_static_call_argument_0_load_result_n2088;
          int32_t hxc_l_tmp_static_call_argument_1_load_result_n2089 = hxc_l_tmp_static_call_argument_1_n633;
          int32_t hxc_l_tmp_static_call_argument_2_load_result_n2090 = hxc_l_tmp_static_call_argument_2_n634;
          int32_t hxc_l_tmp_static_call_argument_3_load_result_n2091 = hxc_l_tmp_static_call_argument_3_n635;
          hxc_caxecraft_app_ChoiceButtons_drawChoiceButton(hxc_l_tmp_static_call_argument_0_load_result_n2088, hxc_l_tmp_static_call_argument_1_load_result_n2089, hxc_l_tmp_static_call_argument_2_load_result_n2090, hxc_l_tmp_static_call_argument_3_load_result_n2091, hxc_l_tmp_static_call_argument_4_n637, hxc_l_tmp_short_circuit_load_result_n2087, true);
          struct hxc_caxecraft_app_UiText *hxc_l_tmp_load_result_n2093 = hxc_l_ui;
          hxc_l_gc_roots[590] = (const void *)hxc_l_tmp_load_result_n2093;
          int32_t hxc_l_tmp_load_result_n2094 = hxc_l_width_hf3064da73e1c;
          int32_t hxc_l_tmp_load_result_n2095 = hxc_l_height_h5b62a97e473a;
          struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n2096 = hxc_l_uiCatalog;
          hxc_l_gc_roots[591] = (const void *)hxc_l_tmp_load_result_n2096;
          if (hxc_l_tmp_load_result_n2096 == NULL)
          {
            abort();
          }
          hxc_string hxc_l_tmp_instance_call_result_n2098 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_tmp_load_result_n2096, hxc_l_locale, (hxc_string){ (const uint8_t *)"menu_editor", 11, true, NULL });
          hxc_l_tmp_static_call_argument_4_owner_n639 = hxc_l_tmp_instance_call_result_n2098;
          hxc_string hxc_l_tmp_static_call_argument_4_borrow_result_n2099 = hxc_l_tmp_static_call_argument_4_owner_n639;
          hxc_caxecraft_app_ChoiceButtons_drawChoiceButton(hxc_l_tmp_load_result_n2093, hxc_l_tmp_load_result_n2094, hxc_i32_subtract_wrapping(hxc_l_tmp_load_result_n2095, 293), 2, hxc_l_tmp_static_call_argument_4_borrow_result_n2099, hxc_l_myWorldsHighlighted, true);
          struct hxc_caxecraft_app_UiText *hxc_l_tmp_load_result_n2101 = hxc_l_ui;
          hxc_l_gc_roots[592] = (const void *)hxc_l_tmp_load_result_n2101;
          if (hxc_l_tmp_load_result_n2101 == NULL)
          {
            abort();
          }
          struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n2102 = hxc_l_uiCatalog;
          hxc_l_gc_roots[593] = (const void *)hxc_l_tmp_load_result_n2102;
          int32_t hxc_l_tmp_load_result_n2103 = hxc_l_locale;
          hxc_string hxc_l_tmp_call_result_n2105 = hxc_caxecraft_input_ControlPrompts_menuInstructionsMessage(hxc_l_promptDevice);
          hxc_l_tmp_instance_call_argument_1_owner_n640 = hxc_l_tmp_call_result_n2105;
          hxc_string hxc_l_tmp_instance_call_result_n2107 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_tmp_load_result_n2102, hxc_l_tmp_load_result_n2103, hxc_l_tmp_instance_call_argument_1_owner_n640);
          hxc_l_tmp_instance_call_argument_0_owner_n641 = hxc_l_tmp_instance_call_result_n2107;
          hxc_string hxc_l_tmp_instance_call_argument_0_borrow_result_n2108 = hxc_l_tmp_instance_call_argument_0_owner_n641;
          int32_t hxc_l_tmp_load_result_n2109 = hxc_l_width_hf3064da73e1c;
          hxc_caxecraft_app_UiText_drawCentered(hxc_l_tmp_load_result_n2101, hxc_l_tmp_instance_call_argument_0_borrow_result_n2108, hxc_l_tmp_load_result_n2109 / 2, hxc_i32_subtract_wrapping(hxc_l_height_h5b62a97e473a, 76), 16, (struct Color){ .r = 229, .g = 241, .b = 235, .a = 255 });
          struct hxc_caxecraft_app_UiText *hxc_l_tmp_load_result_n2112 = hxc_l_ui;
          hxc_l_gc_roots[594] = (const void *)hxc_l_tmp_load_result_n2112;
          struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n2113 = hxc_l_uiCatalog;
          hxc_l_gc_roots[595] = (const void *)hxc_l_tmp_load_result_n2113;
          int32_t hxc_l_tmp_load_result_n2114 = hxc_l_locale;
          hxc_string hxc_l_tmp_call_result_n2116 = hxc_caxecraft_input_ControlPrompts_controlsMessage(hxc_l_promptDevice);
          hxc_l_tmp_instance_call_argument_1_owner_n642 = hxc_l_tmp_call_result_n2116;
          hxc_string hxc_l_tmp_instance_call_result_n2118 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_tmp_load_result_n2113, hxc_l_tmp_load_result_n2114, hxc_l_tmp_instance_call_argument_1_owner_n642);
          hxc_l_tmp_instance_call_argument_0_owner_n643 = hxc_l_tmp_instance_call_result_n2118;
          hxc_string hxc_l_tmp_instance_call_argument_0_borrow_result_n2119 = hxc_l_tmp_instance_call_argument_0_owner_n643;
          int32_t hxc_l_tmp_load_result_n2120 = hxc_l_width_hf3064da73e1c;
          struct hxc_caxecraft_app_HudTextBox hxc_l_tmp_call_result_n2122 = hxc_caxecraft_app_TitleMenu_controlsText(hxc_l_tmp_load_result_n2120, hxc_l_height_h5b62a97e473a);
          hxc_caxecraft_app_UiText_drawIn(hxc_l_tmp_load_result_n2112, hxc_l_tmp_instance_call_argument_0_borrow_result_n2119, hxc_l_tmp_call_result_n2122, (struct Color){ .r = 142, .g = 210, .b = 205, .a = 255 });
          struct hxc_caxecraft_app_UiText *hxc_l_tmp_load_result_n2124 = hxc_l_ui;
          hxc_l_gc_roots[596] = (const void *)hxc_l_tmp_load_result_n2124;
          struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n2125 = hxc_l_uiCatalog;
          hxc_l_gc_roots[597] = (const void *)hxc_l_tmp_load_result_n2125;
          int32_t hxc_l_tmp_load_result_n2126 = hxc_l_locale;
          hxc_string hxc_l_tmp_call_result_n2128 = hxc_caxecraft_input_ControlPrompts_waterControlsMessage(hxc_l_promptDevice);
          hxc_l_tmp_instance_call_argument_1_owner_n644 = hxc_l_tmp_call_result_n2128;
          hxc_string hxc_l_tmp_instance_call_result_n2130 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_tmp_load_result_n2125, hxc_l_tmp_load_result_n2126, hxc_l_tmp_instance_call_argument_1_owner_n644);
          hxc_l_tmp_instance_call_argument_0_owner_n645 = hxc_l_tmp_instance_call_result_n2130;
          hxc_string hxc_l_tmp_instance_call_argument_0_borrow_result_n2131 = hxc_l_tmp_instance_call_argument_0_owner_n645;
          int32_t hxc_l_tmp_load_result_n2132 = hxc_l_width_hf3064da73e1c;
          struct hxc_caxecraft_app_HudTextBox hxc_l_tmp_call_result_n2134 = hxc_caxecraft_app_TitleMenu_waterControlsText(hxc_l_tmp_load_result_n2132, hxc_l_height_h5b62a97e473a);
          hxc_caxecraft_app_UiText_drawIn(hxc_l_tmp_load_result_n2124, hxc_l_tmp_instance_call_argument_0_borrow_result_n2131, hxc_l_tmp_call_result_n2134, (struct Color){ .r = 142, .g = 210, .b = 205, .a = 255 });
          bool hxc_l_tmp_load_result_n2136 = hxc_l_myWorldsHighlighted;
          bool hxc_l_tmp_short_circuit_result_n646 = !hxc_l_tmp_load_result_n2136;
          if (!hxc_l_tmp_load_result_n2136)
          {
            hxc_l_tmp_short_circuit_result_n646 = hxc_l_selectedMode == 1;
          }
          bool hxc_l_tmp_short_circuit_load_result_n2138 = hxc_l_tmp_short_circuit_result_n646;
          bool hxc_l_tmp_short_circuit_result_n647 = hxc_l_tmp_short_circuit_load_result_n2138;
          if (hxc_l_tmp_short_circuit_load_result_n2138)
          {
            hxc_string hxc_l_tmp_load_result_n2139 = hxc_l_adventureTagline;
            if (hxc_l_tmp_load_result_n2139.data == NULL)
            {
              abort();
            }
            int32_t hxc_l_tmp_string_length_result_n2140;
            if (hxc_string_haxe_length(hxc_l_tmp_load_result_n2139, &hxc_l_tmp_string_length_result_n2140) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_tmp_short_circuit_result_n647 = hxc_l_tmp_string_length_result_n2140 > 0;
          }
          if (hxc_l_tmp_short_circuit_result_n647)
          {
            struct hxc_caxecraft_app_UiText *hxc_l_tmp_load_result_n2142 = hxc_l_ui;
            hxc_l_gc_roots[598] = (const void *)hxc_l_tmp_load_result_n2142;
            if (hxc_l_tmp_load_result_n2142 == NULL)
            {
              abort();
            }
            hxc_string hxc_l_tmp_load_result_n2143 = hxc_l_adventureTagline;
            int32_t hxc_l_tmp_load_result_n2144 = hxc_l_width_hf3064da73e1c;
            int32_t hxc_l_tmp_call_result_n2146 = hxc_caxecraft_app_TitleMenu_taglineTop(hxc_l_height_h5b62a97e473a);
            hxc_caxecraft_app_UiText_drawCentered(hxc_l_tmp_load_result_n2142, hxc_l_tmp_load_result_n2143, hxc_l_tmp_load_result_n2144 / 2, hxc_l_tmp_call_result_n2146, 16, (struct Color){ .r = 255, .g = 205, .b = 91, .a = 255 });
          }
          bool hxc_l_tmp_load_result_n2148 = hxc_l_myWorldsHighlighted;
          bool hxc_l_tmp_short_circuit_result_n648 = !hxc_l_tmp_load_result_n2148;
          if (!hxc_l_tmp_load_result_n2148)
          {
            hxc_l_tmp_short_circuit_result_n648 = hxc_l_selectedMode == 0;
          }
          if (hxc_l_tmp_short_circuit_result_n648)
          {
            struct hxc_caxecraft_app_UiText *hxc_l_tmp_load_result_n2151 = hxc_l_ui;
            hxc_l_gc_roots[599] = (const void *)hxc_l_tmp_load_result_n2151;
            if (hxc_l_tmp_load_result_n2151 == NULL)
            {
              abort();
            }
            struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n2152 = hxc_l_uiCatalog;
            hxc_l_gc_roots[600] = (const void *)hxc_l_tmp_load_result_n2152;
            if (hxc_l_tmp_load_result_n2152 == NULL)
            {
              abort();
            }
            int32_t hxc_l_tmp_load_result_n2153 = hxc_l_locale;
            hxc_string hxc_l_tmp_call_result_n2155 = hxc_caxecraft_input_ControlPrompts_flightControlsMessage(hxc_l_promptDevice);
            hxc_l_tmp_instance_call_argument_1_owner_n649 = hxc_l_tmp_call_result_n2155;
            hxc_string hxc_l_tmp_instance_call_result_n2157 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_tmp_load_result_n2152, hxc_l_tmp_load_result_n2153, hxc_l_tmp_instance_call_argument_1_owner_n649);
            hxc_l_tmp_instance_call_argument_0_owner_n650 = hxc_l_tmp_instance_call_result_n2157;
            hxc_string hxc_l_tmp_instance_call_argument_0_borrow_result_n2158 = hxc_l_tmp_instance_call_argument_0_owner_n650;
            int32_t hxc_l_tmp_load_result_n2159 = hxc_l_width_hf3064da73e1c;
            int32_t hxc_l_tmp_call_result_n2161 = hxc_caxecraft_app_TitleMenu_taglineTop(hxc_l_height_h5b62a97e473a);
            hxc_caxecraft_app_UiText_drawCentered(hxc_l_tmp_load_result_n2151, hxc_l_tmp_instance_call_argument_0_borrow_result_n2158, hxc_l_tmp_load_result_n2159 / 2, hxc_l_tmp_call_result_n2161, 16, (struct Color){ .r = 255, .g = 205, .b = 91, .a = 255 });
            if (hxc_string_release(&hxc_l_tmp_instance_call_argument_0_owner_n650) != HXC_STATUS_OK)
            {
              abort();
            }
            if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n649) != HXC_STATUS_OK)
            {
              abort();
            }
          }
          if (hxc_string_release(&hxc_l_tmp_instance_call_argument_0_owner_n645) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n644) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_instance_call_argument_0_owner_n643) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n642) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_instance_call_argument_0_owner_n641) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n640) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_static_call_argument_4_owner_n639) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_static_call_argument_4_owner_n636) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_static_call_argument_4_owner_n629) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_adventureTagline) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_locale1_h6eb1c828c211) != HXC_STATUS_OK)
          {
            abort();
          }
        }
        else
        {
          if (hxc_l_onCampaignSelect)
          {
            hxc_l_gc_roots[601] = (const void *)hxc_l_campaign;
            struct hxc_caxecraft_content_CampaignManifest *hxc_l_selectedCampaign_h2af2aae0c042 = hxc_l_campaign;
            hxc_l_gc_roots[602] = (const void *)hxc_l_selectedCampaign_h2af2aae0c042;
            hxc_l_gc_roots[603] = (const void *)NULL;
            if (hxc_l_selectedCampaign_h2af2aae0c042 == NULL)
            {
              enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n2167 = hxc_caxecraft_app_AppScreen_closeCampaignSelection(hxc_l_screen);
              hxc_l_screen = hxc_l_tmp_call_result_n2167;
            }
            else
            {
              hxc_string hxc_l_tmp_call_result_n2169 = hxc_caxecraft_localization_UiTypes_scenarioLocale(hxc_l_locale);
              hxc_l_locale1_hfb7f17aa0b0d = hxc_l_tmp_call_result_n2169;
              struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2170 = hxc_l_levelView;
              hxc_l_gc_roots[604] = (const void *)hxc_l_tmp_load_result_n2170;
              if (hxc_l_tmp_load_result_n2170 == NULL)
              {
                abort();
              }
              struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2171 = (*hxc_l_tmp_load_result_n2170).hxc_levelPresentation;
              hxc_l_gc_roots[605] = (const void *)hxc_l_tmp_class_field_load_result_n2171;
              struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_this_hc92dd2ae7b5a = hxc_l_tmp_class_field_load_result_n2171;
              struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n2172 = hxc_l_this_hc92dd2ae7b5a;
              hxc_l_gc_roots[606] = (const void *)hxc_l_tmp_load_result_n2172;
              if (hxc_l_tmp_load_result_n2172 == NULL)
              {
                abort();
              }
              hxc_l_gc_roots[607] = (const void *)hxc_l_this_hc92dd2ae7b5a;
              struct hxc_caxecraft_scenario_ScenarioText hxc_l_tmp_class_field_load_result_n2174 = (*hxc_l_this_hc92dd2ae7b5a).hxc_title;
              hxc_string hxc_l_tmp_instance_call_result_n2176 = hxc_caxecraft_content_RuntimeLevelPresentation_resolve(hxc_l_tmp_load_result_n2172, hxc_l_tmp_class_field_load_result_n2174, hxc_l_locale1_hfb7f17aa0b0d);
              hxc_l_tmp = hxc_l_tmp_instance_call_result_n2176;
              hxc_string hxc_l_tmp_call_result_n2178 = hxc_caxecraft_localization_UiTypes_scenarioLocale(hxc_l_locale);
              hxc_l_locale1_hd6fd1cfecb28 = hxc_l_tmp_call_result_n2178;
              struct hxc_caxecraft_app_UiText *hxc_l_tmp_load_result_n2179 = hxc_l_ui;
              hxc_l_gc_roots[608] = (const void *)hxc_l_tmp_load_result_n2179;
              struct Texture hxc_l_tmp_load_result_n2180 = hxc_l_titleTexture;
              bool hxc_l_tmp_load_result_n2181 = hxc_l_titleTextureReady;
              struct Texture hxc_l_tmp_load_result_n2182 = hxc_l_wordmarkTexture;
              bool hxc_l_tmp_load_result_n2183 = hxc_l_wordmarkTextureReady;
              struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n2184 = hxc_l_selectedCampaign_h2af2aae0c042;
              hxc_l_gc_roots[609] = (const void *)hxc_l_tmp_load_result_n2184;
              int32_t hxc_l_tmp_load_result_n2185 = hxc_l_locale;
              struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n2186 = hxc_l_uiCatalog;
              hxc_l_gc_roots[610] = (const void *)hxc_l_tmp_load_result_n2186;
              int32_t hxc_l_tmp_load_result_n2187 = hxc_l_selectedCampaignLevelIndex;
              hxc_string hxc_l_tmp_load_result_n2188 = hxc_l_tmp;
              hxc_l_gc_roots[611] = (const void *)hxc_l_levelView;
              struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2190 = (*hxc_l_levelView).hxc_levelPresentation;
              hxc_l_gc_roots[612] = (const void *)hxc_l_tmp_class_field_load_result_n2190;
              if (hxc_l_tmp_class_field_load_result_n2190 == NULL)
              {
                abort();
              }
              hxc_string hxc_l_tmp_instance_call_result_n2192 = hxc_caxecraft_content_RuntimeLevelPresentation_message(hxc_l_tmp_class_field_load_result_n2190, (hxc_string){ (const uint8_t *)"adventure_tagline", 17, true, NULL }, hxc_l_locale1_hd6fd1cfecb28);
              hxc_l_tmp_static_call_argument_10_owner_n656 = hxc_l_tmp_instance_call_result_n2192;
              hxc_string hxc_l_tmp_static_call_argument_10_borrow_result_n2193 = hxc_l_tmp_static_call_argument_10_owner_n656;
              hxc_caxecraft_app_CampaignMenu_draw(hxc_l_tmp_load_result_n2179, hxc_l_tmp_load_result_n2180, hxc_l_tmp_load_result_n2181, hxc_l_tmp_load_result_n2182, hxc_l_tmp_load_result_n2183, hxc_l_tmp_load_result_n2184, hxc_l_tmp_load_result_n2185, hxc_l_tmp_load_result_n2186, hxc_l_tmp_load_result_n2187, hxc_l_tmp_load_result_n2188, hxc_l_tmp_static_call_argument_10_borrow_result_n2193, hxc_l_promptDevice);
              if (hxc_string_release(&hxc_l_tmp_static_call_argument_10_owner_n656) != HXC_STATUS_OK)
              {
                abort();
              }
              if (hxc_string_release(&hxc_l_locale1_hd6fd1cfecb28) != HXC_STATUS_OK)
              {
                abort();
              }
              if (hxc_string_release(&hxc_l_tmp) != HXC_STATUS_OK)
              {
                abort();
              }
              if (hxc_string_release(&hxc_l_locale1_hfb7f17aa0b0d) != HXC_STATUS_OK)
              {
                abort();
              }
            }
            hxc_l_gc_roots[613] = (const void *)hxc_l_ui;
            struct hxc_caxecraft_app_UiText *hxc_l_tmp_static_call_argument_0_n657 = hxc_l_ui;
            int32_t hxc_l_tmp_native_call_result_n2196 = GetScreenWidth();
            int32_t hxc_l_tmp_static_call_argument_0_n658 = (int32_t)hxc_l_tmp_native_call_result_n2196;
            int32_t hxc_l_tmp_native_call_result_n2197 = GetScreenHeight();
            int32_t hxc_l_tmp_static_call_argument_1_n659 = (int32_t)hxc_l_tmp_native_call_result_n2197;
            struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n2198 = hxc_l_selectedCampaign_h2af2aae0c042;
            hxc_l_gc_roots[614] = (const void *)hxc_l_tmp_load_result_n2198;
            hxc_l_gc_roots[615] = (const void *)NULL;
            int32_t hxc_l_tmp_conditional_result_n660 = 0;
            if (hxc_l_tmp_load_result_n2198 == NULL)
            {
              hxc_l_tmp_conditional_result_n660 = 0;
            }
            else
            {
              struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n2199 = hxc_l_selectedCampaign_h2af2aae0c042;
              hxc_l_gc_roots[616] = (const void *)hxc_l_tmp_load_result_n2199;
              if (hxc_l_tmp_load_result_n2199 == NULL)
              {
                abort();
              }
              struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n2200 = (*hxc_l_tmp_load_result_n2199).hxc_admittedLevels;
              hxc_l_gc_roots[617] = (const void *)hxc_l_tmp_class_field_load_result_n2200;
              int32_t hxc_l_tmp_array_length_result_n2201;
              if (hxc_array_ref_length(hxc_l_tmp_class_field_load_result_n2200, &hxc_l_tmp_array_length_result_n2201) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_l_tmp_conditional_result_n660 = hxc_l_tmp_array_length_result_n2201;
            }
            int32_t hxc_l_tmp_conditional_load_result_n2202 = hxc_l_tmp_conditional_result_n660;
            int32_t hxc_l_tmp_static_call_argument_0_load_result_n2203 = hxc_l_tmp_static_call_argument_0_n658;
            struct hxc_caxecraft_app_CampaignMenuLayout hxc_l_tmp_call_result_n2205 = hxc_caxecraft_app_CampaignMenu_campaignMenuLayout(hxc_l_tmp_static_call_argument_0_load_result_n2203, hxc_l_tmp_static_call_argument_1_n659, hxc_l_tmp_conditional_load_result_n2202, 0);
            struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n2207 = hxc_l_levelProblems;
            if (hxc_l_tmp_load_result_n2207 == NULL)
            {
              abort();
            }
            struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n2208 = hxc_l_uiCatalog;
            hxc_l_gc_roots[618] = (const void *)hxc_l_tmp_load_result_n2208;
            hxc_string hxc_l_tmp_instance_call_result_n2211 = hxc_caxecraft_app_LevelProblemBoard_text(hxc_l_tmp_load_result_n2207, hxc_l_tmp_load_result_n2208, hxc_l_locale, hxc_caxecraft_app_LevelProblemReader_AdventurePlayer);
            hxc_l_tmp_static_call_argument_3_owner_n661 = hxc_l_tmp_instance_call_result_n2211;
            hxc_string hxc_l_tmp_static_call_argument_3_borrow_result_n2212 = hxc_l_tmp_static_call_argument_3_owner_n661;
            hxc_l_gc_roots[619] = (const void *)hxc_l_tmp_static_call_argument_0_n657;
            hxc_caxecraft_app_CaxecraftApp_drawLevelProblem(hxc_l_tmp_static_call_argument_0_n657, hxc_l_tmp_call_result_n2205.hxc_problem, 18, hxc_l_tmp_static_call_argument_3_borrow_result_n2212);
            if (hxc_string_release(&hxc_l_tmp_static_call_argument_3_owner_n661) != HXC_STATUS_OK)
            {
              abort();
            }
          }
          else
          {
            if (hxc_l_onLoading)
            {
              struct hxc_caxecraft_app_UiText *hxc_l_tmp_load_result_n2215 = hxc_l_ui;
              hxc_l_gc_roots[620] = (const void *)hxc_l_tmp_load_result_n2215;
              hxc_string hxc_l_tmp_load_result_n2216 = hxc_l_pendingCampaignLabel;
              int32_t hxc_l_tmp_load_result_n2217 = hxc_l_locale;
              hxc_l_gc_roots[621] = (const void *)hxc_l_uiCatalog;
              hxc_caxecraft_app_CaxecraftApp_drawCampaignLoading(hxc_l_tmp_load_result_n2215, hxc_l_tmp_load_result_n2216, hxc_l_tmp_load_result_n2217, hxc_l_uiCatalog);
            }
            else
            {
              if (hxc_l_onMyWorlds)
              {
                hxc_string hxc_l_tmp_call_result_n2221 = hxc_caxecraft_localization_UiTypes_scenarioLocale(hxc_l_locale);
                hxc_l_locale1_h26a92cd12daf = hxc_l_tmp_call_result_n2221;
                struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2222 = hxc_l_levelView;
                hxc_l_gc_roots[622] = (const void *)hxc_l_tmp_load_result_n2222;
                if (hxc_l_tmp_load_result_n2222 == NULL)
                {
                  abort();
                }
                struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2223 = (*hxc_l_tmp_load_result_n2222).hxc_levelPresentation;
                hxc_l_gc_roots[623] = (const void *)hxc_l_tmp_class_field_load_result_n2223;
                struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_this_h1223007ef02f = hxc_l_tmp_class_field_load_result_n2223;
                struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n2224 = hxc_l_this_h1223007ef02f;
                hxc_l_gc_roots[624] = (const void *)hxc_l_tmp_load_result_n2224;
                if (hxc_l_tmp_load_result_n2224 == NULL)
                {
                  abort();
                }
                hxc_l_gc_roots[625] = (const void *)hxc_l_this_h1223007ef02f;
                struct hxc_caxecraft_scenario_ScenarioText hxc_l_tmp_class_field_load_result_n2226 = (*hxc_l_this_h1223007ef02f).hxc_title;
                hxc_string hxc_l_tmp_instance_call_result_n2228 = hxc_caxecraft_content_RuntimeLevelPresentation_resolve(hxc_l_tmp_load_result_n2224, hxc_l_tmp_class_field_load_result_n2226, hxc_l_locale1_h26a92cd12daf);
                hxc_l_copiedTitle = hxc_l_tmp_instance_call_result_n2228;
                if (hxc_l_languagePressed)
                {
                  struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n2230 = hxc_l_uiCatalog;
                  hxc_l_gc_roots[626] = (const void *)hxc_l_tmp_load_result_n2230;
                  if (hxc_l_tmp_load_result_n2230 == NULL)
                  {
                    abort();
                  }
                  int32_t hxc_l_tmp_instance_call_result_n2232 = hxc_caxecraft_localization_RuntimeUiCatalog_nextLocale(hxc_l_tmp_load_result_n2230, hxc_l_locale);
                  hxc_l_locale = hxc_l_tmp_instance_call_result_n2232;
                }
                bool hxc_l_tmp_load_result_n2233 = hxc_l_myWorldsAtFrameStart;
                bool hxc_l_tmp_short_circuit_result_n665 = hxc_l_tmp_load_result_n2233;
                if (hxc_l_tmp_load_result_n2233)
                {
                  hxc_l_tmp_short_circuit_result_n665 = hxc_l_focused;
                }
                if (hxc_l_tmp_short_circuit_result_n665)
                {
                  struct hxc_caxecraft_app_MyWorldsScreen *hxc_l_tmp_load_result_n2236 = hxc_l_myWorlds;
                  hxc_l_gc_roots[627] = (const void *)hxc_l_tmp_load_result_n2236;
                  if (hxc_l_tmp_load_result_n2236 == NULL)
                  {
                    abort();
                  }
                  int32_t hxc_l_tmp_instance_call_result_n2237 = hxc_caxecraft_app_MyWorldsScreen_selection(hxc_l_tmp_load_result_n2236);
                  int32_t hxc_l_rowBefore = hxc_l_tmp_instance_call_result_n2237;
                  struct hxc_caxecraft_app_MyWorldsScreen *hxc_l_tmp_load_result_n2238 = hxc_l_myWorlds;
                  hxc_l_gc_roots[628] = (const void *)hxc_l_tmp_load_result_n2238;
                  int32_t hxc_l_tmp_load_result_n2239 = hxc_l_editorNavigationCommand;
                  int32_t hxc_l_tmp_load_result_n2240 = hxc_l_locale;
                  struct hxc_caxecraft_app_MyWorldsAction hxc_l_tmp_instance_call_result_n2242 = hxc_caxecraft_app_MyWorldsScreen_advance(hxc_l_tmp_load_result_n2238, hxc_l_tmp_load_result_n2239, hxc_l_tmp_load_result_n2240, hxc_l_copiedTitle);
                  hxc_l_gc_roots[629] = hxc_l_tmp_instance_call_result_n2242.hxc_tag == hxc_caxecraft_app_MyWorldsAction_EditWorld ? (const void *)hxc_l_tmp_instance_call_result_n2242.hxc_payload.hxc_EditWorld.hxc_editor : NULL;
                  hxc_l_myWorldsActionForFrame = hxc_l_tmp_instance_call_result_n2242;
                  hxc_l_gc_roots[630] = (const void *)hxc_l_myWorlds;
                  int32_t hxc_l_tmp_instance_call_result_n2244 = hxc_caxecraft_app_MyWorldsScreen_selection(hxc_l_myWorlds);
                  if (hxc_l_tmp_instance_call_result_n2244 != hxc_l_rowBefore)
                  {
                    struct hxc_caxecraft_audio_GameAudio *hxc_l_tmp_load_result_n2246 = hxc_l_audio;
                    hxc_l_gc_roots[632] = (const void *)hxc_l_tmp_load_result_n2246;
                    if (hxc_l_tmp_load_result_n2246 == NULL)
                    {
                      abort();
                    }
                    hxc_caxecraft_audio_GameAudio_play(hxc_l_tmp_load_result_n2246, (hxc_string){ (const uint8_t *)"menu", 4, true, NULL });
                  }
                }
                struct hxc_caxecraft_app_MyWorldsScreen *hxc_l_tmp_load_result_n2247 = hxc_l_myWorlds;
                hxc_l_gc_roots[631] = (const void *)hxc_l_tmp_load_result_n2247;
                if (hxc_l_tmp_load_result_n2247 == NULL)
                {
                  abort();
                }
                struct Texture hxc_l_tmp_load_result_n2248 = hxc_l_titleTexture;
                bool hxc_l_tmp_load_result_n2249 = hxc_l_titleTextureReady;
                int32_t hxc_l_tmp_load_result_n2250 = hxc_l_locale;
                hxc_caxecraft_app_MyWorldsScreen_draw(hxc_l_tmp_load_result_n2247, hxc_l_tmp_load_result_n2248, hxc_l_tmp_load_result_n2249, hxc_l_tmp_load_result_n2250, hxc_l_copiedTitle);
                if (hxc_string_release(&hxc_l_copiedTitle) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_string_release(&hxc_l_locale1_h26a92cd12daf) != HXC_STATUS_OK)
                {
                  abort();
                }
              }
              else
              {
                bool hxc_l_tmp_load_result_n2252 = hxc_l_onEditor;
                bool hxc_l_tmp_short_circuit_result_n667 = hxc_l_tmp_load_result_n2252;
                if (hxc_l_tmp_load_result_n2252)
                {
                  hxc_l_gc_roots[633] = (const void *)hxc_l_editorScreen;
                  hxc_l_gc_roots[634] = (const void *)NULL;
                  hxc_l_tmp_short_circuit_result_n667 = hxc_l_editorScreen != NULL;
                }
                if (hxc_l_tmp_short_circuit_result_n667)
                {
                  struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n2255 = hxc_l_editorScreen;
                  hxc_l_gc_roots[635] = (const void *)hxc_l_tmp_load_result_n2255;
                  if (hxc_l_tmp_load_result_n2255 == NULL)
                  {
                    abort();
                  }
                  int32_t hxc_l_tmp_load_result_n2256 = hxc_l_locale;
                  int32_t hxc_l_tmp_load_result_n2257 = hxc_l_editorNavigationCommand;
                  struct hxc_caxecraft_app_HudResources hxc_l_tmp_load_result_n2258 = hxc_l_hudResources;
                  struct Texture hxc_l_tmp_load_result_n2259 = hxc_l_terrainTexture;
                  bool hxc_l_tmp_load_result_n2260 = hxc_l_terrainTextureReady;
                  struct Texture hxc_l_tmp_load_result_n2261 = hxc_l_adventureTerrainTexture;
                  bool hxc_l_tmp_load_result_n2262 = hxc_l_adventureTerrainTextureReady;
                  hxc_l_gc_roots[636] = (const void *)hxc_l_runtimeTextures;
                  hxc_l_gc_roots[637] = (const void *)(struct hxc_caxecraft_app_EditorRenderResources){ .hxc_adventureTerrainTexture = hxc_l_tmp_load_result_n2261, .hxc_adventureTerrainTextureReady = hxc_l_tmp_load_result_n2262, .hxc_runtimeTextures = hxc_l_runtimeTextures, .hxc_shared = hxc_l_tmp_load_result_n2258, .hxc_terrainTexture = hxc_l_tmp_load_result_n2259, .hxc_terrainTextureReady = hxc_l_tmp_load_result_n2260 }.hxc_runtimeTextures;
                  struct hxc_caxecraft_app_EditorScreenAction hxc_l_tmp_instance_call_result_n2265 = hxc_caxecraft_app_CaxecraftEditorScreen_draw(hxc_l_tmp_load_result_n2255, hxc_l_tmp_load_result_n2256, hxc_l_tmp_load_result_n2257, (struct hxc_caxecraft_app_EditorRenderResources){ .hxc_adventureTerrainTexture = hxc_l_tmp_load_result_n2261, .hxc_adventureTerrainTextureReady = hxc_l_tmp_load_result_n2262, .hxc_runtimeTextures = hxc_l_runtimeTextures, .hxc_shared = hxc_l_tmp_load_result_n2258, .hxc_terrainTexture = hxc_l_tmp_load_result_n2259, .hxc_terrainTextureReady = hxc_l_tmp_load_result_n2260 });
                  hxc_enum_59188943_destroy(&hxc_l_editorActionForFrame);
                  hxc_l_editorActionForFrame = hxc_l_tmp_instance_call_result_n2265;
                }
                else
                {
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2266 = hxc_l_levelView;
                  hxc_l_gc_roots[638] = (const void *)hxc_l_tmp_load_result_n2266;
                  if (hxc_l_tmp_load_result_n2266 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2267 = (*hxc_l_tmp_load_result_n2266).hxc_levelPresentation;
                  hxc_l_gc_roots[639] = (const void *)hxc_l_tmp_class_field_load_result_n2267;
                  if (hxc_l_tmp_class_field_load_result_n2267 == NULL)
                  {
                    abort();
                  }
                  bool hxc_l_tmp_class_field_load_result_n2268 = (*hxc_l_tmp_class_field_load_result_n2267).hxc_environmentAuthored;
                  bool hxc_l_hasEnvironment = hxc_l_tmp_class_field_load_result_n2268;
                  struct Color hxc_l_color = { 0 };
                  if (hxc_l_hasEnvironment)
                  {
                    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2270 = hxc_l_levelView;
                    hxc_l_gc_roots[640] = (const void *)hxc_l_tmp_load_result_n2270;
                    if (hxc_l_tmp_load_result_n2270 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2271 = (*hxc_l_tmp_load_result_n2270).hxc_levelPresentation;
                    hxc_l_gc_roots[641] = (const void *)hxc_l_tmp_class_field_load_result_n2271;
                    if (hxc_l_tmp_class_field_load_result_n2271 == NULL)
                    {
                      abort();
                    }
                    int32_t hxc_l_tmp_class_field_load_result_n2272 = (*hxc_l_tmp_class_field_load_result_n2271).hxc_environmentSkyRedValue;
                    int32_t hxc_l_r = hxc_l_tmp_class_field_load_result_n2272;
                    hxc_l_gc_roots[642] = (const void *)hxc_l_levelView;
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2274 = (*hxc_l_levelView).hxc_levelPresentation;
                    hxc_l_gc_roots[643] = (const void *)hxc_l_tmp_class_field_load_result_n2274;
                    if (hxc_l_tmp_class_field_load_result_n2274 == NULL)
                    {
                      abort();
                    }
                    int32_t hxc_l_tmp_class_field_load_result_n2275 = (*hxc_l_tmp_class_field_load_result_n2274).hxc_environmentSkyGreenValue;
                    int32_t hxc_l_g_h3fd21cc0ec6a = hxc_l_tmp_class_field_load_result_n2275;
                    hxc_l_gc_roots[644] = (const void *)hxc_l_levelView;
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2277 = (*hxc_l_levelView).hxc_levelPresentation;
                    hxc_l_gc_roots[645] = (const void *)hxc_l_tmp_class_field_load_result_n2277;
                    if (hxc_l_tmp_class_field_load_result_n2277 == NULL)
                    {
                      abort();
                    }
                    int32_t hxc_l_tmp_class_field_load_result_n2278 = (*hxc_l_tmp_class_field_load_result_n2277).hxc_environmentSkyBlueValue;
                    int32_t hxc_l_b = hxc_l_tmp_class_field_load_result_n2278;
                    int32_t hxc_l_a = 255;
                    int32_t hxc_l_tmp_load_result_n2279 = hxc_l_r;
                    int32_t hxc_l_tmp_conditional_result_n675 = 0;
                    if (hxc_l_tmp_load_result_n2279 < 0)
                    {
                      hxc_l_tmp_conditional_result_n675 = 0;
                    }
                    else
                    {
                      int32_t hxc_l_tmp_load_result_n2280 = hxc_l_r;
                      int32_t hxc_l_tmp_conditional_result_n676 = 0;
                      if (hxc_l_tmp_load_result_n2280 > 255)
                      {
                        hxc_l_tmp_conditional_result_n676 = 255;
                      }
                      else
                      {
                        hxc_l_tmp_conditional_result_n676 = hxc_l_r;
                      }
                      hxc_l_tmp_conditional_result_n675 = hxc_l_tmp_conditional_result_n676;
                    }
                    uint8_t hxc_l_red_h07625b9c4ba7 = (uint8_t)hxc_l_tmp_conditional_result_n675;
                    int32_t hxc_l_tmp_load_result_n2284 = hxc_l_g_h3fd21cc0ec6a;
                    int32_t hxc_l_tmp_conditional_result_n678 = 0;
                    if (hxc_l_tmp_load_result_n2284 < 0)
                    {
                      hxc_l_tmp_conditional_result_n678 = 0;
                    }
                    else
                    {
                      int32_t hxc_l_tmp_load_result_n2285 = hxc_l_g_h3fd21cc0ec6a;
                      int32_t hxc_l_tmp_conditional_result_n679 = 0;
                      if (hxc_l_tmp_load_result_n2285 > 255)
                      {
                        hxc_l_tmp_conditional_result_n679 = 255;
                      }
                      else
                      {
                        hxc_l_tmp_conditional_result_n679 = hxc_l_g_h3fd21cc0ec6a;
                      }
                      hxc_l_tmp_conditional_result_n678 = hxc_l_tmp_conditional_result_n679;
                    }
                    uint8_t hxc_l_green_h3e1c7de1d943 = (uint8_t)hxc_l_tmp_conditional_result_n678;
                    int32_t hxc_l_tmp_load_result_n2289 = hxc_l_b;
                    int32_t hxc_l_tmp_conditional_result_n681 = 0;
                    if (hxc_l_tmp_load_result_n2289 < 0)
                    {
                      hxc_l_tmp_conditional_result_n681 = 0;
                    }
                    else
                    {
                      int32_t hxc_l_tmp_load_result_n2290 = hxc_l_b;
                      int32_t hxc_l_tmp_conditional_result_n682 = 0;
                      if (hxc_l_tmp_load_result_n2290 > 255)
                      {
                        hxc_l_tmp_conditional_result_n682 = 255;
                      }
                      else
                      {
                        hxc_l_tmp_conditional_result_n682 = hxc_l_b;
                      }
                      hxc_l_tmp_conditional_result_n681 = hxc_l_tmp_conditional_result_n682;
                    }
                    uint8_t hxc_l_blue_ha737f1fedf77 = (uint8_t)hxc_l_tmp_conditional_result_n681;
                    int32_t hxc_l_tmp_load_result_n2294 = hxc_l_a;
                    int32_t hxc_l_tmp_conditional_result_n684 = 0;
                    if (hxc_l_tmp_load_result_n2294 < 0)
                    {
                      hxc_l_tmp_conditional_result_n684 = 0;
                    }
                    else
                    {
                      int32_t hxc_l_tmp_load_result_n2295 = hxc_l_a;
                      int32_t hxc_l_tmp_conditional_result_n685 = 0;
                      if (hxc_l_tmp_load_result_n2295 > 255)
                      {
                        hxc_l_tmp_conditional_result_n685 = 255;
                      }
                      else
                      {
                        hxc_l_tmp_conditional_result_n685 = hxc_l_a;
                      }
                      hxc_l_tmp_conditional_result_n684 = hxc_l_tmp_conditional_result_n685;
                    }
                    uint8_t hxc_l_alpha_h3d674e66a34f = (uint8_t)hxc_l_tmp_conditional_result_n684;
                    uint8_t hxc_l_tmp_load_result_n2299 = hxc_l_red_h07625b9c4ba7;
                    uint8_t hxc_l_tmp_load_result_n2300 = hxc_l_green_h3e1c7de1d943;
                    uint8_t hxc_l_tmp_load_result_n2301 = hxc_l_blue_ha737f1fedf77;
                    hxc_l_color = (struct Color){ .r = hxc_l_tmp_load_result_n2299, .g = hxc_l_tmp_load_result_n2300, .b = hxc_l_tmp_load_result_n2301, .a = hxc_l_alpha_h3d674e66a34f };
                  }
                  else
                  {
                    hxc_l_color = (struct Color){ .r = 126, .g = 190, .b = 201, .a = 255 };
                  }
                  ClearBackground(hxc_l_color);
                  BeginMode3D(hxc_l_camera);
                  hxc_l_gc_roots[646] = (const void *)hxc_l_preparedPortal;
                  struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_portal_haa34102dc467 = hxc_l_preparedPortal;
                  if (hxc_l_screen == hxc_caxecraft_app_AppScreen_EditorTestPlay)
                  {
                    hxc_l_gc_roots[647] = (const void *)NULL;
                    hxc_l_portal_haa34102dc467 = NULL;
                  }
                  bool hxc_l_portalVisible = { 0 };
                  hxc_l_gc_roots[648] = (const void *)hxc_l_portal_haa34102dc467;
                  hxc_l_gc_roots[649] = (const void *)NULL;
                  if (hxc_l_portal_haa34102dc467 != NULL)
                  {
                    double hxc_l_tmp_record_field_load_result_n2311 = hxc_l_renderPosition.hxc_x;
                    hxc_l_gc_roots[650] = (const void *)hxc_l_portal_haa34102dc467;
                    double hxc_l_tmp_class_field_load_result_n2313 = (*hxc_l_portal_haa34102dc467).hxc_sourceCenterXValue;
                    double hxc_l_dx = hxc_l_tmp_record_field_load_result_n2311 - hxc_l_tmp_class_field_load_result_n2313;
                    double hxc_l_tmp_record_field_load_result_n2314 = hxc_l_renderPosition.hxc_z;
                    hxc_l_gc_roots[651] = (const void *)hxc_l_portal_haa34102dc467;
                    double hxc_l_tmp_class_field_load_result_n2316 = (*hxc_l_portal_haa34102dc467).hxc_sourceCenterZValue;
                    double hxc_l_dz = hxc_l_tmp_record_field_load_result_n2314 - hxc_l_tmp_class_field_load_result_n2316;
                    double hxc_l_tmp_load_result_n2317 = hxc_l_dx;
                    double hxc_l_tmp_load_result_n2318 = hxc_l_dx;
                    double hxc_l_tmp_load_result_n2319 = hxc_l_dz;
                    hxc_l_portalVisible = hxc_l_tmp_load_result_n2317 * hxc_l_tmp_load_result_n2318 + hxc_l_tmp_load_result_n2319 * hxc_l_dz <= 100.0;
                  }
                  else
                  {
                    hxc_l_portalVisible = false;
                  }
                  if (hxc_l_hasEnvironment)
                  {
                    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2322 = hxc_l_levelView;
                    hxc_l_gc_roots[652] = (const void *)hxc_l_tmp_load_result_n2322;
                    if (hxc_l_tmp_load_result_n2322 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2323 = (*hxc_l_tmp_load_result_n2322).hxc_levelPresentation;
                    hxc_l_gc_roots[653] = (const void *)hxc_l_tmp_class_field_load_result_n2323;
                    if (hxc_l_tmp_class_field_load_result_n2323 == NULL)
                    {
                      abort();
                    }
                    bool hxc_l_tmp_class_field_load_result_n2324 = (*hxc_l_tmp_class_field_load_result_n2323).hxc_environmentHasSunValue;
                    hxc_l_gc_roots[654] = (const void *)hxc_l_levelView;
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2326 = (*hxc_l_levelView).hxc_levelPresentation;
                    hxc_l_gc_roots[655] = (const void *)hxc_l_tmp_class_field_load_result_n2326;
                    if (hxc_l_tmp_class_field_load_result_n2326 == NULL)
                    {
                      abort();
                    }
                    int32_t hxc_l_tmp_class_field_load_result_n2327 = (*hxc_l_tmp_class_field_load_result_n2326).hxc_environmentSunXValue;
                    hxc_l_gc_roots[656] = (const void *)hxc_l_levelView;
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2329 = (*hxc_l_levelView).hxc_levelPresentation;
                    hxc_l_gc_roots[657] = (const void *)hxc_l_tmp_class_field_load_result_n2329;
                    if (hxc_l_tmp_class_field_load_result_n2329 == NULL)
                    {
                      abort();
                    }
                    int32_t hxc_l_tmp_class_field_load_result_n2330 = (*hxc_l_tmp_class_field_load_result_n2329).hxc_environmentSunYValue;
                    hxc_l_gc_roots[658] = (const void *)hxc_l_levelView;
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2332 = (*hxc_l_levelView).hxc_levelPresentation;
                    hxc_l_gc_roots[659] = (const void *)hxc_l_tmp_class_field_load_result_n2332;
                    if (hxc_l_tmp_class_field_load_result_n2332 == NULL)
                    {
                      abort();
                    }
                    int32_t hxc_l_tmp_class_field_load_result_n2333 = (*hxc_l_tmp_class_field_load_result_n2332).hxc_environmentSunZValue;
                    hxc_l_gc_roots[660] = (const void *)hxc_l_levelView;
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2335 = (*hxc_l_levelView).hxc_levelPresentation;
                    hxc_l_gc_roots[661] = (const void *)hxc_l_tmp_class_field_load_result_n2335;
                    if (hxc_l_tmp_class_field_load_result_n2335 == NULL)
                    {
                      abort();
                    }
                    int32_t hxc_l_tmp_class_field_load_result_n2336 = (*hxc_l_tmp_class_field_load_result_n2335).hxc_environmentSunRadiusMilliValue;
                    hxc_l_gc_roots[662] = (const void *)hxc_l_levelView;
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2338 = (*hxc_l_levelView).hxc_levelPresentation;
                    hxc_l_gc_roots[663] = (const void *)hxc_l_tmp_class_field_load_result_n2338;
                    if (hxc_l_tmp_class_field_load_result_n2338 == NULL)
                    {
                      abort();
                    }
                    int32_t hxc_l_tmp_class_field_load_result_n2339 = (*hxc_l_tmp_class_field_load_result_n2338).hxc_environmentCloudCountValue;
                    hxc_l_gc_roots[664] = (const void *)hxc_l_levelView;
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2341 = (*hxc_l_levelView).hxc_levelPresentation;
                    hxc_l_gc_roots[665] = (const void *)hxc_l_tmp_class_field_load_result_n2341;
                    if (hxc_l_tmp_class_field_load_result_n2341 == NULL)
                    {
                      abort();
                    }
                    int32_t hxc_l_tmp_class_field_load_result_n2342 = (*hxc_l_tmp_class_field_load_result_n2341).hxc_environmentCloudSpeedMilliValue;
                    hxc_l_gc_roots[666] = (const void *)hxc_l_levelView;
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2344 = (*hxc_l_levelView).hxc_levelPresentation;
                    hxc_l_gc_roots[667] = (const void *)hxc_l_tmp_class_field_load_result_n2344;
                    if (hxc_l_tmp_class_field_load_result_n2344 == NULL)
                    {
                      abort();
                    }
                    int32_t hxc_l_tmp_class_field_load_result_n2345 = (*hxc_l_tmp_class_field_load_result_n2344).hxc_environmentCloudSeedValue;
                    double hxc_l_tmp_load_result_n2346 = hxc_l_eyeX;
                    double hxc_l_tmp_load_result_n2347 = hxc_l_eyeY;
                    double hxc_l_tmp_load_result_n2348 = hxc_l_eyeZ;
                    hxc_caxecraft_app_CaxecraftApp_drawWorldSunAndClouds(hxc_l_tmp_class_field_load_result_n2324, hxc_l_tmp_class_field_load_result_n2327, hxc_l_tmp_class_field_load_result_n2330, hxc_l_tmp_class_field_load_result_n2333, hxc_l_tmp_class_field_load_result_n2336, hxc_l_tmp_class_field_load_result_n2339, hxc_l_tmp_class_field_load_result_n2342, hxc_l_tmp_class_field_load_result_n2345, hxc_l_tmp_load_result_n2346, hxc_l_tmp_load_result_n2347, hxc_l_tmp_load_result_n2348, (double)hxc_l_completedTicks * 0.05);
                    bool hxc_l_tmp_load_result_n2350 = hxc_l_portalVisible;
                    int32_t hxc_l_tmp_conditional_result_n691 = 0;
                    if (!hxc_l_tmp_load_result_n2350)
                    {
                      struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2351 = hxc_l_levelView;
                      hxc_l_gc_roots[668] = (const void *)hxc_l_tmp_load_result_n2351;
                      if (hxc_l_tmp_load_result_n2351 == NULL)
                      {
                        abort();
                      }
                      struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2352 = (*hxc_l_tmp_load_result_n2351).hxc_levelPresentation;
                      hxc_l_gc_roots[669] = (const void *)hxc_l_tmp_class_field_load_result_n2352;
                      if (hxc_l_tmp_class_field_load_result_n2352 == NULL)
                      {
                        abort();
                      }
                      int32_t hxc_l_tmp_class_field_load_result_n2353 = (*hxc_l_tmp_class_field_load_result_n2352).hxc_environmentHorizonMaskValue;
                      hxc_l_tmp_conditional_result_n691 = hxc_l_tmp_class_field_load_result_n2353;
                    }
                    else
                    {
                      struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2354 = hxc_l_levelView;
                      hxc_l_gc_roots[670] = (const void *)hxc_l_tmp_load_result_n2354;
                      if (hxc_l_tmp_load_result_n2354 == NULL)
                      {
                        abort();
                      }
                      struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2355 = (*hxc_l_tmp_load_result_n2354).hxc_levelPresentation;
                      hxc_l_gc_roots[671] = (const void *)hxc_l_tmp_class_field_load_result_n2355;
                      if (hxc_l_tmp_class_field_load_result_n2355 == NULL)
                      {
                        abort();
                      }
                      int32_t hxc_l_tmp_class_field_load_result_n2356 = (*hxc_l_tmp_class_field_load_result_n2355).hxc_environmentHorizonMaskValue;
                      struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_tmp_load_result_n2357 = hxc_l_portal_haa34102dc467;
                      hxc_l_gc_roots[672] = (const void *)hxc_l_tmp_load_result_n2357;
                      if (hxc_l_tmp_load_result_n2357 == NULL)
                      {
                        abort();
                      }
                      int32_t hxc_l_tmp_class_field_load_result_n2358 = (*hxc_l_tmp_load_result_n2357).hxc_sourceEdgeMaskValue;
                      hxc_l_tmp_conditional_result_n691 = hxc_i32_bit_and(hxc_l_tmp_class_field_load_result_n2356, hxc_i32_bit_not(hxc_l_tmp_class_field_load_result_n2358));
                    }
                    int32_t hxc_l_horizonMask = hxc_l_tmp_conditional_result_n691;
                    if (hxc_l_self == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_app_DistantHorizonRenderer *hxc_l_tmp_owned_class_field_address_n2360 = &(*hxc_l_self).hxc_distantHorizonRenderer;
                    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2361 = hxc_l_levelView;
                    hxc_l_gc_roots[673] = (const void *)hxc_l_tmp_load_result_n2361;
                    if (hxc_l_tmp_load_result_n2361 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_content_LoadedContentGeneration *hxc_l_tmp_class_field_load_result_n2362 = (*hxc_l_tmp_load_result_n2361).hxc_loadedGeneration;
                    hxc_l_gc_roots[674] = (const void *)hxc_l_tmp_class_field_load_result_n2362;
                    if (hxc_l_tmp_class_field_load_result_n2362 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_class_field_load_result_n2363 = (*hxc_l_tmp_class_field_load_result_n2362).hxc_ownedSession;
                    hxc_l_gc_roots[675] = (const void *)hxc_l_tmp_class_field_load_result_n2363;
                    if (hxc_l_tmp_class_field_load_result_n2363 == NULL)
                    {
                      abort();
                    }
                    int32_t hxc_l_tmp_class_field_load_result_n2364 = (*hxc_l_tmp_class_field_load_result_n2363).hxc_authoredWidth;
                    (*hxc_l_tmp_owned_class_field_address_n2360).hxc_descriptorValue = hxc_i32_bit_or(hxc_l_tmp_class_field_load_result_n2364, hxc_i32_shift_left_masked(hxc_l_horizonMask, 8));
                    if (hxc_l_self == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_app_DistantHorizonRenderer *hxc_l_tmp_owned_class_field_address_n2366 = &(*hxc_l_self).hxc_distantHorizonRenderer;
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n2367 = hxc_l_session;
                    hxc_l_gc_roots[676] = (const void *)hxc_l_tmp_load_result_n2367;
                    if (hxc_l_tmp_load_result_n2367 == NULL)
                    {
                      abort();
                    }
                    size_t hxc_l_tmp_length_n2369;
                    const uint8_t *hxc_l_tmp_instance_call_result_n2368 = hxc_caxecraft_domain_GameSession_worldView(hxc_l_tmp_load_result_n2367, &hxc_l_tmp_length_n2369);
                    struct Texture hxc_l_tmp_load_result_n2370 = hxc_l_terrainTexture;
                    bool hxc_l_tmp_load_result_n2371 = hxc_l_terrainTextureReady;
                    struct Texture hxc_l_tmp_load_result_n2372 = hxc_l_adventureTerrainTexture;
                    bool hxc_l_tmp_load_result_n2373 = hxc_l_adventureTerrainTextureReady;
                    hxc_l_gc_roots[677] = (const void *)hxc_l_levelView;
                    int32_t hxc_l_tmp_class_field_load_result_n2375 = (*hxc_l_levelView).hxc_waterCell;
                    hxc_caxecraft_app_DistantHorizonRenderer_draw(hxc_l_tmp_owned_class_field_address_n2366, hxc_l_tmp_instance_call_result_n2368, hxc_l_tmp_length_n2369, hxc_l_tmp_load_result_n2370, hxc_l_tmp_load_result_n2371, hxc_l_tmp_load_result_n2372, hxc_l_tmp_load_result_n2373, hxc_l_tmp_class_field_load_result_n2375);
                  }
                  if (hxc_l_portalVisible)
                  {
                    hxc_l_gc_roots[678] = (const void *)hxc_l_portal_haa34102dc467;
                    struct hxc_caxecraft_app_StagedPlayableLevel *hxc_l_tmp_class_field_load_result_n2378 = (*hxc_l_portal_haa34102dc467).hxc_stagedValue;
                    hxc_l_gc_roots[679] = (const void *)hxc_l_tmp_class_field_load_result_n2378;
                    struct hxc_caxecraft_app_StagedPlayableLevel *hxc_l_preview_h9b63c6ff2914 = hxc_l_tmp_class_field_load_result_n2378;
                    if (hxc_l_self == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_app_TerrainRenderer *hxc_l_tmp_owned_class_field_address_n2379 = &(*hxc_l_self).hxc_portalTerrainRenderer;
                    struct hxc_caxecraft_app_StagedPlayableLevel *hxc_l_tmp_load_result_n2380 = hxc_l_preview_h9b63c6ff2914;
                    hxc_l_gc_roots[680] = (const void *)hxc_l_tmp_load_result_n2380;
                    if (hxc_l_tmp_load_result_n2380 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_class_field_load_result_n2381 = (*hxc_l_tmp_load_result_n2380).hxc_stagedView;
                    hxc_l_gc_roots[681] = (const void *)hxc_l_tmp_class_field_load_result_n2381;
                    if (hxc_l_tmp_class_field_load_result_n2381 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_content_LoadedContentGeneration *hxc_l_tmp_class_field_load_result_n2382 = (*hxc_l_tmp_class_field_load_result_n2381).hxc_loadedGeneration;
                    hxc_l_gc_roots[682] = (const void *)hxc_l_tmp_class_field_load_result_n2382;
                    if (hxc_l_tmp_class_field_load_result_n2382 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_class_field_load_result_n2383 = (*hxc_l_tmp_class_field_load_result_n2382).hxc_ownedSession;
                    hxc_l_gc_roots[683] = (const void *)hxc_l_tmp_class_field_load_result_n2383;
                    if (hxc_l_tmp_class_field_load_result_n2383 == NULL)
                    {
                      abort();
                    }
                    size_t hxc_l_tmp_length_n2385;
                    const uint8_t *hxc_l_tmp_instance_call_result_n2384 = hxc_caxecraft_domain_GameSession_worldView(hxc_l_tmp_class_field_load_result_n2383, &hxc_l_tmp_length_n2385);
                    hxc_l_gc_roots[684] = (const void *)hxc_l_preview_h9b63c6ff2914;
                    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_class_field_load_result_n2387 = (*hxc_l_preview_h9b63c6ff2914).hxc_stagedView;
                    hxc_l_gc_roots[685] = (const void *)hxc_l_tmp_class_field_load_result_n2387;
                    if (hxc_l_tmp_class_field_load_result_n2387 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_content_LoadedContentGeneration *hxc_l_tmp_class_field_load_result_n2388 = (*hxc_l_tmp_class_field_load_result_n2387).hxc_loadedGeneration;
                    hxc_l_gc_roots[686] = (const void *)hxc_l_tmp_class_field_load_result_n2388;
                    if (hxc_l_tmp_class_field_load_result_n2388 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_class_field_load_result_n2389 = (*hxc_l_tmp_class_field_load_result_n2388).hxc_ownedSession;
                    hxc_l_gc_roots[687] = (const void *)hxc_l_tmp_class_field_load_result_n2389;
                    if (hxc_l_tmp_class_field_load_result_n2389 == NULL)
                    {
                      abort();
                    }
                    int32_t hxc_l_tmp_class_field_load_result_n2390 = (*hxc_l_tmp_class_field_load_result_n2389).hxc_authoredWidth;
                    struct Texture hxc_l_tmp_load_result_n2391 = hxc_l_terrainTexture;
                    bool hxc_l_tmp_load_result_n2392 = hxc_l_terrainTextureReady;
                    struct Texture hxc_l_tmp_load_result_n2393 = hxc_l_adventureTerrainTexture;
                    bool hxc_l_tmp_load_result_n2394 = hxc_l_adventureTerrainTextureReady;
                    double hxc_l_tmp_record_field_load_result_n2395 = hxc_l_renderPosition.hxc_x;
                    double hxc_l_tmp_record_field_load_result_n2396 = hxc_l_renderPosition.hxc_z;
                    hxc_l_gc_roots[688] = (const void *)hxc_l_portal_haa34102dc467;
                    double hxc_l_tmp_class_field_load_result_n2398 = (*hxc_l_portal_haa34102dc467).hxc_offsetXValue;
                    hxc_l_gc_roots[689] = (const void *)hxc_l_portal_haa34102dc467;
                    double hxc_l_tmp_class_field_load_result_n2400 = (*hxc_l_portal_haa34102dc467).hxc_offsetYValue;
                    hxc_l_gc_roots[690] = (const void *)hxc_l_portal_haa34102dc467;
                    double hxc_l_tmp_class_field_load_result_n2402 = (*hxc_l_portal_haa34102dc467).hxc_offsetZValue;
                    hxc_caxecraft_app_TerrainRenderer_drawTranslated(hxc_l_tmp_owned_class_field_address_n2379, hxc_l_tmp_instance_call_result_n2384, hxc_l_tmp_length_n2385, hxc_l_tmp_class_field_load_result_n2390, hxc_l_tmp_load_result_n2391, hxc_l_tmp_load_result_n2392, hxc_l_tmp_load_result_n2393, hxc_l_tmp_load_result_n2394, hxc_l_tmp_record_field_load_result_n2395, hxc_l_tmp_record_field_load_result_n2396, hxc_l_tmp_class_field_load_result_n2398, hxc_l_tmp_class_field_load_result_n2400, hxc_l_tmp_class_field_load_result_n2402);
                  }
                  if (hxc_l_self == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_app_TerrainRenderer *hxc_l_tmp_owned_class_field_address_n2403 = &(*hxc_l_self).hxc_terrainRenderer;
                  struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n2404 = hxc_l_session;
                  hxc_l_gc_roots[691] = (const void *)hxc_l_tmp_load_result_n2404;
                  if (hxc_l_tmp_load_result_n2404 == NULL)
                  {
                    abort();
                  }
                  size_t hxc_l_tmp_length_n2406;
                  const uint8_t *hxc_l_tmp_instance_call_result_n2405 = hxc_caxecraft_domain_GameSession_worldView(hxc_l_tmp_load_result_n2404, &hxc_l_tmp_length_n2406);
                  hxc_l_gc_roots[692] = (const void *)hxc_l_session;
                  int32_t hxc_l_tmp_class_field_load_result_n2408 = (*hxc_l_session).hxc_authoredWidth;
                  struct Texture hxc_l_tmp_load_result_n2409 = hxc_l_terrainTexture;
                  bool hxc_l_tmp_load_result_n2410 = hxc_l_terrainTextureReady;
                  struct Texture hxc_l_tmp_load_result_n2411 = hxc_l_adventureTerrainTexture;
                  bool hxc_l_tmp_load_result_n2412 = hxc_l_adventureTerrainTextureReady;
                  double hxc_l_tmp_record_field_load_result_n2413 = hxc_l_renderPosition.hxc_x;
                  struct hxc_caxecraft_app_TerrainRenderCounters hxc_l_tmp_instance_call_result_n2415 = hxc_caxecraft_app_TerrainRenderer_draw(hxc_l_tmp_owned_class_field_address_n2403, hxc_l_tmp_instance_call_result_n2405, hxc_l_tmp_length_n2406, hxc_l_tmp_class_field_load_result_n2408, hxc_l_tmp_load_result_n2409, hxc_l_tmp_load_result_n2410, hxc_l_tmp_load_result_n2411, hxc_l_tmp_load_result_n2412, hxc_l_tmp_record_field_load_result_n2413, hxc_l_renderPosition.hxc_z);
                  struct hxc_caxecraft_app_TerrainRenderCounters hxc_l_renderCounters = hxc_l_tmp_instance_call_result_n2415;
                  struct hxc_caxecraft_domain_PlayerCameraView hxc_l_tmp_load_result_n2416 = hxc_l_cameraView;
                  int32_t hxc_l_tmp_native_call_result_n2417 = GetScreenWidth();
                  int32_t hxc_l_tmp_native_call_result_n2418 = GetScreenHeight();
                  struct hxc_caxecraft_domain_CameraSight hxc_l_tmp_call_result_n2419 = hxc_caxecraft_domain_CameraSight_cameraSight(hxc_l_tmp_load_result_n2416, (int32_t)hxc_l_tmp_native_call_result_n2417, (int32_t)hxc_l_tmp_native_call_result_n2418);
                  struct hxc_caxecraft_domain_CameraSight hxc_l_sight = hxc_l_tmp_call_result_n2419;
                  struct hxc_caxecraft_domain_CameraSight hxc_l_tmp_load_result_n2420 = hxc_l_sight;
                  struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n2421 = hxc_l_contentRegistry;
                  hxc_l_gc_roots[693] = (const void *)hxc_l_tmp_load_result_n2421;
                  struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n2422 = hxc_l_session;
                  hxc_l_gc_roots[694] = (const void *)hxc_l_tmp_load_result_n2422;
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2423 = hxc_l_levelView;
                  hxc_l_gc_roots[695] = (const void *)hxc_l_tmp_load_result_n2423;
                  struct Texture hxc_l_tmp_load_result_n2424 = hxc_l_entityTexture;
                  bool hxc_l_tmp_load_result_n2425 = hxc_l_entityTextureReady;
                  struct Texture hxc_l_tmp_load_result_n2426 = hxc_l_itemTexture;
                  bool hxc_l_tmp_load_result_n2427 = hxc_l_itemTextureReady;
                  struct Texture hxc_l_tmp_load_result_n2428 = hxc_l_adventureItemTexture;
                  bool hxc_l_tmp_load_result_n2429 = hxc_l_adventureItemTextureReady;
                  struct Texture hxc_l_tmp_load_result_n2430 = hxc_l_terrainTexture;
                  bool hxc_l_tmp_load_result_n2431 = hxc_l_terrainTextureReady;
                  struct hxc_caxecraft_app_RuntimeTextureAtlasCatalog *hxc_l_tmp_load_result_n2432 = hxc_l_runtimeTextures;
                  hxc_l_gc_roots[696] = (const void *)hxc_l_tmp_load_result_n2432;
                  struct hxc_caxecraft_app_RuntimeVoxelModelCatalog *hxc_l_tmp_load_result_n2433 = hxc_l_runtimeModels;
                  hxc_l_gc_roots[697] = (const void *)hxc_l_tmp_load_result_n2433;
                  struct hxc_caxecraft_app_VoxelFrameAnimationPlayer *hxc_l_tmp_load_result_n2434 = hxc_l_modelAnimations;
                  struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_load_result_n2435 = hxc_l_frameLevelOwner;
                  hxc_l_gc_roots[698] = (const void *)hxc_l_tmp_load_result_n2435;
                  if (hxc_l_tmp_load_result_n2435 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_ActiveContent *hxc_l_tmp_class_field_load_result_n2436 = (*hxc_l_tmp_load_result_n2435).hxc_content;
                  hxc_l_gc_roots[699] = (const void *)hxc_l_tmp_class_field_load_result_n2436;
                  if (hxc_l_tmp_class_field_load_result_n2436 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_LoadedContentGeneration *hxc_l_tmp_class_field_load_result_n2437 = (*hxc_l_tmp_class_field_load_result_n2436).hxc_active;
                  hxc_l_gc_roots[700] = (const void *)hxc_l_tmp_class_field_load_result_n2437;
                  if (hxc_l_tmp_class_field_load_result_n2437 == NULL)
                  {
                    abort();
                  }
                  int32_t hxc_l_tmp_class_field_load_result_n2438 = (*hxc_l_tmp_class_field_load_result_n2437).hxc_generationIdValue;
                  hxc_caxecraft_app_StatefulObjectRenderer_drawStatefulObjects(hxc_l_tmp_load_result_n2420, hxc_l_tmp_load_result_n2421, hxc_l_tmp_load_result_n2422, hxc_l_tmp_load_result_n2423, hxc_l_tmp_load_result_n2424, hxc_l_tmp_load_result_n2425, hxc_l_tmp_load_result_n2426, hxc_l_tmp_load_result_n2427, hxc_l_tmp_load_result_n2428, hxc_l_tmp_load_result_n2429, hxc_l_tmp_load_result_n2430, hxc_l_tmp_load_result_n2431, hxc_l_tmp_load_result_n2432, hxc_l_tmp_load_result_n2433, hxc_l_tmp_load_result_n2434, hxc_l_tmp_class_field_load_result_n2438, hxc_l_completedTicks);
                  struct hxc_caxecraft_app_RuntimeTextureAtlasCatalog *hxc_l_tmp_load_result_n2440 = hxc_l_runtimeTextures;
                  hxc_l_gc_roots[701] = (const void *)hxc_l_tmp_load_result_n2440;
                  if (hxc_l_tmp_load_result_n2440 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_app_BillboardBatch *hxc_l_tmp_owned_class_field_address_n2441 = &(*hxc_l_tmp_load_result_n2440).hxc_sprites;
                  struct hxc_caxecraft_app_BillboardBatch *hxc_l_sprites = hxc_l_tmp_owned_class_field_address_n2441;
                  struct hxc_caxecraft_app_BillboardBatch *hxc_l_tmp_load_result_n2442 = hxc_l_sprites;
                  hxc_caxecraft_app_BillboardBatch_begin(hxc_l_tmp_load_result_n2442, hxc_l_camera);
                  if (hxc_l_cameraView.hxc_avatarVisible)
                  {
                    struct hxc_caxecraft_app_RuntimeTextureAtlasCatalog *hxc_l_tmp_load_result_n2445 = hxc_l_runtimeTextures;
                    hxc_l_gc_roots[702] = (const void *)hxc_l_tmp_load_result_n2445;
                    double hxc_l_tmp_record_field_load_result_n2446 = hxc_l_renderPosition.hxc_x;
                    double hxc_l_tmp_record_field_load_result_n2447 = hxc_l_renderPosition.hxc_y;
                    hxc_caxecraft_app_CaxecraftApp_drawPlayerAvatar(hxc_l_tmp_load_result_n2445, hxc_l_tmp_record_field_load_result_n2446, hxc_l_tmp_record_field_load_result_n2447, hxc_l_renderPosition.hxc_z);
                  }
                  struct hxc_caxecraft_app_RuntimeTextureAtlasCatalog *hxc_l_tmp_load_result_n2449 = hxc_l_runtimeTextures;
                  hxc_l_gc_roots[703] = (const void *)hxc_l_tmp_load_result_n2449;
                  struct hxc_array_ref *hxc_l_tmp_load_result_n2450 = hxc_l_dialogueActors;
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2451 = hxc_l_levelView;
                  hxc_l_gc_roots[704] = (const void *)hxc_l_tmp_load_result_n2451;
                  struct hxc_array_ref *hxc_l_tmp_load_result_n2452 = hxc_l_enemies;
                  hxc_caxecraft_app_CaxecraftApp_drawActors(hxc_l_tmp_load_result_n2449, hxc_l_tmp_load_result_n2450, hxc_l_tmp_load_result_n2451, hxc_l_tmp_load_result_n2452, hxc_l_itemDrops);
                  struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n2454 = hxc_l_contentRegistry;
                  hxc_l_gc_roots[705] = (const void *)hxc_l_tmp_load_result_n2454;
                  struct hxc_caxecraft_app_RuntimeTextureAtlasCatalog *hxc_l_tmp_load_result_n2455 = hxc_l_runtimeTextures;
                  hxc_l_gc_roots[706] = (const void *)hxc_l_tmp_load_result_n2455;
                  struct hxc_optional_caxecraft_domain_CompanionState hxc_l_tmp_record_field_load_result_n2456 = hxc_l_committedView.hxc_companion;
                  double hxc_l_tmp_load_result_n2457 = hxc_l_lookX;
                  double hxc_l_tmp_load_result_n2458 = hxc_l_lookZ;
                  hxc_caxecraft_app_CompanionRenderer_drawCompanion(hxc_l_tmp_load_result_n2454, hxc_l_tmp_load_result_n2455, hxc_l_tmp_record_field_load_result_n2456, hxc_l_tmp_load_result_n2457, hxc_l_tmp_load_result_n2458, hxc_l_accumulator / 0.05);
                  struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n2460 = hxc_l_contentRegistry;
                  hxc_l_gc_roots[707] = (const void *)hxc_l_tmp_load_result_n2460;
                  struct hxc_caxecraft_app_BillboardBatch *hxc_l_tmp_load_result_n2461 = hxc_l_sprites;
                  struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n2462 = hxc_l_session;
                  hxc_l_gc_roots[708] = (const void *)hxc_l_tmp_load_result_n2462;
                  if (hxc_l_tmp_load_result_n2462 == NULL)
                  {
                    abort();
                  }
                  size_t hxc_l_tmp_length_n2464;
                  const int32_t *hxc_l_tmp_instance_call_result_n2463 = hxc_caxecraft_domain_GameSession_authoredItemsView(hxc_l_tmp_load_result_n2462, &hxc_l_tmp_length_n2464);
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2465 = hxc_l_levelView;
                  hxc_l_gc_roots[709] = (const void *)hxc_l_tmp_load_result_n2465;
                  struct Texture hxc_l_tmp_load_result_n2466 = hxc_l_itemTexture;
                  bool hxc_l_tmp_load_result_n2467 = hxc_l_itemTextureReady;
                  struct Texture hxc_l_tmp_load_result_n2468 = hxc_l_adventureItemTexture;
                  bool hxc_l_tmp_load_result_n2469 = hxc_l_adventureItemTextureReady;
                  hxc_l_gc_roots[710] = (const void *)hxc_l_runtimeTextures;
                  hxc_caxecraft_app_AuthoredItemRenderer_drawWorldItems(hxc_l_tmp_load_result_n2460, hxc_l_tmp_load_result_n2461, hxc_l_tmp_instance_call_result_n2463, hxc_l_tmp_length_n2464, hxc_l_tmp_load_result_n2465, hxc_l_tmp_load_result_n2466, hxc_l_tmp_load_result_n2467, hxc_l_tmp_load_result_n2468, hxc_l_tmp_load_result_n2469, hxc_l_runtimeTextures);
                  struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n2471 = hxc_l_contentRegistry;
                  hxc_l_gc_roots[711] = (const void *)hxc_l_tmp_load_result_n2471;
                  struct hxc_caxecraft_app_BillboardBatch *hxc_l_tmp_load_result_n2472 = hxc_l_sprites;
                  struct hxc_array_ref *hxc_l_tmp_load_result_n2473 = hxc_l_itemDrops;
                  struct Texture hxc_l_tmp_load_result_n2474 = hxc_l_itemTexture;
                  bool hxc_l_tmp_load_result_n2475 = hxc_l_itemTextureReady;
                  struct Texture hxc_l_tmp_load_result_n2476 = hxc_l_adventureItemTexture;
                  bool hxc_l_tmp_load_result_n2477 = hxc_l_adventureItemTextureReady;
                  hxc_l_gc_roots[712] = (const void *)hxc_l_runtimeTextures;
                  hxc_caxecraft_app_AuthoredItemRenderer_drawItemDrops(hxc_l_tmp_load_result_n2471, hxc_l_tmp_load_result_n2472, hxc_l_tmp_load_result_n2473, hxc_l_tmp_load_result_n2474, hxc_l_tmp_load_result_n2475, hxc_l_tmp_load_result_n2476, hxc_l_tmp_load_result_n2477, hxc_l_runtimeTextures);
                  bool hxc_l_tmp_load_result_n2479 = hxc_l_terrainTextureReady;
                  bool hxc_l_tmp_short_circuit_result_n696 = hxc_l_tmp_load_result_n2479;
                  if (hxc_l_tmp_load_result_n2479)
                  {
                    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2480 = hxc_l_levelView;
                    hxc_l_gc_roots[713] = (const void *)hxc_l_tmp_load_result_n2480;
                    if (hxc_l_tmp_load_result_n2480 == NULL)
                    {
                      abort();
                    }
                    int32_t hxc_l_tmp_class_field_load_result_n2481 = (*hxc_l_tmp_load_result_n2480).hxc_waterCell;
                    hxc_l_tmp_short_circuit_result_n696 = hxc_l_tmp_class_field_load_result_n2481 >= 0;
                  }
                  if (hxc_l_tmp_short_circuit_result_n696)
                  {
                    if (hxc_l_self == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_app_BillboardBatch *hxc_l_tmp_owned_class_field_address_n2483 = &(*hxc_l_self).hxc_underwaterSprites;
                    hxc_caxecraft_app_BillboardBatch_begin(hxc_l_tmp_owned_class_field_address_n2483, hxc_l_camera);
                    struct hxc_caxecraft_app_BillboardBatch *hxc_l_tmp_load_result_n2485 = hxc_l_sprites;
                    if (hxc_l_tmp_load_result_n2485 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n2486 = hxc_l_session;
                    hxc_l_gc_roots[714] = (const void *)hxc_l_tmp_load_result_n2486;
                    if (hxc_l_tmp_load_result_n2486 == NULL)
                    {
                      abort();
                    }
                    size_t hxc_l_tmp_length_n2488;
                    const uint8_t *hxc_l_tmp_instance_call_result_n2487 = hxc_caxecraft_domain_GameSession_worldView(hxc_l_tmp_load_result_n2486, &hxc_l_tmp_length_n2488);
                    if (hxc_l_self == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_app_BillboardBatch *hxc_l_tmp_owned_class_field_address_n2489 = &(*hxc_l_self).hxc_underwaterSprites;
                    hxc_caxecraft_app_BillboardBatch_splitUnderwater(hxc_l_tmp_load_result_n2485, hxc_l_tmp_instance_call_result_n2487, hxc_l_tmp_length_n2488, hxc_l_tmp_owned_class_field_address_n2489);
                    if (hxc_l_self == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_app_BillboardBatch *hxc_l_tmp_owned_class_field_address_n2490 = &(*hxc_l_self).hxc_underwaterSprites;
                    hxc_caxecraft_app_BillboardBatch_draw(hxc_l_tmp_owned_class_field_address_n2490, hxc_l_camera);
                  }
                  if (hxc_l_portalVisible)
                  {
                    hxc_l_gc_roots[715] = (const void *)hxc_l_portal_haa34102dc467;
                    struct hxc_caxecraft_app_StagedPlayableLevel *hxc_l_tmp_class_field_load_result_n2494 = (*hxc_l_portal_haa34102dc467).hxc_stagedValue;
                    hxc_l_gc_roots[716] = (const void *)hxc_l_tmp_class_field_load_result_n2494;
                    struct hxc_caxecraft_app_StagedPlayableLevel *hxc_l_preview_h9687b5a49d9d = hxc_l_tmp_class_field_load_result_n2494;
                    if (hxc_l_self == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_app_WaterRenderer *hxc_l_tmp_owned_class_field_address_n2495 = &(*hxc_l_self).hxc_portalWaterRenderer;
                    struct hxc_caxecraft_app_StagedPlayableLevel *hxc_l_tmp_load_result_n2496 = hxc_l_preview_h9687b5a49d9d;
                    hxc_l_gc_roots[717] = (const void *)hxc_l_tmp_load_result_n2496;
                    if (hxc_l_tmp_load_result_n2496 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_class_field_load_result_n2497 = (*hxc_l_tmp_load_result_n2496).hxc_stagedView;
                    hxc_l_gc_roots[718] = (const void *)hxc_l_tmp_class_field_load_result_n2497;
                    if (hxc_l_tmp_class_field_load_result_n2497 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_content_LoadedContentGeneration *hxc_l_tmp_class_field_load_result_n2498 = (*hxc_l_tmp_class_field_load_result_n2497).hxc_loadedGeneration;
                    hxc_l_gc_roots[719] = (const void *)hxc_l_tmp_class_field_load_result_n2498;
                    if (hxc_l_tmp_class_field_load_result_n2498 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_class_field_load_result_n2499 = (*hxc_l_tmp_class_field_load_result_n2498).hxc_ownedSession;
                    hxc_l_gc_roots[720] = (const void *)hxc_l_tmp_class_field_load_result_n2499;
                    if (hxc_l_tmp_class_field_load_result_n2499 == NULL)
                    {
                      abort();
                    }
                    size_t hxc_l_tmp_length_n2501;
                    const uint8_t *hxc_l_tmp_instance_call_result_n2500 = hxc_caxecraft_domain_GameSession_worldView(hxc_l_tmp_class_field_load_result_n2499, &hxc_l_tmp_length_n2501);
                    struct Texture hxc_l_tmp_load_result_n2502 = hxc_l_terrainTexture;
                    bool hxc_l_tmp_load_result_n2503 = hxc_l_terrainTextureReady;
                    hxc_l_gc_roots[721] = (const void *)hxc_l_preview_h9687b5a49d9d;
                    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_class_field_load_result_n2505 = (*hxc_l_preview_h9687b5a49d9d).hxc_stagedView;
                    hxc_l_gc_roots[722] = (const void *)hxc_l_tmp_class_field_load_result_n2505;
                    if (hxc_l_tmp_class_field_load_result_n2505 == NULL)
                    {
                      abort();
                    }
                    int32_t hxc_l_tmp_class_field_load_result_n2506 = (*hxc_l_tmp_class_field_load_result_n2505).hxc_waterCell;
                    double hxc_l_tmp_load_result_n2507 = hxc_l_eyeX;
                    double hxc_l_tmp_load_result_n2508 = hxc_l_eyeY;
                    double hxc_l_tmp_load_result_n2509 = hxc_l_eyeZ;
                    hxc_l_gc_roots[723] = (const void *)hxc_l_portal_haa34102dc467;
                    double hxc_l_tmp_class_field_load_result_n2511 = (*hxc_l_portal_haa34102dc467).hxc_offsetXValue;
                    hxc_l_gc_roots[724] = (const void *)hxc_l_portal_haa34102dc467;
                    double hxc_l_tmp_class_field_load_result_n2513 = (*hxc_l_portal_haa34102dc467).hxc_offsetYValue;
                    hxc_l_gc_roots[725] = (const void *)hxc_l_portal_haa34102dc467;
                    double hxc_l_tmp_class_field_load_result_n2515 = (*hxc_l_portal_haa34102dc467).hxc_offsetZValue;
                    hxc_caxecraft_app_WaterRenderer_drawTranslated(hxc_l_tmp_owned_class_field_address_n2495, hxc_l_tmp_instance_call_result_n2500, hxc_l_tmp_length_n2501, hxc_l_tmp_load_result_n2502, hxc_l_tmp_load_result_n2503, hxc_l_tmp_class_field_load_result_n2506, hxc_l_tmp_load_result_n2507, hxc_l_tmp_load_result_n2508, hxc_l_tmp_load_result_n2509, hxc_l_tmp_class_field_load_result_n2511, hxc_l_tmp_class_field_load_result_n2513, hxc_l_tmp_class_field_load_result_n2515);
                  }
                  if (hxc_l_self == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_app_WaterRenderer *hxc_l_tmp_owned_class_field_address_n2516 = &(*hxc_l_self).hxc_waterRenderer;
                  struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n2517 = hxc_l_session;
                  hxc_l_gc_roots[726] = (const void *)hxc_l_tmp_load_result_n2517;
                  if (hxc_l_tmp_load_result_n2517 == NULL)
                  {
                    abort();
                  }
                  size_t hxc_l_tmp_length_n2519;
                  const uint8_t *hxc_l_tmp_instance_call_result_n2518 = hxc_caxecraft_domain_GameSession_worldView(hxc_l_tmp_load_result_n2517, &hxc_l_tmp_length_n2519);
                  struct Texture hxc_l_tmp_load_result_n2520 = hxc_l_terrainTexture;
                  bool hxc_l_tmp_load_result_n2521 = hxc_l_terrainTextureReady;
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2522 = hxc_l_levelView;
                  hxc_l_gc_roots[727] = (const void *)hxc_l_tmp_load_result_n2522;
                  if (hxc_l_tmp_load_result_n2522 == NULL)
                  {
                    abort();
                  }
                  int32_t hxc_l_tmp_class_field_load_result_n2523 = (*hxc_l_tmp_load_result_n2522).hxc_waterCell;
                  double hxc_l_tmp_load_result_n2524 = hxc_l_eyeX;
                  double hxc_l_tmp_load_result_n2525 = hxc_l_eyeY;
                  struct hxc_caxecraft_app_WaterRenderCounters hxc_l_tmp_instance_call_result_n2527 = hxc_caxecraft_app_WaterRenderer_draw(hxc_l_tmp_owned_class_field_address_n2516, hxc_l_tmp_instance_call_result_n2518, hxc_l_tmp_length_n2519, hxc_l_tmp_load_result_n2520, hxc_l_tmp_load_result_n2521, hxc_l_tmp_class_field_load_result_n2523, hxc_l_tmp_load_result_n2524, hxc_l_tmp_load_result_n2525, hxc_l_eyeZ);
                  struct hxc_caxecraft_app_WaterRenderCounters hxc_l_waterCounters = hxc_l_tmp_instance_call_result_n2527;
                  int32_t hxc_l_tmp_record_field_load_result_n2528 = hxc_l_renderCounters.hxc_visible;
                  int32_t hxc_l_totalVisible = hxc_i32_add_wrapping(hxc_l_tmp_record_field_load_result_n2528, hxc_l_waterCounters.hxc_visible);
                  int32_t hxc_l_tmp_record_field_load_result_n2530 = hxc_l_renderCounters.hxc_drawCalls;
                  int32_t hxc_l_totalDrawCalls = hxc_i32_add_wrapping(hxc_l_tmp_record_field_load_result_n2530, hxc_l_waterCounters.hxc_drawCalls);
                  struct hxc_caxecraft_app_BillboardBatch *hxc_l_tmp_load_result_n2532 = hxc_l_sprites;
                  if (hxc_l_tmp_load_result_n2532 == NULL)
                  {
                    abort();
                  }
                  hxc_caxecraft_app_BillboardBatch_draw(hxc_l_tmp_load_result_n2532, hxc_l_camera);
                  if (hxc_l_hit.hxc_hit)
                  {
                    double hxc_l_y_h6093a305e118 = (double)hxc_l_hit.hxc_cellY + 0.5;
                    double hxc_l_z_h7a74e966f107 = (double)hxc_l_hit.hxc_cellZ + 0.5;
                    int32_t hxc_l_tmp_record_field_load_result_n2537 = hxc_l_hit.hxc_cellX;
                    double hxc_l_tmp_load_result_n2538 = hxc_l_y_h6093a305e118;
                    DrawCubeWires((struct Vector3){ .x = (float)((double)hxc_l_tmp_record_field_load_result_n2537 + 0.5), .y = (float)hxc_l_tmp_load_result_n2538, .z = (float)hxc_l_z_h7a74e966f107 }, (float)1.04, (float)1.04, (float)1.04, (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 });
                  }
                  EndMode3D();
                  if (hxc_l_cameraWaterBlend > 0.0)
                  {
                    int32_t hxc_l_overlayAlpha = hxc_f64_to_i32_saturating(105.0 * hxc_l_cameraWaterBlend);
                    int32_t hxc_l_tmp_native_call_result_n2544 = GetScreenWidth();
                    int32_t hxc_l_width_h8d146061bbc9 = (int32_t)hxc_l_tmp_native_call_result_n2544;
                    int32_t hxc_l_tmp_native_call_result_n2545 = GetScreenHeight();
                    int32_t hxc_l_height_h2f82b08a7bce = (int32_t)hxc_l_tmp_native_call_result_n2545;
                    uint8_t hxc_l_red_h7fac96bb4734 = (uint8_t)31;
                    uint8_t hxc_l_green_h9a8912793d82 = (uint8_t)115;
                    uint8_t hxc_l_blue_h5752da04593b = (uint8_t)154;
                    int32_t hxc_l_tmp_load_result_n2546 = hxc_l_overlayAlpha;
                    int32_t hxc_l_tmp_conditional_result_n710 = 0;
                    if (hxc_l_tmp_load_result_n2546 < 0)
                    {
                      hxc_l_tmp_conditional_result_n710 = 0;
                    }
                    else
                    {
                      int32_t hxc_l_tmp_load_result_n2547 = hxc_l_overlayAlpha;
                      int32_t hxc_l_tmp_conditional_result_n711 = 0;
                      if (hxc_l_tmp_load_result_n2547 > 255)
                      {
                        hxc_l_tmp_conditional_result_n711 = 255;
                      }
                      else
                      {
                        hxc_l_tmp_conditional_result_n711 = hxc_l_overlayAlpha;
                      }
                      hxc_l_tmp_conditional_result_n710 = hxc_l_tmp_conditional_result_n711;
                    }
                    uint8_t hxc_l_alpha_hbc622abb0f71 = (uint8_t)hxc_l_tmp_conditional_result_n710;
                    uint8_t hxc_l_tmp_load_result_n2551 = hxc_l_red_h7fac96bb4734;
                    uint8_t hxc_l_tmp_load_result_n2552 = hxc_l_green_h9a8912793d82;
                    uint8_t hxc_l_tmp_load_result_n2553 = hxc_l_blue_h5752da04593b;
                    struct Color hxc_l_this1_h42212f34ad1e = (struct Color){ .r = hxc_l_tmp_load_result_n2551, .g = hxc_l_tmp_load_result_n2552, .b = hxc_l_tmp_load_result_n2553, .a = hxc_l_alpha_hbc622abb0f71 };
                    int32_t hxc_l_tmp_load_result_n2556 = hxc_l_width_h8d146061bbc9;
                    int32_t hxc_l_tmp_load_result_n2557 = hxc_l_height_h2f82b08a7bce;
                    DrawRectangle((int32_t)0, (int32_t)0, (int32_t)hxc_l_tmp_load_result_n2556, (int32_t)hxc_l_tmp_load_result_n2557, hxc_l_this1_h42212f34ad1e);
                  }
                  struct hxc_optional_caxecraft_app_ConversationState hxc_l_tmp_load_result_n2559 = hxc_l_conversation;
                  bool hxc_l_tmp_short_circuit_result_n714 = !hxc_l_tmp_load_result_n2559.hxc_has_value;
                  if (!!hxc_l_tmp_load_result_n2559.hxc_has_value)
                  {
                    bool hxc_l_tmp_string_null_equality_result_n715 = hxc_l_activeDialogue.data == NULL;
                    hxc_l_tmp_short_circuit_result_n714 = hxc_l_tmp_string_null_equality_result_n715;
                  }
                  bool hxc_l_tmp_short_circuit_load_result_n2562 = hxc_l_tmp_short_circuit_result_n714;
                  hxc_string hxc_l_tmp_conditional_managed_result_n716 = { 0 };
                  if (hxc_l_tmp_short_circuit_load_result_n2562)
                  {
                    hxc_l_tmp_conditional_managed_result_n716 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                    if (hxc_string_retain(hxc_l_tmp_conditional_managed_result_n716) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                  }
                  else
                  {
                    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2563 = hxc_l_levelView;
                    hxc_l_gc_roots[728] = (const void *)hxc_l_tmp_load_result_n2563;
                    if (hxc_l_tmp_load_result_n2563 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2564 = (*hxc_l_tmp_load_result_n2563).hxc_levelPresentation;
                    hxc_l_gc_roots[729] = (const void *)hxc_l_tmp_class_field_load_result_n2564;
                    if (hxc_l_tmp_class_field_load_result_n2564 == NULL)
                    {
                      abort();
                    }
                    hxc_string hxc_l_tmp_load_result_n2565 = hxc_l_activeDialogue;
                    struct hxc_optional_caxecraft_app_ConversationState hxc_l_tmp_load_result_n2566 = hxc_l_conversation;
                    if (!hxc_l_tmp_load_result_n2566.hxc_has_value)
                    {
                      abort();
                    }
                    hxc_string hxc_l_tmp_instance_call_result_n2569 = hxc_caxecraft_content_RuntimeLevelPresentation_dialogueSpeaker(hxc_l_tmp_class_field_load_result_n2564, hxc_l_tmp_load_result_n2565, hxc_l_tmp_load_result_n2566.hxc_value.hxc_lineIndex);
                    hxc_l_tmp_conditional_managed_result_n716 = hxc_l_tmp_instance_call_result_n2569;
                  }
                  hxc_string hxc_l_tmp_conditional_managed_move_result_n2570 = hxc_l_tmp_conditional_managed_result_n716;
                  hxc_l_conversationSpeaker = hxc_l_tmp_conditional_managed_move_result_n2570;
                  enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n2571 = hxc_l_screen;
                  enum hxc_caxecraft_app_LevelProblemReader hxc_l_tmp_call_result_n2573 = hxc_caxecraft_app_LevelProblem_levelProblemReader(hxc_l_tmp_load_result_n2571, hxc_l_selectedMode);
                  enum hxc_caxecraft_app_LevelProblemReader hxc_l_problemReader = hxc_l_tmp_call_result_n2573;
                  struct hxc_array_ref *hxc_l_tmp_load_result_n2574 = hxc_l_enemies;
                  double hxc_l_tmp_record_field_load_result_n2575 = hxc_l_character.hxc_body.hxc_x;
                  enum hxc_caxecraft_app_EnemyAlert hxc_l_tmp_call_result_n2577 = hxc_caxecraft_app_EnemyRoster_alertEnemy(hxc_l_tmp_load_result_n2574, hxc_l_tmp_record_field_load_result_n2575, hxc_l_character.hxc_body.hxc_z);
                  enum hxc_caxecraft_app_EnemyAlert hxc_l_enemyAlert = hxc_l_tmp_call_result_n2577;
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2578 = hxc_l_levelView;
                  hxc_l_gc_roots[730] = (const void *)hxc_l_tmp_load_result_n2578;
                  if (hxc_l_tmp_load_result_n2578 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2579 = (*hxc_l_tmp_load_result_n2578).hxc_levelPresentation;
                  hxc_l_gc_roots[731] = (const void *)hxc_l_tmp_class_field_load_result_n2579;
                  enum hxc_caxecraft_app_EnemyAlert hxc_l_tmp_load_result_n2580 = hxc_l_enemyAlert;
                  hxc_string hxc_l_tmp_call_result_n2582 = hxc_caxecraft_localization_UiTypes_scenarioLocale(hxc_l_locale);
                  hxc_l_tmp_static_call_argument_2_owner_n720 = hxc_l_tmp_call_result_n2582;
                  hxc_string hxc_l_tmp_call_result_n2584 = hxc_caxecraft_app_EnemyRoster_enemyAlertText(hxc_l_tmp_class_field_load_result_n2579, hxc_l_tmp_load_result_n2580, hxc_l_tmp_static_call_argument_2_owner_n720);
                  hxc_l_enemyAlertWords = hxc_l_tmp_call_result_n2584;
                  hxc_string hxc_l_tmp_load_result_n2585 = hxc_l_enemyAlertWords;
                  bool hxc_l_tmp_call_result_n2587 = hxc_caxecraft_app_ShortSigns_goalSignMustWait(hxc_l_tmp_load_result_n2585, hxc_l_availableInteractionPrompt);
                  hxc_l_enemyAlertIsShown = hxc_l_tmp_call_result_n2587;
                  double hxc_l_tmp_record_field_x_n722 = hxc_l_character.hxc_body.hxc_x;
                  double hxc_l_tmp_record_field_z_n723 = hxc_l_character.hxc_body.hxc_z;
                  struct hxc_caxecraft_domain_VitalsState hxc_l_tmp_record_field_vitals_n724 = hxc_l_character.hxc_vitals;
                  struct hxc_optional_caxecraft_domain_AquaticEquipment hxc_l_tmp_load_result_n2591 = hxc_l_wornEquipment;
                  int32_t hxc_l_tmp_conditional_result_n725 = 0;
                  if (!hxc_l_tmp_load_result_n2591.hxc_has_value)
                  {
                    hxc_l_tmp_conditional_result_n725 = -1;
                  }
                  else
                  {
                    struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n2592 = hxc_l_contentRegistry;
                    hxc_l_gc_roots[732] = (const void *)hxc_l_tmp_load_result_n2592;
                    if (hxc_l_tmp_load_result_n2592 == NULL)
                    {
                      abort();
                    }
                    struct hxc_optional_caxecraft_domain_AquaticEquipment hxc_l_tmp_load_result_n2593 = hxc_l_wornEquipment;
                    if (!hxc_l_tmp_load_result_n2593.hxc_has_value)
                    {
                      abort();
                    }
                    int32_t hxc_l_tmp_instance_call_result_n2596 = hxc_caxecraft_content_RuntimeContentRegistry_itemStorageCode(hxc_l_tmp_load_result_n2592, hxc_l_tmp_load_result_n2593.hxc_value.hxc_item);
                    hxc_l_tmp_conditional_result_n725 = hxc_l_tmp_instance_call_result_n2596;
                  }
                  int32_t hxc_l_tmp_conditional_load_result_n2597 = hxc_l_tmp_conditional_result_n725;
                  int32_t hxc_l_tmp_load_result_n2598 = hxc_l_aquaticEquipmentFrames;
                  bool hxc_l_tmp_load_result_n2599 = hxc_l_running;
                  struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n2600 = hxc_l_session;
                  hxc_l_gc_roots[733] = (const void *)hxc_l_tmp_load_result_n2600;
                  if (hxc_l_tmp_load_result_n2600 == NULL)
                  {
                    abort();
                  }
                  bool hxc_l_tmp_class_field_load_result_n2601 = (*hxc_l_tmp_load_result_n2600).hxc_playerFlies;
                  bool hxc_l_tmp_record_field_load_result_n2602 = hxc_l_character.hxc_aquatic.hxc_headSubmerged;
                  int32_t hxc_l_tmp_record_field_load_result_n2603 = hxc_l_character.hxc_aquatic.hxc_breathTicks;
                  int32_t hxc_l_tmp_record_field_load_result_n2604 = hxc_l_character.hxc_aquaticProfile.hxc_maximumBreathTicks;
                  struct hxc_caxecraft_domain_VitalsState hxc_l_tmp_record_field_vitals_load_result_n2605 = hxc_l_tmp_record_field_vitals_n724;
                  double hxc_l_tmp_record_field_x_load_result_n2606 = hxc_l_tmp_record_field_x_n722;
                  struct hxc_caxecraft_app_HudCharacterView hxc_l_hudView_hbe1c8c786183 = (struct hxc_caxecraft_app_HudCharacterView){ .hxc_aquaticEquipmentCode = hxc_l_tmp_conditional_load_result_n2597, .hxc_aquaticEquipmentVisible = hxc_l_tmp_load_result_n2598 > 0, .hxc_breathTicks = hxc_l_tmp_record_field_load_result_n2603, .hxc_flying = hxc_l_tmp_class_field_load_result_n2601, .hxc_headSubmerged = hxc_l_tmp_record_field_load_result_n2602, .hxc_maximumBreathTicks = hxc_l_tmp_record_field_load_result_n2604, .hxc_running = hxc_l_tmp_load_result_n2599, .hxc_vitals = hxc_l_tmp_record_field_vitals_load_result_n2605, .hxc_x = hxc_l_tmp_record_field_x_load_result_n2606, .hxc_z = hxc_l_tmp_record_field_z_n723 };
                  struct hxc_caxecraft_app_ShortSigns *hxc_l_tmp_load_result_n2609 = hxc_l_shortSigns;
                  if (hxc_l_tmp_load_result_n2609 == NULL)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_instance_call_result_n2610 = hxc_caxecraft_app_ShortSigns_answerSign(hxc_l_tmp_load_result_n2609);
                  hxc_l_hudView1 = hxc_l_tmp_instance_call_result_n2610;
                  struct hxc_caxecraft_app_ShortSigns *hxc_l_tmp_load_result_n2611 = hxc_l_shortSigns;
                  hxc_string hxc_l_tmp_instance_call_result_n2613 = hxc_caxecraft_app_ShortSigns_goalSign(hxc_l_tmp_load_result_n2611, hxc_l_enemyAlertIsShown);
                  hxc_l_hudView2 = hxc_l_tmp_instance_call_result_n2613;
                  struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n2614 = hxc_l_levelProblems;
                  if (hxc_l_tmp_load_result_n2614 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n2615 = hxc_l_uiCatalog;
                  hxc_l_gc_roots[734] = (const void *)hxc_l_tmp_load_result_n2615;
                  int32_t hxc_l_tmp_load_result_n2616 = hxc_l_locale;
                  hxc_string hxc_l_tmp_instance_call_result_n2618 = hxc_caxecraft_app_LevelProblemBoard_text(hxc_l_tmp_load_result_n2614, hxc_l_tmp_load_result_n2615, hxc_l_tmp_load_result_n2616, hxc_l_problemReader);
                  hxc_l_hudView3 = hxc_l_tmp_instance_call_result_n2618;
                  hxc_l_gc_roots[735] = (const void *)hxc_l_session;
                  struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_tmp_instance_call_result_n2620 = hxc_caxecraft_domain_GameSession_ruleFailure(hxc_l_session);
                  hxc_l_tmp_optional_null_equality_owner_n730 = hxc_l_tmp_instance_call_result_n2620;
                  struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_tmp_optional_null_equality_borrow_result_n2621 = hxc_l_tmp_optional_null_equality_owner_n730;
                  bool hxc_l_tmp_short_circuit_result_n731 = hxc_l_tmp_optional_null_equality_borrow_result_n2621.hxc_has_value;
                  if (hxc_l_tmp_optional_null_equality_borrow_result_n2621.hxc_has_value)
                  {
                    struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n2622 = hxc_l_levelProblems;
                    if (hxc_l_tmp_load_result_n2622 == NULL)
                    {
                      abort();
                    }
                    struct hxc_optional_caxecraft_app_LevelProblem hxc_l_tmp_instance_call_result_n2623 = hxc_caxecraft_app_LevelProblemBoard_current(hxc_l_tmp_load_result_n2622);
                    hxc_l_tmp_optional_null_equality_owner_n732 = hxc_l_tmp_instance_call_result_n2623;
                    hxc_l_tmp_short_circuit_result_n731 = !hxc_l_tmp_optional_null_equality_owner_n732.hxc_has_value;
                    hxc_optional_ec65b701_destroy(&hxc_l_tmp_optional_null_equality_owner_n732);
                  }
                  bool hxc_l_tmp_short_circuit_load_result_n2625 = hxc_l_tmp_short_circuit_result_n731;
                  hxc_string hxc_l_tmp_conditional_managed_result_n733 = { 0 };
                  if (hxc_l_tmp_short_circuit_load_result_n2625)
                  {
                    struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n2626 = hxc_l_uiCatalog;
                    hxc_l_gc_roots[736] = (const void *)hxc_l_tmp_load_result_n2626;
                    int32_t hxc_l_tmp_load_result_n2627 = hxc_l_locale;
                    hxc_string hxc_l_tmp_call_result_n2629 = hxc_caxecraft_app_LevelProblem_stoppedLevelSign(hxc_l_tmp_load_result_n2626, hxc_l_tmp_load_result_n2627, hxc_l_problemReader);
                    hxc_l_tmp_conditional_managed_result_n733 = hxc_l_tmp_call_result_n2629;
                  }
                  else
                  {
                    hxc_l_tmp_conditional_managed_result_n733 = (hxc_string){ (const uint8_t *)"", 0, true, NULL };
                    if (hxc_string_retain(hxc_l_tmp_conditional_managed_result_n733) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                  }
                  hxc_string hxc_l_tmp_conditional_managed_move_result_n2630 = hxc_l_tmp_conditional_managed_result_n733;
                  hxc_l_hudView4 = hxc_l_tmp_conditional_managed_move_result_n2630;
                  struct hxc_caxecraft_app_PauseMenu *hxc_l_tmp_load_result_n2631 = hxc_l_pauseMenu;
                  if (hxc_l_tmp_load_result_n2631 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_app_PauseMenuView hxc_l_tmp_instance_call_result_n2632 = hxc_caxecraft_app_PauseMenu_view(hxc_l_tmp_load_result_n2631);
                  struct hxc_caxecraft_app_PauseMenuView hxc_l_hudView5 = hxc_l_tmp_instance_call_result_n2632;
                  struct hxc_caxecraft_audio_GameAudio *hxc_l_tmp_load_result_n2633 = hxc_l_audio;
                  hxc_l_gc_roots[737] = (const void *)hxc_l_tmp_load_result_n2633;
                  if (hxc_l_tmp_load_result_n2633 == NULL)
                  {
                    abort();
                  }
                  enum hxc_caxecraft_audio_SoundStatus hxc_l_tmp_instance_call_result_n2634 = hxc_caxecraft_audio_GameAudio_status(hxc_l_tmp_load_result_n2633);
                  enum hxc_caxecraft_audio_SoundStatus hxc_l_hudView6 = hxc_l_tmp_instance_call_result_n2634;
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2635 = hxc_l_levelView;
                  hxc_l_gc_roots[738] = (const void *)hxc_l_tmp_load_result_n2635;
                  if (hxc_l_tmp_load_result_n2635 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2636 = (*hxc_l_tmp_load_result_n2635).hxc_levelPresentation;
                  hxc_l_gc_roots[739] = (const void *)hxc_l_tmp_class_field_load_result_n2636;
                  if (hxc_l_tmp_class_field_load_result_n2636 == NULL)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_load_result_n2637 = hxc_l_conversationSpeaker;
                  hxc_string hxc_l_tmp_call_result_n2639 = hxc_caxecraft_localization_UiTypes_scenarioLocale(hxc_l_locale);
                  hxc_l_tmp_instance_call_argument_1_owner_n737 = hxc_l_tmp_call_result_n2639;
                  hxc_string hxc_l_tmp_instance_call_result_n2641 = hxc_caxecraft_content_RuntimeLevelPresentation_speakerName(hxc_l_tmp_class_field_load_result_n2636, hxc_l_tmp_load_result_n2637, hxc_l_tmp_instance_call_argument_1_owner_n737);
                  hxc_l_hudView7 = hxc_l_tmp_instance_call_result_n2641;
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2642 = hxc_l_levelView;
                  hxc_l_gc_roots[740] = (const void *)hxc_l_tmp_load_result_n2642;
                  hxc_string hxc_l_tmp_instance_call_result_n2644 = hxc_caxecraft_app_PlayableLevelView_dialogueActorPresentationAsset(hxc_l_tmp_load_result_n2642, hxc_l_conversationSpeaker);
                  hxc_l_hudView8 = hxc_l_tmp_instance_call_result_n2644;
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2645 = hxc_l_levelView;
                  hxc_l_gc_roots[741] = (const void *)hxc_l_tmp_load_result_n2645;
                  int32_t hxc_l_tmp_instance_call_result_n2647 = hxc_caxecraft_app_PlayableLevelView_dialogueActorPresentationCell(hxc_l_tmp_load_result_n2645, hxc_l_conversationSpeaker);
                  int32_t hxc_l_hudView9 = hxc_l_tmp_instance_call_result_n2647;
                  enum hxc_caxecraft_app_InteractionPrompt hxc_l_tmp_load_result_n2648 = hxc_l_availableInteractionPrompt;
                  hxc_string hxc_l_tmp_conditional_managed_result_n741 = { 0 };
                  if (hxc_l_tmp_load_result_n2648 == hxc_caxecraft_app_InteractionPrompt_UseInteractionPrompt)
                  {
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n2650 = hxc_l_session;
                    hxc_l_gc_roots[742] = (const void *)hxc_l_tmp_load_result_n2650;
                    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2651 = hxc_l_levelView;
                    hxc_l_gc_roots[743] = (const void *)hxc_l_tmp_load_result_n2651;
                    hxc_string hxc_l_tmp_call_result_n2653 = hxc_caxecraft_localization_UiTypes_scenarioLocale(hxc_l_locale);
                    hxc_l_tmp_static_call_argument_2_owner_n742 = hxc_l_tmp_call_result_n2653;
                    hxc_string hxc_l_tmp_call_result_n2655 = hxc_caxecraft_app_AvailableInteraction_usableObjectName(hxc_l_tmp_load_result_n2650, hxc_l_tmp_load_result_n2651, hxc_l_tmp_static_call_argument_2_owner_n742);
                    hxc_l_tmp_conditional_managed_result_n741 = hxc_l_tmp_call_result_n2655;
                    if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n742) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                  }
                  else
                  {
                    hxc_l_tmp_conditional_managed_result_n741 = (hxc_string){ (const uint8_t *)"", 0, true, NULL };
                    if (hxc_string_retain(hxc_l_tmp_conditional_managed_result_n741) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                  }
                  hxc_string hxc_l_tmp_conditional_managed_move_result_n2656 = hxc_l_tmp_conditional_managed_result_n741;
                  hxc_l_hudView10 = hxc_l_tmp_conditional_managed_move_result_n2656;
                  struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n2657 = hxc_l_session;
                  hxc_l_gc_roots[744] = (const void *)hxc_l_tmp_load_result_n2657;
                  struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n2658 = hxc_l_uiCatalog;
                  hxc_l_gc_roots[745] = (const void *)hxc_l_tmp_load_result_n2658;
                  int32_t hxc_l_tmp_load_result_n2659 = hxc_l_locale;
                  int32_t hxc_l_tmp_load_result_n2660 = hxc_l_promptDevice;
                  double hxc_l_tmp_load_result_n2661 = hxc_l_lookX;
                  hxc_string hxc_l_tmp_call_result_n2663 = hxc_caxecraft_app_CompanionRenderer_companionNotice(hxc_l_tmp_load_result_n2657, hxc_l_tmp_load_result_n2658, hxc_l_tmp_load_result_n2659, hxc_l_tmp_load_result_n2660, hxc_l_tmp_load_result_n2661, hxc_l_lookZ);
                  hxc_l_hudView11 = hxc_l_tmp_call_result_n2663;
                  hxc_string hxc_l_tmp_call_result_n2665 = hxc_caxecraft_localization_UiTypes_scenarioLocale(hxc_l_locale);
                  hxc_l_locale1_he33084db4aeb = hxc_l_tmp_call_result_n2665;
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2666 = hxc_l_levelView;
                  hxc_l_gc_roots[746] = (const void *)hxc_l_tmp_load_result_n2666;
                  if (hxc_l_tmp_load_result_n2666 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2667 = (*hxc_l_tmp_load_result_n2666).hxc_levelPresentation;
                  hxc_l_gc_roots[747] = (const void *)hxc_l_tmp_class_field_load_result_n2667;
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_this_h37a26a1d6ab7 = hxc_l_tmp_class_field_load_result_n2667;
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n2668 = hxc_l_this_h37a26a1d6ab7;
                  hxc_l_gc_roots[748] = (const void *)hxc_l_tmp_load_result_n2668;
                  if (hxc_l_tmp_load_result_n2668 == NULL)
                  {
                    abort();
                  }
                  hxc_l_gc_roots[749] = (const void *)hxc_l_this_h37a26a1d6ab7;
                  struct hxc_caxecraft_scenario_ScenarioText hxc_l_tmp_class_field_load_result_n2670 = (*hxc_l_this_h37a26a1d6ab7).hxc_title;
                  hxc_string hxc_l_tmp_instance_call_result_n2672 = hxc_caxecraft_content_RuntimeLevelPresentation_resolve(hxc_l_tmp_load_result_n2668, hxc_l_tmp_class_field_load_result_n2670, hxc_l_locale1_he33084db4aeb);
                  hxc_l_hudView12 = hxc_l_tmp_instance_call_result_n2672;
                  hxc_string hxc_l_tmp_call_result_n2674 = hxc_caxecraft_localization_UiTypes_scenarioLocale(hxc_l_locale);
                  hxc_l_locale1_h8bfb4a9596d6 = hxc_l_tmp_call_result_n2674;
                  hxc_l_gc_roots[750] = (const void *)hxc_l_levelView;
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2676 = (*hxc_l_levelView).hxc_levelPresentation;
                  hxc_l_gc_roots[751] = (const void *)hxc_l_tmp_class_field_load_result_n2676;
                  if (hxc_l_tmp_class_field_load_result_n2676 == NULL)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_load_result_n2677 = hxc_l_currentObjectiveId;
                  hxc_string hxc_l_tmp_instance_call_result_n2679 = hxc_caxecraft_content_RuntimeLevelPresentation_objectiveTitle(hxc_l_tmp_class_field_load_result_n2676, hxc_l_tmp_load_result_n2677, hxc_l_locale1_h8bfb4a9596d6);
                  hxc_l_hudView13 = hxc_l_tmp_instance_call_result_n2679;
                  bool hxc_l_tmp_string_null_equality_result_n750 = hxc_l_latestJournalId.data == NULL;
                  bool hxc_l_tmp_string_null_equality_result_result_n2681 = hxc_l_tmp_string_null_equality_result_n750;
                  hxc_string hxc_l_tmp_conditional_managed_result_n751 = { 0 };
                  if (hxc_l_tmp_string_null_equality_result_result_n2681)
                  {
                    hxc_l_tmp_conditional_managed_result_n751 = (hxc_string){ (const uint8_t *)"", 0, true, NULL };
                    if (hxc_string_retain(hxc_l_tmp_conditional_managed_result_n751) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                  }
                  else
                  {
                    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2682 = hxc_l_levelView;
                    hxc_l_gc_roots[752] = (const void *)hxc_l_tmp_load_result_n2682;
                    if (hxc_l_tmp_load_result_n2682 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2683 = (*hxc_l_tmp_load_result_n2682).hxc_levelPresentation;
                    hxc_l_gc_roots[753] = (const void *)hxc_l_tmp_class_field_load_result_n2683;
                    if (hxc_l_tmp_class_field_load_result_n2683 == NULL)
                    {
                      abort();
                    }
                    hxc_string hxc_l_tmp_load_result_n2684 = hxc_l_latestJournalId;
                    hxc_string hxc_l_tmp_call_result_n2686 = hxc_caxecraft_localization_UiTypes_scenarioLocale(hxc_l_locale);
                    hxc_l_tmp_instance_call_argument_1_owner_n752 = hxc_l_tmp_call_result_n2686;
                    hxc_string hxc_l_tmp_instance_call_result_n2688 = hxc_caxecraft_content_RuntimeLevelPresentation_journalTitle(hxc_l_tmp_class_field_load_result_n2683, hxc_l_tmp_load_result_n2684, hxc_l_tmp_instance_call_argument_1_owner_n752);
                    hxc_l_tmp_conditional_managed_result_n751 = hxc_l_tmp_instance_call_result_n2688;
                    if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n752) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                  }
                  hxc_string hxc_l_tmp_conditional_managed_move_result_n2689 = hxc_l_tmp_conditional_managed_result_n751;
                  hxc_l_hudView14 = hxc_l_tmp_conditional_managed_move_result_n2689;
                  bool hxc_l_tmp_string_null_equality_result_n754 = hxc_l_latestJournalId.data == NULL;
                  bool hxc_l_tmp_string_null_equality_result_result_n2691 = hxc_l_tmp_string_null_equality_result_n754;
                  hxc_string hxc_l_tmp_conditional_managed_result_n755 = { 0 };
                  if (hxc_l_tmp_string_null_equality_result_result_n2691)
                  {
                    hxc_l_tmp_conditional_managed_result_n755 = (hxc_string){ (const uint8_t *)"", 0, true, NULL };
                    if (hxc_string_retain(hxc_l_tmp_conditional_managed_result_n755) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                  }
                  else
                  {
                    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2692 = hxc_l_levelView;
                    hxc_l_gc_roots[754] = (const void *)hxc_l_tmp_load_result_n2692;
                    if (hxc_l_tmp_load_result_n2692 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2693 = (*hxc_l_tmp_load_result_n2692).hxc_levelPresentation;
                    hxc_l_gc_roots[755] = (const void *)hxc_l_tmp_class_field_load_result_n2693;
                    if (hxc_l_tmp_class_field_load_result_n2693 == NULL)
                    {
                      abort();
                    }
                    hxc_string hxc_l_tmp_load_result_n2694 = hxc_l_latestJournalId;
                    hxc_string hxc_l_tmp_call_result_n2696 = hxc_caxecraft_localization_UiTypes_scenarioLocale(hxc_l_locale);
                    hxc_l_tmp_instance_call_argument_1_owner_n756 = hxc_l_tmp_call_result_n2696;
                    hxc_string hxc_l_tmp_instance_call_result_n2698 = hxc_caxecraft_content_RuntimeLevelPresentation_journalBody(hxc_l_tmp_class_field_load_result_n2693, hxc_l_tmp_load_result_n2694, hxc_l_tmp_instance_call_argument_1_owner_n756);
                    hxc_l_tmp_conditional_managed_result_n755 = hxc_l_tmp_instance_call_result_n2698;
                    if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n756) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                  }
                  hxc_string hxc_l_tmp_conditional_managed_move_result_n2699 = hxc_l_tmp_conditional_managed_result_n755;
                  hxc_l_hudView15 = hxc_l_tmp_conditional_managed_move_result_n2699;
                  bool hxc_l_tmp_load_result_n2700 = hxc_l_debugHudVisible;
                  int32_t hxc_l_tmp_load_result_n2701 = hxc_l_totalVisible;
                  int32_t hxc_l_tmp_load_result_n2702 = hxc_l_totalDrawCalls;
                  int32_t hxc_l_tmp_load_result_n2703 = hxc_l_frameCount;
                  int32_t hxc_l_tmp_load_result_n2704 = hxc_l_completedTicks;
                  struct hxc_caxecraft_app_HudCharacterView hxc_l_tmp_load_result_n2706 = hxc_l_hudView_hbe1c8c786183;
                  int32_t hxc_l_tmp_load_result_n2707 = hxc_l_placementBlockedFrames;
                  bool hxc_l_tmp_load_result_n2708 = hxc_l_placementAboveLevel;
                  int32_t hxc_l_tmp_load_result_n2709 = hxc_l_strikeHitFrames;
                  int32_t hxc_l_tmp_load_result_n2710 = hxc_l_enemyDefeatedFrames;
                  hxc_string hxc_l_tmp_record_field_answerSign_owner_n758 = hxc_l_hudView1;
                  if (hxc_string_retain(hxc_l_tmp_record_field_answerSign_owner_n758) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_record_field_answerSign_owned_load_result_n2712 = hxc_l_tmp_record_field_answerSign_owner_n758;
                  hxc_string hxc_l_tmp_record_field_goalSign_owner_n759 = hxc_l_hudView2;
                  if (hxc_string_retain(hxc_l_tmp_record_field_goalSign_owner_n759) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_record_field_goalSign_owned_load_result_n2714 = hxc_l_tmp_record_field_goalSign_owner_n759;
                  int32_t hxc_l_tmp_load_result_n2715 = hxc_l_pickupFrames;
                  int32_t hxc_l_tmp_load_result_n2716 = hxc_l_pickupAmount;
                  int32_t hxc_l_tmp_load_result_n2717 = hxc_l_inventoryFullReason;
                  int32_t hxc_l_tmp_load_result_n2718 = hxc_l_recoveryFeedback;
                  int32_t hxc_l_tmp_load_result_n2719 = hxc_l_recoveryFeedbackFrames;
                  hxc_string hxc_l_tmp_record_field_levelProblem_owner_n760 = hxc_l_hudView3;
                  if (hxc_string_retain(hxc_l_tmp_record_field_levelProblem_owner_n760) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_record_field_levelProblem_owned_load_result_n2721 = hxc_l_tmp_record_field_levelProblem_owner_n760;
                  hxc_string hxc_l_tmp_record_field_stoppedLevelSign_owner_n761 = hxc_l_hudView4;
                  if (hxc_string_retain(hxc_l_tmp_record_field_stoppedLevelSign_owner_n761) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_record_field_stoppedLevelSign_owned_load_result_n2723 = hxc_l_tmp_record_field_stoppedLevelSign_owner_n761;
                  bool hxc_l_tmp_load_result_n2725 = hxc_l_paused;
                  struct hxc_caxecraft_app_PauseMenuView hxc_l_tmp_load_result_n2726 = hxc_l_hudView5;
                  enum hxc_caxecraft_audio_SoundStatus hxc_l_tmp_load_result_n2727 = hxc_l_hudView6;
                  bool hxc_l_tmp_load_result_n2728 = hxc_l_captured;
                  int32_t hxc_l_tmp_load_result_n2729 = hxc_l_promptDevice;
                  struct hxc_caxecraft_domain_RaycastHit hxc_l_tmp_load_result_n2730 = hxc_l_hit;
                  int32_t hxc_l_tmp_load_result_n2731 = hxc_l_selectedMode;
                  int32_t hxc_l_tmp_load_result_n2732 = hxc_l_locale;
                  struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_field_inventory_owner_n762 = hxc_l_inventory;
                  if (hxc_record_87f21908_retain(&hxc_l_tmp_record_field_inventory_owner_n762) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_field_inventory_owned_load_result_n2734 = hxc_l_tmp_record_field_inventory_owner_n762;
                  struct hxc_optional_caxecraft_app_ConversationState hxc_l_tmp_load_result_n2735 = hxc_l_conversation;
                  hxc_string hxc_l_tmp_record_field_activeDialogue_owner_n763 = hxc_l_activeDialogue;
                  if (hxc_string_retain(hxc_l_tmp_record_field_activeDialogue_owner_n763) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_record_field_activeDialogue_owned_load_result_n2737 = hxc_l_tmp_record_field_activeDialogue_owner_n763;
                  hxc_string hxc_l_tmp_record_field_conversationSpeaker_owner_n764 = hxc_l_conversationSpeaker;
                  if (hxc_string_retain(hxc_l_tmp_record_field_conversationSpeaker_owner_n764) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_record_field_conversationSpeaker_owned_load_result_n2739 = hxc_l_tmp_record_field_conversationSpeaker_owner_n764;
                  hxc_string hxc_l_tmp_record_field_conversationSpeakerName_owner_n765 = hxc_l_hudView7;
                  if (hxc_string_retain(hxc_l_tmp_record_field_conversationSpeakerName_owner_n765) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_record_field_conversationSpeakerName_owned_load_result_n2741 = hxc_l_tmp_record_field_conversationSpeakerName_owner_n765;
                  hxc_string hxc_l_tmp_record_field_conversationPortraitAsset_owner_n766 = hxc_l_hudView8;
                  if (hxc_string_retain(hxc_l_tmp_record_field_conversationPortraitAsset_owner_n766) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_record_field_conversationPortraitAsset_owned_load_result_n2743 = hxc_l_tmp_record_field_conversationPortraitAsset_owner_n766;
                  int32_t hxc_l_tmp_load_result_n2744 = hxc_l_hudView9;
                  enum hxc_caxecraft_app_InteractionPrompt hxc_l_tmp_load_result_n2745 = hxc_l_availableInteractionPrompt;
                  hxc_string hxc_l_tmp_record_field_interactionName_owner_n767 = hxc_l_hudView10;
                  if (hxc_string_retain(hxc_l_tmp_record_field_interactionName_owner_n767) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_record_field_interactionName_owned_load_result_n2747 = hxc_l_tmp_record_field_interactionName_owner_n767;
                  hxc_string hxc_l_tmp_record_field_companionNotice_owner_n768 = hxc_l_hudView11;
                  if (hxc_string_retain(hxc_l_tmp_record_field_companionNotice_owner_n768) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_record_field_companionNotice_owned_load_result_n2749 = hxc_l_tmp_record_field_companionNotice_owner_n768;
                  enum hxc_caxecraft_app_EnemyAlert hxc_l_tmp_load_result_n2750 = hxc_l_enemyAlert;
                  hxc_string hxc_l_tmp_record_field_enemyAlertText_owner_n769 = hxc_l_enemyAlertWords;
                  if (hxc_string_retain(hxc_l_tmp_record_field_enemyAlertText_owner_n769) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_record_field_enemyAlertText_owned_load_result_n2752 = hxc_l_tmp_record_field_enemyAlertText_owner_n769;
                  hxc_string hxc_l_tmp_record_field_levelTitle_owner_n770 = hxc_l_hudView12;
                  if (hxc_string_retain(hxc_l_tmp_record_field_levelTitle_owner_n770) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_record_field_levelTitle_owned_load_result_n2754 = hxc_l_tmp_record_field_levelTitle_owner_n770;
                  hxc_string hxc_l_tmp_record_field_objectiveTitle_owner_n771 = hxc_l_hudView13;
                  if (hxc_string_retain(hxc_l_tmp_record_field_objectiveTitle_owner_n771) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_record_field_objectiveTitle_owned_load_result_n2756 = hxc_l_tmp_record_field_objectiveTitle_owner_n771;
                  bool hxc_l_tmp_string_null_equality_result_n772 = hxc_l_latestJournalId.data != NULL;
                  bool hxc_l_tmp_string_null_equality_result_result_n2758 = hxc_l_tmp_string_null_equality_result_n772;
                  hxc_string hxc_l_tmp_record_field_journalTitle_owner_n773 = hxc_l_hudView14;
                  if (hxc_string_retain(hxc_l_tmp_record_field_journalTitle_owner_n773) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_record_field_journalTitle_owned_load_result_n2760 = hxc_l_tmp_record_field_journalTitle_owner_n773;
                  hxc_string hxc_l_tmp_record_field_journalBody_owner_n774 = hxc_l_hudView15;
                  if (hxc_string_retain(hxc_l_tmp_record_field_journalBody_owner_n774) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_record_field_journalBody_owned_load_result_n2762 = hxc_l_tmp_record_field_journalBody_owner_n774;
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2763 = hxc_l_levelView;
                  hxc_l_gc_roots[756] = (const void *)hxc_l_tmp_load_result_n2763;
                  if (hxc_l_tmp_load_result_n2763 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2764 = (*hxc_l_tmp_load_result_n2763).hxc_levelPresentation;
                  hxc_l_gc_roots[757] = (const void *)hxc_l_tmp_class_field_load_result_n2764;
                  hxc_l_gc_roots[758] = (const void *)(struct hxc_caxecraft_app_HudView){ .hxc_activeDialogue = hxc_l_tmp_record_field_activeDialogue_owned_load_result_n2737, .hxc_character = hxc_l_tmp_load_result_n2706, .hxc_companionNotice = hxc_l_tmp_record_field_companionNotice_owned_load_result_n2749, .hxc_conversation = hxc_l_tmp_load_result_n2735, .hxc_conversationPortraitAsset = hxc_l_tmp_record_field_conversationPortraitAsset_owned_load_result_n2743, .hxc_conversationPortraitCell = hxc_l_tmp_load_result_n2744, .hxc_conversationSpeaker = hxc_l_tmp_record_field_conversationSpeaker_owned_load_result_n2739, .hxc_conversationSpeakerName = hxc_l_tmp_record_field_conversationSpeakerName_owned_load_result_n2741, .hxc_debugMetricsVisible = hxc_l_tmp_load_result_n2700, .hxc_enemyAlert = hxc_l_tmp_load_result_n2750, .hxc_enemyAlertText = hxc_l_tmp_record_field_enemyAlertText_owned_load_result_n2752, .hxc_feedback = (struct hxc_caxecraft_app_HudFeedbackView){ .hxc_answerSign = hxc_l_tmp_record_field_answerSign_owned_load_result_n2712, .hxc_enemyDefeated = hxc_l_tmp_load_result_n2710 > 0, .hxc_goalSign = hxc_l_tmp_record_field_goalSign_owned_load_result_n2714, .hxc_inventoryFullReason = hxc_l_tmp_load_result_n2717, .hxc_levelProblem = hxc_l_tmp_record_field_levelProblem_owned_load_result_n2721, .hxc_pickedUp = hxc_l_tmp_load_result_n2715 > 0, .hxc_pickupAmount = hxc_l_tmp_load_result_n2716, .hxc_placementAboveLevel = hxc_l_tmp_load_result_n2708, .hxc_placementBlocked = hxc_l_tmp_load_result_n2707 > 0, .hxc_recoveryDecision = hxc_l_tmp_load_result_n2718, .hxc_recoveryVisible = hxc_l_tmp_load_result_n2719 > 0, .hxc_stoppedLevelSign = hxc_l_tmp_record_field_stoppedLevelSign_owned_load_result_n2723, .hxc_strikeHit = hxc_l_tmp_load_result_n2709 > 0 }, .hxc_hasJournal = hxc_l_tmp_string_null_equality_result_result_n2758, .hxc_hit = hxc_l_tmp_load_result_n2730, .hxc_interactionName = hxc_l_tmp_record_field_interactionName_owned_load_result_n2747, .hxc_interactionPrompt = hxc_l_tmp_load_result_n2745, .hxc_inventory = hxc_l_tmp_record_field_inventory_owned_load_result_n2734, .hxc_journalBody = hxc_l_tmp_record_field_journalBody_owned_load_result_n2762, .hxc_journalTitle = hxc_l_tmp_record_field_journalTitle_owned_load_result_n2760, .hxc_levelTitle = hxc_l_tmp_record_field_levelTitle_owned_load_result_n2754, .hxc_locale = hxc_l_tmp_load_result_n2732, .hxc_metrics = (struct hxc_caxecraft_app_HudMetricsView){ .hxc_completedTicks = hxc_l_tmp_load_result_n2704, .hxc_drawCalls = hxc_l_tmp_load_result_n2702, .hxc_renderedFrames = hxc_l_tmp_load_result_n2703, .hxc_visibleBlocks = hxc_l_tmp_load_result_n2701 }, .hxc_mode = hxc_l_tmp_load_result_n2731, .hxc_objectiveTitle = hxc_l_tmp_record_field_objectiveTitle_owned_load_result_n2756, .hxc_pauseMenu = hxc_l_tmp_load_result_n2726, .hxc_paused = hxc_l_tmp_load_result_n2725, .hxc_pointerCaptured = hxc_l_tmp_load_result_n2728, .hxc_presentation = hxc_l_tmp_class_field_load_result_n2764, .hxc_promptDevice = hxc_l_tmp_load_result_n2729, .hxc_soundStatus = hxc_l_tmp_load_result_n2727 }.hxc_presentation;
                  hxc_l_hudView_h418d9d3280ca = (struct hxc_caxecraft_app_HudView){ .hxc_activeDialogue = hxc_l_tmp_record_field_activeDialogue_owned_load_result_n2737, .hxc_character = hxc_l_tmp_load_result_n2706, .hxc_companionNotice = hxc_l_tmp_record_field_companionNotice_owned_load_result_n2749, .hxc_conversation = hxc_l_tmp_load_result_n2735, .hxc_conversationPortraitAsset = hxc_l_tmp_record_field_conversationPortraitAsset_owned_load_result_n2743, .hxc_conversationPortraitCell = hxc_l_tmp_load_result_n2744, .hxc_conversationSpeaker = hxc_l_tmp_record_field_conversationSpeaker_owned_load_result_n2739, .hxc_conversationSpeakerName = hxc_l_tmp_record_field_conversationSpeakerName_owned_load_result_n2741, .hxc_debugMetricsVisible = hxc_l_tmp_load_result_n2700, .hxc_enemyAlert = hxc_l_tmp_load_result_n2750, .hxc_enemyAlertText = hxc_l_tmp_record_field_enemyAlertText_owned_load_result_n2752, .hxc_feedback = (struct hxc_caxecraft_app_HudFeedbackView){ .hxc_answerSign = hxc_l_tmp_record_field_answerSign_owned_load_result_n2712, .hxc_enemyDefeated = hxc_l_tmp_load_result_n2710 > 0, .hxc_goalSign = hxc_l_tmp_record_field_goalSign_owned_load_result_n2714, .hxc_inventoryFullReason = hxc_l_tmp_load_result_n2717, .hxc_levelProblem = hxc_l_tmp_record_field_levelProblem_owned_load_result_n2721, .hxc_pickedUp = hxc_l_tmp_load_result_n2715 > 0, .hxc_pickupAmount = hxc_l_tmp_load_result_n2716, .hxc_placementAboveLevel = hxc_l_tmp_load_result_n2708, .hxc_placementBlocked = hxc_l_tmp_load_result_n2707 > 0, .hxc_recoveryDecision = hxc_l_tmp_load_result_n2718, .hxc_recoveryVisible = hxc_l_tmp_load_result_n2719 > 0, .hxc_stoppedLevelSign = hxc_l_tmp_record_field_stoppedLevelSign_owned_load_result_n2723, .hxc_strikeHit = hxc_l_tmp_load_result_n2709 > 0 }, .hxc_hasJournal = hxc_l_tmp_string_null_equality_result_result_n2758, .hxc_hit = hxc_l_tmp_load_result_n2730, .hxc_interactionName = hxc_l_tmp_record_field_interactionName_owned_load_result_n2747, .hxc_interactionPrompt = hxc_l_tmp_load_result_n2745, .hxc_inventory = hxc_l_tmp_record_field_inventory_owned_load_result_n2734, .hxc_journalBody = hxc_l_tmp_record_field_journalBody_owned_load_result_n2762, .hxc_journalTitle = hxc_l_tmp_record_field_journalTitle_owned_load_result_n2760, .hxc_levelTitle = hxc_l_tmp_record_field_levelTitle_owned_load_result_n2754, .hxc_locale = hxc_l_tmp_load_result_n2732, .hxc_metrics = (struct hxc_caxecraft_app_HudMetricsView){ .hxc_completedTicks = hxc_l_tmp_load_result_n2704, .hxc_drawCalls = hxc_l_tmp_load_result_n2702, .hxc_renderedFrames = hxc_l_tmp_load_result_n2703, .hxc_visibleBlocks = hxc_l_tmp_load_result_n2701 }, .hxc_mode = hxc_l_tmp_load_result_n2731, .hxc_objectiveTitle = hxc_l_tmp_record_field_objectiveTitle_owned_load_result_n2756, .hxc_pauseMenu = hxc_l_tmp_load_result_n2726, .hxc_paused = hxc_l_tmp_load_result_n2725, .hxc_pointerCaptured = hxc_l_tmp_load_result_n2728, .hxc_presentation = hxc_l_tmp_class_field_load_result_n2764, .hxc_promptDevice = hxc_l_tmp_load_result_n2729, .hxc_soundStatus = hxc_l_tmp_load_result_n2727 };
                  struct hxc_caxecraft_app_UiText *hxc_l_tmp_load_result_n2766 = hxc_l_ui;
                  hxc_l_gc_roots[759] = (const void *)hxc_l_tmp_load_result_n2766;
                  struct hxc_caxecraft_app_HudView hxc_l_tmp_load_result_n2767 = hxc_l_hudView_h418d9d3280ca;
                  hxc_l_gc_roots[760] = (const void *)hxc_l_tmp_load_result_n2767.hxc_presentation;
                  struct hxc_caxecraft_app_HudResources hxc_l_tmp_load_result_n2768 = hxc_l_hudResources;
                  struct hxc_caxecraft_app_RuntimeTextureAtlasCatalog *hxc_l_tmp_load_result_n2769 = hxc_l_runtimeTextures;
                  hxc_l_gc_roots[761] = (const void *)hxc_l_tmp_load_result_n2769;
                  struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n2770 = hxc_l_contentRegistry;
                  hxc_l_gc_roots[762] = (const void *)hxc_l_tmp_load_result_n2770;
                  hxc_l_gc_roots[763] = (const void *)hxc_l_uiCatalog;
                  hxc_caxecraft_app_CaxecraftApp_drawHud(hxc_l_tmp_load_result_n2766, hxc_l_tmp_load_result_n2767, hxc_l_tmp_load_result_n2768, hxc_l_tmp_load_result_n2769, hxc_l_tmp_load_result_n2770, hxc_l_uiCatalog);
                  hxc_record_568db9f5_destroy(&hxc_l_hudView_h418d9d3280ca);
                  if (hxc_string_release(&hxc_l_hudView15) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  if (hxc_string_release(&hxc_l_hudView14) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  if (hxc_string_release(&hxc_l_hudView13) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  if (hxc_string_release(&hxc_l_locale1_h8bfb4a9596d6) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  if (hxc_string_release(&hxc_l_hudView12) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  if (hxc_string_release(&hxc_l_locale1_he33084db4aeb) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  if (hxc_string_release(&hxc_l_hudView11) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  if (hxc_string_release(&hxc_l_hudView10) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  if (hxc_string_release(&hxc_l_hudView8) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  if (hxc_string_release(&hxc_l_hudView7) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n737) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  if (hxc_string_release(&hxc_l_hudView4) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_optional_6514a383_destroy(&hxc_l_tmp_optional_null_equality_owner_n730);
                  if (hxc_string_release(&hxc_l_hudView3) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  if (hxc_string_release(&hxc_l_hudView2) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  if (hxc_string_release(&hxc_l_hudView1) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  if (hxc_string_release(&hxc_l_enemyAlertWords) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n720) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  if (hxc_string_release(&hxc_l_conversationSpeaker) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                }
              }
            }
          }
        }
        struct hxc_caxecraft_app_UiText *hxc_l_tmp_load_result_n2772 = hxc_l_ui;
        hxc_l_gc_roots[764] = (const void *)hxc_l_tmp_load_result_n2772;
        struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n2773 = hxc_l_uiCatalog;
        hxc_l_gc_roots[765] = (const void *)hxc_l_tmp_load_result_n2773;
        int32_t hxc_l_tmp_load_result_n2774 = hxc_l_locale;
        struct hxc_caxecraft_app_PauseMenu *hxc_l_tmp_load_result_n2775 = hxc_l_pauseMenu;
        if (hxc_l_tmp_load_result_n2775 == NULL)
        {
          abort();
        }
        struct hxc_caxecraft_app_PauseMenuView hxc_l_tmp_instance_call_result_n2776 = hxc_caxecraft_app_PauseMenu_view(hxc_l_tmp_load_result_n2775);
        int32_t hxc_l_tmp_native_call_result_n2777 = GetScreenWidth();
        int32_t hxc_l_tmp_native_call_result_n2778 = GetScreenHeight();
        hxc_caxecraft_app_ChoiceButtons_drawQuestion(hxc_l_tmp_load_result_n2772, hxc_l_tmp_load_result_n2773, hxc_l_tmp_load_result_n2774, hxc_l_tmp_instance_call_result_n2776, (int32_t)hxc_l_tmp_native_call_result_n2777, (int32_t)hxc_l_tmp_native_call_result_n2778);
        EndDrawing();
        if (hxc_l_screen != hxc_caxecraft_app_AppScreen_EditorTestPlay)
        {
          bool hxc_l_tmp_load_result_n2781 = hxc_l_levelFault;
          bool hxc_l_tmp_short_circuit_result_n775 = hxc_l_tmp_load_result_n2781;
          if (hxc_l_tmp_load_result_n2781)
          {
            bool hxc_l_tmp_call_result_n2783 = hxc_caxecraft_app_AppScreen_levelFaultClosesGame(hxc_l_screen);
            hxc_l_tmp_short_circuit_result_n775 = hxc_l_tmp_call_result_n2783;
          }
          if (hxc_l_tmp_short_circuit_result_n775)
          {
            hxc_l_quit = true;
          }
          hxc_l_levelFault = false;
        }
        hxc_l_gc_roots[766] = hxc_l_myWorldsActionForFrame.hxc_tag == hxc_caxecraft_app_MyWorldsAction_EditWorld ? (const void *)hxc_l_myWorldsActionForFrame.hxc_payload.hxc_EditWorld.hxc_editor : NULL;
        switch (hxc_l_myWorldsActionForFrame.hxc_tag) {
          case hxc_caxecraft_app_MyWorldsAction_StayInMyWorlds:
            {
              break;
            }
          case hxc_caxecraft_app_MyWorldsAction_LeaveMyWorlds:
            {
              struct hxc_caxecraft_audio_GameAudio *hxc_l_tmp_load_result_n2786 = hxc_l_audio;
              hxc_l_gc_roots[767] = (const void *)hxc_l_tmp_load_result_n2786;
              if (hxc_l_tmp_load_result_n2786 == NULL)
              {
                abort();
              }
              hxc_caxecraft_audio_GameAudio_play(hxc_l_tmp_load_result_n2786, (hxc_string){ (const uint8_t *)"menu", 4, true, NULL });
              enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n2788 = hxc_caxecraft_app_AppScreen_closeMyWorlds(hxc_l_screen);
              hxc_l_screen = hxc_l_tmp_call_result_n2788;
              break;
            }
          case hxc_caxecraft_app_MyWorldsAction_EditWorld:
            {
              hxc_l_gc_roots[768] = hxc_l_myWorldsActionForFrame.hxc_tag == hxc_caxecraft_app_MyWorldsAction_EditWorld ? (const void *)hxc_l_myWorldsActionForFrame.hxc_payload.hxc_EditWorld.hxc_editor : NULL;
              if (hxc_l_myWorldsActionForFrame.hxc_tag != hxc_caxecraft_app_MyWorldsAction_EditWorld)
              {
                abort();
              }
              struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_enum_payload_project_n2790 = hxc_l_myWorldsActionForFrame.hxc_payload.hxc_EditWorld.hxc_editor;
              hxc_l_gc_roots[769] = (const void *)hxc_l_tmp_enum_payload_project_n2790;
              struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_editor = hxc_l_tmp_enum_payload_project_n2790;
              struct hxc_caxecraft_audio_GameAudio *hxc_l_tmp_load_result_n2791 = hxc_l_audio;
              hxc_l_gc_roots[770] = (const void *)hxc_l_tmp_load_result_n2791;
              if (hxc_l_tmp_load_result_n2791 == NULL)
              {
                abort();
              }
              hxc_caxecraft_audio_GameAudio_play(hxc_l_tmp_load_result_n2791, (hxc_string){ (const uint8_t *)"menu", 4, true, NULL });
              hxc_l_gc_roots[771] = (const void *)hxc_l_editor;
              hxc_l_editorScreen = hxc_l_editor;
              enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n2794 = hxc_caxecraft_app_AppScreen_openEditor(hxc_l_screen);
              hxc_l_screen = hxc_l_tmp_call_result_n2794;
              break;
            }
          default:
            {
              abort();
            }
        }
        switch (hxc_l_editorActionForFrame.hxc_tag) {
          case hxc_caxecraft_app_EditorScreenAction_StayInEditor:
            {
              break;
            }
          case hxc_caxecraft_app_EditorScreenAction_LeaveEditor:
            {
              struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n2796 = hxc_l_editorScreen;
              hxc_l_gc_roots[772] = (const void *)hxc_l_tmp_load_result_n2796;
              hxc_l_gc_roots[773] = (const void *)NULL;
              bool hxc_l_tmp_short_circuit_result_n777 = hxc_l_tmp_load_result_n2796 != NULL;
              if (hxc_l_tmp_load_result_n2796 != NULL)
              {
                hxc_l_gc_roots[787] = (const void *)hxc_l_editorScreen;
                bool hxc_l_tmp_class_field_load_result_n2798 = (*hxc_l_editorScreen).hxc_leavingClosesGame;
                hxc_l_tmp_short_circuit_result_n777 = hxc_l_tmp_class_field_load_result_n2798;
              }
              if (hxc_l_tmp_short_circuit_result_n777)
              {
                hxc_l_quit = true;
              }
              struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n2800 = hxc_l_editorScreen;
              hxc_l_gc_roots[788] = (const void *)hxc_l_tmp_load_result_n2800;
              hxc_l_gc_roots[789] = (const void *)NULL;
              int32_t hxc_l_tmp_conditional_result_n779 = 0;
              if (hxc_l_tmp_load_result_n2800 == NULL)
              {
                hxc_l_tmp_conditional_result_n779 = 0;
              }
              else
              {
                struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n2801 = hxc_l_editorScreen;
                hxc_l_gc_roots[790] = (const void *)hxc_l_tmp_load_result_n2801;
                if (hxc_l_tmp_load_result_n2801 == NULL)
                {
                  abort();
                }
                int32_t hxc_l_tmp_class_field_load_result_n2802 = (*hxc_l_tmp_load_result_n2801).hxc_movedNumber;
                hxc_l_tmp_conditional_result_n779 = hxc_l_tmp_class_field_load_result_n2802;
              }
              int32_t hxc_l_movedTo = hxc_l_tmp_conditional_result_n779;
              hxc_l_gc_roots[791] = (const void *)NULL;
              hxc_l_editorScreen = NULL;
              enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n2805 = hxc_caxecraft_app_AppScreen_closeEditor(hxc_l_screen);
              hxc_l_screen = hxc_l_tmp_call_result_n2805;
              struct hxc_caxecraft_app_MyWorldsScreen *hxc_l_tmp_load_result_n2806 = hxc_l_myWorlds;
              hxc_l_gc_roots[792] = (const void *)hxc_l_tmp_load_result_n2806;
              if (hxc_l_tmp_load_result_n2806 == NULL)
              {
                abort();
              }
              hxc_caxecraft_app_MyWorldsScreen_enter(hxc_l_tmp_load_result_n2806, hxc_l_locale);
              if (hxc_l_movedTo > 0)
              {
                struct hxc_caxecraft_app_MyWorldsScreen *hxc_l_tmp_load_result_n2809 = hxc_l_myWorlds;
                hxc_l_gc_roots[793] = (const void *)hxc_l_tmp_load_result_n2809;
                if (hxc_l_tmp_load_result_n2809 == NULL)
                {
                  abort();
                }
                int32_t hxc_l_tmp_load_result_n2810 = hxc_l_locale;
                hxc_caxecraft_app_MyWorldsScreen_tellNewNumber(hxc_l_tmp_load_result_n2809, hxc_l_tmp_load_result_n2810, hxc_l_movedTo);
              }
              break;
            }
          case hxc_caxecraft_app_EditorScreenAction_StartTestPlay:
            {
              if (hxc_l_editorActionForFrame.hxc_tag != hxc_caxecraft_app_EditorScreenAction_StartTestPlay)
              {
                abort();
              }
              struct hxc_bytes_ref *hxc_l_tmp_enum_payload_project_n2813 = hxc_l_editorActionForFrame.hxc_payload.hxc_StartTestPlay.hxc_canonical;
              hxc_l_canonical = hxc_l_tmp_enum_payload_project_n2813;
              if (hxc_bytes_ref_retain(hxc_l_canonical) != HXC_STATUS_OK)
              {
                abort();
              }
              if (hxc_l_editorActionForFrame.hxc_tag != hxc_caxecraft_app_EditorScreenAction_StartTestPlay)
              {
                abort();
              }
              struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_enum_payload_project_n2815 = hxc_l_editorActionForFrame.hxc_payload.hxc_StartTestPlay.hxc_inventory;
              hxc_l_testKit = hxc_l_tmp_enum_payload_project_n2815;
              if (hxc_record_87f21908_retain(&hxc_l_testKit) != HXC_STATUS_OK)
              {
                abort();
              }
              struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_load_result_n2816 = hxc_l_activeLevel;
              hxc_l_gc_roots[774] = (const void *)hxc_l_tmp_load_result_n2816;
              if (hxc_l_tmp_load_result_n2816 == NULL)
              {
                abort();
              }
              struct hxc_caxecraft_content_ActiveContent *hxc_l_tmp_class_field_load_result_n2817 = (*hxc_l_tmp_load_result_n2816).hxc_content;
              hxc_l_gc_roots[775] = (const void *)hxc_l_tmp_class_field_load_result_n2817;
              if (hxc_l_tmp_class_field_load_result_n2817 == NULL)
              {
                abort();
              }
              struct hxc_caxecraft_content_LoadedContentGeneration *hxc_l_tmp_class_field_load_result_n2818 = (*hxc_l_tmp_class_field_load_result_n2817).hxc_active;
              hxc_l_gc_roots[776] = (const void *)hxc_l_tmp_class_field_load_result_n2818;
              if (hxc_l_tmp_class_field_load_result_n2818 == NULL)
              {
                abort();
              }
              struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_class_field_load_result_n2819 = (*hxc_l_tmp_class_field_load_result_n2818).hxc_ownedSession;
              hxc_l_gc_roots[777] = (const void *)hxc_l_tmp_class_field_load_result_n2819;
              if (hxc_l_tmp_class_field_load_result_n2819 == NULL)
              {
                abort();
              }
              struct hxc_caxecraft_domain_GameView hxc_l_tmp_instance_call_result_n2820 = hxc_caxecraft_domain_GameSession_view(hxc_l_tmp_class_field_load_result_n2819);
              hxc_l_tmp_record_field_localPlayer_receiver_owner_n783 = hxc_l_tmp_instance_call_result_n2820;
              struct hxc_caxecraft_domain_Character hxc_l_ordinaryPlayer = hxc_l_tmp_record_field_localPlayer_receiver_owner_n783.hxc_localPlayer;
              struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n2823 = hxc_l_contentRegistry;
              hxc_l_gc_roots[778] = (const void *)hxc_l_tmp_load_result_n2823;
              if (hxc_l_tmp_load_result_n2823 == NULL)
              {
                abort();
              }
              struct hxc_compiler_interface_dispatch_caxecraft_scenario_ScenarioContentRegistry_value hxc_l_tmp_interface_value_n2824 = (struct hxc_compiler_interface_dispatch_caxecraft_scenario_ScenarioContentRegistry_value){ .object = hxc_l_tmp_load_result_n2823, .table = &hxc_itable_compiler_interface_dispatch_caxecraft_content_RuntimeContentRegistry_itable_layout_caxecraf_hb3f384641e1a61bf };
              hxc_l_gc_roots[779] = (const void *)hxc_l_tmp_interface_value_n2824.object;
              hxc_l_gc_roots[780] = (const void *)hxc_l_contentRegistry;
              struct hxc_compiler_interface_dispatch_caxecraft_content_LevelContentResolver_value hxc_l_tmp_interface_value_n2826 = (struct hxc_compiler_interface_dispatch_caxecraft_content_LevelContentResolver_value){ .object = hxc_l_contentRegistry, .table = &hxc_itable_compiler_interface_dispatch_caxecraft_content_RuntimeContentRegistry_itable_layout_caxecraf_h82ca4f24ca7a7b5a };
              hxc_l_gc_roots[781] = (const void *)hxc_l_tmp_interface_value_n2826.object;
              struct hxc_caxecraft_content_ContentGenerationSequence *hxc_l_tmp_load_result_n2827 = hxc_l_generationSequence;
              hxc_l_gc_roots[782] = (const void *)hxc_l_tmp_load_result_n2827;
              struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_managed_class_result_n2828 = NULL;
              if (hxc_gc_allocate(&hxc_program_gc, &hxc_caxecraft_app_EditorTestPlayRuntime_descriptor, (void **)&hxc_l_tmp_managed_class_result_n2828) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_l_gc_roots[783] = (const void *)hxc_l_tmp_managed_class_result_n2828;
              hxc_compiler_constructor_caxecraft_app_EditorTestPlayRuntime(hxc_l_tmp_managed_class_result_n2828, hxc_l_tmp_interface_value_n2824, hxc_l_tmp_interface_value_n2826, hxc_l_tmp_load_result_n2827);
              hxc_l_gc_roots[784] = (const void *)hxc_l_tmp_managed_class_result_n2828;
              struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_proposedRuntime = hxc_l_tmp_managed_class_result_n2828;
              struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_load_result_n2829 = hxc_l_proposedRuntime;
              hxc_l_gc_roots[785] = (const void *)hxc_l_tmp_load_result_n2829;
              if (hxc_l_tmp_load_result_n2829 == NULL)
              {
                abort();
              }
              struct hxc_bytes_ref *hxc_l_tmp_record_field_canonical_owner_n785 = hxc_l_canonical;
              if (hxc_bytes_ref_retain(hxc_l_tmp_record_field_canonical_owner_n785) != HXC_STATUS_OK)
              {
                abort();
              }
              struct hxc_bytes_ref *hxc_l_tmp_record_field_canonical_owned_load_result_n2831 = hxc_l_tmp_record_field_canonical_owner_n785;
              int32_t hxc_l_tmp_record_field_load_result_n2832 = hxc_l_ordinaryPlayer.hxc_id;
              int32_t hxc_l_tmp_record_field_load_result_n2833 = hxc_l_ordinaryPlayer.hxc_vitals.hxc_health;
              struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n2834 = hxc_l_contentRegistry;
              hxc_l_gc_roots[786] = (const void *)hxc_l_tmp_load_result_n2834;
              if (hxc_l_tmp_load_result_n2834 == NULL)
              {
                abort();
              }
              struct hxc_caxecraft_domain_AquaticProfile hxc_l_tmp_instance_call_result_n2835 = hxc_caxecraft_content_RuntimeContentRegistry_defaultAquaticProfile(hxc_l_tmp_load_result_n2834);
              hxc_l_tmp_instance_call_argument_0_owner_n786 = (struct hxc_caxecraft_app_EditorTestPlayRequest){ .hxc_canonical = hxc_l_tmp_record_field_canonical_owned_load_result_n2831, .hxc_playerOptions = (struct hxc_caxecraft_content_LevelPlayerOptions){ .hxc_aquaticProfile = hxc_l_tmp_instance_call_result_n2835, .hxc_entityId = hxc_l_tmp_record_field_load_result_n2832, .hxc_initialHealth = hxc_l_tmp_record_field_load_result_n2833 } };
              struct hxc_caxecraft_app_EditorTestPlayStartResult hxc_l_tmp_instance_call_result_n2839 = hxc_caxecraft_app_EditorTestPlayRuntime_start(hxc_l_tmp_load_result_n2829, hxc_l_tmp_instance_call_argument_0_owner_n786);
              hxc_l_tmp_enum_switch_subject_owner_n787 = hxc_l_tmp_instance_call_result_n2839;
              switch (hxc_l_tmp_enum_switch_subject_owner_n787.hxc_tag) {
                case hxc_caxecraft_app_EditorTestPlayStartResult_EditorTestPlayStarted:
                  {
                    struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_load_result_n2841 = hxc_l_proposedRuntime;
                    hxc_l_gc_roots[794] = (const void *)hxc_l_tmp_load_result_n2841;
                    if (hxc_l_tmp_load_result_n2841 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_class_field_load_result_n2842 = (*hxc_l_tmp_load_result_n2841).hxc_active;
                    hxc_l_gc_roots[795] = (const void *)hxc_l_tmp_class_field_load_result_n2842;
                    struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_testOwner = hxc_l_tmp_class_field_load_result_n2842;
                    hxc_l_gc_roots[796] = (const void *)hxc_l_testOwner;
                    hxc_l_gc_roots[797] = (const void *)NULL;
                    if (hxc_l_testOwner == NULL)
                    {
                      struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n2844 = hxc_l_editorScreen;
                      hxc_l_gc_roots[800] = (const void *)hxc_l_tmp_load_result_n2844;
                      hxc_l_tmp_static_call_argument_2_owner_n789 = (struct hxc_optional_caxecraft_scenario_FlowFailure){ .hxc_has_value = false };
                      hxc_caxecraft_app_CaxecraftApp_finishEditorScreenTest(hxc_l_tmp_load_result_n2844, false, hxc_l_tmp_static_call_argument_2_owner_n789, false);
                      hxc_optional_6514a383_destroy(&hxc_l_tmp_static_call_argument_2_owner_n789);
                    }
                    else
                    {
                      struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_load_result_n2846 = hxc_l_testOwner;
                      hxc_l_gc_roots[801] = (const void *)hxc_l_tmp_load_result_n2846;
                      if (hxc_l_tmp_load_result_n2846 == NULL)
                      {
                        abort();
                      }
                      struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_class_field_load_result_n2847 = (*hxc_l_tmp_load_result_n2846).hxc_activeView;
                      hxc_l_gc_roots[802] = (const void *)hxc_l_tmp_class_field_load_result_n2847;
                      struct hxc_caxecraft_app_PlayableLevelView *hxc_l_testLevel_hd20967085967 = hxc_l_tmp_class_field_load_result_n2847;
                      hxc_l_gc_roots[803] = (const void *)hxc_l_testOwner;
                      struct hxc_caxecraft_content_ActiveContent *hxc_l_tmp_class_field_load_result_n2849 = (*hxc_l_testOwner).hxc_content;
                      hxc_l_gc_roots[804] = (const void *)hxc_l_tmp_class_field_load_result_n2849;
                      if (hxc_l_tmp_class_field_load_result_n2849 == NULL)
                      {
                        abort();
                      }
                      struct hxc_caxecraft_content_LoadedContentGeneration *hxc_l_tmp_class_field_load_result_n2850 = (*hxc_l_tmp_class_field_load_result_n2849).hxc_active;
                      hxc_l_gc_roots[805] = (const void *)hxc_l_tmp_class_field_load_result_n2850;
                      if (hxc_l_tmp_class_field_load_result_n2850 == NULL)
                      {
                        abort();
                      }
                      struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_class_field_load_result_n2851 = (*hxc_l_tmp_class_field_load_result_n2850).hxc_ownedSession;
                      hxc_l_gc_roots[806] = (const void *)hxc_l_tmp_class_field_load_result_n2851;
                      struct hxc_caxecraft_domain_GameSession *hxc_l_testSession = hxc_l_tmp_class_field_load_result_n2851;
                      struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n2852 = hxc_l_testSession;
                      hxc_l_gc_roots[807] = (const void *)hxc_l_tmp_load_result_n2852;
                      if (hxc_l_tmp_load_result_n2852 == NULL)
                      {
                        abort();
                      }
                      struct hxc_caxecraft_domain_GameView hxc_l_tmp_instance_call_result_n2853 = hxc_caxecraft_domain_GameSession_view(hxc_l_tmp_load_result_n2852);
                      hxc_l_testView = hxc_l_tmp_instance_call_result_n2853;
                      hxc_l_gc_roots[808] = (const void *)hxc_l_testSession;
                      struct hxc_array_ref *hxc_l_tmp_instance_call_result_n2855 = hxc_caxecraft_domain_GameSession_actorControllerStateSnapshots(hxc_l_testSession);
                      hxc_l_testPhases = hxc_l_tmp_instance_call_result_n2855;
                      struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n2856 = hxc_l_testSession;
                      hxc_l_gc_roots[809] = (const void *)hxc_l_tmp_load_result_n2856;
                      struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2857 = hxc_l_testLevel_hd20967085967;
                      hxc_l_gc_roots[810] = (const void *)hxc_l_tmp_load_result_n2857;
                      struct hxc_array_ref *hxc_l_tmp_call_result_n2859 = hxc_caxecraft_app_EnemyRoster_observeEnemies(hxc_l_tmp_load_result_n2856, hxc_l_tmp_load_result_n2857, hxc_l_testPhases);
                      hxc_l_testEnemies = hxc_l_tmp_call_result_n2859;
                      bool hxc_l_tmp_record_field_load_result_n2860 = hxc_l_testView.hxc_valid;
                      bool hxc_l_tmp_short_circuit_result_n795 = !hxc_l_tmp_record_field_load_result_n2860;
                      if (!!hxc_l_tmp_record_field_load_result_n2860)
                      {
                        bool hxc_l_tmp_array_reference_equality_result_n796 = hxc_l_testEnemies == NULL;
                        hxc_l_tmp_short_circuit_result_n795 = hxc_l_tmp_array_reference_equality_result_n796;
                      }
                      bool hxc_l_tmp_short_circuit_load_result_n2863 = hxc_l_tmp_short_circuit_result_n795;
                      bool hxc_l_tmp_short_circuit_result_n797 = hxc_l_tmp_short_circuit_load_result_n2863;
                      if (!hxc_l_tmp_short_circuit_load_result_n2863)
                      {
                        struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n2864 = hxc_l_testSession;
                        hxc_l_gc_roots[811] = (const void *)hxc_l_tmp_load_result_n2864;
                        struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2865 = hxc_l_testLevel_hd20967085967;
                        hxc_l_gc_roots[812] = (const void *)hxc_l_tmp_load_result_n2865;
                        bool hxc_l_tmp_call_result_n2867 = hxc_caxecraft_app_CaxecraftApp_dialogueActorsAreValid(hxc_l_tmp_load_result_n2864, hxc_l_tmp_load_result_n2865, hxc_l_testPhases);
                        hxc_l_tmp_short_circuit_result_n797 = !hxc_l_tmp_call_result_n2867;
                      }
                      if (hxc_l_tmp_short_circuit_result_n797)
                      {
                        struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_load_result_n2869 = hxc_l_proposedRuntime;
                        hxc_l_gc_roots[813] = (const void *)hxc_l_tmp_load_result_n2869;
                        if (hxc_l_tmp_load_result_n2869 == NULL)
                        {
                          abort();
                        }
                        hxc_caxecraft_app_EditorTestPlayRuntime_stop(hxc_l_tmp_load_result_n2869);
                        struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n2870 = hxc_l_editorScreen;
                        hxc_l_gc_roots[814] = (const void *)hxc_l_tmp_load_result_n2870;
                        hxc_l_tmp_static_call_argument_2_owner_n798 = (struct hxc_optional_caxecraft_scenario_FlowFailure){ .hxc_has_value = false };
                        hxc_caxecraft_app_CaxecraftApp_finishEditorScreenTest(hxc_l_tmp_load_result_n2870, false, hxc_l_tmp_static_call_argument_2_owner_n798, false);
                        hxc_optional_6514a383_destroy(&hxc_l_tmp_static_call_argument_2_owner_n798);
                      }
                      else
                      {
                        struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n2872 = hxc_l_editorScreen;
                        hxc_l_gc_roots[815] = (const void *)hxc_l_tmp_load_result_n2872;
                        hxc_l_gc_roots[816] = (const void *)NULL;
                        bool hxc_l_tmp_short_circuit_result_n799 = hxc_l_tmp_load_result_n2872 == NULL;
                        if (!(hxc_l_tmp_load_result_n2872 == NULL))
                        {
                          struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n2873 = hxc_l_editorScreen;
                          hxc_l_gc_roots[817] = (const void *)hxc_l_tmp_load_result_n2873;
                          if (hxc_l_tmp_load_result_n2873 == NULL)
                          {
                            abort();
                          }
                          bool hxc_l_tmp_instance_call_result_n2874 = hxc_caxecraft_app_CaxecraftEditorScreen_beginTestPlay(hxc_l_tmp_load_result_n2873);
                          hxc_l_tmp_short_circuit_result_n799 = !hxc_l_tmp_instance_call_result_n2874;
                        }
                        if (hxc_l_tmp_short_circuit_result_n799)
                        {
                          struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_load_result_n2876 = hxc_l_proposedRuntime;
                          hxc_l_gc_roots[818] = (const void *)hxc_l_tmp_load_result_n2876;
                          if (hxc_l_tmp_load_result_n2876 == NULL)
                          {
                            abort();
                          }
                          hxc_caxecraft_app_EditorTestPlayRuntime_stop(hxc_l_tmp_load_result_n2876);
                          struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n2877 = hxc_l_editorScreen;
                          hxc_l_gc_roots[819] = (const void *)hxc_l_tmp_load_result_n2877;
                          hxc_l_tmp_static_call_argument_2_owner_n800 = (struct hxc_optional_caxecraft_scenario_FlowFailure){ .hxc_has_value = false };
                          hxc_caxecraft_app_CaxecraftApp_finishEditorScreenTest(hxc_l_tmp_load_result_n2877, false, hxc_l_tmp_static_call_argument_2_owner_n800, false);
                          hxc_optional_6514a383_destroy(&hxc_l_tmp_static_call_argument_2_owner_n800);
                        }
                        else
                        {
                          struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_field_inventory_owner_n802 = hxc_l_inventory;
                          if (hxc_record_87f21908_retain(&hxc_l_tmp_record_field_inventory_owner_n802) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_field_inventory_owned_load_result_n2880 = hxc_l_tmp_record_field_inventory_owner_n802;
                          struct hxc_optional_caxecraft_app_ConversationState hxc_l_tmp_load_result_n2881 = hxc_l_conversation;
                          hxc_string hxc_l_tmp_record_field_activeDialogue_owner_n803 = hxc_l_activeDialogue;
                          if (hxc_string_retain(hxc_l_tmp_record_field_activeDialogue_owner_n803) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_record_field_activeDialogue_owned_load_result_n2883 = hxc_l_tmp_record_field_activeDialogue_owner_n803;
                          struct hxc_array_ref *hxc_l_tmp_record_field_waitingTalks_owner_n804 = hxc_l_waitingTalks;
                          if (hxc_array_ref_retain(hxc_l_tmp_record_field_waitingTalks_owner_n804) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          struct hxc_array_ref *hxc_l_tmp_record_field_waitingTalks_owned_load_result_n2885 = hxc_l_tmp_record_field_waitingTalks_owner_n804;
                          hxc_string hxc_l_tmp_record_field_latestJournalId_owner_n805 = hxc_l_latestJournalId;
                          if (hxc_string_retain(hxc_l_tmp_record_field_latestJournalId_owner_n805) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_record_field_latestJournalId_owned_load_result_n2887 = hxc_l_tmp_record_field_latestJournalId_owner_n805;
                          hxc_string hxc_l_tmp_record_field_currentObjectiveId_owner_n806 = hxc_l_currentObjectiveId;
                          if (hxc_string_retain(hxc_l_tmp_record_field_currentObjectiveId_owner_n806) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_record_field_currentObjectiveId_owned_load_result_n2889 = hxc_l_tmp_record_field_currentObjectiveId_owner_n806;
                          enum hxc_caxecraft_app_InteractionPrompt hxc_l_tmp_load_result_n2890 = hxc_l_availableInteractionPrompt;
                          struct hxc_array_ref *hxc_l_tmp_record_field_enemies_owner_n807 = hxc_l_enemies;
                          if (hxc_array_ref_retain(hxc_l_tmp_record_field_enemies_owner_n807) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          struct hxc_array_ref *hxc_l_tmp_record_field_enemies_owned_load_result_n2892 = hxc_l_tmp_record_field_enemies_owner_n807;
                          struct hxc_caxecraft_gameplay_SwordCombatState hxc_l_tmp_load_result_n2893 = hxc_l_swordCombat;
                          struct hxc_array_ref *hxc_l_tmp_record_field_itemDrops_owner_n808 = hxc_l_itemDrops;
                          if (hxc_array_ref_retain(hxc_l_tmp_record_field_itemDrops_owner_n808) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          struct hxc_array_ref *hxc_l_tmp_record_field_itemDrops_owned_load_result_n2895 = hxc_l_tmp_record_field_itemDrops_owner_n808;
                          double hxc_l_tmp_load_result_n2896 = hxc_l_cameraWaterBlend;
                          enum hxc_caxecraft_domain_PlayerCameraMode hxc_l_tmp_load_result_n2897 = hxc_l_cameraMode;
                          double hxc_l_tmp_load_result_n2898 = hxc_l_lookX;
                          double hxc_l_tmp_load_result_n2899 = hxc_l_lookY;
                          double hxc_l_tmp_load_result_n2900 = hxc_l_lookZ;
                          double hxc_l_tmp_load_result_n2901 = hxc_l_accumulator;
                          struct hxc_caxecraft_app_MotionHistory hxc_l_tmp_load_result_n2902 = hxc_l_motionHistory;
                          bool hxc_l_tmp_load_result_n2903 = hxc_l_jumpQueued;
                          bool hxc_l_tmp_load_result_n2904 = hxc_l_swordQueued;
                          int32_t hxc_l_tmp_load_result_n2905 = hxc_l_placementBlockedFrames;
                          bool hxc_l_tmp_load_result_n2906 = hxc_l_placementAboveLevel;
                          int32_t hxc_l_tmp_load_result_n2907 = hxc_l_strikeHitFrames;
                          int32_t hxc_l_tmp_load_result_n2908 = hxc_l_enemyDefeatedFrames;
                          int32_t hxc_l_tmp_load_result_n2909 = hxc_l_pickupFrames;
                          int32_t hxc_l_tmp_load_result_n2910 = hxc_l_pickupAmount;
                          int32_t hxc_l_tmp_load_result_n2911 = hxc_l_inventoryFullFrames;
                          int32_t hxc_l_tmp_load_result_n2912 = hxc_l_inventoryFullReason;
                          int32_t hxc_l_tmp_load_result_n2913 = hxc_l_recoveryFeedback;
                          int32_t hxc_l_tmp_load_result_n2914 = hxc_l_recoveryFeedbackFrames;
                          int32_t hxc_l_tmp_load_result_n2915 = hxc_l_aquaticEquipmentFrames;
                          struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n2916 = hxc_l_campaignLevel;
                          hxc_l_gc_roots[820] = (const void *)hxc_l_tmp_load_result_n2916;
                          struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n2917 = hxc_l_pendingCampaignLevel;
                          hxc_l_gc_roots[821] = (const void *)hxc_l_tmp_load_result_n2917;
                          struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_tmp_load_result_n2918 = hxc_l_pendingCampaignPortal;
                          hxc_l_gc_roots[822] = (const void *)hxc_l_tmp_load_result_n2918;
                          hxc_string hxc_l_tmp_record_field_pendingCampaignLabel_owner_n809 = hxc_l_pendingCampaignLabel;
                          if (hxc_string_retain(hxc_l_tmp_record_field_pendingCampaignLabel_owner_n809) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_record_field_pendingCampaignLabel_owned_load_result_n2920 = hxc_l_tmp_record_field_pendingCampaignLabel_owner_n809;
                          bool hxc_l_tmp_load_result_n2921 = hxc_l_loadingFramePresented;
                          hxc_string hxc_l_tmp_record_field_levelLabel_owner_n810 = hxc_l_levelLabel;
                          if (hxc_string_retain(hxc_l_tmp_record_field_levelLabel_owner_n810) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_record_field_levelLabel_owned_load_result_n2923 = hxc_l_tmp_record_field_levelLabel_owner_n810;
                          int32_t hxc_l_tmp_load_result_n2924 = hxc_l_selectedCampaignLevelIndex;
                          hxc_l_gc_roots[823] = (const void *)hxc_l_preparedPortal;
                          hxc_l_gc_roots[824] = (const void *)(struct hxc_caxecraft_app_CaxecraftApp_EditorTestPlayShellSnapshot){ .hxc_accumulator = hxc_l_tmp_load_result_n2901, .hxc_activeDialogue = hxc_l_tmp_record_field_activeDialogue_owned_load_result_n2883, .hxc_aquaticEquipmentFrames = hxc_l_tmp_load_result_n2915, .hxc_availableInteractionPrompt = hxc_l_tmp_load_result_n2890, .hxc_cameraMode = hxc_l_tmp_load_result_n2897, .hxc_cameraWaterBlend = hxc_l_tmp_load_result_n2896, .hxc_campaignLevel = hxc_l_tmp_load_result_n2916, .hxc_conversation = hxc_l_tmp_load_result_n2881, .hxc_currentObjectiveId = hxc_l_tmp_record_field_currentObjectiveId_owned_load_result_n2889, .hxc_enemies = hxc_l_tmp_record_field_enemies_owned_load_result_n2892, .hxc_enemyDefeatedFrames = hxc_l_tmp_load_result_n2908, .hxc_inventory = hxc_l_tmp_record_field_inventory_owned_load_result_n2880, .hxc_inventoryFullFrames = hxc_l_tmp_load_result_n2911, .hxc_inventoryFullReason = hxc_l_tmp_load_result_n2912, .hxc_itemDrops = hxc_l_tmp_record_field_itemDrops_owned_load_result_n2895, .hxc_jumpQueued = hxc_l_tmp_load_result_n2903, .hxc_latestJournalId = hxc_l_tmp_record_field_latestJournalId_owned_load_result_n2887, .hxc_levelLabel = hxc_l_tmp_record_field_levelLabel_owned_load_result_n2923, .hxc_loadingFramePresented = hxc_l_tmp_load_result_n2921, .hxc_lookX = hxc_l_tmp_load_result_n2898, .hxc_lookY = hxc_l_tmp_load_result_n2899, .hxc_lookZ = hxc_l_tmp_load_result_n2900, .hxc_motionHistory = hxc_l_tmp_load_result_n2902, .hxc_pendingCampaignLabel = hxc_l_tmp_record_field_pendingCampaignLabel_owned_load_result_n2920, .hxc_pendingCampaignLevel = hxc_l_tmp_load_result_n2917, .hxc_pendingCampaignPortal = hxc_l_tmp_load_result_n2918, .hxc_pickupAmount = hxc_l_tmp_load_result_n2910, .hxc_pickupFrames = hxc_l_tmp_load_result_n2909, .hxc_placementAboveLevel = hxc_l_tmp_load_result_n2906, .hxc_placementBlockedFrames = hxc_l_tmp_load_result_n2905, .hxc_preparedPortal = hxc_l_preparedPortal, .hxc_recoveryFeedback = hxc_l_tmp_load_result_n2913, .hxc_recoveryFeedbackFrames = hxc_l_tmp_load_result_n2914, .hxc_selectedCampaignLevelIndex = hxc_l_tmp_load_result_n2924, .hxc_strikeHitFrames = hxc_l_tmp_load_result_n2907, .hxc_swordCombat = hxc_l_tmp_load_result_n2893, .hxc_swordQueued = hxc_l_tmp_load_result_n2904, .hxc_waitingTalks = hxc_l_tmp_record_field_waitingTalks_owned_load_result_n2885 }.hxc_campaignLevel;
                          hxc_l_gc_roots[825] = (const void *)(struct hxc_caxecraft_app_CaxecraftApp_EditorTestPlayShellSnapshot){ .hxc_accumulator = hxc_l_tmp_load_result_n2901, .hxc_activeDialogue = hxc_l_tmp_record_field_activeDialogue_owned_load_result_n2883, .hxc_aquaticEquipmentFrames = hxc_l_tmp_load_result_n2915, .hxc_availableInteractionPrompt = hxc_l_tmp_load_result_n2890, .hxc_cameraMode = hxc_l_tmp_load_result_n2897, .hxc_cameraWaterBlend = hxc_l_tmp_load_result_n2896, .hxc_campaignLevel = hxc_l_tmp_load_result_n2916, .hxc_conversation = hxc_l_tmp_load_result_n2881, .hxc_currentObjectiveId = hxc_l_tmp_record_field_currentObjectiveId_owned_load_result_n2889, .hxc_enemies = hxc_l_tmp_record_field_enemies_owned_load_result_n2892, .hxc_enemyDefeatedFrames = hxc_l_tmp_load_result_n2908, .hxc_inventory = hxc_l_tmp_record_field_inventory_owned_load_result_n2880, .hxc_inventoryFullFrames = hxc_l_tmp_load_result_n2911, .hxc_inventoryFullReason = hxc_l_tmp_load_result_n2912, .hxc_itemDrops = hxc_l_tmp_record_field_itemDrops_owned_load_result_n2895, .hxc_jumpQueued = hxc_l_tmp_load_result_n2903, .hxc_latestJournalId = hxc_l_tmp_record_field_latestJournalId_owned_load_result_n2887, .hxc_levelLabel = hxc_l_tmp_record_field_levelLabel_owned_load_result_n2923, .hxc_loadingFramePresented = hxc_l_tmp_load_result_n2921, .hxc_lookX = hxc_l_tmp_load_result_n2898, .hxc_lookY = hxc_l_tmp_load_result_n2899, .hxc_lookZ = hxc_l_tmp_load_result_n2900, .hxc_motionHistory = hxc_l_tmp_load_result_n2902, .hxc_pendingCampaignLabel = hxc_l_tmp_record_field_pendingCampaignLabel_owned_load_result_n2920, .hxc_pendingCampaignLevel = hxc_l_tmp_load_result_n2917, .hxc_pendingCampaignPortal = hxc_l_tmp_load_result_n2918, .hxc_pickupAmount = hxc_l_tmp_load_result_n2910, .hxc_pickupFrames = hxc_l_tmp_load_result_n2909, .hxc_placementAboveLevel = hxc_l_tmp_load_result_n2906, .hxc_placementBlockedFrames = hxc_l_tmp_load_result_n2905, .hxc_preparedPortal = hxc_l_preparedPortal, .hxc_recoveryFeedback = hxc_l_tmp_load_result_n2913, .hxc_recoveryFeedbackFrames = hxc_l_tmp_load_result_n2914, .hxc_selectedCampaignLevelIndex = hxc_l_tmp_load_result_n2924, .hxc_strikeHitFrames = hxc_l_tmp_load_result_n2907, .hxc_swordCombat = hxc_l_tmp_load_result_n2893, .hxc_swordQueued = hxc_l_tmp_load_result_n2904, .hxc_waitingTalks = hxc_l_tmp_record_field_waitingTalks_owned_load_result_n2885 }.hxc_pendingCampaignLevel;
                          hxc_l_gc_roots[826] = (const void *)(struct hxc_caxecraft_app_CaxecraftApp_EditorTestPlayShellSnapshot){ .hxc_accumulator = hxc_l_tmp_load_result_n2901, .hxc_activeDialogue = hxc_l_tmp_record_field_activeDialogue_owned_load_result_n2883, .hxc_aquaticEquipmentFrames = hxc_l_tmp_load_result_n2915, .hxc_availableInteractionPrompt = hxc_l_tmp_load_result_n2890, .hxc_cameraMode = hxc_l_tmp_load_result_n2897, .hxc_cameraWaterBlend = hxc_l_tmp_load_result_n2896, .hxc_campaignLevel = hxc_l_tmp_load_result_n2916, .hxc_conversation = hxc_l_tmp_load_result_n2881, .hxc_currentObjectiveId = hxc_l_tmp_record_field_currentObjectiveId_owned_load_result_n2889, .hxc_enemies = hxc_l_tmp_record_field_enemies_owned_load_result_n2892, .hxc_enemyDefeatedFrames = hxc_l_tmp_load_result_n2908, .hxc_inventory = hxc_l_tmp_record_field_inventory_owned_load_result_n2880, .hxc_inventoryFullFrames = hxc_l_tmp_load_result_n2911, .hxc_inventoryFullReason = hxc_l_tmp_load_result_n2912, .hxc_itemDrops = hxc_l_tmp_record_field_itemDrops_owned_load_result_n2895, .hxc_jumpQueued = hxc_l_tmp_load_result_n2903, .hxc_latestJournalId = hxc_l_tmp_record_field_latestJournalId_owned_load_result_n2887, .hxc_levelLabel = hxc_l_tmp_record_field_levelLabel_owned_load_result_n2923, .hxc_loadingFramePresented = hxc_l_tmp_load_result_n2921, .hxc_lookX = hxc_l_tmp_load_result_n2898, .hxc_lookY = hxc_l_tmp_load_result_n2899, .hxc_lookZ = hxc_l_tmp_load_result_n2900, .hxc_motionHistory = hxc_l_tmp_load_result_n2902, .hxc_pendingCampaignLabel = hxc_l_tmp_record_field_pendingCampaignLabel_owned_load_result_n2920, .hxc_pendingCampaignLevel = hxc_l_tmp_load_result_n2917, .hxc_pendingCampaignPortal = hxc_l_tmp_load_result_n2918, .hxc_pickupAmount = hxc_l_tmp_load_result_n2910, .hxc_pickupFrames = hxc_l_tmp_load_result_n2909, .hxc_placementAboveLevel = hxc_l_tmp_load_result_n2906, .hxc_placementBlockedFrames = hxc_l_tmp_load_result_n2905, .hxc_preparedPortal = hxc_l_preparedPortal, .hxc_recoveryFeedback = hxc_l_tmp_load_result_n2913, .hxc_recoveryFeedbackFrames = hxc_l_tmp_load_result_n2914, .hxc_selectedCampaignLevelIndex = hxc_l_tmp_load_result_n2924, .hxc_strikeHitFrames = hxc_l_tmp_load_result_n2907, .hxc_swordCombat = hxc_l_tmp_load_result_n2893, .hxc_swordQueued = hxc_l_tmp_load_result_n2904, .hxc_waitingTalks = hxc_l_tmp_record_field_waitingTalks_owned_load_result_n2885 }.hxc_pendingCampaignPortal;
                          hxc_l_gc_roots[827] = (const void *)(struct hxc_caxecraft_app_CaxecraftApp_EditorTestPlayShellSnapshot){ .hxc_accumulator = hxc_l_tmp_load_result_n2901, .hxc_activeDialogue = hxc_l_tmp_record_field_activeDialogue_owned_load_result_n2883, .hxc_aquaticEquipmentFrames = hxc_l_tmp_load_result_n2915, .hxc_availableInteractionPrompt = hxc_l_tmp_load_result_n2890, .hxc_cameraMode = hxc_l_tmp_load_result_n2897, .hxc_cameraWaterBlend = hxc_l_tmp_load_result_n2896, .hxc_campaignLevel = hxc_l_tmp_load_result_n2916, .hxc_conversation = hxc_l_tmp_load_result_n2881, .hxc_currentObjectiveId = hxc_l_tmp_record_field_currentObjectiveId_owned_load_result_n2889, .hxc_enemies = hxc_l_tmp_record_field_enemies_owned_load_result_n2892, .hxc_enemyDefeatedFrames = hxc_l_tmp_load_result_n2908, .hxc_inventory = hxc_l_tmp_record_field_inventory_owned_load_result_n2880, .hxc_inventoryFullFrames = hxc_l_tmp_load_result_n2911, .hxc_inventoryFullReason = hxc_l_tmp_load_result_n2912, .hxc_itemDrops = hxc_l_tmp_record_field_itemDrops_owned_load_result_n2895, .hxc_jumpQueued = hxc_l_tmp_load_result_n2903, .hxc_latestJournalId = hxc_l_tmp_record_field_latestJournalId_owned_load_result_n2887, .hxc_levelLabel = hxc_l_tmp_record_field_levelLabel_owned_load_result_n2923, .hxc_loadingFramePresented = hxc_l_tmp_load_result_n2921, .hxc_lookX = hxc_l_tmp_load_result_n2898, .hxc_lookY = hxc_l_tmp_load_result_n2899, .hxc_lookZ = hxc_l_tmp_load_result_n2900, .hxc_motionHistory = hxc_l_tmp_load_result_n2902, .hxc_pendingCampaignLabel = hxc_l_tmp_record_field_pendingCampaignLabel_owned_load_result_n2920, .hxc_pendingCampaignLevel = hxc_l_tmp_load_result_n2917, .hxc_pendingCampaignPortal = hxc_l_tmp_load_result_n2918, .hxc_pickupAmount = hxc_l_tmp_load_result_n2910, .hxc_pickupFrames = hxc_l_tmp_load_result_n2909, .hxc_placementAboveLevel = hxc_l_tmp_load_result_n2906, .hxc_placementBlockedFrames = hxc_l_tmp_load_result_n2905, .hxc_preparedPortal = hxc_l_preparedPortal, .hxc_recoveryFeedback = hxc_l_tmp_load_result_n2913, .hxc_recoveryFeedbackFrames = hxc_l_tmp_load_result_n2914, .hxc_selectedCampaignLevelIndex = hxc_l_tmp_load_result_n2924, .hxc_strikeHitFrames = hxc_l_tmp_load_result_n2907, .hxc_swordCombat = hxc_l_tmp_load_result_n2893, .hxc_swordQueued = hxc_l_tmp_load_result_n2904, .hxc_waitingTalks = hxc_l_tmp_record_field_waitingTalks_owned_load_result_n2885 }.hxc_preparedPortal;
                          hxc_l_snapshot = (struct hxc_caxecraft_app_CaxecraftApp_EditorTestPlayShellSnapshot){ .hxc_accumulator = hxc_l_tmp_load_result_n2901, .hxc_activeDialogue = hxc_l_tmp_record_field_activeDialogue_owned_load_result_n2883, .hxc_aquaticEquipmentFrames = hxc_l_tmp_load_result_n2915, .hxc_availableInteractionPrompt = hxc_l_tmp_load_result_n2890, .hxc_cameraMode = hxc_l_tmp_load_result_n2897, .hxc_cameraWaterBlend = hxc_l_tmp_load_result_n2896, .hxc_campaignLevel = hxc_l_tmp_load_result_n2916, .hxc_conversation = hxc_l_tmp_load_result_n2881, .hxc_currentObjectiveId = hxc_l_tmp_record_field_currentObjectiveId_owned_load_result_n2889, .hxc_enemies = hxc_l_tmp_record_field_enemies_owned_load_result_n2892, .hxc_enemyDefeatedFrames = hxc_l_tmp_load_result_n2908, .hxc_inventory = hxc_l_tmp_record_field_inventory_owned_load_result_n2880, .hxc_inventoryFullFrames = hxc_l_tmp_load_result_n2911, .hxc_inventoryFullReason = hxc_l_tmp_load_result_n2912, .hxc_itemDrops = hxc_l_tmp_record_field_itemDrops_owned_load_result_n2895, .hxc_jumpQueued = hxc_l_tmp_load_result_n2903, .hxc_latestJournalId = hxc_l_tmp_record_field_latestJournalId_owned_load_result_n2887, .hxc_levelLabel = hxc_l_tmp_record_field_levelLabel_owned_load_result_n2923, .hxc_loadingFramePresented = hxc_l_tmp_load_result_n2921, .hxc_lookX = hxc_l_tmp_load_result_n2898, .hxc_lookY = hxc_l_tmp_load_result_n2899, .hxc_lookZ = hxc_l_tmp_load_result_n2900, .hxc_motionHistory = hxc_l_tmp_load_result_n2902, .hxc_pendingCampaignLabel = hxc_l_tmp_record_field_pendingCampaignLabel_owned_load_result_n2920, .hxc_pendingCampaignLevel = hxc_l_tmp_load_result_n2917, .hxc_pendingCampaignPortal = hxc_l_tmp_load_result_n2918, .hxc_pickupAmount = hxc_l_tmp_load_result_n2910, .hxc_pickupFrames = hxc_l_tmp_load_result_n2909, .hxc_placementAboveLevel = hxc_l_tmp_load_result_n2906, .hxc_placementBlockedFrames = hxc_l_tmp_load_result_n2905, .hxc_preparedPortal = hxc_l_preparedPortal, .hxc_recoveryFeedback = hxc_l_tmp_load_result_n2913, .hxc_recoveryFeedbackFrames = hxc_l_tmp_load_result_n2914, .hxc_selectedCampaignLevelIndex = hxc_l_tmp_load_result_n2924, .hxc_strikeHitFrames = hxc_l_tmp_load_result_n2907, .hxc_swordCombat = hxc_l_tmp_load_result_n2893, .hxc_swordQueued = hxc_l_tmp_load_result_n2904, .hxc_waitingTalks = hxc_l_tmp_record_field_waitingTalks_owned_load_result_n2885 };
                          struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_load_result_n2927 = hxc_l_proposedRuntime;
                          hxc_l_gc_roots[828] = (const void *)hxc_l_tmp_load_result_n2927;
                          hxc_l_gc_roots[829] = (const void *)hxc_l_snapshot.hxc_campaignLevel;
                          hxc_l_gc_roots[830] = (const void *)hxc_l_snapshot.hxc_pendingCampaignLevel;
                          hxc_l_gc_roots[831] = (const void *)hxc_l_snapshot.hxc_pendingCampaignPortal;
                          hxc_l_gc_roots[832] = (const void *)hxc_l_snapshot.hxc_preparedPortal;
                          struct hxc_caxecraft_app_CaxecraftApp_EditorTestPlayShellSnapshot hxc_l_tmp_record_field_snapshot_owner_n811 = hxc_l_snapshot;
                          if (hxc_record_24da062d_retain(&hxc_l_tmp_record_field_snapshot_owner_n811) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          struct hxc_caxecraft_app_CaxecraftApp_EditorTestPlayShellSnapshot hxc_l_tmp_record_field_snapshot_owned_load_result_n2929 = hxc_l_tmp_record_field_snapshot_owner_n811;
                          hxc_l_gc_roots[833] = (const void *)hxc_l_tmp_record_field_snapshot_owned_load_result_n2929.hxc_campaignLevel;
                          hxc_l_gc_roots[834] = (const void *)hxc_l_tmp_record_field_snapshot_owned_load_result_n2929.hxc_pendingCampaignLevel;
                          hxc_l_gc_roots[835] = (const void *)hxc_l_tmp_record_field_snapshot_owned_load_result_n2929.hxc_pendingCampaignPortal;
                          hxc_l_gc_roots[836] = (const void *)hxc_l_tmp_record_field_snapshot_owned_load_result_n2929.hxc_preparedPortal;
                          struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_load_result_n2930 = hxc_l_testOwner;
                          hxc_l_gc_roots[837] = (const void *)hxc_l_tmp_load_result_n2930;
                          if (hxc_l_tmp_load_result_n2930 == NULL)
                          {
                            abort();
                          }
                          struct hxc_caxecraft_content_ActiveContent *hxc_l_tmp_class_field_load_result_n2931 = (*hxc_l_tmp_load_result_n2930).hxc_content;
                          hxc_l_gc_roots[838] = (const void *)hxc_l_tmp_class_field_load_result_n2931;
                          if (hxc_l_tmp_class_field_load_result_n2931 == NULL)
                          {
                            abort();
                          }
                          struct hxc_caxecraft_content_LoadedContentGeneration *hxc_l_tmp_class_field_load_result_n2932 = (*hxc_l_tmp_class_field_load_result_n2931).hxc_active;
                          hxc_l_gc_roots[839] = (const void *)hxc_l_tmp_class_field_load_result_n2932;
                          if (hxc_l_tmp_class_field_load_result_n2932 == NULL)
                          {
                            abort();
                          }
                          int32_t hxc_l_tmp_class_field_load_result_n2933 = (*hxc_l_tmp_class_field_load_result_n2932).hxc_generationIdValue;
                          hxc_l_gc_roots[840] = (const void *)(struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2933, .hxc_runtime = hxc_l_tmp_load_result_n2927, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2929 }.hxc_runtime;
                          hxc_l_gc_roots[841] = (const void *)(struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2933, .hxc_runtime = hxc_l_tmp_load_result_n2927, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2929 }.hxc_snapshot.hxc_campaignLevel;
                          hxc_l_gc_roots[842] = (const void *)(struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2933, .hxc_runtime = hxc_l_tmp_load_result_n2927, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2929 }.hxc_snapshot.hxc_pendingCampaignLevel;
                          hxc_l_gc_roots[843] = (const void *)(struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2933, .hxc_runtime = hxc_l_tmp_load_result_n2927, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2929 }.hxc_snapshot.hxc_pendingCampaignPortal;
                          hxc_l_gc_roots[844] = (const void *)(struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2933, .hxc_runtime = hxc_l_tmp_load_result_n2927, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2929 }.hxc_snapshot.hxc_preparedPortal;
                          hxc_l_gc_roots[845] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = true, .hxc_value = (struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2933, .hxc_runtime = hxc_l_tmp_load_result_n2927, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2929 } }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = true, .hxc_value = (struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2933, .hxc_runtime = hxc_l_tmp_load_result_n2927, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2929 } }.hxc_value.hxc_runtime : NULL;
                          hxc_l_gc_roots[846] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = true, .hxc_value = (struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2933, .hxc_runtime = hxc_l_tmp_load_result_n2927, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2929 } }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = true, .hxc_value = (struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2933, .hxc_runtime = hxc_l_tmp_load_result_n2927, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2929 } }.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
                          hxc_l_gc_roots[847] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = true, .hxc_value = (struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2933, .hxc_runtime = hxc_l_tmp_load_result_n2927, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2929 } }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = true, .hxc_value = (struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2933, .hxc_runtime = hxc_l_tmp_load_result_n2927, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2929 } }.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
                          hxc_l_gc_roots[848] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = true, .hxc_value = (struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2933, .hxc_runtime = hxc_l_tmp_load_result_n2927, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2929 } }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = true, .hxc_value = (struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2933, .hxc_runtime = hxc_l_tmp_load_result_n2927, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2929 } }.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
                          hxc_l_gc_roots[849] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = true, .hxc_value = (struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2933, .hxc_runtime = hxc_l_tmp_load_result_n2927, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2929 } }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = true, .hxc_value = (struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2933, .hxc_runtime = hxc_l_tmp_load_result_n2927, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2929 } }.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
                          hxc_optional_8b5f84c1_destroy(&hxc_l_activeEditorTestPlay);
                          hxc_l_activeEditorTestPlay = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = true, .hxc_value = (struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2933, .hxc_runtime = hxc_l_tmp_load_result_n2927, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2929 } };
                          struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owner_n812 = hxc_l_testKit;
                          if (hxc_record_87f21908_retain(&hxc_l_tmp_record_assignment_replacement_owner_n812) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owned_load_result_n2937 = hxc_l_tmp_record_assignment_replacement_owner_n812;
                          hxc_record_87f21908_destroy(&hxc_l_inventory);
                          hxc_l_inventory = hxc_l_tmp_record_assignment_replacement_owned_load_result_n2937;
                          hxc_l_conversation = (struct hxc_optional_caxecraft_app_ConversationState){ .hxc_has_value = false };
                          hxc_string hxc_l_tmp_string_assignment_replacement_owner_n813 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                          if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n813) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n2938 = hxc_l_tmp_string_assignment_replacement_owner_n813;
                          if (hxc_string_release(&hxc_l_activeDialogue) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_l_activeDialogue = hxc_l_tmp_string_assignment_replacement_owned_load_result_n2938;
                          struct hxc_array_ref *hxc_l_tmp_array_create_result_n2939 = NULL;
                          if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(hxc_string), _Alignof(hxc_string), NULL, hxc_array_4c9e169c_element_copy, hxc_array_4c9e169c_element_assign, hxc_array_4c9e169c_element_destroy }, &hxc_l_tmp_array_create_result_n2939) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          if (hxc_array_ref_release(hxc_l_waitingTalks) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_l_waitingTalks = hxc_l_tmp_array_create_result_n2939;
                          hxc_string hxc_l_tmp_string_assignment_replacement_owner_n814 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                          if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n814) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n2940 = hxc_l_tmp_string_assignment_replacement_owner_n814;
                          if (hxc_string_release(&hxc_l_latestJournalId) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_l_latestJournalId = hxc_l_tmp_string_assignment_replacement_owned_load_result_n2940;
                          struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2941 = hxc_l_testLevel_hd20967085967;
                          hxc_l_gc_roots[850] = (const void *)hxc_l_tmp_load_result_n2941;
                          if (hxc_l_tmp_load_result_n2941 == NULL)
                          {
                            abort();
                          }
                          struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2942 = (*hxc_l_tmp_load_result_n2941).hxc_levelPresentation;
                          hxc_l_gc_roots[851] = (const void *)hxc_l_tmp_class_field_load_result_n2942;
                          if (hxc_l_tmp_class_field_load_result_n2942 == NULL)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_class_field_load_result_n2943 = (*hxc_l_tmp_class_field_load_result_n2942).hxc_startingObjective;
                          hxc_string hxc_l_tmp_string_assignment_replacement_owner_n815 = hxc_l_tmp_class_field_load_result_n2943;
                          if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n815) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n2944 = hxc_l_tmp_string_assignment_replacement_owner_n815;
                          if (hxc_string_release(&hxc_l_currentObjectiveId) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_l_currentObjectiveId = hxc_l_tmp_string_assignment_replacement_owned_load_result_n2944;
                          struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n2945 = hxc_l_testSession;
                          hxc_l_gc_roots[852] = (const void *)hxc_l_tmp_load_result_n2945;
                          hxc_l_gc_roots[853] = (const void *)hxc_l_testLevel_hd20967085967;
                          struct hxc_caxecraft_app_AvailableInteractionTarget hxc_l_tmp_call_result_n2947 = hxc_caxecraft_app_AvailableInteraction_nearestAvailableInteraction(hxc_l_tmp_load_result_n2945, hxc_l_testLevel_hd20967085967);
                          hxc_l_tmp_static_call_argument_0_owner_n816 = hxc_l_tmp_call_result_n2947;
                          enum hxc_caxecraft_app_InteractionPrompt hxc_l_tmp_call_result_n2949 = hxc_caxecraft_app_AvailableInteraction_promptForAvailableInteraction(hxc_l_tmp_static_call_argument_0_owner_n816);
                          hxc_l_availableInteractionPrompt = hxc_l_tmp_call_result_n2949;
                          struct hxc_array_ref *hxc_l_tmp_array_local_assignment_replacement_owner_n817 = hxc_l_testEnemies;
                          if (hxc_array_ref_retain(hxc_l_tmp_array_local_assignment_replacement_owner_n817) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          struct hxc_array_ref *hxc_l_tmp_array_local_assignment_replacement_owned_load_result_n2951 = hxc_l_tmp_array_local_assignment_replacement_owner_n817;
                          if (hxc_array_ref_release(hxc_l_enemies) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_l_enemies = hxc_l_tmp_array_local_assignment_replacement_owned_load_result_n2951;
                          hxc_l_swordCombat = (struct hxc_caxecraft_gameplay_SwordCombatState){ .hxc_cooldownTicks = 0 };
                          struct hxc_array_ref *hxc_l_tmp_array_create_result_n2953 = NULL;
                          if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(struct hxc_caxecraft_gameplay_ItemDropState), _Alignof(struct hxc_caxecraft_gameplay_ItemDropState), NULL, hxc_array_7ef113d8_element_copy, hxc_array_7ef113d8_element_assign, hxc_array_7ef113d8_element_destroy }, &hxc_l_tmp_array_create_result_n2953) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          if (hxc_array_ref_release(hxc_l_itemDrops) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_l_itemDrops = hxc_l_tmp_array_create_result_n2953;
                          hxc_l_cameraWaterBlend = 0.0;
                          hxc_l_cameraMode = hxc_caxecraft_domain_PlayerCameraMode_FirstPerson;
                          struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2955 = hxc_l_testLevel_hd20967085967;
                          hxc_l_gc_roots[854] = (const void *)hxc_l_tmp_load_result_n2955;
                          if (hxc_l_tmp_load_result_n2955 == NULL)
                          {
                            abort();
                          }
                          struct hxc_caxecraft_scenario_ScenarioTransform hxc_l_tmp_class_field_load_result_n2956 = (*hxc_l_tmp_load_result_n2955).hxc_playerSpawn;
                          struct hxc_caxecraft_domain_CompanionPoint hxc_l_tmp_call_result_n2957 = hxc_caxecraft_app_SpawnCameraHeading_headingForSpawn(hxc_l_tmp_class_field_load_result_n2956);
                          struct hxc_caxecraft_domain_CompanionPoint hxc_l_testHeading = hxc_l_tmp_call_result_n2957;
                          hxc_l_lookX = hxc_l_testHeading.hxc_x;
                          hxc_l_lookY = hxc_l_testHeading.hxc_y;
                          hxc_l_lookZ = hxc_l_testHeading.hxc_z;
                          hxc_l_accumulator = 0.0;
                          struct hxc_caxecraft_app_MotionHistory hxc_l_tmp_call_result_n2962 = hxc_caxecraft_app_MotionInterpolation_start(hxc_l_testView.hxc_localPlayer.hxc_body);
                          hxc_l_motionHistory = hxc_l_tmp_call_result_n2962;
                          hxc_l_jumpQueued = false;
                          hxc_l_swordQueued = false;
                          hxc_l_placementBlockedFrames = 0;
                          hxc_l_strikeHitFrames = 0;
                          hxc_l_enemyDefeatedFrames = 0;
                          hxc_l_pickupFrames = 0;
                          hxc_l_pickupAmount = 0;
                          hxc_l_inventoryFullFrames = 0;
                          hxc_l_inventoryFullReason = 0;
                          hxc_l_recoveryFeedback = 0;
                          hxc_l_recoveryFeedbackFrames = 0;
                          hxc_l_aquaticEquipmentFrames = 0;
                          if (hxc_l_self == NULL)
                          {
                            abort();
                          }
                          struct hxc_caxecraft_app_TerrainRenderer *hxc_l_tmp_owned_class_field_address_n2963 = &(*hxc_l_self).hxc_terrainRenderer;
                          struct hxc_caxecraft_app_TerrainChunkCache *hxc_l_tmp_owned_class_field_address_n2964 = &(*hxc_l_tmp_owned_class_field_address_n2963).hxc_cache;
                          hxc_caxecraft_app_TerrainChunkCache_invalidateAll(hxc_l_tmp_owned_class_field_address_n2964);
                          if (hxc_l_self == NULL)
                          {
                            abort();
                          }
                          struct hxc_caxecraft_input_NavigationRepeater *hxc_l_tmp_owned_class_field_address_n2965 = &(*hxc_l_self).hxc_editorNavigation;
                          hxc_caxecraft_input_NavigationRepeater_release(hxc_l_tmp_owned_class_field_address_n2965);
                          struct hxc_caxecraft_app_ShortSigns *hxc_l_tmp_load_result_n2966 = hxc_l_shortSigns;
                          if (hxc_l_tmp_load_result_n2966 == NULL)
                          {
                            abort();
                          }
                          hxc_caxecraft_app_ShortSigns_clear(hxc_l_tmp_load_result_n2966);
                          enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n2968 = hxc_caxecraft_app_AppScreen_beginEditorTestPlay(hxc_l_screen);
                          hxc_l_screen = hxc_l_tmp_call_result_n2968;
                          DisableCursor();
                          hxc_enum_e13ea882_destroy(&hxc_l_tmp_static_call_argument_0_owner_n816);
                          hxc_record_24da062d_destroy(&hxc_l_snapshot);
                        }
                      }
                      if (hxc_array_ref_release(hxc_l_testEnemies) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      if (hxc_array_ref_release(hxc_l_testPhases) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_record_afcab840_destroy(&hxc_l_testView);
                    }
                    break;
                  }
                case hxc_caxecraft_app_EditorTestPlayStartResult_EditorTestPlayRejected:
                  {
                    struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_load_result_n2969 = hxc_l_proposedRuntime;
                    hxc_l_gc_roots[798] = (const void *)hxc_l_tmp_load_result_n2969;
                    if (hxc_l_tmp_load_result_n2969 == NULL)
                    {
                      abort();
                    }
                    hxc_caxecraft_app_EditorTestPlayRuntime_stop(hxc_l_tmp_load_result_n2969);
                    struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n2970 = hxc_l_editorScreen;
                    hxc_l_gc_roots[799] = (const void *)hxc_l_tmp_load_result_n2970;
                    hxc_l_tmp_static_call_argument_2_owner_n819 = (struct hxc_optional_caxecraft_scenario_FlowFailure){ .hxc_has_value = false };
                    hxc_caxecraft_app_CaxecraftApp_finishEditorScreenTest(hxc_l_tmp_load_result_n2970, false, hxc_l_tmp_static_call_argument_2_owner_n819, false);
                    hxc_optional_6514a383_destroy(&hxc_l_tmp_static_call_argument_2_owner_n819);
                    break;
                  }
                default:
                  {
                    abort();
                  }
              }
              hxc_enum_447e0e6e_destroy(&hxc_l_tmp_enum_switch_subject_owner_n787);
              hxc_record_79135587_destroy(&hxc_l_tmp_instance_call_argument_0_owner_n786);
              hxc_record_afcab840_destroy(&hxc_l_tmp_record_field_localPlayer_receiver_owner_n783);
              hxc_record_87f21908_destroy(&hxc_l_testKit);
              if (hxc_bytes_ref_release(hxc_l_canonical) != HXC_STATUS_OK)
              {
                abort();
              }
              break;
            }
          default:
            {
              abort();
            }
        }
        if (hxc_l_onLoading)
        {
          hxc_l_loadingFramePresented = true;
        }
        hxc_l_frameCount = hxc_i32_add_wrapping(hxc_l_frameCount, 1);
        if (hxc_array_ref_release(hxc_l_dialogueActors) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_array_ref_release(hxc_l_presentationEnemies) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_array_ref_release(hxc_l_presentationActorPhases) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_optional_9b155619_destroy(&hxc_l_wornEquipment);
        hxc_record_afcab840_destroy(&hxc_l_committedView);
        hxc_enum_59188943_destroy(&hxc_l_editorActionForFrame);
        hxc_record_afcab840_destroy(&hxc_l_initialView);
        continue;
      }
      hxc_l_gc_roots[221] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_runtime : NULL;
      hxc_l_gc_roots[222] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
      hxc_l_gc_roots[223] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
      hxc_l_gc_roots[224] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
      hxc_l_gc_roots[225] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
      hxc_l_run_h7aa4c383db08 = hxc_l_activeEditorTestPlay;
      if (hxc_optional_8b5f84c1_retain(&hxc_l_run_h7aa4c383db08) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_l_gc_roots[226] = hxc_l_run_h7aa4c383db08.hxc_has_value ? (const void *)hxc_l_run_h7aa4c383db08.hxc_value.hxc_runtime : NULL;
      hxc_l_gc_roots[227] = hxc_l_run_h7aa4c383db08.hxc_has_value ? (const void *)hxc_l_run_h7aa4c383db08.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
      hxc_l_gc_roots[228] = hxc_l_run_h7aa4c383db08.hxc_has_value ? (const void *)hxc_l_run_h7aa4c383db08.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
      hxc_l_gc_roots[229] = hxc_l_run_h7aa4c383db08.hxc_has_value ? (const void *)hxc_l_run_h7aa4c383db08.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
      hxc_l_gc_roots[230] = hxc_l_run_h7aa4c383db08.hxc_has_value ? (const void *)hxc_l_run_h7aa4c383db08.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
      if (!hxc_l_run_h7aa4c383db08.hxc_has_value)
      {
        if (hxc_io_println((hxc_string){ (const uint8_t *)"caxecraft: editor Test Play stop had no active run", 50, true, NULL }) != HXC_STATUS_OK)
        {
          abort();
        }
        struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n421 = hxc_l_editorScreen;
        hxc_l_gc_roots[233] = (const void *)hxc_l_tmp_load_result_n421;
        hxc_l_tmp_static_call_argument_2_owner_n210 = (struct hxc_optional_caxecraft_scenario_FlowFailure){ .hxc_has_value = false };
        hxc_caxecraft_app_CaxecraftApp_finishEditorScreenTest(hxc_l_tmp_load_result_n421, false, hxc_l_tmp_static_call_argument_2_owner_n210, false);
        enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n424 = hxc_caxecraft_app_AppScreen_finishEditorTestPlay(hxc_l_screen);
        hxc_l_screen = hxc_l_tmp_call_result_n424;
        hxc_optional_6514a383_destroy(&hxc_l_tmp_static_call_argument_2_owner_n210);
      }
      else
      {
        struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_tmp_load_result_n425 = hxc_l_run_h7aa4c383db08;
        hxc_l_gc_roots[234] = hxc_l_tmp_load_result_n425.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n425.hxc_value.hxc_runtime : NULL;
        hxc_l_gc_roots[235] = hxc_l_tmp_load_result_n425.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n425.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
        hxc_l_gc_roots[236] = hxc_l_tmp_load_result_n425.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n425.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
        hxc_l_gc_roots[237] = hxc_l_tmp_load_result_n425.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n425.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
        hxc_l_gc_roots[238] = hxc_l_tmp_load_result_n425.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n425.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
        if (!hxc_l_tmp_load_result_n425.hxc_has_value)
        {
          abort();
        }
        hxc_l_gc_roots[239] = (const void *)hxc_l_tmp_load_result_n425.hxc_value.hxc_runtime;
        hxc_l_gc_roots[240] = (const void *)hxc_l_tmp_load_result_n425.hxc_value.hxc_snapshot.hxc_campaignLevel;
        hxc_l_gc_roots[241] = (const void *)hxc_l_tmp_load_result_n425.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel;
        hxc_l_gc_roots[242] = (const void *)hxc_l_tmp_load_result_n425.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal;
        hxc_l_gc_roots[243] = (const void *)hxc_l_tmp_load_result_n425.hxc_value.hxc_snapshot.hxc_preparedPortal;
        struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_optional_record_field_project_n427 = hxc_l_tmp_load_result_n425.hxc_value.hxc_runtime;
        hxc_l_gc_roots[244] = (const void *)hxc_l_tmp_optional_record_field_project_n427;
        if (hxc_l_tmp_optional_record_field_project_n427 == NULL)
        {
          abort();
        }
        struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_class_field_load_result_n428 = (*hxc_l_tmp_optional_record_field_project_n427).hxc_active;
        hxc_l_gc_roots[245] = (const void *)hxc_l_tmp_class_field_load_result_n428;
        struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_stoppedLevel = hxc_l_tmp_class_field_load_result_n428;
        struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_load_result_n429 = hxc_l_stoppedLevel;
        hxc_l_gc_roots[246] = (const void *)hxc_l_tmp_load_result_n429;
        hxc_l_gc_roots[247] = (const void *)NULL;
        struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_tmp_conditional_result_n213 = (struct hxc_optional_caxecraft_scenario_FlowFailure){ .hxc_has_value = false };
        if (hxc_l_tmp_load_result_n429 == NULL)
        {
          hxc_l_tmp_conditional_result_n213 = (struct hxc_optional_caxecraft_scenario_FlowFailure){ .hxc_has_value = false };
        }
        else
        {
          struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_load_result_n430 = hxc_l_stoppedLevel;
          hxc_l_gc_roots[248] = (const void *)hxc_l_tmp_load_result_n430;
          if (hxc_l_tmp_load_result_n430 == NULL)
          {
            abort();
          }
          struct hxc_caxecraft_content_ActiveContent *hxc_l_tmp_class_field_load_result_n431 = (*hxc_l_tmp_load_result_n430).hxc_content;
          hxc_l_gc_roots[249] = (const void *)hxc_l_tmp_class_field_load_result_n431;
          if (hxc_l_tmp_class_field_load_result_n431 == NULL)
          {
            abort();
          }
          struct hxc_caxecraft_content_LoadedContentGeneration *hxc_l_tmp_class_field_load_result_n432 = (*hxc_l_tmp_class_field_load_result_n431).hxc_active;
          hxc_l_gc_roots[250] = (const void *)hxc_l_tmp_class_field_load_result_n432;
          if (hxc_l_tmp_class_field_load_result_n432 == NULL)
          {
            abort();
          }
          struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_class_field_load_result_n433 = (*hxc_l_tmp_class_field_load_result_n432).hxc_ownedSession;
          hxc_l_gc_roots[251] = (const void *)hxc_l_tmp_class_field_load_result_n433;
          if (hxc_l_tmp_class_field_load_result_n433 == NULL)
          {
            abort();
          }
          struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_tmp_instance_call_result_n434 = hxc_caxecraft_domain_GameSession_ruleFailure(hxc_l_tmp_class_field_load_result_n433);
          hxc_l_tmp_conditional_result_n213 = hxc_l_tmp_instance_call_result_n434;
        }
        hxc_l_ruleFailure = hxc_l_tmp_conditional_result_n213;
        struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_tmp_load_result_n436 = hxc_l_run_h7aa4c383db08;
        hxc_l_gc_roots[252] = hxc_l_tmp_load_result_n436.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n436.hxc_value.hxc_runtime : NULL;
        hxc_l_gc_roots[253] = hxc_l_tmp_load_result_n436.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n436.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
        hxc_l_gc_roots[254] = hxc_l_tmp_load_result_n436.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n436.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
        hxc_l_gc_roots[255] = hxc_l_tmp_load_result_n436.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n436.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
        hxc_l_gc_roots[256] = hxc_l_tmp_load_result_n436.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n436.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
        if (!hxc_l_tmp_load_result_n436.hxc_has_value)
        {
          abort();
        }
        hxc_l_gc_roots[257] = (const void *)hxc_l_tmp_load_result_n436.hxc_value.hxc_runtime;
        hxc_l_gc_roots[258] = (const void *)hxc_l_tmp_load_result_n436.hxc_value.hxc_snapshot.hxc_campaignLevel;
        hxc_l_gc_roots[259] = (const void *)hxc_l_tmp_load_result_n436.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel;
        hxc_l_gc_roots[260] = (const void *)hxc_l_tmp_load_result_n436.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal;
        hxc_l_gc_roots[261] = (const void *)hxc_l_tmp_load_result_n436.hxc_value.hxc_snapshot.hxc_preparedPortal;
        struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_optional_record_field_project_n438 = hxc_l_tmp_load_result_n436.hxc_value.hxc_runtime;
        hxc_l_gc_roots[262] = (const void *)hxc_l_tmp_optional_record_field_project_n438;
        if (hxc_l_tmp_optional_record_field_project_n438 == NULL)
        {
          abort();
        }
        hxc_caxecraft_app_EditorTestPlayRuntime_stop(hxc_l_tmp_optional_record_field_project_n438);
        hxc_l_gc_roots[263] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_runtime : NULL;
        hxc_l_gc_roots[264] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
        hxc_l_gc_roots[265] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
        hxc_l_gc_roots[266] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
        hxc_l_gc_roots[267] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
        hxc_optional_8b5f84c1_destroy(&hxc_l_activeEditorTestPlay);
        hxc_l_activeEditorTestPlay = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false };
        struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n439 = hxc_l_levelProblems;
        if (hxc_l_tmp_load_result_n439 == NULL)
        {
          abort();
        }
        hxc_caxecraft_app_LevelProblemBoard_clear(hxc_l_tmp_load_result_n439);
        struct hxc_caxecraft_app_ShortSigns *hxc_l_tmp_load_result_n440 = hxc_l_shortSigns;
        if (hxc_l_tmp_load_result_n440 == NULL)
        {
          abort();
        }
        hxc_caxecraft_app_ShortSigns_clear(hxc_l_tmp_load_result_n440);
        struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n441 = hxc_l_editorScreen;
        hxc_l_gc_roots[268] = (const void *)hxc_l_tmp_load_result_n441;
        struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_tmp_load_result_n442 = hxc_l_ruleFailure;
        hxc_caxecraft_app_CaxecraftApp_finishEditorScreenTest(hxc_l_tmp_load_result_n441, true, hxc_l_tmp_load_result_n442, hxc_l_levelFault);
        enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n445 = hxc_caxecraft_app_AppScreen_finishEditorTestPlay(hxc_l_screen);
        hxc_l_screen = hxc_l_tmp_call_result_n445;
        struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_tmp_load_result_n446 = hxc_l_run_h7aa4c383db08;
        hxc_l_gc_roots[269] = hxc_l_tmp_load_result_n446.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n446.hxc_value.hxc_runtime : NULL;
        hxc_l_gc_roots[270] = hxc_l_tmp_load_result_n446.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n446.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
        hxc_l_gc_roots[271] = hxc_l_tmp_load_result_n446.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n446.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
        hxc_l_gc_roots[272] = hxc_l_tmp_load_result_n446.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n446.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
        hxc_l_gc_roots[273] = hxc_l_tmp_load_result_n446.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n446.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
        if (!hxc_l_tmp_load_result_n446.hxc_has_value)
        {
          abort();
        }
        hxc_l_gc_roots[274] = (const void *)hxc_l_tmp_load_result_n446.hxc_value.hxc_runtime;
        hxc_l_gc_roots[275] = (const void *)hxc_l_tmp_load_result_n446.hxc_value.hxc_snapshot.hxc_campaignLevel;
        hxc_l_gc_roots[276] = (const void *)hxc_l_tmp_load_result_n446.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel;
        hxc_l_gc_roots[277] = (const void *)hxc_l_tmp_load_result_n446.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal;
        hxc_l_gc_roots[278] = (const void *)hxc_l_tmp_load_result_n446.hxc_value.hxc_snapshot.hxc_preparedPortal;
        hxc_l_gc_roots[279] = (const void *)hxc_l_tmp_load_result_n446.hxc_value.hxc_snapshot.hxc_campaignLevel;
        hxc_l_gc_roots[280] = (const void *)hxc_l_tmp_load_result_n446.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel;
        hxc_l_gc_roots[281] = (const void *)hxc_l_tmp_load_result_n446.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal;
        hxc_l_gc_roots[282] = (const void *)hxc_l_tmp_load_result_n446.hxc_value.hxc_snapshot.hxc_preparedPortal;
        hxc_l_saved = hxc_l_tmp_load_result_n446.hxc_value.hxc_snapshot;
        if (hxc_record_24da062d_retain(&hxc_l_saved) != HXC_STATUS_OK)
        {
          abort();
        }
        struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owner_n215 = hxc_l_saved.hxc_inventory;
        if (hxc_record_87f21908_retain(&hxc_l_tmp_record_assignment_replacement_owner_n215) != HXC_STATUS_OK)
        {
          abort();
        }
        struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owned_load_result_n450 = hxc_l_tmp_record_assignment_replacement_owner_n215;
        hxc_record_87f21908_destroy(&hxc_l_inventory);
        hxc_l_inventory = hxc_l_tmp_record_assignment_replacement_owned_load_result_n450;
        hxc_l_conversation = hxc_l_saved.hxc_conversation;
        hxc_string hxc_l_tmp_string_assignment_replacement_owner_n216 = hxc_l_saved.hxc_activeDialogue;
        if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n216) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n453 = hxc_l_tmp_string_assignment_replacement_owner_n216;
        if (hxc_string_release(&hxc_l_activeDialogue) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_activeDialogue = hxc_l_tmp_string_assignment_replacement_owned_load_result_n453;
        struct hxc_array_ref *hxc_l_tmp_array_local_assignment_replacement_owner_n217 = hxc_l_saved.hxc_waitingTalks;
        if (hxc_array_ref_retain(hxc_l_tmp_array_local_assignment_replacement_owner_n217) != HXC_STATUS_OK)
        {
          abort();
        }
        struct hxc_array_ref *hxc_l_tmp_array_local_assignment_replacement_owned_load_result_n455 = hxc_l_tmp_array_local_assignment_replacement_owner_n217;
        if (hxc_array_ref_release(hxc_l_waitingTalks) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_waitingTalks = hxc_l_tmp_array_local_assignment_replacement_owned_load_result_n455;
        hxc_string hxc_l_tmp_string_assignment_replacement_owner_n218 = hxc_l_saved.hxc_latestJournalId;
        if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n218) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n457 = hxc_l_tmp_string_assignment_replacement_owner_n218;
        if (hxc_string_release(&hxc_l_latestJournalId) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_latestJournalId = hxc_l_tmp_string_assignment_replacement_owned_load_result_n457;
        hxc_string hxc_l_tmp_string_assignment_replacement_owner_n219 = hxc_l_saved.hxc_currentObjectiveId;
        if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n219) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n459 = hxc_l_tmp_string_assignment_replacement_owner_n219;
        if (hxc_string_release(&hxc_l_currentObjectiveId) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_currentObjectiveId = hxc_l_tmp_string_assignment_replacement_owned_load_result_n459;
        hxc_l_availableInteractionPrompt = hxc_l_saved.hxc_availableInteractionPrompt;
        struct hxc_array_ref *hxc_l_tmp_array_local_assignment_replacement_owner_n220 = hxc_l_saved.hxc_enemies;
        if (hxc_array_ref_retain(hxc_l_tmp_array_local_assignment_replacement_owner_n220) != HXC_STATUS_OK)
        {
          abort();
        }
        struct hxc_array_ref *hxc_l_tmp_array_local_assignment_replacement_owned_load_result_n462 = hxc_l_tmp_array_local_assignment_replacement_owner_n220;
        if (hxc_array_ref_release(hxc_l_enemies) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_enemies = hxc_l_tmp_array_local_assignment_replacement_owned_load_result_n462;
        hxc_l_swordCombat = hxc_l_saved.hxc_swordCombat;
        struct hxc_array_ref *hxc_l_tmp_array_local_assignment_replacement_owner_n221 = hxc_l_saved.hxc_itemDrops;
        if (hxc_array_ref_retain(hxc_l_tmp_array_local_assignment_replacement_owner_n221) != HXC_STATUS_OK)
        {
          abort();
        }
        struct hxc_array_ref *hxc_l_tmp_array_local_assignment_replacement_owned_load_result_n465 = hxc_l_tmp_array_local_assignment_replacement_owner_n221;
        if (hxc_array_ref_release(hxc_l_itemDrops) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_itemDrops = hxc_l_tmp_array_local_assignment_replacement_owned_load_result_n465;
        hxc_l_cameraWaterBlend = hxc_l_saved.hxc_cameraWaterBlend;
        hxc_l_cameraMode = hxc_l_saved.hxc_cameraMode;
        hxc_l_lookX = hxc_l_saved.hxc_lookX;
        hxc_l_lookY = hxc_l_saved.hxc_lookY;
        hxc_l_lookZ = hxc_l_saved.hxc_lookZ;
        hxc_l_accumulator = hxc_l_saved.hxc_accumulator;
        hxc_l_motionHistory = hxc_l_saved.hxc_motionHistory;
        hxc_l_jumpQueued = hxc_l_saved.hxc_jumpQueued;
        hxc_l_swordQueued = hxc_l_saved.hxc_swordQueued;
        hxc_l_placementBlockedFrames = hxc_l_saved.hxc_placementBlockedFrames;
        hxc_l_placementAboveLevel = hxc_l_saved.hxc_placementAboveLevel;
        hxc_l_strikeHitFrames = hxc_l_saved.hxc_strikeHitFrames;
        hxc_l_enemyDefeatedFrames = hxc_l_saved.hxc_enemyDefeatedFrames;
        hxc_l_pickupFrames = hxc_l_saved.hxc_pickupFrames;
        hxc_l_pickupAmount = hxc_l_saved.hxc_pickupAmount;
        hxc_l_inventoryFullFrames = hxc_l_saved.hxc_inventoryFullFrames;
        hxc_l_inventoryFullReason = hxc_l_saved.hxc_inventoryFullReason;
        hxc_l_recoveryFeedback = hxc_l_saved.hxc_recoveryFeedback;
        hxc_l_recoveryFeedbackFrames = hxc_l_saved.hxc_recoveryFeedbackFrames;
        hxc_l_aquaticEquipmentFrames = hxc_l_saved.hxc_aquaticEquipmentFrames;
        hxc_l_gc_roots[283] = (const void *)hxc_l_saved.hxc_campaignLevel;
        hxc_l_campaignLevel = hxc_l_saved.hxc_campaignLevel;
        hxc_l_gc_roots[284] = (const void *)hxc_l_saved.hxc_pendingCampaignLevel;
        hxc_l_pendingCampaignLevel = hxc_l_saved.hxc_pendingCampaignLevel;
        hxc_l_gc_roots[285] = (const void *)hxc_l_saved.hxc_pendingCampaignPortal;
        hxc_l_pendingCampaignPortal = hxc_l_saved.hxc_pendingCampaignPortal;
        hxc_string hxc_l_tmp_string_assignment_replacement_owner_n222 = hxc_l_saved.hxc_pendingCampaignLabel;
        if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n222) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n490 = hxc_l_tmp_string_assignment_replacement_owner_n222;
        if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_pendingCampaignLabel = hxc_l_tmp_string_assignment_replacement_owned_load_result_n490;
        hxc_l_loadingFramePresented = hxc_l_saved.hxc_loadingFramePresented;
        hxc_string hxc_l_tmp_string_assignment_replacement_owner_n223 = hxc_l_saved.hxc_levelLabel;
        if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n223) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n493 = hxc_l_tmp_string_assignment_replacement_owner_n223;
        if (hxc_string_release(&hxc_l_levelLabel) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_levelLabel = hxc_l_tmp_string_assignment_replacement_owned_load_result_n493;
        hxc_l_selectedCampaignLevelIndex = hxc_l_saved.hxc_selectedCampaignLevelIndex;
        hxc_l_gc_roots[286] = (const void *)hxc_l_saved.hxc_preparedPortal;
        hxc_l_preparedPortal = hxc_l_saved.hxc_preparedPortal;
        if (hxc_l_self == NULL)
        {
          abort();
        }
        struct hxc_caxecraft_app_TerrainRenderer *hxc_l_tmp_owned_class_field_address_n496 = &(*hxc_l_self).hxc_terrainRenderer;
        struct hxc_caxecraft_app_TerrainChunkCache *hxc_l_tmp_owned_class_field_address_n497 = &(*hxc_l_tmp_owned_class_field_address_n496).hxc_cache;
        hxc_caxecraft_app_TerrainChunkCache_invalidateAll(hxc_l_tmp_owned_class_field_address_n497);
        if (hxc_l_self == NULL)
        {
          abort();
        }
        struct hxc_caxecraft_input_NavigationRepeater *hxc_l_tmp_owned_class_field_address_n498 = &(*hxc_l_self).hxc_editorNavigation;
        hxc_caxecraft_input_NavigationRepeater_release(hxc_l_tmp_owned_class_field_address_n498);
        EnableCursor();
        hxc_record_24da062d_destroy(&hxc_l_saved);
        hxc_optional_6514a383_destroy(&hxc_l_ruleFailure);
      }
      hxc_l_levelFault = false;
      BeginDrawing();
      ClearBackground((struct Color){ .r = 126, .g = 190, .b = 201, .a = 255 });
      EndDrawing();
      hxc_l_frameCount = hxc_i32_add_wrapping(hxc_l_frameCount, 1);
      hxc_optional_8b5f84c1_destroy(&hxc_l_run_h7aa4c383db08);
      hxc_record_afcab840_destroy(&hxc_l_initialView);
    }
    hxc_l_gc_roots[142] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_runtime : NULL;
    hxc_l_gc_roots[143] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
    hxc_l_gc_roots[144] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
    hxc_l_gc_roots[145] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
    hxc_l_gc_roots[146] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
    hxc_l_unfinishedEditorTestPlay = hxc_l_activeEditorTestPlay;
    if (hxc_optional_8b5f84c1_retain(&hxc_l_unfinishedEditorTestPlay) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[147] = hxc_l_unfinishedEditorTestPlay.hxc_has_value ? (const void *)hxc_l_unfinishedEditorTestPlay.hxc_value.hxc_runtime : NULL;
    hxc_l_gc_roots[148] = hxc_l_unfinishedEditorTestPlay.hxc_has_value ? (const void *)hxc_l_unfinishedEditorTestPlay.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
    hxc_l_gc_roots[149] = hxc_l_unfinishedEditorTestPlay.hxc_has_value ? (const void *)hxc_l_unfinishedEditorTestPlay.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
    hxc_l_gc_roots[150] = hxc_l_unfinishedEditorTestPlay.hxc_has_value ? (const void *)hxc_l_unfinishedEditorTestPlay.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
    hxc_l_gc_roots[151] = hxc_l_unfinishedEditorTestPlay.hxc_has_value ? (const void *)hxc_l_unfinishedEditorTestPlay.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
    if (hxc_l_unfinishedEditorTestPlay.hxc_has_value)
    {
      struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_tmp_load_result_n2976 = hxc_l_unfinishedEditorTestPlay;
      hxc_l_gc_roots[855] = hxc_l_tmp_load_result_n2976.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n2976.hxc_value.hxc_runtime : NULL;
      hxc_l_gc_roots[856] = hxc_l_tmp_load_result_n2976.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n2976.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
      hxc_l_gc_roots[857] = hxc_l_tmp_load_result_n2976.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n2976.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
      hxc_l_gc_roots[858] = hxc_l_tmp_load_result_n2976.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n2976.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
      hxc_l_gc_roots[859] = hxc_l_tmp_load_result_n2976.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n2976.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
      if (!hxc_l_tmp_load_result_n2976.hxc_has_value)
      {
        abort();
      }
      hxc_l_gc_roots[860] = (const void *)hxc_l_tmp_load_result_n2976.hxc_value.hxc_runtime;
      hxc_l_gc_roots[861] = (const void *)hxc_l_tmp_load_result_n2976.hxc_value.hxc_snapshot.hxc_campaignLevel;
      hxc_l_gc_roots[862] = (const void *)hxc_l_tmp_load_result_n2976.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel;
      hxc_l_gc_roots[863] = (const void *)hxc_l_tmp_load_result_n2976.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal;
      hxc_l_gc_roots[864] = (const void *)hxc_l_tmp_load_result_n2976.hxc_value.hxc_snapshot.hxc_preparedPortal;
      struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_optional_record_field_project_n2978 = hxc_l_tmp_load_result_n2976.hxc_value.hxc_runtime;
      hxc_l_gc_roots[865] = (const void *)hxc_l_tmp_optional_record_field_project_n2978;
      if (hxc_l_tmp_optional_record_field_project_n2978 == NULL)
      {
        abort();
      }
      hxc_caxecraft_app_EditorTestPlayRuntime_stop(hxc_l_tmp_optional_record_field_project_n2978);
      hxc_l_gc_roots[866] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_runtime : NULL;
      hxc_l_gc_roots[867] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
      hxc_l_gc_roots[868] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
      hxc_l_gc_roots[869] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
      hxc_l_gc_roots[870] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
      hxc_optional_8b5f84c1_destroy(&hxc_l_activeEditorTestPlay);
      hxc_l_activeEditorTestPlay = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false };
      struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n2979 = hxc_l_editorScreen;
      hxc_l_gc_roots[871] = (const void *)hxc_l_tmp_load_result_n2979;
      hxc_l_tmp_static_call_argument_2_owner_n821 = (struct hxc_optional_caxecraft_scenario_FlowFailure){ .hxc_has_value = false };
      hxc_caxecraft_app_CaxecraftApp_finishEditorScreenTest(hxc_l_tmp_load_result_n2979, false, hxc_l_tmp_static_call_argument_2_owner_n821, false);
      hxc_optional_6514a383_destroy(&hxc_l_tmp_static_call_argument_2_owner_n821);
    }
    EnableCursor();
    struct hxc_caxecraft_audio_GameAudio *hxc_l_tmp_load_result_n2981 = hxc_l_audio;
    hxc_l_gc_roots[872] = (const void *)hxc_l_tmp_load_result_n2981;
    if (hxc_l_tmp_load_result_n2981 == NULL)
    {
      abort();
    }
    hxc_caxecraft_audio_GameAudio_close(hxc_l_tmp_load_result_n2981);
    struct hxc_caxecraft_app_RuntimeVoxelModelCatalog *hxc_l_tmp_load_result_n2982 = hxc_l_runtimeModels;
    hxc_l_gc_roots[873] = (const void *)hxc_l_tmp_load_result_n2982;
    if (hxc_l_tmp_load_result_n2982 == NULL)
    {
      abort();
    }
    hxc_caxecraft_app_RuntimeVoxelModelCatalog_unload(hxc_l_tmp_load_result_n2982);
    struct hxc_caxecraft_app_RuntimeTextureAtlasCatalog *hxc_l_tmp_load_result_n2983 = hxc_l_runtimeTextures;
    hxc_l_gc_roots[874] = (const void *)hxc_l_tmp_load_result_n2983;
    if (hxc_l_tmp_load_result_n2983 == NULL)
    {
      abort();
    }
    hxc_caxecraft_app_RuntimeTextureAtlasCatalog_unload(hxc_l_tmp_load_result_n2983);
    if (hxc_l_adventureTerrainTextureReady)
    {
      UnloadTexture(hxc_l_adventureTerrainTexture);
    }
    if (hxc_l_terrainTextureReady)
    {
      UnloadTexture(hxc_l_terrainTexture);
    }
    if (hxc_l_entityTextureReady)
    {
      UnloadTexture(hxc_l_entityTexture);
    }
    if (hxc_l_adventureItemTextureReady)
    {
      UnloadTexture(hxc_l_adventureItemTexture);
    }
    if (hxc_l_itemTextureReady)
    {
      UnloadTexture(hxc_l_itemTexture);
    }
    if (hxc_l_hudTextureReady)
    {
      UnloadTexture(hxc_l_hudTexture);
    }
    if (hxc_l_wordmarkTextureReady)
    {
      UnloadTexture(hxc_l_wordmarkTexture);
    }
    if (hxc_l_titleTextureReady)
    {
      UnloadTexture(hxc_l_titleTexture);
    }
    struct hxc_caxecraft_app_UiText *hxc_l_tmp_load_result_n3000 = hxc_l_ui;
    hxc_l_gc_roots[875] = (const void *)hxc_l_tmp_load_result_n3000;
    if (hxc_l_tmp_load_result_n3000 == NULL)
    {
      abort();
    }
    hxc_caxecraft_app_UiText_unload(hxc_l_tmp_load_result_n3000);
    CloseWindow();
    hxc_optional_8b5f84c1_destroy(&hxc_l_unfinishedEditorTestPlay);
    if (hxc_string_release(&hxc_l_tmp_object_storage_n151.hxc_answer) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_optional_ec65b701_destroy(&hxc_l_tmp_object_storage_n149.hxc_shown);
    hxc_record_c4001759_destroy(&hxc_l_adventureStart);
    hxc_record_c4001759_destroy(&hxc_l_presentStart);
    hxc_record_afcab840_destroy(&hxc_l_tmp_static_call_argument_0_owner_n102);
    if (hxc_array_ref_release(hxc_l_itemDrops) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_ref_release(hxc_l_enemies) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_enum_e13ea882_destroy(&hxc_l_tmp_static_call_argument_0_owner_n97);
    if (hxc_string_release(&hxc_l_currentObjectiveId) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_latestJournalId) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_ref_release(hxc_l_waitingTalks) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_activeDialogue) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_record_87f21908_destroy(&hxc_l_inventory);
    if (hxc_array_ref_release(hxc_l_tmp_object_storage_n86.hxc_stateStartTicks) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_ref_release(hxc_l_tmp_object_storage_n86.hxc_stateIds) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_ref_release(hxc_l_tmp_object_storage_n86.hxc_objectIds) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_record_afcab840_destroy(&hxc_l_initialPresentation);
    if (hxc_array_ref_release(hxc_l_initialEnemies) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_ref_release(hxc_l_initialActorPhases) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_record_f6127605_destroy(&hxc_l_receipt);
    if (hxc_string_release(&hxc_l_levelLabel) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_enum_4b68fff2_destroy(&hxc_l_g_h9bff203efd84);
    if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_optional_8b5f84c1_destroy(&hxc_l_activeEditorTestPlay);
    hxc_record_f6127605_destroy(&hxc_l_tmp_record_field_logicalPath_receiver_owner_n16);
    hxc_enum_fcb4401b_destroy(&hxc_l_g_h14daa0fd57c5);
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return;
  }
  if (hxc_l_adventureTerrainTextureReady)
  {
    UnloadTexture(hxc_l_adventureTerrainTexture);
  }
  if (hxc_l_terrainTextureReady)
  {
    UnloadTexture(hxc_l_terrainTexture);
  }
  if (hxc_l_entityTextureReady)
  {
    UnloadTexture(hxc_l_entityTexture);
  }
  if (hxc_l_adventureItemTextureReady)
  {
    UnloadTexture(hxc_l_adventureItemTexture);
  }
  if (hxc_l_itemTextureReady)
  {
    UnloadTexture(hxc_l_itemTexture);
  }
  if (hxc_l_hudTextureReady)
  {
    UnloadTexture(hxc_l_hudTexture);
  }
  if (hxc_l_wordmarkTextureReady)
  {
    UnloadTexture(hxc_l_wordmarkTexture);
  }
  if (hxc_l_titleTextureReady)
  {
    UnloadTexture(hxc_l_titleTexture);
  }
  struct hxc_caxecraft_app_UiText *hxc_l_tmp_load_result_n207 = hxc_l_ui;
  hxc_l_gc_roots[117] = (const void *)hxc_l_tmp_load_result_n207;
  if (hxc_l_tmp_load_result_n207 == NULL)
  {
    abort();
  }
  hxc_caxecraft_app_UiText_unload(hxc_l_tmp_load_result_n207);
  CloseWindow();
  hxc_record_afcab840_destroy(&hxc_l_initialPresentation);
  if (hxc_array_ref_release(hxc_l_initialEnemies) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_array_ref_release(hxc_l_initialActorPhases) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_record_f6127605_destroy(&hxc_l_receipt);
  if (hxc_string_release(&hxc_l_levelLabel) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_enum_4b68fff2_destroy(&hxc_l_g_h9bff203efd84);
  if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_optional_8b5f84c1_destroy(&hxc_l_activeEditorTestPlay);
  hxc_record_f6127605_destroy(&hxc_l_tmp_record_field_logicalPath_receiver_owner_n16);
  hxc_enum_fcb4401b_destroy(&hxc_l_g_h14daa0fd57c5);
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return;
}
