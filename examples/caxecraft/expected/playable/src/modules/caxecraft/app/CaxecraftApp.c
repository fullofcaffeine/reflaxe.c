#include "hxc/program.h"

void hxc_compiler_constructor_caxecraft_app_CaxecraftApp(struct hxc_caxecraft_app_CaxecraftApp *hxc_l_self)
{
  struct hxc_caxecraft_app_WaterRenderer *hxc_l_tmp_owned_class_field_address_n0 = &(*hxc_l_self).hxc_portalWaterRenderer;
  hxc_compiler_constructor_caxecraft_app_WaterRenderer(hxc_l_tmp_owned_class_field_address_n0);
  struct hxc_caxecraft_app_WaterRenderer *hxc_l_tmp_owned_class_field_address_n1 = &(*hxc_l_self).hxc_waterRenderer;
  hxc_compiler_constructor_caxecraft_app_WaterRenderer(hxc_l_tmp_owned_class_field_address_n1);
  struct hxc_caxecraft_app_DistantHorizonRenderer *hxc_l_tmp_owned_class_field_address_n2 = &(*hxc_l_self).hxc_distantHorizonRenderer;
  hxc_compiler_constructor_caxecraft_app_DistantHorizonRenderer(hxc_l_tmp_owned_class_field_address_n2);
  struct hxc_caxecraft_app_TerrainRenderer *hxc_l_tmp_owned_class_field_address_n3 = &(*hxc_l_self).hxc_portalTerrainRenderer;
  hxc_compiler_constructor_caxecraft_app_TerrainRenderer(hxc_l_tmp_owned_class_field_address_n3);
  struct hxc_caxecraft_app_TerrainRenderer *hxc_l_tmp_owned_class_field_address_n4 = &(*hxc_l_self).hxc_terrainRenderer;
  hxc_compiler_constructor_caxecraft_app_TerrainRenderer(hxc_l_tmp_owned_class_field_address_n4);
  struct hxc_caxecraft_input_NavigationRepeater *hxc_l_tmp_owned_class_field_address_n5 = &(*hxc_l_self).hxc_editorNavigation;
  hxc_compiler_constructor_caxecraft_input_NavigationRepeater(hxc_l_tmp_owned_class_field_address_n5);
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

void hxc_caxecraft_app_CaxecraftApp_drawActionNotice(struct hxc_caxecraft_app_UiText *hxc_l_ui, struct hxc_caxecraft_app_HudView hxc_l_view_h34a070edbdba, struct hxc_caxecraft_app_HudLayout hxc_l_layout, struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_uiCatalog, int32_t hxc_l_locale, struct Color hxc_l_color)
{
  const void *volatile hxc_l_gc_roots[22] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_ui;
  hxc_l_gc_roots[1] = (const void *)hxc_l_view_h34a070edbdba.hxc_presentation;
  hxc_l_gc_roots[2] = (const void *)hxc_l_uiCatalog;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 22, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n10 = { 0 };
  hxc_string hxc_l_value1_hfa792516fa19 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n15 = { 0 };
  hxc_string hxc_l_value1_hd75c4880ebde = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n19 = { 0 };
  hxc_string hxc_l_value1_hcfd7f12219b2 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n23 = { 0 };
  hxc_string hxc_l_value1_hcf08d022780d = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n27 = { 0 };
  hxc_string hxc_l_value1_hdcdd4f0e65a7 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n31 = { 0 };
  hxc_string hxc_l_value1_h25210d7d1ad6 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n36 = { 0 };
  hxc_string hxc_l_value1_hfe1d63d441df = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n40 = { 0 };
  hxc_string hxc_l_value1_h363ad8a63569 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n44 = { 0 };
  hxc_string hxc_l_value1_h59f8d8a61439 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n50 = { 0 };
  hxc_string hxc_l_tmp_string_concat_left_owner_n51 = { 0 };
  hxc_string hxc_l_tmp_static_call_argument_1_owner_n52 = { 0 };
  hxc_string hxc_l_value = (hxc_string){ (const uint8_t *)"", 0, true, NULL };
  if (hxc_string_retain(hxc_l_value) != HXC_STATUS_OK)
  {
    abort();
  }
  struct Color hxc_l_noticeColor = hxc_l_color;
  struct hxc_caxecraft_app_HudFeedbackView hxc_l_feedback = hxc_l_view_h34a070edbdba.hxc_feedback;
  if (hxc_record_e3c01207_retain(&hxc_l_feedback) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_answerSign = hxc_l_feedback.hxc_answerSign;
  if (hxc_string_retain(hxc_l_answerSign) != HXC_STATUS_OK)
  {
    abort();
  }
  if (!hxc_l_view_h34a070edbdba.hxc_pointerCaptured)
  {
    if (hxc_l_uiCatalog == NULL)
    {
      abort();
    }
    hxc_string hxc_l_tmp_call_result_n4 = hxc_caxecraft_input_ControlPrompts_capturePromptMessage(hxc_l_view_h34a070edbdba.hxc_promptDevice);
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
        hxc_l_gc_roots[3] = (const void *)hxc_l_view_h34a070edbdba.hxc_presentation;
        struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_view_hd45cdb8b2a20 = hxc_l_view_h34a070edbdba.hxc_presentation;
        hxc_string hxc_l_tmp_call_result_n13 = hxc_caxecraft_app_GameplayMessage_gameplayMessageId(3);
        hxc_l_value1_hfa792516fa19 = hxc_l_tmp_call_result_n13;
        hxc_string hxc_l_value2_hedfb72761f63 = { 0 };
        switch (hxc_l_locale) {
          case 0:
            {
              hxc_l_value2_hedfb72761f63 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
              if (hxc_string_retain(hxc_l_value2_hedfb72761f63) != HXC_STATUS_OK)
              {
                abort();
              }
              break;
            }
          case 1:
            {
              hxc_l_value2_hedfb72761f63 = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
              if (hxc_string_retain(hxc_l_value2_hedfb72761f63) != HXC_STATUS_OK)
              {
                abort();
              }
              break;
            }
          default:
            {
              hxc_l_value2_hedfb72761f63 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
              if (hxc_string_retain(hxc_l_value2_hedfb72761f63) != HXC_STATUS_OK)
              {
                abort();
              }
              break;
            }
        }
        hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n14 = hxc_l_value2_hedfb72761f63;
        hxc_l_tmp_managed_flow_owner_n15 = hxc_l_tmp_managed_flow_carrier_move_result_n14;
        struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n15 = hxc_l_view_hd45cdb8b2a20;
        hxc_l_gc_roots[4] = (const void *)hxc_l_tmp_load_result_n15;
        if (hxc_l_tmp_load_result_n15 == NULL)
        {
          abort();
        }
        hxc_string hxc_l_tmp_load_result_n16 = hxc_l_value1_hfa792516fa19;
        hxc_string hxc_l_tmp_instance_call_result_n18 = hxc_caxecraft_content_RuntimeLevelPresentation_message(hxc_l_tmp_load_result_n15, hxc_l_tmp_load_result_n16, hxc_l_tmp_managed_flow_owner_n15);
        if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_value = hxc_l_tmp_instance_call_result_n18;
        hxc_l_noticeColor = (struct Color){ .r = 238, .g = 113, .b = 78, .a = 255 };
        if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n15) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_value1_hfa792516fa19) != HXC_STATUS_OK)
        {
          abort();
        }
      }
      else
      {
        if (hxc_l_feedback.hxc_inventoryFullReason == 2)
        {
          hxc_l_gc_roots[5] = (const void *)hxc_l_view_h34a070edbdba.hxc_presentation;
          struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_view_h28b420a7a077 = hxc_l_view_h34a070edbdba.hxc_presentation;
          hxc_string hxc_l_tmp_call_result_n22 = hxc_caxecraft_app_GameplayMessage_gameplayMessageId(4);
          hxc_l_value1_hd75c4880ebde = hxc_l_tmp_call_result_n22;
          hxc_string hxc_l_value2_h370c1e2aa256 = { 0 };
          switch (hxc_l_locale) {
            case 0:
              {
                hxc_l_value2_h370c1e2aa256 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                if (hxc_string_retain(hxc_l_value2_h370c1e2aa256) != HXC_STATUS_OK)
                {
                  abort();
                }
                break;
              }
            case 1:
              {
                hxc_l_value2_h370c1e2aa256 = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                if (hxc_string_retain(hxc_l_value2_h370c1e2aa256) != HXC_STATUS_OK)
                {
                  abort();
                }
                break;
              }
            default:
              {
                hxc_l_value2_h370c1e2aa256 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                if (hxc_string_retain(hxc_l_value2_h370c1e2aa256) != HXC_STATUS_OK)
                {
                  abort();
                }
                break;
              }
          }
          hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n23 = hxc_l_value2_h370c1e2aa256;
          hxc_l_tmp_managed_flow_owner_n19 = hxc_l_tmp_managed_flow_carrier_move_result_n23;
          struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n24 = hxc_l_view_h28b420a7a077;
          hxc_l_gc_roots[6] = (const void *)hxc_l_tmp_load_result_n24;
          if (hxc_l_tmp_load_result_n24 == NULL)
          {
            abort();
          }
          hxc_string hxc_l_tmp_load_result_n25 = hxc_l_value1_hd75c4880ebde;
          hxc_string hxc_l_tmp_instance_call_result_n27 = hxc_caxecraft_content_RuntimeLevelPresentation_message(hxc_l_tmp_load_result_n24, hxc_l_tmp_load_result_n25, hxc_l_tmp_managed_flow_owner_n19);
          if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_l_value = hxc_l_tmp_instance_call_result_n27;
          hxc_l_noticeColor = (struct Color){ .r = 238, .g = 113, .b = 78, .a = 255 };
          if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n19) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_value1_hd75c4880ebde) != HXC_STATUS_OK)
          {
            abort();
          }
        }
        else
        {
          if (hxc_l_feedback.hxc_inventoryFullReason == 3)
          {
            hxc_l_gc_roots[7] = (const void *)hxc_l_view_h34a070edbdba.hxc_presentation;
            struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_view_h9102dfd865a5 = hxc_l_view_h34a070edbdba.hxc_presentation;
            hxc_string hxc_l_tmp_call_result_n31 = hxc_caxecraft_app_GameplayMessage_gameplayMessageId(17);
            hxc_l_value1_hcfd7f12219b2 = hxc_l_tmp_call_result_n31;
            hxc_string hxc_l_value2_hdd815ccbf1e2 = { 0 };
            switch (hxc_l_locale) {
              case 0:
                {
                  hxc_l_value2_hdd815ccbf1e2 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                  if (hxc_string_retain(hxc_l_value2_hdd815ccbf1e2) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  break;
                }
              case 1:
                {
                  hxc_l_value2_hdd815ccbf1e2 = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                  if (hxc_string_retain(hxc_l_value2_hdd815ccbf1e2) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  break;
                }
              default:
                {
                  hxc_l_value2_hdd815ccbf1e2 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                  if (hxc_string_retain(hxc_l_value2_hdd815ccbf1e2) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  break;
                }
            }
            hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n32 = hxc_l_value2_hdd815ccbf1e2;
            hxc_l_tmp_managed_flow_owner_n23 = hxc_l_tmp_managed_flow_carrier_move_result_n32;
            struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n33 = hxc_l_view_h9102dfd865a5;
            hxc_l_gc_roots[8] = (const void *)hxc_l_tmp_load_result_n33;
            if (hxc_l_tmp_load_result_n33 == NULL)
            {
              abort();
            }
            hxc_string hxc_l_tmp_load_result_n34 = hxc_l_value1_hcfd7f12219b2;
            hxc_string hxc_l_tmp_instance_call_result_n36 = hxc_caxecraft_content_RuntimeLevelPresentation_message(hxc_l_tmp_load_result_n33, hxc_l_tmp_load_result_n34, hxc_l_tmp_managed_flow_owner_n23);
            if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_value = hxc_l_tmp_instance_call_result_n36;
            hxc_l_noticeColor = (struct Color){ .r = 238, .g = 113, .b = 78, .a = 255 };
            if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n23) != HXC_STATUS_OK)
            {
              abort();
            }
            if (hxc_string_release(&hxc_l_value1_hcfd7f12219b2) != HXC_STATUS_OK)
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
              hxc_string hxc_l_tmp_instance_call_result_n39 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_locale, (hxc_string){ (const uint8_t *)"place_blocked", 13, true, NULL });
              if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_l_value = hxc_l_tmp_instance_call_result_n39;
            }
            else
            {
              if (hxc_l_feedback.hxc_enemyDefeated)
              {
                hxc_l_gc_roots[9] = (const void *)hxc_l_view_h34a070edbdba.hxc_presentation;
                struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_view_ha20f2052c2ce = hxc_l_view_h34a070edbdba.hxc_presentation;
                hxc_string hxc_l_tmp_call_result_n42 = hxc_caxecraft_app_GameplayMessage_gameplayMessageId(8);
                hxc_l_value1_hcf08d022780d = hxc_l_tmp_call_result_n42;
                hxc_string hxc_l_value2_ha156f3a1d6ae = { 0 };
                switch (hxc_l_locale) {
                  case 0:
                    {
                      hxc_l_value2_ha156f3a1d6ae = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                      if (hxc_string_retain(hxc_l_value2_ha156f3a1d6ae) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      break;
                    }
                  case 1:
                    {
                      hxc_l_value2_ha156f3a1d6ae = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                      if (hxc_string_retain(hxc_l_value2_ha156f3a1d6ae) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      break;
                    }
                  default:
                    {
                      hxc_l_value2_ha156f3a1d6ae = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                      if (hxc_string_retain(hxc_l_value2_ha156f3a1d6ae) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      break;
                    }
                }
                hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n43 = hxc_l_value2_ha156f3a1d6ae;
                hxc_l_tmp_managed_flow_owner_n27 = hxc_l_tmp_managed_flow_carrier_move_result_n43;
                struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n44 = hxc_l_view_ha20f2052c2ce;
                hxc_l_gc_roots[10] = (const void *)hxc_l_tmp_load_result_n44;
                if (hxc_l_tmp_load_result_n44 == NULL)
                {
                  abort();
                }
                hxc_string hxc_l_tmp_load_result_n45 = hxc_l_value1_hcf08d022780d;
                hxc_string hxc_l_tmp_instance_call_result_n47 = hxc_caxecraft_content_RuntimeLevelPresentation_message(hxc_l_tmp_load_result_n44, hxc_l_tmp_load_result_n45, hxc_l_tmp_managed_flow_owner_n27);
                if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_l_value = hxc_l_tmp_instance_call_result_n47;
                if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n27) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_string_release(&hxc_l_value1_hcf08d022780d) != HXC_STATUS_OK)
                {
                  abort();
                }
              }
              else
              {
                if (hxc_l_feedback.hxc_strikeHit)
                {
                  hxc_l_gc_roots[11] = (const void *)hxc_l_view_h34a070edbdba.hxc_presentation;
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_view_h11518671661c = hxc_l_view_h34a070edbdba.hxc_presentation;
                  hxc_string hxc_l_tmp_call_result_n50 = hxc_caxecraft_app_GameplayMessage_gameplayMessageId(5);
                  hxc_l_value1_hdcdd4f0e65a7 = hxc_l_tmp_call_result_n50;
                  hxc_string hxc_l_value2_h7eadccfe4b2f = { 0 };
                  switch (hxc_l_locale) {
                    case 0:
                      {
                        hxc_l_value2_h7eadccfe4b2f = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                        if (hxc_string_retain(hxc_l_value2_h7eadccfe4b2f) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        break;
                      }
                    case 1:
                      {
                        hxc_l_value2_h7eadccfe4b2f = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                        if (hxc_string_retain(hxc_l_value2_h7eadccfe4b2f) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        break;
                      }
                    default:
                      {
                        hxc_l_value2_h7eadccfe4b2f = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                        if (hxc_string_retain(hxc_l_value2_h7eadccfe4b2f) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        break;
                      }
                  }
                  hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n51 = hxc_l_value2_h7eadccfe4b2f;
                  hxc_l_tmp_managed_flow_owner_n31 = hxc_l_tmp_managed_flow_carrier_move_result_n51;
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n52 = hxc_l_view_h11518671661c;
                  hxc_l_gc_roots[12] = (const void *)hxc_l_tmp_load_result_n52;
                  if (hxc_l_tmp_load_result_n52 == NULL)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_load_result_n53 = hxc_l_value1_hdcdd4f0e65a7;
                  hxc_string hxc_l_tmp_instance_call_result_n55 = hxc_caxecraft_content_RuntimeLevelPresentation_message(hxc_l_tmp_load_result_n52, hxc_l_tmp_load_result_n53, hxc_l_tmp_managed_flow_owner_n31);
                  if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_l_value = hxc_l_tmp_instance_call_result_n55;
                  if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n31) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  if (hxc_string_release(&hxc_l_value1_hdcdd4f0e65a7) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                }
                else
                {
                  if (hxc_l_feedback.hxc_pickedUp)
                  {
                    hxc_l_gc_roots[13] = (const void *)hxc_l_view_h34a070edbdba.hxc_presentation;
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_view_h895bba09f29b = hxc_l_view_h34a070edbdba.hxc_presentation;
                    int32_t hxc_l_tmp_record_field_load_result_n58 = hxc_l_feedback.hxc_pickupAmount;
                    int32_t hxc_l_tmp_conditional_result_n34 = 0;
                    if (hxc_l_tmp_record_field_load_result_n58 == 1)
                    {
                      hxc_l_tmp_conditional_result_n34 = 0;
                    }
                    else
                    {
                      hxc_l_tmp_conditional_result_n34 = 1;
                    }
                    hxc_string hxc_l_tmp_call_result_n60 = hxc_caxecraft_app_GameplayMessage_gameplayMessageId(hxc_l_tmp_conditional_result_n34);
                    hxc_l_value1_h25210d7d1ad6 = hxc_l_tmp_call_result_n60;
                    hxc_string hxc_l_value2_hde3d4e0454a8 = { 0 };
                    switch (hxc_l_locale) {
                      case 0:
                        {
                          hxc_l_value2_hde3d4e0454a8 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                          if (hxc_string_retain(hxc_l_value2_hde3d4e0454a8) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          break;
                        }
                      case 1:
                        {
                          hxc_l_value2_hde3d4e0454a8 = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                          if (hxc_string_retain(hxc_l_value2_hde3d4e0454a8) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          break;
                        }
                      default:
                        {
                          hxc_l_value2_hde3d4e0454a8 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                          if (hxc_string_retain(hxc_l_value2_hde3d4e0454a8) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          break;
                        }
                    }
                    hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n61 = hxc_l_value2_hde3d4e0454a8;
                    hxc_l_tmp_managed_flow_owner_n36 = hxc_l_tmp_managed_flow_carrier_move_result_n61;
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n62 = hxc_l_view_h895bba09f29b;
                    hxc_l_gc_roots[14] = (const void *)hxc_l_tmp_load_result_n62;
                    if (hxc_l_tmp_load_result_n62 == NULL)
                    {
                      abort();
                    }
                    hxc_string hxc_l_tmp_load_result_n63 = hxc_l_value1_h25210d7d1ad6;
                    hxc_string hxc_l_tmp_instance_call_result_n65 = hxc_caxecraft_content_RuntimeLevelPresentation_message(hxc_l_tmp_load_result_n62, hxc_l_tmp_load_result_n63, hxc_l_tmp_managed_flow_owner_n36);
                    if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_l_value = hxc_l_tmp_instance_call_result_n65;
                    if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n36) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    if (hxc_string_release(&hxc_l_value1_h25210d7d1ad6) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                  }
                  else
                  {
                    if (hxc_l_feedback.hxc_recoveryVisible)
                    {
                      if (hxc_l_feedback.hxc_recoveryDecision == 1)
                      {
                        hxc_l_gc_roots[15] = (const void *)hxc_l_view_h34a070edbdba.hxc_presentation;
                        struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_view_h2266ed4e91ad = hxc_l_view_h34a070edbdba.hxc_presentation;
                        hxc_string hxc_l_tmp_call_result_n69 = hxc_caxecraft_app_GameplayMessage_gameplayMessageId(2);
                        hxc_l_value1_hfe1d63d441df = hxc_l_tmp_call_result_n69;
                        hxc_string hxc_l_value2_hdaa188dcddbf = { 0 };
                        switch (hxc_l_locale) {
                          case 0:
                            {
                              hxc_l_value2_hdaa188dcddbf = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                              if (hxc_string_retain(hxc_l_value2_hdaa188dcddbf) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              break;
                            }
                          case 1:
                            {
                              hxc_l_value2_hdaa188dcddbf = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                              if (hxc_string_retain(hxc_l_value2_hdaa188dcddbf) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              break;
                            }
                          default:
                            {
                              hxc_l_value2_hdaa188dcddbf = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                              if (hxc_string_retain(hxc_l_value2_hdaa188dcddbf) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              break;
                            }
                        }
                        hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n70 = hxc_l_value2_hdaa188dcddbf;
                        hxc_l_tmp_managed_flow_owner_n40 = hxc_l_tmp_managed_flow_carrier_move_result_n70;
                        struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n71 = hxc_l_view_h2266ed4e91ad;
                        hxc_l_gc_roots[16] = (const void *)hxc_l_tmp_load_result_n71;
                        if (hxc_l_tmp_load_result_n71 == NULL)
                        {
                          abort();
                        }
                        hxc_string hxc_l_tmp_load_result_n72 = hxc_l_value1_hfe1d63d441df;
                        hxc_string hxc_l_tmp_instance_call_result_n74 = hxc_caxecraft_content_RuntimeLevelPresentation_message(hxc_l_tmp_load_result_n71, hxc_l_tmp_load_result_n72, hxc_l_tmp_managed_flow_owner_n40);
                        if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        hxc_l_value = hxc_l_tmp_instance_call_result_n74;
                        if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n40) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        if (hxc_string_release(&hxc_l_value1_hfe1d63d441df) != HXC_STATUS_OK)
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
                          hxc_string hxc_l_tmp_instance_call_result_n76 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_locale, (hxc_string){ (const uint8_t *)"health_full", 11, true, NULL });
                          if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_l_value = hxc_l_tmp_instance_call_result_n76;
                        }
                        else
                        {
                          if (hxc_l_feedback.hxc_recoveryDecision == 3)
                          {
                            hxc_l_gc_roots[17] = (const void *)hxc_l_view_h34a070edbdba.hxc_presentation;
                            struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_view_hc8facf6e2c56 = hxc_l_view_h34a070edbdba.hxc_presentation;
                            hxc_string hxc_l_tmp_call_result_n79 = hxc_caxecraft_app_GameplayMessage_gameplayMessageId(13);
                            hxc_l_value1_h363ad8a63569 = hxc_l_tmp_call_result_n79;
                            hxc_string hxc_l_value2_h07ea07ffecd9 = { 0 };
                            switch (hxc_l_locale) {
                              case 0:
                                {
                                  hxc_l_value2_h07ea07ffecd9 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                                  if (hxc_string_retain(hxc_l_value2_h07ea07ffecd9) != HXC_STATUS_OK)
                                  {
                                    abort();
                                  }
                                  break;
                                }
                              case 1:
                                {
                                  hxc_l_value2_h07ea07ffecd9 = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                                  if (hxc_string_retain(hxc_l_value2_h07ea07ffecd9) != HXC_STATUS_OK)
                                  {
                                    abort();
                                  }
                                  break;
                                }
                              default:
                                {
                                  hxc_l_value2_h07ea07ffecd9 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                                  if (hxc_string_retain(hxc_l_value2_h07ea07ffecd9) != HXC_STATUS_OK)
                                  {
                                    abort();
                                  }
                                  break;
                                }
                            }
                            hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n80 = hxc_l_value2_h07ea07ffecd9;
                            hxc_l_tmp_managed_flow_owner_n44 = hxc_l_tmp_managed_flow_carrier_move_result_n80;
                            struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n81 = hxc_l_view_hc8facf6e2c56;
                            hxc_l_gc_roots[18] = (const void *)hxc_l_tmp_load_result_n81;
                            if (hxc_l_tmp_load_result_n81 == NULL)
                            {
                              abort();
                            }
                            hxc_string hxc_l_tmp_load_result_n82 = hxc_l_value1_h363ad8a63569;
                            hxc_string hxc_l_tmp_instance_call_result_n84 = hxc_caxecraft_content_RuntimeLevelPresentation_message(hxc_l_tmp_load_result_n81, hxc_l_tmp_load_result_n82, hxc_l_tmp_managed_flow_owner_n44);
                            if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            hxc_l_value = hxc_l_tmp_instance_call_result_n84;
                            if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n44) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            if (hxc_string_release(&hxc_l_value1_h363ad8a63569) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                          }
                        }
                      }
                    }
                    else
                    {
                      if (hxc_l_view_h34a070edbdba.hxc_character.hxc_aquaticEquipmentVisible)
                      {
                        if (hxc_l_uiCatalog == NULL)
                        {
                          abort();
                        }
                        hxc_string hxc_l_tmp_instance_call_result_n87 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_locale, (hxc_string){ (const uint8_t *)"aquatic_gear_equipped", 21, true, NULL });
                        if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        hxc_l_value = hxc_l_tmp_instance_call_result_n87;
                      }
                      else
                      {
                        if (hxc_l_view_h34a070edbdba.hxc_interactionPrompt != hxc_caxecraft_app_InteractionPrompt_NoInteractionPrompt)
                        {
                          int32_t hxc_l_tmp_conditional_result_n46 = 0;
                          if (hxc_l_view_h34a070edbdba.hxc_interactionPrompt == hxc_caxecraft_app_InteractionPrompt_TalkInteractionPrompt)
                          {
                            hxc_l_tmp_conditional_result_n46 = 11;
                          }
                          else
                          {
                            hxc_l_tmp_conditional_result_n46 = 12;
                          }
                          int32_t hxc_l_message = hxc_l_tmp_conditional_result_n46;
                          hxc_l_gc_roots[19] = (const void *)hxc_l_view_h34a070edbdba.hxc_presentation;
                          struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_view1 = hxc_l_view_h34a070edbdba.hxc_presentation;
                          hxc_string hxc_l_tmp_call_result_n95 = hxc_caxecraft_app_GameplayMessage_gameplayMessageId(hxc_l_message);
                          hxc_l_value1_h59f8d8a61439 = hxc_l_tmp_call_result_n95;
                          hxc_string hxc_l_value2_he38b3112d98f = { 0 };
                          switch (hxc_l_locale) {
                            case 0:
                              {
                                hxc_l_value2_he38b3112d98f = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                                if (hxc_string_retain(hxc_l_value2_he38b3112d98f) != HXC_STATUS_OK)
                                {
                                  abort();
                                }
                                break;
                              }
                            case 1:
                              {
                                hxc_l_value2_he38b3112d98f = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                                if (hxc_string_retain(hxc_l_value2_he38b3112d98f) != HXC_STATUS_OK)
                                {
                                  abort();
                                }
                                break;
                              }
                            default:
                              {
                                hxc_l_value2_he38b3112d98f = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                                if (hxc_string_retain(hxc_l_value2_he38b3112d98f) != HXC_STATUS_OK)
                                {
                                  abort();
                                }
                                break;
                              }
                          }
                          hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n96 = hxc_l_value2_he38b3112d98f;
                          hxc_l_tmp_managed_flow_owner_n50 = hxc_l_tmp_managed_flow_carrier_move_result_n96;
                          struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n97 = hxc_l_view1;
                          hxc_l_gc_roots[20] = (const void *)hxc_l_tmp_load_result_n97;
                          if (hxc_l_tmp_load_result_n97 == NULL)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_load_result_n98 = hxc_l_value1_h59f8d8a61439;
                          hxc_string hxc_l_tmp_instance_call_result_n100 = hxc_caxecraft_content_RuntimeLevelPresentation_message(hxc_l_tmp_load_result_n97, hxc_l_tmp_load_result_n98, hxc_l_tmp_managed_flow_owner_n50);
                          if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_l_value = hxc_l_tmp_instance_call_result_n100;
                          hxc_string hxc_l_tmp_record_field_project_n101 = hxc_l_view_h34a070edbdba.hxc_interactionName;
                          if (hxc_l_tmp_record_field_project_n101.data == NULL)
                          {
                            abort();
                          }
                          int32_t hxc_l_tmp_string_length_result_n102;
                          if (hxc_string_haxe_length(hxc_l_tmp_record_field_project_n101, &hxc_l_tmp_string_length_result_n102) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          if (hxc_l_tmp_string_length_result_n102 > 0)
                          {
                            hxc_string hxc_l_tmp_string_concat_result_n104 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                            if (hxc_string_concat_ref(hxc_l_value, (hxc_string){ (const uint8_t *)": ", 2, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n104) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            hxc_l_tmp_string_concat_left_owner_n51 = hxc_l_tmp_string_concat_result_n104;
                            hxc_string hxc_l_tmp_string_concat_result_n107 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                            if (hxc_string_concat_ref(hxc_l_tmp_string_concat_left_owner_n51, hxc_l_view_h34a070edbdba.hxc_interactionName, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n107) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            hxc_l_value = hxc_l_tmp_string_concat_result_n107;
                            if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n51) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                          }
                          if (hxc_l_view_h34a070edbdba.hxc_promptDevice == 1)
                          {
                            hxc_string hxc_l_tmp_load_result_n109 = hxc_l_value;
                            if (hxc_l_uiCatalog == NULL)
                            {
                              abort();
                            }
                            hxc_string hxc_l_tmp_instance_call_result_n110 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_locale, (hxc_string){ (const uint8_t *)"interaction_control_gamepad", 27, true, NULL });
                            hxc_l_tmp_static_call_argument_1_owner_n52 = hxc_l_tmp_instance_call_result_n110;
                            hxc_string hxc_l_tmp_call_result_n112 = hxc_caxecraft_input_ControlPrompts_gamepadInteractionPrompt(hxc_l_tmp_load_result_n109, hxc_l_tmp_static_call_argument_1_owner_n52);
                            if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            hxc_l_value = hxc_l_tmp_call_result_n112;
                            if (hxc_string_release(&hxc_l_tmp_static_call_argument_1_owner_n52) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                          }
                          if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n50) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          if (hxc_string_release(&hxc_l_value1_h59f8d8a61439) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                        }
                        else
                        {
                          hxc_string hxc_l_tmp_string_assignment_replacement_owner_n53 = hxc_l_view_h34a070edbdba.hxc_companionNotice;
                          if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n53) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n114 = hxc_l_tmp_string_assignment_replacement_owner_n53;
                          if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_l_value = hxc_l_tmp_string_assignment_replacement_owned_load_result_n114;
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
  hxc_string hxc_l_tmp_load_result_n115 = hxc_l_value;
  if (hxc_l_tmp_load_result_n115.data == NULL)
  {
    abort();
  }
  int32_t hxc_l_tmp_string_length_result_n116;
  if (hxc_string_haxe_length(hxc_l_tmp_load_result_n115, &hxc_l_tmp_string_length_result_n116) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_l_tmp_string_length_result_n116 > 0)
  {
    struct hxc_caxecraft_app_UiText *hxc_l_tmp_static_call_argument_0_n54 = hxc_l_ui;
    struct hxc_caxecraft_app_HudRectangle hxc_l_tmp_static_call_argument_1_n55 = hxc_l_layout.hxc_action;
    hxc_string hxc_l_tmp_static_call_argument_2_n56 = hxc_l_value;
    int32_t hxc_l_tmp_conditional_result_n57 = 0;
    if (hxc_l_layout.hxc_compact)
    {
      hxc_l_tmp_conditional_result_n57 = 13;
    }
    else
    {
      hxc_l_tmp_conditional_result_n57 = 15;
    }
    int32_t hxc_l_tmp_conditional_load_result_n120 = hxc_l_tmp_conditional_result_n57;
    struct Color hxc_l_tmp_load_result_n121 = hxc_l_noticeColor;
    struct hxc_caxecraft_app_UiText *hxc_l_tmp_static_call_argument_0_load_result_n123 = hxc_l_tmp_static_call_argument_0_n54;
    hxc_l_gc_roots[21] = (const void *)hxc_l_tmp_static_call_argument_0_load_result_n123;
    struct hxc_caxecraft_app_HudRectangle hxc_l_tmp_static_call_argument_1_load_result_n124 = hxc_l_tmp_static_call_argument_1_n55;
    hxc_caxecraft_app_CaxecraftApp_drawNoticePanel(hxc_l_tmp_static_call_argument_0_load_result_n123, hxc_l_tmp_static_call_argument_1_load_result_n124, hxc_l_tmp_static_call_argument_2_n56, hxc_l_tmp_conditional_load_result_n120, hxc_l_tmp_load_result_n121, (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 });
  }
  if (hxc_string_release(&hxc_l_answerSign) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_record_e3c01207_destroy(&hxc_l_feedback);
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

bool hxc_caxecraft_app_CaxecraftApp_drawActorPresentation(struct Camera3D hxc_l_camera, hxc_string hxc_l_asset, int32_t hxc_l_cellIndex, struct Vector3 hxc_l_position, double hxc_l_width, double hxc_l_height, struct Texture hxc_l_entityTexture, bool hxc_l_entityTextureReady, struct hxc_caxecraft_app_RuntimeTextureAtlasCatalog *hxc_l_runtimeTextures)
{
  const void *volatile hxc_l_gc_roots[1] = { NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_runtimeTextures;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 1, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  bool hxc_l_tmp_string_equality_result_n9 = hxc_l_asset.data != NULL && (hxc_l_asset.byte_length == (hxc_string){ (const uint8_t *)"entities", 8, true, NULL }.byte_length && (hxc_l_asset.byte_length == 0 || memcmp(hxc_l_asset.data, (hxc_string){ (const uint8_t *)"entities", 8, true, NULL }.data, hxc_l_asset.byte_length) == 0));
  bool hxc_l_tmp_string_equality_result_result_n1 = hxc_l_tmp_string_equality_result_n9;
  bool hxc_l_tmp_short_circuit_result_n10 = hxc_l_tmp_string_equality_result_result_n1;
  if (hxc_l_tmp_string_equality_result_result_n1)
  {
    hxc_l_tmp_short_circuit_result_n10 = hxc_l_entityTextureReady;
  }
  if (!hxc_l_tmp_short_circuit_result_n10)
  {
    if (hxc_l_runtimeTextures == NULL)
    {
      abort();
    }
    bool hxc_l_tmp_instance_call_result_n3 = hxc_caxecraft_app_RuntimeTextureAtlasCatalog_drawSprite(hxc_l_runtimeTextures, hxc_l_camera, hxc_l_asset, hxc_l_cellIndex, hxc_l_position, hxc_l_width, hxc_l_height, false);
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return hxc_l_tmp_instance_call_result_n3;
  }
  hxc_caxecraft_app_CaxecraftAtlas_drawEntitySprite(hxc_l_camera, hxc_l_entityTexture, hxc_l_cellIndex, hxc_l_position, hxc_l_width, hxc_l_height);
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return true;
}

void hxc_caxecraft_app_CaxecraftApp_drawActors(struct Camera3D hxc_l_camera, struct Texture hxc_l_entityTexture, bool hxc_l_entityTextureReady, struct hxc_caxecraft_app_RuntimeTextureAtlasCatalog *hxc_l_runtimeTextures, struct hxc_array_ref *hxc_l_dialogueActors, struct hxc_caxecraft_app_PlayableLevelView *hxc_l_level, struct hxc_array_ref *hxc_l_enemies, struct hxc_array_ref *hxc_l_itemDrops)
{
  const void *volatile hxc_l_gc_roots[2] = { NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_runtimeTextures;
  hxc_l_gc_roots[1] = (const void *)hxc_l_level;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 2, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  struct hxc_caxecraft_app_PlayableDialogueActor hxc_l_tmp_array_element_owner_n15 = { 0 };
  struct hxc_caxecraft_app_PlayableDialogueActor hxc_l_tmp_array_element_owner_n16 = { 0 };
  struct hxc_caxecraft_app_EnemyObservation hxc_l_observed = { 0 };
  struct hxc_caxecraft_app_EnemyObservation hxc_l_tmp_array_element_owner_n25 = { 0 };
  struct hxc_caxecraft_gameplay_ItemDropState hxc_l_berryDrop = { 0 };
  struct hxc_caxecraft_gameplay_ItemDropState hxc_l_tmp_array_element_owner_n28 = { 0 };
  int32_t hxc_l_g_h9f726e175d75 = 0;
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
    int32_t hxc_l_tmp_load_result_n2 = hxc_l_g_h9f726e175d75;
    if (!(hxc_l_tmp_load_result_n2 < hxc_l_g1))
    {
      break;
    }
    int32_t hxc_l_tmp_increment_load_result_n4 = hxc_l_g_h9f726e175d75;
    hxc_l_g_h9f726e175d75 = hxc_i32_add_wrapping(hxc_l_tmp_increment_load_result_n4, 1);
    int32_t hxc_l_index = hxc_l_tmp_increment_load_result_n4;
    struct hxc_caxecraft_domain_Character hxc_l_tmp_array_get_result_n6;
    if (hxc_array_ref_get_copy(hxc_l_dialogueActors, (size_t)hxc_l_index, &hxc_l_tmp_array_get_result_n6) != HXC_STATUS_OK)
    {
      abort();
    }
    struct hxc_caxecraft_domain_Character hxc_l_actor = hxc_l_tmp_array_get_result_n6;
    double hxc_l_y_ha87e8ec3461c = hxc_l_actor.hxc_body.hxc_y + 0.76;
    double hxc_l_z_h7c1cc036b107 = hxc_l_actor.hxc_body.hxc_z;
    double hxc_l_tmp_record_field_load_result_n9 = hxc_l_actor.hxc_body.hxc_x;
    double hxc_l_tmp_load_result_n10 = hxc_l_y_ha87e8ec3461c;
    struct Vector3 hxc_l_position = (struct Vector3){ .x = (float)hxc_l_tmp_record_field_load_result_n9, .y = (float)hxc_l_tmp_load_result_n10, .z = (float)hxc_l_z_h7c1cc036b107 };
    struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n13 = (*hxc_l_level).hxc_dialogueActors;
    struct hxc_caxecraft_app_PlayableDialogueActor hxc_l_tmp_array_get_result_n15;
    if (hxc_array_ref_get_copy(hxc_l_tmp_class_field_load_result_n13, (size_t)hxc_l_index, &hxc_l_tmp_array_get_result_n15) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_array_element_owner_n15 = hxc_l_tmp_array_get_result_n15;
    struct hxc_caxecraft_app_PlayableDialogueActor hxc_l_tmp_array_element_borrow_result_n16 = hxc_l_tmp_array_element_owner_n15;
    struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n18 = (*hxc_l_level).hxc_dialogueActors;
    struct hxc_caxecraft_app_PlayableDialogueActor hxc_l_tmp_array_get_result_n20;
    if (hxc_array_ref_get_copy(hxc_l_tmp_class_field_load_result_n18, (size_t)hxc_l_index, &hxc_l_tmp_array_get_result_n20) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_array_element_owner_n16 = hxc_l_tmp_array_get_result_n20;
    struct hxc_caxecraft_app_PlayableDialogueActor hxc_l_tmp_array_element_borrow_result_n21 = hxc_l_tmp_array_element_owner_n16;
    bool hxc_l_tmp_call_result_n24 = hxc_caxecraft_app_CaxecraftApp_drawActorPresentation(hxc_l_camera, hxc_l_tmp_array_element_borrow_result_n16.hxc_presentationAsset, hxc_l_tmp_array_element_borrow_result_n21.hxc_presentationCellIndex, hxc_l_position, 0.95, 1.52, hxc_l_entityTexture, hxc_l_entityTextureReady, hxc_l_runtimeTextures);
    hxc_array_b0c1cde1_element_destroy(NULL, &hxc_l_tmp_array_element_owner_n16);
    hxc_array_b0c1cde1_element_destroy(NULL, &hxc_l_tmp_array_element_owner_n15);
    if (!hxc_l_tmp_call_result_n24)
    {
      double hxc_l_y_h18f9e24fda2a = hxc_l_actor.hxc_body.hxc_y + 0.54;
      double hxc_l_z_haf883e736787 = hxc_l_actor.hxc_body.hxc_z;
      double hxc_l_tmp_record_field_load_result_n27 = hxc_l_actor.hxc_body.hxc_x;
      double hxc_l_tmp_load_result_n28 = hxc_l_y_h18f9e24fda2a;
      DrawCube((struct Vector3){ .x = (float)hxc_l_tmp_record_field_load_result_n27, .y = (float)hxc_l_tmp_load_result_n28, .z = (float)hxc_l_z_haf883e736787 }, (float)0.50, (float)0.86, (float)0.42, (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 });
      double hxc_l_y_hdf1be2fe48a5 = hxc_l_actor.hxc_body.hxc_y + 1.18;
      double hxc_l_z_hcb41d8f0a326 = hxc_l_actor.hxc_body.hxc_z;
      double hxc_l_tmp_record_field_load_result_n34 = hxc_l_actor.hxc_body.hxc_x;
      double hxc_l_tmp_load_result_n35 = hxc_l_y_hdf1be2fe48a5;
      DrawCube((struct Vector3){ .x = (float)hxc_l_tmp_record_field_load_result_n34, .y = (float)hxc_l_tmp_load_result_n35, .z = (float)hxc_l_z_hcb41d8f0a326 }, (float)0.44, (float)0.44, (float)0.44, (struct Color){ .r = 228, .g = 239, .b = 227, .a = 255 });
      double hxc_l_y_h7ac1de97fa0a = hxc_l_actor.hxc_body.hxc_y + 1.41;
      double hxc_l_z_hed40ef662ae5 = hxc_l_actor.hxc_body.hxc_z;
      double hxc_l_tmp_record_field_load_result_n41 = hxc_l_actor.hxc_body.hxc_x;
      double hxc_l_tmp_load_result_n42 = hxc_l_y_h7ac1de97fa0a;
      DrawCube((struct Vector3){ .x = (float)hxc_l_tmp_record_field_load_result_n41, .y = (float)hxc_l_tmp_load_result_n42, .z = (float)hxc_l_z_hed40ef662ae5 }, (float)0.48, (float)0.16, (float)0.48, (struct Color){ .r = 15, .g = 27, .b = 39, .a = 220 });
    }
  }
  int32_t hxc_l_g_h7fbf9ba004d7 = 0;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n46 = hxc_l_g_h7fbf9ba004d7;
    int32_t hxc_l_tmp_array_length_result_n47;
    if (hxc_array_ref_length(hxc_l_enemies, &hxc_l_tmp_array_length_result_n47) != HXC_STATUS_OK)
    {
      abort();
    }
    if (!(hxc_l_tmp_load_result_n46 < hxc_l_tmp_array_length_result_n47))
    {
      break;
    }
    struct hxc_caxecraft_app_EnemyObservation hxc_l_tmp_array_get_result_n49;
    if (hxc_array_ref_get_copy(hxc_l_enemies, (size_t)hxc_l_g_h7fbf9ba004d7, &hxc_l_tmp_array_get_result_n49) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_array_element_owner_n25 = hxc_l_tmp_array_get_result_n49;
    hxc_l_observed = hxc_l_tmp_array_element_owner_n25;
    if (hxc_record_9d4802c2_retain(&hxc_l_observed) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_g_h7fbf9ba004d7 = hxc_i32_add_wrapping(hxc_l_g_h7fbf9ba004d7, 1);
    hxc_caxecraft_app_CaxecraftApp_drawEnemy(hxc_l_camera, hxc_l_entityTexture, hxc_l_entityTextureReady, hxc_l_runtimeTextures, hxc_l_observed);
    hxc_record_9d4802c2_destroy(&hxc_l_observed);
    hxc_array_d2712f07_element_destroy(NULL, &hxc_l_tmp_array_element_owner_n25);
  }
  int32_t hxc_l_g_hb12aa8d38064 = 0;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n53 = hxc_l_g_hb12aa8d38064;
    int32_t hxc_l_tmp_array_length_result_n54;
    if (hxc_array_ref_length(hxc_l_itemDrops, &hxc_l_tmp_array_length_result_n54) != HXC_STATUS_OK)
    {
      abort();
    }
    if (!(hxc_l_tmp_load_result_n53 < hxc_l_tmp_array_length_result_n54))
    {
      break;
    }
    struct hxc_caxecraft_gameplay_ItemDropState hxc_l_tmp_array_get_result_n56;
    if (hxc_array_ref_get_copy(hxc_l_itemDrops, (size_t)hxc_l_g_hb12aa8d38064, &hxc_l_tmp_array_get_result_n56) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_array_element_owner_n28 = hxc_l_tmp_array_get_result_n56;
    hxc_l_berryDrop = hxc_l_tmp_array_element_owner_n28;
    if (hxc_record_aadcc2cb_retain(&hxc_l_berryDrop) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_g_hb12aa8d38064 = hxc_i32_add_wrapping(hxc_l_g_hb12aa8d38064, 1);
    bool hxc_l_tmp_record_field_load_result_n59 = hxc_l_berryDrop.hxc_active;
    bool hxc_l_tmp_short_circuit_result_n29 = hxc_l_tmp_record_field_load_result_n59;
    if (hxc_l_tmp_record_field_load_result_n59)
    {
      hxc_l_tmp_short_circuit_result_n29 = hxc_l_berryDrop.hxc_item.hxc_use == hxc_caxecraft_gameplay_ItemUse_ConsumeOneHeart;
    }
    if (hxc_l_tmp_short_circuit_result_n29)
    {
      double hxc_l_y_h134610f66eac = hxc_l_berryDrop.hxc_y;
      double hxc_l_z_h6c85cfb3207b = hxc_l_berryDrop.hxc_z;
      double hxc_l_tmp_record_field_load_result_n65 = hxc_l_berryDrop.hxc_x;
      double hxc_l_tmp_load_result_n66 = hxc_l_y_h134610f66eac;
      DrawCube((struct Vector3){ .x = (float)(hxc_l_tmp_record_field_load_result_n65 - 0.12), .y = (float)hxc_l_tmp_load_result_n66, .z = (float)hxc_l_z_h6c85cfb3207b }, (float)0.18, (float)0.18, (float)0.18, (struct Color){ .r = 174, .g = 78, .b = 136, .a = 255 });
      double hxc_l_y_h27a357cf72c8 = hxc_l_berryDrop.hxc_y;
      double hxc_l_z_hd5dde6bb299f = hxc_l_berryDrop.hxc_z;
      double hxc_l_tmp_record_field_load_result_n72 = hxc_l_berryDrop.hxc_x;
      double hxc_l_tmp_load_result_n73 = hxc_l_y_h27a357cf72c8;
      DrawCube((struct Vector3){ .x = (float)(hxc_l_tmp_record_field_load_result_n72 + 0.12), .y = (float)hxc_l_tmp_load_result_n73, .z = (float)hxc_l_z_hd5dde6bb299f }, (float)0.18, (float)0.18, (float)0.18, (struct Color){ .r = 174, .g = 78, .b = 136, .a = 255 });
    }
    hxc_record_aadcc2cb_destroy(&hxc_l_berryDrop);
    hxc_array_7ef113d8_element_destroy(NULL, &hxc_l_tmp_array_element_owner_n28);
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

void hxc_caxecraft_app_CaxecraftApp_drawConversation(struct hxc_caxecraft_app_UiText *hxc_l_ui, struct hxc_caxecraft_app_HudView hxc_l_view, struct hxc_caxecraft_app_HudResources hxc_l_resources, struct hxc_caxecraft_app_RuntimeTextureAtlasCatalog *hxc_l_runtimeTextures, struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_uiCatalog, int32_t hxc_l_locale, int32_t hxc_l_width_hd5b372a2c278, int32_t hxc_l_height_h89c6c955de9f, struct Color hxc_l_color)
{
  const void *volatile hxc_l_gc_roots[8] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_ui;
  hxc_l_gc_roots[1] = (const void *)hxc_l_view.hxc_presentation;
  hxc_l_gc_roots[2] = (const void *)hxc_l_runtimeTextures;
  hxc_l_gc_roots[3] = (const void *)hxc_l_uiCatalog;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 8, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_instance_call_argument_0_owner_n40 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_0_owner_n43 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n47 = { 0 };
  hxc_string hxc_l_source_h8031b9cb0015 = { 0 };
  hxc_string hxc_l_visibleText = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n54 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_0_owner_n55 = { 0 };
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
  struct hxc_caxecraft_app_HudModalLayout hxc_l_tmp_call_result_n6 = hxc_caxecraft_app_HudLayout_hudModalLayout(hxc_l_width_hd5b372a2c278, hxc_l_height_h89c6c955de9f, false);
  struct hxc_caxecraft_app_HudModalLayout hxc_l_layout = hxc_l_tmp_call_result_n6;
  struct hxc_caxecraft_app_HudRectangle hxc_l_panel = hxc_l_layout.hxc_conversation;
  struct hxc_caxecraft_app_HudRectangle hxc_l_portrait = hxc_l_layout.hxc_conversationPortrait;
  int32_t hxc_l_x_hc137da07bd2d = hxc_l_panel.hxc_x;
  int32_t hxc_l_y_hae1d2e0c1edd = hxc_l_panel.hxc_y;
  int32_t hxc_l_width_h595ba130099c = hxc_l_panel.hxc_width;
  int32_t hxc_l_height_haeb71acdd803 = hxc_l_panel.hxc_height;
  struct Color hxc_l_this1_h9a8812f4e919 = (struct Color){ .r = 15, .g = 27, .b = 39, .a = 220 };
  int32_t hxc_l_tmp_load_result_n14 = hxc_l_x_hc137da07bd2d;
  int32_t hxc_l_tmp_load_result_n15 = hxc_l_y_hae1d2e0c1edd;
  int32_t hxc_l_tmp_load_result_n16 = hxc_l_width_h595ba130099c;
  int32_t hxc_l_tmp_load_result_n17 = hxc_l_height_haeb71acdd803;
  DrawRectangle((int32_t)hxc_l_tmp_load_result_n14, (int32_t)hxc_l_tmp_load_result_n15, (int32_t)hxc_l_tmp_load_result_n16, (int32_t)hxc_l_tmp_load_result_n17, hxc_l_this1_h9a8812f4e919);
  int32_t hxc_l_x_h263fa03aaf11 = hxc_l_panel.hxc_x;
  int32_t hxc_l_y_h3c19a8f5cd58 = hxc_l_panel.hxc_y;
  int32_t hxc_l_width_haeb1da011e28 = hxc_l_panel.hxc_width;
  int32_t hxc_l_height_h28d0b021381d = hxc_l_panel.hxc_height;
  struct Color hxc_l_this1_h5c8b07262b94 = (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 };
  int32_t hxc_l_tmp_load_result_n24 = hxc_l_x_h263fa03aaf11;
  int32_t hxc_l_tmp_load_result_n25 = hxc_l_y_h3c19a8f5cd58;
  int32_t hxc_l_tmp_load_result_n26 = hxc_l_width_haeb1da011e28;
  int32_t hxc_l_tmp_load_result_n27 = hxc_l_height_h28d0b021381d;
  DrawRectangleLines((int32_t)hxc_l_tmp_load_result_n24, (int32_t)hxc_l_tmp_load_result_n25, (int32_t)hxc_l_tmp_load_result_n26, (int32_t)hxc_l_tmp_load_result_n27, hxc_l_this1_h5c8b07262b94);
  bool hxc_l_portraitDrawn = false;
  bool hxc_l_tmp_string_equality_result_n27 = hxc_l_view.hxc_conversationPortraitAsset.data != NULL && (hxc_l_view.hxc_conversationPortraitAsset.byte_length == (hxc_string){ (const uint8_t *)"entities", 8, true, NULL }.byte_length && (hxc_l_view.hxc_conversationPortraitAsset.byte_length == 0 || memcmp(hxc_l_view.hxc_conversationPortraitAsset.data, (hxc_string){ (const uint8_t *)"entities", 8, true, NULL }.data, hxc_l_view.hxc_conversationPortraitAsset.byte_length) == 0));
  bool hxc_l_tmp_string_equality_result_result_n31 = hxc_l_tmp_string_equality_result_n27;
  bool hxc_l_tmp_short_circuit_result_n28 = hxc_l_tmp_string_equality_result_result_n31;
  if (hxc_l_tmp_string_equality_result_result_n31)
  {
    hxc_l_tmp_short_circuit_result_n28 = hxc_l_resources.hxc_entityTextureReady;
  }
  if (hxc_l_tmp_short_circuit_result_n28)
  {
    int32_t hxc_l_tmp_record_field_load_result_n36 = hxc_l_portrait.hxc_x;
    int32_t hxc_l_tmp_record_field_load_result_n37 = hxc_l_portrait.hxc_y;
    int32_t hxc_l_tmp_record_field_load_result_n38 = hxc_l_portrait.hxc_width;
    bool hxc_l_tmp_call_result_n40 = hxc_caxecraft_app_CaxecraftAtlas_drawEntityPortrait(hxc_l_resources.hxc_entityTexture, hxc_l_view.hxc_conversationPortraitCell, hxc_l_tmp_record_field_load_result_n36, hxc_l_tmp_record_field_load_result_n37, hxc_l_tmp_record_field_load_result_n38, hxc_l_portrait.hxc_height);
    hxc_l_portraitDrawn = hxc_l_tmp_call_result_n40;
  }
  else
  {
    if (hxc_l_runtimeTextures == NULL)
    {
      abort();
    }
    int32_t hxc_l_tmp_record_field_load_result_n43 = hxc_l_portrait.hxc_x;
    int32_t hxc_l_tmp_record_field_load_result_n44 = hxc_l_portrait.hxc_y;
    int32_t hxc_l_tmp_record_field_load_result_n45 = hxc_l_portrait.hxc_width;
    bool hxc_l_tmp_instance_call_result_n47 = hxc_caxecraft_app_RuntimeTextureAtlasCatalog_drawCell(hxc_l_runtimeTextures, hxc_l_view.hxc_conversationPortraitAsset, hxc_l_view.hxc_conversationPortraitCell, hxc_l_tmp_record_field_load_result_n43, hxc_l_tmp_record_field_load_result_n44, hxc_l_tmp_record_field_load_result_n45, hxc_l_portrait.hxc_height);
    hxc_l_portraitDrawn = hxc_l_tmp_instance_call_result_n47;
  }
  if (!hxc_l_portraitDrawn)
  {
    int32_t hxc_l_x_h653d9d77879f = hxc_l_portrait.hxc_x;
    int32_t hxc_l_y_h55efdb092e34 = hxc_l_portrait.hxc_y;
    int32_t hxc_l_width_hd83ed1125781 = hxc_l_portrait.hxc_width;
    int32_t hxc_l_height_h9eb9595abd36 = hxc_l_portrait.hxc_height;
    struct Color hxc_l_this1_hc97e301df42f = (struct Color){ .r = 126, .g = 190, .b = 201, .a = 255 };
    int32_t hxc_l_tmp_load_result_n54 = hxc_l_x_h653d9d77879f;
    int32_t hxc_l_tmp_load_result_n55 = hxc_l_y_h55efdb092e34;
    int32_t hxc_l_tmp_load_result_n56 = hxc_l_width_hd83ed1125781;
    int32_t hxc_l_tmp_load_result_n57 = hxc_l_height_h9eb9595abd36;
    DrawRectangle((int32_t)hxc_l_tmp_load_result_n54, (int32_t)hxc_l_tmp_load_result_n55, (int32_t)hxc_l_tmp_load_result_n56, (int32_t)hxc_l_tmp_load_result_n57, hxc_l_this1_hc97e301df42f);
    int32_t hxc_l_x_hbcada1e8dea7 = hxc_l_portrait.hxc_x;
    int32_t hxc_l_y_h7857d9812bed = hxc_l_portrait.hxc_y;
    int32_t hxc_l_width_h5ab33e9948c0 = hxc_l_portrait.hxc_width;
    int32_t hxc_l_height_h949306f0faf6 = hxc_l_portrait.hxc_height;
    struct Color hxc_l_this1_h5cc28abe0989 = (struct Color){ .r = 228, .g = 239, .b = 227, .a = 255 };
    int32_t hxc_l_tmp_load_result_n64 = hxc_l_x_hbcada1e8dea7;
    int32_t hxc_l_tmp_load_result_n65 = hxc_l_y_h7857d9812bed;
    int32_t hxc_l_tmp_load_result_n66 = hxc_l_width_h5ab33e9948c0;
    int32_t hxc_l_tmp_load_result_n67 = hxc_l_height_h949306f0faf6;
    DrawRectangleLines((int32_t)hxc_l_tmp_load_result_n64, (int32_t)hxc_l_tmp_load_result_n65, (int32_t)hxc_l_tmp_load_result_n66, (int32_t)hxc_l_tmp_load_result_n67, hxc_l_this1_h5cc28abe0989);
  }
  bool hxc_l_tmp_string_null_equality_result_n39 = hxc_l_view.hxc_conversationSpeaker.data == NULL;
  if (hxc_l_tmp_string_null_equality_result_n39)
  {
    if (hxc_l_ui == NULL)
    {
      abort();
    }
    if (hxc_l_uiCatalog == NULL)
    {
      abort();
    }
    hxc_string hxc_l_tmp_instance_call_result_n71 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_locale, (hxc_string){ (const uint8_t *)"conversation_narrator", 21, true, NULL });
    hxc_l_tmp_instance_call_argument_0_owner_n40 = hxc_l_tmp_instance_call_result_n71;
    hxc_string hxc_l_tmp_instance_call_argument_0_borrow_result_n72 = hxc_l_tmp_instance_call_argument_0_owner_n40;
    struct hxc_caxecraft_app_HudTextBox hxc_l_tmp_call_result_n74 = hxc_caxecraft_app_HudLayout_hudSpeakerText(hxc_l_layout);
    hxc_caxecraft_app_UiText_drawIn(hxc_l_ui, hxc_l_tmp_instance_call_argument_0_borrow_result_n72, hxc_l_tmp_call_result_n74, (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 });
    if (hxc_string_release(&hxc_l_tmp_instance_call_argument_0_owner_n40) != HXC_STATUS_OK)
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
    struct hxc_caxecraft_app_UiText *hxc_l_tmp_instance_call_receiver_n41 = hxc_l_ui;
    hxc_string hxc_l_tmp_record_field_project_n76 = hxc_l_view.hxc_conversationSpeakerName;
    if (hxc_l_tmp_record_field_project_n76.data == NULL)
    {
      abort();
    }
    int32_t hxc_l_tmp_string_length_result_n77;
    if (hxc_string_haxe_length(hxc_l_tmp_record_field_project_n76, &hxc_l_tmp_string_length_result_n77) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_string hxc_l_tmp_conditional_managed_result_n42 = { 0 };
    if (hxc_l_tmp_string_length_result_n77 == 0)
    {
      hxc_string hxc_l_tmp_call_result_n79 = hxc_caxecraft_app_ConversationFlow_conversationSpeakerLabel(hxc_l_view.hxc_conversationSpeaker);
      hxc_l_tmp_conditional_managed_result_n42 = hxc_l_tmp_call_result_n79;
    }
    else
    {
      hxc_l_tmp_conditional_managed_result_n42 = hxc_l_view.hxc_conversationSpeakerName;
      if (hxc_string_retain(hxc_l_tmp_conditional_managed_result_n42) != HXC_STATUS_OK)
      {
        abort();
      }
    }
    hxc_string hxc_l_tmp_conditional_managed_move_result_n81 = hxc_l_tmp_conditional_managed_result_n42;
    hxc_l_tmp_instance_call_argument_0_owner_n43 = hxc_l_tmp_conditional_managed_move_result_n81;
    hxc_string hxc_l_tmp_instance_call_argument_0_borrow_result_n82 = hxc_l_tmp_instance_call_argument_0_owner_n43;
    struct hxc_caxecraft_app_HudTextBox hxc_l_tmp_call_result_n84 = hxc_caxecraft_app_HudLayout_hudSpeakerText(hxc_l_layout);
    struct hxc_caxecraft_app_UiText *hxc_l_tmp_instance_call_receiver_load_result_n86 = hxc_l_tmp_instance_call_receiver_n41;
    hxc_l_gc_roots[4] = (const void *)hxc_l_tmp_instance_call_receiver_load_result_n86;
    if (hxc_l_tmp_instance_call_receiver_load_result_n86 == NULL)
    {
      abort();
    }
    hxc_caxecraft_app_UiText_drawIn(hxc_l_tmp_instance_call_receiver_load_result_n86, hxc_l_tmp_instance_call_argument_0_borrow_result_n82, hxc_l_tmp_call_result_n84, (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 });
    if (hxc_string_release(&hxc_l_tmp_instance_call_argument_0_owner_n43) != HXC_STATUS_OK)
    {
      abort();
    }
  }
  hxc_l_gc_roots[5] = (const void *)hxc_l_view.hxc_presentation;
  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_view1 = hxc_l_view.hxc_presentation;
  struct hxc_optional_caxecraft_app_ConversationState hxc_l_tmp_load_result_n88 = hxc_l_conversation;
  if (!hxc_l_tmp_load_result_n88.hxc_has_value)
  {
    abort();
  }
  int32_t hxc_l_conversation1 = hxc_l_tmp_load_result_n88.hxc_value.hxc_lineIndex;
  hxc_string hxc_l_source_h791792f3f7ca = { 0 };
  switch (hxc_l_locale) {
    case 0:
      {
        hxc_l_source_h791792f3f7ca = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
        if (hxc_string_retain(hxc_l_source_h791792f3f7ca) != HXC_STATUS_OK)
        {
          abort();
        }
        break;
      }
    case 1:
      {
        hxc_l_source_h791792f3f7ca = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
        if (hxc_string_retain(hxc_l_source_h791792f3f7ca) != HXC_STATUS_OK)
        {
          abort();
        }
        break;
      }
    default:
      {
        hxc_l_source_h791792f3f7ca = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
        if (hxc_string_retain(hxc_l_source_h791792f3f7ca) != HXC_STATUS_OK)
        {
          abort();
        }
        break;
      }
  }
  hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n91 = hxc_l_source_h791792f3f7ca;
  hxc_l_tmp_managed_flow_owner_n47 = hxc_l_tmp_managed_flow_carrier_move_result_n91;
  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n92 = hxc_l_view1;
  hxc_l_gc_roots[6] = (const void *)hxc_l_tmp_load_result_n92;
  if (hxc_l_tmp_load_result_n92 == NULL)
  {
    abort();
  }
  hxc_string hxc_l_tmp_load_result_n93 = hxc_l_activeDialogue;
  int32_t hxc_l_tmp_load_result_n94 = hxc_l_conversation1;
  hxc_string hxc_l_tmp_instance_call_result_n96 = hxc_caxecraft_content_RuntimeLevelPresentation_dialogueLine(hxc_l_tmp_load_result_n92, hxc_l_tmp_load_result_n93, hxc_l_tmp_load_result_n94, hxc_l_tmp_managed_flow_owner_n47);
  hxc_l_source_h8031b9cb0015 = hxc_l_tmp_instance_call_result_n96;
  struct hxc_optional_caxecraft_app_ConversationState hxc_l_tmp_load_result_n97 = hxc_l_conversation;
  if (!hxc_l_tmp_load_result_n97.hxc_has_value)
  {
    abort();
  }
  hxc_string hxc_l_tmp_load_result_n100 = hxc_l_source_h8031b9cb0015;
  if (hxc_l_tmp_load_result_n100.data == NULL)
  {
    abort();
  }
  int32_t hxc_l_tmp_string_length_result_n101;
  if (hxc_string_haxe_length(hxc_l_tmp_load_result_n100, &hxc_l_tmp_string_length_result_n101) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_tmp_conditional_result_n50 = 0;
  if (hxc_l_tmp_load_result_n97.hxc_value.hxc_visibleCharacters < hxc_l_tmp_string_length_result_n101)
  {
    struct hxc_optional_caxecraft_app_ConversationState hxc_l_tmp_load_result_n102 = hxc_l_conversation;
    if (!hxc_l_tmp_load_result_n102.hxc_has_value)
    {
      abort();
    }
    hxc_l_tmp_conditional_result_n50 = hxc_l_tmp_load_result_n102.hxc_value.hxc_visibleCharacters;
  }
  else
  {
    hxc_string hxc_l_tmp_load_result_n105 = hxc_l_source_h8031b9cb0015;
    if (hxc_l_tmp_load_result_n105.data == NULL)
    {
      abort();
    }
    int32_t hxc_l_tmp_string_length_result_n106;
    if (hxc_string_haxe_length(hxc_l_tmp_load_result_n105, &hxc_l_tmp_string_length_result_n106) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_conditional_result_n50 = hxc_l_tmp_string_length_result_n106;
  }
  int32_t hxc_l_visibleCount = hxc_l_tmp_conditional_result_n50;
  hxc_string hxc_l_tmp_load_result_n108 = hxc_l_source_h8031b9cb0015;
  if (hxc_l_tmp_load_result_n108.data == NULL)
  {
    abort();
  }
  hxc_string hxc_l_tmp_string_substring_result_n110 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
  if (hxc_string_substring(hxc_l_tmp_load_result_n108, 0, true, hxc_l_visibleCount, &hxc_l_tmp_string_substring_result_n110) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_string_substring_owner_n52 = { 0 };
  hxc_l_tmp_string_substring_owner_n52 = hxc_l_tmp_string_substring_result_n110;
  if (hxc_string_retain(hxc_l_tmp_string_substring_owner_n52) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_string_substring_owned_result_n111 = hxc_l_tmp_string_substring_owner_n52;
  hxc_l_visibleText = hxc_l_tmp_string_substring_owned_result_n111;
  if (hxc_l_ui == NULL)
  {
    abort();
  }
  hxc_string hxc_l_tmp_load_result_n112 = hxc_l_visibleText;
  struct hxc_caxecraft_app_HudModalLayout hxc_l_tmp_load_result_n113 = hxc_l_layout;
  hxc_string hxc_l_tmp_load_result_n114 = hxc_l_source_h8031b9cb0015;
  struct hxc_caxecraft_app_HudTextBox hxc_l_tmp_call_result_n116 = hxc_caxecraft_app_HudLayout_hudDialogueText(hxc_l_layout, false);
  bool hxc_l_tmp_instance_call_result_n117 = hxc_caxecraft_app_UiText_fits(hxc_l_ui, hxc_l_tmp_load_result_n114, hxc_l_tmp_call_result_n116);
  struct hxc_caxecraft_app_HudTextBox hxc_l_tmp_call_result_n118 = hxc_caxecraft_app_HudLayout_hudDialogueText(hxc_l_tmp_load_result_n113, !hxc_l_tmp_instance_call_result_n117);
  hxc_caxecraft_app_UiText_drawIn(hxc_l_ui, hxc_l_tmp_load_result_n112, hxc_l_tmp_call_result_n118, hxc_l_color);
  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_record_field_project_n119 = hxc_l_view.hxc_presentation;
  hxc_l_gc_roots[7] = (const void *)hxc_l_tmp_record_field_project_n119;
  if (hxc_l_tmp_record_field_project_n119 == NULL)
  {
    abort();
  }
  int32_t hxc_l_tmp_instance_call_result_n121 = hxc_caxecraft_content_RuntimeLevelPresentation_dialogueLineCount(hxc_l_tmp_record_field_project_n119, hxc_l_activeDialogue);
  int32_t hxc_l_lineCount = hxc_l_tmp_instance_call_result_n121;
  struct hxc_optional_caxecraft_app_ConversationState hxc_l_tmp_load_result_n122 = hxc_l_conversation;
  if (!hxc_l_tmp_load_result_n122.hxc_has_value)
  {
    abort();
  }
  int32_t hxc_l_tmp_record_field_load_result_n125 = hxc_l_panel.hxc_x;
  int32_t hxc_l_tmp_record_field_load_result_n126 = hxc_l_panel.hxc_width;
  hxc_caxecraft_app_HudDigits_drawNumber(hxc_i32_add_wrapping(hxc_l_tmp_load_result_n122.hxc_value.hxc_lineIndex, 1), hxc_i32_subtract_wrapping(hxc_i32_add_wrapping(hxc_l_tmp_record_field_load_result_n125, hxc_l_tmp_record_field_load_result_n126), 76), hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 17), 1, hxc_l_color);
  int32_t hxc_l_tmp_record_field_load_result_n128 = hxc_l_panel.hxc_x;
  int32_t hxc_l_tmp_record_field_load_result_n129 = hxc_l_panel.hxc_width;
  hxc_caxecraft_app_UiText_draw(hxc_l_ui, (hxc_string){ (const uint8_t *)"/", 1, true, NULL }, hxc_i32_subtract_wrapping(hxc_i32_add_wrapping(hxc_l_tmp_record_field_load_result_n128, hxc_l_tmp_record_field_load_result_n129), 52), hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 18), 14, hxc_l_color);
  int32_t hxc_l_tmp_load_result_n131 = hxc_l_lineCount;
  int32_t hxc_l_tmp_record_field_load_result_n132 = hxc_l_panel.hxc_x;
  int32_t hxc_l_tmp_record_field_load_result_n133 = hxc_l_panel.hxc_width;
  hxc_caxecraft_app_HudDigits_drawNumber(hxc_l_tmp_load_result_n131, hxc_i32_subtract_wrapping(hxc_i32_add_wrapping(hxc_l_tmp_record_field_load_result_n132, hxc_l_tmp_record_field_load_result_n133), 34), hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 17), 1, hxc_l_color);
  if (hxc_l_uiCatalog == NULL)
  {
    abort();
  }
  hxc_string hxc_l_tmp_call_result_n136 = hxc_caxecraft_input_ControlPrompts_conversationHelpMessage(hxc_l_view.hxc_promptDevice);
  hxc_l_tmp_instance_call_argument_1_owner_n54 = hxc_l_tmp_call_result_n136;
  hxc_string hxc_l_tmp_instance_call_result_n138 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_locale, hxc_l_tmp_instance_call_argument_1_owner_n54);
  hxc_l_tmp_instance_call_argument_0_owner_n55 = hxc_l_tmp_instance_call_result_n138;
  hxc_string hxc_l_tmp_instance_call_argument_0_borrow_result_n139 = hxc_l_tmp_instance_call_argument_0_owner_n55;
  struct hxc_caxecraft_app_HudTextBox hxc_l_tmp_call_result_n141 = hxc_caxecraft_app_HudLayout_hudConversationHelpText(hxc_l_layout);
  hxc_caxecraft_app_UiText_drawIn(hxc_l_ui, hxc_l_tmp_instance_call_argument_0_borrow_result_n139, hxc_l_tmp_call_result_n141, hxc_l_color);
  if (hxc_string_release(&hxc_l_tmp_instance_call_argument_0_owner_n55) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n54) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_string_release(&hxc_l_visibleText) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_string_release(&hxc_l_source_h8031b9cb0015) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n47) != HXC_STATUS_OK)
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

void hxc_caxecraft_app_CaxecraftApp_drawDefeat(struct hxc_caxecraft_app_UiText *hxc_l_ui, struct hxc_caxecraft_app_HudView hxc_l_view, struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_uiCatalog, int32_t hxc_l_width_hf6f1bde38d74, int32_t hxc_l_height_hccfcd6d8a8d4, struct Color hxc_l_color)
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
  struct hxc_caxecraft_app_HudModalLayout hxc_l_tmp_call_result_n0 = hxc_caxecraft_app_HudLayout_hudModalLayout(hxc_l_width_hf6f1bde38d74, hxc_l_height_hccfcd6d8a8d4, false);
  struct hxc_caxecraft_app_HudRectangle hxc_l_panel = hxc_l_tmp_call_result_n0.hxc_defeat;
  int32_t hxc_l_x_h56e3b0dc0311 = hxc_l_panel.hxc_x;
  int32_t hxc_l_y_h2e484befe776 = hxc_l_panel.hxc_y;
  int32_t hxc_l_width_hab607fbdc157 = hxc_l_panel.hxc_width;
  int32_t hxc_l_height_hfe2c2b7b4803 = hxc_l_panel.hxc_height;
  struct Color hxc_l_this1_hd86cff18b220 = (struct Color){ .r = 15, .g = 27, .b = 39, .a = 220 };
  int32_t hxc_l_tmp_load_result_n7 = hxc_l_x_h56e3b0dc0311;
  int32_t hxc_l_tmp_load_result_n8 = hxc_l_y_h2e484befe776;
  int32_t hxc_l_tmp_load_result_n9 = hxc_l_width_hab607fbdc157;
  int32_t hxc_l_tmp_load_result_n10 = hxc_l_height_hfe2c2b7b4803;
  DrawRectangle((int32_t)hxc_l_tmp_load_result_n7, (int32_t)hxc_l_tmp_load_result_n8, (int32_t)hxc_l_tmp_load_result_n9, (int32_t)hxc_l_tmp_load_result_n10, hxc_l_this1_hd86cff18b220);
  int32_t hxc_l_x_he1e91802a9b2 = hxc_l_panel.hxc_x;
  int32_t hxc_l_y_h46e5d5af765c = hxc_l_panel.hxc_y;
  int32_t hxc_l_width_hf966074ddda8 = hxc_l_panel.hxc_width;
  int32_t hxc_l_height_h9cffd2205e19 = hxc_l_panel.hxc_height;
  struct Color hxc_l_this1_hae88a3c314bb = (struct Color){ .r = 218, .g = 65, .b = 72, .a = 255 };
  int32_t hxc_l_tmp_load_result_n17 = hxc_l_x_he1e91802a9b2;
  int32_t hxc_l_tmp_load_result_n18 = hxc_l_y_h46e5d5af765c;
  int32_t hxc_l_tmp_load_result_n19 = hxc_l_width_hf966074ddda8;
  int32_t hxc_l_tmp_load_result_n20 = hxc_l_height_h9cffd2205e19;
  DrawRectangleLines((int32_t)hxc_l_tmp_load_result_n17, (int32_t)hxc_l_tmp_load_result_n18, (int32_t)hxc_l_tmp_load_result_n19, (int32_t)hxc_l_tmp_load_result_n20, hxc_l_this1_hae88a3c314bb);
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
  int32_t hxc_l_x_hd293c7480844 = hxc_l_panel.hxc_x;
  int32_t hxc_l_y_hc9623badeeb2 = hxc_l_panel.hxc_y;
  int32_t hxc_l_width_h85640dda18b7 = hxc_l_panel.hxc_width;
  int32_t hxc_l_height_hfc68b7002c6c = hxc_l_panel.hxc_height;
  struct Color hxc_l_this1_h8d6ceaab4f2e = (struct Color){ .r = 15, .g = 27, .b = 39, .a = 220 };
  int32_t hxc_l_tmp_load_result_n7 = hxc_l_x_hd293c7480844;
  int32_t hxc_l_tmp_load_result_n8 = hxc_l_y_hc9623badeeb2;
  int32_t hxc_l_tmp_load_result_n9 = hxc_l_width_h85640dda18b7;
  int32_t hxc_l_tmp_load_result_n10 = hxc_l_height_hfc68b7002c6c;
  DrawRectangle((int32_t)hxc_l_tmp_load_result_n7, (int32_t)hxc_l_tmp_load_result_n8, (int32_t)hxc_l_tmp_load_result_n9, (int32_t)hxc_l_tmp_load_result_n10, hxc_l_this1_h8d6ceaab4f2e);
  int32_t hxc_l_x_hd99f094a79a7 = hxc_l_panel.hxc_x;
  int32_t hxc_l_y_hd089b366e2dc = hxc_l_panel.hxc_y;
  int32_t hxc_l_width_h20cd2ef5c1cf = hxc_l_panel.hxc_width;
  int32_t hxc_l_height_h5adf32330ecf = hxc_l_panel.hxc_height;
  struct Color hxc_l_this1_hd47fcea9ed3a = (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 };
  int32_t hxc_l_tmp_load_result_n17 = hxc_l_x_hd99f094a79a7;
  int32_t hxc_l_tmp_load_result_n18 = hxc_l_y_hd089b366e2dc;
  int32_t hxc_l_tmp_load_result_n19 = hxc_l_width_h20cd2ef5c1cf;
  int32_t hxc_l_tmp_load_result_n20 = hxc_l_height_h5adf32330ecf;
  DrawRectangleLines((int32_t)hxc_l_tmp_load_result_n17, (int32_t)hxc_l_tmp_load_result_n18, (int32_t)hxc_l_tmp_load_result_n19, (int32_t)hxc_l_tmp_load_result_n20, hxc_l_this1_hd47fcea9ed3a);
  int32_t hxc_l_x_h7c077ca16fac = hxc_i32_add_wrapping(hxc_l_panel.hxc_x, 10);
  int32_t hxc_l_y_he7240fa374aa = hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 8);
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
  int32_t hxc_l_tmp_load_result_n26 = hxc_l_x_h7c077ca16fac;
  hxc_caxecraft_app_UiText_draw(hxc_l_ui, hxc_l_tmp_instance_call_argument_0_borrow_result_n25, hxc_l_tmp_load_result_n26, hxc_l_y_he7240fa374aa, 12, hxc_l_color);
  int32_t hxc_l_tmp_record_field_load_result_n28 = hxc_l_metrics.hxc_visibleBlocks;
  int32_t hxc_l_tmp_record_field_load_result_n29 = hxc_l_panel.hxc_x;
  hxc_caxecraft_app_HudDigits_drawNumber(hxc_l_tmp_record_field_load_result_n28, hxc_i32_add_wrapping(hxc_l_tmp_record_field_load_result_n29, 76), hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 7), 5, (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 });
  int32_t hxc_l_x_h369d8896aa2d = hxc_i32_add_wrapping(hxc_l_panel.hxc_x, 162);
  int32_t hxc_l_y_h3acf37ae20c4 = hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 8);
  hxc_string hxc_l_tmp_instance_call_result_n34 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_locale, (hxc_string){ (const uint8_t *)"debug_draws", 11, true, NULL });
  hxc_string hxc_l_tmp_instance_call_argument_0_owner_n23 = hxc_l_tmp_instance_call_result_n34;
  hxc_string hxc_l_tmp_instance_call_argument_0_borrow_result_n35 = hxc_l_tmp_instance_call_argument_0_owner_n23;
  int32_t hxc_l_tmp_load_result_n36 = hxc_l_x_h369d8896aa2d;
  hxc_caxecraft_app_UiText_draw(hxc_l_ui, hxc_l_tmp_instance_call_argument_0_borrow_result_n35, hxc_l_tmp_load_result_n36, hxc_l_y_h3acf37ae20c4, 12, hxc_l_color);
  int32_t hxc_l_tmp_record_field_load_result_n38 = hxc_l_metrics.hxc_drawCalls;
  int32_t hxc_l_tmp_record_field_load_result_n39 = hxc_l_panel.hxc_x;
  hxc_caxecraft_app_HudDigits_drawNumber(hxc_l_tmp_record_field_load_result_n38, hxc_i32_add_wrapping(hxc_l_tmp_record_field_load_result_n39, 214), hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 7), 5, (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 });
  int32_t hxc_l_x_h0ca1e8ec20e4 = hxc_i32_add_wrapping(hxc_l_panel.hxc_x, 10);
  int32_t hxc_l_y_hab60ae9890cf = hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 32);
  hxc_string hxc_l_tmp_instance_call_result_n44 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_locale, (hxc_string){ (const uint8_t *)"debug_frame", 11, true, NULL });
  hxc_string hxc_l_tmp_instance_call_argument_0_owner_n26 = hxc_l_tmp_instance_call_result_n44;
  hxc_string hxc_l_tmp_instance_call_argument_0_borrow_result_n45 = hxc_l_tmp_instance_call_argument_0_owner_n26;
  int32_t hxc_l_tmp_load_result_n46 = hxc_l_x_h0ca1e8ec20e4;
  hxc_caxecraft_app_UiText_draw(hxc_l_ui, hxc_l_tmp_instance_call_argument_0_borrow_result_n45, hxc_l_tmp_load_result_n46, hxc_l_y_hab60ae9890cf, 12, hxc_l_color);
  int32_t hxc_l_tmp_record_field_load_result_n48 = hxc_l_metrics.hxc_renderedFrames;
  int32_t hxc_l_tmp_record_field_load_result_n49 = hxc_l_panel.hxc_x;
  hxc_caxecraft_app_HudDigits_drawNumber(hxc_l_tmp_record_field_load_result_n48, hxc_i32_add_wrapping(hxc_l_tmp_record_field_load_result_n49, 62), hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 31), 6, hxc_l_color);
  int32_t hxc_l_x_hf574d40d1374 = hxc_i32_add_wrapping(hxc_l_panel.hxc_x, 164);
  int32_t hxc_l_y_h40b3fd269762 = hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 32);
  hxc_string hxc_l_tmp_instance_call_result_n53 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_locale, (hxc_string){ (const uint8_t *)"debug_tick", 10, true, NULL });
  hxc_string hxc_l_tmp_instance_call_argument_0_owner_n29 = hxc_l_tmp_instance_call_result_n53;
  hxc_string hxc_l_tmp_instance_call_argument_0_borrow_result_n54 = hxc_l_tmp_instance_call_argument_0_owner_n29;
  int32_t hxc_l_tmp_load_result_n55 = hxc_l_x_hf574d40d1374;
  hxc_caxecraft_app_UiText_draw(hxc_l_ui, hxc_l_tmp_instance_call_argument_0_borrow_result_n54, hxc_l_tmp_load_result_n55, hxc_l_y_h40b3fd269762, 12, hxc_l_color);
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

void hxc_caxecraft_app_CaxecraftApp_drawEnemy(struct Camera3D hxc_l_camera, struct Texture hxc_l_entityTexture, bool hxc_l_entityTextureReady, struct hxc_caxecraft_app_RuntimeTextureAtlasCatalog *hxc_l_runtimeTextures, struct hxc_caxecraft_app_EnemyObservation hxc_l_observed)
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
    enum hxc_caxecraft_domain_ActorControllerPhase hxc_l_tmp_load_result_n5 = hxc_l_enemyPhase;
    bool hxc_l_tmp_short_circuit_result_n10 = hxc_l_tmp_load_result_n5 == hxc_caxecraft_domain_ActorControllerPhase_Roaring;
    if (!(hxc_l_tmp_load_result_n5 == hxc_caxecraft_domain_ActorControllerPhase_Roaring))
    {
      hxc_l_tmp_short_circuit_result_n10 = hxc_l_enemyPhase == hxc_caxecraft_domain_ActorControllerPhase_Charging;
    }
    bool hxc_l_tmp_short_circuit_load_result_n9 = hxc_l_tmp_short_circuit_result_n10;
    bool hxc_l_tmp_short_circuit_result_n11 = hxc_l_tmp_short_circuit_load_result_n9;
    if (!hxc_l_tmp_short_circuit_load_result_n9)
    {
      hxc_l_tmp_short_circuit_result_n11 = hxc_l_enemyPhase == hxc_caxecraft_domain_ActorControllerPhase_TailSweep;
    }
    bool hxc_l_tmp_short_circuit_load_result_n12 = hxc_l_tmp_short_circuit_result_n11;
    bool hxc_l_tmp_short_circuit_result_n12 = hxc_l_tmp_short_circuit_load_result_n12;
    if (!hxc_l_tmp_short_circuit_load_result_n12)
    {
      hxc_l_tmp_short_circuit_result_n12 = hxc_l_enemyPhase == hxc_caxecraft_domain_ActorControllerPhase_Stunned;
    }
    bool hxc_l_largeEncounter = hxc_l_tmp_short_circuit_result_n12;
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
    bool hxc_l_tmp_load_result_n22 = hxc_l_largeEncounter;
    double hxc_l_tmp_conditional_result_n15 = 0.0;
    if (hxc_l_tmp_load_result_n22)
    {
      hxc_l_tmp_conditional_result_n15 = 3.15;
    }
    else
    {
      hxc_l_tmp_conditional_result_n15 = 1.05;
    }
    double hxc_l_spriteWidth = hxc_l_tmp_conditional_result_n15;
    bool hxc_l_tmp_load_result_n24 = hxc_l_largeEncounter;
    double hxc_l_tmp_conditional_result_n17 = 0.0;
    if (hxc_l_tmp_load_result_n24)
    {
      hxc_l_tmp_conditional_result_n17 = 2.88;
    }
    else
    {
      hxc_l_tmp_conditional_result_n17 = 0.96;
    }
    double hxc_l_spriteHeight = hxc_l_tmp_conditional_result_n17;
    bool hxc_l_tmp_load_result_n26 = hxc_l_largeEncounter;
    double hxc_l_tmp_conditional_result_n19 = 0.0;
    if (hxc_l_tmp_load_result_n26)
    {
      hxc_l_tmp_conditional_result_n19 = hxc_l_enemy.hxc_body.hxc_y + 1.44;
    }
    else
    {
      hxc_l_tmp_conditional_result_n19 = hxc_l_enemy.hxc_body.hxc_y + 0.48;
    }
    double hxc_l_spriteY = hxc_l_tmp_conditional_result_n19;
    double hxc_l_z_he3b2643717d6 = hxc_l_enemy.hxc_body.hxc_z;
    hxc_string hxc_l_tmp_load_result_n31 = hxc_l_enemyAsset;
    int32_t hxc_l_tmp_load_result_n32 = hxc_l_phaseCell;
    double hxc_l_tmp_record_field_load_result_n33 = hxc_l_enemy.hxc_body.hxc_x;
    double hxc_l_tmp_load_result_n34 = hxc_l_spriteY;
    double hxc_l_tmp_load_result_n35 = hxc_l_z_he3b2643717d6;
    double hxc_l_tmp_load_result_n37 = hxc_l_spriteWidth;
    bool hxc_l_tmp_call_result_n39 = hxc_caxecraft_app_CaxecraftApp_drawActorPresentation(hxc_l_camera, hxc_l_tmp_load_result_n31, hxc_l_tmp_load_result_n32, (struct Vector3){ .x = (float)hxc_l_tmp_record_field_load_result_n33, .y = (float)hxc_l_tmp_load_result_n34, .z = (float)hxc_l_tmp_load_result_n35 }, hxc_l_tmp_load_result_n37, hxc_l_spriteHeight, hxc_l_entityTexture, hxc_l_entityTextureReady, hxc_l_runtimeTextures);
    if (!hxc_l_tmp_call_result_n39)
    {
      bool hxc_l_tmp_load_result_n40 = hxc_l_largeEncounter;
      double hxc_l_tmp_conditional_result_n22 = 0.0;
      if (hxc_l_tmp_load_result_n40)
      {
        hxc_l_tmp_conditional_result_n22 = 1.8;
      }
      else
      {
        hxc_l_tmp_conditional_result_n22 = 0.70;
      }
      double hxc_l_fallbackWidth = hxc_l_tmp_conditional_result_n22;
      bool hxc_l_tmp_load_result_n42 = hxc_l_largeEncounter;
      double hxc_l_tmp_conditional_result_n24 = 0.0;
      if (hxc_l_tmp_load_result_n42)
      {
        hxc_l_tmp_conditional_result_n24 = 1.8;
      }
      else
      {
        hxc_l_tmp_conditional_result_n24 = 0.54;
      }
      double hxc_l_fallbackHeight = hxc_l_tmp_conditional_result_n24;
      double hxc_l_tmp_record_field_load_result_n44 = hxc_l_enemy.hxc_body.hxc_y;
      double hxc_l_y_h117a1a6b3ec6 = hxc_l_tmp_record_field_load_result_n44 + hxc_l_fallbackHeight * 0.5;
      double hxc_l_z_h34b6ec883656 = hxc_l_enemy.hxc_body.hxc_z;
      double hxc_l_tmp_record_field_load_result_n47 = hxc_l_enemy.hxc_body.hxc_x;
      double hxc_l_tmp_load_result_n48 = hxc_l_y_h117a1a6b3ec6;
      double hxc_l_tmp_load_result_n49 = hxc_l_z_h34b6ec883656;
      double hxc_l_tmp_load_result_n51 = hxc_l_fallbackWidth;
      double hxc_l_tmp_load_result_n52 = hxc_l_fallbackHeight;
      DrawCube((struct Vector3){ .x = (float)hxc_l_tmp_record_field_load_result_n47, .y = (float)hxc_l_tmp_load_result_n48, .z = (float)hxc_l_tmp_load_result_n49 }, (float)hxc_l_tmp_load_result_n51, (float)hxc_l_tmp_load_result_n52, (float)hxc_l_fallbackWidth, (struct Color){ .r = 218, .g = 65, .b = 72, .a = 255 });
      double hxc_l_y_h97dfefd765c3 = hxc_l_enemy.hxc_body.hxc_y + 0.66;
      double hxc_l_z_hb7a4ef5c08d8 = hxc_l_enemy.hxc_body.hxc_z;
      double hxc_l_tmp_record_field_load_result_n57 = hxc_l_enemy.hxc_body.hxc_x;
      double hxc_l_tmp_load_result_n58 = hxc_l_y_h97dfefd765c3;
      DrawCube((struct Vector3){ .x = (float)hxc_l_tmp_record_field_load_result_n57, .y = (float)hxc_l_tmp_load_result_n58, .z = (float)hxc_l_z_hb7a4ef5c08d8 }, (float)0.50, (float)0.34, (float)0.50, (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 });
    }
    enum hxc_caxecraft_domain_ActorControllerPhase hxc_l_tmp_load_result_n62 = hxc_l_enemyPhase;
    bool hxc_l_tmp_short_circuit_result_n29 = hxc_l_tmp_load_result_n62 == hxc_caxecraft_domain_ActorControllerPhase_Windup;
    if (!(hxc_l_tmp_load_result_n62 == hxc_caxecraft_domain_ActorControllerPhase_Windup))
    {
      hxc_l_tmp_short_circuit_result_n29 = hxc_l_enemyPhase == hxc_caxecraft_domain_ActorControllerPhase_Roaring;
    }
    bool hxc_l_tmp_short_circuit_load_result_n66 = hxc_l_tmp_short_circuit_result_n29;
    bool hxc_l_tmp_short_circuit_result_n30 = hxc_l_tmp_short_circuit_load_result_n66;
    if (!hxc_l_tmp_short_circuit_load_result_n66)
    {
      hxc_l_tmp_short_circuit_result_n30 = hxc_l_enemyPhase == hxc_caxecraft_domain_ActorControllerPhase_TailSweep;
    }
    if (hxc_l_tmp_short_circuit_result_n30)
    {
      double hxc_l_y_h8f48e97215bc = hxc_l_enemy.hxc_body.hxc_y + 1.02;
      double hxc_l_z_ha2b5e5fe5a72 = hxc_l_enemy.hxc_body.hxc_z;
      double hxc_l_tmp_record_field_load_result_n72 = hxc_l_enemy.hxc_body.hxc_x;
      double hxc_l_tmp_load_result_n73 = hxc_l_y_h8f48e97215bc;
      DrawCube((struct Vector3){ .x = (float)hxc_l_tmp_record_field_load_result_n72, .y = (float)hxc_l_tmp_load_result_n73, .z = (float)hxc_l_z_ha2b5e5fe5a72 }, (float)0.20, (float)0.20, (float)0.20, (struct Color){ .r = 218, .g = 65, .b = 72, .a = 255 });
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
  int32_t hxc_l_x_hd26b5c7cc6ee = hxc_l_panel.hxc_x;
  int32_t hxc_l_y_h46395facfc87 = hxc_l_panel.hxc_y;
  int32_t hxc_l_width1_hb1779c85b664 = hxc_l_panel.hxc_width;
  int32_t hxc_l_height1_h7514c3468e61 = hxc_l_panel.hxc_height;
  struct Color hxc_l_this1_h2d274c46ab46 = (struct Color){ .r = 15, .g = 27, .b = 39, .a = 220 };
  int32_t hxc_l_tmp_load_result_n11 = hxc_l_x_hd26b5c7cc6ee;
  int32_t hxc_l_tmp_load_result_n12 = hxc_l_y_h46395facfc87;
  int32_t hxc_l_tmp_load_result_n13 = hxc_l_width1_hb1779c85b664;
  int32_t hxc_l_tmp_load_result_n14 = hxc_l_height1_h7514c3468e61;
  DrawRectangle((int32_t)hxc_l_tmp_load_result_n11, (int32_t)hxc_l_tmp_load_result_n12, (int32_t)hxc_l_tmp_load_result_n13, (int32_t)hxc_l_tmp_load_result_n14, hxc_l_this1_h2d274c46ab46);
  int32_t hxc_l_x_hb5362e46f7a5 = hxc_l_panel.hxc_x;
  int32_t hxc_l_y_h811413ae2a0a = hxc_l_panel.hxc_y;
  int32_t hxc_l_width1_ha5f1e753e79e = hxc_l_panel.hxc_width;
  int32_t hxc_l_height1_h0dde69ff39bb = hxc_l_panel.hxc_height;
  struct Color hxc_l_this1_h3736af1cd6e9 = (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 };
  int32_t hxc_l_tmp_load_result_n21 = hxc_l_x_hb5362e46f7a5;
  int32_t hxc_l_tmp_load_result_n22 = hxc_l_y_h811413ae2a0a;
  int32_t hxc_l_tmp_load_result_n23 = hxc_l_width1_ha5f1e753e79e;
  int32_t hxc_l_tmp_load_result_n24 = hxc_l_height1_h0dde69ff39bb;
  DrawRectangleLines((int32_t)hxc_l_tmp_load_result_n21, (int32_t)hxc_l_tmp_load_result_n22, (int32_t)hxc_l_tmp_load_result_n23, (int32_t)hxc_l_tmp_load_result_n24, hxc_l_this1_h3736af1cd6e9);
  int32_t hxc_l_x_h61d59cc260bc = hxc_i32_add_wrapping(hxc_l_panel.hxc_x, 30);
  int32_t hxc_l_y_ha193d9afb945 = hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 18);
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
  int32_t hxc_l_tmp_load_result_n31 = hxc_l_x_h61d59cc260bc;
  hxc_caxecraft_app_UiText_draw(hxc_l_ui, hxc_l_tmp_instance_call_argument_0_borrow_result_n30, hxc_l_tmp_load_result_n31, hxc_l_y_ha193d9afb945, 24, hxc_l_color);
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

void hxc_caxecraft_app_CaxecraftApp_drawPlayerAvatar(struct Camera3D hxc_l_camera, struct hxc_caxecraft_app_RuntimeTextureAtlasCatalog *hxc_l_runtimeTextures, double hxc_l_x, double hxc_l_y, double hxc_l_z)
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
  bool hxc_l_tmp_instance_call_result_n1 = hxc_caxecraft_app_RuntimeTextureAtlasCatalog_drawSprite(hxc_l_runtimeTextures, hxc_l_camera, (hxc_string){ (const uint8_t *)"adventure-characters", 20, true, NULL }, 3, (struct Vector3){ .x = (float)hxc_l_x, .y = (float)(hxc_l_y + 0.71), .z = (float)hxc_l_z }, 0.78, 1.42, false);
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
  const void *volatile hxc_l_gc_roots[863] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 863, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  struct hxc_array_ref *hxc_l_itemDrops = { 0 };
  struct hxc_caxecraft_domain_LevelStart hxc_l_presentStart = { 0 };
  struct hxc_caxecraft_domain_GameView hxc_l_tmp_static_call_argument_0_owner_n102 = { 0 };
  struct hxc_caxecraft_domain_LevelStart hxc_l_adventureStart = { 0 };
  struct hxc_caxecraft_app_CampaignPortalPreloadResult hxc_l_g_h4971a50beea4 = { 0 };
  hxc_string hxc_l_tmp_sys_println_string_argument_owner_n121 = { 0 };
  struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_run_hd7596e7edcd0 = { 0 };
  struct hxc_caxecraft_content_RuntimeLevelReceipt hxc_l_tmp_record_field_logicalPath_receiver_owner_n16 = { 0 };
  struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_run_h1ba34d52dc9c = { 0 };
  struct hxc_caxecraft_domain_GameView hxc_l_initialView = { 0 };
  struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_run_h1a2c73b922b9 = { 0 };
  struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_tmp_static_call_argument_2_owner_n209 = { 0 };
  struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_activeEditorTestPlay = { 0 };
  struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_ruleFailure = { 0 };
  struct hxc_caxecraft_app_CaxecraftApp_EditorTestPlayShellSnapshot hxc_l_saved = { 0 };
  hxc_string hxc_l_tmp_sys_println_string_argument_owner_n235 = { 0 };
  hxc_string hxc_l_pendingCampaignLabel = { 0 };
  struct hxc_caxecraft_content_CampaignPackageLoadResult hxc_l_g_h9bff203efd84 = { 0 };
  hxc_string hxc_l_loadProblem = { 0 };
  struct hxc_caxecraft_content_CampaignLevelLoadResult hxc_l_g_haae0c243948b = { 0 };
  struct hxc_caxecraft_content_RuntimeLevelReceipt hxc_l_tmp_record_field_logicalPath_receiver_owner_n31 = { 0 };
  struct hxc_caxecraft_content_CampaignLevelLoadError hxc_l_error = { 0 };
  struct hxc_caxecraft_domain_LevelStart hxc_l_nextStart = { 0 };
  struct hxc_caxecraft_content_CampaignPackageLoadError hxc_l_gerror = { 0 };
  struct hxc_caxecraft_domain_PlayerArrival hxc_l_arrival = { 0 };
  struct hxc_caxecraft_app_AvailableInteractionTarget hxc_l_tmp_static_call_argument_0_owner_n338 = { 0 };
  struct hxc_array_ref *hxc_l_phases = { 0 };
  hxc_string hxc_l_levelLabel = { 0 };
  struct hxc_array_ref *hxc_l_publishedEnemies = { 0 };
  struct hxc_caxecraft_app_CampaignPortalPreloadResult hxc_l_g_hde8be4c88a28 = { 0 };
  hxc_string hxc_l_tmp_sys_println_string_argument_owner_n353 = { 0 };
  hxc_string hxc_l_tmp_string_concat_left_owner_n354 = { 0 };
  hxc_string hxc_l_tmp_string_concat_left_owner_n355 = { 0 };
  hxc_string hxc_l_tmp_string_concat_right_owner_n356 = { 0 };
  hxc_string hxc_l_tmp_sys_println_string_argument_owner_n357 = { 0 };
  struct hxc_caxecraft_content_RuntimeLevelReceipt hxc_l_tmp_record_field_logicalPath_receiver_owner_n36 = { 0 };
  struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_owner_n364 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n376 = { 0 };
  hxc_string hxc_l_line_h164d1135d252 = { 0 };
  struct hxc_caxecraft_app_AvailableInteractionTarget hxc_l_g_h2a146584a899 = { 0 };
  struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_owner_n388 = { 0 };
  hxc_string hxc_l_id_h97e25aaeef62 = { 0 };
  struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_owner_n390 = { 0 };
  struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_stopped = { 0 };
  struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_instance_call_argument_0_owner_n394 = { 0 };
  struct hxc_caxecraft_app_EditorScreenAction hxc_l_editorActionForFrame = { 0 };
  struct hxc_caxecraft_domain_GameTickResult hxc_l_gameTick = { 0 };
  struct hxc_caxecraft_domain_GameTickInput hxc_l_tmp_instance_call_argument_0_owner_n436 = { 0 };
  struct hxc_array_ref *hxc_l_g1_hdf0896097797 = { 0 };
  struct hxc_caxecraft_gameplay_ItemDropState hxc_l_drop_h34abbaa70470 = { 0 };
  struct hxc_caxecraft_gameplay_ItemDropState hxc_l_tmp_array_element_owner_n441 = { 0 };
  struct hxc_optional_caxecraft_scenario_FlowTickResult hxc_l_flow = { 0 };
  struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_failure = { 0 };
  struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_owner_n447 = { 0 };
  struct hxc_caxecraft_content_RuntimeLevelReceipt hxc_l_receipt = { 0 };
  hxc_string hxc_l_tmp_static_call_argument_2_owner_n450 = { 0 };
  struct hxc_array_ref *hxc_l_g1_h110533a818ab = { 0 };
  struct hxc_caxecraft_scenario_FlowPresentationEvent hxc_l_event_h681a401b95c1 = { 0 };
  struct hxc_caxecraft_scenario_FlowPresentationEvent hxc_l_tmp_array_element_owner_n454 = { 0 };
  hxc_string hxc_l_id_ha61682dcd4f2 = { 0 };
  hxc_string hxc_l_tmp_string_concat_left_owner_n457 = { 0 };
  hxc_string hxc_l_tmp_sys_println_string_argument_owner_n458 = { 0 };
  hxc_string hxc_l_id_h064a268173ed = { 0 };
  hxc_string hxc_l_tmp_sys_println_string_argument_owner_n46 = { 0 };
  hxc_string hxc_l_effect = { 0 };
  hxc_string hxc_l_exit = { 0 };
  struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_owner_n468 = { 0 };
  hxc_string hxc_l_tmp_sys_println_string_argument_owner_n469 = { 0 };
  hxc_string hxc_l_tmp_string_concat_right_owner_n47 = { 0 };
  struct hxc_caxecraft_app_CampaignExitResolution hxc_l_g_h5be278d4648f = { 0 };
  hxc_string hxc_l_tmp_sys_println_string_argument_owner_n48 = { 0 };
  hxc_string hxc_l_detail = { 0 };
  struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_owner_n483 = { 0 };
  struct hxc_optional_caxecraft_domain_AquaticEquipment hxc_l_equipment = { 0 };
  hxc_string hxc_l_tmp_string_concat_right_owner_n49 = { 0 };
  struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_owner_n491 = { 0 };
  struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_pickedItem = { 0 };
  struct hxc_caxecraft_domain_AuthoredInventoryItemResult hxc_l_pickup_hb04ddaf82b30 = { 0 };
  struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_owner_n495 = { 0 };
  struct hxc_array_ref *hxc_l_g1_h1a6caac2e9fc = { 0 };
  struct hxc_caxecraft_domain_ActorControllerEvent hxc_l_event_h1f4492a75a2c = { 0 };
  hxc_string hxc_l_tmp_sys_println_string_argument_owner_n50 = { 0 };
  struct hxc_caxecraft_domain_ActorControllerEvent hxc_l_tmp_array_element_owner_n500 = { 0 };
  hxc_string hxc_l_drop_h02f9f9278671 = { 0 };
  struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_dropItem = { 0 };
  struct hxc_caxecraft_gameplay_ItemDropState hxc_l_tmp_static_call_argument_1_owner_n509 = { 0 };
  struct hxc_array_ref *hxc_l_initialActorPhases = { 0 };
  struct hxc_array_ref *hxc_l_actorPhases = { 0 };
  struct hxc_array_ref *hxc_l_tickEnemies = { 0 };
  struct hxc_array_ref *hxc_l_tmp_static_call_argument_3_owner_n518 = { 0 };
  struct hxc_array_ref *hxc_l_initialEnemies = { 0 };
  struct hxc_caxecraft_app_EnemyObservation hxc_l_tmp_array_element_owner_n521 = { 0 };
  struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_swordItem = { 0 };
  struct hxc_caxecraft_domain_CharacterDamageCommand hxc_l_tmp_instance_call_argument_0_owner_n526 = { 0 };
  struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_owner_n528 = { 0 };
  struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_minedItem = { 0 };
  struct hxc_caxecraft_gameplay_MiningResult hxc_l_mining = { 0 };
  struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_owner_n541 = { 0 };
  struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_owner_n544 = { 0 };
  struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_selectedItem = { 0 };
  hxc_string hxc_l_selectedItemType = { 0 };
  struct hxc_caxecraft_domain_GameView hxc_l_initialPresentation = { 0 };
  struct hxc_caxecraft_domain_LocalRecoveryResult hxc_l_recovery = { 0 };
  struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_owner_n552 = { 0 };
  hxc_string hxc_l_placementItemType = { 0 };
  struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_owner_n566 = { 0 };
  struct hxc_caxecraft_gameplay_DropCollection hxc_l_collection = { 0 };
  struct hxc_caxecraft_domain_GameView hxc_l_committedView = { 0 };
  struct hxc_optional_caxecraft_domain_AquaticEquipment hxc_l_wornEquipment = { 0 };
  struct hxc_caxecraft_app_AvailableInteractionTarget hxc_l_tmp_static_call_argument_0_owner_n572 = { 0 };
  struct hxc_array_ref *hxc_l_presentationActorPhases = { 0 };
  struct hxc_array_ref *hxc_l_presentationEnemies = { 0 };
  struct hxc_array_ref *hxc_l_dialogueActors = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n592 = { 0 };
  hxc_string hxc_l_adventureTagline = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_0_owner_n615 = { 0 };
  hxc_string hxc_l_tmp_static_call_argument_4_owner_n620 = { 0 };
  hxc_string hxc_l_tmp_static_call_argument_4_owner_n627 = { 0 };
  hxc_string hxc_l_tmp_static_call_argument_4_owner_n630 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n631 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_0_owner_n632 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n633 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_0_owner_n634 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n635 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_0_owner_n636 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n640 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_0_owner_n641 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n644 = { 0 };
  hxc_string hxc_l_tmp = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n648 = { 0 };
  hxc_string hxc_l_tmp_static_call_argument_10_owner_n649 = { 0 };
  hxc_string hxc_l_tmp_static_call_argument_3_owner_n654 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n656 = { 0 };
  hxc_string hxc_l_copiedTitle = { 0 };
  struct hxc_caxecraft_content_RuntimeContentLoadResult hxc_l_g_h14daa0fd57c5 = { 0 };
  hxc_string hxc_l_conversationSpeaker = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n713 = { 0 };
  hxc_string hxc_l_enemyAlertWords_h0ba1c40d7365 = { 0 };
  struct hxc_caxecraft_app_HudFeedbackView hxc_l_hudView1 = { 0 };
  struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_tmp_optional_null_equality_owner_n732 = { 0 };
  struct hxc_optional_caxecraft_app_LevelProblem hxc_l_tmp_optional_null_equality_owner_n734 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n740 = { 0 };
  hxc_string hxc_l_hudView4_hfc2a4bff4afa = { 0 };
  hxc_string hxc_l_hudView5 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n746 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n747 = { 0 };
  hxc_string hxc_l_hudView8 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n750 = { 0 };
  hxc_string hxc_l_hudView9 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n754 = { 0 };
  hxc_string hxc_l_hudView10 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n762 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n763 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n768 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n769 = { 0 };
  struct hxc_caxecraft_app_HudView hxc_l_hudView_h891c64cb9733 = { 0 };
  struct hxc_bytes_ref *hxc_l_canonical = { 0 };
  struct hxc_caxecraft_domain_GameView hxc_l_tmp_record_field_localPlayer_receiver_owner_n791 = { 0 };
  struct hxc_caxecraft_app_EditorTestPlayRequest hxc_l_tmp_instance_call_argument_0_owner_n794 = { 0 };
  struct hxc_caxecraft_app_EditorTestPlayStartResult hxc_l_tmp_enum_switch_subject_owner_n795 = { 0 };
  struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_tmp_static_call_argument_2_owner_n797 = { 0 };
  struct hxc_caxecraft_domain_GameView hxc_l_testView = { 0 };
  struct hxc_array_ref *hxc_l_testPhases = { 0 };
  struct hxc_array_ref *hxc_l_testEnemies = { 0 };
  struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_tmp_static_call_argument_2_owner_n806 = { 0 };
  struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_tmp_static_call_argument_2_owner_n808 = { 0 };
  struct hxc_caxecraft_app_CaxecraftApp_EditorTestPlayShellSnapshot hxc_l_snapshot = { 0 };
  struct hxc_caxecraft_app_AvailableInteractionTarget hxc_l_tmp_static_call_argument_0_owner_n823 = { 0 };
  struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_tmp_static_call_argument_2_owner_n826 = { 0 };
  struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_unfinishedEditorTestPlay = { 0 };
  struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_tmp_static_call_argument_2_owner_n828 = { 0 };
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
          hxc_optional_d8c3ad0a_destroy(&hxc_l_activeEditorTestPlay);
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
            hxc_optional_d8c3ad0a_destroy(&hxc_l_activeEditorTestPlay);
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
          hxc_optional_d8c3ad0a_destroy(&hxc_l_activeEditorTestPlay);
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
    hxc_optional_d8c3ad0a_destroy(&hxc_l_activeEditorTestPlay);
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
    hxc_optional_d8c3ad0a_destroy(&hxc_l_activeEditorTestPlay);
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
    hxc_optional_d8c3ad0a_destroy(&hxc_l_activeEditorTestPlay);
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
    hxc_optional_d8c3ad0a_destroy(&hxc_l_activeEditorTestPlay);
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
    hxc_optional_d8c3ad0a_destroy(&hxc_l_activeEditorTestPlay);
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
    hxc_optional_d8c3ad0a_destroy(&hxc_l_activeEditorTestPlay);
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
  struct hxc_caxecraft_app_RuntimeTextureAtlasCatalog *hxc_l_tmp_call_result_n188 = hxc_caxecraft_app_RuntimeTextureAtlasCatalog_load((hxc_string){ (const uint8_t *)"assets/caxecraft-runtime-assets.json", 36, true, NULL });
  hxc_l_gc_roots[98] = (const void *)hxc_l_tmp_call_result_n188;
  struct hxc_caxecraft_app_RuntimeTextureAtlasCatalog *hxc_l_loadedRuntimeTextures = hxc_l_tmp_call_result_n188;
  hxc_l_gc_roots[99] = (const void *)hxc_l_loadedRuntimeTextures;
  hxc_l_gc_roots[100] = (const void *)NULL;
  if (!(hxc_l_loadedRuntimeTextures == NULL))
  {
    hxc_l_gc_roots[101] = (const void *)hxc_l_loadedRuntimeTextures;
    struct hxc_caxecraft_app_RuntimeTextureAtlasCatalog *hxc_l_runtimeTextures = hxc_l_loadedRuntimeTextures;
    struct hxc_caxecraft_app_RuntimeVoxelModelCatalog *hxc_l_tmp_managed_class_result_n208 = NULL;
    if (hxc_gc_allocate(&hxc_program_gc, &hxc_caxecraft_app_RuntimeVoxelModelCatalog_descriptor, (void **)&hxc_l_tmp_managed_class_result_n208) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[102] = (const void *)hxc_l_tmp_managed_class_result_n208;
    hxc_compiler_constructor_caxecraft_app_RuntimeVoxelModelCatalog(hxc_l_tmp_managed_class_result_n208);
    hxc_l_gc_roots[103] = (const void *)hxc_l_tmp_managed_class_result_n208;
    struct hxc_caxecraft_app_RuntimeVoxelModelCatalog *hxc_l_runtimeModels = hxc_l_tmp_managed_class_result_n208;
    struct hxc_caxecraft_app_VoxelFrameAnimationPlayer hxc_l_tmp_object_storage_n86 = { 0 };
    struct hxc_caxecraft_app_VoxelFrameAnimationPlayer *hxc_l_tmp_class_object_address_n209 = &hxc_l_tmp_object_storage_n86;
    hxc_compiler_constructor_caxecraft_app_VoxelFrameAnimationPlayer(hxc_l_tmp_class_object_address_n209);
    struct hxc_caxecraft_app_VoxelFrameAnimationPlayer *hxc_l_modelAnimations = hxc_l_tmp_class_object_address_n209;
    double hxc_l_cameraWaterBlend = 0.0;
    enum hxc_caxecraft_domain_PlayerCameraMode hxc_l_cameraMode = hxc_caxecraft_domain_PlayerCameraMode_FirstPerson;
    bool hxc_l_debugHudVisible = false;
    struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n211 = hxc_l_contentRegistry;
    hxc_l_gc_roots[104] = (const void *)hxc_l_tmp_load_result_n211;
    if (hxc_l_tmp_load_result_n211 == NULL)
    {
      abort();
    }
    struct hxc_compiler_interface_dispatch_caxecraft_scenario_ScenarioContentRegistry_value hxc_l_tmp_interface_value_n212 = (struct hxc_compiler_interface_dispatch_caxecraft_scenario_ScenarioContentRegistry_value){ .object = hxc_l_tmp_load_result_n211, .table = &hxc_itable_compiler_interface_dispatch_caxecraft_content_RuntimeContentRegistry_itable_layout_caxecraf_hb3f384641e1a61bf };
    hxc_l_gc_roots[105] = (const void *)hxc_l_tmp_interface_value_n212.object;
    struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_call_result_n213 = hxc_caxecraft_gameplay_StarterKit_starterInventory(hxc_l_tmp_interface_value_n212);
    hxc_l_inventory = hxc_l_tmp_call_result_n213;
    struct hxc_optional_caxecraft_app_ConversationState hxc_l_conversation = (struct hxc_optional_caxecraft_app_ConversationState){ .hxc_has_value = false };
    hxc_l_activeDialogue = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_retain(hxc_l_activeDialogue) != HXC_STATUS_OK)
    {
      abort();
    }
    struct hxc_array_ref *hxc_l_tmp_array_create_result_n214 = NULL;
    if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(hxc_string), _Alignof(hxc_string), NULL, hxc_array_4c9e169c_element_copy, hxc_array_4c9e169c_element_assign, hxc_array_4c9e169c_element_destroy }, &hxc_l_tmp_array_create_result_n214) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_waitingTalks = hxc_l_tmp_array_create_result_n214;
    hxc_l_latestJournalId = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_retain(hxc_l_latestJournalId) != HXC_STATUS_OK)
    {
      abort();
    }
    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n215 = hxc_l_initialLevel;
    hxc_l_gc_roots[106] = (const void *)hxc_l_tmp_load_result_n215;
    if (hxc_l_tmp_load_result_n215 == NULL)
    {
      abort();
    }
    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n216 = (*hxc_l_tmp_load_result_n215).hxc_levelPresentation;
    hxc_l_gc_roots[107] = (const void *)hxc_l_tmp_class_field_load_result_n216;
    if (hxc_l_tmp_class_field_load_result_n216 == NULL)
    {
      abort();
    }
    hxc_string hxc_l_tmp_class_field_load_result_n217 = (*hxc_l_tmp_class_field_load_result_n216).hxc_startingObjective;
    hxc_l_currentObjectiveId = hxc_l_tmp_class_field_load_result_n217;
    if (hxc_string_retain(hxc_l_currentObjectiveId) != HXC_STATUS_OK)
    {
      abort();
    }
    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n218 = hxc_l_initialSession;
    hxc_l_gc_roots[108] = (const void *)hxc_l_tmp_load_result_n218;
    hxc_l_gc_roots[109] = (const void *)hxc_l_initialLevel;
    struct hxc_caxecraft_app_AvailableInteractionTarget hxc_l_tmp_call_result_n220 = hxc_caxecraft_app_AvailableInteraction_nearestAvailableInteraction(hxc_l_tmp_load_result_n218, hxc_l_initialLevel);
    hxc_l_tmp_static_call_argument_0_owner_n97 = hxc_l_tmp_call_result_n220;
    enum hxc_caxecraft_app_InteractionPrompt hxc_l_tmp_call_result_n222 = hxc_caxecraft_app_AvailableInteraction_promptForAvailableInteraction(hxc_l_tmp_static_call_argument_0_owner_n97);
    enum hxc_caxecraft_app_InteractionPrompt hxc_l_availableInteractionPrompt = hxc_l_tmp_call_result_n222;
    hxc_l_enemies = hxc_l_initialEnemies;
    if (hxc_array_ref_retain(hxc_l_enemies) != HXC_STATUS_OK)
    {
      abort();
    }
    struct hxc_caxecraft_gameplay_SwordCombatState hxc_l_swordCombat = (struct hxc_caxecraft_gameplay_SwordCombatState){ .hxc_cooldownTicks = 0 };
    struct hxc_array_ref *hxc_l_tmp_array_create_result_n225 = NULL;
    if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(struct hxc_caxecraft_gameplay_ItemDropState), _Alignof(struct hxc_caxecraft_gameplay_ItemDropState), NULL, hxc_array_7ef113d8_element_copy, hxc_array_7ef113d8_element_assign, hxc_array_7ef113d8_element_destroy }, &hxc_l_tmp_array_create_result_n225) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_itemDrops = hxc_l_tmp_array_create_result_n225;
    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n226 = hxc_l_initialSession;
    hxc_l_gc_roots[110] = (const void *)hxc_l_tmp_load_result_n226;
    if (hxc_l_tmp_load_result_n226 == NULL)
    {
      abort();
    }
    struct hxc_caxecraft_domain_GameView hxc_l_tmp_instance_call_result_n227 = hxc_caxecraft_domain_GameSession_view(hxc_l_tmp_load_result_n226);
    hxc_l_tmp_static_call_argument_0_owner_n102 = hxc_l_tmp_instance_call_result_n227;
    struct hxc_caxecraft_domain_GameView hxc_l_tmp_static_call_argument_0_borrow_result_n228 = hxc_l_tmp_static_call_argument_0_owner_n102;
    struct hxc_array_ref *hxc_l_tmp_load_result_n229 = hxc_l_itemDrops;
    struct hxc_caxecraft_domain_LevelStart hxc_l_tmp_call_result_n231 = hxc_caxecraft_domain_PlayerBelongings_levelStart(hxc_l_tmp_static_call_argument_0_borrow_result_n228, hxc_l_tmp_load_result_n229, hxc_l_inventory);
    hxc_l_presentStart = hxc_l_tmp_call_result_n231;
    hxc_l_adventureStart = hxc_l_presentStart;
    if (hxc_record_c4001759_retain(&hxc_l_adventureStart) != HXC_STATUS_OK)
    {
      abort();
    }
    struct hxc_caxecraft_app_UnsavedBuilding hxc_l_tmp_object_storage_n105 = { 0 };
    struct hxc_caxecraft_app_UnsavedBuilding *hxc_l_tmp_class_object_address_n233 = &hxc_l_tmp_object_storage_n105;
    hxc_compiler_constructor_caxecraft_app_UnsavedBuilding(hxc_l_tmp_class_object_address_n233);
    struct hxc_caxecraft_app_UnsavedBuilding *hxc_l_unsavedBuilding = hxc_l_tmp_class_object_address_n233;
    struct hxc_caxecraft_app_PauseMenu hxc_l_tmp_object_storage_n107 = { 0 };
    struct hxc_caxecraft_app_PauseMenu *hxc_l_tmp_class_object_address_n234 = &hxc_l_tmp_object_storage_n107;
    hxc_compiler_constructor_caxecraft_app_PauseMenu(hxc_l_tmp_class_object_address_n234);
    struct hxc_caxecraft_app_PauseMenu *hxc_l_pauseMenu = hxc_l_tmp_class_object_address_n234;
    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n235 = hxc_l_initialLevel;
    hxc_l_gc_roots[111] = (const void *)hxc_l_tmp_load_result_n235;
    if (hxc_l_tmp_load_result_n235 == NULL)
    {
      abort();
    }
    struct hxc_caxecraft_scenario_ScenarioTransform hxc_l_tmp_class_field_load_result_n236 = (*hxc_l_tmp_load_result_n235).hxc_playerSpawn;
    struct hxc_caxecraft_domain_CompanionPoint hxc_l_tmp_call_result_n237 = hxc_caxecraft_app_SpawnCameraHeading_headingForSpawn(hxc_l_tmp_class_field_load_result_n236);
    struct hxc_caxecraft_domain_CompanionPoint hxc_l_initialHeading = hxc_l_tmp_call_result_n237;
    double hxc_l_lookX = hxc_l_initialHeading.hxc_x;
    double hxc_l_lookY = hxc_l_initialHeading.hxc_y;
    double hxc_l_lookZ = hxc_l_initialHeading.hxc_z;
    double hxc_l_accumulator = 0.0;
    struct hxc_caxecraft_app_MotionHistory hxc_l_tmp_call_result_n242 = hxc_caxecraft_app_MotionInterpolation_start(hxc_l_initialPresentation.hxc_localPlayer.hxc_body);
    struct hxc_caxecraft_app_MotionHistory hxc_l_motionHistory = hxc_l_tmp_call_result_n242;
    hxc_l_gc_roots[112] = (const void *)NULL;
    struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_preparedPortal = NULL;
    hxc_l_gc_roots[113] = (const void *)hxc_l_campaign;
    struct hxc_caxecraft_content_CampaignManifest *hxc_l_initialCampaign = hxc_l_campaign;
    hxc_l_gc_roots[114] = (const void *)hxc_l_campaignLevel;
    struct hxc_caxecraft_content_CampaignLevel *hxc_l_initialCampaignLevel = hxc_l_campaignLevel;
    struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n245 = hxc_l_initialCampaign;
    hxc_l_gc_roots[115] = (const void *)hxc_l_tmp_load_result_n245;
    hxc_l_gc_roots[116] = (const void *)NULL;
    bool hxc_l_tmp_short_circuit_result_n117 = hxc_l_tmp_load_result_n245 != NULL;
    if (hxc_l_tmp_load_result_n245 != NULL)
    {
      hxc_l_gc_roots[118] = (const void *)hxc_l_initialCampaignLevel;
      hxc_l_gc_roots[119] = (const void *)NULL;
      hxc_l_tmp_short_circuit_result_n117 = hxc_l_initialCampaignLevel != NULL;
    }
    if (hxc_l_tmp_short_circuit_result_n117)
    {
      int32_t hxc_l_tmp_record_field_load_result_n248 = hxc_l_initialPresentation.hxc_localPlayer.hxc_id;
      int32_t hxc_l_tmp_record_field_load_result_n249 = hxc_l_initialPresentation.hxc_localPlayer.hxc_vitals.hxc_health;
      struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n250 = hxc_l_contentRegistry;
      hxc_l_gc_roots[120] = (const void *)hxc_l_tmp_load_result_n250;
      if (hxc_l_tmp_load_result_n250 == NULL)
      {
        abort();
      }
      struct hxc_caxecraft_domain_AquaticProfile hxc_l_tmp_instance_call_result_n251 = hxc_caxecraft_content_RuntimeContentRegistry_defaultAquaticProfile(hxc_l_tmp_load_result_n250);
      struct hxc_caxecraft_content_LevelPlayerOptions hxc_l_portalPlayer = (struct hxc_caxecraft_content_LevelPlayerOptions){ .hxc_aquaticProfile = hxc_l_tmp_instance_call_result_n251, .hxc_entityId = hxc_l_tmp_record_field_load_result_n248, .hxc_initialHealth = hxc_l_tmp_record_field_load_result_n249 };
      struct hxc_caxecraft_content_ContentPackageStore *hxc_l_tmp_load_result_n253 = hxc_l_contentStore;
      hxc_l_gc_roots[121] = (const void *)hxc_l_tmp_load_result_n253;
      struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n254 = hxc_l_initialCampaign;
      hxc_l_gc_roots[122] = (const void *)hxc_l_tmp_load_result_n254;
      struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n255 = hxc_l_initialCampaignLevel;
      hxc_l_gc_roots[123] = (const void *)hxc_l_tmp_load_result_n255;
      struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n256 = hxc_l_initialLevel;
      hxc_l_gc_roots[124] = (const void *)hxc_l_tmp_load_result_n256;
      struct hxc_caxecraft_content_ContentGenerationSequence *hxc_l_tmp_load_result_n257 = hxc_l_generationSequence;
      hxc_l_gc_roots[125] = (const void *)hxc_l_tmp_load_result_n257;
      if (hxc_l_tmp_load_result_n257 == NULL)
      {
        abort();
      }
      int32_t hxc_l_tmp_instance_call_result_n258 = hxc_caxecraft_content_ContentGenerationSequence_allocate(hxc_l_tmp_load_result_n257);
      struct hxc_caxecraft_content_LevelPlayerOptions hxc_l_tmp_load_result_n259 = hxc_l_portalPlayer;
      hxc_l_gc_roots[126] = (const void *)(struct hxc_caxecraft_app_CampaignPortalPreloadRequest){ .hxc_campaign = hxc_l_tmp_load_result_n254, .hxc_nextGeneration = hxc_l_tmp_instance_call_result_n258, .hxc_playerOptions = hxc_l_tmp_load_result_n259, .hxc_sourceLevel = hxc_l_tmp_load_result_n255, .hxc_sourceView = hxc_l_tmp_load_result_n256, .hxc_store = hxc_l_tmp_load_result_n253 }.hxc_campaign;
      hxc_l_gc_roots[127] = (const void *)(struct hxc_caxecraft_app_CampaignPortalPreloadRequest){ .hxc_campaign = hxc_l_tmp_load_result_n254, .hxc_nextGeneration = hxc_l_tmp_instance_call_result_n258, .hxc_playerOptions = hxc_l_tmp_load_result_n259, .hxc_sourceLevel = hxc_l_tmp_load_result_n255, .hxc_sourceView = hxc_l_tmp_load_result_n256, .hxc_store = hxc_l_tmp_load_result_n253 }.hxc_sourceLevel;
      hxc_l_gc_roots[128] = (const void *)(struct hxc_caxecraft_app_CampaignPortalPreloadRequest){ .hxc_campaign = hxc_l_tmp_load_result_n254, .hxc_nextGeneration = hxc_l_tmp_instance_call_result_n258, .hxc_playerOptions = hxc_l_tmp_load_result_n259, .hxc_sourceLevel = hxc_l_tmp_load_result_n255, .hxc_sourceView = hxc_l_tmp_load_result_n256, .hxc_store = hxc_l_tmp_load_result_n253 }.hxc_sourceView;
      hxc_l_gc_roots[129] = (const void *)(struct hxc_caxecraft_app_CampaignPortalPreloadRequest){ .hxc_campaign = hxc_l_tmp_load_result_n254, .hxc_nextGeneration = hxc_l_tmp_instance_call_result_n258, .hxc_playerOptions = hxc_l_tmp_load_result_n259, .hxc_sourceLevel = hxc_l_tmp_load_result_n255, .hxc_sourceView = hxc_l_tmp_load_result_n256, .hxc_store = hxc_l_tmp_load_result_n253 }.hxc_store;
      hxc_l_gc_roots[130] = (const void *)hxc_l_contentRegistry;
      struct hxc_compiler_interface_dispatch_caxecraft_scenario_ScenarioContentRegistry_value hxc_l_tmp_interface_value_n262 = (struct hxc_compiler_interface_dispatch_caxecraft_scenario_ScenarioContentRegistry_value){ .object = hxc_l_contentRegistry, .table = &hxc_itable_compiler_interface_dispatch_caxecraft_content_RuntimeContentRegistry_itable_layout_caxecraf_hb3f384641e1a61bf };
      hxc_l_gc_roots[131] = (const void *)hxc_l_tmp_interface_value_n262.object;
      hxc_l_gc_roots[132] = (const void *)hxc_l_contentRegistry;
      struct hxc_compiler_interface_dispatch_caxecraft_content_LevelContentResolver_value hxc_l_tmp_interface_value_n264 = (struct hxc_compiler_interface_dispatch_caxecraft_content_LevelContentResolver_value){ .object = hxc_l_contentRegistry, .table = &hxc_itable_compiler_interface_dispatch_caxecraft_content_RuntimeContentRegistry_itable_layout_caxecraf_h82ca4f24ca7a7b5a };
      hxc_l_gc_roots[133] = (const void *)hxc_l_tmp_interface_value_n264.object;
      struct hxc_caxecraft_app_CampaignPortalPreloadResult hxc_l_tmp_call_result_n265 = hxc_caxecraft_app_CampaignPortal_preloadCampaignPortal((struct hxc_caxecraft_app_CampaignPortalPreloadRequest){ .hxc_campaign = hxc_l_tmp_load_result_n254, .hxc_nextGeneration = hxc_l_tmp_instance_call_result_n258, .hxc_playerOptions = hxc_l_tmp_load_result_n259, .hxc_sourceLevel = hxc_l_tmp_load_result_n255, .hxc_sourceView = hxc_l_tmp_load_result_n256, .hxc_store = hxc_l_tmp_load_result_n253 }, hxc_l_tmp_interface_value_n262, hxc_l_tmp_interface_value_n264);
      hxc_l_gc_roots[134] = hxc_l_tmp_call_result_n265.hxc_tag == hxc_caxecraft_app_CampaignPortalPreloadResult_CampaignPortalReady ? (const void *)hxc_l_tmp_call_result_n265.hxc_payload.hxc_CampaignPortalReady.hxc_portal : NULL;
      hxc_l_g_h4971a50beea4 = hxc_l_tmp_call_result_n265;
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
            struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_tmp_enum_payload_project_n268 = hxc_l_g_h4971a50beea4.hxc_payload.hxc_CampaignPortalReady.hxc_portal;
            hxc_l_gc_roots[137] = (const void *)hxc_l_tmp_enum_payload_project_n268;
            struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_portal_h423f874430b6 = hxc_l_tmp_enum_payload_project_n268;
            hxc_l_gc_roots[138] = (const void *)hxc_l_portal_h423f874430b6;
            hxc_l_preparedPortal = hxc_l_portal_h423f874430b6;
            struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_tmp_load_result_n270 = hxc_l_portal_h423f874430b6;
            hxc_l_gc_roots[139] = (const void *)hxc_l_tmp_load_result_n270;
            if (hxc_l_tmp_load_result_n270 == NULL)
            {
              abort();
            }
            struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_class_field_load_result_n271 = (*hxc_l_tmp_load_result_n270).hxc_destinationValue;
            hxc_l_gc_roots[140] = (const void *)hxc_l_tmp_class_field_load_result_n271;
            if (hxc_l_tmp_class_field_load_result_n271 == NULL)
            {
              abort();
            }
            hxc_string hxc_l_tmp_class_field_load_result_n272 = (*hxc_l_tmp_class_field_load_result_n271).hxc_id;
            hxc_string hxc_l_tmp_string_concat_result_n273 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
            if (hxc_string_concat_ref((hxc_string){ (const uint8_t *)"caxecraft: campaign-portal=", 27, true, NULL }, hxc_l_tmp_class_field_load_result_n272, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n273) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_tmp_sys_println_string_argument_owner_n121 = hxc_l_tmp_string_concat_result_n273;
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
              hxc_optional_d8c3ad0a_destroy(&hxc_l_activeEditorTestPlay);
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
    enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n276 = hxc_caxecraft_app_AppScreen_initialScreen(hxc_l_showInitialTitle);
    enum hxc_caxecraft_app_AppScreen hxc_l_screen = hxc_l_tmp_call_result_n276;
    bool hxc_l_tmp_call_result_n278 = hxc_caxecraft_app_AppScreen_capturesPointer(hxc_l_screen);
    if (hxc_l_tmp_call_result_n278)
    {
      DisableCursor();
    }
    bool hxc_l_quit = false;
    bool hxc_l_levelFault = false;
    bool hxc_l_myWorldsHighlighted = false;
    int32_t hxc_l_frameCount = 0;
    int32_t hxc_l_placementBlockedFrames = 0;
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
    struct hxc_caxecraft_app_FlightControl hxc_l_tmp_object_storage_n145 = { 0 };
    struct hxc_caxecraft_app_FlightControl *hxc_l_tmp_class_object_address_n279 = &hxc_l_tmp_object_storage_n145;
    hxc_compiler_constructor_caxecraft_app_FlightControl(hxc_l_tmp_class_object_address_n279);
    struct hxc_caxecraft_app_FlightControl *hxc_l_flightControl = hxc_l_tmp_class_object_address_n279;
    bool hxc_l_stickRan = false;
    struct hxc_caxecraft_app_LevelProblemBoard hxc_l_tmp_object_storage_n148 = { 0 };
    struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_class_object_address_n280 = &hxc_l_tmp_object_storage_n148;
    hxc_compiler_constructor_caxecraft_app_LevelProblemBoard(hxc_l_tmp_class_object_address_n280);
    struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_levelProblems = hxc_l_tmp_class_object_address_n280;
    struct hxc_caxecraft_app_ShortSigns hxc_l_tmp_object_storage_n150 = { 0 };
    struct hxc_caxecraft_app_ShortSigns *hxc_l_tmp_class_object_address_n281 = &hxc_l_tmp_object_storage_n150;
    hxc_compiler_constructor_caxecraft_app_ShortSigns(hxc_l_tmp_class_object_address_n281);
    struct hxc_caxecraft_app_ShortSigns *hxc_l_shortSigns = hxc_l_tmp_class_object_address_n281;
    bool hxc_l_enemyAlertIsShown = false;
    struct hxc_caxecraft_audio_GameAudio *hxc_l_tmp_call_result_n282 = hxc_caxecraft_app_GameSound_openGameAudio();
    hxc_l_gc_roots[141] = (const void *)hxc_l_tmp_call_result_n282;
    struct hxc_caxecraft_audio_GameAudio *hxc_l_audio = hxc_l_tmp_call_result_n282;
    bool hxc_l_closeRequested = false;
    while (1)
    {
      if (!!hxc_l_quit)
      {
        break;
      }
      bool hxc_l_tmp_native_call_result_n284 = WindowShouldClose();
      if (hxc_l_tmp_native_call_result_n284)
      {
        hxc_l_closeRequested = true;
      }
      bool hxc_l_tmp_load_result_n285 = hxc_l_closeRequested;
      bool hxc_l_tmp_short_circuit_result_n154 = hxc_l_tmp_load_result_n285;
      if (hxc_l_tmp_load_result_n285)
      {
        hxc_l_tmp_short_circuit_result_n154 = hxc_l_screen != hxc_caxecraft_app_AppScreen_EditorTestPlay;
      }
      if (hxc_l_tmp_short_circuit_result_n154)
      {
        hxc_l_gc_roots[152] = (const void *)hxc_l_editorScreen;
        struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_openWorld = hxc_l_editorScreen;
        struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n290 = hxc_l_openWorld;
        hxc_l_gc_roots[153] = (const void *)hxc_l_tmp_load_result_n290;
        hxc_l_gc_roots[154] = (const void *)NULL;
        bool hxc_l_tmp_short_circuit_result_n156 = hxc_l_tmp_load_result_n290 == NULL;
        if (!(hxc_l_tmp_load_result_n290 == NULL))
        {
          bool hxc_l_tmp_call_result_n292 = hxc_caxecraft_app_AppScreen_showsEditor(hxc_l_screen);
          hxc_l_tmp_short_circuit_result_n156 = !hxc_l_tmp_call_result_n292;
        }
        bool hxc_l_tmp_short_circuit_load_result_n293 = hxc_l_tmp_short_circuit_result_n156;
        bool hxc_l_tmp_short_circuit_result_n157 = hxc_l_tmp_short_circuit_load_result_n293;
        if (!hxc_l_tmp_short_circuit_load_result_n293)
        {
          struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n294 = hxc_l_openWorld;
          hxc_l_gc_roots[155] = (const void *)hxc_l_tmp_load_result_n294;
          if (hxc_l_tmp_load_result_n294 == NULL)
          {
            abort();
          }
          bool hxc_l_tmp_instance_call_result_n295 = hxc_caxecraft_app_CaxecraftEditorScreen_mayCloseGame(hxc_l_tmp_load_result_n294);
          hxc_l_tmp_short_circuit_result_n157 = hxc_l_tmp_instance_call_result_n295;
        }
        if (hxc_l_tmp_short_circuit_result_n157)
        {
          break;
        }
        else
        {
          hxc_l_closeRequested = false;
        }
      }
      bool hxc_l_tmp_call_result_n298 = hxc_caxecraft_app_AppScreen_showsMyWorlds(hxc_l_screen);
      bool hxc_l_myWorldsAtFrameStart = hxc_l_tmp_call_result_n298;
      if (hxc_l_screen == hxc_caxecraft_app_AppScreen_EditorTestPlay)
      {
        hxc_l_gc_roots[156] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_runtime : NULL;
        hxc_l_gc_roots[157] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
        hxc_l_gc_roots[158] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
        hxc_l_gc_roots[159] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
        hxc_l_gc_roots[160] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
        hxc_l_run_hd7596e7edcd0 = hxc_l_activeEditorTestPlay;
        if (hxc_optional_d8c3ad0a_retain(&hxc_l_run_hd7596e7edcd0) != HXC_STATUS_OK)
        {
          abort();
        }
        struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_tmp_load_result_n302 = hxc_l_run_hd7596e7edcd0;
        hxc_l_gc_roots[161] = hxc_l_tmp_load_result_n302.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n302.hxc_value.hxc_runtime : NULL;
        hxc_l_gc_roots[162] = hxc_l_tmp_load_result_n302.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n302.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
        hxc_l_gc_roots[163] = hxc_l_tmp_load_result_n302.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n302.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
        hxc_l_gc_roots[164] = hxc_l_tmp_load_result_n302.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n302.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
        hxc_l_gc_roots[165] = hxc_l_tmp_load_result_n302.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n302.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
        bool hxc_l_tmp_short_circuit_result_n160 = !hxc_l_tmp_load_result_n302.hxc_has_value;
        if (!!hxc_l_tmp_load_result_n302.hxc_has_value)
        {
          struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_tmp_load_result_n303 = hxc_l_run_hd7596e7edcd0;
          hxc_l_gc_roots[171] = hxc_l_tmp_load_result_n303.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n303.hxc_value.hxc_runtime : NULL;
          hxc_l_gc_roots[172] = hxc_l_tmp_load_result_n303.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n303.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
          hxc_l_gc_roots[173] = hxc_l_tmp_load_result_n303.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n303.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
          hxc_l_gc_roots[174] = hxc_l_tmp_load_result_n303.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n303.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
          hxc_l_gc_roots[175] = hxc_l_tmp_load_result_n303.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n303.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
          if (!hxc_l_tmp_load_result_n303.hxc_has_value)
          {
            abort();
          }
          hxc_l_gc_roots[176] = (const void *)hxc_l_tmp_load_result_n303.hxc_value.hxc_runtime;
          hxc_l_gc_roots[177] = (const void *)hxc_l_tmp_load_result_n303.hxc_value.hxc_snapshot.hxc_campaignLevel;
          hxc_l_gc_roots[178] = (const void *)hxc_l_tmp_load_result_n303.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel;
          hxc_l_gc_roots[179] = (const void *)hxc_l_tmp_load_result_n303.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal;
          hxc_l_gc_roots[180] = (const void *)hxc_l_tmp_load_result_n303.hxc_value.hxc_snapshot.hxc_preparedPortal;
          struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_optional_record_field_project_n305 = hxc_l_tmp_load_result_n303.hxc_value.hxc_runtime;
          hxc_l_gc_roots[181] = (const void *)hxc_l_tmp_optional_record_field_project_n305;
          if (hxc_l_tmp_optional_record_field_project_n305 == NULL)
          {
            abort();
          }
          struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_class_field_load_result_n306 = (*hxc_l_tmp_optional_record_field_project_n305).hxc_active;
          hxc_l_gc_roots[182] = (const void *)hxc_l_tmp_class_field_load_result_n306;
          hxc_l_gc_roots[183] = (const void *)NULL;
          hxc_l_tmp_short_circuit_result_n160 = hxc_l_tmp_class_field_load_result_n306 == NULL;
        }
        if (hxc_l_tmp_short_circuit_result_n160)
        {
          if (hxc_io_println((hxc_string){ (const uint8_t *)"caxecraft: editor Test Play lost its disposable runtime", 55, true, NULL }) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_l_levelFault = true;
        }
        hxc_optional_d8c3ad0a_destroy(&hxc_l_run_hd7596e7edcd0);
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
      bool hxc_l_tmp_call_result_n311 = hxc_caxecraft_app_AppScreen_showsLoading(hxc_l_screen);
      bool hxc_l_loadingAtFrameStart = hxc_l_tmp_call_result_n311;
      hxc_l_gc_roots[184] = (const void *)hxc_l_activeLevel;
      struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_frameLevelOwner = hxc_l_activeLevel;
      if (hxc_l_screen == hxc_caxecraft_app_AppScreen_EditorTestPlay)
      {
        hxc_l_gc_roots[185] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_runtime : NULL;
        hxc_l_gc_roots[186] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
        hxc_l_gc_roots[187] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
        hxc_l_gc_roots[188] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
        hxc_l_gc_roots[189] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
        hxc_l_run_h1ba34d52dc9c = hxc_l_activeEditorTestPlay;
        if (hxc_optional_d8c3ad0a_retain(&hxc_l_run_h1ba34d52dc9c) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_gc_roots[190] = hxc_l_run_h1ba34d52dc9c.hxc_has_value ? (const void *)hxc_l_run_h1ba34d52dc9c.hxc_value.hxc_runtime : NULL;
        hxc_l_gc_roots[191] = hxc_l_run_h1ba34d52dc9c.hxc_has_value ? (const void *)hxc_l_run_h1ba34d52dc9c.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
        hxc_l_gc_roots[192] = hxc_l_run_h1ba34d52dc9c.hxc_has_value ? (const void *)hxc_l_run_h1ba34d52dc9c.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
        hxc_l_gc_roots[193] = hxc_l_run_h1ba34d52dc9c.hxc_has_value ? (const void *)hxc_l_run_h1ba34d52dc9c.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
        hxc_l_gc_roots[194] = hxc_l_run_h1ba34d52dc9c.hxc_has_value ? (const void *)hxc_l_run_h1ba34d52dc9c.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
        if (hxc_l_run_h1ba34d52dc9c.hxc_has_value)
        {
          struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_tmp_load_result_n317 = hxc_l_run_h1ba34d52dc9c;
          hxc_l_gc_roots[202] = hxc_l_tmp_load_result_n317.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n317.hxc_value.hxc_runtime : NULL;
          hxc_l_gc_roots[203] = hxc_l_tmp_load_result_n317.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n317.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
          hxc_l_gc_roots[204] = hxc_l_tmp_load_result_n317.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n317.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
          hxc_l_gc_roots[205] = hxc_l_tmp_load_result_n317.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n317.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
          hxc_l_gc_roots[206] = hxc_l_tmp_load_result_n317.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n317.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
          if (!hxc_l_tmp_load_result_n317.hxc_has_value)
          {
            abort();
          }
          hxc_l_gc_roots[207] = (const void *)hxc_l_tmp_load_result_n317.hxc_value.hxc_runtime;
          hxc_l_gc_roots[208] = (const void *)hxc_l_tmp_load_result_n317.hxc_value.hxc_snapshot.hxc_campaignLevel;
          hxc_l_gc_roots[209] = (const void *)hxc_l_tmp_load_result_n317.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel;
          hxc_l_gc_roots[210] = (const void *)hxc_l_tmp_load_result_n317.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal;
          hxc_l_gc_roots[211] = (const void *)hxc_l_tmp_load_result_n317.hxc_value.hxc_snapshot.hxc_preparedPortal;
          struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_optional_record_field_project_n319 = hxc_l_tmp_load_result_n317.hxc_value.hxc_runtime;
          hxc_l_gc_roots[212] = (const void *)hxc_l_tmp_optional_record_field_project_n319;
          if (hxc_l_tmp_optional_record_field_project_n319 == NULL)
          {
            abort();
          }
          struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_class_field_load_result_n320 = (*hxc_l_tmp_optional_record_field_project_n319).hxc_active;
          hxc_l_gc_roots[213] = (const void *)hxc_l_tmp_class_field_load_result_n320;
          struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_testLevel_h5106620226d6 = hxc_l_tmp_class_field_load_result_n320;
          hxc_l_gc_roots[214] = (const void *)hxc_l_testLevel_h5106620226d6;
          hxc_l_gc_roots[215] = (const void *)NULL;
          if (hxc_l_testLevel_h5106620226d6 != NULL)
          {
            hxc_l_gc_roots[216] = (const void *)hxc_l_testLevel_h5106620226d6;
            hxc_l_frameLevelOwner = hxc_l_testLevel_h5106620226d6;
          }
        }
        hxc_optional_d8c3ad0a_destroy(&hxc_l_run_h1ba34d52dc9c);
      }
      struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_load_result_n323 = hxc_l_frameLevelOwner;
      hxc_l_gc_roots[195] = (const void *)hxc_l_tmp_load_result_n323;
      if (hxc_l_tmp_load_result_n323 == NULL)
      {
        abort();
      }
      struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_class_field_load_result_n324 = (*hxc_l_tmp_load_result_n323).hxc_activeView;
      hxc_l_gc_roots[196] = (const void *)hxc_l_tmp_class_field_load_result_n324;
      struct hxc_caxecraft_app_PlayableLevelView *hxc_l_levelView_h13a3dcf678d7 = hxc_l_tmp_class_field_load_result_n324;
      hxc_l_gc_roots[197] = (const void *)hxc_l_frameLevelOwner;
      struct hxc_caxecraft_content_ActiveContent *hxc_l_tmp_class_field_load_result_n326 = (*hxc_l_frameLevelOwner).hxc_content;
      hxc_l_gc_roots[198] = (const void *)hxc_l_tmp_class_field_load_result_n326;
      if (hxc_l_tmp_class_field_load_result_n326 == NULL)
      {
        abort();
      }
      struct hxc_caxecraft_content_LoadedContentGeneration *hxc_l_tmp_class_field_load_result_n327 = (*hxc_l_tmp_class_field_load_result_n326).hxc_active;
      hxc_l_gc_roots[199] = (const void *)hxc_l_tmp_class_field_load_result_n327;
      if (hxc_l_tmp_class_field_load_result_n327 == NULL)
      {
        abort();
      }
      struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_class_field_load_result_n328 = (*hxc_l_tmp_class_field_load_result_n327).hxc_ownedSession;
      hxc_l_gc_roots[200] = (const void *)hxc_l_tmp_class_field_load_result_n328;
      struct hxc_caxecraft_domain_GameSession *hxc_l_session = hxc_l_tmp_class_field_load_result_n328;
      struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n329 = hxc_l_session;
      hxc_l_gc_roots[201] = (const void *)hxc_l_tmp_load_result_n329;
      if (hxc_l_tmp_load_result_n329 == NULL)
      {
        abort();
      }
      struct hxc_caxecraft_domain_GameView hxc_l_tmp_instance_call_result_n330 = hxc_caxecraft_domain_GameSession_view(hxc_l_tmp_load_result_n329);
      hxc_l_initialView = hxc_l_tmp_instance_call_result_n330;
      if (!hxc_l_initialView.hxc_valid)
      {
        hxc_l_levelFault = true;
      }
      struct hxc_caxecraft_domain_Character hxc_l_character = hxc_l_initialView.hxc_localPlayer;
      bool hxc_l_recapturedThisFrame = false;
      bool hxc_l_resetMotionThisFrame = false;
      float hxc_l_tmp_native_call_result_n333 = GetFrameTime();
      double hxc_l_frameSeconds = (double)hxc_l_tmp_native_call_result_n333;
      if (hxc_l_frameSeconds > 0.25)
      {
        hxc_l_frameSeconds = 0.25;
      }
      struct hxc_caxecraft_audio_GameAudio *hxc_l_tmp_load_result_n335 = hxc_l_audio;
      hxc_l_gc_roots[217] = (const void *)hxc_l_tmp_load_result_n335;
      if (hxc_l_tmp_load_result_n335 == NULL)
      {
        abort();
      }
      hxc_caxecraft_audio_GameAudio_advance(hxc_l_tmp_load_result_n335, hxc_l_frameSeconds);
      bool hxc_l_tmp_native_call_result_n337 = IsWindowFocused();
      bool hxc_l_focused = hxc_l_tmp_native_call_result_n337;
      bool hxc_l_tmp_call_result_n339 = hxc_caxecraft_app_AppScreen_capturesPointer(hxc_l_screen);
      bool hxc_l_tmp_call_result_n341 = hxc_caxecraft_app_AppScreen_pausesSimulation(hxc_l_screen);
      bool hxc_l_tmp_load_result_n342 = hxc_l_focused;
      bool hxc_l_tmp_load_result_n343 = hxc_l_stickRan;
      struct hxc_caxecraft_app_RaylibGameInputSample hxc_l_tmp_call_result_n345 = hxc_caxecraft_app_RaylibGameInput_sampleGameInput(hxc_l_tmp_call_result_n339, hxc_l_tmp_call_result_n341, hxc_l_tmp_load_result_n342, hxc_l_tmp_load_result_n343, hxc_l_frameSeconds);
      struct hxc_caxecraft_app_RaylibGameInputSample hxc_l_realInput = hxc_l_tmp_call_result_n345;
      hxc_l_stickRan = hxc_l_realInput.hxc_stickRan;
      struct hxc_caxecraft_pilot_GameInputFrame hxc_l_frameInput = hxc_l_realInput.hxc_frame;
      int32_t hxc_l_promptDevice = hxc_l_realInput.hxc_promptDevice;
      enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n349 = hxc_l_screen;
      bool hxc_l_tmp_load_result_n350 = hxc_l_focused;
      bool hxc_l_tmp_native_call_result_n351 = IsKeyPressed((int32_t)77);
      bool hxc_l_tmp_call_result_n352 = hxc_caxecraft_app_AppScreen_togglesSound(hxc_l_tmp_load_result_n349, hxc_l_tmp_load_result_n350, hxc_l_tmp_native_call_result_n351);
      if (hxc_l_tmp_call_result_n352)
      {
        struct hxc_caxecraft_audio_GameAudio *hxc_l_tmp_load_result_n353 = hxc_l_audio;
        hxc_l_gc_roots[218] = (const void *)hxc_l_tmp_load_result_n353;
        if (hxc_l_tmp_load_result_n353 == NULL)
        {
          abort();
        }
        hxc_caxecraft_audio_GameAudio_toggle(hxc_l_tmp_load_result_n353);
        hxc_l_gc_roots[219] = (const void *)hxc_l_audio;
        hxc_caxecraft_audio_GameAudio_play(hxc_l_audio, (hxc_string){ (const uint8_t *)"menu", 4, true, NULL });
        enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n355 = hxc_l_screen;
        int32_t hxc_l_tmp_record_field_load_result_n356 = hxc_l_character.hxc_vitals.hxc_health;
        bool hxc_l_tmp_call_result_n358 = hxc_caxecraft_app_LevelProblem_stoppedSignIsVisible(hxc_l_tmp_load_result_n355, hxc_l_tmp_record_field_load_result_n356 <= 0, hxc_l_conversation.hxc_has_value);
        if (hxc_l_tmp_call_result_n358)
        {
          struct hxc_caxecraft_app_ShortSigns *hxc_l_tmp_load_result_n359 = hxc_l_shortSigns;
          if (hxc_l_tmp_load_result_n359 == NULL)
          {
            abort();
          }
          struct hxc_caxecraft_audio_GameAudio *hxc_l_tmp_load_result_n360 = hxc_l_audio;
          hxc_l_gc_roots[220] = (const void *)hxc_l_tmp_load_result_n360;
          if (hxc_l_tmp_load_result_n360 == NULL)
          {
            abort();
          }
          enum hxc_caxecraft_audio_SoundStatus hxc_l_tmp_instance_call_result_n361 = hxc_caxecraft_audio_GameAudio_status(hxc_l_tmp_load_result_n360);
          hxc_caxecraft_app_ShortSigns_soundChanged(hxc_l_tmp_load_result_n359, hxc_l_tmp_instance_call_result_n361);
        }
      }
      bool hxc_l_tmp_call_result_n362 = hxc_caxecraft_app_RaylibGameInput_debugHudTogglePressed();
      if (hxc_l_tmp_call_result_n362)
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
      bool hxc_l_tmp_record_field_load_result_n376 = hxc_l_frameInput.hxc_quitPressed;
      bool hxc_l_tmp_short_circuit_result_n190 = hxc_l_tmp_record_field_load_result_n376;
      if (hxc_l_tmp_record_field_load_result_n376)
      {
        bool hxc_l_tmp_call_result_n378 = hxc_caxecraft_app_AppScreen_quitKeyCloses(hxc_l_screen);
        hxc_l_tmp_short_circuit_result_n190 = hxc_l_tmp_call_result_n378;
      }
      bool hxc_l_closeAsked = hxc_l_tmp_short_circuit_result_n190;
      int32_t hxc_l_hotbarSelection = hxc_l_frameInput.hxc_hotbarSelection;
      int32_t hxc_l_hotbarCycle = hxc_l_frameInput.hxc_hotbarCycle;
      bool hxc_l_menuNextPressed = hxc_l_frameInput.hxc_menuNextPressed;
      bool hxc_l_menuConfirmPressed = hxc_l_frameInput.hxc_menuConfirmPressed;
      bool hxc_l_tmp_native_call_result_n384 = IsKeyPressed((int32_t)76);
      bool hxc_l_languagePressed = hxc_l_tmp_native_call_result_n384;
      bool hxc_l_descendHeld = hxc_l_frameInput.hxc_descendHeld;
      bool hxc_l_runHeld = hxc_l_frameInput.hxc_runHeld;
      bool hxc_l_flyPressed = hxc_l_frameInput.hxc_flyPressed;
      bool hxc_l_inputAllowsFlight = true;
      bool hxc_l_tmp_call_result_n389 = hxc_caxecraft_app_AppScreen_capturesPointer(hxc_l_screen);
      bool hxc_l_tmp_call_result_n390 = hxc_caxecraft_app_RaylibGameInput_cameraTogglePressed(hxc_l_tmp_call_result_n389);
      bool hxc_l_cameraTogglePressed = hxc_l_tmp_call_result_n390;
      bool hxc_l_tmp_load_result_n391 = hxc_l_focused;
      bool hxc_l_tmp_short_circuit_result_n202 = hxc_l_tmp_load_result_n391;
      if (hxc_l_tmp_load_result_n391)
      {
        bool hxc_l_tmp_call_result_n392 = hxc_caxecraft_app_RaylibGameInput_backPressed();
        hxc_l_tmp_short_circuit_result_n202 = hxc_l_tmp_call_result_n392;
      }
      bool hxc_l_backPressed = hxc_l_tmp_short_circuit_result_n202;
      bool hxc_l_defeated = hxc_l_character.hxc_vitals.hxc_health <= 0;
      struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n395 = hxc_l_levelProblems;
      if (hxc_l_tmp_load_result_n395 == NULL)
      {
        abort();
      }
      double hxc_l_tmp_load_result_n396 = hxc_l_frameSeconds;
      enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n397 = hxc_l_screen;
      bool hxc_l_tmp_load_result_n398 = hxc_l_defeated;
      bool hxc_l_tmp_call_result_n400 = hxc_caxecraft_app_LevelProblem_levelProblemIsVisible(hxc_l_tmp_load_result_n397, hxc_l_tmp_load_result_n398, hxc_l_conversation.hxc_has_value);
      hxc_caxecraft_app_LevelProblemBoard_advance(hxc_l_tmp_load_result_n395, hxc_l_tmp_load_result_n396, hxc_l_tmp_call_result_n400);
      struct hxc_caxecraft_app_ShortSigns *hxc_l_tmp_load_result_n401 = hxc_l_shortSigns;
      if (hxc_l_tmp_load_result_n401 == NULL)
      {
        abort();
      }
      double hxc_l_tmp_load_result_n402 = hxc_l_frameSeconds;
      enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n403 = hxc_l_screen;
      bool hxc_l_tmp_load_result_n404 = hxc_l_defeated;
      bool hxc_l_tmp_call_result_n406 = hxc_caxecraft_app_LevelProblem_stoppedSignIsVisible(hxc_l_tmp_load_result_n403, hxc_l_tmp_load_result_n404, hxc_l_conversation.hxc_has_value);
      hxc_caxecraft_app_ShortSigns_advance(hxc_l_tmp_load_result_n401, hxc_l_tmp_load_result_n402, hxc_l_tmp_call_result_n406, hxc_l_enemyAlertIsShown);
      enum hxc_caxecraft_app_AppScreen hxc_l_tmp_static_call_argument_0_n204 = hxc_l_screen;
      bool hxc_l_tmp_static_call_argument_1_n205 = hxc_l_focused;
      bool hxc_l_tmp_load_result_n410 = hxc_l_pausePressed;
      bool hxc_l_tmp_short_circuit_result_n206 = hxc_l_tmp_load_result_n410;
      if (!hxc_l_tmp_load_result_n410)
      {
        hxc_l_tmp_short_circuit_result_n206 = hxc_l_closeRequested;
      }
      bool hxc_l_tmp_short_circuit_load_result_n412 = hxc_l_tmp_short_circuit_result_n206;
      bool hxc_l_tmp_short_circuit_result_n207 = hxc_l_tmp_short_circuit_load_result_n412;
      if (!hxc_l_tmp_short_circuit_load_result_n412)
      {
        hxc_l_tmp_short_circuit_result_n207 = hxc_l_levelFault;
      }
      bool hxc_l_tmp_short_circuit_load_result_n414 = hxc_l_tmp_short_circuit_result_n207;
      enum hxc_caxecraft_app_AppScreen hxc_l_tmp_static_call_argument_0_load_result_n415 = hxc_l_tmp_static_call_argument_0_n204;
      bool hxc_l_tmp_call_result_n417 = hxc_caxecraft_app_AppScreen_stopsEditorTestPlay(hxc_l_tmp_static_call_argument_0_load_result_n415, hxc_l_tmp_static_call_argument_1_n205, hxc_l_tmp_short_circuit_load_result_n414);
      if (!hxc_l_tmp_call_result_n417)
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
        bool hxc_l_tmp_load_result_n502 = hxc_l_loadingAtFrameStart;
        bool hxc_l_tmp_short_circuit_result_n225 = hxc_l_tmp_load_result_n502;
        if (hxc_l_tmp_load_result_n502)
        {
          hxc_l_tmp_short_circuit_result_n225 = hxc_l_loadingFramePresented;
        }
        if (hxc_l_tmp_short_circuit_result_n225)
        {
          hxc_l_gc_roots[289] = (const void *)hxc_l_pendingCampaignLevel;
          hxc_l_requestedCampaignLevel = hxc_l_pendingCampaignLevel;
        }
        bool hxc_l_requestedFromCampaignMenu = false;
        struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n506 = hxc_l_requestedCampaignLevel;
        hxc_l_gc_roots[290] = (const void *)hxc_l_tmp_load_result_n506;
        hxc_l_gc_roots[291] = (const void *)NULL;
        bool hxc_l_tmp_short_circuit_result_n228 = hxc_l_tmp_load_result_n506 != NULL;
        if (hxc_l_tmp_load_result_n506 != NULL)
        {
          hxc_l_tmp_short_circuit_result_n228 = hxc_l_loadingAtFrameStart;
        }
        bool hxc_l_requestedFromAuthoredExit = hxc_l_tmp_short_circuit_result_n228;
        bool hxc_l_tmp_load_result_n509 = hxc_l_levelFault;
        bool hxc_l_tmp_short_circuit_result_n229 = !hxc_l_tmp_load_result_n509;
        if (!hxc_l_tmp_load_result_n509)
        {
          enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n510 = hxc_l_screen;
          bool hxc_l_tmp_call_result_n512 = hxc_caxecraft_app_TitleMenuFlow_allowsCampaignTravel(hxc_l_tmp_load_result_n510, hxc_l_selectedMode);
          hxc_l_tmp_short_circuit_result_n229 = hxc_l_tmp_call_result_n512;
        }
        bool hxc_l_tmp_short_circuit_load_result_n513 = hxc_l_tmp_short_circuit_result_n229;
        bool hxc_l_tmp_short_circuit_result_n230 = hxc_l_tmp_short_circuit_load_result_n513;
        if (hxc_l_tmp_short_circuit_load_result_n513)
        {
          hxc_l_tmp_short_circuit_result_n230 = hxc_l_travelPressed;
        }
        if (hxc_l_tmp_short_circuit_result_n230)
        {
          hxc_l_gc_roots[292] = (const void *)hxc_l_campaign;
          struct hxc_caxecraft_content_CampaignManifest *hxc_l_selectedCampaign_hb65f6eadcf83 = hxc_l_campaign;
          hxc_l_gc_roots[293] = (const void *)hxc_l_campaignLevel;
          struct hxc_caxecraft_content_CampaignLevel *hxc_l_sourceLevel = hxc_l_campaignLevel;
          struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n518 = hxc_l_selectedCampaign_hb65f6eadcf83;
          hxc_l_gc_roots[294] = (const void *)hxc_l_tmp_load_result_n518;
          hxc_l_gc_roots[295] = (const void *)NULL;
          bool hxc_l_tmp_short_circuit_result_n233 = hxc_l_tmp_load_result_n518 != NULL;
          if (hxc_l_tmp_load_result_n518 != NULL)
          {
            hxc_l_gc_roots[296] = (const void *)hxc_l_sourceLevel;
            hxc_l_gc_roots[297] = (const void *)NULL;
            hxc_l_tmp_short_circuit_result_n233 = hxc_l_sourceLevel != NULL;
          }
          if (hxc_l_tmp_short_circuit_result_n233)
          {
            struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n521 = hxc_l_selectedCampaign_hb65f6eadcf83;
            hxc_l_gc_roots[298] = (const void *)hxc_l_tmp_load_result_n521;
            if (hxc_l_tmp_load_result_n521 == NULL)
            {
              abort();
            }
            struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n522 = hxc_l_sourceLevel;
            hxc_l_gc_roots[299] = (const void *)hxc_l_tmp_load_result_n522;
            if (hxc_l_tmp_load_result_n522 == NULL)
            {
              abort();
            }
            hxc_string hxc_l_tmp_class_field_load_result_n523 = (*hxc_l_tmp_load_result_n522).hxc_id;
            struct hxc_caxecraft_content_CampaignTransition *hxc_l_tmp_instance_call_result_n524 = hxc_caxecraft_content_CampaignManifest_unambiguousTransitionFrom(hxc_l_tmp_load_result_n521, hxc_l_tmp_class_field_load_result_n523);
            hxc_l_gc_roots[300] = (const void *)hxc_l_tmp_instance_call_result_n524;
            struct hxc_caxecraft_content_CampaignTransition *hxc_l_transition_h260e5957943f = hxc_l_tmp_instance_call_result_n524;
            hxc_l_gc_roots[301] = (const void *)hxc_l_transition_h260e5957943f;
            hxc_l_gc_roots[302] = (const void *)NULL;
            if (hxc_l_transition_h260e5957943f == NULL)
            {
              struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n526 = hxc_l_sourceLevel;
              hxc_l_gc_roots[303] = (const void *)hxc_l_tmp_load_result_n526;
              if (hxc_l_tmp_load_result_n526 == NULL)
              {
                abort();
              }
              hxc_string hxc_l_tmp_class_field_load_result_n527 = (*hxc_l_tmp_load_result_n526).hxc_id;
              hxc_string hxc_l_tmp_string_concat_result_n528 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
              if (hxc_string_concat_ref((hxc_string){ (const uint8_t *)"caxecraft: campaign travel requires exactly one outgoing transition from ", 73, true, NULL }, hxc_l_tmp_class_field_load_result_n527, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n528) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_l_tmp_sys_println_string_argument_owner_n235 = hxc_l_tmp_string_concat_result_n528;
              if (hxc_io_println(hxc_l_tmp_sys_println_string_argument_owner_n235) != HXC_STATUS_OK)
              {
                if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n235) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_record_afcab840_destroy(&hxc_l_initialView);
                if (hxc_string_release(&hxc_l_tmp_object_storage_n150.hxc_answer) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_optional_ec65b701_destroy(&hxc_l_tmp_object_storage_n148.hxc_shown);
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
                hxc_optional_d8c3ad0a_destroy(&hxc_l_activeEditorTestPlay);
                hxc_record_f6127605_destroy(&hxc_l_tmp_record_field_logicalPath_receiver_owner_n16);
                hxc_enum_fcb4401b_destroy(&hxc_l_g_h14daa0fd57c5);
                if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
                {
                  abort();
                }
                abort();
              }
              if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n235) != HXC_STATUS_OK)
              {
                abort();
              }
            }
            else
            {
              struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n530 = hxc_l_selectedCampaign_hb65f6eadcf83;
              hxc_l_gc_roots[304] = (const void *)hxc_l_tmp_load_result_n530;
              if (hxc_l_tmp_load_result_n530 == NULL)
              {
                abort();
              }
              struct hxc_caxecraft_content_CampaignTransition *hxc_l_tmp_load_result_n531 = hxc_l_transition_h260e5957943f;
              hxc_l_gc_roots[305] = (const void *)hxc_l_tmp_load_result_n531;
              if (hxc_l_tmp_load_result_n531 == NULL)
              {
                abort();
              }
              hxc_string hxc_l_tmp_class_field_load_result_n532 = (*hxc_l_tmp_load_result_n531).hxc_destinationLevel;
              struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_instance_call_result_n533 = hxc_caxecraft_content_CampaignManifest_level(hxc_l_tmp_load_result_n530, hxc_l_tmp_class_field_load_result_n532);
              hxc_l_gc_roots[306] = (const void *)hxc_l_tmp_instance_call_result_n533;
              struct hxc_caxecraft_content_CampaignLevel *hxc_l_destination_hc3e8e5e2616d = hxc_l_tmp_instance_call_result_n533;
              hxc_l_gc_roots[307] = (const void *)hxc_l_destination_hc3e8e5e2616d;
              hxc_l_gc_roots[308] = (const void *)NULL;
              if (hxc_l_destination_hc3e8e5e2616d == NULL)
              {
                if (hxc_io_println((hxc_string){ (const uint8_t *)"caxecraft: campaign destination disappeared after manifest validation", 69, true, NULL }) != HXC_STATUS_OK)
                {
                  abort();
                }
              }
              else
              {
                hxc_l_gc_roots[309] = (const void *)hxc_l_destination_hc3e8e5e2616d;
                hxc_l_requestedCampaignLevel = hxc_l_destination_hc3e8e5e2616d;
              }
            }
          }
        }
        enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n536 = hxc_l_screen;
        bool hxc_l_tmp_short_circuit_result_n238 = hxc_l_tmp_load_result_n536 == hxc_caxecraft_app_AppScreen_Paused;
        if (!(hxc_l_tmp_load_result_n536 == hxc_caxecraft_app_AppScreen_Paused))
        {
          struct hxc_caxecraft_app_PauseMenu *hxc_l_tmp_load_result_n538 = hxc_l_pauseMenu;
          if (hxc_l_tmp_load_result_n538 == NULL)
          {
            abort();
          }
          struct hxc_optional_caxecraft_app_PlayQuestion hxc_l_tmp_class_field_load_result_n539 = (*hxc_l_tmp_load_result_n538).hxc_asked;
          hxc_l_tmp_short_circuit_result_n238 = hxc_l_tmp_class_field_load_result_n539.hxc_has_value;
        }
        bool hxc_l_menuUsesInput = hxc_l_tmp_short_circuit_result_n238;
        bool hxc_l_resumeRequested = false;
        bool hxc_l_questionOpened = false;
        bool hxc_l_tmp_load_result_n541 = hxc_l_closeAsked;
        bool hxc_l_tmp_short_circuit_result_n241 = hxc_l_tmp_load_result_n541;
        if (hxc_l_tmp_load_result_n541)
        {
          struct hxc_caxecraft_app_PauseMenu *hxc_l_tmp_load_result_n542 = hxc_l_pauseMenu;
          if (hxc_l_tmp_load_result_n542 == NULL)
          {
            abort();
          }
          struct hxc_optional_caxecraft_app_PlayQuestion hxc_l_tmp_class_field_load_result_n543 = (*hxc_l_tmp_load_result_n542).hxc_asked;
          hxc_l_tmp_short_circuit_result_n241 = !hxc_l_tmp_class_field_load_result_n543.hxc_has_value;
        }
        if (hxc_l_tmp_short_circuit_result_n241)
        {
          bool hxc_l_tmp_call_result_n546 = hxc_caxecraft_app_AppScreen_isPlaying(hxc_l_screen);
          bool hxc_l_tmp_short_circuit_result_n243 = hxc_l_tmp_call_result_n546;
          if (!hxc_l_tmp_call_result_n546)
          {
            hxc_l_tmp_short_circuit_result_n243 = hxc_l_screen == hxc_caxecraft_app_AppScreen_Paused;
          }
          bool hxc_l_tmp_static_call_argument_0_n244 = hxc_l_tmp_short_circuit_result_n243;
          int32_t hxc_l_tmp_static_call_argument_1_n245 = hxc_l_selectedMode;
          struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n551 = hxc_l_session;
          hxc_l_gc_roots[310] = (const void *)hxc_l_tmp_load_result_n551;
          if (hxc_l_tmp_load_result_n551 == NULL)
          {
            abort();
          }
          bool hxc_l_tmp_instance_call_result_n552 = hxc_caxecraft_domain_GameSession_playerChangedBlocks(hxc_l_tmp_load_result_n551);
          bool hxc_l_tmp_short_circuit_result_n246 = hxc_l_tmp_instance_call_result_n552;
          if (hxc_l_tmp_instance_call_result_n552)
          {
            struct hxc_caxecraft_app_UnsavedBuilding *hxc_l_tmp_load_result_n553 = hxc_l_unsavedBuilding;
            if (hxc_l_tmp_load_result_n553 == NULL)
            {
              abort();
            }
            bool hxc_l_tmp_class_field_load_result_n554 = (*hxc_l_tmp_load_result_n553).hxc_lossAccepted;
            hxc_l_tmp_short_circuit_result_n246 = !hxc_l_tmp_class_field_load_result_n554;
          }
          bool hxc_l_tmp_short_circuit_load_result_n555 = hxc_l_tmp_short_circuit_result_n246;
          bool hxc_l_tmp_static_call_argument_0_load_result_n556 = hxc_l_tmp_static_call_argument_0_n244;
          struct hxc_optional_caxecraft_app_PlayQuestion hxc_l_tmp_call_result_n558 = hxc_caxecraft_app_PauseMenu_closingQuestion(hxc_l_tmp_static_call_argument_0_load_result_n556, hxc_l_tmp_static_call_argument_1_n245, hxc_l_tmp_short_circuit_load_result_n555);
          struct hxc_optional_caxecraft_app_PlayQuestion hxc_l_closing = hxc_l_tmp_call_result_n558;
          if (!hxc_l_closing.hxc_has_value)
          {
            hxc_l_quit = true;
          }
          else
          {
            struct hxc_caxecraft_app_PauseMenu *hxc_l_tmp_load_result_n560 = hxc_l_pauseMenu;
            if (hxc_l_tmp_load_result_n560 == NULL)
            {
              abort();
            }
            struct hxc_optional_caxecraft_app_PlayQuestion hxc_l_tmp_load_result_n561 = hxc_l_closing;
            if (!hxc_l_tmp_load_result_n561.hxc_has_value)
            {
              abort();
            }
            hxc_caxecraft_app_PauseMenu_ask(hxc_l_tmp_load_result_n560, hxc_l_tmp_load_result_n561.hxc_value);
            hxc_l_questionOpened = true;
          }
        }
        else
        {
          bool hxc_l_tmp_load_result_n563 = hxc_l_menuUsesInput;
          bool hxc_l_tmp_short_circuit_result_n247 = hxc_l_tmp_load_result_n563;
          if (hxc_l_tmp_load_result_n563)
          {
            hxc_l_tmp_short_circuit_result_n247 = hxc_l_focused;
          }
          if (hxc_l_tmp_short_circuit_result_n247)
          {
            struct Vector2 hxc_l_tmp_native_call_result_n566 = GetMousePosition();
            struct Vector2 hxc_l_pauseMouse = hxc_l_tmp_native_call_result_n566;
            int32_t hxc_l_tmp_native_call_result_n567 = GetScreenWidth();
            int32_t hxc_l_pauseWidth = (int32_t)hxc_l_tmp_native_call_result_n567;
            int32_t hxc_l_tmp_native_call_result_n568 = GetScreenHeight();
            int32_t hxc_l_pauseHeight = (int32_t)hxc_l_tmp_native_call_result_n568;
            struct hxc_caxecraft_app_PauseMenu *hxc_l_tmp_load_result_n569 = hxc_l_pauseMenu;
            if (hxc_l_tmp_load_result_n569 == NULL)
            {
              abort();
            }
            struct hxc_optional_caxecraft_app_PlayQuestion hxc_l_tmp_class_field_load_result_n570 = (*hxc_l_tmp_load_result_n569).hxc_asked;
            int32_t hxc_l_tmp_conditional_result_n252 = 0;
            if (hxc_l_tmp_class_field_load_result_n570.hxc_has_value)
            {
              int32_t hxc_l_tmp_load_result_n571 = hxc_l_pauseWidth;
              struct hxc_caxecraft_app_QuestionLayout hxc_l_tmp_call_result_n573 = hxc_caxecraft_app_PauseMenu_questionLayout(hxc_l_tmp_load_result_n571, hxc_l_pauseHeight);
              hxc_l_tmp_conditional_result_n252 = hxc_l_tmp_call_result_n573.hxc_buttonsTop;
            }
            else
            {
              int32_t hxc_l_tmp_load_result_n575 = hxc_l_pauseWidth;
              int32_t hxc_l_tmp_load_result_n576 = hxc_l_pauseHeight;
              bool hxc_l_tmp_string_null_equality_result_n253 = hxc_l_latestJournalId.data != NULL;
              struct hxc_caxecraft_app_HudModalLayout hxc_l_tmp_call_result_n579 = hxc_caxecraft_app_HudLayout_hudModalLayout(hxc_l_tmp_load_result_n575, hxc_l_tmp_load_result_n576, hxc_l_tmp_string_null_equality_result_n253);
              hxc_l_tmp_conditional_result_n252 = hxc_l_tmp_call_result_n579.hxc_pauseButtonsTop;
            }
            int32_t hxc_l_pauseButtonsTop = hxc_l_tmp_conditional_result_n252;
            int32_t hxc_l_tmp_load_result_n582 = hxc_l_pauseWidth;
            int32_t hxc_l_tmp_load_result_n583 = hxc_l_pauseButtonsTop;
            struct Vector2 hxc_l_tmp_load_result_n584 = hxc_l_pauseMouse;
            int32_t hxc_l_tmp_call_result_n588 = hxc_caxecraft_app_ChoiceButton_choiceButtonAt(hxc_l_tmp_load_result_n582, hxc_l_tmp_load_result_n583, 2, (double)hxc_l_tmp_load_result_n584.x, (double)hxc_l_pauseMouse.y);
            int32_t hxc_l_pauseChoice = hxc_l_tmp_call_result_n588;
            bool hxc_l_tmp_native_call_result_n589 = IsMouseButtonPressed((int32_t)0);
            bool hxc_l_pausePointerPressed = hxc_l_tmp_native_call_result_n589;
            struct Vector2 hxc_l_tmp_native_call_result_n590 = GetMouseDelta();
            struct Vector2 hxc_l_pauseMouseMove = hxc_l_tmp_native_call_result_n590;
            struct Vector2 hxc_l_tmp_load_result_n591 = hxc_l_pauseMouseMove;
            bool hxc_l_tmp_short_circuit_result_n258 = (double)hxc_l_tmp_load_result_n591.x != 0.0;
            if (!((double)hxc_l_tmp_load_result_n591.x != 0.0))
            {
              hxc_l_tmp_short_circuit_result_n258 = (double)hxc_l_pauseMouseMove.y != 0.0;
            }
            bool hxc_l_pausePointerMoved = hxc_l_tmp_short_circuit_result_n258;
            double hxc_l_questionSeconds = hxc_l_frameSeconds;
            struct hxc_caxecraft_app_PauseMenu *hxc_l_tmp_load_result_n597 = hxc_l_pauseMenu;
            if (hxc_l_tmp_load_result_n597 == NULL)
            {
              abort();
            }
            struct hxc_optional_caxecraft_app_PlayQuestion hxc_l_tmp_class_field_load_result_n598 = (*hxc_l_tmp_load_result_n597).hxc_asked;
            bool hxc_l_questionWasOpen = hxc_l_tmp_class_field_load_result_n598.hxc_has_value;
            struct hxc_caxecraft_app_PauseMenu *hxc_l_tmp_instance_call_receiver_n262 = hxc_l_pauseMenu;
            bool hxc_l_tmp_record_field_next_n263 = hxc_l_menuNextPressed;
            bool hxc_l_tmp_record_field_confirm_n264 = hxc_l_menuConfirmPressed;
            bool hxc_l_tmp_load_result_n602 = hxc_l_pausePressed;
            bool hxc_l_tmp_short_circuit_result_n265 = hxc_l_tmp_load_result_n602;
            if (!hxc_l_tmp_load_result_n602)
            {
              hxc_l_tmp_short_circuit_result_n265 = hxc_l_capturePressed;
            }
            bool hxc_l_tmp_short_circuit_load_result_n604 = hxc_l_tmp_short_circuit_result_n265;
            bool hxc_l_tmp_short_circuit_result_n266 = hxc_l_tmp_short_circuit_load_result_n604;
            if (!hxc_l_tmp_short_circuit_load_result_n604)
            {
              hxc_l_tmp_short_circuit_result_n266 = hxc_l_backPressed;
            }
            bool hxc_l_tmp_short_circuit_load_result_n606 = hxc_l_tmp_short_circuit_result_n266;
            int32_t hxc_l_tmp_load_result_n607 = hxc_l_pauseChoice;
            bool hxc_l_tmp_load_result_n608 = hxc_l_pausePointerMoved;
            bool hxc_l_tmp_load_result_n609 = hxc_l_pausePointerPressed;
            int32_t hxc_l_tmp_load_result_n610 = hxc_l_selectedMode;
            double hxc_l_tmp_load_result_n611 = hxc_l_questionSeconds;
            bool hxc_l_tmp_record_field_confirm_load_result_n612 = hxc_l_tmp_record_field_confirm_n264;
            bool hxc_l_tmp_record_field_next_load_result_n613 = hxc_l_tmp_record_field_next_n263;
            struct hxc_caxecraft_app_PauseMenu *hxc_l_tmp_instance_call_receiver_load_result_n615 = hxc_l_tmp_instance_call_receiver_n262;
            if (hxc_l_tmp_instance_call_receiver_load_result_n615 == NULL)
            {
              abort();
            }
            enum hxc_caxecraft_app_PauseAnswer hxc_l_tmp_instance_call_result_n616 = hxc_caxecraft_app_PauseMenu_advance(hxc_l_tmp_instance_call_receiver_load_result_n615, (struct hxc_caxecraft_app_PauseMenuInput){ .hxc_cancel = hxc_l_tmp_short_circuit_load_result_n606, .hxc_confirm = hxc_l_tmp_record_field_confirm_load_result_n612, .hxc_elapsed = hxc_l_tmp_load_result_n611, .hxc_mode = hxc_l_tmp_load_result_n610, .hxc_next = hxc_l_tmp_record_field_next_load_result_n613, .hxc_pointer = hxc_l_tmp_load_result_n607, .hxc_pointerMoved = hxc_l_tmp_load_result_n608, .hxc_pointerPressed = hxc_l_tmp_load_result_n609 });
            enum hxc_caxecraft_app_PauseAnswer hxc_l_answer = hxc_l_tmp_instance_call_result_n616;
            enum hxc_caxecraft_app_PauseAnswer hxc_l_tmp_load_result_n617 = hxc_l_answer;
            bool hxc_l_tmp_short_circuit_result_n267 = hxc_l_tmp_load_result_n617 != hxc_caxecraft_app_PauseAnswer_NoAnswer;
            if (!(hxc_l_tmp_load_result_n617 != hxc_caxecraft_app_PauseAnswer_NoAnswer))
            {
              hxc_l_tmp_short_circuit_result_n267 = hxc_l_menuNextPressed;
            }
            bool hxc_l_tmp_short_circuit_load_result_n620 = hxc_l_tmp_short_circuit_result_n267;
            bool hxc_l_tmp_short_circuit_result_n268 = hxc_l_tmp_short_circuit_load_result_n620;
            if (!hxc_l_tmp_short_circuit_load_result_n620)
            {
              bool hxc_l_tmp_load_result_n621 = hxc_l_questionWasOpen;
              bool hxc_l_tmp_short_circuit_result_n269 = !hxc_l_tmp_load_result_n621;
              if (!hxc_l_tmp_load_result_n621)
              {
                struct hxc_caxecraft_app_PauseMenu *hxc_l_tmp_load_result_n622 = hxc_l_pauseMenu;
                if (hxc_l_tmp_load_result_n622 == NULL)
                {
                  abort();
                }
                struct hxc_optional_caxecraft_app_PlayQuestion hxc_l_tmp_class_field_load_result_n623 = (*hxc_l_tmp_load_result_n622).hxc_asked;
                hxc_l_tmp_short_circuit_result_n269 = hxc_l_tmp_class_field_load_result_n623.hxc_has_value;
              }
              hxc_l_tmp_short_circuit_result_n268 = hxc_l_tmp_short_circuit_result_n269;
            }
            if (hxc_l_tmp_short_circuit_result_n268)
            {
              struct hxc_caxecraft_audio_GameAudio *hxc_l_tmp_load_result_n626 = hxc_l_audio;
              hxc_l_gc_roots[311] = (const void *)hxc_l_tmp_load_result_n626;
              if (hxc_l_tmp_load_result_n626 == NULL)
              {
                abort();
              }
              hxc_caxecraft_audio_GameAudio_play(hxc_l_tmp_load_result_n626, (hxc_string){ (const uint8_t *)"menu", 4, true, NULL });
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
                    struct hxc_caxecraft_app_UnsavedBuilding *hxc_l_tmp_load_result_n629 = hxc_l_unsavedBuilding;
                    if (hxc_l_tmp_load_result_n629 == NULL)
                    {
                      abort();
                    }
                    hxc_caxecraft_app_UnsavedBuilding_acceptLoss(hxc_l_tmp_load_result_n629);
                  }
                  enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n631 = hxc_caxecraft_app_AppScreen_leavePausedLevel(hxc_l_screen);
                  hxc_l_screen = hxc_l_tmp_call_result_n631;
                  struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n632 = hxc_l_levelProblems;
                  if (hxc_l_tmp_load_result_n632 == NULL)
                  {
                    abort();
                  }
                  hxc_caxecraft_app_LevelProblemBoard_clear(hxc_l_tmp_load_result_n632);
                  break;
                }
              case hxc_caxecraft_app_PauseAnswer_CloseTheGame:
                {
                  hxc_l_quit = true;
                  break;
                }
              case hxc_caxecraft_app_PauseAnswer_KeepBuilding:
                {
                  enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n634 = hxc_caxecraft_app_AppScreen_closeCampaignSelection(hxc_l_screen);
                  hxc_l_screen = hxc_l_tmp_call_result_n634;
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
                    struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n637 = hxc_l_chosenCampaign;
                    hxc_l_gc_roots[315] = (const void *)hxc_l_tmp_load_result_n637;
                    if (hxc_l_tmp_load_result_n637 == NULL)
                    {
                      abort();
                    }
                    struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n638 = (*hxc_l_tmp_load_result_n637).hxc_admittedLevels;
                    hxc_l_gc_roots[316] = (const void *)hxc_l_tmp_class_field_load_result_n638;
                    struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_array_get_result_n640;
                    if (hxc_array_ref_get_copy(hxc_l_tmp_class_field_load_result_n638, (size_t)hxc_l_selectedCampaignLevelIndex, &hxc_l_tmp_array_get_result_n640) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_l_gc_roots[317] = (const void *)hxc_l_tmp_array_get_result_n640;
                    hxc_l_requestedCampaignLevel = hxc_l_tmp_array_get_result_n640;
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
        bool hxc_l_tmp_call_result_n642 = hxc_caxecraft_app_AppScreen_showsCampaignSelection(hxc_l_screen);
        bool hxc_l_tmp_short_circuit_result_n271 = hxc_l_tmp_call_result_n642;
        if (hxc_l_tmp_call_result_n642)
        {
          hxc_l_tmp_short_circuit_result_n271 = hxc_l_focused;
        }
        bool hxc_l_tmp_short_circuit_load_result_n644 = hxc_l_tmp_short_circuit_result_n271;
        bool hxc_l_tmp_short_circuit_result_n272 = hxc_l_tmp_short_circuit_load_result_n644;
        if (hxc_l_tmp_short_circuit_load_result_n644)
        {
          hxc_l_tmp_short_circuit_result_n272 = !hxc_l_menuUsesInput;
        }
        bool hxc_l_tmp_short_circuit_load_result_n646 = hxc_l_tmp_short_circuit_result_n272;
        bool hxc_l_tmp_short_circuit_result_n273 = hxc_l_tmp_short_circuit_load_result_n646;
        if (hxc_l_tmp_short_circuit_load_result_n646)
        {
          hxc_l_tmp_short_circuit_result_n273 = !hxc_l_questionOpened;
        }
        if (hxc_l_tmp_short_circuit_result_n273)
        {
          if (hxc_l_languagePressed)
          {
            struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n650 = hxc_l_uiCatalog;
            hxc_l_gc_roots[318] = (const void *)hxc_l_tmp_load_result_n650;
            if (hxc_l_tmp_load_result_n650 == NULL)
            {
              abort();
            }
            int32_t hxc_l_tmp_instance_call_result_n652 = hxc_caxecraft_localization_RuntimeUiCatalog_nextLocale(hxc_l_tmp_load_result_n650, hxc_l_locale);
            hxc_l_locale = hxc_l_tmp_instance_call_result_n652;
          }
          struct Vector2 hxc_l_tmp_native_call_result_n653 = GetMousePosition();
          struct Vector2 hxc_l_campaignMouse = hxc_l_tmp_native_call_result_n653;
          double hxc_l_tmp_static_call_argument_0_n276 = (double)hxc_l_campaignMouse.x;
          double hxc_l_tmp_static_call_argument_1_n277 = (double)hxc_l_campaignMouse.y;
          int32_t hxc_l_tmp_native_call_result_n658 = GetScreenWidth();
          int32_t hxc_l_tmp_static_call_argument_2_n278 = (int32_t)hxc_l_tmp_native_call_result_n658;
          int32_t hxc_l_tmp_native_call_result_n659 = GetScreenHeight();
          int32_t hxc_l_tmp_static_call_argument_3_n279 = (int32_t)hxc_l_tmp_native_call_result_n659;
          struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n660 = hxc_l_campaign;
          hxc_l_gc_roots[319] = (const void *)hxc_l_tmp_load_result_n660;
          hxc_l_gc_roots[320] = (const void *)NULL;
          int32_t hxc_l_tmp_conditional_result_n280 = 0;
          if (hxc_l_tmp_load_result_n660 == NULL)
          {
            hxc_l_tmp_conditional_result_n280 = 0;
          }
          else
          {
            struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n661 = hxc_l_campaign;
            hxc_l_gc_roots[321] = (const void *)hxc_l_tmp_load_result_n661;
            if (hxc_l_tmp_load_result_n661 == NULL)
            {
              abort();
            }
            struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n662 = (*hxc_l_tmp_load_result_n661).hxc_admittedLevels;
            hxc_l_gc_roots[322] = (const void *)hxc_l_tmp_class_field_load_result_n662;
            int32_t hxc_l_tmp_array_length_result_n663;
            if (hxc_array_ref_length(hxc_l_tmp_class_field_load_result_n662, &hxc_l_tmp_array_length_result_n663) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_tmp_conditional_result_n280 = hxc_l_tmp_array_length_result_n663;
          }
          int32_t hxc_l_tmp_conditional_load_result_n664 = hxc_l_tmp_conditional_result_n280;
          int32_t hxc_l_tmp_load_result_n665 = hxc_l_selectedCampaignLevelIndex;
          double hxc_l_tmp_static_call_argument_0_load_result_n666 = hxc_l_tmp_static_call_argument_0_n276;
          double hxc_l_tmp_static_call_argument_1_load_result_n667 = hxc_l_tmp_static_call_argument_1_n277;
          int32_t hxc_l_tmp_static_call_argument_2_load_result_n668 = hxc_l_tmp_static_call_argument_2_n278;
          struct hxc_caxecraft_app_CampaignMenuHit hxc_l_tmp_call_result_n670 = hxc_caxecraft_app_CampaignMenu_selectionAt(hxc_l_tmp_static_call_argument_0_load_result_n666, hxc_l_tmp_static_call_argument_1_load_result_n667, hxc_l_tmp_static_call_argument_2_load_result_n668, hxc_l_tmp_static_call_argument_3_n279, hxc_l_tmp_conditional_load_result_n664, hxc_l_tmp_load_result_n665);
          struct hxc_caxecraft_app_CampaignMenuHit hxc_l_campaignChoice = hxc_l_tmp_call_result_n670;
          bool hxc_l_tmp_native_call_result_n671 = IsMouseButtonPressed((int32_t)0);
          bool hxc_l_campaignPointerPressed = hxc_l_tmp_native_call_result_n671;
          int32_t hxc_l_tmp_record_field_selectedLevelIndex_n283 = hxc_l_selectedCampaignLevelIndex;
          struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n673 = hxc_l_campaign;
          hxc_l_gc_roots[323] = (const void *)hxc_l_tmp_load_result_n673;
          hxc_l_gc_roots[324] = (const void *)NULL;
          int32_t hxc_l_tmp_conditional_result_n284 = 0;
          if (hxc_l_tmp_load_result_n673 == NULL)
          {
            hxc_l_tmp_conditional_result_n284 = 0;
          }
          else
          {
            struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n674 = hxc_l_campaign;
            hxc_l_gc_roots[325] = (const void *)hxc_l_tmp_load_result_n674;
            if (hxc_l_tmp_load_result_n674 == NULL)
            {
              abort();
            }
            struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n675 = (*hxc_l_tmp_load_result_n674).hxc_admittedLevels;
            hxc_l_gc_roots[326] = (const void *)hxc_l_tmp_class_field_load_result_n675;
            int32_t hxc_l_tmp_array_length_result_n676;
            if (hxc_array_ref_length(hxc_l_tmp_class_field_load_result_n675, &hxc_l_tmp_array_length_result_n676) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_tmp_conditional_result_n284 = hxc_l_tmp_array_length_result_n676;
          }
          int32_t hxc_l_tmp_conditional_load_result_n677 = hxc_l_tmp_conditional_result_n284;
          bool hxc_l_tmp_load_result_n678 = hxc_l_menuNextPressed;
          bool hxc_l_tmp_load_result_n679 = hxc_l_menuConfirmPressed;
          bool hxc_l_tmp_load_result_n680 = hxc_l_pausePressed;
          struct hxc_caxecraft_app_CampaignMenuHit hxc_l_tmp_load_result_n681 = hxc_l_campaignChoice;
          bool hxc_l_tmp_load_result_n682 = hxc_l_campaignPointerPressed;
          struct hxc_caxecraft_app_CampaignMenuFrameOutcome hxc_l_tmp_call_result_n685 = hxc_caxecraft_app_CampaignMenuFlow_advanceCampaignMenuFrame((struct hxc_caxecraft_app_CampaignMenuFrameInput){ .hxc_cancelSelection = hxc_l_tmp_load_result_n680, .hxc_confirmSelection = hxc_l_tmp_load_result_n679, .hxc_cycleSelection = hxc_l_tmp_load_result_n678, .hxc_levelCount = hxc_l_tmp_conditional_load_result_n677, .hxc_pointerHit = hxc_l_tmp_load_result_n681, .hxc_pointerPressed = hxc_l_tmp_load_result_n682, .hxc_selectedLevelIndex = hxc_l_tmp_record_field_selectedLevelIndex_n283, .hxc_selectionEnabled = true });
          struct hxc_caxecraft_app_CampaignMenuFrameOutcome hxc_l_campaignFrame = hxc_l_tmp_call_result_n685;
          int32_t hxc_l_tmp_record_field_load_result_n686 = hxc_l_campaignFrame.hxc_selectedLevelIndex;
          int32_t hxc_l_tmp_load_result_n687 = hxc_l_selectedCampaignLevelIndex;
          bool hxc_l_tmp_short_circuit_result_n285 = hxc_l_tmp_record_field_load_result_n686 != hxc_l_tmp_load_result_n687;
          if (!(hxc_l_tmp_record_field_load_result_n686 != hxc_l_tmp_load_result_n687))
          {
            hxc_l_tmp_short_circuit_result_n285 = hxc_l_campaignFrame.hxc_backRequested;
          }
          bool hxc_l_tmp_short_circuit_load_result_n689 = hxc_l_tmp_short_circuit_result_n285;
          bool hxc_l_tmp_short_circuit_result_n286 = hxc_l_tmp_short_circuit_load_result_n689;
          if (!hxc_l_tmp_short_circuit_load_result_n689)
          {
            hxc_l_tmp_short_circuit_result_n286 = hxc_l_campaignFrame.hxc_launchRequested;
          }
          if (hxc_l_tmp_short_circuit_result_n286)
          {
            struct hxc_caxecraft_audio_GameAudio *hxc_l_tmp_load_result_n692 = hxc_l_audio;
            hxc_l_gc_roots[327] = (const void *)hxc_l_tmp_load_result_n692;
            if (hxc_l_tmp_load_result_n692 == NULL)
            {
              abort();
            }
            hxc_caxecraft_audio_GameAudio_play(hxc_l_tmp_load_result_n692, (hxc_string){ (const uint8_t *)"menu", 4, true, NULL });
          }
          hxc_l_selectedCampaignLevelIndex = hxc_l_campaignFrame.hxc_selectedLevelIndex;
          if (hxc_l_campaignFrame.hxc_backRequested)
          {
            enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n696 = hxc_caxecraft_app_AppScreen_closeCampaignSelection(hxc_l_screen);
            hxc_l_screen = hxc_l_tmp_call_result_n696;
            hxc_l_accumulator = 0.0;
            hxc_l_resetMotionThisFrame = true;
          }
          else
          {
            struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n697 = hxc_l_campaign;
            hxc_l_gc_roots[328] = (const void *)hxc_l_tmp_load_result_n697;
            hxc_l_gc_roots[329] = (const void *)NULL;
            bool hxc_l_tmp_short_circuit_result_n287 = hxc_l_tmp_load_result_n697 != NULL;
            if (hxc_l_tmp_load_result_n697 != NULL)
            {
              hxc_l_tmp_short_circuit_result_n287 = hxc_l_campaignFrame.hxc_launchRequested;
            }
            if (hxc_l_tmp_short_circuit_result_n287)
            {
              struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n700 = hxc_l_session;
              hxc_l_gc_roots[330] = (const void *)hxc_l_tmp_load_result_n700;
              if (hxc_l_tmp_load_result_n700 == NULL)
              {
                abort();
              }
              bool hxc_l_tmp_instance_call_result_n701 = hxc_caxecraft_domain_GameSession_playerChangedBlocks(hxc_l_tmp_load_result_n700);
              bool hxc_l_tmp_short_circuit_result_n288 = hxc_l_tmp_instance_call_result_n701;
              if (hxc_l_tmp_instance_call_result_n701)
              {
                struct hxc_caxecraft_app_UnsavedBuilding *hxc_l_tmp_load_result_n702 = hxc_l_unsavedBuilding;
                if (hxc_l_tmp_load_result_n702 == NULL)
                {
                  abort();
                }
                bool hxc_l_tmp_class_field_load_result_n703 = (*hxc_l_tmp_load_result_n702).hxc_lossAccepted;
                hxc_l_tmp_short_circuit_result_n288 = !hxc_l_tmp_class_field_load_result_n703;
              }
              if (hxc_l_tmp_short_circuit_result_n288)
              {
                struct hxc_caxecraft_app_PauseMenu *hxc_l_tmp_load_result_n705 = hxc_l_pauseMenu;
                if (hxc_l_tmp_load_result_n705 == NULL)
                {
                  abort();
                }
                hxc_caxecraft_app_PauseMenu_ask(hxc_l_tmp_load_result_n705, (struct hxc_caxecraft_app_PlayQuestion){ .hxc_tag = hxc_caxecraft_app_PlayQuestion_EraseBuilding });
              }
              else
              {
                struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n707 = hxc_l_campaign;
                hxc_l_gc_roots[331] = (const void *)hxc_l_tmp_load_result_n707;
                if (hxc_l_tmp_load_result_n707 == NULL)
                {
                  abort();
                }
                struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n708 = (*hxc_l_tmp_load_result_n707).hxc_admittedLevels;
                hxc_l_gc_roots[332] = (const void *)hxc_l_tmp_class_field_load_result_n708;
                struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_array_get_result_n710;
                if (hxc_array_ref_get_copy(hxc_l_tmp_class_field_load_result_n708, (size_t)hxc_l_selectedCampaignLevelIndex, &hxc_l_tmp_array_get_result_n710) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_l_gc_roots[333] = (const void *)hxc_l_tmp_array_get_result_n710;
                hxc_l_requestedCampaignLevel = hxc_l_tmp_array_get_result_n710;
                hxc_l_requestedFromCampaignMenu = true;
              }
            }
          }
        }
        bool hxc_l_tmp_call_result_n712 = hxc_caxecraft_app_AppScreen_showsTitle(hxc_l_screen);
        bool hxc_l_tmp_short_circuit_result_n289 = hxc_l_tmp_call_result_n712;
        if (hxc_l_tmp_call_result_n712)
        {
          hxc_l_tmp_short_circuit_result_n289 = hxc_l_focused;
        }
        bool hxc_l_tmp_short_circuit_load_result_n714 = hxc_l_tmp_short_circuit_result_n289;
        bool hxc_l_tmp_short_circuit_result_n290 = hxc_l_tmp_short_circuit_load_result_n714;
        if (hxc_l_tmp_short_circuit_load_result_n714)
        {
          hxc_l_tmp_short_circuit_result_n290 = !hxc_l_menuUsesInput;
        }
        bool hxc_l_tmp_short_circuit_load_result_n716 = hxc_l_tmp_short_circuit_result_n290;
        bool hxc_l_tmp_short_circuit_result_n291 = hxc_l_tmp_short_circuit_load_result_n716;
        if (hxc_l_tmp_short_circuit_load_result_n716)
        {
          hxc_l_tmp_short_circuit_result_n291 = !hxc_l_questionOpened;
        }
        if (hxc_l_tmp_short_circuit_result_n291)
        {
          enum hxc_caxecraft_app_AppScreen hxc_l_screenBeforeMenu = hxc_l_screen;
          int32_t hxc_l_modeBeforeMenu = hxc_l_selectedMode;
          if (hxc_l_languagePressed)
          {
            struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n722 = hxc_l_uiCatalog;
            hxc_l_gc_roots[337] = (const void *)hxc_l_tmp_load_result_n722;
            if (hxc_l_tmp_load_result_n722 == NULL)
            {
              abort();
            }
            int32_t hxc_l_tmp_instance_call_result_n724 = hxc_caxecraft_localization_RuntimeUiCatalog_nextLocale(hxc_l_tmp_load_result_n722, hxc_l_locale);
            hxc_l_locale = hxc_l_tmp_instance_call_result_n724;
          }
          struct Vector2 hxc_l_tmp_native_call_result_n725 = GetMousePosition();
          struct Vector2 hxc_l_menuMouse = hxc_l_tmp_native_call_result_n725;
          struct Vector2 hxc_l_tmp_load_result_n726 = hxc_l_menuMouse;
          struct Vector2 hxc_l_tmp_load_result_n728 = hxc_l_menuMouse;
          int32_t hxc_l_tmp_native_call_result_n730 = GetScreenWidth();
          int32_t hxc_l_tmp_native_call_result_n731 = GetScreenHeight();
          int32_t hxc_l_tmp_call_result_n732 = hxc_caxecraft_app_TitleMenu_selectionAt((double)hxc_l_tmp_load_result_n726.x, (double)hxc_l_tmp_load_result_n728.y, (int32_t)hxc_l_tmp_native_call_result_n730, (int32_t)hxc_l_tmp_native_call_result_n731);
          int32_t hxc_l_hovered = hxc_l_tmp_call_result_n732;
          int32_t hxc_l_tmp_load_result_n733 = hxc_l_hovered;
          bool hxc_l_tmp_short_circuit_result_n297 = hxc_l_tmp_load_result_n733 >= 0;
          if (hxc_l_tmp_load_result_n733 >= 0)
          {
            bool hxc_l_tmp_native_call_result_n734 = IsMouseButtonPressed((int32_t)0);
            hxc_l_tmp_short_circuit_result_n297 = hxc_l_tmp_native_call_result_n734;
          }
          bool hxc_l_pointerPressed = hxc_l_tmp_short_circuit_result_n297;
          enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n736 = hxc_l_screen;
          int32_t hxc_l_tmp_load_result_n737 = hxc_l_selectedMode;
          struct hxc_caxecraft_app_TitleMenuState hxc_l_tmp_call_result_n739 = hxc_caxecraft_app_TitleMenuFlow_titleMenuState(hxc_l_tmp_load_result_n736, hxc_l_tmp_load_result_n737, hxc_l_myWorldsHighlighted);
          struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n740 = hxc_l_campaign;
          hxc_l_gc_roots[338] = (const void *)hxc_l_tmp_load_result_n740;
          hxc_l_gc_roots[339] = (const void *)NULL;
          bool hxc_l_tmp_load_result_n741 = hxc_l_menuNextPressed;
          bool hxc_l_tmp_load_result_n742 = hxc_l_menuConfirmPressed;
          int32_t hxc_l_tmp_load_result_n743 = hxc_l_hovered;
          struct hxc_caxecraft_app_TitleMenuState hxc_l_tmp_call_result_n746 = hxc_caxecraft_app_TitleMenuFlow_advanceTitleMenuFrame((struct hxc_caxecraft_app_TitleMenuFrameInput){ .hxc_campaignAvailable = hxc_l_tmp_load_result_n740 != NULL, .hxc_confirmMode = hxc_l_tmp_load_result_n742, .hxc_cycleMode = hxc_l_tmp_load_result_n741, .hxc_pointerChoice = hxc_l_tmp_load_result_n743, .hxc_pointerPressed = hxc_l_pointerPressed, .hxc_state = hxc_l_tmp_call_result_n739 });
          struct hxc_caxecraft_app_TitleMenuState hxc_l_menuState = hxc_l_tmp_call_result_n746;
          enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n747 = hxc_l_screen;
          int32_t hxc_l_tmp_load_result_n748 = hxc_l_selectedMode;
          struct hxc_caxecraft_app_TitleMenuState hxc_l_tmp_call_result_n750 = hxc_caxecraft_app_TitleMenuFlow_titleMenuState(hxc_l_tmp_load_result_n747, hxc_l_tmp_load_result_n748, hxc_l_myWorldsHighlighted);
          bool hxc_l_tmp_call_result_n752 = hxc_caxecraft_app_TitleMenuFlow_titleMenuChanged(hxc_l_tmp_call_result_n750, hxc_l_menuState);
          if (hxc_l_tmp_call_result_n752)
          {
            struct hxc_caxecraft_audio_GameAudio *hxc_l_tmp_load_result_n753 = hxc_l_audio;
            hxc_l_gc_roots[340] = (const void *)hxc_l_tmp_load_result_n753;
            if (hxc_l_tmp_load_result_n753 == NULL)
            {
              abort();
            }
            hxc_caxecraft_audio_GameAudio_play(hxc_l_tmp_load_result_n753, (hxc_string){ (const uint8_t *)"menu", 4, true, NULL });
          }
          hxc_l_screen = hxc_l_menuState.hxc_screen;
          hxc_l_selectedMode = hxc_l_menuState.hxc_mode;
          hxc_l_myWorldsHighlighted = hxc_l_menuState.hxc_myWorldsHighlighted;
          enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n757 = hxc_l_screen;
          enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n758 = hxc_l_screenBeforeMenu;
          bool hxc_l_tmp_short_circuit_result_n299 = hxc_l_tmp_load_result_n757 != hxc_l_tmp_load_result_n758;
          if (!(hxc_l_tmp_load_result_n757 != hxc_l_tmp_load_result_n758))
          {
            int32_t hxc_l_tmp_load_result_n759 = hxc_l_selectedMode;
            hxc_l_tmp_short_circuit_result_n299 = hxc_l_tmp_load_result_n759 != hxc_l_modeBeforeMenu;
          }
          if (hxc_l_tmp_short_circuit_result_n299)
          {
            hxc_l_accumulator = 0.0;
            hxc_l_resetMotionThisFrame = true;
          }
          enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n762 = hxc_l_screenBeforeMenu;
          bool hxc_l_tmp_short_circuit_result_n300 = hxc_l_tmp_load_result_n762 == hxc_caxecraft_app_AppScreen_Title;
          if (hxc_l_tmp_load_result_n762 == hxc_caxecraft_app_AppScreen_Title)
          {
            bool hxc_l_tmp_call_result_n765 = hxc_caxecraft_app_AppScreen_isPlaying(hxc_l_screen);
            hxc_l_tmp_short_circuit_result_n300 = hxc_l_tmp_call_result_n765;
          }
          if (hxc_l_tmp_short_circuit_result_n300)
          {
            struct hxc_caxecraft_app_UnsavedBuilding *hxc_l_tmp_load_result_n767 = hxc_l_unsavedBuilding;
            if (hxc_l_tmp_load_result_n767 == NULL)
            {
              abort();
            }
            hxc_caxecraft_app_UnsavedBuilding_playBegan(hxc_l_tmp_load_result_n767);
            hxc_l_recapturedThisFrame = true;
            DisableCursor();
          }
          else
          {
            bool hxc_l_tmp_call_result_n769 = hxc_caxecraft_app_AppScreen_showsMyWorlds(hxc_l_screen);
            if (hxc_l_tmp_call_result_n769)
            {
              struct hxc_caxecraft_app_MyWorldsScreen *hxc_l_tmp_load_result_n770 = hxc_l_myWorlds;
              hxc_l_gc_roots[341] = (const void *)hxc_l_tmp_load_result_n770;
              if (hxc_l_tmp_load_result_n770 == NULL)
              {
                abort();
              }
              hxc_caxecraft_app_MyWorldsScreen_enter(hxc_l_tmp_load_result_n770, hxc_l_locale);
              EnableCursor();
            }
          }
        }
        hxc_l_gc_roots[334] = (const void *)hxc_l_requestedCampaignLevel;
        struct hxc_caxecraft_content_CampaignLevel *hxc_l_destination_hf667d8ac4ec1 = hxc_l_requestedCampaignLevel;
        hxc_l_gc_roots[335] = (const void *)hxc_l_requestedCampaignPortal;
        hxc_l_gc_roots[336] = (const void *)NULL;
        if (hxc_l_requestedCampaignPortal != NULL)
        {
          hxc_l_gc_roots[342] = (const void *)hxc_l_requestedCampaignPortal;
          struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_class_field_load_result_n775 = (*hxc_l_requestedCampaignPortal).hxc_destinationValue;
          hxc_l_gc_roots[343] = (const void *)hxc_l_tmp_class_field_load_result_n775;
          hxc_l_destination_hf667d8ac4ec1 = hxc_l_tmp_class_field_load_result_n775;
        }
        hxc_l_gc_roots[344] = (const void *)hxc_l_destination_hf667d8ac4ec1;
        hxc_l_gc_roots[345] = (const void *)NULL;
        if (hxc_l_destination_hf667d8ac4ec1 != NULL)
        {
          int32_t hxc_l_tmp_record_field_load_result_n777 = hxc_l_character.hxc_id;
          int32_t hxc_l_tmp_record_field_load_result_n778 = hxc_l_character.hxc_vitals.hxc_health;
          struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n779 = hxc_l_contentRegistry;
          hxc_l_gc_roots[346] = (const void *)hxc_l_tmp_load_result_n779;
          if (hxc_l_tmp_load_result_n779 == NULL)
          {
            abort();
          }
          struct hxc_caxecraft_domain_AquaticProfile hxc_l_tmp_instance_call_result_n780 = hxc_caxecraft_content_RuntimeContentRegistry_defaultAquaticProfile(hxc_l_tmp_load_result_n779);
          struct hxc_caxecraft_content_LevelPlayerOptions hxc_l_playerOptions = (struct hxc_caxecraft_content_LevelPlayerOptions){ .hxc_aquaticProfile = hxc_l_tmp_instance_call_result_n780, .hxc_entityId = hxc_l_tmp_record_field_load_result_n777, .hxc_initialHealth = hxc_l_tmp_record_field_load_result_n778 };
          struct hxc_caxecraft_content_ContentGenerationSequence *hxc_l_tmp_load_result_n782 = hxc_l_generationSequence;
          hxc_l_gc_roots[347] = (const void *)hxc_l_tmp_load_result_n782;
          if (hxc_l_tmp_load_result_n782 == NULL)
          {
            abort();
          }
          int32_t hxc_l_tmp_instance_call_result_n783 = hxc_caxecraft_content_ContentGenerationSequence_allocate(hxc_l_tmp_load_result_n782);
          int32_t hxc_l_nextGeneration = hxc_l_tmp_instance_call_result_n783;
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
            struct hxc_caxecraft_app_StagedPlayableLevel *hxc_l_tmp_class_field_load_result_n786 = (*hxc_l_requestedCampaignPortal).hxc_stagedValue;
            hxc_l_gc_roots[353] = (const void *)hxc_l_tmp_class_field_load_result_n786;
            hxc_l_stagedDestination = hxc_l_tmp_class_field_load_result_n786;
          }
          hxc_l_gc_roots[354] = (const void *)hxc_l_stagedDestination;
          hxc_l_gc_roots[355] = (const void *)NULL;
          if (hxc_l_stagedDestination == NULL)
          {
            struct hxc_caxecraft_content_ContentPackageStore *hxc_l_tmp_load_result_n788 = hxc_l_contentStore;
            hxc_l_gc_roots[356] = (const void *)hxc_l_tmp_load_result_n788;
            struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n789 = hxc_l_destination_hf667d8ac4ec1;
            hxc_l_gc_roots[357] = (const void *)hxc_l_tmp_load_result_n789;
            int32_t hxc_l_tmp_load_result_n790 = hxc_l_nextGeneration;
            struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n791 = hxc_l_contentRegistry;
            hxc_l_gc_roots[358] = (const void *)hxc_l_tmp_load_result_n791;
            if (hxc_l_tmp_load_result_n791 == NULL)
            {
              abort();
            }
            struct hxc_compiler_interface_dispatch_caxecraft_scenario_ScenarioContentRegistry_value hxc_l_tmp_interface_value_n792 = (struct hxc_compiler_interface_dispatch_caxecraft_scenario_ScenarioContentRegistry_value){ .object = hxc_l_tmp_load_result_n791, .table = &hxc_itable_compiler_interface_dispatch_caxecraft_content_RuntimeContentRegistry_itable_layout_caxecraf_hb3f384641e1a61bf };
            hxc_l_gc_roots[359] = (const void *)hxc_l_tmp_interface_value_n792.object;
            hxc_l_gc_roots[360] = (const void *)hxc_l_contentRegistry;
            struct hxc_compiler_interface_dispatch_caxecraft_content_LevelContentResolver_value hxc_l_tmp_interface_value_n794 = (struct hxc_compiler_interface_dispatch_caxecraft_content_LevelContentResolver_value){ .object = hxc_l_contentRegistry, .table = &hxc_itable_compiler_interface_dispatch_caxecraft_content_RuntimeContentRegistry_itable_layout_caxecraf_h82ca4f24ca7a7b5a };
            hxc_l_gc_roots[361] = (const void *)hxc_l_tmp_interface_value_n794.object;
            struct hxc_caxecraft_content_CampaignLevelLoadResult hxc_l_tmp_call_result_n796 = hxc_caxecraft_content_CampaignRuntime_loadCampaignLevel(hxc_l_tmp_load_result_n788, hxc_l_tmp_load_result_n789, hxc_l_tmp_load_result_n790, hxc_l_tmp_interface_value_n792, hxc_l_tmp_interface_value_n794, hxc_l_playerOptions);
            hxc_l_gc_roots[362] = hxc_l_tmp_call_result_n796.hxc_tag == hxc_caxecraft_content_CampaignLevelLoadResult_CampaignLevelReady ? (const void *)hxc_l_tmp_call_result_n796.hxc_payload.hxc_CampaignLevelReady.hxc_candidate : NULL;
            hxc_l_g_haae0c243948b = hxc_l_tmp_call_result_n796;
            hxc_l_gc_roots[363] = hxc_l_g_haae0c243948b.hxc_tag == hxc_caxecraft_content_CampaignLevelLoadResult_CampaignLevelReady ? (const void *)hxc_l_g_haae0c243948b.hxc_payload.hxc_CampaignLevelReady.hxc_candidate : NULL;
            switch (hxc_l_g_haae0c243948b.hxc_tag) {
              case hxc_caxecraft_content_CampaignLevelLoadResult_CampaignLevelReady:
                {
                  hxc_l_gc_roots[367] = hxc_l_g_haae0c243948b.hxc_tag == hxc_caxecraft_content_CampaignLevelLoadResult_CampaignLevelReady ? (const void *)hxc_l_g_haae0c243948b.hxc_payload.hxc_CampaignLevelReady.hxc_candidate : NULL;
                  if (hxc_l_g_haae0c243948b.hxc_tag != hxc_caxecraft_content_CampaignLevelLoadResult_CampaignLevelReady)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_RuntimeLevelCandidate *hxc_l_tmp_enum_payload_project_n799 = hxc_l_g_haae0c243948b.hxc_payload.hxc_CampaignLevelReady.hxc_candidate;
                  hxc_l_gc_roots[368] = (const void *)hxc_l_tmp_enum_payload_project_n799;
                  struct hxc_caxecraft_content_RuntimeLevelCandidate *hxc_l_candidate_h9cb6226cfb6c = hxc_l_tmp_enum_payload_project_n799;
                  hxc_l_gc_roots[369] = (const void *)hxc_l_candidate_h9cb6226cfb6c;
                  struct hxc_caxecraft_app_PlayableLevelStageResult hxc_l_tmp_call_result_n801 = hxc_caxecraft_app_ActivePlayableLevel_stage(hxc_l_candidate_h9cb6226cfb6c);
                  hxc_l_gc_roots[370] = hxc_l_tmp_call_result_n801.hxc_tag == hxc_caxecraft_app_PlayableLevelStageResult_PlayableLevelStaged ? (const void *)hxc_l_tmp_call_result_n801.hxc_payload.hxc_PlayableLevelStaged.hxc_stage : NULL;
                  struct hxc_caxecraft_app_PlayableLevelStageResult hxc_l_g_h64f60381dc30 = hxc_l_tmp_call_result_n801;
                  hxc_l_gc_roots[371] = hxc_l_g_h64f60381dc30.hxc_tag == hxc_caxecraft_app_PlayableLevelStageResult_PlayableLevelStaged ? (const void *)hxc_l_g_h64f60381dc30.hxc_payload.hxc_PlayableLevelStaged.hxc_stage : NULL;
                  switch (hxc_l_g_h64f60381dc30.hxc_tag) {
                    case hxc_caxecraft_app_PlayableLevelStageResult_PlayableLevelStaged:
                      {
                        hxc_l_gc_roots[373] = hxc_l_g_h64f60381dc30.hxc_tag == hxc_caxecraft_app_PlayableLevelStageResult_PlayableLevelStaged ? (const void *)hxc_l_g_h64f60381dc30.hxc_payload.hxc_PlayableLevelStaged.hxc_stage : NULL;
                        if (hxc_l_g_h64f60381dc30.hxc_tag != hxc_caxecraft_app_PlayableLevelStageResult_PlayableLevelStaged)
                        {
                          abort();
                        }
                        struct hxc_caxecraft_app_StagedPlayableLevel *hxc_l_tmp_enum_payload_project_n804 = hxc_l_g_h64f60381dc30.hxc_payload.hxc_PlayableLevelStaged.hxc_stage;
                        hxc_l_gc_roots[374] = (const void *)hxc_l_tmp_enum_payload_project_n804;
                        struct hxc_caxecraft_app_StagedPlayableLevel *hxc_l_staged = hxc_l_tmp_enum_payload_project_n804;
                        hxc_l_gc_roots[375] = (const void *)hxc_l_staged;
                        hxc_l_stagedDestination = hxc_l_staged;
                        break;
                      }
                    case hxc_caxecraft_app_PlayableLevelStageResult_PlayableLevelStageRejected:
                      {
                        struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n806 = hxc_l_destination_hf667d8ac4ec1;
                        hxc_l_gc_roots[376] = (const void *)hxc_l_tmp_load_result_n806;
                        if (hxc_l_tmp_load_result_n806 == NULL)
                        {
                          abort();
                        }
                        hxc_string hxc_l_tmp_class_field_load_result_n807 = (*hxc_l_tmp_load_result_n806).hxc_id;
                        hxc_string hxc_l_tmp_string_concat_result_n808 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                        if (hxc_string_concat_ref(hxc_l_tmp_class_field_load_result_n807, (hxc_string){ (const uint8_t *)" lacks required playable bindings", 33, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n808) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        if (hxc_string_release(&hxc_l_loadProblem) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        hxc_l_loadProblem = hxc_l_tmp_string_concat_result_n808;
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
                  hxc_l_gc_roots[372] = hxc_l_g_haae0c243948b.hxc_tag == hxc_caxecraft_content_CampaignLevelLoadResult_CampaignLevelReady ? (const void *)hxc_l_g_haae0c243948b.hxc_payload.hxc_CampaignLevelReady.hxc_candidate : NULL;
                  if (hxc_l_g_haae0c243948b.hxc_tag != hxc_caxecraft_content_CampaignLevelLoadResult_CampaignLevelRejected)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_CampaignLevelLoadError hxc_l_tmp_enum_payload_project_n810 = hxc_l_g_haae0c243948b.hxc_payload.hxc_CampaignLevelRejected.hxc_error;
                  hxc_l_error = hxc_l_tmp_enum_payload_project_n810;
                  if (hxc_enum_40863044_retain(&hxc_l_error) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_call_result_n812 = hxc_caxecraft_app_CaxecraftApp_campaignLevelLoadFailure(hxc_l_error);
                  if (hxc_string_release(&hxc_l_loadProblem) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_l_loadProblem = hxc_l_tmp_call_result_n812;
                  hxc_enum_40863044_destroy(&hxc_l_error);
                  break;
                }
              default:
                {
                  abort();
                }
            }
            hxc_enum_5543d34a_destroy(&hxc_l_g_haae0c243948b);
          }
          hxc_l_gc_roots[364] = (const void *)hxc_l_stagedDestination;
          struct hxc_caxecraft_app_StagedPlayableLevel *hxc_l_readyDestination = hxc_l_stagedDestination;
          hxc_l_gc_roots[365] = (const void *)hxc_l_campaignLevel;
          struct hxc_caxecraft_content_CampaignLevel *hxc_l_startedFrom = hxc_l_campaignLevel;
          hxc_l_gc_roots[366] = (const void *)hxc_l_campaign;
          struct hxc_caxecraft_content_CampaignManifest *hxc_l_startedIn = hxc_l_campaign;
          bool hxc_l_tmp_load_result_n816 = hxc_l_requestedFromCampaignMenu;
          struct hxc_caxecraft_domain_LevelStart hxc_l_tmp_conditional_managed_result_n315 = { 0 };
          if (hxc_l_tmp_load_result_n816)
          {
            struct hxc_caxecraft_domain_LevelStart hxc_l_tmp_static_call_argument_0_n316 = hxc_l_presentStart;
            struct hxc_caxecraft_domain_LevelStart hxc_l_tmp_static_call_argument_1_n317 = hxc_l_adventureStart;
            struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n819 = hxc_l_startedFrom;
            hxc_l_gc_roots[377] = (const void *)hxc_l_tmp_load_result_n819;
            hxc_l_gc_roots[378] = (const void *)NULL;
            bool hxc_l_tmp_short_circuit_result_n318 = hxc_l_tmp_load_result_n819 != NULL;
            if (hxc_l_tmp_load_result_n819 != NULL)
            {
              hxc_l_gc_roots[381] = (const void *)hxc_l_startedFrom;
              hxc_string hxc_l_tmp_class_field_load_result_n821 = (*hxc_l_startedFrom).hxc_id;
              struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n822 = hxc_l_destination_hf667d8ac4ec1;
              hxc_l_gc_roots[382] = (const void *)hxc_l_tmp_load_result_n822;
              if (hxc_l_tmp_load_result_n822 == NULL)
              {
                abort();
              }
              hxc_string hxc_l_tmp_class_field_load_result_n823 = (*hxc_l_tmp_load_result_n822).hxc_id;
              bool hxc_l_tmp_string_equality_result_n319 = hxc_l_tmp_class_field_load_result_n821.data == NULL || hxc_l_tmp_class_field_load_result_n823.data == NULL ? hxc_l_tmp_class_field_load_result_n821.data == hxc_l_tmp_class_field_load_result_n823.data : hxc_l_tmp_class_field_load_result_n821.byte_length == hxc_l_tmp_class_field_load_result_n823.byte_length && (hxc_l_tmp_class_field_load_result_n821.byte_length == 0 || memcmp(hxc_l_tmp_class_field_load_result_n821.data, hxc_l_tmp_class_field_load_result_n823.data, hxc_l_tmp_class_field_load_result_n821.byte_length) == 0);
              hxc_l_tmp_short_circuit_result_n318 = hxc_l_tmp_string_equality_result_n319;
            }
            bool hxc_l_tmp_static_call_argument_2_n320 = hxc_l_tmp_short_circuit_result_n318;
            struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n827 = hxc_l_startedIn;
            hxc_l_gc_roots[383] = (const void *)hxc_l_tmp_load_result_n827;
            hxc_l_gc_roots[384] = (const void *)NULL;
            bool hxc_l_tmp_short_circuit_result_n321 = hxc_l_tmp_load_result_n827 != NULL;
            if (hxc_l_tmp_load_result_n827 != NULL)
            {
              hxc_l_gc_roots[385] = (const void *)hxc_l_startedIn;
              hxc_string hxc_l_tmp_class_field_load_result_n829 = (*hxc_l_startedIn).hxc_entryId;
              struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n830 = hxc_l_destination_hf667d8ac4ec1;
              hxc_l_gc_roots[386] = (const void *)hxc_l_tmp_load_result_n830;
              if (hxc_l_tmp_load_result_n830 == NULL)
              {
                abort();
              }
              hxc_string hxc_l_tmp_class_field_load_result_n831 = (*hxc_l_tmp_load_result_n830).hxc_id;
              bool hxc_l_tmp_string_equality_result_n322 = hxc_l_tmp_class_field_load_result_n829.data == NULL || hxc_l_tmp_class_field_load_result_n831.data == NULL ? hxc_l_tmp_class_field_load_result_n829.data == hxc_l_tmp_class_field_load_result_n831.data : hxc_l_tmp_class_field_load_result_n829.byte_length == hxc_l_tmp_class_field_load_result_n831.byte_length && (hxc_l_tmp_class_field_load_result_n829.byte_length == 0 || memcmp(hxc_l_tmp_class_field_load_result_n829.data, hxc_l_tmp_class_field_load_result_n831.data, hxc_l_tmp_class_field_load_result_n829.byte_length) == 0);
              hxc_l_tmp_short_circuit_result_n321 = hxc_l_tmp_string_equality_result_n322;
            }
            bool hxc_l_tmp_short_circuit_load_result_n834 = hxc_l_tmp_short_circuit_result_n321;
            struct hxc_caxecraft_domain_LevelStart hxc_l_tmp_static_call_argument_0_load_result_n835 = hxc_l_tmp_static_call_argument_0_n316;
            struct hxc_caxecraft_domain_LevelStart hxc_l_tmp_static_call_argument_1_load_result_n836 = hxc_l_tmp_static_call_argument_1_n317;
            struct hxc_caxecraft_domain_LevelStart hxc_l_tmp_call_result_n838 = hxc_caxecraft_domain_PlayerBelongings_menuStart(hxc_l_tmp_static_call_argument_0_load_result_n835, hxc_l_tmp_static_call_argument_1_load_result_n836, hxc_l_tmp_static_call_argument_2_n320, hxc_l_tmp_short_circuit_load_result_n834);
            hxc_l_tmp_conditional_managed_result_n315 = hxc_l_tmp_call_result_n838;
          }
          else
          {
            struct hxc_caxecraft_domain_GameView hxc_l_tmp_load_result_n839 = hxc_l_initialView;
            struct hxc_array_ref *hxc_l_tmp_load_result_n840 = hxc_l_itemDrops;
            struct hxc_caxecraft_domain_LevelStart hxc_l_tmp_call_result_n842 = hxc_caxecraft_domain_PlayerBelongings_levelStart(hxc_l_tmp_load_result_n839, hxc_l_tmp_load_result_n840, hxc_l_inventory);
            hxc_l_tmp_conditional_managed_result_n315 = hxc_l_tmp_call_result_n842;
          }
          struct hxc_caxecraft_domain_LevelStart hxc_l_tmp_conditional_managed_move_result_n843 = hxc_l_tmp_conditional_managed_result_n315;
          hxc_l_nextStart = hxc_l_tmp_conditional_managed_move_result_n843;
          bool hxc_l_destinationPublished = false;
          hxc_l_gc_roots[379] = (const void *)hxc_l_readyDestination;
          hxc_l_gc_roots[380] = (const void *)NULL;
          if (hxc_l_readyDestination != NULL)
          {
            struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_load_result_n845 = hxc_l_activeLevel;
            hxc_l_gc_roots[387] = (const void *)hxc_l_tmp_load_result_n845;
            if (hxc_l_tmp_load_result_n845 == NULL)
            {
              abort();
            }
            hxc_l_gc_roots[388] = (const void *)hxc_l_readyDestination;
            struct hxc_caxecraft_app_PlayableLevelPublicationResult hxc_l_tmp_instance_call_result_n847 = hxc_caxecraft_app_ActivePlayableLevel_publishStaged(hxc_l_tmp_load_result_n845, hxc_l_readyDestination);
            struct hxc_caxecraft_app_PlayableLevelPublicationResult hxc_l_g_hd7eda3677e51 = hxc_l_tmp_instance_call_result_n847;
            switch (hxc_l_g_hd7eda3677e51.hxc_tag) {
              case hxc_caxecraft_app_PlayableLevelPublicationResult_PlayableLevelPublished:
                {
                  if (hxc_l_g_hd7eda3677e51.hxc_tag != hxc_caxecraft_app_PlayableLevelPublicationResult_PlayableLevelPublished)
                  {
                    abort();
                  }
                  int32_t hxc_l_tmp_enum_payload_project_n850 = hxc_l_g_hd7eda3677e51.hxc_payload.hxc_PlayableLevelPublished.hxc_active;
                  int32_t hxc_l_selected = hxc_l_tmp_enum_payload_project_n850;
                  hxc_l_destinationPublished = true;
                  struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n851 = hxc_l_levelProblems;
                  if (hxc_l_tmp_load_result_n851 == NULL)
                  {
                    abort();
                  }
                  hxc_caxecraft_app_LevelProblemBoard_clear(hxc_l_tmp_load_result_n851);
                  if (hxc_l_requestedFromCampaignMenu)
                  {
                    struct hxc_caxecraft_app_ShortSigns *hxc_l_tmp_load_result_n853 = hxc_l_shortSigns;
                    if (hxc_l_tmp_load_result_n853 == NULL)
                    {
                      abort();
                    }
                    hxc_caxecraft_app_ShortSigns_clear(hxc_l_tmp_load_result_n853);
                  }
                  hxc_l_gc_roots[391] = (const void *)hxc_l_destination_hf667d8ac4ec1;
                  hxc_l_campaignLevel = hxc_l_destination_hf667d8ac4ec1;
                  struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n855 = hxc_l_destination_hf667d8ac4ec1;
                  hxc_l_gc_roots[392] = (const void *)hxc_l_tmp_load_result_n855;
                  if (hxc_l_tmp_load_result_n855 == NULL)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_class_field_load_result_n856 = (*hxc_l_tmp_load_result_n855).hxc_id;
                  hxc_string hxc_l_tmp_string_assignment_replacement_owner_n326 = hxc_l_tmp_class_field_load_result_n856;
                  if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n326) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n857 = hxc_l_tmp_string_assignment_replacement_owner_n326;
                  if (hxc_string_release(&hxc_l_levelLabel) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_l_levelLabel = hxc_l_tmp_string_assignment_replacement_owned_load_result_n857;
                  hxc_l_gc_roots[393] = (const void *)hxc_l_campaign;
                  struct hxc_caxecraft_content_CampaignManifest *hxc_l_selectedCampaign_h558b874ec390 = hxc_l_campaign;
                  hxc_l_gc_roots[394] = (const void *)hxc_l_selectedCampaign_h558b874ec390;
                  hxc_l_gc_roots[395] = (const void *)NULL;
                  if (hxc_l_selectedCampaign_h558b874ec390 != NULL)
                  {
                    int32_t hxc_l_g_hbbac28a93b0c = 0;
                    struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n860 = hxc_l_selectedCampaign_h558b874ec390;
                    hxc_l_gc_roots[396] = (const void *)hxc_l_tmp_load_result_n860;
                    if (hxc_l_tmp_load_result_n860 == NULL)
                    {
                      abort();
                    }
                    struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n861 = (*hxc_l_tmp_load_result_n860).hxc_admittedLevels;
                    hxc_l_gc_roots[397] = (const void *)hxc_l_tmp_class_field_load_result_n861;
                    int32_t hxc_l_tmp_array_length_result_n862;
                    if (hxc_array_ref_length(hxc_l_tmp_class_field_load_result_n861, &hxc_l_tmp_array_length_result_n862) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    int32_t hxc_l_g1_hb66f6d74f5e8 = hxc_l_tmp_array_length_result_n862;
                    while (1)
                    {
                      int32_t hxc_l_tmp_load_result_n863 = hxc_l_g_hbbac28a93b0c;
                      if (!(hxc_l_tmp_load_result_n863 < hxc_l_g1_hb66f6d74f5e8))
                      {
                        break;
                      }
                      int32_t hxc_l_tmp_increment_load_result_n865 = hxc_l_g_hbbac28a93b0c;
                      hxc_l_g_hbbac28a93b0c = hxc_i32_add_wrapping(hxc_l_tmp_increment_load_result_n865, 1);
                      int32_t hxc_l_index_hb475e6b34835 = hxc_l_tmp_increment_load_result_n865;
                      struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n866 = hxc_l_selectedCampaign_h558b874ec390;
                      hxc_l_gc_roots[405] = (const void *)hxc_l_tmp_load_result_n866;
                      if (hxc_l_tmp_load_result_n866 == NULL)
                      {
                        abort();
                      }
                      struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n867 = (*hxc_l_tmp_load_result_n866).hxc_admittedLevels;
                      hxc_l_gc_roots[406] = (const void *)hxc_l_tmp_class_field_load_result_n867;
                      struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_array_get_result_n869;
                      if (hxc_array_ref_get_copy(hxc_l_tmp_class_field_load_result_n867, (size_t)hxc_l_index_hb475e6b34835, &hxc_l_tmp_array_get_result_n869) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_l_gc_roots[407] = (const void *)hxc_l_tmp_array_get_result_n869;
                      if (hxc_l_tmp_array_get_result_n869 == NULL)
                      {
                        abort();
                      }
                      hxc_string hxc_l_tmp_class_field_load_result_n870 = (*hxc_l_tmp_array_get_result_n869).hxc_id;
                      struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n871 = hxc_l_destination_hf667d8ac4ec1;
                      hxc_l_gc_roots[408] = (const void *)hxc_l_tmp_load_result_n871;
                      if (hxc_l_tmp_load_result_n871 == NULL)
                      {
                        abort();
                      }
                      hxc_string hxc_l_tmp_class_field_load_result_n872 = (*hxc_l_tmp_load_result_n871).hxc_id;
                      bool hxc_l_tmp_string_equality_result_n331 = hxc_l_tmp_class_field_load_result_n870.data == NULL || hxc_l_tmp_class_field_load_result_n872.data == NULL ? hxc_l_tmp_class_field_load_result_n870.data == hxc_l_tmp_class_field_load_result_n872.data : hxc_l_tmp_class_field_load_result_n870.byte_length == hxc_l_tmp_class_field_load_result_n872.byte_length && (hxc_l_tmp_class_field_load_result_n870.byte_length == 0 || memcmp(hxc_l_tmp_class_field_load_result_n870.data, hxc_l_tmp_class_field_load_result_n872.data, hxc_l_tmp_class_field_load_result_n870.byte_length) == 0);
                      if (hxc_l_tmp_string_equality_result_n331)
                      {
                        hxc_l_selectedCampaignLevelIndex = hxc_l_index_hb475e6b34835;
                      }
                    }
                  }
                  struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_load_result_n876 = hxc_l_activeLevel;
                  hxc_l_gc_roots[398] = (const void *)hxc_l_tmp_load_result_n876;
                  if (hxc_l_tmp_load_result_n876 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_class_field_load_result_n877 = (*hxc_l_tmp_load_result_n876).hxc_activeView;
                  hxc_l_gc_roots[399] = (const void *)hxc_l_tmp_class_field_load_result_n877;
                  hxc_l_levelView_h13a3dcf678d7 = hxc_l_tmp_class_field_load_result_n877;
                  hxc_l_gc_roots[400] = (const void *)hxc_l_activeLevel;
                  struct hxc_caxecraft_content_ActiveContent *hxc_l_tmp_class_field_load_result_n879 = (*hxc_l_activeLevel).hxc_content;
                  hxc_l_gc_roots[401] = (const void *)hxc_l_tmp_class_field_load_result_n879;
                  if (hxc_l_tmp_class_field_load_result_n879 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_LoadedContentGeneration *hxc_l_tmp_class_field_load_result_n880 = (*hxc_l_tmp_class_field_load_result_n879).hxc_active;
                  hxc_l_gc_roots[402] = (const void *)hxc_l_tmp_class_field_load_result_n880;
                  if (hxc_l_tmp_class_field_load_result_n880 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_class_field_load_result_n881 = (*hxc_l_tmp_class_field_load_result_n880).hxc_ownedSession;
                  hxc_l_gc_roots[403] = (const void *)hxc_l_tmp_class_field_load_result_n881;
                  hxc_l_session = hxc_l_tmp_class_field_load_result_n881;
                  struct hxc_caxecraft_domain_LevelStart hxc_l_tmp_record_assignment_replacement_owner_n332 = hxc_l_nextStart;
                  if (hxc_record_c4001759_retain(&hxc_l_tmp_record_assignment_replacement_owner_n332) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_domain_LevelStart hxc_l_tmp_record_assignment_replacement_owned_load_result_n883 = hxc_l_tmp_record_assignment_replacement_owner_n332;
                  hxc_record_c4001759_destroy(&hxc_l_presentStart);
                  hxc_l_presentStart = hxc_l_tmp_record_assignment_replacement_owned_load_result_n883;
                  struct hxc_caxecraft_app_UnsavedBuilding *hxc_l_tmp_load_result_n884 = hxc_l_unsavedBuilding;
                  if (hxc_l_tmp_load_result_n884 == NULL)
                  {
                    abort();
                  }
                  hxc_caxecraft_app_UnsavedBuilding_playBegan(hxc_l_tmp_load_result_n884);
                  struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owner_n333 = hxc_l_nextStart.hxc_hotbar;
                  if (hxc_record_87f21908_retain(&hxc_l_tmp_record_assignment_replacement_owner_n333) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owned_load_result_n886 = hxc_l_tmp_record_assignment_replacement_owner_n333;
                  hxc_record_87f21908_destroy(&hxc_l_inventory);
                  hxc_l_inventory = hxc_l_tmp_record_assignment_replacement_owned_load_result_n886;
                  struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n887 = hxc_l_session;
                  hxc_l_gc_roots[404] = (const void *)hxc_l_tmp_load_result_n887;
                  struct hxc_caxecraft_domain_PlayerArrival hxc_l_tmp_call_result_n889 = hxc_caxecraft_domain_PlayerBelongings_unpackBelongings(hxc_l_tmp_load_result_n887, hxc_l_nextStart.hxc_belongings);
                  hxc_l_arrival = hxc_l_tmp_call_result_n889;
                  if (!hxc_l_arrival.hxc_resolved)
                  {
                    hxc_l_quit = true;
                  }
                  struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n891 = hxc_l_session;
                  hxc_l_gc_roots[409] = (const void *)hxc_l_tmp_load_result_n891;
                  if (hxc_l_tmp_load_result_n891 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_domain_GameView hxc_l_tmp_instance_call_result_n892 = hxc_caxecraft_domain_GameSession_view(hxc_l_tmp_load_result_n891);
                  hxc_record_afcab840_destroy(&hxc_l_initialView);
                  hxc_l_initialView = hxc_l_tmp_instance_call_result_n892;
                  if (!hxc_l_initialView.hxc_valid)
                  {
                    hxc_l_quit = true;
                  }
                  else
                  {
                    hxc_l_character = hxc_l_initialView.hxc_localPlayer;
                    hxc_l_conversation = (struct hxc_optional_caxecraft_app_ConversationState){ .hxc_has_value = false };
                    hxc_string hxc_l_tmp_string_assignment_replacement_owner_n335 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                    if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n335) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n895 = hxc_l_tmp_string_assignment_replacement_owner_n335;
                    if (hxc_string_release(&hxc_l_activeDialogue) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_l_activeDialogue = hxc_l_tmp_string_assignment_replacement_owned_load_result_n895;
                    struct hxc_array_ref *hxc_l_tmp_array_create_result_n896 = NULL;
                    if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(hxc_string), _Alignof(hxc_string), NULL, hxc_array_4c9e169c_element_copy, hxc_array_4c9e169c_element_assign, hxc_array_4c9e169c_element_destroy }, &hxc_l_tmp_array_create_result_n896) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    if (hxc_array_ref_release(hxc_l_waitingTalks) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_l_waitingTalks = hxc_l_tmp_array_create_result_n896;
                    hxc_string hxc_l_tmp_string_assignment_replacement_owner_n336 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                    if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n336) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n897 = hxc_l_tmp_string_assignment_replacement_owner_n336;
                    if (hxc_string_release(&hxc_l_latestJournalId) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_l_latestJournalId = hxc_l_tmp_string_assignment_replacement_owned_load_result_n897;
                    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n898 = hxc_l_levelView_h13a3dcf678d7;
                    hxc_l_gc_roots[410] = (const void *)hxc_l_tmp_load_result_n898;
                    if (hxc_l_tmp_load_result_n898 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n899 = (*hxc_l_tmp_load_result_n898).hxc_levelPresentation;
                    hxc_l_gc_roots[411] = (const void *)hxc_l_tmp_class_field_load_result_n899;
                    if (hxc_l_tmp_class_field_load_result_n899 == NULL)
                    {
                      abort();
                    }
                    hxc_string hxc_l_tmp_class_field_load_result_n900 = (*hxc_l_tmp_class_field_load_result_n899).hxc_startingObjective;
                    hxc_string hxc_l_tmp_string_assignment_replacement_owner_n337 = hxc_l_tmp_class_field_load_result_n900;
                    if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n337) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n901 = hxc_l_tmp_string_assignment_replacement_owner_n337;
                    if (hxc_string_release(&hxc_l_currentObjectiveId) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_l_currentObjectiveId = hxc_l_tmp_string_assignment_replacement_owned_load_result_n901;
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n902 = hxc_l_session;
                    hxc_l_gc_roots[412] = (const void *)hxc_l_tmp_load_result_n902;
                    hxc_l_gc_roots[413] = (const void *)hxc_l_levelView_h13a3dcf678d7;
                    struct hxc_caxecraft_app_AvailableInteractionTarget hxc_l_tmp_call_result_n904 = hxc_caxecraft_app_AvailableInteraction_nearestAvailableInteraction(hxc_l_tmp_load_result_n902, hxc_l_levelView_h13a3dcf678d7);
                    hxc_l_tmp_static_call_argument_0_owner_n338 = hxc_l_tmp_call_result_n904;
                    enum hxc_caxecraft_app_InteractionPrompt hxc_l_tmp_call_result_n906 = hxc_caxecraft_app_AvailableInteraction_promptForAvailableInteraction(hxc_l_tmp_static_call_argument_0_owner_n338);
                    hxc_l_availableInteractionPrompt = hxc_l_tmp_call_result_n906;
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n907 = hxc_l_session;
                    hxc_l_gc_roots[414] = (const void *)hxc_l_tmp_load_result_n907;
                    if (hxc_l_tmp_load_result_n907 == NULL)
                    {
                      abort();
                    }
                    struct hxc_array_ref *hxc_l_tmp_instance_call_result_n908 = hxc_caxecraft_domain_GameSession_actorControllerStateSnapshots(hxc_l_tmp_load_result_n907);
                    hxc_l_phases = hxc_l_tmp_instance_call_result_n908;
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n909 = hxc_l_session;
                    hxc_l_gc_roots[415] = (const void *)hxc_l_tmp_load_result_n909;
                    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n910 = hxc_l_levelView_h13a3dcf678d7;
                    hxc_l_gc_roots[416] = (const void *)hxc_l_tmp_load_result_n910;
                    struct hxc_array_ref *hxc_l_tmp_call_result_n912 = hxc_caxecraft_app_EnemyRoster_observeEnemies(hxc_l_tmp_load_result_n909, hxc_l_tmp_load_result_n910, hxc_l_phases);
                    hxc_l_publishedEnemies = hxc_l_tmp_call_result_n912;
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n913 = hxc_l_session;
                    hxc_l_gc_roots[417] = (const void *)hxc_l_tmp_load_result_n913;
                    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n914 = hxc_l_levelView_h13a3dcf678d7;
                    hxc_l_gc_roots[418] = (const void *)hxc_l_tmp_load_result_n914;
                    bool hxc_l_tmp_call_result_n916 = hxc_caxecraft_app_CaxecraftApp_dialogueActorsAreValid(hxc_l_tmp_load_result_n913, hxc_l_tmp_load_result_n914, hxc_l_phases);
                    bool hxc_l_tmp_short_circuit_result_n341 = !hxc_l_tmp_call_result_n916;
                    if (!!hxc_l_tmp_call_result_n916)
                    {
                      bool hxc_l_tmp_array_reference_equality_result_n342 = hxc_l_publishedEnemies == NULL;
                      hxc_l_tmp_short_circuit_result_n341 = hxc_l_tmp_array_reference_equality_result_n342;
                    }
                    if (hxc_l_tmp_short_circuit_result_n341)
                    {
                      hxc_l_quit = true;
                    }
                    bool hxc_l_tmp_array_reference_equality_result_n343 = hxc_l_publishedEnemies == NULL;
                    bool hxc_l_tmp_array_reference_equality_result_result_n921 = hxc_l_tmp_array_reference_equality_result_n343;
                    struct hxc_array_ref *hxc_l_tmp_conditional_managed_result_n344 = { 0 };
                    if (hxc_l_tmp_array_reference_equality_result_result_n921)
                    {
                      struct hxc_array_ref *hxc_l_tmp_array_create_result_n922 = NULL;
                      if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(struct hxc_caxecraft_app_EnemyObservation), _Alignof(struct hxc_caxecraft_app_EnemyObservation), NULL, hxc_array_d2712f07_element_copy, hxc_array_d2712f07_element_assign, hxc_array_d2712f07_element_destroy }, &hxc_l_tmp_array_create_result_n922) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_l_tmp_conditional_managed_result_n344 = hxc_l_tmp_array_create_result_n922;
                    }
                    else
                    {
                      hxc_l_tmp_conditional_managed_result_n344 = hxc_l_publishedEnemies;
                      if (hxc_array_ref_retain(hxc_l_tmp_conditional_managed_result_n344) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                    }
                    struct hxc_array_ref *hxc_l_tmp_conditional_managed_move_result_n924 = hxc_l_tmp_conditional_managed_result_n344;
                    if (hxc_array_ref_release(hxc_l_enemies) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_l_enemies = hxc_l_tmp_conditional_managed_move_result_n924;
                    hxc_l_swordCombat = (struct hxc_caxecraft_gameplay_SwordCombatState){ .hxc_cooldownTicks = 0 };
                    struct hxc_array_ref *hxc_l_tmp_array_local_assignment_replacement_owner_n345 = hxc_l_arrival.hxc_itemDrops;
                    if (hxc_array_ref_retain(hxc_l_tmp_array_local_assignment_replacement_owner_n345) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    struct hxc_array_ref *hxc_l_tmp_array_local_assignment_replacement_owned_load_result_n927 = hxc_l_tmp_array_local_assignment_replacement_owner_n345;
                    if (hxc_array_ref_release(hxc_l_itemDrops) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_l_itemDrops = hxc_l_tmp_array_local_assignment_replacement_owned_load_result_n927;
                    hxc_l_cameraWaterBlend = 0.0;
                    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n928 = hxc_l_levelView_h13a3dcf678d7;
                    hxc_l_gc_roots[419] = (const void *)hxc_l_tmp_load_result_n928;
                    if (hxc_l_tmp_load_result_n928 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_scenario_ScenarioTransform hxc_l_tmp_class_field_load_result_n929 = (*hxc_l_tmp_load_result_n928).hxc_playerSpawn;
                    struct hxc_caxecraft_domain_CompanionPoint hxc_l_tmp_call_result_n930 = hxc_caxecraft_app_SpawnCameraHeading_headingForSpawn(hxc_l_tmp_class_field_load_result_n929);
                    struct hxc_caxecraft_domain_CompanionPoint hxc_l_publishedHeading = hxc_l_tmp_call_result_n930;
                    hxc_l_lookX = hxc_l_publishedHeading.hxc_x;
                    hxc_l_lookY = hxc_l_publishedHeading.hxc_y;
                    hxc_l_lookZ = hxc_l_publishedHeading.hxc_z;
                    hxc_l_accumulator = 0.0;
                    struct hxc_caxecraft_app_MotionHistory hxc_l_tmp_call_result_n935 = hxc_caxecraft_app_MotionInterpolation_start(hxc_l_character.hxc_body);
                    hxc_l_motionHistory = hxc_l_tmp_call_result_n935;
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
                    struct hxc_caxecraft_app_TerrainRenderer *hxc_l_tmp_owned_class_field_address_n936 = &(*hxc_l_self).hxc_terrainRenderer;
                    struct hxc_caxecraft_app_TerrainChunkCache *hxc_l_tmp_owned_class_field_address_n937 = &(*hxc_l_tmp_owned_class_field_address_n936).hxc_cache;
                    hxc_caxecraft_app_TerrainChunkCache_invalidateAll(hxc_l_tmp_owned_class_field_address_n937);
                    hxc_l_gc_roots[420] = (const void *)NULL;
                    hxc_l_preparedPortal = NULL;
                    if (hxc_l_self == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_app_TerrainRenderer *hxc_l_tmp_owned_class_field_address_n938 = &(*hxc_l_self).hxc_portalTerrainRenderer;
                    struct hxc_caxecraft_app_TerrainChunkCache *hxc_l_tmp_owned_class_field_address_n939 = &(*hxc_l_tmp_owned_class_field_address_n938).hxc_cache;
                    hxc_caxecraft_app_TerrainChunkCache_invalidateAll(hxc_l_tmp_owned_class_field_address_n939);
                    hxc_l_gc_roots[421] = (const void *)hxc_l_campaign;
                    struct hxc_caxecraft_content_CampaignManifest *hxc_l_nextCampaign = hxc_l_campaign;
                    hxc_l_gc_roots[422] = (const void *)hxc_l_campaignLevel;
                    struct hxc_caxecraft_content_CampaignLevel *hxc_l_nextCampaignLevel = hxc_l_campaignLevel;
                    struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n942 = hxc_l_nextCampaign;
                    hxc_l_gc_roots[423] = (const void *)hxc_l_tmp_load_result_n942;
                    hxc_l_gc_roots[424] = (const void *)NULL;
                    bool hxc_l_tmp_short_circuit_result_n349 = hxc_l_tmp_load_result_n942 != NULL;
                    if (hxc_l_tmp_load_result_n942 != NULL)
                    {
                      hxc_l_gc_roots[425] = (const void *)hxc_l_nextCampaignLevel;
                      hxc_l_gc_roots[426] = (const void *)NULL;
                      hxc_l_tmp_short_circuit_result_n349 = hxc_l_nextCampaignLevel != NULL;
                    }
                    if (hxc_l_tmp_short_circuit_result_n349)
                    {
                      int32_t hxc_l_tmp_record_field_load_result_n945 = hxc_l_character.hxc_id;
                      int32_t hxc_l_tmp_record_field_load_result_n946 = hxc_l_character.hxc_vitals.hxc_health;
                      struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n947 = hxc_l_contentRegistry;
                      hxc_l_gc_roots[427] = (const void *)hxc_l_tmp_load_result_n947;
                      if (hxc_l_tmp_load_result_n947 == NULL)
                      {
                        abort();
                      }
                      struct hxc_caxecraft_domain_AquaticProfile hxc_l_tmp_instance_call_result_n948 = hxc_caxecraft_content_RuntimeContentRegistry_defaultAquaticProfile(hxc_l_tmp_load_result_n947);
                      struct hxc_caxecraft_content_LevelPlayerOptions hxc_l_nextPortalPlayer = (struct hxc_caxecraft_content_LevelPlayerOptions){ .hxc_aquaticProfile = hxc_l_tmp_instance_call_result_n948, .hxc_entityId = hxc_l_tmp_record_field_load_result_n945, .hxc_initialHealth = hxc_l_tmp_record_field_load_result_n946 };
                      struct hxc_caxecraft_content_ContentPackageStore *hxc_l_tmp_load_result_n950 = hxc_l_contentStore;
                      hxc_l_gc_roots[428] = (const void *)hxc_l_tmp_load_result_n950;
                      struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n951 = hxc_l_nextCampaign;
                      hxc_l_gc_roots[429] = (const void *)hxc_l_tmp_load_result_n951;
                      struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n952 = hxc_l_nextCampaignLevel;
                      hxc_l_gc_roots[430] = (const void *)hxc_l_tmp_load_result_n952;
                      struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n953 = hxc_l_levelView_h13a3dcf678d7;
                      hxc_l_gc_roots[431] = (const void *)hxc_l_tmp_load_result_n953;
                      struct hxc_caxecraft_content_ContentGenerationSequence *hxc_l_tmp_load_result_n954 = hxc_l_generationSequence;
                      hxc_l_gc_roots[432] = (const void *)hxc_l_tmp_load_result_n954;
                      if (hxc_l_tmp_load_result_n954 == NULL)
                      {
                        abort();
                      }
                      int32_t hxc_l_tmp_instance_call_result_n955 = hxc_caxecraft_content_ContentGenerationSequence_allocate(hxc_l_tmp_load_result_n954);
                      struct hxc_caxecraft_content_LevelPlayerOptions hxc_l_tmp_load_result_n956 = hxc_l_nextPortalPlayer;
                      hxc_l_gc_roots[433] = (const void *)(struct hxc_caxecraft_app_CampaignPortalPreloadRequest){ .hxc_campaign = hxc_l_tmp_load_result_n951, .hxc_nextGeneration = hxc_l_tmp_instance_call_result_n955, .hxc_playerOptions = hxc_l_tmp_load_result_n956, .hxc_sourceLevel = hxc_l_tmp_load_result_n952, .hxc_sourceView = hxc_l_tmp_load_result_n953, .hxc_store = hxc_l_tmp_load_result_n950 }.hxc_campaign;
                      hxc_l_gc_roots[434] = (const void *)(struct hxc_caxecraft_app_CampaignPortalPreloadRequest){ .hxc_campaign = hxc_l_tmp_load_result_n951, .hxc_nextGeneration = hxc_l_tmp_instance_call_result_n955, .hxc_playerOptions = hxc_l_tmp_load_result_n956, .hxc_sourceLevel = hxc_l_tmp_load_result_n952, .hxc_sourceView = hxc_l_tmp_load_result_n953, .hxc_store = hxc_l_tmp_load_result_n950 }.hxc_sourceLevel;
                      hxc_l_gc_roots[435] = (const void *)(struct hxc_caxecraft_app_CampaignPortalPreloadRequest){ .hxc_campaign = hxc_l_tmp_load_result_n951, .hxc_nextGeneration = hxc_l_tmp_instance_call_result_n955, .hxc_playerOptions = hxc_l_tmp_load_result_n956, .hxc_sourceLevel = hxc_l_tmp_load_result_n952, .hxc_sourceView = hxc_l_tmp_load_result_n953, .hxc_store = hxc_l_tmp_load_result_n950 }.hxc_sourceView;
                      hxc_l_gc_roots[436] = (const void *)(struct hxc_caxecraft_app_CampaignPortalPreloadRequest){ .hxc_campaign = hxc_l_tmp_load_result_n951, .hxc_nextGeneration = hxc_l_tmp_instance_call_result_n955, .hxc_playerOptions = hxc_l_tmp_load_result_n956, .hxc_sourceLevel = hxc_l_tmp_load_result_n952, .hxc_sourceView = hxc_l_tmp_load_result_n953, .hxc_store = hxc_l_tmp_load_result_n950 }.hxc_store;
                      hxc_l_gc_roots[437] = (const void *)hxc_l_contentRegistry;
                      struct hxc_compiler_interface_dispatch_caxecraft_scenario_ScenarioContentRegistry_value hxc_l_tmp_interface_value_n959 = (struct hxc_compiler_interface_dispatch_caxecraft_scenario_ScenarioContentRegistry_value){ .object = hxc_l_contentRegistry, .table = &hxc_itable_compiler_interface_dispatch_caxecraft_content_RuntimeContentRegistry_itable_layout_caxecraf_hb3f384641e1a61bf };
                      hxc_l_gc_roots[438] = (const void *)hxc_l_tmp_interface_value_n959.object;
                      hxc_l_gc_roots[439] = (const void *)hxc_l_contentRegistry;
                      struct hxc_compiler_interface_dispatch_caxecraft_content_LevelContentResolver_value hxc_l_tmp_interface_value_n961 = (struct hxc_compiler_interface_dispatch_caxecraft_content_LevelContentResolver_value){ .object = hxc_l_contentRegistry, .table = &hxc_itable_compiler_interface_dispatch_caxecraft_content_RuntimeContentRegistry_itable_layout_caxecraf_h82ca4f24ca7a7b5a };
                      hxc_l_gc_roots[440] = (const void *)hxc_l_tmp_interface_value_n961.object;
                      struct hxc_caxecraft_app_CampaignPortalPreloadResult hxc_l_tmp_call_result_n962 = hxc_caxecraft_app_CampaignPortal_preloadCampaignPortal((struct hxc_caxecraft_app_CampaignPortalPreloadRequest){ .hxc_campaign = hxc_l_tmp_load_result_n951, .hxc_nextGeneration = hxc_l_tmp_instance_call_result_n955, .hxc_playerOptions = hxc_l_tmp_load_result_n956, .hxc_sourceLevel = hxc_l_tmp_load_result_n952, .hxc_sourceView = hxc_l_tmp_load_result_n953, .hxc_store = hxc_l_tmp_load_result_n950 }, hxc_l_tmp_interface_value_n959, hxc_l_tmp_interface_value_n961);
                      hxc_l_gc_roots[441] = hxc_l_tmp_call_result_n962.hxc_tag == hxc_caxecraft_app_CampaignPortalPreloadResult_CampaignPortalReady ? (const void *)hxc_l_tmp_call_result_n962.hxc_payload.hxc_CampaignPortalReady.hxc_portal : NULL;
                      hxc_l_g_hde8be4c88a28 = hxc_l_tmp_call_result_n962;
                      hxc_l_gc_roots[442] = hxc_l_g_hde8be4c88a28.hxc_tag == hxc_caxecraft_app_CampaignPortalPreloadResult_CampaignPortalReady ? (const void *)hxc_l_g_hde8be4c88a28.hxc_payload.hxc_CampaignPortalReady.hxc_portal : NULL;
                      switch (hxc_l_g_hde8be4c88a28.hxc_tag) {
                        case hxc_caxecraft_app_CampaignPortalPreloadResult_CampaignPortalNotDeclared:
                          {
                            break;
                          }
                        case hxc_caxecraft_app_CampaignPortalPreloadResult_CampaignPortalReady:
                          {
                            hxc_l_gc_roots[443] = hxc_l_g_hde8be4c88a28.hxc_tag == hxc_caxecraft_app_CampaignPortalPreloadResult_CampaignPortalReady ? (const void *)hxc_l_g_hde8be4c88a28.hxc_payload.hxc_CampaignPortalReady.hxc_portal : NULL;
                            if (hxc_l_g_hde8be4c88a28.hxc_tag != hxc_caxecraft_app_CampaignPortalPreloadResult_CampaignPortalReady)
                            {
                              abort();
                            }
                            struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_tmp_enum_payload_project_n965 = hxc_l_g_hde8be4c88a28.hxc_payload.hxc_CampaignPortalReady.hxc_portal;
                            hxc_l_gc_roots[444] = (const void *)hxc_l_tmp_enum_payload_project_n965;
                            struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_portal_h3eaeb113654b = hxc_l_tmp_enum_payload_project_n965;
                            hxc_l_gc_roots[445] = (const void *)hxc_l_portal_h3eaeb113654b;
                            hxc_l_preparedPortal = hxc_l_portal_h3eaeb113654b;
                            struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_tmp_load_result_n967 = hxc_l_portal_h3eaeb113654b;
                            hxc_l_gc_roots[446] = (const void *)hxc_l_tmp_load_result_n967;
                            if (hxc_l_tmp_load_result_n967 == NULL)
                            {
                              abort();
                            }
                            struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_class_field_load_result_n968 = (*hxc_l_tmp_load_result_n967).hxc_destinationValue;
                            hxc_l_gc_roots[447] = (const void *)hxc_l_tmp_class_field_load_result_n968;
                            if (hxc_l_tmp_class_field_load_result_n968 == NULL)
                            {
                              abort();
                            }
                            hxc_string hxc_l_tmp_class_field_load_result_n969 = (*hxc_l_tmp_class_field_load_result_n968).hxc_id;
                            hxc_string hxc_l_tmp_string_concat_result_n970 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                            if (hxc_string_concat_ref((hxc_string){ (const uint8_t *)"caxecraft: campaign-portal=", 27, true, NULL }, hxc_l_tmp_class_field_load_result_n969, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n970) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            hxc_l_tmp_sys_println_string_argument_owner_n353 = hxc_l_tmp_string_concat_result_n970;
                            if (hxc_io_println(hxc_l_tmp_sys_println_string_argument_owner_n353) != HXC_STATUS_OK)
                            {
                              if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n353) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              hxc_enum_9b450cfc_destroy(&hxc_l_g_hde8be4c88a28);
                              if (hxc_array_ref_release(hxc_l_publishedEnemies) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              if (hxc_array_ref_release(hxc_l_phases) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              hxc_enum_e13ea882_destroy(&hxc_l_tmp_static_call_argument_0_owner_n338);
                              hxc_record_b103f3ac_destroy(&hxc_l_arrival);
                              hxc_record_c4001759_destroy(&hxc_l_nextStart);
                              if (hxc_string_release(&hxc_l_loadProblem) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              hxc_record_afcab840_destroy(&hxc_l_initialView);
                              if (hxc_string_release(&hxc_l_tmp_object_storage_n150.hxc_answer) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              hxc_optional_ec65b701_destroy(&hxc_l_tmp_object_storage_n148.hxc_shown);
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
                              hxc_optional_d8c3ad0a_destroy(&hxc_l_activeEditorTestPlay);
                              hxc_record_f6127605_destroy(&hxc_l_tmp_record_field_logicalPath_receiver_owner_n16);
                              hxc_enum_fcb4401b_destroy(&hxc_l_g_h14daa0fd57c5);
                              if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              abort();
                            }
                            if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n353) != HXC_STATUS_OK)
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
                      hxc_enum_9b450cfc_destroy(&hxc_l_g_hde8be4c88a28);
                    }
                    hxc_l_resetMotionThisFrame = true;
                    if (hxc_l_requestedFromCampaignMenu)
                    {
                      enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n974 = hxc_caxecraft_app_AppScreen_startSelectedCampaign(hxc_l_screen);
                      hxc_l_screen = hxc_l_tmp_call_result_n974;
                      hxc_l_recapturedThisFrame = true;
                      DisableCursor();
                    }
                    hxc_string hxc_l_tmp_string_concat_result_n976 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                    if (hxc_string_concat_ref((hxc_string){ (const uint8_t *)"caxecraft: campaign-level=", 26, true, NULL }, hxc_l_levelLabel, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n976) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_l_tmp_string_concat_left_owner_n354 = hxc_l_tmp_string_concat_result_n976;
                    hxc_string hxc_l_tmp_string_concat_result_n978 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                    if (hxc_string_concat_ref(hxc_l_tmp_string_concat_left_owner_n354, (hxc_string){ (const uint8_t *)" generation=", 12, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n978) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_l_tmp_string_concat_left_owner_n355 = hxc_l_tmp_string_concat_result_n978;
                    hxc_string hxc_l_tmp_string_concat_left_borrow_result_n979 = hxc_l_tmp_string_concat_left_owner_n355;
                    hxc_string hxc_l_tmp_std_string_int_result_n981 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                    if (hxc_string_from_int32(hxc_l_selected, hxc_default_allocator(), &hxc_l_tmp_std_string_int_result_n981) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_l_tmp_string_concat_right_owner_n356 = hxc_l_tmp_std_string_int_result_n981;
                    hxc_string hxc_l_tmp_string_concat_result_n983 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                    if (hxc_string_concat_ref(hxc_l_tmp_string_concat_left_borrow_result_n979, hxc_l_tmp_string_concat_right_owner_n356, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n983) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_l_tmp_sys_println_string_argument_owner_n357 = hxc_l_tmp_string_concat_result_n983;
                    if (hxc_io_println(hxc_l_tmp_sys_println_string_argument_owner_n357) != HXC_STATUS_OK)
                    {
                      if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n357) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n356) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n355) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n354) != HXC_STATUS_OK)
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
                      hxc_enum_e13ea882_destroy(&hxc_l_tmp_static_call_argument_0_owner_n338);
                      hxc_record_b103f3ac_destroy(&hxc_l_arrival);
                      hxc_record_c4001759_destroy(&hxc_l_nextStart);
                      if (hxc_string_release(&hxc_l_loadProblem) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_record_afcab840_destroy(&hxc_l_initialView);
                      if (hxc_string_release(&hxc_l_tmp_object_storage_n150.hxc_answer) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_optional_ec65b701_destroy(&hxc_l_tmp_object_storage_n148.hxc_shown);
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
                      hxc_optional_d8c3ad0a_destroy(&hxc_l_activeEditorTestPlay);
                      hxc_record_f6127605_destroy(&hxc_l_tmp_record_field_logicalPath_receiver_owner_n16);
                      hxc_enum_fcb4401b_destroy(&hxc_l_g_h14daa0fd57c5);
                      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      abort();
                    }
                    if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n357) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n356) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n355) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n354) != HXC_STATUS_OK)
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
                    hxc_enum_e13ea882_destroy(&hxc_l_tmp_static_call_argument_0_owner_n338);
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
          struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_tmp_load_result_n985 = hxc_l_requestedCampaignPortal;
          hxc_l_gc_roots[389] = (const void *)hxc_l_tmp_load_result_n985;
          hxc_l_gc_roots[390] = (const void *)NULL;
          bool hxc_l_tmp_short_circuit_result_n358 = hxc_l_tmp_load_result_n985 != NULL;
          if (hxc_l_tmp_load_result_n985 != NULL)
          {
            hxc_l_tmp_short_circuit_result_n358 = !hxc_l_destinationPublished;
          }
          if (hxc_l_tmp_short_circuit_result_n358)
          {
            hxc_l_gc_roots[448] = (const void *)NULL;
            hxc_l_preparedPortal = NULL;
            hxc_l_gc_roots[449] = (const void *)hxc_l_destination_hf667d8ac4ec1;
            hxc_l_pendingCampaignLevel = hxc_l_destination_hf667d8ac4ec1;
            struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n989 = hxc_l_destination_hf667d8ac4ec1;
            hxc_l_gc_roots[450] = (const void *)hxc_l_tmp_load_result_n989;
            if (hxc_l_tmp_load_result_n989 == NULL)
            {
              abort();
            }
            hxc_string hxc_l_tmp_class_field_load_result_n990 = (*hxc_l_tmp_load_result_n989).hxc_id;
            hxc_string hxc_l_tmp_string_assignment_replacement_owner_n359 = hxc_l_tmp_class_field_load_result_n990;
            if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n359) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n991 = hxc_l_tmp_string_assignment_replacement_owner_n359;
            if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_pendingCampaignLabel = hxc_l_tmp_string_assignment_replacement_owned_load_result_n991;
            hxc_l_loadingFramePresented = false;
            enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n993 = hxc_caxecraft_app_AppScreen_beginLoading(hxc_l_screen);
            hxc_l_screen = hxc_l_tmp_call_result_n993;
            EnableCursor();
          }
          else
          {
            if (!hxc_l_destinationPublished)
            {
              if (hxc_l_requestedFromAuthoredExit)
              {
                struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n996 = hxc_l_session;
                hxc_l_gc_roots[451] = (const void *)hxc_l_tmp_load_result_n996;
                if (hxc_l_tmp_load_result_n996 == NULL)
                {
                  abort();
                }
                hxc_caxecraft_domain_GameSession_keepExitOpen(hxc_l_tmp_load_result_n996);
              }
              struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_static_call_argument_0_n360 = hxc_l_levelProblems;
              bool hxc_l_tmp_load_result_n998 = hxc_l_requestedFromAuthoredExit;
              struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_conditional_managed_result_n361 = { 0 };
              if (hxc_l_tmp_load_result_n998)
              {
                hxc_string hxc_l_tmp_enum_payload_0_owner_n362 = hxc_l_loadProblem;
                if (hxc_string_retain(hxc_l_tmp_enum_payload_0_owner_n362) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_l_tmp_conditional_managed_result_n361 = (struct hxc_caxecraft_app_LevelProblem){ .hxc_tag = hxc_caxecraft_app_LevelProblem_NextLevelUnavailable, .hxc_payload.hxc_NextLevelUnavailable.hxc_detail = hxc_l_tmp_enum_payload_0_owner_n362 };
              }
              else
              {
                hxc_string hxc_l_tmp_enum_payload_0_owner_n363 = hxc_l_loadProblem;
                if (hxc_string_retain(hxc_l_tmp_enum_payload_0_owner_n363) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_l_tmp_conditional_managed_result_n361 = (struct hxc_caxecraft_app_LevelProblem){ .hxc_tag = hxc_caxecraft_app_LevelProblem_ChosenLevelUnavailable, .hxc_payload.hxc_ChosenLevelUnavailable.hxc_detail = hxc_l_tmp_enum_payload_0_owner_n363 };
              }
              struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_conditional_managed_move_result_n1005 = hxc_l_tmp_conditional_managed_result_n361;
              hxc_l_tmp_static_call_argument_1_owner_n364 = hxc_l_tmp_conditional_managed_move_result_n1005;
              struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_borrow_result_n1006 = hxc_l_tmp_static_call_argument_1_owner_n364;
              hxc_string hxc_l_tmp_load_result_n1007 = hxc_l_levelLabel;
              struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n1008 = hxc_l_uiCatalog;
              hxc_l_gc_roots[452] = (const void *)hxc_l_tmp_load_result_n1008;
              hxc_caxecraft_app_CaxecraftApp_showLevelProblem(hxc_l_tmp_static_call_argument_0_n360, hxc_l_tmp_static_call_argument_1_borrow_result_n1006, hxc_l_tmp_load_result_n1007, hxc_l_tmp_load_result_n1008);
              hxc_enum_d1b7194a_destroy(&hxc_l_tmp_static_call_argument_1_owner_n364);
            }
          }
          if (hxc_l_requestedFromAuthoredExit)
          {
            hxc_l_gc_roots[453] = (const void *)NULL;
            hxc_l_pendingCampaignLevel = NULL;
            hxc_string hxc_l_tmp_string_assignment_replacement_owner_n365 = (hxc_string){ (const uint8_t *)"", 0, true, NULL };
            if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n365) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n1011 = hxc_l_tmp_string_assignment_replacement_owner_n365;
            if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_pendingCampaignLabel = hxc_l_tmp_string_assignment_replacement_owned_load_result_n1011;
            hxc_l_loadingFramePresented = false;
            enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n1013 = hxc_caxecraft_app_AppScreen_finishLoading(hxc_l_screen);
            hxc_l_screen = hxc_l_tmp_call_result_n1013;
            hxc_l_recapturedThisFrame = true;
            DisableCursor();
          }
          hxc_record_c4001759_destroy(&hxc_l_nextStart);
          if (hxc_string_release(&hxc_l_loadProblem) != HXC_STATUS_OK)
          {
            abort();
          }
        }
        struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1014 = hxc_l_levelView_h13a3dcf678d7;
        hxc_l_gc_roots[351] = (const void *)hxc_l_tmp_load_result_n1014;
        if (hxc_l_tmp_load_result_n1014 == NULL)
        {
          abort();
        }
        struct hxc_caxecraft_scenario_ScenarioTransform hxc_l_tmp_class_field_load_result_n1015 = (*hxc_l_tmp_load_result_n1014).hxc_playerSpawn;
        struct hxc_caxecraft_scenario_ScenarioTransform hxc_l_spawnTransform = hxc_l_tmp_class_field_load_result_n1015;
        if (hxc_l_quitPressed)
        {
          hxc_l_quit = true;
        }
        if (hxc_l_hotbarSelection >= 0)
        {
          struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_load_result_n1018 = hxc_l_inventory;
          struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_call_result_n1020 = hxc_caxecraft_gameplay_Inventory_select(hxc_l_tmp_load_result_n1018, hxc_l_hotbarSelection);
          hxc_record_87f21908_destroy(&hxc_l_inventory);
          hxc_l_inventory = hxc_l_tmp_call_result_n1020;
        }
        if (hxc_l_hotbarCycle != 0)
        {
          struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_load_result_n1022 = hxc_l_inventory;
          struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_call_result_n1024 = hxc_caxecraft_gameplay_Inventory_cycle(hxc_l_tmp_load_result_n1022, hxc_l_hotbarCycle);
          hxc_record_87f21908_destroy(&hxc_l_inventory);
          hxc_l_inventory = hxc_l_tmp_call_result_n1024;
        }
        bool hxc_l_conversationOwnedInput = false;
        struct hxc_optional_caxecraft_app_ConversationState hxc_l_openConversation = hxc_l_conversation;
        bool hxc_l_tmp_call_result_n1027 = hxc_caxecraft_app_AppScreen_isPlaying(hxc_l_screen);
        bool hxc_l_tmp_short_circuit_result_n369 = hxc_l_tmp_call_result_n1027;
        if (hxc_l_tmp_call_result_n1027)
        {
          hxc_l_tmp_short_circuit_result_n369 = hxc_l_openConversation.hxc_has_value;
        }
        bool hxc_l_tmp_short_circuit_load_result_n1029 = hxc_l_tmp_short_circuit_result_n369;
        bool hxc_l_tmp_short_circuit_result_n370 = hxc_l_tmp_short_circuit_load_result_n1029;
        if (hxc_l_tmp_short_circuit_load_result_n1029)
        {
          bool hxc_l_tmp_string_null_equality_result_n371 = hxc_l_activeDialogue.data != NULL;
          hxc_l_tmp_short_circuit_result_n370 = hxc_l_tmp_string_null_equality_result_n371;
        }
        bool hxc_l_tmp_short_circuit_load_result_n1032 = hxc_l_tmp_short_circuit_result_n370;
        bool hxc_l_tmp_short_circuit_result_n372 = hxc_l_tmp_short_circuit_load_result_n1032;
        if (hxc_l_tmp_short_circuit_load_result_n1032)
        {
          hxc_l_tmp_short_circuit_result_n372 = hxc_l_character.hxc_vitals.hxc_health > 0;
        }
        if (hxc_l_tmp_short_circuit_result_n372)
        {
          hxc_l_conversationOwnedInput = true;
          struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1035 = hxc_l_levelView_h13a3dcf678d7;
          hxc_l_gc_roots[454] = (const void *)hxc_l_tmp_load_result_n1035;
          if (hxc_l_tmp_load_result_n1035 == NULL)
          {
            abort();
          }
          struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n1036 = (*hxc_l_tmp_load_result_n1035).hxc_levelPresentation;
          hxc_l_gc_roots[455] = (const void *)hxc_l_tmp_class_field_load_result_n1036;
          struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_levelView1_h502e16c1095e = hxc_l_tmp_class_field_load_result_n1036;
          struct hxc_optional_caxecraft_app_ConversationState hxc_l_tmp_load_result_n1037 = hxc_l_openConversation;
          if (!hxc_l_tmp_load_result_n1037.hxc_has_value)
          {
            abort();
          }
          int32_t hxc_l_openConversation1 = hxc_l_tmp_load_result_n1037.hxc_value.hxc_lineIndex;
          hxc_string hxc_l_line_h06657b11a9f5 = { 0 };
          switch (hxc_l_locale) {
            case 0:
              {
                hxc_l_line_h06657b11a9f5 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                if (hxc_string_retain(hxc_l_line_h06657b11a9f5) != HXC_STATUS_OK)
                {
                  abort();
                }
                break;
              }
            case 1:
              {
                hxc_l_line_h06657b11a9f5 = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                if (hxc_string_retain(hxc_l_line_h06657b11a9f5) != HXC_STATUS_OK)
                {
                  abort();
                }
                break;
              }
            default:
              {
                hxc_l_line_h06657b11a9f5 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                if (hxc_string_retain(hxc_l_line_h06657b11a9f5) != HXC_STATUS_OK)
                {
                  abort();
                }
                break;
              }
          }
          hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n1041 = hxc_l_line_h06657b11a9f5;
          hxc_l_tmp_managed_flow_owner_n376 = hxc_l_tmp_managed_flow_carrier_move_result_n1041;
          struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n1042 = hxc_l_levelView1_h502e16c1095e;
          hxc_l_gc_roots[456] = (const void *)hxc_l_tmp_load_result_n1042;
          if (hxc_l_tmp_load_result_n1042 == NULL)
          {
            abort();
          }
          hxc_string hxc_l_tmp_load_result_n1043 = hxc_l_activeDialogue;
          int32_t hxc_l_tmp_load_result_n1044 = hxc_l_openConversation1;
          hxc_string hxc_l_tmp_instance_call_result_n1046 = hxc_caxecraft_content_RuntimeLevelPresentation_dialogueLine(hxc_l_tmp_load_result_n1042, hxc_l_tmp_load_result_n1043, hxc_l_tmp_load_result_n1044, hxc_l_tmp_managed_flow_owner_n376);
          hxc_l_line_h164d1135d252 = hxc_l_tmp_instance_call_result_n1046;
          struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1047 = hxc_l_levelView_h13a3dcf678d7;
          hxc_l_gc_roots[457] = (const void *)hxc_l_tmp_load_result_n1047;
          if (hxc_l_tmp_load_result_n1047 == NULL)
          {
            abort();
          }
          struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n1048 = (*hxc_l_tmp_load_result_n1047).hxc_levelPresentation;
          hxc_l_gc_roots[458] = (const void *)hxc_l_tmp_class_field_load_result_n1048;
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
          hxc_string hxc_l_tmp_load_result_n1053 = hxc_l_line_h164d1135d252;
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
          struct hxc_caxecraft_app_ConversationAdvance hxc_l_g_h1a72398decd9 = hxc_l_tmp_call_result_n1059;
          switch (hxc_l_g_h1a72398decd9.hxc_tag) {
            case hxc_caxecraft_app_ConversationAdvance_ConversationContinues:
              {
                if (hxc_l_g_h1a72398decd9.hxc_tag != hxc_caxecraft_app_ConversationAdvance_ConversationContinues)
                {
                  abort();
                }
                struct hxc_caxecraft_app_ConversationState hxc_l_tmp_enum_payload_project_n1062 = hxc_l_g_h1a72398decd9.hxc_payload.hxc_ConversationContinues.hxc_state;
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
                bool hxc_l_tmp_string_null_equality_result_n381 = hxc_l_activeDialogue.data == NULL;
                bool hxc_l_tmp_string_null_equality_result_result_n1068 = hxc_l_tmp_string_null_equality_result_n381;
                struct hxc_optional_caxecraft_app_ConversationState hxc_l_tmp_conditional_result_n382 = (struct hxc_optional_caxecraft_app_ConversationState){ .hxc_has_value = false };
                if (hxc_l_tmp_string_null_equality_result_result_n1068)
                {
                  hxc_l_tmp_conditional_result_n382 = (struct hxc_optional_caxecraft_app_ConversationState){ .hxc_has_value = false };
                }
                else
                {
                  struct hxc_caxecraft_app_ConversationState hxc_l_tmp_call_result_n1069 = hxc_caxecraft_app_ConversationFlow_beginConversation();
                  hxc_l_tmp_conditional_result_n382 = (struct hxc_optional_caxecraft_app_ConversationState){ .hxc_has_value = true, .hxc_value = hxc_l_tmp_call_result_n1069 };
                }
                hxc_l_conversation = hxc_l_tmp_conditional_result_n382;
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
          if (hxc_string_release(&hxc_l_line_h164d1135d252) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n376) != HXC_STATUS_OK)
          {
            abort();
          }
        }
        else
        {
          bool hxc_l_tmp_call_result_n1073 = hxc_caxecraft_app_AppScreen_isPlaying(hxc_l_screen);
          bool hxc_l_tmp_short_circuit_result_n383 = hxc_l_tmp_call_result_n1073;
          if (hxc_l_tmp_call_result_n1073)
          {
            hxc_l_tmp_short_circuit_result_n383 = hxc_l_interactPressed;
          }
          if (hxc_l_tmp_short_circuit_result_n383)
          {
            if (hxc_l_character.hxc_vitals.hxc_health <= 0)
            {
              struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1077 = hxc_l_session;
              hxc_l_gc_roots[459] = (const void *)hxc_l_tmp_load_result_n1077;
              if (hxc_l_tmp_load_result_n1077 == NULL)
              {
                abort();
              }
              hxc_l_gc_roots[460] = (const void *)hxc_l_session;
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
              hxc_l_gc_roots[461] = (const void *)hxc_l_tmp_load_result_n1091;
              hxc_l_gc_roots[462] = (const void *)hxc_l_levelView_h13a3dcf678d7;
              struct hxc_caxecraft_app_AvailableInteractionTarget hxc_l_tmp_call_result_n1093 = hxc_caxecraft_app_AvailableInteraction_nearestAvailableInteraction(hxc_l_tmp_load_result_n1091, hxc_l_levelView_h13a3dcf678d7);
              hxc_l_g_h2a146584a899 = hxc_l_tmp_call_result_n1093;
              switch (hxc_l_g_h2a146584a899.hxc_tag) {
                case hxc_caxecraft_app_AvailableInteractionTarget_NoAvailableInteraction:
                  {
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1095 = hxc_l_session;
                    hxc_l_gc_roots[463] = (const void *)hxc_l_tmp_load_result_n1095;
                    if (hxc_l_tmp_load_result_n1095 == NULL)
                    {
                      abort();
                    }
                    double hxc_l_tmp_load_result_n1096 = hxc_l_lookX;
                    hxc_caxecraft_domain_GameSession_askCompanion(hxc_l_tmp_load_result_n1095, hxc_l_tmp_load_result_n1096, hxc_l_lookZ);
                    break;
                  }
                case hxc_caxecraft_app_AvailableInteractionTarget_DialogueInteraction:
                  {
                    if (hxc_l_g_h2a146584a899.hxc_tag != hxc_caxecraft_app_AvailableInteractionTarget_DialogueInteraction)
                    {
                      abort();
                    }
                    int32_t hxc_l_tmp_enum_payload_project_n1099 = hxc_l_g_h2a146584a899.hxc_payload.hxc_DialogueInteraction.hxc_id;
                    int32_t hxc_l_id_hf7869aca0167 = hxc_l_tmp_enum_payload_project_n1099;
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1100 = hxc_l_session;
                    hxc_l_gc_roots[464] = (const void *)hxc_l_tmp_load_result_n1100;
                    if (hxc_l_tmp_load_result_n1100 == NULL)
                    {
                      abort();
                    }
                    bool hxc_l_tmp_instance_call_result_n1102 = hxc_caxecraft_domain_GameSession_interactWithActor(hxc_l_tmp_load_result_n1100, hxc_l_id_hf7869aca0167);
                    if (!hxc_l_tmp_instance_call_result_n1102)
                    {
                      struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n1103 = hxc_l_levelProblems;
                      hxc_l_tmp_static_call_argument_1_owner_n388 = (struct hxc_caxecraft_app_LevelProblem){ .hxc_tag = hxc_caxecraft_app_LevelProblem_RulesBusy };
                      struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_borrow_result_n1105 = hxc_l_tmp_static_call_argument_1_owner_n388;
                      hxc_string hxc_l_tmp_load_result_n1106 = hxc_l_levelLabel;
                      hxc_l_gc_roots[466] = (const void *)hxc_l_uiCatalog;
                      hxc_caxecraft_app_CaxecraftApp_showLevelProblem(hxc_l_tmp_load_result_n1103, hxc_l_tmp_static_call_argument_1_borrow_result_n1105, hxc_l_tmp_load_result_n1106, hxc_l_uiCatalog);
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
                    hxc_string hxc_l_tmp_enum_payload_project_n1109 = hxc_l_g_h2a146584a899.hxc_payload.hxc_StatefulObjectInteraction.hxc_id;
                    hxc_l_id_h97e25aaeef62 = hxc_l_tmp_enum_payload_project_n1109;
                    if (hxc_string_retain(hxc_l_id_h97e25aaeef62) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1110 = hxc_l_session;
                    hxc_l_gc_roots[465] = (const void *)hxc_l_tmp_load_result_n1110;
                    if (hxc_l_tmp_load_result_n1110 == NULL)
                    {
                      abort();
                    }
                    bool hxc_l_tmp_instance_call_result_n1112 = hxc_caxecraft_domain_GameSession_interactWithStatefulObject(hxc_l_tmp_load_result_n1110, hxc_l_id_h97e25aaeef62);
                    if (!hxc_l_tmp_instance_call_result_n1112)
                    {
                      struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n1113 = hxc_l_levelProblems;
                      hxc_l_tmp_static_call_argument_1_owner_n390 = (struct hxc_caxecraft_app_LevelProblem){ .hxc_tag = hxc_caxecraft_app_LevelProblem_RulesBusy };
                      struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_borrow_result_n1115 = hxc_l_tmp_static_call_argument_1_owner_n390;
                      hxc_string hxc_l_tmp_load_result_n1116 = hxc_l_levelLabel;
                      hxc_l_gc_roots[467] = (const void *)hxc_l_uiCatalog;
                      hxc_caxecraft_app_CaxecraftApp_showLevelProblem(hxc_l_tmp_load_result_n1113, hxc_l_tmp_static_call_argument_1_borrow_result_n1115, hxc_l_tmp_load_result_n1116, hxc_l_uiCatalog);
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
              struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1118 = hxc_l_session;
              hxc_l_gc_roots[468] = (const void *)hxc_l_tmp_load_result_n1118;
              if (hxc_l_tmp_load_result_n1118 == NULL)
              {
                abort();
              }
              struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_tmp_instance_call_result_n1119 = hxc_caxecraft_domain_GameSession_ruleFailure(hxc_l_tmp_load_result_n1118);
              hxc_l_stopped = hxc_l_tmp_instance_call_result_n1119;
              struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_tmp_load_result_n1120 = hxc_l_stopped;
              bool hxc_l_tmp_short_circuit_result_n392 = hxc_l_tmp_load_result_n1120.hxc_has_value;
              if (hxc_l_tmp_load_result_n1120.hxc_has_value)
              {
                hxc_l_tmp_short_circuit_result_n392 = hxc_l_availableInteractionPrompt != hxc_caxecraft_app_InteractionPrompt_NoInteractionPrompt;
              }
              if (hxc_l_tmp_short_circuit_result_n392)
              {
                struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n1124 = hxc_l_levelProblems;
                if (hxc_l_tmp_load_result_n1124 == NULL)
                {
                  abort();
                }
                struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_tmp_load_result_n1125 = hxc_l_stopped;
                if (!hxc_l_tmp_load_result_n1125.hxc_has_value)
                {
                  abort();
                }
                struct hxc_caxecraft_scenario_FlowFailure hxc_l_tmp_enum_payload_0_owner_n393 = hxc_l_tmp_load_result_n1125.hxc_value;
                if (hxc_record_74cb1b98_retain(&hxc_l_tmp_enum_payload_0_owner_n393) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_l_tmp_instance_call_argument_0_owner_n394 = (struct hxc_caxecraft_app_LevelProblem){ .hxc_tag = hxc_caxecraft_app_LevelProblem_RulesStopped, .hxc_payload.hxc_RulesStopped.hxc_failure = hxc_l_tmp_enum_payload_0_owner_n393 };
                hxc_caxecraft_app_LevelProblemBoard_report(hxc_l_tmp_load_result_n1124, hxc_l_tmp_instance_call_argument_0_owner_n394);
                hxc_enum_d1b7194a_destroy(&hxc_l_tmp_instance_call_argument_0_owner_n394);
              }
              hxc_optional_6514a383_destroy(&hxc_l_stopped);
              hxc_enum_e13ea882_destroy(&hxc_l_g_h2a146584a899);
            }
          }
        }
        enum hxc_caxecraft_app_AppScreen hxc_l_tmp_record_field_screen_n396 = hxc_l_screen;
        bool hxc_l_tmp_record_field_focused_n397 = hxc_l_focused;
        bool hxc_l_tmp_record_field_playerDefeated_n398 = hxc_l_character.hxc_vitals.hxc_health <= 0;
        bool hxc_l_tmp_load_result_n1133 = hxc_l_pausePressed;
        bool hxc_l_tmp_short_circuit_result_n399 = hxc_l_tmp_load_result_n1133;
        if (hxc_l_tmp_load_result_n1133)
        {
          hxc_l_tmp_short_circuit_result_n399 = !hxc_l_menuUsesInput;
        }
        bool hxc_l_tmp_short_circuit_load_result_n1135 = hxc_l_tmp_short_circuit_result_n399;
        bool hxc_l_tmp_load_result_n1136 = hxc_l_resumeRequested;
        bool hxc_l_tmp_load_result_n1137 = hxc_l_questionOpened;
        bool hxc_l_tmp_record_field_focused_load_result_n1138 = hxc_l_tmp_record_field_focused_n397;
        bool hxc_l_tmp_record_field_playerDefeated_load_result_n1139 = hxc_l_tmp_record_field_playerDefeated_n398;
        struct hxc_caxecraft_app_PlayScreenFrameOutcome hxc_l_tmp_call_result_n1142 = hxc_caxecraft_app_AppScreen_advancePlayScreenFrame((struct hxc_caxecraft_app_PlayScreenFrameInput){ .hxc_focused = hxc_l_tmp_record_field_focused_load_result_n1138, .hxc_pausePressed = hxc_l_tmp_short_circuit_load_result_n1135, .hxc_playerDefeated = hxc_l_tmp_record_field_playerDefeated_load_result_n1139, .hxc_questionOpened = hxc_l_tmp_load_result_n1137, .hxc_resumeRequested = hxc_l_tmp_load_result_n1136, .hxc_screen = hxc_l_tmp_record_field_screen_n396 });
        struct hxc_caxecraft_app_PlayScreenFrameOutcome hxc_l_playScreenFrame = hxc_l_tmp_call_result_n1142;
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
        bool hxc_l_tmp_call_result_n1150 = hxc_caxecraft_app_AppScreen_showsTitle(hxc_l_screen);
        bool hxc_l_onTitle = hxc_l_tmp_call_result_n1150;
        bool hxc_l_tmp_call_result_n1152 = hxc_caxecraft_app_AppScreen_showsCampaignSelection(hxc_l_screen);
        bool hxc_l_onCampaignSelect = hxc_l_tmp_call_result_n1152;
        bool hxc_l_tmp_call_result_n1154 = hxc_caxecraft_app_AppScreen_showsLoading(hxc_l_screen);
        bool hxc_l_onLoading = hxc_l_tmp_call_result_n1154;
        bool hxc_l_tmp_call_result_n1156 = hxc_caxecraft_app_AppScreen_showsMyWorlds(hxc_l_screen);
        bool hxc_l_onMyWorlds = hxc_l_tmp_call_result_n1156;
        bool hxc_l_tmp_call_result_n1158 = hxc_caxecraft_app_AppScreen_showsEditor(hxc_l_screen);
        bool hxc_l_onEditor = hxc_l_tmp_call_result_n1158;
        bool hxc_l_tmp_call_result_n1160 = hxc_caxecraft_app_AppScreen_pausesSimulation(hxc_l_screen);
        bool hxc_l_paused = hxc_l_tmp_call_result_n1160;
        bool hxc_l_tmp_call_result_n1162 = hxc_caxecraft_app_AppScreen_capturesPointer(hxc_l_screen);
        bool hxc_l_captured = hxc_l_tmp_call_result_n1162;
        int32_t hxc_l_editorNavigationCommand = 0;
        hxc_l_editorActionForFrame = (struct hxc_caxecraft_app_EditorScreenAction){ .hxc_tag = hxc_caxecraft_app_EditorScreenAction_StayInEditor };
        hxc_l_gc_roots[469] = (struct hxc_caxecraft_app_MyWorldsAction){ .hxc_tag = hxc_caxecraft_app_MyWorldsAction_StayInMyWorlds }.hxc_tag == hxc_caxecraft_app_MyWorldsAction_EditWorld ? (const void *)(struct hxc_caxecraft_app_MyWorldsAction){ .hxc_tag = hxc_caxecraft_app_MyWorldsAction_StayInMyWorlds }.hxc_payload.hxc_EditWorld.hxc_editor : NULL;
        struct hxc_caxecraft_app_MyWorldsAction hxc_l_myWorldsActionForFrame = (struct hxc_caxecraft_app_MyWorldsAction){ .hxc_tag = hxc_caxecraft_app_MyWorldsAction_StayInMyWorlds };
        bool hxc_l_tmp_load_result_n1165 = hxc_l_onEditor;
        bool hxc_l_tmp_short_circuit_result_n410 = hxc_l_tmp_load_result_n1165;
        if (!hxc_l_tmp_load_result_n1165)
        {
          hxc_l_tmp_short_circuit_result_n410 = hxc_l_onMyWorlds;
        }
        if (hxc_l_tmp_short_circuit_result_n410)
        {
          if (hxc_l_self == NULL)
          {
            abort();
          }
          struct hxc_caxecraft_input_NavigationRepeater *hxc_l_tmp_owned_class_field_address_n1168 = &(*hxc_l_self).hxc_editorNavigation;
          struct hxc_caxecraft_input_NavigationSample hxc_l_tmp_call_result_n1169 = hxc_caxecraft_app_RaylibNavigationInput_samplePrimaryGamepad();
          int32_t hxc_l_tmp_instance_call_result_n1171 = hxc_caxecraft_input_NavigationRepeater_advance(hxc_l_tmp_owned_class_field_address_n1168, hxc_l_tmp_call_result_n1169, hxc_l_frameSeconds);
          hxc_l_editorNavigationCommand = hxc_l_tmp_instance_call_result_n1171;
        }
        else
        {
          if (hxc_l_self == NULL)
          {
            abort();
          }
          struct hxc_caxecraft_input_NavigationRepeater *hxc_l_tmp_owned_class_field_address_n1172 = &(*hxc_l_self).hxc_editorNavigation;
          hxc_caxecraft_input_NavigationRepeater_release(hxc_l_tmp_owned_class_field_address_n1172);
        }
        enum hxc_caxecraft_domain_PlayerCameraMode hxc_l_tmp_load_result_n1173 = hxc_l_cameraMode;
        double hxc_l_tmp_load_result_n1174 = hxc_l_lookX;
        double hxc_l_tmp_load_result_n1175 = hxc_l_lookY;
        double hxc_l_tmp_load_result_n1176 = hxc_l_lookZ;
        bool hxc_l_tmp_load_result_n1177 = hxc_l_captured;
        bool hxc_l_tmp_load_result_n1178 = hxc_l_conversationOwnedInput;
        bool hxc_l_tmp_load_result_n1179 = hxc_l_cameraTogglePressed;
        double hxc_l_tmp_load_result_n1180 = hxc_l_lookYaw;
        double hxc_l_tmp_load_result_n1181 = hxc_l_lookPitch;
        bool hxc_l_tmp_load_result_n1182 = hxc_l_jumpPressed;
        struct hxc_caxecraft_domain_PlayerLookFrameOutcome hxc_l_tmp_call_result_n1185 = hxc_caxecraft_domain_PlayerCamera_advancePlayerLookFrame((struct hxc_caxecraft_domain_PlayerLookFrameInput){ .hxc_blockedByConversation = hxc_l_tmp_load_result_n1178, .hxc_captured = hxc_l_tmp_load_result_n1177, .hxc_jumpPressed = hxc_l_tmp_load_result_n1182, .hxc_jumpQueued = hxc_l_jumpQueued, .hxc_lookX = hxc_l_tmp_load_result_n1174, .hxc_lookY = hxc_l_tmp_load_result_n1175, .hxc_lookZ = hxc_l_tmp_load_result_n1176, .hxc_mode = hxc_l_tmp_load_result_n1173, .hxc_pitchDelta = hxc_l_tmp_load_result_n1181, .hxc_togglePressed = hxc_l_tmp_load_result_n1179, .hxc_yawDelta = hxc_l_tmp_load_result_n1180 });
        struct hxc_caxecraft_domain_PlayerLookFrameOutcome hxc_l_lookFrame = hxc_l_tmp_call_result_n1185;
        hxc_l_cameraMode = hxc_l_lookFrame.hxc_mode;
        hxc_l_lookX = hxc_l_lookFrame.hxc_lookX;
        hxc_l_lookY = hxc_l_lookFrame.hxc_lookY;
        hxc_l_lookZ = hxc_l_lookFrame.hxc_lookZ;
        hxc_l_jumpQueued = hxc_l_lookFrame.hxc_jumpQueued;
        bool hxc_l_tmp_load_result_n1191 = hxc_l_captured;
        bool hxc_l_tmp_short_circuit_result_n412 = hxc_l_tmp_load_result_n1191;
        if (hxc_l_tmp_load_result_n1191)
        {
          hxc_l_tmp_short_circuit_result_n412 = !hxc_l_conversationOwnedInput;
        }
        bool hxc_l_tmp_short_circuit_load_result_n1193 = hxc_l_tmp_short_circuit_result_n412;
        bool hxc_l_tmp_short_circuit_result_n413 = hxc_l_tmp_short_circuit_load_result_n1193;
        if (hxc_l_tmp_short_circuit_load_result_n1193)
        {
          hxc_l_tmp_short_circuit_result_n413 = !hxc_l_recapturedThisFrame;
        }
        if (hxc_l_tmp_short_circuit_result_n413)
        {
          struct hxc_caxecraft_app_FlightControl *hxc_l_tmp_load_result_n1196 = hxc_l_flightControl;
          if (hxc_l_tmp_load_result_n1196 == NULL)
          {
            abort();
          }
          bool hxc_l_tmp_load_result_n1197 = hxc_l_flyPressed;
          bool hxc_l_tmp_load_result_n1198 = hxc_l_jumpPressed;
          hxc_caxecraft_app_FlightControl_noteInput(hxc_l_tmp_load_result_n1196, hxc_l_tmp_load_result_n1197, hxc_l_tmp_load_result_n1198, hxc_l_descendHeld);
        }
        else
        {
          struct hxc_caxecraft_app_FlightControl *hxc_l_tmp_load_result_n1200 = hxc_l_flightControl;
          if (hxc_l_tmp_load_result_n1200 == NULL)
          {
            abort();
          }
          hxc_caxecraft_app_FlightControl_forgetInput(hxc_l_tmp_load_result_n1200);
        }
        int32_t hxc_l_tmp_load_result_n1201 = hxc_l_selectedMode;
        enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n1202 = hxc_l_screen;
        int32_t hxc_l_tmp_call_result_n1205 = hxc_caxecraft_app_FlightControl_playerMovementPolicy(hxc_l_tmp_load_result_n1201, hxc_l_tmp_load_result_n1202 == hxc_caxecraft_app_AppScreen_EditorTestPlay, hxc_l_inputAllowsFlight);
        int32_t hxc_l_movementPolicy = hxc_l_tmp_call_result_n1205;
        bool hxc_l_tmp_load_result_n1206 = hxc_l_captured;
        bool hxc_l_tmp_short_circuit_result_n415 = hxc_l_tmp_load_result_n1206;
        if (hxc_l_tmp_load_result_n1206)
        {
          hxc_l_tmp_short_circuit_result_n415 = !hxc_l_conversationOwnedInput;
        }
        bool hxc_l_tmp_short_circuit_load_result_n1208 = hxc_l_tmp_short_circuit_result_n415;
        bool hxc_l_tmp_short_circuit_result_n416 = hxc_l_tmp_short_circuit_load_result_n1208;
        if (hxc_l_tmp_short_circuit_load_result_n1208)
        {
          hxc_l_tmp_short_circuit_result_n416 = !hxc_l_recapturedThisFrame;
        }
        bool hxc_l_tmp_short_circuit_load_result_n1210 = hxc_l_tmp_short_circuit_result_n416;
        bool hxc_l_tmp_short_circuit_result_n417 = hxc_l_tmp_short_circuit_load_result_n1210;
        if (hxc_l_tmp_short_circuit_load_result_n1210)
        {
          hxc_l_tmp_short_circuit_result_n417 = hxc_l_primaryPressed;
        }
        bool hxc_l_tmp_short_circuit_load_result_n1212 = hxc_l_tmp_short_circuit_result_n417;
        bool hxc_l_tmp_short_circuit_result_n418 = hxc_l_tmp_short_circuit_load_result_n1212;
        if (hxc_l_tmp_short_circuit_load_result_n1212)
        {
          hxc_l_tmp_short_circuit_result_n418 = hxc_l_selectedMode == 1;
        }
        bool hxc_l_tmp_short_circuit_load_result_n1214 = hxc_l_tmp_short_circuit_result_n418;
        bool hxc_l_tmp_short_circuit_result_n419 = hxc_l_tmp_short_circuit_load_result_n1214;
        if (hxc_l_tmp_short_circuit_load_result_n1214)
        {
          enum hxc_caxecraft_gameplay_ItemUse hxc_l_tmp_call_result_n1216 = hxc_caxecraft_gameplay_Inventory_selectedUse(hxc_l_inventory);
          hxc_l_tmp_short_circuit_result_n419 = hxc_l_tmp_call_result_n1216 == hxc_caxecraft_gameplay_ItemUse_MeleeSword;
        }
        if (hxc_l_tmp_short_circuit_result_n419)
        {
          hxc_l_swordQueued = true;
        }
        bool hxc_l_tmp_load_result_n1219 = hxc_l_captured;
        bool hxc_l_tmp_short_circuit_result_n420 = hxc_l_tmp_load_result_n1219;
        if (hxc_l_tmp_load_result_n1219)
        {
          hxc_l_tmp_short_circuit_result_n420 = !hxc_l_conversationOwnedInput;
        }
        bool hxc_l_tmp_short_circuit_load_result_n1221 = hxc_l_tmp_short_circuit_result_n420;
        bool hxc_l_tmp_short_circuit_result_n421 = hxc_l_tmp_short_circuit_load_result_n1221;
        if (hxc_l_tmp_short_circuit_load_result_n1221)
        {
          hxc_l_tmp_short_circuit_result_n421 = !hxc_l_recapturedThisFrame;
        }
        bool hxc_l_tmp_short_circuit_load_result_n1223 = hxc_l_tmp_short_circuit_result_n421;
        bool hxc_l_tmp_short_circuit_result_n422 = hxc_l_tmp_short_circuit_load_result_n1223;
        if (hxc_l_tmp_short_circuit_load_result_n1223)
        {
          bool hxc_l_tmp_load_result_n1224 = hxc_l_primaryPressed;
          bool hxc_l_tmp_short_circuit_result_n423 = hxc_l_tmp_load_result_n1224;
          if (!hxc_l_tmp_load_result_n1224)
          {
            hxc_l_tmp_short_circuit_result_n423 = hxc_l_secondaryPressed;
          }
          hxc_l_tmp_short_circuit_result_n422 = hxc_l_tmp_short_circuit_result_n423;
        }
        if (hxc_l_tmp_short_circuit_result_n422)
        {
          hxc_l_workQueued = true;
        }
        bool hxc_l_tmp_load_result_n1228 = hxc_l_paused;
        bool hxc_l_tmp_short_circuit_result_n424 = !hxc_l_tmp_load_result_n1228;
        if (!hxc_l_tmp_load_result_n1228)
        {
          hxc_l_tmp_short_circuit_result_n424 = !hxc_l_conversationOwnedInput;
        }
        if (hxc_l_tmp_short_circuit_result_n424)
        {
          double hxc_l_tmp_compound_load_result_n1231 = hxc_l_accumulator;
          hxc_l_accumulator = hxc_l_tmp_compound_load_result_n1231 + hxc_l_frameSeconds;
        }
        bool hxc_l_tmp_call_result_n1234 = hxc_caxecraft_app_AppScreen_pausesSimulation(hxc_l_screen);
        bool hxc_l_tmp_short_circuit_result_n425 = hxc_l_tmp_call_result_n1234;
        if (!hxc_l_tmp_call_result_n1234)
        {
          hxc_l_tmp_short_circuit_result_n425 = hxc_l_conversation.hxc_has_value;
        }
        if (hxc_l_tmp_short_circuit_result_n425)
        {
          hxc_l_running = false;
        }
        while (1)
        {
          bool hxc_l_tmp_load_result_n1237 = hxc_l_levelFault;
          bool hxc_l_tmp_short_circuit_result_n426 = !hxc_l_tmp_load_result_n1237;
          if (!hxc_l_tmp_load_result_n1237)
          {
            bool hxc_l_tmp_call_result_n1239 = hxc_caxecraft_app_AppScreen_pausesSimulation(hxc_l_screen);
            hxc_l_tmp_short_circuit_result_n426 = !hxc_l_tmp_call_result_n1239;
          }
          bool hxc_l_tmp_short_circuit_load_result_n1240 = hxc_l_tmp_short_circuit_result_n426;
          bool hxc_l_tmp_short_circuit_result_n427 = hxc_l_tmp_short_circuit_load_result_n1240;
          if (hxc_l_tmp_short_circuit_load_result_n1240)
          {
            hxc_l_tmp_short_circuit_result_n427 = !hxc_l_conversation.hxc_has_value;
          }
          bool hxc_l_tmp_short_circuit_load_result_n1242 = hxc_l_tmp_short_circuit_result_n427;
          bool hxc_l_tmp_short_circuit_result_n428 = hxc_l_tmp_short_circuit_load_result_n1242;
          if (hxc_l_tmp_short_circuit_load_result_n1242)
          {
            hxc_l_tmp_short_circuit_result_n428 = hxc_l_accumulator >= 0.05;
          }
          if (!hxc_l_tmp_short_circuit_result_n428)
          {
            break;
          }
          double hxc_l_tmp_load_result_n1245 = hxc_l_moveForward;
          double hxc_l_tmp_load_result_n1246 = hxc_l_moveRight;
          double hxc_l_tmp_load_result_n1247 = hxc_l_lookX;
          struct hxc_caxecraft_input_WorldDirection hxc_l_tmp_call_result_n1249 = hxc_caxecraft_input_MoveDirection_worldDirection(hxc_l_tmp_load_result_n1245, hxc_l_tmp_load_result_n1246, hxc_l_tmp_load_result_n1247, hxc_l_lookZ);
          struct hxc_caxecraft_input_WorldDirection hxc_l_direction = hxc_l_tmp_call_result_n1249;
          int32_t hxc_l_tmp_load_result_n1250 = hxc_l_selectedMode;
          int32_t hxc_l_tmp_conditional_result_n431 = 0;
          if (hxc_l_tmp_load_result_n1250 == 1)
          {
            hxc_l_tmp_conditional_result_n431 = 1;
          }
          else
          {
            hxc_l_tmp_conditional_result_n431 = 0;
          }
          int32_t hxc_l_damagePolicy = hxc_l_tmp_conditional_result_n431;
          struct hxc_caxecraft_app_FlightControl *hxc_l_tmp_load_result_n1252 = hxc_l_flightControl;
          if (hxc_l_tmp_load_result_n1252 == NULL)
          {
            abort();
          }
          struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1253 = hxc_l_session;
          hxc_l_gc_roots[472] = (const void *)hxc_l_tmp_load_result_n1253;
          hxc_caxecraft_app_FlightControl_prepareTick(hxc_l_tmp_load_result_n1252, hxc_l_tmp_load_result_n1253, hxc_l_movementPolicy);
          bool hxc_l_inWater = hxc_l_character.hxc_aquatic.hxc_medium != 0;
          struct hxc_caxecraft_app_FlightControl *hxc_l_tmp_load_result_n1256 = hxc_l_flightControl;
          struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1257 = hxc_l_session;
          hxc_l_gc_roots[473] = (const void *)hxc_l_tmp_load_result_n1257;
          if (hxc_l_tmp_load_result_n1257 == NULL)
          {
            abort();
          }
          bool hxc_l_tmp_class_field_load_result_n1258 = (*hxc_l_tmp_load_result_n1257).hxc_playerFlies;
          double hxc_l_tmp_record_field_load_result_n1259 = hxc_l_direction.hxc_x;
          double hxc_l_tmp_record_field_load_result_n1260 = hxc_l_direction.hxc_z;
          bool hxc_l_tmp_load_result_n1261 = hxc_l_jumpQueued;
          bool hxc_l_tmp_load_result_n1262 = hxc_l_inWater;
          bool hxc_l_tmp_load_result_n1263 = hxc_l_riseHeld;
          bool hxc_l_tmp_load_result_n1264 = hxc_l_descendHeld;
          struct hxc_caxecraft_domain_CharacterIntent hxc_l_tmp_instance_call_result_n1266 = hxc_caxecraft_app_FlightControl_tickIntent(hxc_l_tmp_load_result_n1256, hxc_l_tmp_class_field_load_result_n1258, hxc_l_tmp_record_field_load_result_n1259, hxc_l_tmp_record_field_load_result_n1260, hxc_l_tmp_load_result_n1261, hxc_l_tmp_load_result_n1262, hxc_l_tmp_load_result_n1263, hxc_l_tmp_load_result_n1264, hxc_l_runHeld);
          struct hxc_caxecraft_domain_CharacterIntent hxc_l_intent = hxc_l_tmp_instance_call_result_n1266;
          struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1267 = hxc_l_session;
          hxc_l_gc_roots[474] = (const void *)hxc_l_tmp_load_result_n1267;
          struct hxc_caxecraft_domain_CharacterIntent hxc_l_tmp_load_result_n1268 = hxc_l_intent;
          int32_t hxc_l_tmp_load_result_n1269 = hxc_l_damagePolicy;
          struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_field_inventory_owner_n435 = hxc_l_inventory;
          if (hxc_record_87f21908_retain(&hxc_l_tmp_record_field_inventory_owner_n435) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_l_tmp_instance_call_argument_0_owner_n436 = (struct hxc_caxecraft_domain_GameTickInput){ .hxc_damagePolicy = hxc_l_tmp_load_result_n1269, .hxc_intent = hxc_l_tmp_load_result_n1268, .hxc_inventory = hxc_l_tmp_record_field_inventory_owner_n435, .hxc_waterUpdateBudget = 64 };
          struct hxc_caxecraft_domain_GameTickResult hxc_l_tmp_instance_call_result_n1274 = hxc_caxecraft_domain_GameSession_tick(hxc_l_tmp_load_result_n1267, hxc_l_tmp_instance_call_argument_0_owner_n436);
          hxc_l_gameTick = hxc_l_tmp_instance_call_result_n1274;
          struct hxc_caxecraft_domain_Character hxc_l_tmp_load_result_n1275 = hxc_l_character;
          struct hxc_caxecraft_domain_CharacterIntent hxc_l_tmp_load_result_n1276 = hxc_l_intent;
          bool hxc_l_tmp_call_result_n1278 = hxc_caxecraft_domain_Character_ranOnDryGround(hxc_l_tmp_load_result_n1275, hxc_l_tmp_load_result_n1276, hxc_l_gameTick.hxc_character);
          hxc_l_running = hxc_l_tmp_call_result_n1278;
          hxc_l_character = hxc_l_gameTick.hxc_character;
          struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owner_n437 = hxc_l_gameTick.hxc_inventory;
          if (hxc_record_87f21908_retain(&hxc_l_tmp_record_assignment_replacement_owner_n437) != HXC_STATUS_OK)
          {
            abort();
          }
          struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owned_load_result_n1281 = hxc_l_tmp_record_assignment_replacement_owner_n437;
          hxc_record_87f21908_destroy(&hxc_l_inventory);
          hxc_l_inventory = hxc_l_tmp_record_assignment_replacement_owned_load_result_n1281;
          int32_t hxc_l_g_h113ef1e1d099 = 0;
          hxc_l_g1_hdf0896097797 = hxc_l_gameTick.hxc_itemDrops;
          if (hxc_array_ref_retain(hxc_l_g1_hdf0896097797) != HXC_STATUS_OK)
          {
            abort();
          }
          while (1)
          {
            int32_t hxc_l_tmp_load_result_n1283 = hxc_l_g_h113ef1e1d099;
            int32_t hxc_l_tmp_array_length_result_n1285;
            if (hxc_array_ref_length(hxc_l_g1_hdf0896097797, &hxc_l_tmp_array_length_result_n1285) != HXC_STATUS_OK)
            {
              abort();
            }
            if (!(hxc_l_tmp_load_result_n1283 < hxc_l_tmp_array_length_result_n1285))
            {
              break;
            }
            struct hxc_array_ref *hxc_l_tmp_load_result_n1286 = hxc_l_g1_hdf0896097797;
            struct hxc_caxecraft_gameplay_ItemDropState hxc_l_tmp_array_get_result_n1288;
            if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n1286, (size_t)hxc_l_g_h113ef1e1d099, &hxc_l_tmp_array_get_result_n1288) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_tmp_array_element_owner_n441 = hxc_l_tmp_array_get_result_n1288;
            hxc_l_drop_h34abbaa70470 = hxc_l_tmp_array_element_owner_n441;
            if (hxc_record_aadcc2cb_retain(&hxc_l_drop_h34abbaa70470) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_g_h113ef1e1d099 = hxc_i32_add_wrapping(hxc_l_g_h113ef1e1d099, 1);
            struct hxc_array_ref *hxc_l_tmp_load_result_n1291 = hxc_l_itemDrops;
            struct hxc_array_ref *hxc_l_tmp_call_result_n1293 = hxc_caxecraft_gameplay_ItemDrop_withDrop(hxc_l_tmp_load_result_n1291, hxc_l_drop_h34abbaa70470);
            if (hxc_array_ref_release(hxc_l_itemDrops) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_itemDrops = hxc_l_tmp_call_result_n1293;
            hxc_record_aadcc2cb_destroy(&hxc_l_drop_h34abbaa70470);
            hxc_array_7ef113d8_element_destroy(NULL, &hxc_l_tmp_array_element_owner_n441);
          }
          struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1294 = hxc_l_session;
          hxc_l_gc_roots[475] = (const void *)hxc_l_tmp_load_result_n1294;
          if (hxc_l_tmp_load_result_n1294 == NULL)
          {
            abort();
          }
          struct hxc_array_ref *hxc_l_tmp_instance_call_result_n1296 = hxc_caxecraft_domain_GameSession_settleGifts(hxc_l_tmp_load_result_n1294, hxc_l_itemDrops);
          if (hxc_array_ref_release(hxc_l_itemDrops) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_l_itemDrops = hxc_l_tmp_instance_call_result_n1296;
          struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1297 = hxc_l_session;
          hxc_l_gc_roots[476] = (const void *)hxc_l_tmp_load_result_n1297;
          double hxc_l_tmp_load_result_n1298 = hxc_l_lookX;
          double hxc_l_tmp_load_result_n1299 = hxc_l_lookZ;
          hxc_caxecraft_domain_GameSession_stepCompanion(hxc_l_tmp_load_result_n1297, hxc_l_tmp_load_result_n1298, hxc_l_tmp_load_result_n1299, hxc_l_workQueued);
          hxc_l_workQueued = false;
          hxc_l_flow = hxc_l_gameTick.hxc_flow;
          if (hxc_optional_34701df8_retain(&hxc_l_flow) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_l_flow.hxc_has_value)
          {
            enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n1303 = hxc_l_screen;
            bool hxc_l_tmp_short_circuit_result_n443 = hxc_l_tmp_load_result_n1303 == hxc_caxecraft_app_AppScreen_EditorTestPlay;
            if (hxc_l_tmp_load_result_n1303 == hxc_caxecraft_app_AppScreen_EditorTestPlay)
            {
              hxc_l_gc_roots[477] = (const void *)hxc_l_editorScreen;
              hxc_l_gc_roots[478] = (const void *)NULL;
              hxc_l_tmp_short_circuit_result_n443 = hxc_l_editorScreen != NULL;
            }
            if (hxc_l_tmp_short_circuit_result_n443)
            {
              struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n1307 = hxc_l_editorScreen;
              hxc_l_gc_roots[479] = (const void *)hxc_l_tmp_load_result_n1307;
              if (hxc_l_tmp_load_result_n1307 == NULL)
              {
                abort();
              }
              struct hxc_optional_caxecraft_scenario_FlowTickResult hxc_l_tmp_load_result_n1308 = hxc_l_flow;
              if (!hxc_l_tmp_load_result_n1308.hxc_has_value)
              {
                abort();
              }
              hxc_caxecraft_app_CaxecraftEditorScreen_observeFlowTrace(hxc_l_tmp_load_result_n1307, hxc_l_tmp_load_result_n1308.hxc_value.hxc_trace);
            }
            struct hxc_optional_caxecraft_scenario_FlowTickResult hxc_l_tmp_load_result_n1311 = hxc_l_flow;
            if (!hxc_l_tmp_load_result_n1311.hxc_has_value)
            {
              abort();
            }
            hxc_l_failure = hxc_l_tmp_load_result_n1311.hxc_value.hxc_failure;
            if (hxc_optional_6514a383_retain(&hxc_l_failure) != HXC_STATUS_OK)
            {
              abort();
            }
            if (hxc_l_failure.hxc_has_value)
            {
              struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_static_call_argument_0_n445 = hxc_l_levelProblems;
              struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_tmp_load_result_n1316 = hxc_l_failure;
              if (!hxc_l_tmp_load_result_n1316.hxc_has_value)
              {
                abort();
              }
              struct hxc_caxecraft_scenario_FlowFailure hxc_l_tmp_enum_payload_0_owner_n446 = hxc_l_tmp_load_result_n1316.hxc_value;
              if (hxc_record_74cb1b98_retain(&hxc_l_tmp_enum_payload_0_owner_n446) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_l_tmp_static_call_argument_1_owner_n447 = (struct hxc_caxecraft_app_LevelProblem){ .hxc_tag = hxc_caxecraft_app_LevelProblem_RulesStopped, .hxc_payload.hxc_RulesStopped.hxc_failure = hxc_l_tmp_enum_payload_0_owner_n446 };
              struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_n448 = hxc_l_tmp_static_call_argument_1_owner_n447;
              enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n1321 = hxc_l_screen;
              hxc_string hxc_l_tmp_conditional_managed_result_n449 = { 0 };
              if (hxc_l_tmp_load_result_n1321 == hxc_caxecraft_app_AppScreen_EditorTestPlay)
              {
                hxc_l_tmp_conditional_managed_result_n449 = (hxc_string){ (const uint8_t *)"editor Test Play", 16, true, NULL };
                if (hxc_string_retain(hxc_l_tmp_conditional_managed_result_n449) != HXC_STATUS_OK)
                {
                  abort();
                }
              }
              else
              {
                hxc_l_tmp_conditional_managed_result_n449 = hxc_l_levelLabel;
                if (hxc_string_retain(hxc_l_tmp_conditional_managed_result_n449) != HXC_STATUS_OK)
                {
                  abort();
                }
              }
              hxc_string hxc_l_tmp_conditional_managed_move_result_n1324 = hxc_l_tmp_conditional_managed_result_n449;
              hxc_l_tmp_static_call_argument_2_owner_n450 = hxc_l_tmp_conditional_managed_move_result_n1324;
              hxc_string hxc_l_tmp_static_call_argument_2_borrow_result_n1325 = hxc_l_tmp_static_call_argument_2_owner_n450;
              struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n1326 = hxc_l_uiCatalog;
              hxc_l_gc_roots[480] = (const void *)hxc_l_tmp_load_result_n1326;
              struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_static_call_argument_0_load_result_n1327 = hxc_l_tmp_static_call_argument_0_n445;
              hxc_caxecraft_app_CaxecraftApp_showLevelProblem(hxc_l_tmp_static_call_argument_0_load_result_n1327, hxc_l_tmp_static_call_argument_1_n448, hxc_l_tmp_static_call_argument_2_borrow_result_n1325, hxc_l_tmp_load_result_n1326);
              if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n450) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_enum_d1b7194a_destroy(&hxc_l_tmp_static_call_argument_1_owner_n447);
            }
            struct hxc_optional_caxecraft_scenario_FlowTickResult hxc_l_tmp_load_result_n1329 = hxc_l_flow;
            if (!hxc_l_tmp_load_result_n1329.hxc_has_value)
            {
              abort();
            }
            int32_t hxc_l_tmp_array_length_result_n1332;
            if (hxc_array_ref_length(hxc_l_tmp_load_result_n1329.hxc_value.hxc_diagnostics, &hxc_l_tmp_array_length_result_n1332) != HXC_STATUS_OK)
            {
              abort();
            }
            if (hxc_l_tmp_array_length_result_n1332 == 0)
            {
              int32_t hxc_l_g_hc5baf3c44226 = 0;
              struct hxc_optional_caxecraft_scenario_FlowTickResult hxc_l_tmp_load_result_n1333 = hxc_l_flow;
              if (!hxc_l_tmp_load_result_n1333.hxc_has_value)
              {
                abort();
              }
              hxc_l_g1_h110533a818ab = hxc_l_tmp_load_result_n1333.hxc_value.hxc_presentation;
              if (hxc_array_ref_retain(hxc_l_g1_h110533a818ab) != HXC_STATUS_OK)
              {
                abort();
              }
              while (1)
              {
                int32_t hxc_l_tmp_load_result_n1336 = hxc_l_g_hc5baf3c44226;
                int32_t hxc_l_tmp_array_length_result_n1338;
                if (hxc_array_ref_length(hxc_l_g1_h110533a818ab, &hxc_l_tmp_array_length_result_n1338) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (!(hxc_l_tmp_load_result_n1336 < hxc_l_tmp_array_length_result_n1338))
                {
                  break;
                }
                struct hxc_array_ref *hxc_l_tmp_load_result_n1339 = hxc_l_g1_h110533a818ab;
                struct hxc_caxecraft_scenario_FlowPresentationEvent hxc_l_tmp_array_get_result_n1341;
                if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n1339, (size_t)hxc_l_g_hc5baf3c44226, &hxc_l_tmp_array_get_result_n1341) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_l_tmp_array_element_owner_n454 = hxc_l_tmp_array_get_result_n1341;
                hxc_l_event_h681a401b95c1 = hxc_l_tmp_array_element_owner_n454;
                if (hxc_enum_147eda7c_retain(&hxc_l_event_h681a401b95c1) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_l_g_hc5baf3c44226 = hxc_i32_add_wrapping(hxc_l_g_hc5baf3c44226, 1);
                switch (hxc_l_event_h681a401b95c1.hxc_tag) {
                  case hxc_caxecraft_scenario_FlowPresentationEvent_DialogueRequested:
                    {
                      if (hxc_l_event_h681a401b95c1.hxc_tag != hxc_caxecraft_scenario_FlowPresentationEvent_DialogueRequested)
                      {
                        abort();
                      }
                      hxc_string hxc_l_tmp_enum_payload_project_n1346 = hxc_l_event_h681a401b95c1.hxc_payload.hxc_DialogueRequested.hxc_id;
                      hxc_l_id_ha61682dcd4f2 = hxc_l_tmp_enum_payload_project_n1346;
                      if (hxc_string_retain(hxc_l_id_ha61682dcd4f2) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      if (!hxc_l_conversation.hxc_has_value)
                      {
                        hxc_string hxc_l_tmp_string_assignment_replacement_owner_n456 = hxc_l_id_ha61682dcd4f2;
                        if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n456) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n1349 = hxc_l_tmp_string_assignment_replacement_owner_n456;
                        if (hxc_string_release(&hxc_l_activeDialogue) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        hxc_l_activeDialogue = hxc_l_tmp_string_assignment_replacement_owned_load_result_n1349;
                        struct hxc_caxecraft_app_ConversationState hxc_l_tmp_call_result_n1350 = hxc_caxecraft_app_ConversationFlow_beginConversation();
                        hxc_l_conversation = (struct hxc_optional_caxecraft_app_ConversationState){ .hxc_has_value = true, .hxc_value = hxc_l_tmp_call_result_n1350 };
                      }
                      else
                      {
                        struct hxc_array_ref *hxc_l_tmp_load_result_n1352 = hxc_l_waitingTalks;
                        bool hxc_l_tmp_call_result_n1354 = hxc_caxecraft_app_ConversationFlow_queueTalk(hxc_l_tmp_load_result_n1352, hxc_l_id_ha61682dcd4f2);
                        if (!hxc_l_tmp_call_result_n1354)
                        {
                          hxc_string hxc_l_tmp_string_concat_result_n1356 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                          if (hxc_string_concat_ref((hxc_string){ (const uint8_t *)"caxecraft: too many talks at once; ", 35, true, NULL }, hxc_l_id_ha61682dcd4f2, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n1356) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_l_tmp_string_concat_left_owner_n457 = hxc_l_tmp_string_concat_result_n1356;
                          hxc_string hxc_l_tmp_string_concat_result_n1358 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                          if (hxc_string_concat_ref(hxc_l_tmp_string_concat_left_owner_n457, (hxc_string){ (const uint8_t *)" is not shown", 13, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n1358) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_l_tmp_sys_println_string_argument_owner_n458 = hxc_l_tmp_string_concat_result_n1358;
                          if (hxc_io_println(hxc_l_tmp_sys_println_string_argument_owner_n458) != HXC_STATUS_OK)
                          {
                            if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n458) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n457) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            if (hxc_string_release(&hxc_l_id_ha61682dcd4f2) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            hxc_enum_147eda7c_destroy(&hxc_l_event_h681a401b95c1);
                            hxc_array_ce94fc36_element_destroy(NULL, &hxc_l_tmp_array_element_owner_n454);
                            if (hxc_array_ref_release(hxc_l_g1_h110533a818ab) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            hxc_optional_6514a383_destroy(&hxc_l_failure);
                            hxc_optional_34701df8_destroy(&hxc_l_flow);
                            if (hxc_array_ref_release(hxc_l_g1_hdf0896097797) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            hxc_record_e2727b0d_destroy(&hxc_l_gameTick);
                            hxc_record_db16878f_destroy(&hxc_l_tmp_instance_call_argument_0_owner_n436);
                            hxc_enum_59188943_destroy(&hxc_l_editorActionForFrame);
                            hxc_record_afcab840_destroy(&hxc_l_initialView);
                            if (hxc_string_release(&hxc_l_tmp_object_storage_n150.hxc_answer) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            hxc_optional_ec65b701_destroy(&hxc_l_tmp_object_storage_n148.hxc_shown);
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
                            hxc_optional_d8c3ad0a_destroy(&hxc_l_activeEditorTestPlay);
                            hxc_record_f6127605_destroy(&hxc_l_tmp_record_field_logicalPath_receiver_owner_n16);
                            hxc_enum_fcb4401b_destroy(&hxc_l_g_h14daa0fd57c5);
                            if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            abort();
                          }
                          if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n458) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n457) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                        }
                      }
                      if (hxc_string_release(&hxc_l_id_ha61682dcd4f2) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      break;
                    }
                  case hxc_caxecraft_scenario_FlowPresentationEvent_JournalAdded:
                    {
                      if (hxc_l_event_h681a401b95c1.hxc_tag != hxc_caxecraft_scenario_FlowPresentationEvent_JournalAdded)
                      {
                        abort();
                      }
                      hxc_string hxc_l_tmp_enum_payload_project_n1361 = hxc_l_event_h681a401b95c1.hxc_payload.hxc_JournalAdded.hxc_id;
                      hxc_l_id_h064a268173ed = hxc_l_tmp_enum_payload_project_n1361;
                      if (hxc_string_retain(hxc_l_id_h064a268173ed) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_string hxc_l_tmp_string_assignment_replacement_owner_n460 = hxc_l_id_h064a268173ed;
                      if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n460) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n1363 = hxc_l_tmp_string_assignment_replacement_owner_n460;
                      if (hxc_string_release(&hxc_l_latestJournalId) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_l_latestJournalId = hxc_l_tmp_string_assignment_replacement_owned_load_result_n1363;
                      if (hxc_string_release(&hxc_l_id_h064a268173ed) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      break;
                    }
                  case hxc_caxecraft_scenario_FlowPresentationEvent_ObjectiveChanged:
                    {
                      if (hxc_l_event_h681a401b95c1.hxc_tag != hxc_caxecraft_scenario_FlowPresentationEvent_ObjectiveChanged)
                      {
                        abort();
                      }
                      enum hxc_caxecraft_scenario_ObjectiveState hxc_l_tmp_enum_payload_project_n1365 = hxc_l_event_h681a401b95c1.hxc_payload.hxc_ObjectiveChanged.hxc_value;
                      if (hxc_l_tmp_enum_payload_project_n1365 == hxc_caxecraft_scenario_ObjectiveState_Complete)
                      {
                        struct hxc_caxecraft_audio_GameAudio *hxc_l_tmp_load_result_n1366 = hxc_l_audio;
                        hxc_l_gc_roots[482] = (const void *)hxc_l_tmp_load_result_n1366;
                        if (hxc_l_tmp_load_result_n1366 == NULL)
                        {
                          abort();
                        }
                        hxc_caxecraft_audio_GameAudio_play(hxc_l_tmp_load_result_n1366, (hxc_string){ (const uint8_t *)"goal", 4, true, NULL });
                        struct hxc_caxecraft_app_ShortSigns *hxc_l_tmp_load_result_n1367 = hxc_l_shortSigns;
                        if (hxc_l_tmp_load_result_n1367 == NULL)
                        {
                          abort();
                        }
                        hxc_caxecraft_app_ShortSigns_goalReached(hxc_l_tmp_load_result_n1367);
                      }
                      break;
                    }
                  case hxc_caxecraft_scenario_FlowPresentationEvent_EffectRequested:
                    {
                      if (hxc_l_event_h681a401b95c1.hxc_tag != hxc_caxecraft_scenario_FlowPresentationEvent_EffectRequested)
                      {
                        abort();
                      }
                      hxc_string hxc_l_tmp_enum_payload_project_n1369 = hxc_l_event_h681a401b95c1.hxc_payload.hxc_EffectRequested.hxc_effect;
                      hxc_l_effect = hxc_l_tmp_enum_payload_project_n1369;
                      if (hxc_string_retain(hxc_l_effect) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      struct hxc_caxecraft_audio_GameAudio *hxc_l_tmp_load_result_n1370 = hxc_l_audio;
                      hxc_l_gc_roots[481] = (const void *)hxc_l_tmp_load_result_n1370;
                      if (hxc_l_tmp_load_result_n1370 == NULL)
                      {
                        abort();
                      }
                      hxc_caxecraft_audio_GameAudio_playEffect(hxc_l_tmp_load_result_n1370, hxc_l_effect);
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
                hxc_enum_147eda7c_destroy(&hxc_l_event_h681a401b95c1);
                hxc_array_ce94fc36_element_destroy(NULL, &hxc_l_tmp_array_element_owner_n454);
              }
              bool hxc_l_tmp_string_null_equality_result_n462 = hxc_l_gameTick.hxc_exitRequest.data == NULL;
              bool hxc_l_tmp_string_null_equality_result_result_n1373 = hxc_l_tmp_string_null_equality_result_n462;
              bool hxc_l_tmp_short_circuit_result_n463 = hxc_l_tmp_string_null_equality_result_result_n1373;
              if (hxc_l_tmp_string_null_equality_result_result_n1373)
              {
                struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1374 = hxc_l_session;
                hxc_l_gc_roots[483] = (const void *)hxc_l_tmp_load_result_n1374;
                if (hxc_l_tmp_load_result_n1374 == NULL)
                {
                  abort();
                }
                bool hxc_l_tmp_instance_call_result_n1375 = hxc_caxecraft_domain_GameSession_exitWaitsForTalk(hxc_l_tmp_load_result_n1374);
                hxc_l_tmp_short_circuit_result_n463 = !hxc_l_tmp_instance_call_result_n1375;
              }
              if (hxc_l_tmp_short_circuit_result_n463)
              {
                struct hxc_optional_caxecraft_scenario_FlowTickResult hxc_l_tmp_load_result_n1377 = hxc_l_flow;
                if (!hxc_l_tmp_load_result_n1377.hxc_has_value)
                {
                  abort();
                }
                hxc_string hxc_l_tmp_string_assignment_replacement_owner_n464 = hxc_l_tmp_load_result_n1377.hxc_value.hxc_activeObjective;
                if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n464) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n1380 = hxc_l_tmp_string_assignment_replacement_owner_n464;
                if (hxc_string_release(&hxc_l_currentObjectiveId) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_l_currentObjectiveId = hxc_l_tmp_string_assignment_replacement_owned_load_result_n1380;
              }
              if (hxc_array_ref_release(hxc_l_g1_h110533a818ab) != HXC_STATUS_OK)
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
          bool hxc_l_tmp_string_null_equality_result_n466 = hxc_l_exit.data != NULL;
          if (hxc_l_tmp_string_null_equality_result_n466)
          {
            if (hxc_l_screen == hxc_caxecraft_app_AppScreen_EditorTestPlay)
            {
              struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n1386 = hxc_l_levelProblems;
              hxc_string hxc_l_tmp_enum_payload_0_owner_n467 = hxc_l_exit;
              if (hxc_string_retain(hxc_l_tmp_enum_payload_0_owner_n467) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_l_tmp_static_call_argument_1_owner_n468 = (struct hxc_caxecraft_app_LevelProblem){ .hxc_tag = hxc_caxecraft_app_LevelProblem_ExitInTestPlay, .hxc_payload.hxc_ExitInTestPlay.hxc_exit = hxc_l_tmp_enum_payload_0_owner_n467 };
              struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_borrow_result_n1390 = hxc_l_tmp_static_call_argument_1_owner_n468;
              hxc_l_gc_roots[484] = (const void *)hxc_l_uiCatalog;
              hxc_caxecraft_app_CaxecraftApp_showLevelProblem(hxc_l_tmp_load_result_n1386, hxc_l_tmp_static_call_argument_1_borrow_result_n1390, (hxc_string){ (const uint8_t *)"editor Test Play", 16, true, NULL }, hxc_l_uiCatalog);
              hxc_enum_d1b7194a_destroy(&hxc_l_tmp_static_call_argument_1_owner_n468);
            }
            else
            {
              if (hxc_l_selectedMode != 1)
              {
                struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1393 = hxc_l_session;
                hxc_l_gc_roots[485] = (const void *)hxc_l_tmp_load_result_n1393;
                if (hxc_l_tmp_load_result_n1393 == NULL)
                {
                  abort();
                }
                hxc_caxecraft_domain_GameSession_keepExitOpen(hxc_l_tmp_load_result_n1393);
                struct hxc_caxecraft_app_ShortSigns *hxc_l_tmp_load_result_n1394 = hxc_l_shortSigns;
                if (hxc_l_tmp_load_result_n1394 == NULL)
                {
                  abort();
                }
                hxc_caxecraft_app_ShortSigns_exitStaysClosed(hxc_l_tmp_load_result_n1394);
              }
              else
              {
                bool hxc_l_tmp_call_result_n1396 = hxc_caxecraft_app_AppScreen_acceptsCampaignExit(hxc_l_screen);
                if (!hxc_l_tmp_call_result_n1396)
                {
                  hxc_string hxc_l_tmp_string_concat_result_n1398 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                  if (hxc_string_concat_ref((hxc_string){ (const uint8_t *)"caxecraft: ignored campaign exit outside active Adventure play: ", 64, true, NULL }, hxc_l_exit, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n1398) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_l_tmp_sys_println_string_argument_owner_n469 = hxc_l_tmp_string_concat_result_n1398;
                  if (hxc_io_println(hxc_l_tmp_sys_println_string_argument_owner_n469) != HXC_STATUS_OK)
                  {
                    if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n469) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    if (hxc_string_release(&hxc_l_exit) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_optional_34701df8_destroy(&hxc_l_flow);
                    if (hxc_array_ref_release(hxc_l_g1_hdf0896097797) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_record_e2727b0d_destroy(&hxc_l_gameTick);
                    hxc_record_db16878f_destroy(&hxc_l_tmp_instance_call_argument_0_owner_n436);
                    hxc_enum_59188943_destroy(&hxc_l_editorActionForFrame);
                    hxc_record_afcab840_destroy(&hxc_l_initialView);
                    if (hxc_string_release(&hxc_l_tmp_object_storage_n150.hxc_answer) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_optional_ec65b701_destroy(&hxc_l_tmp_object_storage_n148.hxc_shown);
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
                    hxc_optional_d8c3ad0a_destroy(&hxc_l_activeEditorTestPlay);
                    hxc_record_f6127605_destroy(&hxc_l_tmp_record_field_logicalPath_receiver_owner_n16);
                    hxc_enum_fcb4401b_destroy(&hxc_l_g_h14daa0fd57c5);
                    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    abort();
                  }
                  if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n469) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                }
                else
                {
                  struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n1400 = hxc_l_campaign;
                  hxc_l_gc_roots[486] = (const void *)hxc_l_tmp_load_result_n1400;
                  struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n1401 = hxc_l_campaignLevel;
                  hxc_l_gc_roots[487] = (const void *)hxc_l_tmp_load_result_n1401;
                  struct hxc_caxecraft_app_CampaignExitResolution hxc_l_tmp_call_result_n1403 = hxc_caxecraft_app_LevelProblem_resolveCampaignExit(hxc_l_tmp_load_result_n1400, hxc_l_tmp_load_result_n1401, hxc_l_exit);
                  hxc_l_gc_roots[488] = hxc_l_tmp_call_result_n1403.hxc_tag == hxc_caxecraft_app_CampaignExitResolution_ExitLeadsTo ? (const void *)hxc_l_tmp_call_result_n1403.hxc_payload.hxc_ExitLeadsTo.hxc_transition : NULL;
                  hxc_l_gc_roots[489] = hxc_l_tmp_call_result_n1403.hxc_tag == hxc_caxecraft_app_CampaignExitResolution_ExitLeadsTo ? (const void *)hxc_l_tmp_call_result_n1403.hxc_payload.hxc_ExitLeadsTo.hxc_level : NULL;
                  hxc_l_g_h5be278d4648f = hxc_l_tmp_call_result_n1403;
                  hxc_l_gc_roots[490] = hxc_l_g_h5be278d4648f.hxc_tag == hxc_caxecraft_app_CampaignExitResolution_ExitLeadsTo ? (const void *)hxc_l_g_h5be278d4648f.hxc_payload.hxc_ExitLeadsTo.hxc_transition : NULL;
                  hxc_l_gc_roots[491] = hxc_l_g_h5be278d4648f.hxc_tag == hxc_caxecraft_app_CampaignExitResolution_ExitLeadsTo ? (const void *)hxc_l_g_h5be278d4648f.hxc_payload.hxc_ExitLeadsTo.hxc_level : NULL;
                  switch (hxc_l_g_h5be278d4648f.hxc_tag) {
                    case hxc_caxecraft_app_CampaignExitResolution_ExitLeadsTo:
                      {
                        hxc_l_gc_roots[492] = hxc_l_g_h5be278d4648f.hxc_tag == hxc_caxecraft_app_CampaignExitResolution_ExitLeadsTo ? (const void *)hxc_l_g_h5be278d4648f.hxc_payload.hxc_ExitLeadsTo.hxc_transition : NULL;
                        hxc_l_gc_roots[493] = hxc_l_g_h5be278d4648f.hxc_tag == hxc_caxecraft_app_CampaignExitResolution_ExitLeadsTo ? (const void *)hxc_l_g_h5be278d4648f.hxc_payload.hxc_ExitLeadsTo.hxc_level : NULL;
                        if (hxc_l_g_h5be278d4648f.hxc_tag != hxc_caxecraft_app_CampaignExitResolution_ExitLeadsTo)
                        {
                          abort();
                        }
                        struct hxc_caxecraft_content_CampaignTransition *hxc_l_tmp_enum_payload_project_n1406 = hxc_l_g_h5be278d4648f.hxc_payload.hxc_ExitLeadsTo.hxc_transition;
                        hxc_l_gc_roots[494] = (const void *)hxc_l_tmp_enum_payload_project_n1406;
                        struct hxc_caxecraft_content_CampaignTransition *hxc_l_transition_h0b4669617749 = hxc_l_tmp_enum_payload_project_n1406;
                        hxc_l_gc_roots[495] = hxc_l_g_h5be278d4648f.hxc_tag == hxc_caxecraft_app_CampaignExitResolution_ExitLeadsTo ? (const void *)hxc_l_g_h5be278d4648f.hxc_payload.hxc_ExitLeadsTo.hxc_transition : NULL;
                        hxc_l_gc_roots[496] = hxc_l_g_h5be278d4648f.hxc_tag == hxc_caxecraft_app_CampaignExitResolution_ExitLeadsTo ? (const void *)hxc_l_g_h5be278d4648f.hxc_payload.hxc_ExitLeadsTo.hxc_level : NULL;
                        if (hxc_l_g_h5be278d4648f.hxc_tag != hxc_caxecraft_app_CampaignExitResolution_ExitLeadsTo)
                        {
                          abort();
                        }
                        struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_enum_payload_project_n1408 = hxc_l_g_h5be278d4648f.hxc_payload.hxc_ExitLeadsTo.hxc_level;
                        hxc_l_gc_roots[497] = (const void *)hxc_l_tmp_enum_payload_project_n1408;
                        struct hxc_caxecraft_content_CampaignLevel *hxc_l_nextLevel = hxc_l_tmp_enum_payload_project_n1408;
                        hxc_l_gc_roots[498] = (const void *)hxc_l_preparedPortal;
                        struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_portal_hc41bb0a046c6 = hxc_l_preparedPortal;
                        struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_tmp_load_result_n1410 = hxc_l_portal_hc41bb0a046c6;
                        hxc_l_gc_roots[499] = (const void *)hxc_l_tmp_load_result_n1410;
                        hxc_l_gc_roots[500] = (const void *)NULL;
                        bool hxc_l_tmp_short_circuit_result_n474 = hxc_l_tmp_load_result_n1410 != NULL;
                        if (hxc_l_tmp_load_result_n1410 != NULL)
                        {
                          hxc_l_gc_roots[505] = (const void *)hxc_l_portal_hc41bb0a046c6;
                          struct hxc_caxecraft_content_CampaignTransition *hxc_l_tmp_class_field_load_result_n1412 = (*hxc_l_portal_hc41bb0a046c6).hxc_transitionValue;
                          hxc_l_gc_roots[506] = (const void *)hxc_l_tmp_class_field_load_result_n1412;
                          if (hxc_l_tmp_class_field_load_result_n1412 == NULL)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_class_field_load_result_n1413 = (*hxc_l_tmp_class_field_load_result_n1412).hxc_exit;
                          struct hxc_caxecraft_content_CampaignTransition *hxc_l_tmp_load_result_n1414 = hxc_l_transition_h0b4669617749;
                          hxc_l_gc_roots[507] = (const void *)hxc_l_tmp_load_result_n1414;
                          if (hxc_l_tmp_load_result_n1414 == NULL)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_class_field_load_result_n1415 = (*hxc_l_tmp_load_result_n1414).hxc_exit;
                          bool hxc_l_tmp_string_equality_result_n475 = hxc_l_tmp_class_field_load_result_n1413.data == NULL || hxc_l_tmp_class_field_load_result_n1415.data == NULL ? hxc_l_tmp_class_field_load_result_n1413.data == hxc_l_tmp_class_field_load_result_n1415.data : hxc_l_tmp_class_field_load_result_n1413.byte_length == hxc_l_tmp_class_field_load_result_n1415.byte_length && (hxc_l_tmp_class_field_load_result_n1413.byte_length == 0 || memcmp(hxc_l_tmp_class_field_load_result_n1413.data, hxc_l_tmp_class_field_load_result_n1415.data, hxc_l_tmp_class_field_load_result_n1413.byte_length) == 0);
                          bool hxc_l_tmp_string_equality_result_result_n1417 = hxc_l_tmp_string_equality_result_n475;
                          bool hxc_l_tmp_short_circuit_result_n476 = hxc_l_tmp_string_equality_result_result_n1417;
                          if (hxc_l_tmp_string_equality_result_result_n1417)
                          {
                            hxc_l_gc_roots[508] = (const void *)hxc_l_portal_hc41bb0a046c6;
                            struct hxc_caxecraft_content_CampaignTransition *hxc_l_tmp_class_field_load_result_n1419 = (*hxc_l_portal_hc41bb0a046c6).hxc_transitionValue;
                            hxc_l_gc_roots[509] = (const void *)hxc_l_tmp_class_field_load_result_n1419;
                            if (hxc_l_tmp_class_field_load_result_n1419 == NULL)
                            {
                              abort();
                            }
                            hxc_string hxc_l_tmp_class_field_load_result_n1420 = (*hxc_l_tmp_class_field_load_result_n1419).hxc_sourceLevel;
                            struct hxc_caxecraft_content_CampaignTransition *hxc_l_tmp_load_result_n1421 = hxc_l_transition_h0b4669617749;
                            hxc_l_gc_roots[510] = (const void *)hxc_l_tmp_load_result_n1421;
                            if (hxc_l_tmp_load_result_n1421 == NULL)
                            {
                              abort();
                            }
                            hxc_string hxc_l_tmp_class_field_load_result_n1422 = (*hxc_l_tmp_load_result_n1421).hxc_sourceLevel;
                            bool hxc_l_tmp_string_equality_result_n477 = hxc_l_tmp_class_field_load_result_n1420.data == NULL || hxc_l_tmp_class_field_load_result_n1422.data == NULL ? hxc_l_tmp_class_field_load_result_n1420.data == hxc_l_tmp_class_field_load_result_n1422.data : hxc_l_tmp_class_field_load_result_n1420.byte_length == hxc_l_tmp_class_field_load_result_n1422.byte_length && (hxc_l_tmp_class_field_load_result_n1420.byte_length == 0 || memcmp(hxc_l_tmp_class_field_load_result_n1420.data, hxc_l_tmp_class_field_load_result_n1422.data, hxc_l_tmp_class_field_load_result_n1420.byte_length) == 0);
                            hxc_l_tmp_short_circuit_result_n476 = hxc_l_tmp_string_equality_result_n477;
                          }
                          bool hxc_l_tmp_short_circuit_load_result_n1425 = hxc_l_tmp_short_circuit_result_n476;
                          bool hxc_l_tmp_short_circuit_result_n478 = hxc_l_tmp_short_circuit_load_result_n1425;
                          if (hxc_l_tmp_short_circuit_load_result_n1425)
                          {
                            hxc_l_gc_roots[511] = (const void *)hxc_l_portal_hc41bb0a046c6;
                            struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_class_field_load_result_n1427 = (*hxc_l_portal_hc41bb0a046c6).hxc_destinationValue;
                            hxc_l_gc_roots[512] = (const void *)hxc_l_tmp_class_field_load_result_n1427;
                            if (hxc_l_tmp_class_field_load_result_n1427 == NULL)
                            {
                              abort();
                            }
                            hxc_string hxc_l_tmp_class_field_load_result_n1428 = (*hxc_l_tmp_class_field_load_result_n1427).hxc_id;
                            struct hxc_caxecraft_content_CampaignTransition *hxc_l_tmp_load_result_n1429 = hxc_l_transition_h0b4669617749;
                            hxc_l_gc_roots[513] = (const void *)hxc_l_tmp_load_result_n1429;
                            if (hxc_l_tmp_load_result_n1429 == NULL)
                            {
                              abort();
                            }
                            hxc_string hxc_l_tmp_class_field_load_result_n1430 = (*hxc_l_tmp_load_result_n1429).hxc_destinationLevel;
                            bool hxc_l_tmp_string_equality_result_n479 = hxc_l_tmp_class_field_load_result_n1428.data == NULL || hxc_l_tmp_class_field_load_result_n1430.data == NULL ? hxc_l_tmp_class_field_load_result_n1428.data == hxc_l_tmp_class_field_load_result_n1430.data : hxc_l_tmp_class_field_load_result_n1428.byte_length == hxc_l_tmp_class_field_load_result_n1430.byte_length && (hxc_l_tmp_class_field_load_result_n1428.byte_length == 0 || memcmp(hxc_l_tmp_class_field_load_result_n1428.data, hxc_l_tmp_class_field_load_result_n1430.data, hxc_l_tmp_class_field_load_result_n1428.byte_length) == 0);
                            hxc_l_tmp_short_circuit_result_n478 = hxc_l_tmp_string_equality_result_n479;
                          }
                          hxc_l_tmp_short_circuit_result_n474 = hxc_l_tmp_short_circuit_result_n478;
                        }
                        if (hxc_l_tmp_short_circuit_result_n474)
                        {
                          hxc_l_gc_roots[514] = (const void *)hxc_l_portal_hc41bb0a046c6;
                          hxc_l_pendingCampaignPortal = hxc_l_portal_hc41bb0a046c6;
                        }
                        else
                        {
                          hxc_l_gc_roots[515] = (const void *)hxc_l_nextLevel;
                          hxc_l_pendingCampaignLevel = hxc_l_nextLevel;
                          struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n1437 = hxc_l_nextLevel;
                          hxc_l_gc_roots[516] = (const void *)hxc_l_tmp_load_result_n1437;
                          if (hxc_l_tmp_load_result_n1437 == NULL)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_class_field_load_result_n1438 = (*hxc_l_tmp_load_result_n1437).hxc_id;
                          hxc_string hxc_l_tmp_string_assignment_replacement_owner_n480 = hxc_l_tmp_class_field_load_result_n1438;
                          if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n480) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n1439 = hxc_l_tmp_string_assignment_replacement_owner_n480;
                          if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_l_pendingCampaignLabel = hxc_l_tmp_string_assignment_replacement_owned_load_result_n1439;
                          hxc_l_loadingFramePresented = false;
                          enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n1441 = hxc_caxecraft_app_AppScreen_beginLoading(hxc_l_screen);
                          hxc_l_screen = hxc_l_tmp_call_result_n1441;
                          EnableCursor();
                        }
                        hxc_l_accumulator = 0.0;
                        hxc_l_jumpQueued = false;
                        break;
                      }
                    case hxc_caxecraft_app_CampaignExitResolution_ExitUnavailable:
                      {
                        hxc_l_gc_roots[501] = hxc_l_g_h5be278d4648f.hxc_tag == hxc_caxecraft_app_CampaignExitResolution_ExitLeadsTo ? (const void *)hxc_l_g_h5be278d4648f.hxc_payload.hxc_ExitLeadsTo.hxc_transition : NULL;
                        hxc_l_gc_roots[502] = hxc_l_g_h5be278d4648f.hxc_tag == hxc_caxecraft_app_CampaignExitResolution_ExitLeadsTo ? (const void *)hxc_l_g_h5be278d4648f.hxc_payload.hxc_ExitLeadsTo.hxc_level : NULL;
                        if (hxc_l_g_h5be278d4648f.hxc_tag != hxc_caxecraft_app_CampaignExitResolution_ExitUnavailable)
                        {
                          abort();
                        }
                        hxc_string hxc_l_tmp_enum_payload_project_n1443 = hxc_l_g_h5be278d4648f.hxc_payload.hxc_ExitUnavailable.hxc_detail;
                        hxc_l_detail = hxc_l_tmp_enum_payload_project_n1443;
                        if (hxc_string_retain(hxc_l_detail) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1444 = hxc_l_session;
                        hxc_l_gc_roots[503] = (const void *)hxc_l_tmp_load_result_n1444;
                        if (hxc_l_tmp_load_result_n1444 == NULL)
                        {
                          abort();
                        }
                        hxc_caxecraft_domain_GameSession_keepExitOpen(hxc_l_tmp_load_result_n1444);
                        struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n1445 = hxc_l_levelProblems;
                        hxc_string hxc_l_tmp_enum_payload_0_owner_n482 = hxc_l_detail;
                        if (hxc_string_retain(hxc_l_tmp_enum_payload_0_owner_n482) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        hxc_l_tmp_static_call_argument_1_owner_n483 = (struct hxc_caxecraft_app_LevelProblem){ .hxc_tag = hxc_caxecraft_app_LevelProblem_NextLevelUnavailable, .hxc_payload.hxc_NextLevelUnavailable.hxc_detail = hxc_l_tmp_enum_payload_0_owner_n482 };
                        struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_borrow_result_n1449 = hxc_l_tmp_static_call_argument_1_owner_n483;
                        hxc_string hxc_l_tmp_load_result_n1450 = hxc_l_levelLabel;
                        hxc_l_gc_roots[504] = (const void *)hxc_l_uiCatalog;
                        hxc_caxecraft_app_CaxecraftApp_showLevelProblem(hxc_l_tmp_load_result_n1445, hxc_l_tmp_static_call_argument_1_borrow_result_n1449, hxc_l_tmp_load_result_n1450, hxc_l_uiCatalog);
                        hxc_enum_d1b7194a_destroy(&hxc_l_tmp_static_call_argument_1_owner_n483);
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
                  hxc_enum_177414fb_destroy(&hxc_l_g_h5be278d4648f);
                }
              }
            }
          }
          if (hxc_l_gameTick.hxc_committed)
          {
            struct hxc_caxecraft_app_MotionHistory hxc_l_tmp_load_result_n1453 = hxc_l_motionHistory;
            struct hxc_caxecraft_app_MotionHistory hxc_l_tmp_call_result_n1455 = hxc_caxecraft_app_MotionInterpolation_advance(hxc_l_tmp_load_result_n1453, hxc_l_character.hxc_body);
            hxc_l_motionHistory = hxc_l_tmp_call_result_n1455;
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
              int32_t hxc_l_tmp_load_result_n1459 = hxc_l_pickupIndex;
              struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1460 = hxc_l_levelView_h13a3dcf678d7;
              hxc_l_gc_roots[517] = (const void *)hxc_l_tmp_load_result_n1460;
              if (hxc_l_tmp_load_result_n1460 == NULL)
              {
                abort();
              }
              struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n1461 = (*hxc_l_tmp_load_result_n1460).hxc_items;
              int32_t hxc_l_tmp_array_length_result_n1462;
              if (hxc_array_ref_length(hxc_l_tmp_class_field_load_result_n1461, &hxc_l_tmp_array_length_result_n1462) != HXC_STATUS_OK)
              {
                abort();
              }
              if (!(hxc_l_tmp_load_result_n1459 < hxc_l_tmp_array_length_result_n1462))
              {
                break;
              }
              struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1463 = hxc_l_levelView_h13a3dcf678d7;
              hxc_l_gc_roots[518] = (const void *)hxc_l_tmp_load_result_n1463;
              if (hxc_l_tmp_load_result_n1463 == NULL)
              {
                abort();
              }
              struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n1464 = (*hxc_l_tmp_load_result_n1463).hxc_items;
              struct hxc_caxecraft_app_LoadedWorldItem hxc_l_tmp_array_get_result_n1466;
              if (hxc_array_ref_get_copy(hxc_l_tmp_class_field_load_result_n1464, (size_t)hxc_l_pickupIndex, &hxc_l_tmp_array_get_result_n1466) != HXC_STATUS_OK)
              {
                abort();
              }
              struct hxc_caxecraft_app_LoadedWorldItem hxc_l_loadedItem = hxc_l_tmp_array_get_result_n1466;
              struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1467 = hxc_l_session;
              hxc_l_gc_roots[519] = (const void *)hxc_l_tmp_load_result_n1467;
              if (hxc_l_tmp_load_result_n1467 == NULL)
              {
                abort();
              }
              bool hxc_l_tmp_instance_call_result_n1469 = hxc_caxecraft_domain_GameSession_authoredItemIsActive(hxc_l_tmp_load_result_n1467, hxc_l_pickupIndex);
              bool hxc_l_tmp_short_circuit_result_n486 = hxc_l_tmp_instance_call_result_n1469;
              if (hxc_l_tmp_instance_call_result_n1469)
              {
                double hxc_l_tmp_record_field_load_result_n1470 = hxc_l_character.hxc_body.hxc_x;
                double hxc_l_tmp_record_field_load_result_n1471 = hxc_l_character.hxc_body.hxc_y;
                double hxc_l_tmp_record_field_load_result_n1472 = hxc_l_character.hxc_body.hxc_z;
                int32_t hxc_l_tmp_record_field_load_result_n1473 = hxc_l_loadedItem.hxc_xMilli;
                int32_t hxc_l_tmp_record_field_load_result_n1474 = hxc_l_loadedItem.hxc_yMilli;
                bool hxc_l_tmp_call_result_n1476 = hxc_caxecraft_gameplay_WorldItemPickup_isInRange(hxc_l_tmp_record_field_load_result_n1470, hxc_l_tmp_record_field_load_result_n1471, hxc_l_tmp_record_field_load_result_n1472, hxc_l_tmp_record_field_load_result_n1473, hxc_l_tmp_record_field_load_result_n1474, hxc_l_loadedItem.hxc_zMilli);
                hxc_l_tmp_short_circuit_result_n486 = hxc_l_tmp_call_result_n1476;
              }
              if (hxc_l_tmp_short_circuit_result_n486)
              {
                int32_t hxc_l_itemCode = hxc_l_loadedItem.hxc_storageCode;
                struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n1479 = hxc_l_contentRegistry;
                hxc_l_gc_roots[520] = (const void *)hxc_l_tmp_load_result_n1479;
                if (hxc_l_tmp_load_result_n1479 == NULL)
                {
                  abort();
                }
                struct hxc_optional_caxecraft_domain_AquaticEquipment hxc_l_tmp_instance_call_result_n1481 = hxc_caxecraft_content_RuntimeContentRegistry_itemAquaticEquipment(hxc_l_tmp_load_result_n1479, hxc_l_itemCode);
                hxc_l_equipment = hxc_l_tmp_instance_call_result_n1481;
                struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n1482 = hxc_l_contentRegistry;
                hxc_l_gc_roots[521] = (const void *)hxc_l_tmp_load_result_n1482;
                enum hxc_caxecraft_gameplay_ItemUse hxc_l_tmp_instance_call_result_n1484 = hxc_caxecraft_content_RuntimeContentRegistry_itemUseProfile(hxc_l_tmp_load_result_n1482, hxc_l_itemCode);
                bool hxc_l_tmp_short_circuit_result_n489 = hxc_l_tmp_instance_call_result_n1484 == hxc_caxecraft_gameplay_ItemUse_EquipAquatic;
                if (hxc_l_tmp_instance_call_result_n1484 == hxc_caxecraft_gameplay_ItemUse_EquipAquatic)
                {
                  hxc_l_tmp_short_circuit_result_n489 = hxc_l_equipment.hxc_has_value;
                }
                if (hxc_l_tmp_short_circuit_result_n489)
                {
                  struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1488 = hxc_l_session;
                  hxc_l_gc_roots[522] = (const void *)hxc_l_tmp_load_result_n1488;
                  if (hxc_l_tmp_load_result_n1488 == NULL)
                  {
                    abort();
                  }
                  int32_t hxc_l_tmp_load_result_n1489 = hxc_l_pickupIndex;
                  struct hxc_optional_caxecraft_domain_AquaticEquipment hxc_l_tmp_load_result_n1490 = hxc_l_equipment;
                  if (!hxc_l_tmp_load_result_n1490.hxc_has_value)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_domain_AuthoredAquaticEquipmentResult hxc_l_tmp_instance_call_result_n1492 = hxc_caxecraft_domain_GameSession_collectAuthoredAquaticEquipment(hxc_l_tmp_load_result_n1488, hxc_l_tmp_load_result_n1489, hxc_l_tmp_load_result_n1490.hxc_value);
                  struct hxc_caxecraft_domain_AuthoredAquaticEquipmentResult hxc_l_pickup_h3e373c0e3287 = hxc_l_tmp_instance_call_result_n1492;
                  hxc_l_character = hxc_l_pickup_h3e373c0e3287.hxc_character;
                  if (!hxc_l_pickup_h3e373c0e3287.hxc_resolved)
                  {
                    struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n1495 = hxc_l_levelProblems;
                    hxc_l_tmp_static_call_argument_1_owner_n491 = (struct hxc_caxecraft_app_LevelProblem){ .hxc_tag = hxc_caxecraft_app_LevelProblem_RulesBusy };
                    struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_borrow_result_n1497 = hxc_l_tmp_static_call_argument_1_owner_n491;
                    hxc_string hxc_l_tmp_load_result_n1498 = hxc_l_levelLabel;
                    hxc_l_gc_roots[524] = (const void *)hxc_l_uiCatalog;
                    hxc_caxecraft_app_CaxecraftApp_showLevelProblem(hxc_l_tmp_load_result_n1495, hxc_l_tmp_static_call_argument_1_borrow_result_n1497, hxc_l_tmp_load_result_n1498, hxc_l_uiCatalog);
                    hxc_enum_d1b7194a_destroy(&hxc_l_tmp_static_call_argument_1_owner_n491);
                  }
                  else
                  {
                    if (hxc_l_pickup_h3e373c0e3287.hxc_collected)
                    {
                      hxc_l_aquaticEquipmentFrames = 120;
                      struct hxc_caxecraft_audio_GameAudio *hxc_l_tmp_load_result_n1501 = hxc_l_audio;
                      hxc_l_gc_roots[525] = (const void *)hxc_l_tmp_load_result_n1501;
                      if (hxc_l_tmp_load_result_n1501 == NULL)
                      {
                        abort();
                      }
                      hxc_caxecraft_audio_GameAudio_play(hxc_l_tmp_load_result_n1501, (hxc_string){ (const uint8_t *)"pick-up", 7, true, NULL });
                    }
                  }
                }
                else
                {
                  struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n1502 = hxc_l_contentRegistry;
                  hxc_l_gc_roots[523] = (const void *)hxc_l_tmp_load_result_n1502;
                  if (hxc_l_tmp_load_result_n1502 == NULL)
                  {
                    abort();
                  }
                  struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_tmp_instance_call_result_n1504 = hxc_caxecraft_content_RuntimeContentRegistry_itemDefinitionAt(hxc_l_tmp_load_result_n1502, hxc_l_itemCode);
                  hxc_l_pickedItem = hxc_l_tmp_instance_call_result_n1504;
                  if (hxc_l_pickedItem.hxc_has_value)
                  {
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1506 = hxc_l_session;
                    hxc_l_gc_roots[526] = (const void *)hxc_l_tmp_load_result_n1506;
                    if (hxc_l_tmp_load_result_n1506 == NULL)
                    {
                      abort();
                    }
                    int32_t hxc_l_tmp_load_result_n1507 = hxc_l_pickupIndex;
                    struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_load_result_n1508 = hxc_l_inventory;
                    struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_tmp_load_result_n1509 = hxc_l_pickedItem;
                    if (!hxc_l_tmp_load_result_n1509.hxc_has_value)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_domain_AuthoredInventoryItemResult hxc_l_tmp_instance_call_result_n1512 = hxc_caxecraft_domain_GameSession_collectAuthoredInventoryItem(hxc_l_tmp_load_result_n1506, hxc_l_tmp_load_result_n1507, hxc_l_tmp_load_result_n1508, hxc_l_tmp_load_result_n1509.hxc_value, hxc_l_loadedItem.hxc_quantity);
                    hxc_l_pickup_hb04ddaf82b30 = hxc_l_tmp_instance_call_result_n1512;
                    struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owner_n494 = hxc_l_pickup_hb04ddaf82b30.hxc_inventory;
                    if (hxc_record_87f21908_retain(&hxc_l_tmp_record_assignment_replacement_owner_n494) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owned_load_result_n1514 = hxc_l_tmp_record_assignment_replacement_owner_n494;
                    hxc_record_87f21908_destroy(&hxc_l_inventory);
                    hxc_l_inventory = hxc_l_tmp_record_assignment_replacement_owned_load_result_n1514;
                    if (!hxc_l_pickup_hb04ddaf82b30.hxc_resolved)
                    {
                      struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n1516 = hxc_l_levelProblems;
                      hxc_l_tmp_static_call_argument_1_owner_n495 = (struct hxc_caxecraft_app_LevelProblem){ .hxc_tag = hxc_caxecraft_app_LevelProblem_RulesBusy };
                      struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_borrow_result_n1518 = hxc_l_tmp_static_call_argument_1_owner_n495;
                      hxc_string hxc_l_tmp_load_result_n1519 = hxc_l_levelLabel;
                      hxc_l_gc_roots[527] = (const void *)hxc_l_uiCatalog;
                      hxc_caxecraft_app_CaxecraftApp_showLevelProblem(hxc_l_tmp_load_result_n1516, hxc_l_tmp_static_call_argument_1_borrow_result_n1518, hxc_l_tmp_load_result_n1519, hxc_l_uiCatalog);
                      hxc_enum_d1b7194a_destroy(&hxc_l_tmp_static_call_argument_1_owner_n495);
                    }
                    else
                    {
                      if (hxc_l_pickup_hb04ddaf82b30.hxc_collected > 0)
                      {
                        struct hxc_caxecraft_audio_GameAudio *hxc_l_tmp_load_result_n1522 = hxc_l_audio;
                        hxc_l_gc_roots[528] = (const void *)hxc_l_tmp_load_result_n1522;
                        if (hxc_l_tmp_load_result_n1522 == NULL)
                        {
                          abort();
                        }
                        hxc_caxecraft_audio_GameAudio_play(hxc_l_tmp_load_result_n1522, (hxc_string){ (const uint8_t *)"pick-up", 7, true, NULL });
                      }
                    }
                    hxc_record_e37a1cb5_destroy(&hxc_l_pickup_hb04ddaf82b30);
                  }
                  hxc_optional_455d283d_destroy(&hxc_l_pickedItem);
                }
                hxc_optional_9b155619_destroy(&hxc_l_equipment);
              }
              hxc_l_pickupIndex = hxc_i32_add_wrapping(hxc_l_pickupIndex, 1);
            }
          }
          if (hxc_l_selectedMode == 1)
          {
            if (hxc_l_character.hxc_vitals.hxc_health > 0)
            {
              struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1526 = hxc_l_session;
              hxc_l_gc_roots[529] = (const void *)hxc_l_tmp_load_result_n1526;
              if (hxc_l_tmp_load_result_n1526 == NULL)
              {
                abort();
              }
              int32_t hxc_l_tmp_record_field_load_result_n1527 = hxc_l_gameTick.hxc_tickIndex;
              struct hxc_caxecraft_domain_ActorControllerTickResult hxc_l_tmp_instance_call_result_n1529 = hxc_caxecraft_domain_GameSession_stepAuthoredActorControllers(hxc_l_tmp_load_result_n1526, hxc_l_tmp_record_field_load_result_n1527, hxc_l_damagePolicy);
              struct hxc_caxecraft_domain_ActorControllerTickResult hxc_l_actorTick = hxc_l_tmp_instance_call_result_n1529;
              switch (hxc_l_actorTick.hxc_status.hxc_tag) {
                case hxc_caxecraft_domain_ActorControllerTickStatus_ControllersAdvanced:
                  {
                    hxc_l_availableInteractionPrompt = hxc_caxecraft_app_InteractionPrompt_NoInteractionPrompt;
                    int32_t hxc_l_g_h2775556a8fb9 = 0;
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1532 = hxc_l_session;
                    hxc_l_gc_roots[535] = (const void *)hxc_l_tmp_load_result_n1532;
                    if (hxc_l_tmp_load_result_n1532 == NULL)
                    {
                      abort();
                    }
                    struct hxc_array_ref *hxc_l_tmp_instance_call_result_n1533 = hxc_caxecraft_domain_GameSession_actorControllerEventSnapshots(hxc_l_tmp_load_result_n1532);
                    hxc_l_g1_h1a6caac2e9fc = hxc_l_tmp_instance_call_result_n1533;
                    while (1)
                    {
                      int32_t hxc_l_tmp_load_result_n1534 = hxc_l_g_h2775556a8fb9;
                      int32_t hxc_l_tmp_array_length_result_n1536;
                      if (hxc_array_ref_length(hxc_l_g1_h1a6caac2e9fc, &hxc_l_tmp_array_length_result_n1536) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      if (!(hxc_l_tmp_load_result_n1534 < hxc_l_tmp_array_length_result_n1536))
                      {
                        break;
                      }
                      struct hxc_array_ref *hxc_l_tmp_load_result_n1537 = hxc_l_g1_h1a6caac2e9fc;
                      struct hxc_caxecraft_domain_ActorControllerEvent hxc_l_tmp_array_get_result_n1539;
                      if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n1537, (size_t)hxc_l_g_h2775556a8fb9, &hxc_l_tmp_array_get_result_n1539) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_l_tmp_array_element_owner_n500 = hxc_l_tmp_array_get_result_n1539;
                      hxc_l_event_h1f4492a75a2c = hxc_l_tmp_array_element_owner_n500;
                      if (hxc_enum_8b2a26b8_retain(&hxc_l_event_h1f4492a75a2c) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_l_g_h2775556a8fb9 = hxc_i32_add_wrapping(hxc_l_g_h2775556a8fb9, 1);
                      switch (hxc_l_event_h1f4492a75a2c.hxc_tag) {
                        case hxc_caxecraft_domain_ActorControllerEvent_NoControllerEvent:
                          {
                            break;
                          }
                        case hxc_caxecraft_domain_ActorControllerEvent_InteractionAvailable:
                          {
                            if (hxc_l_event_h1f4492a75a2c.hxc_tag != hxc_caxecraft_domain_ActorControllerEvent_InteractionAvailable)
                            {
                              abort();
                            }
                            int32_t hxc_l_tmp_enum_payload_project_n1544 = hxc_l_event_h1f4492a75a2c.hxc_payload.hxc_InteractionAvailable.hxc_characterId;
                            int32_t hxc_l_source_h4c4fd1e2ffc9 = hxc_l_tmp_enum_payload_project_n1544;
                            struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1545 = hxc_l_levelView_h13a3dcf678d7;
                            hxc_l_gc_roots[536] = (const void *)hxc_l_tmp_load_result_n1545;
                            if (hxc_l_tmp_load_result_n1545 == NULL)
                            {
                              abort();
                            }
                            bool hxc_l_tmp_instance_call_result_n1547 = hxc_caxecraft_app_PlayableLevelView_hasDialogueActor(hxc_l_tmp_load_result_n1545, hxc_l_source_h4c4fd1e2ffc9);
                            if (hxc_l_tmp_instance_call_result_n1547)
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
                            if (hxc_l_event_h1f4492a75a2c.hxc_tag != hxc_caxecraft_domain_ActorControllerEvent_DropRequested)
                            {
                              abort();
                            }
                            int32_t hxc_l_tmp_enum_payload_project_n1550 = hxc_l_event_h1f4492a75a2c.hxc_payload.hxc_DropRequested.hxc_characterId;
                            int32_t hxc_l_source_h3fd42e523ead = hxc_l_tmp_enum_payload_project_n1550;
                            if (hxc_l_event_h1f4492a75a2c.hxc_tag != hxc_caxecraft_domain_ActorControllerEvent_DropRequested)
                            {
                              abort();
                            }
                            hxc_string hxc_l_tmp_enum_payload_project_n1552 = hxc_l_event_h1f4492a75a2c.hxc_payload.hxc_DropRequested.hxc_drop;
                            hxc_l_drop_h02f9f9278671 = hxc_l_tmp_enum_payload_project_n1552;
                            if (hxc_string_retain(hxc_l_drop_h02f9f9278671) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n1553 = hxc_l_contentRegistry;
                            hxc_l_gc_roots[537] = (const void *)hxc_l_tmp_load_result_n1553;
                            if (hxc_l_tmp_load_result_n1553 == NULL)
                            {
                              abort();
                            }
                            struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_tmp_instance_call_result_n1555 = hxc_caxecraft_content_RuntimeContentRegistry_dropItemById(hxc_l_tmp_load_result_n1553, hxc_l_drop_h02f9f9278671);
                            hxc_l_dropItem = hxc_l_tmp_instance_call_result_n1555;
                            struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n1556 = hxc_l_contentRegistry;
                            hxc_l_gc_roots[538] = (const void *)hxc_l_tmp_load_result_n1556;
                            int32_t hxc_l_tmp_instance_call_result_n1558 = hxc_caxecraft_content_RuntimeContentRegistry_dropQuantityById(hxc_l_tmp_load_result_n1556, hxc_l_drop_h02f9f9278671);
                            int32_t hxc_l_quantity = hxc_l_tmp_instance_call_result_n1558;
                            struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1559 = hxc_l_session;
                            hxc_l_gc_roots[539] = (const void *)hxc_l_tmp_load_result_n1559;
                            if (hxc_l_tmp_load_result_n1559 == NULL)
                            {
                              abort();
                            }
                            struct hxc_caxecraft_domain_Character hxc_l_tmp_instance_call_result_n1561 = hxc_caxecraft_domain_GameSession_readCharacter(hxc_l_tmp_load_result_n1559, hxc_l_source_h3fd42e523ead);
                            struct hxc_caxecraft_domain_Character hxc_l_defeatedActor = hxc_l_tmp_instance_call_result_n1561;
                            struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_tmp_load_result_n1562 = hxc_l_dropItem;
                            bool hxc_l_tmp_short_circuit_result_n507 = !hxc_l_tmp_load_result_n1562.hxc_has_value;
                            if (!!hxc_l_tmp_load_result_n1562.hxc_has_value)
                            {
                              hxc_l_tmp_short_circuit_result_n507 = hxc_l_quantity <= 0;
                            }
                            bool hxc_l_tmp_short_circuit_load_result_n1564 = hxc_l_tmp_short_circuit_result_n507;
                            bool hxc_l_tmp_short_circuit_result_n508 = hxc_l_tmp_short_circuit_load_result_n1564;
                            if (!hxc_l_tmp_short_circuit_load_result_n1564)
                            {
                              hxc_l_tmp_short_circuit_result_n508 = hxc_l_defeatedActor.hxc_id <= 0;
                            }
                            if (hxc_l_tmp_short_circuit_result_n508)
                            {
                              hxc_l_levelFault = true;
                            }
                            else
                            {
                              struct hxc_array_ref *hxc_l_tmp_load_result_n1567 = hxc_l_itemDrops;
                              struct hxc_caxecraft_domain_Character hxc_l_tmp_load_result_n1568 = hxc_l_defeatedActor;
                              struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_tmp_load_result_n1569 = hxc_l_dropItem;
                              if (!hxc_l_tmp_load_result_n1569.hxc_has_value)
                              {
                                abort();
                              }
                              struct hxc_caxecraft_gameplay_ItemDropState hxc_l_tmp_call_result_n1572 = hxc_caxecraft_gameplay_ItemDrop_fromDefeatedCharacter(hxc_l_tmp_load_result_n1568, hxc_l_tmp_load_result_n1569.hxc_value, hxc_l_quantity);
                              hxc_l_tmp_static_call_argument_1_owner_n509 = hxc_l_tmp_call_result_n1572;
                              struct hxc_array_ref *hxc_l_tmp_call_result_n1574 = hxc_caxecraft_gameplay_ItemDrop_withDrop(hxc_l_tmp_load_result_n1567, hxc_l_tmp_static_call_argument_1_owner_n509);
                              if (hxc_array_ref_release(hxc_l_itemDrops) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              hxc_l_itemDrops = hxc_l_tmp_call_result_n1574;
                              hxc_l_enemyDefeatedFrames = 120;
                              hxc_record_aadcc2cb_destroy(&hxc_l_tmp_static_call_argument_1_owner_n509);
                            }
                            hxc_optional_455d283d_destroy(&hxc_l_dropItem);
                            if (hxc_string_release(&hxc_l_drop_h02f9f9278671) != HXC_STATUS_OK)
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
                      hxc_enum_8b2a26b8_destroy(&hxc_l_event_h1f4492a75a2c);
                      hxc_array_43e9f8ca_element_destroy(NULL, &hxc_l_tmp_array_element_owner_n500);
                    }
                    if (hxc_array_ref_release(hxc_l_g1_h1a6caac2e9fc) != HXC_STATUS_OK)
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
            struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1575 = hxc_l_session;
            hxc_l_gc_roots[530] = (const void *)hxc_l_tmp_load_result_n1575;
            if (hxc_l_tmp_load_result_n1575 == NULL)
            {
              abort();
            }
            struct hxc_array_ref *hxc_l_tmp_instance_call_result_n1576 = hxc_caxecraft_domain_GameSession_actorControllerStateSnapshots(hxc_l_tmp_load_result_n1575);
            hxc_l_actorPhases = hxc_l_tmp_instance_call_result_n1576;
            struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1577 = hxc_l_session;
            hxc_l_gc_roots[531] = (const void *)hxc_l_tmp_load_result_n1577;
            struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1578 = hxc_l_levelView_h13a3dcf678d7;
            hxc_l_gc_roots[532] = (const void *)hxc_l_tmp_load_result_n1578;
            struct hxc_array_ref *hxc_l_tmp_call_result_n1580 = hxc_caxecraft_app_EnemyRoster_observeEnemies(hxc_l_tmp_load_result_n1577, hxc_l_tmp_load_result_n1578, hxc_l_actorPhases);
            hxc_l_tickEnemies = hxc_l_tmp_call_result_n1580;
            struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1581 = hxc_l_session;
            hxc_l_gc_roots[533] = (const void *)hxc_l_tmp_load_result_n1581;
            struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1582 = hxc_l_levelView_h13a3dcf678d7;
            hxc_l_gc_roots[534] = (const void *)hxc_l_tmp_load_result_n1582;
            bool hxc_l_tmp_call_result_n1584 = hxc_caxecraft_app_CaxecraftApp_dialogueActorsAreValid(hxc_l_tmp_load_result_n1581, hxc_l_tmp_load_result_n1582, hxc_l_actorPhases);
            bool hxc_l_tmp_short_circuit_result_n512 = !hxc_l_tmp_call_result_n1584;
            if (!!hxc_l_tmp_call_result_n1584)
            {
              bool hxc_l_tmp_array_reference_equality_result_n513 = hxc_l_tickEnemies == NULL;
              hxc_l_tmp_short_circuit_result_n512 = hxc_l_tmp_array_reference_equality_result_n513;
            }
            if (hxc_l_tmp_short_circuit_result_n512)
            {
              hxc_l_levelFault = true;
            }
            bool hxc_l_tmp_array_reference_equality_result_n514 = hxc_l_tickEnemies == NULL;
            bool hxc_l_tmp_array_reference_equality_result_result_n1589 = hxc_l_tmp_array_reference_equality_result_n514;
            struct hxc_array_ref *hxc_l_tmp_conditional_managed_result_n515 = { 0 };
            if (hxc_l_tmp_array_reference_equality_result_result_n1589)
            {
              struct hxc_array_ref *hxc_l_tmp_array_create_result_n1590 = NULL;
              if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(struct hxc_caxecraft_app_EnemyObservation), _Alignof(struct hxc_caxecraft_app_EnemyObservation), NULL, hxc_array_d2712f07_element_copy, hxc_array_d2712f07_element_assign, hxc_array_d2712f07_element_destroy }, &hxc_l_tmp_array_create_result_n1590) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_l_tmp_conditional_managed_result_n515 = hxc_l_tmp_array_create_result_n1590;
            }
            else
            {
              hxc_l_tmp_conditional_managed_result_n515 = hxc_l_tickEnemies;
              if (hxc_array_ref_retain(hxc_l_tmp_conditional_managed_result_n515) != HXC_STATUS_OK)
              {
                abort();
              }
            }
            struct hxc_array_ref *hxc_l_tmp_conditional_managed_move_result_n1592 = hxc_l_tmp_conditional_managed_result_n515;
            if (hxc_array_ref_release(hxc_l_enemies) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_enemies = hxc_l_tmp_conditional_managed_move_result_n1592;
            struct hxc_caxecraft_gameplay_SwordCombatState hxc_l_tmp_call_result_n1594 = hxc_caxecraft_gameplay_SwordCombat_step(hxc_l_swordCombat);
            hxc_l_swordCombat = hxc_l_tmp_call_result_n1594;
            bool hxc_l_tmp_load_result_n1595 = hxc_l_swordQueued;
            bool hxc_l_tmp_short_circuit_result_n516 = hxc_l_tmp_load_result_n1595;
            if (hxc_l_tmp_load_result_n1595)
            {
              hxc_l_tmp_short_circuit_result_n516 = !hxc_l_conversation.hxc_has_value;
            }
            if (hxc_l_tmp_short_circuit_result_n516)
            {
              struct hxc_caxecraft_gameplay_SwordCombatState hxc_l_tmp_load_result_n1598 = hxc_l_swordCombat;
              struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_load_result_n1599 = hxc_l_inventory;
              struct hxc_caxecraft_domain_VitalsState hxc_l_tmp_record_field_load_result_n1600 = hxc_l_character.hxc_vitals;
              struct hxc_array_ref *hxc_l_tmp_call_result_n1602 = hxc_caxecraft_app_EnemyRoster_enemyCharacters(hxc_l_enemies);
              hxc_l_tmp_static_call_argument_3_owner_n518 = hxc_l_tmp_call_result_n1602;
              struct hxc_array_ref *hxc_l_tmp_static_call_argument_3_borrow_result_n1603 = hxc_l_tmp_static_call_argument_3_owner_n518;
              double hxc_l_tmp_record_field_load_result_n1604 = hxc_l_character.hxc_body.hxc_x;
              double hxc_l_tmp_record_field_load_result_n1605 = hxc_l_character.hxc_body.hxc_z;
              double hxc_l_tmp_load_result_n1606 = hxc_l_lookX;
              struct hxc_caxecraft_gameplay_SwordStrike hxc_l_tmp_call_result_n1608 = hxc_caxecraft_gameplay_SwordCombat_decideAmong(hxc_l_tmp_load_result_n1598, hxc_l_tmp_load_result_n1599, hxc_l_tmp_record_field_load_result_n1600, hxc_l_tmp_static_call_argument_3_borrow_result_n1603, hxc_l_tmp_record_field_load_result_n1604, hxc_l_tmp_record_field_load_result_n1605, hxc_l_tmp_load_result_n1606, hxc_l_lookZ);
              struct hxc_caxecraft_gameplay_SwordStrike hxc_l_swordStrike = hxc_l_tmp_call_result_n1608;
              switch (hxc_l_swordStrike.hxc_tag) {
                case hxc_caxecraft_gameplay_SwordStrike_Struck:
                  {
                    if (hxc_l_swordStrike.hxc_tag != hxc_caxecraft_gameplay_SwordStrike_Struck)
                    {
                      abort();
                    }
                    int32_t hxc_l_tmp_enum_payload_project_n1611 = hxc_l_swordStrike.hxc_payload.hxc_Struck.hxc_targetIndex;
                    int32_t hxc_l_targetIndex = hxc_l_tmp_enum_payload_project_n1611;
                    struct hxc_array_ref *hxc_l_tmp_load_result_n1612 = hxc_l_enemies;
                    struct hxc_caxecraft_app_EnemyObservation hxc_l_tmp_array_get_result_n1614;
                    if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n1612, (size_t)hxc_l_targetIndex, &hxc_l_tmp_array_get_result_n1614) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_l_tmp_array_element_owner_n521 = hxc_l_tmp_array_get_result_n1614;
                    int32_t hxc_l_struckEnemyId = hxc_l_tmp_array_element_owner_n521.hxc_entityId;
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1617 = hxc_l_session;
                    hxc_l_gc_roots[540] = (const void *)hxc_l_tmp_load_result_n1617;
                    if (hxc_l_tmp_load_result_n1617 == NULL)
                    {
                      abort();
                    }
                    bool hxc_l_tmp_instance_call_result_n1619 = hxc_caxecraft_domain_GameSession_characterAcceptsMeleeDamage(hxc_l_tmp_load_result_n1617, hxc_l_struckEnemyId);
                    if (hxc_l_tmp_instance_call_result_n1619)
                    {
                      struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_tmp_call_result_n1621 = hxc_caxecraft_gameplay_Inventory_selectedItem(hxc_l_inventory);
                      hxc_l_swordItem = hxc_l_tmp_call_result_n1621;
                      struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_tmp_load_result_n1622 = hxc_l_swordItem;
                      struct hxc_optional_caxecraft_domain_CharacterDamageResult hxc_l_tmp_conditional_result_n524 = (struct hxc_optional_caxecraft_domain_CharacterDamageResult){ .hxc_has_value = false };
                      if (!hxc_l_tmp_load_result_n1622.hxc_has_value)
                      {
                        hxc_l_tmp_conditional_result_n524 = (struct hxc_optional_caxecraft_domain_CharacterDamageResult){ .hxc_has_value = false };
                      }
                      else
                      {
                        struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1623 = hxc_l_session;
                        hxc_l_gc_roots[541] = (const void *)hxc_l_tmp_load_result_n1623;
                        if (hxc_l_tmp_load_result_n1623 == NULL)
                        {
                          abort();
                        }
                        int32_t hxc_l_tmp_load_result_n1624 = hxc_l_struckEnemyId;
                        struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_tmp_load_result_n1625 = hxc_l_swordItem;
                        if (!hxc_l_tmp_load_result_n1625.hxc_has_value)
                        {
                          abort();
                        }
                        hxc_string hxc_l_tmp_enum_payload_0_owner_n525 = hxc_l_tmp_load_result_n1625.hxc_value.hxc_id;
                        if (hxc_string_retain(hxc_l_tmp_enum_payload_0_owner_n525) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        hxc_l_tmp_instance_call_argument_0_owner_n526 = (struct hxc_caxecraft_domain_CharacterDamageCommand){ .hxc_amount = 1, .hxc_cause = (struct hxc_caxecraft_domain_CharacterDamageCause){ .hxc_tag = hxc_caxecraft_domain_CharacterDamageCause_LocalPlayerItem, .hxc_payload.hxc_LocalPlayerItem.hxc_itemType = hxc_l_tmp_enum_payload_0_owner_n525 }, .hxc_target = hxc_l_tmp_load_result_n1624 };
                        struct hxc_caxecraft_domain_CharacterDamageResult hxc_l_tmp_instance_call_result_n1632 = hxc_caxecraft_domain_GameSession_damageCharacter(hxc_l_tmp_load_result_n1623, hxc_l_tmp_instance_call_argument_0_owner_n526);
                        hxc_l_tmp_conditional_result_n524 = (struct hxc_optional_caxecraft_domain_CharacterDamageResult){ .hxc_has_value = true, .hxc_value = hxc_l_tmp_instance_call_result_n1632 };
                        hxc_record_d86f2bdc_destroy(&hxc_l_tmp_instance_call_argument_0_owner_n526);
                      }
                      struct hxc_optional_caxecraft_domain_CharacterDamageResult hxc_l_damage = hxc_l_tmp_conditional_result_n524;
                      struct hxc_optional_caxecraft_domain_CharacterDamageResult hxc_l_tmp_load_result_n1635 = hxc_l_damage;
                      bool hxc_l_tmp_short_circuit_result_n527 = !hxc_l_tmp_load_result_n1635.hxc_has_value;
                      if (!!hxc_l_tmp_load_result_n1635.hxc_has_value)
                      {
                        struct hxc_optional_caxecraft_domain_CharacterDamageResult hxc_l_tmp_load_result_n1636 = hxc_l_damage;
                        if (!hxc_l_tmp_load_result_n1636.hxc_has_value)
                        {
                          abort();
                        }
                        hxc_l_tmp_short_circuit_result_n527 = !hxc_l_tmp_load_result_n1636.hxc_value.hxc_resolved;
                      }
                      if (hxc_l_tmp_short_circuit_result_n527)
                      {
                        struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n1640 = hxc_l_levelProblems;
                        hxc_l_tmp_static_call_argument_1_owner_n528 = (struct hxc_caxecraft_app_LevelProblem){ .hxc_tag = hxc_caxecraft_app_LevelProblem_RulesBusy };
                        struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_borrow_result_n1642 = hxc_l_tmp_static_call_argument_1_owner_n528;
                        hxc_string hxc_l_tmp_load_result_n1643 = hxc_l_levelLabel;
                        hxc_l_gc_roots[542] = (const void *)hxc_l_uiCatalog;
                        hxc_caxecraft_app_CaxecraftApp_showLevelProblem(hxc_l_tmp_load_result_n1640, hxc_l_tmp_static_call_argument_1_borrow_result_n1642, hxc_l_tmp_load_result_n1643, hxc_l_uiCatalog);
                        hxc_enum_d1b7194a_destroy(&hxc_l_tmp_static_call_argument_1_owner_n528);
                      }
                      else
                      {
                        struct hxc_optional_caxecraft_domain_CharacterDamageResult hxc_l_tmp_load_result_n1645 = hxc_l_damage;
                        if (!hxc_l_tmp_load_result_n1645.hxc_has_value)
                        {
                          abort();
                        }
                        if (hxc_l_tmp_load_result_n1645.hxc_value.hxc_damageApplied > 0)
                        {
                          hxc_l_strikeHitFrames = 16;
                        }
                      }
                      hxc_optional_455d283d_destroy(&hxc_l_swordItem);
                    }
                    hxc_array_d2712f07_element_destroy(NULL, &hxc_l_tmp_array_element_owner_n521);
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
              int32_t hxc_l_tmp_call_result_n1649 = hxc_caxecraft_gameplay_SwordCombat_strikeDecision(hxc_l_swordStrike);
              struct hxc_caxecraft_gameplay_SwordCombatState hxc_l_tmp_call_result_n1651 = hxc_caxecraft_gameplay_SwordCombat_after(hxc_l_tmp_call_result_n1649, hxc_l_swordCombat);
              hxc_l_swordCombat = hxc_l_tmp_call_result_n1651;
              hxc_l_swordQueued = false;
              if (hxc_array_ref_release(hxc_l_tmp_static_call_argument_3_owner_n518) != HXC_STATUS_OK)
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
          if (hxc_array_ref_release(hxc_l_g1_hdf0896097797) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_record_e2727b0d_destroy(&hxc_l_gameTick);
          hxc_record_db16878f_destroy(&hxc_l_tmp_instance_call_argument_0_owner_n436);
        }
        struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1653 = hxc_l_session;
        hxc_l_gc_roots[470] = (const void *)hxc_l_tmp_load_result_n1653;
        if (hxc_l_tmp_load_result_n1653 == NULL)
        {
          abort();
        }
        struct hxc_caxecraft_domain_CharacterBody hxc_l_tmp_record_field_load_result_n1655 = hxc_l_character.hxc_body;
        double hxc_l_tmp_load_result_n1656 = hxc_l_lookX;
        double hxc_l_tmp_load_result_n1657 = hxc_l_lookY;
        struct hxc_caxecraft_domain_PlayerCameraView hxc_l_tmp_instance_call_result_n1659 = hxc_caxecraft_domain_GameSession_playerCamera(hxc_l_tmp_load_result_n1653, hxc_caxecraft_domain_PlayerCameraMode_FirstPerson, hxc_l_tmp_record_field_load_result_n1655, hxc_l_tmp_load_result_n1656, hxc_l_tmp_load_result_n1657, hxc_l_lookZ);
        struct hxc_caxecraft_domain_PlayerCameraView hxc_l_interactionView = hxc_l_tmp_instance_call_result_n1659;
        hxc_l_gc_roots[471] = (const void *)hxc_l_session;
        size_t hxc_l_tmp_length_n1662;
        const uint8_t *hxc_l_tmp_instance_call_result_n1661 = hxc_caxecraft_domain_GameSession_worldView(hxc_l_session, &hxc_l_tmp_length_n1662);
        double hxc_l_tmp_record_field_load_result_n1663 = hxc_l_interactionView.hxc_interactionOriginX;
        double hxc_l_tmp_record_field_load_result_n1664 = hxc_l_interactionView.hxc_interactionOriginY;
        double hxc_l_tmp_record_field_load_result_n1665 = hxc_l_interactionView.hxc_interactionOriginZ;
        double hxc_l_tmp_record_field_load_result_n1666 = hxc_l_interactionView.hxc_interactionDirectionX;
        double hxc_l_tmp_record_field_load_result_n1667 = hxc_l_interactionView.hxc_interactionDirectionY;
        struct hxc_caxecraft_domain_RaycastHit hxc_l_tmp_call_result_n1669 = hxc_caxecraft_domain_VoxelRaycast_trace(hxc_l_tmp_instance_call_result_n1661, hxc_l_tmp_length_n1662, hxc_l_tmp_record_field_load_result_n1663, hxc_l_tmp_record_field_load_result_n1664, hxc_l_tmp_record_field_load_result_n1665, hxc_l_tmp_record_field_load_result_n1666, hxc_l_tmp_record_field_load_result_n1667, hxc_l_interactionView.hxc_interactionDirectionZ, 7.0);
        struct hxc_caxecraft_domain_RaycastHit hxc_l_hit = hxc_l_tmp_call_result_n1669;
        bool hxc_l_tmp_call_result_n1671 = hxc_caxecraft_app_AppScreen_capturesPointer(hxc_l_screen);
        bool hxc_l_tmp_short_circuit_result_n531 = hxc_l_tmp_call_result_n1671;
        if (hxc_l_tmp_call_result_n1671)
        {
          hxc_l_tmp_short_circuit_result_n531 = !hxc_l_conversation.hxc_has_value;
        }
        bool hxc_l_tmp_short_circuit_load_result_n1673 = hxc_l_tmp_short_circuit_result_n531;
        bool hxc_l_tmp_short_circuit_result_n532 = hxc_l_tmp_short_circuit_load_result_n1673;
        if (hxc_l_tmp_short_circuit_load_result_n1673)
        {
          hxc_l_tmp_short_circuit_result_n532 = !hxc_l_conversationOwnedInput;
        }
        bool hxc_l_tmp_short_circuit_load_result_n1675 = hxc_l_tmp_short_circuit_result_n532;
        bool hxc_l_tmp_short_circuit_result_n533 = hxc_l_tmp_short_circuit_load_result_n1675;
        if (hxc_l_tmp_short_circuit_load_result_n1675)
        {
          hxc_l_tmp_short_circuit_result_n533 = !hxc_l_recapturedThisFrame;
        }
        bool hxc_l_tmp_short_circuit_load_result_n1677 = hxc_l_tmp_short_circuit_result_n533;
        bool hxc_l_tmp_short_circuit_result_n534 = hxc_l_tmp_short_circuit_load_result_n1677;
        if (hxc_l_tmp_short_circuit_load_result_n1677)
        {
          hxc_l_tmp_short_circuit_result_n534 = hxc_l_primaryPressed;
        }
        if (hxc_l_tmp_short_circuit_result_n534)
        {
          if (hxc_l_character.hxc_vitals.hxc_health > 0)
          {
            if (hxc_l_selectedMode == 1)
            {
              enum hxc_caxecraft_gameplay_ItemUse hxc_l_tmp_call_result_n1683 = hxc_caxecraft_gameplay_Inventory_selectedUse(hxc_l_inventory);
              bool hxc_l_tmp_short_circuit_result_n535 = hxc_l_tmp_call_result_n1683 != hxc_caxecraft_gameplay_ItemUse_MeleeSword;
              if (hxc_l_tmp_call_result_n1683 != hxc_caxecraft_gameplay_ItemUse_MeleeSword)
              {
                hxc_l_tmp_short_circuit_result_n535 = hxc_l_hit.hxc_hit;
              }
              bool hxc_l_tmp_short_circuit_load_result_n1686 = hxc_l_tmp_short_circuit_result_n535;
              bool hxc_l_tmp_short_circuit_result_n536 = hxc_l_tmp_short_circuit_load_result_n1686;
              if (hxc_l_tmp_short_circuit_load_result_n1686)
              {
                struct hxc_caxecraft_domain_AquaticState hxc_l_tmp_record_field_load_result_n1687 = hxc_l_character.hxc_aquatic;
                bool hxc_l_tmp_call_result_n1689 = hxc_caxecraft_domain_Aquatics_canMine(hxc_l_tmp_record_field_load_result_n1687, hxc_l_character.hxc_aquaticProfile);
                hxc_l_tmp_short_circuit_result_n536 = hxc_l_tmp_call_result_n1689;
              }
              if (hxc_l_tmp_short_circuit_result_n536)
              {
                int32_t hxc_l_tmp_record_field_load_result_n1691 = hxc_l_hit.hxc_cellX;
                int32_t hxc_l_tmp_record_field_load_result_n1692 = hxc_l_hit.hxc_cellY;
                struct hxc_caxecraft_scenario_VoxelPoint hxc_l_tmp_call_result_n1694 = hxc_caxecraft_domain_World_coord(hxc_l_tmp_record_field_load_result_n1691, hxc_l_tmp_record_field_load_result_n1692, hxc_l_hit.hxc_cellZ);
                struct hxc_caxecraft_scenario_VoxelPoint hxc_l_minedCoordinate = hxc_l_tmp_call_result_n1694;
                struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n1695 = hxc_l_contentRegistry;
                hxc_l_gc_roots[543] = (const void *)hxc_l_tmp_load_result_n1695;
                if (hxc_l_tmp_load_result_n1695 == NULL)
                {
                  abort();
                }
                struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1696 = hxc_l_session;
                hxc_l_gc_roots[544] = (const void *)hxc_l_tmp_load_result_n1696;
                if (hxc_l_tmp_load_result_n1696 == NULL)
                {
                  abort();
                }
                size_t hxc_l_tmp_length_n1698;
                const uint8_t *hxc_l_tmp_instance_call_result_n1697 = hxc_caxecraft_domain_GameSession_worldView(hxc_l_tmp_load_result_n1696, &hxc_l_tmp_length_n1698);
                enum hxc_caxecraft_domain_BlockKind hxc_l_tmp_call_result_n1700 = hxc_caxecraft_domain_WorldRead_query(hxc_l_tmp_instance_call_result_n1697, hxc_l_tmp_length_n1698, hxc_l_minedCoordinate);
                struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_tmp_instance_call_result_n1701 = hxc_caxecraft_content_RuntimeContentRegistry_itemDroppedByBlock(hxc_l_tmp_load_result_n1695, hxc_l_tmp_call_result_n1700);
                hxc_l_minedItem = hxc_l_tmp_instance_call_result_n1701;
                struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1702 = hxc_l_session;
                hxc_l_gc_roots[545] = (const void *)hxc_l_tmp_load_result_n1702;
                struct hxc_caxecraft_scenario_VoxelPoint hxc_l_tmp_load_result_n1703 = hxc_l_minedCoordinate;
                struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_load_result_n1704 = hxc_l_inventory;
                struct hxc_caxecraft_gameplay_MiningResult hxc_l_tmp_instance_call_result_n1706 = hxc_caxecraft_domain_GameSession_mineTerrain(hxc_l_tmp_load_result_n1702, hxc_l_tmp_load_result_n1703, hxc_l_tmp_load_result_n1704, hxc_l_minedItem);
                hxc_l_mining = hxc_l_tmp_instance_call_result_n1706;
                struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owner_n540 = hxc_l_mining.hxc_inventory;
                if (hxc_record_87f21908_retain(&hxc_l_tmp_record_assignment_replacement_owner_n540) != HXC_STATUS_OK)
                {
                  abort();
                }
                struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owned_load_result_n1708 = hxc_l_tmp_record_assignment_replacement_owner_n540;
                hxc_record_87f21908_destroy(&hxc_l_inventory);
                hxc_l_inventory = hxc_l_tmp_record_assignment_replacement_owned_load_result_n1708;
                if (hxc_l_mining.hxc_outcome == 2)
                {
                  if (hxc_l_self == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_app_TerrainRenderer *hxc_l_tmp_owned_class_field_address_n1710 = &(*hxc_l_self).hxc_terrainRenderer;
                  struct hxc_caxecraft_app_TerrainChunkCache *hxc_l_tmp_owned_class_field_address_n1711 = &(*hxc_l_tmp_owned_class_field_address_n1710).hxc_cache;
                  hxc_caxecraft_app_TerrainChunkCache_invalidate(hxc_l_tmp_owned_class_field_address_n1711, hxc_l_minedCoordinate);
                  struct hxc_caxecraft_audio_GameAudio *hxc_l_tmp_load_result_n1713 = hxc_l_audio;
                  hxc_l_gc_roots[546] = (const void *)hxc_l_tmp_load_result_n1713;
                  if (hxc_l_tmp_load_result_n1713 == NULL)
                  {
                    abort();
                  }
                  hxc_caxecraft_audio_GameAudio_play(hxc_l_tmp_load_result_n1713, (hxc_string){ (const uint8_t *)"mine", 4, true, NULL });
                }
                if (hxc_l_mining.hxc_outcome == 1)
                {
                  hxc_l_inventoryFullReason = 2;
                  hxc_l_inventoryFullFrames = 90;
                }
                if (hxc_l_mining.hxc_outcome == 3)
                {
                  struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n1716 = hxc_l_levelProblems;
                  hxc_l_tmp_static_call_argument_1_owner_n541 = (struct hxc_caxecraft_app_LevelProblem){ .hxc_tag = hxc_caxecraft_app_LevelProblem_RulesBusy };
                  struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_borrow_result_n1718 = hxc_l_tmp_static_call_argument_1_owner_n541;
                  hxc_string hxc_l_tmp_load_result_n1719 = hxc_l_levelLabel;
                  hxc_l_gc_roots[547] = (const void *)hxc_l_uiCatalog;
                  hxc_caxecraft_app_CaxecraftApp_showLevelProblem(hxc_l_tmp_load_result_n1716, hxc_l_tmp_static_call_argument_1_borrow_result_n1718, hxc_l_tmp_load_result_n1719, hxc_l_uiCatalog);
                  hxc_enum_d1b7194a_destroy(&hxc_l_tmp_static_call_argument_1_owner_n541);
                }
                hxc_record_7e1579c7_destroy(&hxc_l_mining);
                hxc_optional_455d283d_destroy(&hxc_l_minedItem);
              }
            }
            else
            {
              if (hxc_l_hit.hxc_hit)
              {
                int32_t hxc_l_tmp_record_field_load_result_n1722 = hxc_l_hit.hxc_cellX;
                int32_t hxc_l_tmp_record_field_load_result_n1723 = hxc_l_hit.hxc_cellY;
                struct hxc_caxecraft_scenario_VoxelPoint hxc_l_tmp_call_result_n1725 = hxc_caxecraft_domain_World_coord(hxc_l_tmp_record_field_load_result_n1722, hxc_l_tmp_record_field_load_result_n1723, hxc_l_hit.hxc_cellZ);
                struct hxc_caxecraft_scenario_VoxelPoint hxc_l_removedCoordinate = hxc_l_tmp_call_result_n1725;
                struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1726 = hxc_l_session;
                hxc_l_gc_roots[548] = (const void *)hxc_l_tmp_load_result_n1726;
                if (hxc_l_tmp_load_result_n1726 == NULL)
                {
                  abort();
                }
                bool hxc_l_tmp_instance_call_result_n1728 = hxc_caxecraft_domain_GameSession_removeTerrain(hxc_l_tmp_load_result_n1726, hxc_l_removedCoordinate);
                bool hxc_l_removed = hxc_l_tmp_instance_call_result_n1728;
                if (hxc_l_removed)
                {
                  if (hxc_l_self == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_app_TerrainRenderer *hxc_l_tmp_owned_class_field_address_n1730 = &(*hxc_l_self).hxc_terrainRenderer;
                  struct hxc_caxecraft_app_TerrainChunkCache *hxc_l_tmp_owned_class_field_address_n1731 = &(*hxc_l_tmp_owned_class_field_address_n1730).hxc_cache;
                  hxc_caxecraft_app_TerrainChunkCache_invalidate(hxc_l_tmp_owned_class_field_address_n1731, hxc_l_removedCoordinate);
                  struct hxc_caxecraft_audio_GameAudio *hxc_l_tmp_load_result_n1733 = hxc_l_audio;
                  hxc_l_gc_roots[549] = (const void *)hxc_l_tmp_load_result_n1733;
                  if (hxc_l_tmp_load_result_n1733 == NULL)
                  {
                    abort();
                  }
                  hxc_caxecraft_audio_GameAudio_play(hxc_l_tmp_load_result_n1733, (hxc_string){ (const uint8_t *)"mine", 4, true, NULL });
                }
                else
                {
                  struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1734 = hxc_l_session;
                  hxc_l_gc_roots[550] = (const void *)hxc_l_tmp_load_result_n1734;
                  if (hxc_l_tmp_load_result_n1734 == NULL)
                  {
                    abort();
                  }
                  bool hxc_l_tmp_instance_call_result_n1737 = hxc_caxecraft_domain_GameSession_rulesHaveRoomForBlockChange(hxc_l_tmp_load_result_n1734, hxc_l_removedCoordinate, hxc_caxecraft_domain_BlockKind_Air, (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL });
                  if (!hxc_l_tmp_instance_call_result_n1737)
                  {
                    struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n1738 = hxc_l_levelProblems;
                    hxc_l_tmp_static_call_argument_1_owner_n544 = (struct hxc_caxecraft_app_LevelProblem){ .hxc_tag = hxc_caxecraft_app_LevelProblem_RulesBusy };
                    struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_borrow_result_n1740 = hxc_l_tmp_static_call_argument_1_owner_n544;
                    hxc_string hxc_l_tmp_load_result_n1741 = hxc_l_levelLabel;
                    hxc_l_gc_roots[551] = (const void *)hxc_l_uiCatalog;
                    hxc_caxecraft_app_CaxecraftApp_showLevelProblem(hxc_l_tmp_load_result_n1738, hxc_l_tmp_static_call_argument_1_borrow_result_n1740, hxc_l_tmp_load_result_n1741, hxc_l_uiCatalog);
                    hxc_enum_d1b7194a_destroy(&hxc_l_tmp_static_call_argument_1_owner_n544);
                  }
                }
              }
            }
          }
        }
        bool hxc_l_tmp_call_result_n1744 = hxc_caxecraft_app_AppScreen_capturesPointer(hxc_l_screen);
        bool hxc_l_tmp_short_circuit_result_n545 = hxc_l_tmp_call_result_n1744;
        if (hxc_l_tmp_call_result_n1744)
        {
          hxc_l_tmp_short_circuit_result_n545 = !hxc_l_conversation.hxc_has_value;
        }
        bool hxc_l_tmp_short_circuit_load_result_n1746 = hxc_l_tmp_short_circuit_result_n545;
        bool hxc_l_tmp_short_circuit_result_n546 = hxc_l_tmp_short_circuit_load_result_n1746;
        if (hxc_l_tmp_short_circuit_load_result_n1746)
        {
          hxc_l_tmp_short_circuit_result_n546 = !hxc_l_conversationOwnedInput;
        }
        bool hxc_l_tmp_short_circuit_load_result_n1748 = hxc_l_tmp_short_circuit_result_n546;
        bool hxc_l_tmp_short_circuit_result_n547 = hxc_l_tmp_short_circuit_load_result_n1748;
        if (hxc_l_tmp_short_circuit_load_result_n1748)
        {
          hxc_l_tmp_short_circuit_result_n547 = hxc_l_secondaryPressed;
        }
        if (hxc_l_tmp_short_circuit_result_n547)
        {
          if (hxc_l_character.hxc_vitals.hxc_health > 0)
          {
            struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_tmp_call_result_n1753 = hxc_caxecraft_gameplay_Inventory_selectedItem(hxc_l_inventory);
            hxc_l_selectedItem = hxc_l_tmp_call_result_n1753;
            struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_tmp_load_result_n1754 = hxc_l_selectedItem;
            hxc_string hxc_l_tmp_conditional_managed_result_n550 = { 0 };
            if (!hxc_l_tmp_load_result_n1754.hxc_has_value)
            {
              hxc_l_tmp_conditional_managed_result_n550 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
              if (hxc_string_retain(hxc_l_tmp_conditional_managed_result_n550) != HXC_STATUS_OK)
              {
                abort();
              }
            }
            else
            {
              struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_tmp_load_result_n1755 = hxc_l_selectedItem;
              if (!hxc_l_tmp_load_result_n1755.hxc_has_value)
              {
                abort();
              }
              hxc_l_tmp_conditional_managed_result_n550 = hxc_l_tmp_load_result_n1755.hxc_value.hxc_id;
              if (hxc_string_retain(hxc_l_tmp_conditional_managed_result_n550) != HXC_STATUS_OK)
              {
                abort();
              }
            }
            hxc_string hxc_l_tmp_conditional_managed_move_result_n1758 = hxc_l_tmp_conditional_managed_result_n550;
            hxc_l_selectedItemType = hxc_l_tmp_conditional_managed_move_result_n1758;
            struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1759 = hxc_l_session;
            hxc_l_gc_roots[552] = (const void *)hxc_l_tmp_load_result_n1759;
            if (hxc_l_tmp_load_result_n1759 == NULL)
            {
              abort();
            }
            struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_load_result_n1760 = hxc_l_inventory;
            struct hxc_caxecraft_domain_LocalRecoveryResult hxc_l_tmp_instance_call_result_n1762 = hxc_caxecraft_domain_GameSession_useSelectedRecovery(hxc_l_tmp_load_result_n1759, hxc_l_tmp_load_result_n1760, hxc_l_selectedItemType);
            hxc_l_recovery = hxc_l_tmp_instance_call_result_n1762;
            hxc_l_character = hxc_l_recovery.hxc_character;
            if (!hxc_l_recovery.hxc_resolved)
            {
              struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n1765 = hxc_l_levelProblems;
              hxc_l_tmp_static_call_argument_1_owner_n552 = (struct hxc_caxecraft_app_LevelProblem){ .hxc_tag = hxc_caxecraft_app_LevelProblem_RulesBusy };
              struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_borrow_result_n1767 = hxc_l_tmp_static_call_argument_1_owner_n552;
              hxc_string hxc_l_tmp_load_result_n1768 = hxc_l_levelLabel;
              hxc_l_gc_roots[553] = (const void *)hxc_l_uiCatalog;
              hxc_caxecraft_app_CaxecraftApp_showLevelProblem(hxc_l_tmp_load_result_n1765, hxc_l_tmp_static_call_argument_1_borrow_result_n1767, hxc_l_tmp_load_result_n1768, hxc_l_uiCatalog);
              hxc_enum_d1b7194a_destroy(&hxc_l_tmp_static_call_argument_1_owner_n552);
            }
            else
            {
              if (hxc_l_recovery.hxc_decision != 0)
              {
                hxc_l_recoveryFeedback = hxc_l_recovery.hxc_decision;
                hxc_l_recoveryFeedbackFrames = 90;
                struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owner_n553 = hxc_l_recovery.hxc_inventory;
                if (hxc_record_87f21908_retain(&hxc_l_tmp_record_assignment_replacement_owner_n553) != HXC_STATUS_OK)
                {
                  abort();
                }
                struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owned_load_result_n1773 = hxc_l_tmp_record_assignment_replacement_owner_n553;
                hxc_record_87f21908_destroy(&hxc_l_inventory);
                hxc_l_inventory = hxc_l_tmp_record_assignment_replacement_owned_load_result_n1773;
              }
              else
              {
                if (hxc_l_hit.hxc_hit)
                {
                  int32_t hxc_l_tmp_record_field_load_result_n1775 = hxc_l_hit.hxc_previousX;
                  int32_t hxc_l_tmp_record_field_load_result_n1776 = hxc_l_hit.hxc_previousY;
                  struct hxc_caxecraft_scenario_VoxelPoint hxc_l_tmp_call_result_n1778 = hxc_caxecraft_domain_World_coord(hxc_l_tmp_record_field_load_result_n1775, hxc_l_tmp_record_field_load_result_n1776, hxc_l_hit.hxc_previousZ);
                  struct hxc_caxecraft_scenario_VoxelPoint hxc_l_placement = hxc_l_tmp_call_result_n1778;
                  enum hxc_caxecraft_domain_BlockKind hxc_l_tmp_call_result_n1780 = hxc_caxecraft_gameplay_Inventory_selectedBlock(hxc_l_inventory);
                  enum hxc_caxecraft_domain_BlockKind hxc_l_selectedBlock = hxc_l_tmp_call_result_n1780;
                  struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_load_result_n1781 = hxc_l_inventory;
                  int32_t hxc_l_tmp_call_result_n1783 = hxc_caxecraft_gameplay_Inventory_countAt(hxc_l_tmp_load_result_n1781, hxc_l_inventory.hxc_selected);
                  bool hxc_l_hasItem = hxc_l_tmp_call_result_n1783 > 0;
                  int32_t hxc_l_tmp_load_result_n1784 = hxc_l_selectedMode;
                  hxc_string hxc_l_tmp_conditional_managed_result_n558 = { 0 };
                  if (hxc_l_tmp_load_result_n1784 == 1)
                  {
                    hxc_l_tmp_conditional_managed_result_n558 = hxc_l_selectedItemType;
                    if (hxc_string_retain(hxc_l_tmp_conditional_managed_result_n558) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                  }
                  else
                  {
                    hxc_l_tmp_conditional_managed_result_n558 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                    if (hxc_string_retain(hxc_l_tmp_conditional_managed_result_n558) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                  }
                  hxc_string hxc_l_tmp_conditional_managed_move_result_n1786 = hxc_l_tmp_conditional_managed_result_n558;
                  hxc_l_placementItemType = hxc_l_tmp_conditional_managed_move_result_n1786;
                  bool hxc_l_tmp_load_result_n1787 = hxc_l_hasItem;
                  bool hxc_l_tmp_short_circuit_result_n559 = !hxc_l_tmp_load_result_n1787;
                  if (!!hxc_l_tmp_load_result_n1787)
                  {
                    bool hxc_l_tmp_call_result_n1789 = hxc_caxecraft_domain_World_isPlaceable(hxc_l_selectedBlock);
                    hxc_l_tmp_short_circuit_result_n559 = !hxc_l_tmp_call_result_n1789;
                  }
                  bool hxc_l_tmp_short_circuit_load_result_n1790 = hxc_l_tmp_short_circuit_result_n559;
                  bool hxc_l_tmp_short_circuit_result_n560 = hxc_l_tmp_short_circuit_load_result_n1790;
                  if (!hxc_l_tmp_short_circuit_load_result_n1790)
                  {
                    struct hxc_caxecraft_domain_CharacterBody hxc_l_tmp_record_field_load_result_n1791 = hxc_l_character.hxc_body;
                    bool hxc_l_tmp_call_result_n1793 = hxc_caxecraft_domain_CharacterPhysics_canPlaceAt(hxc_l_tmp_record_field_load_result_n1791, hxc_l_placement);
                    hxc_l_tmp_short_circuit_result_n560 = !hxc_l_tmp_call_result_n1793;
                  }
                  bool hxc_l_tmp_short_circuit_load_result_n1794 = hxc_l_tmp_short_circuit_result_n560;
                  bool hxc_l_tmp_short_circuit_result_n561 = hxc_l_tmp_short_circuit_load_result_n1794;
                  if (!hxc_l_tmp_short_circuit_load_result_n1794)
                  {
                    int32_t hxc_l_tmp_load_result_n1795 = hxc_l_selectedMode;
                    bool hxc_l_tmp_short_circuit_result_n562 = hxc_l_tmp_load_result_n1795 == 1;
                    if (hxc_l_tmp_load_result_n1795 == 1)
                    {
                      bool hxc_l_tmp_string_null_equality_result_n563 = hxc_l_placementItemType.data == NULL;
                      hxc_l_tmp_short_circuit_result_n562 = hxc_l_tmp_string_null_equality_result_n563;
                    }
                    hxc_l_tmp_short_circuit_result_n561 = hxc_l_tmp_short_circuit_result_n562;
                  }
                  bool hxc_l_tmp_short_circuit_load_result_n1799 = hxc_l_tmp_short_circuit_result_n561;
                  bool hxc_l_tmp_short_circuit_result_n564 = hxc_l_tmp_short_circuit_load_result_n1799;
                  if (!hxc_l_tmp_short_circuit_load_result_n1799)
                  {
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1800 = hxc_l_session;
                    hxc_l_gc_roots[554] = (const void *)hxc_l_tmp_load_result_n1800;
                    if (hxc_l_tmp_load_result_n1800 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_scenario_VoxelPoint hxc_l_tmp_load_result_n1801 = hxc_l_placement;
                    enum hxc_caxecraft_domain_BlockKind hxc_l_tmp_load_result_n1802 = hxc_l_selectedBlock;
                    bool hxc_l_tmp_instance_call_result_n1804 = hxc_caxecraft_domain_GameSession_placeTerrain(hxc_l_tmp_load_result_n1800, hxc_l_tmp_load_result_n1801, hxc_l_tmp_load_result_n1802, hxc_l_placementItemType);
                    hxc_l_tmp_short_circuit_result_n564 = !hxc_l_tmp_instance_call_result_n1804;
                  }
                  if (hxc_l_tmp_short_circuit_result_n564)
                  {
                    bool hxc_l_tmp_load_result_n1806 = hxc_l_hasItem;
                    bool hxc_l_tmp_short_circuit_result_n565 = hxc_l_tmp_load_result_n1806;
                    if (hxc_l_tmp_load_result_n1806)
                    {
                      struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1807 = hxc_l_session;
                      hxc_l_gc_roots[556] = (const void *)hxc_l_tmp_load_result_n1807;
                      if (hxc_l_tmp_load_result_n1807 == NULL)
                      {
                        abort();
                      }
                      struct hxc_caxecraft_scenario_VoxelPoint hxc_l_tmp_load_result_n1808 = hxc_l_placement;
                      enum hxc_caxecraft_domain_BlockKind hxc_l_tmp_load_result_n1809 = hxc_l_selectedBlock;
                      bool hxc_l_tmp_instance_call_result_n1811 = hxc_caxecraft_domain_GameSession_rulesHaveRoomForBlockChange(hxc_l_tmp_load_result_n1807, hxc_l_tmp_load_result_n1808, hxc_l_tmp_load_result_n1809, hxc_l_placementItemType);
                      hxc_l_tmp_short_circuit_result_n565 = !hxc_l_tmp_instance_call_result_n1811;
                    }
                    if (hxc_l_tmp_short_circuit_result_n565)
                    {
                      struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n1813 = hxc_l_levelProblems;
                      hxc_l_tmp_static_call_argument_1_owner_n566 = (struct hxc_caxecraft_app_LevelProblem){ .hxc_tag = hxc_caxecraft_app_LevelProblem_RulesBusy };
                      struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_borrow_result_n1815 = hxc_l_tmp_static_call_argument_1_owner_n566;
                      hxc_string hxc_l_tmp_load_result_n1816 = hxc_l_levelLabel;
                      hxc_l_gc_roots[557] = (const void *)hxc_l_uiCatalog;
                      hxc_caxecraft_app_CaxecraftApp_showLevelProblem(hxc_l_tmp_load_result_n1813, hxc_l_tmp_static_call_argument_1_borrow_result_n1815, hxc_l_tmp_load_result_n1816, hxc_l_uiCatalog);
                      hxc_enum_d1b7194a_destroy(&hxc_l_tmp_static_call_argument_1_owner_n566);
                    }
                    else
                    {
                      hxc_l_placementBlockedFrames = 60;
                    }
                  }
                  else
                  {
                    if (hxc_l_self == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_app_TerrainRenderer *hxc_l_tmp_owned_class_field_address_n1818 = &(*hxc_l_self).hxc_terrainRenderer;
                    struct hxc_caxecraft_app_TerrainChunkCache *hxc_l_tmp_owned_class_field_address_n1819 = &(*hxc_l_tmp_owned_class_field_address_n1818).hxc_cache;
                    hxc_caxecraft_app_TerrainChunkCache_invalidate(hxc_l_tmp_owned_class_field_address_n1819, hxc_l_placement);
                    struct hxc_caxecraft_audio_GameAudio *hxc_l_tmp_load_result_n1821 = hxc_l_audio;
                    hxc_l_gc_roots[555] = (const void *)hxc_l_tmp_load_result_n1821;
                    if (hxc_l_tmp_load_result_n1821 == NULL)
                    {
                      abort();
                    }
                    hxc_caxecraft_audio_GameAudio_play(hxc_l_tmp_load_result_n1821, (hxc_string){ (const uint8_t *)"place", 5, true, NULL });
                    if (hxc_l_selectedMode == 1)
                    {
                      struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_call_result_n1824 = hxc_caxecraft_gameplay_Inventory_consumeSelected(hxc_l_inventory);
                      hxc_record_87f21908_destroy(&hxc_l_inventory);
                      hxc_l_inventory = hxc_l_tmp_call_result_n1824;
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
        bool hxc_l_tmp_call_result_n1828 = hxc_caxecraft_app_AppScreen_pausesSimulation(hxc_l_screen);
        if (!hxc_l_tmp_call_result_n1828)
        {
          struct hxc_array_ref *hxc_l_tmp_load_result_n1829 = hxc_l_itemDrops;
          double hxc_l_tmp_record_field_load_result_n1830 = hxc_l_character.hxc_body.hxc_x;
          double hxc_l_tmp_record_field_load_result_n1831 = hxc_l_character.hxc_body.hxc_y;
          bool hxc_l_tmp_call_result_n1833 = hxc_caxecraft_gameplay_ItemDrop_anyInRange(hxc_l_tmp_load_result_n1829, hxc_l_tmp_record_field_load_result_n1830, hxc_l_tmp_record_field_load_result_n1831, hxc_l_character.hxc_body.hxc_z);
          if (hxc_l_tmp_call_result_n1833)
          {
            struct hxc_array_ref *hxc_l_tmp_load_result_n1834 = hxc_l_itemDrops;
            struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_load_result_n1835 = hxc_l_inventory;
            double hxc_l_tmp_record_field_load_result_n1836 = hxc_l_character.hxc_body.hxc_x;
            double hxc_l_tmp_record_field_load_result_n1837 = hxc_l_character.hxc_body.hxc_y;
            struct hxc_caxecraft_gameplay_DropCollection hxc_l_tmp_call_result_n1839 = hxc_caxecraft_gameplay_ItemDrop_collectInRange(hxc_l_tmp_load_result_n1834, hxc_l_tmp_load_result_n1835, hxc_l_tmp_record_field_load_result_n1836, hxc_l_tmp_record_field_load_result_n1837, hxc_l_character.hxc_body.hxc_z);
            hxc_l_collection = hxc_l_tmp_call_result_n1839;
            struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owner_n568 = hxc_l_collection.hxc_inventory;
            if (hxc_record_87f21908_retain(&hxc_l_tmp_record_assignment_replacement_owner_n568) != HXC_STATUS_OK)
            {
              abort();
            }
            struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owned_load_result_n1841 = hxc_l_tmp_record_assignment_replacement_owner_n568;
            hxc_record_87f21908_destroy(&hxc_l_inventory);
            hxc_l_inventory = hxc_l_tmp_record_assignment_replacement_owned_load_result_n1841;
            struct hxc_array_ref *hxc_l_tmp_array_local_assignment_replacement_owner_n569 = hxc_l_collection.hxc_remaining;
            if (hxc_array_ref_retain(hxc_l_tmp_array_local_assignment_replacement_owner_n569) != HXC_STATUS_OK)
            {
              abort();
            }
            struct hxc_array_ref *hxc_l_tmp_array_local_assignment_replacement_owned_load_result_n1843 = hxc_l_tmp_array_local_assignment_replacement_owner_n569;
            if (hxc_array_ref_release(hxc_l_itemDrops) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_itemDrops = hxc_l_tmp_array_local_assignment_replacement_owned_load_result_n1843;
            if (hxc_l_collection.hxc_collected > 0)
            {
              struct hxc_caxecraft_audio_GameAudio *hxc_l_tmp_load_result_n1845 = hxc_l_audio;
              hxc_l_gc_roots[558] = (const void *)hxc_l_tmp_load_result_n1845;
              if (hxc_l_tmp_load_result_n1845 == NULL)
              {
                abort();
              }
              hxc_caxecraft_audio_GameAudio_play(hxc_l_tmp_load_result_n1845, (hxc_string){ (const uint8_t *)"pick-up", 7, true, NULL });
            }
            if (hxc_l_collection.hxc_healingCollected > 0)
            {
              hxc_l_pickupAmount = hxc_l_collection.hxc_healingCollected;
              hxc_l_pickupFrames = 90;
            }
            if (hxc_l_collection.hxc_refused != 0)
            {
              hxc_l_inventoryFullReason = hxc_l_collection.hxc_refused;
              hxc_l_inventoryFullFrames = 90;
            }
            hxc_record_b8a35c99_destroy(&hxc_l_collection);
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
        struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1863 = hxc_l_session;
        hxc_l_gc_roots[559] = (const void *)hxc_l_tmp_load_result_n1863;
        if (hxc_l_tmp_load_result_n1863 == NULL)
        {
          abort();
        }
        struct hxc_caxecraft_domain_GameView hxc_l_tmp_instance_call_result_n1864 = hxc_caxecraft_domain_GameSession_view(hxc_l_tmp_load_result_n1863);
        hxc_l_committedView = hxc_l_tmp_instance_call_result_n1864;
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
        struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1868 = hxc_l_session;
        hxc_l_gc_roots[560] = (const void *)hxc_l_tmp_load_result_n1868;
        hxc_l_gc_roots[561] = (const void *)hxc_l_levelView_h13a3dcf678d7;
        struct hxc_caxecraft_app_AvailableInteractionTarget hxc_l_tmp_call_result_n1870 = hxc_caxecraft_app_AvailableInteraction_nearestAvailableInteraction(hxc_l_tmp_load_result_n1868, hxc_l_levelView_h13a3dcf678d7);
        hxc_l_tmp_static_call_argument_0_owner_n572 = hxc_l_tmp_call_result_n1870;
        enum hxc_caxecraft_app_InteractionPrompt hxc_l_tmp_call_result_n1872 = hxc_caxecraft_app_AvailableInteraction_promptForAvailableInteraction(hxc_l_tmp_static_call_argument_0_owner_n572);
        hxc_l_availableInteractionPrompt = hxc_l_tmp_call_result_n1872;
        struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1873 = hxc_l_session;
        hxc_l_gc_roots[562] = (const void *)hxc_l_tmp_load_result_n1873;
        if (hxc_l_tmp_load_result_n1873 == NULL)
        {
          abort();
        }
        struct hxc_array_ref *hxc_l_tmp_instance_call_result_n1874 = hxc_caxecraft_domain_GameSession_actorControllerStateSnapshots(hxc_l_tmp_load_result_n1873);
        hxc_l_presentationActorPhases = hxc_l_tmp_instance_call_result_n1874;
        struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1875 = hxc_l_session;
        hxc_l_gc_roots[563] = (const void *)hxc_l_tmp_load_result_n1875;
        struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1876 = hxc_l_levelView_h13a3dcf678d7;
        hxc_l_gc_roots[564] = (const void *)hxc_l_tmp_load_result_n1876;
        struct hxc_array_ref *hxc_l_tmp_call_result_n1878 = hxc_caxecraft_app_EnemyRoster_observeEnemies(hxc_l_tmp_load_result_n1875, hxc_l_tmp_load_result_n1876, hxc_l_presentationActorPhases);
        hxc_l_presentationEnemies = hxc_l_tmp_call_result_n1878;
        struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1879 = hxc_l_session;
        hxc_l_gc_roots[565] = (const void *)hxc_l_tmp_load_result_n1879;
        struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1880 = hxc_l_levelView_h13a3dcf678d7;
        hxc_l_gc_roots[566] = (const void *)hxc_l_tmp_load_result_n1880;
        bool hxc_l_tmp_call_result_n1882 = hxc_caxecraft_app_CaxecraftApp_dialogueActorsAreValid(hxc_l_tmp_load_result_n1879, hxc_l_tmp_load_result_n1880, hxc_l_presentationActorPhases);
        bool hxc_l_tmp_short_circuit_result_n575 = !hxc_l_tmp_call_result_n1882;
        if (!!hxc_l_tmp_call_result_n1882)
        {
          bool hxc_l_tmp_array_reference_equality_result_n576 = hxc_l_presentationEnemies == NULL;
          hxc_l_tmp_short_circuit_result_n575 = hxc_l_tmp_array_reference_equality_result_n576;
        }
        if (hxc_l_tmp_short_circuit_result_n575)
        {
          hxc_l_levelFault = true;
        }
        bool hxc_l_tmp_array_reference_equality_result_n577 = hxc_l_presentationEnemies == NULL;
        bool hxc_l_tmp_array_reference_equality_result_result_n1887 = hxc_l_tmp_array_reference_equality_result_n577;
        struct hxc_array_ref *hxc_l_tmp_conditional_managed_result_n578 = { 0 };
        if (hxc_l_tmp_array_reference_equality_result_result_n1887)
        {
          struct hxc_array_ref *hxc_l_tmp_array_create_result_n1888 = NULL;
          if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(struct hxc_caxecraft_app_EnemyObservation), _Alignof(struct hxc_caxecraft_app_EnemyObservation), NULL, hxc_array_d2712f07_element_copy, hxc_array_d2712f07_element_assign, hxc_array_d2712f07_element_destroy }, &hxc_l_tmp_array_create_result_n1888) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_l_tmp_conditional_managed_result_n578 = hxc_l_tmp_array_create_result_n1888;
        }
        else
        {
          hxc_l_tmp_conditional_managed_result_n578 = hxc_l_presentationEnemies;
          if (hxc_array_ref_retain(hxc_l_tmp_conditional_managed_result_n578) != HXC_STATUS_OK)
          {
            abort();
          }
        }
        struct hxc_array_ref *hxc_l_tmp_conditional_managed_move_result_n1890 = hxc_l_tmp_conditional_managed_result_n578;
        if (hxc_array_ref_release(hxc_l_enemies) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_enemies = hxc_l_tmp_conditional_managed_move_result_n1890;
        struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1891 = hxc_l_session;
        hxc_l_gc_roots[567] = (const void *)hxc_l_tmp_load_result_n1891;
        hxc_l_gc_roots[568] = (const void *)hxc_l_levelView_h13a3dcf678d7;
        struct hxc_array_ref *hxc_l_tmp_call_result_n1893 = hxc_caxecraft_app_CaxecraftApp_dialogueActorSnapshots(hxc_l_tmp_load_result_n1891, hxc_l_levelView_h13a3dcf678d7);
        hxc_l_dialogueActors = hxc_l_tmp_call_result_n1893;
        int32_t hxc_l_completedTicks = hxc_l_committedView.hxc_completedTicks;
        if (hxc_l_resetMotionThisFrame)
        {
          struct hxc_caxecraft_app_MotionHistory hxc_l_tmp_call_result_n1897 = hxc_caxecraft_app_MotionInterpolation_start(hxc_l_character.hxc_body);
          hxc_l_motionHistory = hxc_l_tmp_call_result_n1897;
        }
        struct hxc_caxecraft_app_MotionHistory hxc_l_tmp_load_result_n1898 = hxc_l_motionHistory;
        struct hxc_caxecraft_domain_CompanionPoint hxc_l_tmp_call_result_n1900 = hxc_caxecraft_app_MotionInterpolation_sample(hxc_l_tmp_load_result_n1898, hxc_l_accumulator, 0.05);
        struct hxc_caxecraft_domain_CompanionPoint hxc_l_renderPosition = hxc_l_tmp_call_result_n1900;
        double hxc_l_tmp_record_field_load_result_n1901 = hxc_l_renderPosition.hxc_x;
        double hxc_l_tmp_record_field_load_result_n1902 = hxc_l_renderPosition.hxc_y;
        struct hxc_caxecraft_domain_CharacterBody hxc_l_tmp_call_result_n1904 = hxc_caxecraft_domain_CharacterPhysics_body(hxc_l_tmp_record_field_load_result_n1901, hxc_l_tmp_record_field_load_result_n1902, hxc_l_renderPosition.hxc_z);
        struct hxc_caxecraft_domain_CharacterBody hxc_l_presentationBody = hxc_l_tmp_call_result_n1904;
        struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1905 = hxc_l_session;
        hxc_l_gc_roots[569] = (const void *)hxc_l_tmp_load_result_n1905;
        if (hxc_l_tmp_load_result_n1905 == NULL)
        {
          abort();
        }
        enum hxc_caxecraft_domain_PlayerCameraMode hxc_l_tmp_load_result_n1906 = hxc_l_cameraMode;
        struct hxc_caxecraft_domain_CharacterBody hxc_l_tmp_load_result_n1907 = hxc_l_presentationBody;
        double hxc_l_tmp_load_result_n1908 = hxc_l_lookX;
        double hxc_l_tmp_load_result_n1909 = hxc_l_lookY;
        struct hxc_caxecraft_domain_PlayerCameraView hxc_l_tmp_instance_call_result_n1911 = hxc_caxecraft_domain_GameSession_playerCamera(hxc_l_tmp_load_result_n1905, hxc_l_tmp_load_result_n1906, hxc_l_tmp_load_result_n1907, hxc_l_tmp_load_result_n1908, hxc_l_tmp_load_result_n1909, hxc_l_lookZ);
        struct hxc_caxecraft_domain_PlayerCameraView hxc_l_cameraView = hxc_l_tmp_instance_call_result_n1911;
        double hxc_l_eyeX = hxc_l_cameraView.hxc_positionX;
        double hxc_l_eyeY = hxc_l_cameraView.hxc_positionY;
        double hxc_l_eyeZ = hxc_l_cameraView.hxc_positionZ;
        double hxc_l_tmp_load_result_n1915 = hxc_l_eyeX;
        double hxc_l_tmp_load_result_n1916 = hxc_l_eyeY;
        struct Vector3 hxc_l_this1_hbbaf1a01451b = (struct Vector3){ .x = (float)hxc_l_tmp_load_result_n1915, .y = (float)hxc_l_tmp_load_result_n1916, .z = (float)hxc_l_eyeZ };
        double hxc_l_y_hb3c81d88f20f = hxc_l_cameraView.hxc_targetY;
        double hxc_l_z_h112486dae6aa = hxc_l_cameraView.hxc_targetZ;
        struct Vector3 hxc_l_tmp_load_result_n1921 = hxc_l_this1_hbbaf1a01451b;
        double hxc_l_tmp_record_field_load_result_n1922 = hxc_l_cameraView.hxc_targetX;
        double hxc_l_tmp_load_result_n1923 = hxc_l_y_hb3c81d88f20f;
        struct Camera3D hxc_l_camera = (struct Camera3D){ .position = hxc_l_tmp_load_result_n1921, .target = (struct Vector3){ .x = (float)hxc_l_tmp_record_field_load_result_n1922, .y = (float)hxc_l_tmp_load_result_n1923, .z = (float)hxc_l_z_h112486dae6aa }, .up = (struct Vector3){ .x = (float)0.0, .y = (float)1.0, .z = (float)0.0 }, .fovy = (float)70.0, .projection = 0 };
        BeginDrawing();
        if (hxc_l_onTitle)
        {
          hxc_string hxc_l_locale1_h85fc90f947c2 = { 0 };
          switch (hxc_l_locale) {
            case 0:
              {
                hxc_l_locale1_h85fc90f947c2 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                if (hxc_string_retain(hxc_l_locale1_h85fc90f947c2) != HXC_STATUS_OK)
                {
                  abort();
                }
                break;
              }
            case 1:
              {
                hxc_l_locale1_h85fc90f947c2 = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                if (hxc_string_retain(hxc_l_locale1_h85fc90f947c2) != HXC_STATUS_OK)
                {
                  abort();
                }
                break;
              }
            default:
              {
                hxc_l_locale1_h85fc90f947c2 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                if (hxc_string_retain(hxc_l_locale1_h85fc90f947c2) != HXC_STATUS_OK)
                {
                  abort();
                }
                break;
              }
          }
          hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n1930 = hxc_l_locale1_h85fc90f947c2;
          hxc_l_tmp_managed_flow_owner_n592 = hxc_l_tmp_managed_flow_carrier_move_result_n1930;
          struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1931 = hxc_l_levelView_h13a3dcf678d7;
          hxc_l_gc_roots[570] = (const void *)hxc_l_tmp_load_result_n1931;
          if (hxc_l_tmp_load_result_n1931 == NULL)
          {
            abort();
          }
          struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n1932 = (*hxc_l_tmp_load_result_n1931).hxc_levelPresentation;
          hxc_l_gc_roots[571] = (const void *)hxc_l_tmp_class_field_load_result_n1932;
          if (hxc_l_tmp_class_field_load_result_n1932 == NULL)
          {
            abort();
          }
          hxc_string hxc_l_tmp_instance_call_result_n1934 = hxc_caxecraft_content_RuntimeLevelPresentation_message(hxc_l_tmp_class_field_load_result_n1932, (hxc_string){ (const uint8_t *)"adventure_tagline", 17, true, NULL }, hxc_l_tmp_managed_flow_owner_n592);
          hxc_l_adventureTagline = hxc_l_tmp_instance_call_result_n1934;
          int32_t hxc_l_tmp_native_call_result_n1935 = GetScreenWidth();
          int32_t hxc_l_width_h2e7140c9dc4e = (int32_t)hxc_l_tmp_native_call_result_n1935;
          int32_t hxc_l_tmp_native_call_result_n1936 = GetScreenHeight();
          int32_t hxc_l_height_hab458542ab02 = (int32_t)hxc_l_tmp_native_call_result_n1936;
          if (hxc_l_titleTextureReady)
          {
            struct Color hxc_l_this1_h0d048e743a34 = (struct Color){ .r = 255, .g = 255, .b = 255, .a = 255 };
            struct Texture hxc_l_tmp_load_result_n1939 = hxc_l_titleTexture;
            double hxc_l_imageAspect = hxc_f64_divide_zero_safe((double)(int32_t)hxc_l_tmp_load_result_n1939.width, (double)(int32_t)hxc_l_titleTexture.height);
            int32_t hxc_l_tmp_load_result_n1943 = hxc_l_width_h2e7140c9dc4e;
            double hxc_l_screenAspect = hxc_f64_divide_zero_safe((double)hxc_l_tmp_load_result_n1943, (double)hxc_l_height_hab458542ab02);
            double hxc_l_sourceX = 0.0;
            double hxc_l_sourceY = 0.0;
            double hxc_l_sourceWidth = (double)(int32_t)hxc_l_titleTexture.width;
            double hxc_l_sourceHeight = (double)(int32_t)hxc_l_titleTexture.height;
            double hxc_l_tmp_load_result_n1949 = hxc_l_screenAspect;
            if (hxc_l_tmp_load_result_n1949 > hxc_l_imageAspect)
            {
              struct Texture hxc_l_tmp_load_result_n1951 = hxc_l_titleTexture;
              hxc_l_sourceHeight = hxc_f64_divide_zero_safe((double)(int32_t)hxc_l_tmp_load_result_n1951.width, hxc_l_screenAspect);
              struct Texture hxc_l_tmp_load_result_n1954 = hxc_l_titleTexture;
              hxc_l_sourceY = ((double)(int32_t)hxc_l_tmp_load_result_n1954.height - hxc_l_sourceHeight) * 0.5;
            }
            else
            {
              struct Texture hxc_l_tmp_load_result_n1957 = hxc_l_titleTexture;
              hxc_l_sourceWidth = (double)(int32_t)hxc_l_tmp_load_result_n1957.height * hxc_l_screenAspect;
              struct Texture hxc_l_tmp_load_result_n1960 = hxc_l_titleTexture;
              hxc_l_sourceX = ((double)(int32_t)hxc_l_tmp_load_result_n1960.width - hxc_l_sourceWidth) * 0.5;
            }
            struct Texture hxc_l_tmp_load_result_n1963 = hxc_l_titleTexture;
            double hxc_l_tmp_load_result_n1964 = hxc_l_sourceX;
            double hxc_l_tmp_load_result_n1965 = hxc_l_sourceY;
            double hxc_l_tmp_load_result_n1966 = hxc_l_sourceWidth;
            double hxc_l_tmp_load_result_n1967 = hxc_l_sourceHeight;
            int32_t hxc_l_tmp_load_result_n1969 = hxc_l_width_h2e7140c9dc4e;
            int32_t hxc_l_tmp_load_result_n1970 = hxc_l_height_hab458542ab02;
            DrawTexturePro(hxc_l_tmp_load_result_n1963, (struct Rectangle){ .x = (float)hxc_l_tmp_load_result_n1964, .y = (float)hxc_l_tmp_load_result_n1965, .width = (float)hxc_l_tmp_load_result_n1966, .height = (float)hxc_l_tmp_load_result_n1967 }, (struct Rectangle){ .x = (float)0.0, .y = (float)0.0, .width = (float)((double)hxc_l_tmp_load_result_n1969 + 0.0), .height = (float)((double)hxc_l_tmp_load_result_n1970 + 0.0) }, (struct Vector2){ .x = (float)0.0, .y = (float)0.0 }, (float)0.0, hxc_l_this1_h0d048e743a34);
          }
          else
          {
            ClearBackground((struct Color){ .r = 126, .g = 190, .b = 201, .a = 255 });
          }
          struct Color hxc_l_this1_h3d5f6d3e3e00 = (struct Color){ .r = 4, .g = 14, .b = 23, .a = 132 };
          int32_t hxc_l_tmp_load_result_n1976 = hxc_l_width_h2e7140c9dc4e;
          int32_t hxc_l_tmp_load_result_n1977 = hxc_l_height_hab458542ab02;
          DrawRectangle((int32_t)0, (int32_t)0, (int32_t)hxc_l_tmp_load_result_n1976, (int32_t)hxc_l_tmp_load_result_n1977, hxc_l_this1_h3d5f6d3e3e00);
          if (hxc_l_wordmarkTextureReady)
          {
            int32_t hxc_l_centerX = hxc_l_width_h2e7140c9dc4e / 2;
            int32_t hxc_l_tmp_call_result_n1982 = hxc_caxecraft_app_TitleMenu_wordmarkHeight(hxc_l_height_hab458542ab02);
            int32_t hxc_l_maximumHeight = hxc_l_tmp_call_result_n1982;
            struct Color hxc_l_this1_hdc1b9dfa60c6 = (struct Color){ .r = 255, .g = 255, .b = 255, .a = 255 };
            double hxc_l_scale = hxc_f64_divide_zero_safe((double)560, (double)(int32_t)hxc_l_wordmarkTexture.width);
            int32_t hxc_l_tmp_load_result_n1986 = hxc_l_maximumHeight;
            double hxc_l_heightScale = hxc_f64_divide_zero_safe((double)hxc_l_tmp_load_result_n1986, (double)(int32_t)hxc_l_wordmarkTexture.height);
            double hxc_l_tmp_load_result_n1989 = hxc_l_heightScale;
            if (hxc_l_tmp_load_result_n1989 < hxc_l_scale)
            {
              hxc_l_scale = hxc_l_heightScale;
            }
            struct Texture hxc_l_tmp_load_result_n1992 = hxc_l_wordmarkTexture;
            double hxc_l_width_hf60a1c8ec54f = (double)(int32_t)hxc_l_tmp_load_result_n1992.width * hxc_l_scale;
            struct Texture hxc_l_tmp_load_result_n1995 = hxc_l_wordmarkTexture;
            double hxc_l_height_hb5093d3bce05 = (double)(int32_t)hxc_l_tmp_load_result_n1995.height * hxc_l_scale;
            double hxc_l_width1 = (double)(int32_t)hxc_l_wordmarkTexture.width + 0.0;
            double hxc_l_height1 = (double)(int32_t)hxc_l_wordmarkTexture.height + 0.0;
            struct Texture hxc_l_tmp_load_result_n2002 = hxc_l_wordmarkTexture;
            double hxc_l_tmp_load_result_n2003 = hxc_l_width1;
            double hxc_l_tmp_load_result_n2004 = hxc_l_height1;
            int32_t hxc_l_tmp_load_result_n2006 = hxc_l_centerX;
            double hxc_l_tmp_load_result_n2007 = hxc_l_width_hf60a1c8ec54f;
            double hxc_l_tmp_load_result_n2008 = hxc_l_width_hf60a1c8ec54f;
            double hxc_l_tmp_load_result_n2009 = hxc_l_height_hb5093d3bce05;
            DrawTexturePro(hxc_l_tmp_load_result_n2002, (struct Rectangle){ .x = (float)0.0, .y = (float)0.0, .width = (float)hxc_l_tmp_load_result_n2003, .height = (float)hxc_l_tmp_load_result_n2004 }, (struct Rectangle){ .x = (float)((double)hxc_l_tmp_load_result_n2006 - hxc_l_tmp_load_result_n2007 * 0.5), .y = (float)28.0, .width = (float)hxc_l_tmp_load_result_n2008, .height = (float)hxc_l_tmp_load_result_n2009 }, (struct Vector2){ .x = (float)0.0, .y = (float)0.0 }, (float)0.0, hxc_l_this1_hdc1b9dfa60c6);
          }
          else
          {
            int32_t hxc_l_x = hxc_i32_subtract_wrapping(hxc_l_width_h2e7140c9dc4e / 2, 92);
            struct Color hxc_l_this1_he768bf474614 = (struct Color){ .r = 242, .g = 249, .b = 245, .a = 255 };
            struct hxc_caxecraft_app_UiText *hxc_l_tmp_load_result_n2015 = hxc_l_ui;
            hxc_l_gc_roots[572] = (const void *)hxc_l_tmp_load_result_n2015;
            if (hxc_l_tmp_load_result_n2015 == NULL)
            {
              abort();
            }
            struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n2016 = hxc_l_uiCatalog;
            hxc_l_gc_roots[573] = (const void *)hxc_l_tmp_load_result_n2016;
            if (hxc_l_tmp_load_result_n2016 == NULL)
            {
              abort();
            }
            hxc_string hxc_l_tmp_instance_call_result_n2018 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_tmp_load_result_n2016, hxc_l_locale, (hxc_string){ (const uint8_t *)"title_fallback", 14, true, NULL });
            hxc_l_tmp_instance_call_argument_0_owner_n615 = hxc_l_tmp_instance_call_result_n2018;
            hxc_string hxc_l_tmp_instance_call_argument_0_borrow_result_n2019 = hxc_l_tmp_instance_call_argument_0_owner_n615;
            int32_t hxc_l_tmp_load_result_n2020 = hxc_l_x;
            hxc_caxecraft_app_UiText_draw(hxc_l_tmp_load_result_n2015, hxc_l_tmp_instance_call_argument_0_borrow_result_n2019, hxc_l_tmp_load_result_n2020, 52, 34, hxc_l_this1_he768bf474614);
            if (hxc_string_release(&hxc_l_tmp_instance_call_argument_0_owner_n615) != HXC_STATUS_OK)
            {
              abort();
            }
          }
          hxc_l_gc_roots[574] = (const void *)hxc_l_ui;
          struct hxc_caxecraft_app_UiText *hxc_l_tmp_static_call_argument_0_n616 = hxc_l_ui;
          int32_t hxc_l_tmp_static_call_argument_1_n617 = hxc_l_width_h2e7140c9dc4e;
          int32_t hxc_l_tmp_static_call_argument_2_n618 = hxc_i32_subtract_wrapping(hxc_l_height_hab458542ab02, 293);
          int32_t hxc_l_tmp_static_call_argument_3_n619 = 0;
          struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n2025 = hxc_l_uiCatalog;
          hxc_l_gc_roots[575] = (const void *)hxc_l_tmp_load_result_n2025;
          if (hxc_l_tmp_load_result_n2025 == NULL)
          {
            abort();
          }
          hxc_string hxc_l_tmp_instance_call_result_n2027 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_tmp_load_result_n2025, hxc_l_locale, (hxc_string){ (const uint8_t *)"menu_creative", 13, true, NULL });
          hxc_l_tmp_static_call_argument_4_owner_n620 = hxc_l_tmp_instance_call_result_n2027;
          hxc_string hxc_l_tmp_static_call_argument_4_n621 = hxc_l_tmp_static_call_argument_4_owner_n620;
          bool hxc_l_tmp_load_result_n2029 = hxc_l_myWorldsHighlighted;
          bool hxc_l_tmp_short_circuit_result_n622 = !hxc_l_tmp_load_result_n2029;
          if (!hxc_l_tmp_load_result_n2029)
          {
            hxc_l_tmp_short_circuit_result_n622 = hxc_l_selectedMode == 0;
          }
          bool hxc_l_tmp_short_circuit_load_result_n2031 = hxc_l_tmp_short_circuit_result_n622;
          struct hxc_caxecraft_app_UiText *hxc_l_tmp_static_call_argument_0_load_result_n2032 = hxc_l_tmp_static_call_argument_0_n616;
          hxc_l_gc_roots[576] = (const void *)hxc_l_tmp_static_call_argument_0_load_result_n2032;
          int32_t hxc_l_tmp_static_call_argument_1_load_result_n2033 = hxc_l_tmp_static_call_argument_1_n617;
          int32_t hxc_l_tmp_static_call_argument_2_load_result_n2034 = hxc_l_tmp_static_call_argument_2_n618;
          int32_t hxc_l_tmp_static_call_argument_3_load_result_n2035 = hxc_l_tmp_static_call_argument_3_n619;
          hxc_caxecraft_app_ChoiceButtons_drawChoiceButton(hxc_l_tmp_static_call_argument_0_load_result_n2032, hxc_l_tmp_static_call_argument_1_load_result_n2033, hxc_l_tmp_static_call_argument_2_load_result_n2034, hxc_l_tmp_static_call_argument_3_load_result_n2035, hxc_l_tmp_static_call_argument_4_n621, hxc_l_tmp_short_circuit_load_result_n2031, true);
          hxc_l_gc_roots[577] = (const void *)hxc_l_ui;
          struct hxc_caxecraft_app_UiText *hxc_l_tmp_static_call_argument_0_n623 = hxc_l_ui;
          int32_t hxc_l_tmp_static_call_argument_1_n624 = hxc_l_width_h2e7140c9dc4e;
          int32_t hxc_l_tmp_static_call_argument_2_n625 = hxc_i32_subtract_wrapping(hxc_l_height_hab458542ab02, 293);
          int32_t hxc_l_tmp_static_call_argument_3_n626 = 1;
          struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n2040 = hxc_l_uiCatalog;
          hxc_l_gc_roots[578] = (const void *)hxc_l_tmp_load_result_n2040;
          if (hxc_l_tmp_load_result_n2040 == NULL)
          {
            abort();
          }
          hxc_string hxc_l_tmp_instance_call_result_n2042 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_tmp_load_result_n2040, hxc_l_locale, (hxc_string){ (const uint8_t *)"menu_adventure", 14, true, NULL });
          hxc_l_tmp_static_call_argument_4_owner_n627 = hxc_l_tmp_instance_call_result_n2042;
          hxc_string hxc_l_tmp_static_call_argument_4_n628 = hxc_l_tmp_static_call_argument_4_owner_n627;
          bool hxc_l_tmp_load_result_n2044 = hxc_l_myWorldsHighlighted;
          bool hxc_l_tmp_short_circuit_result_n629 = !hxc_l_tmp_load_result_n2044;
          if (!hxc_l_tmp_load_result_n2044)
          {
            hxc_l_tmp_short_circuit_result_n629 = hxc_l_selectedMode == 1;
          }
          bool hxc_l_tmp_short_circuit_load_result_n2046 = hxc_l_tmp_short_circuit_result_n629;
          struct hxc_caxecraft_app_UiText *hxc_l_tmp_static_call_argument_0_load_result_n2047 = hxc_l_tmp_static_call_argument_0_n623;
          hxc_l_gc_roots[579] = (const void *)hxc_l_tmp_static_call_argument_0_load_result_n2047;
          int32_t hxc_l_tmp_static_call_argument_1_load_result_n2048 = hxc_l_tmp_static_call_argument_1_n624;
          int32_t hxc_l_tmp_static_call_argument_2_load_result_n2049 = hxc_l_tmp_static_call_argument_2_n625;
          int32_t hxc_l_tmp_static_call_argument_3_load_result_n2050 = hxc_l_tmp_static_call_argument_3_n626;
          hxc_caxecraft_app_ChoiceButtons_drawChoiceButton(hxc_l_tmp_static_call_argument_0_load_result_n2047, hxc_l_tmp_static_call_argument_1_load_result_n2048, hxc_l_tmp_static_call_argument_2_load_result_n2049, hxc_l_tmp_static_call_argument_3_load_result_n2050, hxc_l_tmp_static_call_argument_4_n628, hxc_l_tmp_short_circuit_load_result_n2046, true);
          struct hxc_caxecraft_app_UiText *hxc_l_tmp_load_result_n2052 = hxc_l_ui;
          hxc_l_gc_roots[580] = (const void *)hxc_l_tmp_load_result_n2052;
          int32_t hxc_l_tmp_load_result_n2053 = hxc_l_width_h2e7140c9dc4e;
          int32_t hxc_l_tmp_load_result_n2054 = hxc_l_height_hab458542ab02;
          struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n2055 = hxc_l_uiCatalog;
          hxc_l_gc_roots[581] = (const void *)hxc_l_tmp_load_result_n2055;
          if (hxc_l_tmp_load_result_n2055 == NULL)
          {
            abort();
          }
          hxc_string hxc_l_tmp_instance_call_result_n2057 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_tmp_load_result_n2055, hxc_l_locale, (hxc_string){ (const uint8_t *)"menu_editor", 11, true, NULL });
          hxc_l_tmp_static_call_argument_4_owner_n630 = hxc_l_tmp_instance_call_result_n2057;
          hxc_string hxc_l_tmp_static_call_argument_4_borrow_result_n2058 = hxc_l_tmp_static_call_argument_4_owner_n630;
          hxc_caxecraft_app_ChoiceButtons_drawChoiceButton(hxc_l_tmp_load_result_n2052, hxc_l_tmp_load_result_n2053, hxc_i32_subtract_wrapping(hxc_l_tmp_load_result_n2054, 293), 2, hxc_l_tmp_static_call_argument_4_borrow_result_n2058, hxc_l_myWorldsHighlighted, true);
          struct hxc_caxecraft_app_UiText *hxc_l_tmp_load_result_n2060 = hxc_l_ui;
          hxc_l_gc_roots[582] = (const void *)hxc_l_tmp_load_result_n2060;
          if (hxc_l_tmp_load_result_n2060 == NULL)
          {
            abort();
          }
          struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n2061 = hxc_l_uiCatalog;
          hxc_l_gc_roots[583] = (const void *)hxc_l_tmp_load_result_n2061;
          int32_t hxc_l_tmp_load_result_n2062 = hxc_l_locale;
          hxc_string hxc_l_tmp_call_result_n2064 = hxc_caxecraft_input_ControlPrompts_menuInstructionsMessage(hxc_l_promptDevice);
          hxc_l_tmp_instance_call_argument_1_owner_n631 = hxc_l_tmp_call_result_n2064;
          hxc_string hxc_l_tmp_instance_call_result_n2066 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_tmp_load_result_n2061, hxc_l_tmp_load_result_n2062, hxc_l_tmp_instance_call_argument_1_owner_n631);
          hxc_l_tmp_instance_call_argument_0_owner_n632 = hxc_l_tmp_instance_call_result_n2066;
          hxc_string hxc_l_tmp_instance_call_argument_0_borrow_result_n2067 = hxc_l_tmp_instance_call_argument_0_owner_n632;
          int32_t hxc_l_tmp_load_result_n2068 = hxc_l_width_h2e7140c9dc4e;
          hxc_caxecraft_app_UiText_drawCentered(hxc_l_tmp_load_result_n2060, hxc_l_tmp_instance_call_argument_0_borrow_result_n2067, hxc_l_tmp_load_result_n2068 / 2, hxc_i32_subtract_wrapping(hxc_l_height_hab458542ab02, 76), 16, (struct Color){ .r = 229, .g = 241, .b = 235, .a = 255 });
          struct hxc_caxecraft_app_UiText *hxc_l_tmp_load_result_n2071 = hxc_l_ui;
          hxc_l_gc_roots[584] = (const void *)hxc_l_tmp_load_result_n2071;
          struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n2072 = hxc_l_uiCatalog;
          hxc_l_gc_roots[585] = (const void *)hxc_l_tmp_load_result_n2072;
          int32_t hxc_l_tmp_load_result_n2073 = hxc_l_locale;
          hxc_string hxc_l_tmp_call_result_n2075 = hxc_caxecraft_input_ControlPrompts_controlsMessage(hxc_l_promptDevice);
          hxc_l_tmp_instance_call_argument_1_owner_n633 = hxc_l_tmp_call_result_n2075;
          hxc_string hxc_l_tmp_instance_call_result_n2077 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_tmp_load_result_n2072, hxc_l_tmp_load_result_n2073, hxc_l_tmp_instance_call_argument_1_owner_n633);
          hxc_l_tmp_instance_call_argument_0_owner_n634 = hxc_l_tmp_instance_call_result_n2077;
          hxc_string hxc_l_tmp_instance_call_argument_0_borrow_result_n2078 = hxc_l_tmp_instance_call_argument_0_owner_n634;
          int32_t hxc_l_tmp_load_result_n2079 = hxc_l_width_h2e7140c9dc4e;
          struct hxc_caxecraft_app_HudTextBox hxc_l_tmp_call_result_n2081 = hxc_caxecraft_app_TitleMenu_controlsText(hxc_l_tmp_load_result_n2079, hxc_l_height_hab458542ab02);
          hxc_caxecraft_app_UiText_drawIn(hxc_l_tmp_load_result_n2071, hxc_l_tmp_instance_call_argument_0_borrow_result_n2078, hxc_l_tmp_call_result_n2081, (struct Color){ .r = 142, .g = 210, .b = 205, .a = 255 });
          struct hxc_caxecraft_app_UiText *hxc_l_tmp_load_result_n2083 = hxc_l_ui;
          hxc_l_gc_roots[586] = (const void *)hxc_l_tmp_load_result_n2083;
          struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n2084 = hxc_l_uiCatalog;
          hxc_l_gc_roots[587] = (const void *)hxc_l_tmp_load_result_n2084;
          int32_t hxc_l_tmp_load_result_n2085 = hxc_l_locale;
          hxc_string hxc_l_tmp_call_result_n2087 = hxc_caxecraft_input_ControlPrompts_waterControlsMessage(hxc_l_promptDevice);
          hxc_l_tmp_instance_call_argument_1_owner_n635 = hxc_l_tmp_call_result_n2087;
          hxc_string hxc_l_tmp_instance_call_result_n2089 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_tmp_load_result_n2084, hxc_l_tmp_load_result_n2085, hxc_l_tmp_instance_call_argument_1_owner_n635);
          hxc_l_tmp_instance_call_argument_0_owner_n636 = hxc_l_tmp_instance_call_result_n2089;
          hxc_string hxc_l_tmp_instance_call_argument_0_borrow_result_n2090 = hxc_l_tmp_instance_call_argument_0_owner_n636;
          int32_t hxc_l_tmp_load_result_n2091 = hxc_l_width_h2e7140c9dc4e;
          struct hxc_caxecraft_app_HudTextBox hxc_l_tmp_call_result_n2093 = hxc_caxecraft_app_TitleMenu_waterControlsText(hxc_l_tmp_load_result_n2091, hxc_l_height_hab458542ab02);
          hxc_caxecraft_app_UiText_drawIn(hxc_l_tmp_load_result_n2083, hxc_l_tmp_instance_call_argument_0_borrow_result_n2090, hxc_l_tmp_call_result_n2093, (struct Color){ .r = 142, .g = 210, .b = 205, .a = 255 });
          bool hxc_l_tmp_load_result_n2095 = hxc_l_myWorldsHighlighted;
          bool hxc_l_tmp_short_circuit_result_n637 = !hxc_l_tmp_load_result_n2095;
          if (!hxc_l_tmp_load_result_n2095)
          {
            hxc_l_tmp_short_circuit_result_n637 = hxc_l_selectedMode == 1;
          }
          bool hxc_l_tmp_short_circuit_load_result_n2097 = hxc_l_tmp_short_circuit_result_n637;
          bool hxc_l_tmp_short_circuit_result_n638 = hxc_l_tmp_short_circuit_load_result_n2097;
          if (hxc_l_tmp_short_circuit_load_result_n2097)
          {
            hxc_string hxc_l_tmp_load_result_n2098 = hxc_l_adventureTagline;
            if (hxc_l_tmp_load_result_n2098.data == NULL)
            {
              abort();
            }
            int32_t hxc_l_tmp_string_length_result_n2099;
            if (hxc_string_haxe_length(hxc_l_tmp_load_result_n2098, &hxc_l_tmp_string_length_result_n2099) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_tmp_short_circuit_result_n638 = hxc_l_tmp_string_length_result_n2099 > 0;
          }
          if (hxc_l_tmp_short_circuit_result_n638)
          {
            struct hxc_caxecraft_app_UiText *hxc_l_tmp_load_result_n2101 = hxc_l_ui;
            hxc_l_gc_roots[588] = (const void *)hxc_l_tmp_load_result_n2101;
            if (hxc_l_tmp_load_result_n2101 == NULL)
            {
              abort();
            }
            hxc_string hxc_l_tmp_load_result_n2102 = hxc_l_adventureTagline;
            int32_t hxc_l_tmp_load_result_n2103 = hxc_l_width_h2e7140c9dc4e;
            int32_t hxc_l_tmp_call_result_n2105 = hxc_caxecraft_app_TitleMenu_taglineTop(hxc_l_height_hab458542ab02);
            hxc_caxecraft_app_UiText_drawCentered(hxc_l_tmp_load_result_n2101, hxc_l_tmp_load_result_n2102, hxc_l_tmp_load_result_n2103 / 2, hxc_l_tmp_call_result_n2105, 16, (struct Color){ .r = 255, .g = 205, .b = 91, .a = 255 });
          }
          bool hxc_l_tmp_load_result_n2107 = hxc_l_myWorldsHighlighted;
          bool hxc_l_tmp_short_circuit_result_n639 = !hxc_l_tmp_load_result_n2107;
          if (!hxc_l_tmp_load_result_n2107)
          {
            hxc_l_tmp_short_circuit_result_n639 = hxc_l_selectedMode == 0;
          }
          if (hxc_l_tmp_short_circuit_result_n639)
          {
            struct hxc_caxecraft_app_UiText *hxc_l_tmp_load_result_n2110 = hxc_l_ui;
            hxc_l_gc_roots[589] = (const void *)hxc_l_tmp_load_result_n2110;
            if (hxc_l_tmp_load_result_n2110 == NULL)
            {
              abort();
            }
            struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n2111 = hxc_l_uiCatalog;
            hxc_l_gc_roots[590] = (const void *)hxc_l_tmp_load_result_n2111;
            if (hxc_l_tmp_load_result_n2111 == NULL)
            {
              abort();
            }
            int32_t hxc_l_tmp_load_result_n2112 = hxc_l_locale;
            hxc_string hxc_l_tmp_call_result_n2114 = hxc_caxecraft_input_ControlPrompts_flightControlsMessage(hxc_l_promptDevice);
            hxc_l_tmp_instance_call_argument_1_owner_n640 = hxc_l_tmp_call_result_n2114;
            hxc_string hxc_l_tmp_instance_call_result_n2116 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_tmp_load_result_n2111, hxc_l_tmp_load_result_n2112, hxc_l_tmp_instance_call_argument_1_owner_n640);
            hxc_l_tmp_instance_call_argument_0_owner_n641 = hxc_l_tmp_instance_call_result_n2116;
            hxc_string hxc_l_tmp_instance_call_argument_0_borrow_result_n2117 = hxc_l_tmp_instance_call_argument_0_owner_n641;
            int32_t hxc_l_tmp_load_result_n2118 = hxc_l_width_h2e7140c9dc4e;
            int32_t hxc_l_tmp_call_result_n2120 = hxc_caxecraft_app_TitleMenu_taglineTop(hxc_l_height_hab458542ab02);
            hxc_caxecraft_app_UiText_drawCentered(hxc_l_tmp_load_result_n2110, hxc_l_tmp_instance_call_argument_0_borrow_result_n2117, hxc_l_tmp_load_result_n2118 / 2, hxc_l_tmp_call_result_n2120, 16, (struct Color){ .r = 255, .g = 205, .b = 91, .a = 255 });
            if (hxc_string_release(&hxc_l_tmp_instance_call_argument_0_owner_n641) != HXC_STATUS_OK)
            {
              abort();
            }
            if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n640) != HXC_STATUS_OK)
            {
              abort();
            }
          }
          if (hxc_string_release(&hxc_l_tmp_instance_call_argument_0_owner_n636) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n635) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_instance_call_argument_0_owner_n634) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n633) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_instance_call_argument_0_owner_n632) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n631) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_static_call_argument_4_owner_n630) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_static_call_argument_4_owner_n627) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_static_call_argument_4_owner_n620) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_adventureTagline) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n592) != HXC_STATUS_OK)
          {
            abort();
          }
        }
        else
        {
          if (hxc_l_onCampaignSelect)
          {
            hxc_l_gc_roots[591] = (const void *)hxc_l_campaign;
            struct hxc_caxecraft_content_CampaignManifest *hxc_l_selectedCampaign_h3b9e7128192c = hxc_l_campaign;
            hxc_l_gc_roots[592] = (const void *)hxc_l_selectedCampaign_h3b9e7128192c;
            hxc_l_gc_roots[593] = (const void *)NULL;
            if (hxc_l_selectedCampaign_h3b9e7128192c == NULL)
            {
              enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n2126 = hxc_caxecraft_app_AppScreen_closeCampaignSelection(hxc_l_screen);
              hxc_l_screen = hxc_l_tmp_call_result_n2126;
            }
            else
            {
              hxc_string hxc_l_locale1_h7b4200db34c2 = { 0 };
              switch (hxc_l_locale) {
                case 0:
                  {
                    hxc_l_locale1_h7b4200db34c2 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                    if (hxc_string_retain(hxc_l_locale1_h7b4200db34c2) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    break;
                  }
                case 1:
                  {
                    hxc_l_locale1_h7b4200db34c2 = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                    if (hxc_string_retain(hxc_l_locale1_h7b4200db34c2) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    break;
                  }
                default:
                  {
                    hxc_l_locale1_h7b4200db34c2 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                    if (hxc_string_retain(hxc_l_locale1_h7b4200db34c2) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    break;
                  }
              }
              hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n2128 = hxc_l_locale1_h7b4200db34c2;
              hxc_l_tmp_managed_flow_owner_n644 = hxc_l_tmp_managed_flow_carrier_move_result_n2128;
              struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2129 = hxc_l_levelView_h13a3dcf678d7;
              hxc_l_gc_roots[594] = (const void *)hxc_l_tmp_load_result_n2129;
              if (hxc_l_tmp_load_result_n2129 == NULL)
              {
                abort();
              }
              struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2130 = (*hxc_l_tmp_load_result_n2129).hxc_levelPresentation;
              hxc_l_gc_roots[595] = (const void *)hxc_l_tmp_class_field_load_result_n2130;
              struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_this_h3915287f11ea = hxc_l_tmp_class_field_load_result_n2130;
              struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n2131 = hxc_l_this_h3915287f11ea;
              hxc_l_gc_roots[596] = (const void *)hxc_l_tmp_load_result_n2131;
              if (hxc_l_tmp_load_result_n2131 == NULL)
              {
                abort();
              }
              hxc_l_gc_roots[597] = (const void *)hxc_l_this_h3915287f11ea;
              struct hxc_caxecraft_scenario_ScenarioText hxc_l_tmp_class_field_load_result_n2133 = (*hxc_l_this_h3915287f11ea).hxc_title;
              hxc_string hxc_l_tmp_instance_call_result_n2135 = hxc_caxecraft_content_RuntimeLevelPresentation_resolve(hxc_l_tmp_load_result_n2131, hxc_l_tmp_class_field_load_result_n2133, hxc_l_tmp_managed_flow_owner_n644);
              hxc_l_tmp = hxc_l_tmp_instance_call_result_n2135;
              hxc_string hxc_l_locale1_h99f6fd5186df = { 0 };
              switch (hxc_l_locale) {
                case 0:
                  {
                    hxc_l_locale1_h99f6fd5186df = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                    if (hxc_string_retain(hxc_l_locale1_h99f6fd5186df) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    break;
                  }
                case 1:
                  {
                    hxc_l_locale1_h99f6fd5186df = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                    if (hxc_string_retain(hxc_l_locale1_h99f6fd5186df) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    break;
                  }
                default:
                  {
                    hxc_l_locale1_h99f6fd5186df = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                    if (hxc_string_retain(hxc_l_locale1_h99f6fd5186df) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    break;
                  }
              }
              hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n2137 = hxc_l_locale1_h99f6fd5186df;
              hxc_l_tmp_managed_flow_owner_n648 = hxc_l_tmp_managed_flow_carrier_move_result_n2137;
              struct hxc_caxecraft_app_UiText *hxc_l_tmp_load_result_n2138 = hxc_l_ui;
              hxc_l_gc_roots[598] = (const void *)hxc_l_tmp_load_result_n2138;
              struct Texture hxc_l_tmp_load_result_n2139 = hxc_l_titleTexture;
              bool hxc_l_tmp_load_result_n2140 = hxc_l_titleTextureReady;
              struct Texture hxc_l_tmp_load_result_n2141 = hxc_l_wordmarkTexture;
              bool hxc_l_tmp_load_result_n2142 = hxc_l_wordmarkTextureReady;
              struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n2143 = hxc_l_selectedCampaign_h3b9e7128192c;
              hxc_l_gc_roots[599] = (const void *)hxc_l_tmp_load_result_n2143;
              int32_t hxc_l_tmp_load_result_n2144 = hxc_l_locale;
              struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n2145 = hxc_l_uiCatalog;
              hxc_l_gc_roots[600] = (const void *)hxc_l_tmp_load_result_n2145;
              int32_t hxc_l_tmp_load_result_n2146 = hxc_l_selectedCampaignLevelIndex;
              hxc_string hxc_l_tmp_load_result_n2147 = hxc_l_tmp;
              struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2148 = hxc_l_levelView_h13a3dcf678d7;
              hxc_l_gc_roots[601] = (const void *)hxc_l_tmp_load_result_n2148;
              if (hxc_l_tmp_load_result_n2148 == NULL)
              {
                abort();
              }
              struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2149 = (*hxc_l_tmp_load_result_n2148).hxc_levelPresentation;
              hxc_l_gc_roots[602] = (const void *)hxc_l_tmp_class_field_load_result_n2149;
              if (hxc_l_tmp_class_field_load_result_n2149 == NULL)
              {
                abort();
              }
              hxc_string hxc_l_tmp_instance_call_result_n2151 = hxc_caxecraft_content_RuntimeLevelPresentation_message(hxc_l_tmp_class_field_load_result_n2149, (hxc_string){ (const uint8_t *)"adventure_tagline", 17, true, NULL }, hxc_l_tmp_managed_flow_owner_n648);
              hxc_l_tmp_static_call_argument_10_owner_n649 = hxc_l_tmp_instance_call_result_n2151;
              hxc_string hxc_l_tmp_static_call_argument_10_borrow_result_n2152 = hxc_l_tmp_static_call_argument_10_owner_n649;
              hxc_caxecraft_app_CampaignMenu_draw(hxc_l_tmp_load_result_n2138, hxc_l_tmp_load_result_n2139, hxc_l_tmp_load_result_n2140, hxc_l_tmp_load_result_n2141, hxc_l_tmp_load_result_n2142, hxc_l_tmp_load_result_n2143, hxc_l_tmp_load_result_n2144, hxc_l_tmp_load_result_n2145, hxc_l_tmp_load_result_n2146, hxc_l_tmp_load_result_n2147, hxc_l_tmp_static_call_argument_10_borrow_result_n2152, hxc_l_promptDevice);
              if (hxc_string_release(&hxc_l_tmp_static_call_argument_10_owner_n649) != HXC_STATUS_OK)
              {
                abort();
              }
              if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n648) != HXC_STATUS_OK)
              {
                abort();
              }
              if (hxc_string_release(&hxc_l_tmp) != HXC_STATUS_OK)
              {
                abort();
              }
              if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n644) != HXC_STATUS_OK)
              {
                abort();
              }
            }
            hxc_l_gc_roots[603] = (const void *)hxc_l_ui;
            struct hxc_caxecraft_app_UiText *hxc_l_tmp_static_call_argument_0_n650 = hxc_l_ui;
            int32_t hxc_l_tmp_native_call_result_n2155 = GetScreenWidth();
            int32_t hxc_l_tmp_static_call_argument_0_n651 = (int32_t)hxc_l_tmp_native_call_result_n2155;
            int32_t hxc_l_tmp_native_call_result_n2156 = GetScreenHeight();
            int32_t hxc_l_tmp_static_call_argument_1_n652 = (int32_t)hxc_l_tmp_native_call_result_n2156;
            struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n2157 = hxc_l_selectedCampaign_h3b9e7128192c;
            hxc_l_gc_roots[604] = (const void *)hxc_l_tmp_load_result_n2157;
            hxc_l_gc_roots[605] = (const void *)NULL;
            int32_t hxc_l_tmp_conditional_result_n653 = 0;
            if (hxc_l_tmp_load_result_n2157 == NULL)
            {
              hxc_l_tmp_conditional_result_n653 = 0;
            }
            else
            {
              struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n2158 = hxc_l_selectedCampaign_h3b9e7128192c;
              hxc_l_gc_roots[606] = (const void *)hxc_l_tmp_load_result_n2158;
              if (hxc_l_tmp_load_result_n2158 == NULL)
              {
                abort();
              }
              struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n2159 = (*hxc_l_tmp_load_result_n2158).hxc_admittedLevels;
              hxc_l_gc_roots[607] = (const void *)hxc_l_tmp_class_field_load_result_n2159;
              int32_t hxc_l_tmp_array_length_result_n2160;
              if (hxc_array_ref_length(hxc_l_tmp_class_field_load_result_n2159, &hxc_l_tmp_array_length_result_n2160) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_l_tmp_conditional_result_n653 = hxc_l_tmp_array_length_result_n2160;
            }
            int32_t hxc_l_tmp_conditional_load_result_n2161 = hxc_l_tmp_conditional_result_n653;
            int32_t hxc_l_tmp_static_call_argument_0_load_result_n2162 = hxc_l_tmp_static_call_argument_0_n651;
            struct hxc_caxecraft_app_CampaignMenuLayout hxc_l_tmp_call_result_n2164 = hxc_caxecraft_app_CampaignMenu_campaignMenuLayout(hxc_l_tmp_static_call_argument_0_load_result_n2162, hxc_l_tmp_static_call_argument_1_n652, hxc_l_tmp_conditional_load_result_n2161, 0);
            struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n2166 = hxc_l_levelProblems;
            if (hxc_l_tmp_load_result_n2166 == NULL)
            {
              abort();
            }
            struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n2167 = hxc_l_uiCatalog;
            hxc_l_gc_roots[608] = (const void *)hxc_l_tmp_load_result_n2167;
            hxc_string hxc_l_tmp_instance_call_result_n2170 = hxc_caxecraft_app_LevelProblemBoard_text(hxc_l_tmp_load_result_n2166, hxc_l_tmp_load_result_n2167, hxc_l_locale, hxc_caxecraft_app_LevelProblemReader_AdventurePlayer);
            hxc_l_tmp_static_call_argument_3_owner_n654 = hxc_l_tmp_instance_call_result_n2170;
            hxc_string hxc_l_tmp_static_call_argument_3_borrow_result_n2171 = hxc_l_tmp_static_call_argument_3_owner_n654;
            hxc_l_gc_roots[609] = (const void *)hxc_l_tmp_static_call_argument_0_n650;
            hxc_caxecraft_app_CaxecraftApp_drawLevelProblem(hxc_l_tmp_static_call_argument_0_n650, hxc_l_tmp_call_result_n2164.hxc_problem, 18, hxc_l_tmp_static_call_argument_3_borrow_result_n2171);
            if (hxc_string_release(&hxc_l_tmp_static_call_argument_3_owner_n654) != HXC_STATUS_OK)
            {
              abort();
            }
          }
          else
          {
            if (hxc_l_onLoading)
            {
              struct hxc_caxecraft_app_UiText *hxc_l_tmp_load_result_n2174 = hxc_l_ui;
              hxc_l_gc_roots[610] = (const void *)hxc_l_tmp_load_result_n2174;
              hxc_string hxc_l_tmp_load_result_n2175 = hxc_l_pendingCampaignLabel;
              int32_t hxc_l_tmp_load_result_n2176 = hxc_l_locale;
              hxc_l_gc_roots[611] = (const void *)hxc_l_uiCatalog;
              hxc_caxecraft_app_CaxecraftApp_drawCampaignLoading(hxc_l_tmp_load_result_n2174, hxc_l_tmp_load_result_n2175, hxc_l_tmp_load_result_n2176, hxc_l_uiCatalog);
            }
            else
            {
              if (hxc_l_onMyWorlds)
              {
                hxc_string hxc_l_locale1_hd6fd1cfecb28 = { 0 };
                switch (hxc_l_locale) {
                  case 0:
                    {
                      hxc_l_locale1_hd6fd1cfecb28 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                      if (hxc_string_retain(hxc_l_locale1_hd6fd1cfecb28) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      break;
                    }
                  case 1:
                    {
                      hxc_l_locale1_hd6fd1cfecb28 = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                      if (hxc_string_retain(hxc_l_locale1_hd6fd1cfecb28) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      break;
                    }
                  default:
                    {
                      hxc_l_locale1_hd6fd1cfecb28 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                      if (hxc_string_retain(hxc_l_locale1_hd6fd1cfecb28) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      break;
                    }
                }
                hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n2180 = hxc_l_locale1_hd6fd1cfecb28;
                hxc_l_tmp_managed_flow_owner_n656 = hxc_l_tmp_managed_flow_carrier_move_result_n2180;
                struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2181 = hxc_l_levelView_h13a3dcf678d7;
                hxc_l_gc_roots[612] = (const void *)hxc_l_tmp_load_result_n2181;
                if (hxc_l_tmp_load_result_n2181 == NULL)
                {
                  abort();
                }
                struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2182 = (*hxc_l_tmp_load_result_n2181).hxc_levelPresentation;
                hxc_l_gc_roots[613] = (const void *)hxc_l_tmp_class_field_load_result_n2182;
                struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_this_h594d1a91234c = hxc_l_tmp_class_field_load_result_n2182;
                struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n2183 = hxc_l_this_h594d1a91234c;
                hxc_l_gc_roots[614] = (const void *)hxc_l_tmp_load_result_n2183;
                if (hxc_l_tmp_load_result_n2183 == NULL)
                {
                  abort();
                }
                hxc_l_gc_roots[615] = (const void *)hxc_l_this_h594d1a91234c;
                struct hxc_caxecraft_scenario_ScenarioText hxc_l_tmp_class_field_load_result_n2185 = (*hxc_l_this_h594d1a91234c).hxc_title;
                hxc_string hxc_l_tmp_instance_call_result_n2187 = hxc_caxecraft_content_RuntimeLevelPresentation_resolve(hxc_l_tmp_load_result_n2183, hxc_l_tmp_class_field_load_result_n2185, hxc_l_tmp_managed_flow_owner_n656);
                hxc_l_copiedTitle = hxc_l_tmp_instance_call_result_n2187;
                if (hxc_l_languagePressed)
                {
                  struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n2189 = hxc_l_uiCatalog;
                  hxc_l_gc_roots[616] = (const void *)hxc_l_tmp_load_result_n2189;
                  if (hxc_l_tmp_load_result_n2189 == NULL)
                  {
                    abort();
                  }
                  int32_t hxc_l_tmp_instance_call_result_n2191 = hxc_caxecraft_localization_RuntimeUiCatalog_nextLocale(hxc_l_tmp_load_result_n2189, hxc_l_locale);
                  hxc_l_locale = hxc_l_tmp_instance_call_result_n2191;
                }
                bool hxc_l_tmp_load_result_n2192 = hxc_l_myWorldsAtFrameStart;
                bool hxc_l_tmp_short_circuit_result_n659 = hxc_l_tmp_load_result_n2192;
                if (hxc_l_tmp_load_result_n2192)
                {
                  hxc_l_tmp_short_circuit_result_n659 = hxc_l_focused;
                }
                if (hxc_l_tmp_short_circuit_result_n659)
                {
                  struct hxc_caxecraft_app_MyWorldsScreen *hxc_l_tmp_load_result_n2195 = hxc_l_myWorlds;
                  hxc_l_gc_roots[617] = (const void *)hxc_l_tmp_load_result_n2195;
                  if (hxc_l_tmp_load_result_n2195 == NULL)
                  {
                    abort();
                  }
                  int32_t hxc_l_tmp_instance_call_result_n2196 = hxc_caxecraft_app_MyWorldsScreen_selection(hxc_l_tmp_load_result_n2195);
                  int32_t hxc_l_rowBefore = hxc_l_tmp_instance_call_result_n2196;
                  struct hxc_caxecraft_app_MyWorldsScreen *hxc_l_tmp_load_result_n2197 = hxc_l_myWorlds;
                  hxc_l_gc_roots[618] = (const void *)hxc_l_tmp_load_result_n2197;
                  int32_t hxc_l_tmp_load_result_n2198 = hxc_l_editorNavigationCommand;
                  int32_t hxc_l_tmp_load_result_n2199 = hxc_l_locale;
                  struct hxc_caxecraft_app_MyWorldsAction hxc_l_tmp_instance_call_result_n2201 = hxc_caxecraft_app_MyWorldsScreen_advance(hxc_l_tmp_load_result_n2197, hxc_l_tmp_load_result_n2198, hxc_l_tmp_load_result_n2199, hxc_l_copiedTitle);
                  hxc_l_gc_roots[619] = hxc_l_tmp_instance_call_result_n2201.hxc_tag == hxc_caxecraft_app_MyWorldsAction_EditWorld ? (const void *)hxc_l_tmp_instance_call_result_n2201.hxc_payload.hxc_EditWorld.hxc_editor : NULL;
                  hxc_l_myWorldsActionForFrame = hxc_l_tmp_instance_call_result_n2201;
                  hxc_l_gc_roots[620] = (const void *)hxc_l_myWorlds;
                  int32_t hxc_l_tmp_instance_call_result_n2203 = hxc_caxecraft_app_MyWorldsScreen_selection(hxc_l_myWorlds);
                  if (hxc_l_tmp_instance_call_result_n2203 != hxc_l_rowBefore)
                  {
                    struct hxc_caxecraft_audio_GameAudio *hxc_l_tmp_load_result_n2205 = hxc_l_audio;
                    hxc_l_gc_roots[622] = (const void *)hxc_l_tmp_load_result_n2205;
                    if (hxc_l_tmp_load_result_n2205 == NULL)
                    {
                      abort();
                    }
                    hxc_caxecraft_audio_GameAudio_play(hxc_l_tmp_load_result_n2205, (hxc_string){ (const uint8_t *)"menu", 4, true, NULL });
                  }
                }
                struct hxc_caxecraft_app_MyWorldsScreen *hxc_l_tmp_load_result_n2206 = hxc_l_myWorlds;
                hxc_l_gc_roots[621] = (const void *)hxc_l_tmp_load_result_n2206;
                if (hxc_l_tmp_load_result_n2206 == NULL)
                {
                  abort();
                }
                struct Texture hxc_l_tmp_load_result_n2207 = hxc_l_titleTexture;
                bool hxc_l_tmp_load_result_n2208 = hxc_l_titleTextureReady;
                int32_t hxc_l_tmp_load_result_n2209 = hxc_l_locale;
                hxc_caxecraft_app_MyWorldsScreen_draw(hxc_l_tmp_load_result_n2206, hxc_l_tmp_load_result_n2207, hxc_l_tmp_load_result_n2208, hxc_l_tmp_load_result_n2209, hxc_l_copiedTitle);
                if (hxc_string_release(&hxc_l_copiedTitle) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n656) != HXC_STATUS_OK)
                {
                  abort();
                }
              }
              else
              {
                bool hxc_l_tmp_load_result_n2211 = hxc_l_onEditor;
                bool hxc_l_tmp_short_circuit_result_n661 = hxc_l_tmp_load_result_n2211;
                if (hxc_l_tmp_load_result_n2211)
                {
                  hxc_l_gc_roots[623] = (const void *)hxc_l_editorScreen;
                  hxc_l_gc_roots[624] = (const void *)NULL;
                  hxc_l_tmp_short_circuit_result_n661 = hxc_l_editorScreen != NULL;
                }
                if (hxc_l_tmp_short_circuit_result_n661)
                {
                  struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n2214 = hxc_l_editorScreen;
                  hxc_l_gc_roots[625] = (const void *)hxc_l_tmp_load_result_n2214;
                  if (hxc_l_tmp_load_result_n2214 == NULL)
                  {
                    abort();
                  }
                  int32_t hxc_l_tmp_load_result_n2215 = hxc_l_locale;
                  int32_t hxc_l_tmp_load_result_n2216 = hxc_l_editorNavigationCommand;
                  struct hxc_caxecraft_app_HudResources hxc_l_tmp_load_result_n2217 = hxc_l_hudResources;
                  struct Texture hxc_l_tmp_load_result_n2218 = hxc_l_terrainTexture;
                  bool hxc_l_tmp_load_result_n2219 = hxc_l_terrainTextureReady;
                  struct Texture hxc_l_tmp_load_result_n2220 = hxc_l_adventureTerrainTexture;
                  bool hxc_l_tmp_load_result_n2221 = hxc_l_adventureTerrainTextureReady;
                  hxc_l_gc_roots[626] = (const void *)hxc_l_runtimeTextures;
                  hxc_l_gc_roots[627] = (const void *)(struct hxc_caxecraft_app_EditorRenderResources){ .hxc_adventureTerrainTexture = hxc_l_tmp_load_result_n2220, .hxc_adventureTerrainTextureReady = hxc_l_tmp_load_result_n2221, .hxc_runtimeTextures = hxc_l_runtimeTextures, .hxc_shared = hxc_l_tmp_load_result_n2217, .hxc_terrainTexture = hxc_l_tmp_load_result_n2218, .hxc_terrainTextureReady = hxc_l_tmp_load_result_n2219 }.hxc_runtimeTextures;
                  struct hxc_caxecraft_app_EditorScreenAction hxc_l_tmp_instance_call_result_n2224 = hxc_caxecraft_app_CaxecraftEditorScreen_draw(hxc_l_tmp_load_result_n2214, hxc_l_tmp_load_result_n2215, hxc_l_tmp_load_result_n2216, (struct hxc_caxecraft_app_EditorRenderResources){ .hxc_adventureTerrainTexture = hxc_l_tmp_load_result_n2220, .hxc_adventureTerrainTextureReady = hxc_l_tmp_load_result_n2221, .hxc_runtimeTextures = hxc_l_runtimeTextures, .hxc_shared = hxc_l_tmp_load_result_n2217, .hxc_terrainTexture = hxc_l_tmp_load_result_n2218, .hxc_terrainTextureReady = hxc_l_tmp_load_result_n2219 });
                  hxc_enum_59188943_destroy(&hxc_l_editorActionForFrame);
                  hxc_l_editorActionForFrame = hxc_l_tmp_instance_call_result_n2224;
                }
                else
                {
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2225 = hxc_l_levelView_h13a3dcf678d7;
                  hxc_l_gc_roots[628] = (const void *)hxc_l_tmp_load_result_n2225;
                  if (hxc_l_tmp_load_result_n2225 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2226 = (*hxc_l_tmp_load_result_n2225).hxc_levelPresentation;
                  hxc_l_gc_roots[629] = (const void *)hxc_l_tmp_class_field_load_result_n2226;
                  if (hxc_l_tmp_class_field_load_result_n2226 == NULL)
                  {
                    abort();
                  }
                  bool hxc_l_tmp_class_field_load_result_n2227 = (*hxc_l_tmp_class_field_load_result_n2226).hxc_environmentAuthored;
                  bool hxc_l_hasEnvironment = hxc_l_tmp_class_field_load_result_n2227;
                  struct Color hxc_l_color = { 0 };
                  if (hxc_l_hasEnvironment)
                  {
                    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2229 = hxc_l_levelView_h13a3dcf678d7;
                    hxc_l_gc_roots[630] = (const void *)hxc_l_tmp_load_result_n2229;
                    if (hxc_l_tmp_load_result_n2229 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2230 = (*hxc_l_tmp_load_result_n2229).hxc_levelPresentation;
                    hxc_l_gc_roots[631] = (const void *)hxc_l_tmp_class_field_load_result_n2230;
                    if (hxc_l_tmp_class_field_load_result_n2230 == NULL)
                    {
                      abort();
                    }
                    int32_t hxc_l_tmp_class_field_load_result_n2231 = (*hxc_l_tmp_class_field_load_result_n2230).hxc_environmentSkyRedValue;
                    int32_t hxc_l_r = hxc_l_tmp_class_field_load_result_n2231;
                    hxc_l_gc_roots[632] = (const void *)hxc_l_levelView_h13a3dcf678d7;
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2233 = (*hxc_l_levelView_h13a3dcf678d7).hxc_levelPresentation;
                    hxc_l_gc_roots[633] = (const void *)hxc_l_tmp_class_field_load_result_n2233;
                    if (hxc_l_tmp_class_field_load_result_n2233 == NULL)
                    {
                      abort();
                    }
                    int32_t hxc_l_tmp_class_field_load_result_n2234 = (*hxc_l_tmp_class_field_load_result_n2233).hxc_environmentSkyGreenValue;
                    int32_t hxc_l_g_h1ca65fbf8aa9 = hxc_l_tmp_class_field_load_result_n2234;
                    hxc_l_gc_roots[634] = (const void *)hxc_l_levelView_h13a3dcf678d7;
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2236 = (*hxc_l_levelView_h13a3dcf678d7).hxc_levelPresentation;
                    hxc_l_gc_roots[635] = (const void *)hxc_l_tmp_class_field_load_result_n2236;
                    if (hxc_l_tmp_class_field_load_result_n2236 == NULL)
                    {
                      abort();
                    }
                    int32_t hxc_l_tmp_class_field_load_result_n2237 = (*hxc_l_tmp_class_field_load_result_n2236).hxc_environmentSkyBlueValue;
                    int32_t hxc_l_b = hxc_l_tmp_class_field_load_result_n2237;
                    int32_t hxc_l_a = 255;
                    int32_t hxc_l_tmp_load_result_n2238 = hxc_l_r;
                    int32_t hxc_l_tmp_conditional_result_n669 = 0;
                    if (hxc_l_tmp_load_result_n2238 < 0)
                    {
                      hxc_l_tmp_conditional_result_n669 = 0;
                    }
                    else
                    {
                      int32_t hxc_l_tmp_load_result_n2239 = hxc_l_r;
                      int32_t hxc_l_tmp_conditional_result_n670 = 0;
                      if (hxc_l_tmp_load_result_n2239 > 255)
                      {
                        hxc_l_tmp_conditional_result_n670 = 255;
                      }
                      else
                      {
                        hxc_l_tmp_conditional_result_n670 = hxc_l_r;
                      }
                      hxc_l_tmp_conditional_result_n669 = hxc_l_tmp_conditional_result_n670;
                    }
                    uint8_t hxc_l_red_h426a58342e74 = (uint8_t)hxc_l_tmp_conditional_result_n669;
                    int32_t hxc_l_tmp_load_result_n2243 = hxc_l_g_h1ca65fbf8aa9;
                    int32_t hxc_l_tmp_conditional_result_n672 = 0;
                    if (hxc_l_tmp_load_result_n2243 < 0)
                    {
                      hxc_l_tmp_conditional_result_n672 = 0;
                    }
                    else
                    {
                      int32_t hxc_l_tmp_load_result_n2244 = hxc_l_g_h1ca65fbf8aa9;
                      int32_t hxc_l_tmp_conditional_result_n673 = 0;
                      if (hxc_l_tmp_load_result_n2244 > 255)
                      {
                        hxc_l_tmp_conditional_result_n673 = 255;
                      }
                      else
                      {
                        hxc_l_tmp_conditional_result_n673 = hxc_l_g_h1ca65fbf8aa9;
                      }
                      hxc_l_tmp_conditional_result_n672 = hxc_l_tmp_conditional_result_n673;
                    }
                    uint8_t hxc_l_green_hc97b0d34531a = (uint8_t)hxc_l_tmp_conditional_result_n672;
                    int32_t hxc_l_tmp_load_result_n2248 = hxc_l_b;
                    int32_t hxc_l_tmp_conditional_result_n675 = 0;
                    if (hxc_l_tmp_load_result_n2248 < 0)
                    {
                      hxc_l_tmp_conditional_result_n675 = 0;
                    }
                    else
                    {
                      int32_t hxc_l_tmp_load_result_n2249 = hxc_l_b;
                      int32_t hxc_l_tmp_conditional_result_n676 = 0;
                      if (hxc_l_tmp_load_result_n2249 > 255)
                      {
                        hxc_l_tmp_conditional_result_n676 = 255;
                      }
                      else
                      {
                        hxc_l_tmp_conditional_result_n676 = hxc_l_b;
                      }
                      hxc_l_tmp_conditional_result_n675 = hxc_l_tmp_conditional_result_n676;
                    }
                    uint8_t hxc_l_blue_h4de4a83b0e68 = (uint8_t)hxc_l_tmp_conditional_result_n675;
                    int32_t hxc_l_tmp_load_result_n2253 = hxc_l_a;
                    int32_t hxc_l_tmp_conditional_result_n678 = 0;
                    if (hxc_l_tmp_load_result_n2253 < 0)
                    {
                      hxc_l_tmp_conditional_result_n678 = 0;
                    }
                    else
                    {
                      int32_t hxc_l_tmp_load_result_n2254 = hxc_l_a;
                      int32_t hxc_l_tmp_conditional_result_n679 = 0;
                      if (hxc_l_tmp_load_result_n2254 > 255)
                      {
                        hxc_l_tmp_conditional_result_n679 = 255;
                      }
                      else
                      {
                        hxc_l_tmp_conditional_result_n679 = hxc_l_a;
                      }
                      hxc_l_tmp_conditional_result_n678 = hxc_l_tmp_conditional_result_n679;
                    }
                    uint8_t hxc_l_alpha_h0866eae9c16d = (uint8_t)hxc_l_tmp_conditional_result_n678;
                    uint8_t hxc_l_tmp_load_result_n2258 = hxc_l_red_h426a58342e74;
                    uint8_t hxc_l_tmp_load_result_n2259 = hxc_l_green_hc97b0d34531a;
                    uint8_t hxc_l_tmp_load_result_n2260 = hxc_l_blue_h4de4a83b0e68;
                    hxc_l_color = (struct Color){ .r = hxc_l_tmp_load_result_n2258, .g = hxc_l_tmp_load_result_n2259, .b = hxc_l_tmp_load_result_n2260, .a = hxc_l_alpha_h0866eae9c16d };
                  }
                  else
                  {
                    hxc_l_color = (struct Color){ .r = 126, .g = 190, .b = 201, .a = 255 };
                  }
                  ClearBackground(hxc_l_color);
                  BeginMode3D(hxc_l_camera);
                  hxc_l_gc_roots[636] = (const void *)hxc_l_preparedPortal;
                  struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_portal_hcc41af925598 = hxc_l_preparedPortal;
                  if (hxc_l_screen == hxc_caxecraft_app_AppScreen_EditorTestPlay)
                  {
                    hxc_l_gc_roots[637] = (const void *)NULL;
                    hxc_l_portal_hcc41af925598 = NULL;
                  }
                  bool hxc_l_portalVisible = { 0 };
                  hxc_l_gc_roots[638] = (const void *)hxc_l_portal_hcc41af925598;
                  hxc_l_gc_roots[639] = (const void *)NULL;
                  if (hxc_l_portal_hcc41af925598 != NULL)
                  {
                    double hxc_l_tmp_record_field_load_result_n2270 = hxc_l_renderPosition.hxc_x;
                    hxc_l_gc_roots[640] = (const void *)hxc_l_portal_hcc41af925598;
                    double hxc_l_tmp_class_field_load_result_n2272 = (*hxc_l_portal_hcc41af925598).hxc_sourceCenterXValue;
                    double hxc_l_dx = hxc_l_tmp_record_field_load_result_n2270 - hxc_l_tmp_class_field_load_result_n2272;
                    double hxc_l_tmp_record_field_load_result_n2273 = hxc_l_renderPosition.hxc_z;
                    hxc_l_gc_roots[641] = (const void *)hxc_l_portal_hcc41af925598;
                    double hxc_l_tmp_class_field_load_result_n2275 = (*hxc_l_portal_hcc41af925598).hxc_sourceCenterZValue;
                    double hxc_l_dz = hxc_l_tmp_record_field_load_result_n2273 - hxc_l_tmp_class_field_load_result_n2275;
                    double hxc_l_tmp_load_result_n2276 = hxc_l_dx;
                    double hxc_l_tmp_load_result_n2277 = hxc_l_dx;
                    double hxc_l_tmp_load_result_n2278 = hxc_l_dz;
                    hxc_l_portalVisible = hxc_l_tmp_load_result_n2276 * hxc_l_tmp_load_result_n2277 + hxc_l_tmp_load_result_n2278 * hxc_l_dz <= 100.0;
                  }
                  else
                  {
                    hxc_l_portalVisible = false;
                  }
                  if (hxc_l_hasEnvironment)
                  {
                    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2281 = hxc_l_levelView_h13a3dcf678d7;
                    hxc_l_gc_roots[642] = (const void *)hxc_l_tmp_load_result_n2281;
                    if (hxc_l_tmp_load_result_n2281 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2282 = (*hxc_l_tmp_load_result_n2281).hxc_levelPresentation;
                    hxc_l_gc_roots[643] = (const void *)hxc_l_tmp_class_field_load_result_n2282;
                    if (hxc_l_tmp_class_field_load_result_n2282 == NULL)
                    {
                      abort();
                    }
                    bool hxc_l_tmp_class_field_load_result_n2283 = (*hxc_l_tmp_class_field_load_result_n2282).hxc_environmentHasSunValue;
                    hxc_l_gc_roots[644] = (const void *)hxc_l_levelView_h13a3dcf678d7;
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2285 = (*hxc_l_levelView_h13a3dcf678d7).hxc_levelPresentation;
                    hxc_l_gc_roots[645] = (const void *)hxc_l_tmp_class_field_load_result_n2285;
                    if (hxc_l_tmp_class_field_load_result_n2285 == NULL)
                    {
                      abort();
                    }
                    int32_t hxc_l_tmp_class_field_load_result_n2286 = (*hxc_l_tmp_class_field_load_result_n2285).hxc_environmentSunXValue;
                    hxc_l_gc_roots[646] = (const void *)hxc_l_levelView_h13a3dcf678d7;
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2288 = (*hxc_l_levelView_h13a3dcf678d7).hxc_levelPresentation;
                    hxc_l_gc_roots[647] = (const void *)hxc_l_tmp_class_field_load_result_n2288;
                    if (hxc_l_tmp_class_field_load_result_n2288 == NULL)
                    {
                      abort();
                    }
                    int32_t hxc_l_tmp_class_field_load_result_n2289 = (*hxc_l_tmp_class_field_load_result_n2288).hxc_environmentSunYValue;
                    hxc_l_gc_roots[648] = (const void *)hxc_l_levelView_h13a3dcf678d7;
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2291 = (*hxc_l_levelView_h13a3dcf678d7).hxc_levelPresentation;
                    hxc_l_gc_roots[649] = (const void *)hxc_l_tmp_class_field_load_result_n2291;
                    if (hxc_l_tmp_class_field_load_result_n2291 == NULL)
                    {
                      abort();
                    }
                    int32_t hxc_l_tmp_class_field_load_result_n2292 = (*hxc_l_tmp_class_field_load_result_n2291).hxc_environmentSunZValue;
                    hxc_l_gc_roots[650] = (const void *)hxc_l_levelView_h13a3dcf678d7;
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2294 = (*hxc_l_levelView_h13a3dcf678d7).hxc_levelPresentation;
                    hxc_l_gc_roots[651] = (const void *)hxc_l_tmp_class_field_load_result_n2294;
                    if (hxc_l_tmp_class_field_load_result_n2294 == NULL)
                    {
                      abort();
                    }
                    int32_t hxc_l_tmp_class_field_load_result_n2295 = (*hxc_l_tmp_class_field_load_result_n2294).hxc_environmentSunRadiusMilliValue;
                    hxc_l_gc_roots[652] = (const void *)hxc_l_levelView_h13a3dcf678d7;
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2297 = (*hxc_l_levelView_h13a3dcf678d7).hxc_levelPresentation;
                    hxc_l_gc_roots[653] = (const void *)hxc_l_tmp_class_field_load_result_n2297;
                    if (hxc_l_tmp_class_field_load_result_n2297 == NULL)
                    {
                      abort();
                    }
                    int32_t hxc_l_tmp_class_field_load_result_n2298 = (*hxc_l_tmp_class_field_load_result_n2297).hxc_environmentCloudCountValue;
                    hxc_l_gc_roots[654] = (const void *)hxc_l_levelView_h13a3dcf678d7;
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2300 = (*hxc_l_levelView_h13a3dcf678d7).hxc_levelPresentation;
                    hxc_l_gc_roots[655] = (const void *)hxc_l_tmp_class_field_load_result_n2300;
                    if (hxc_l_tmp_class_field_load_result_n2300 == NULL)
                    {
                      abort();
                    }
                    int32_t hxc_l_tmp_class_field_load_result_n2301 = (*hxc_l_tmp_class_field_load_result_n2300).hxc_environmentCloudSpeedMilliValue;
                    hxc_l_gc_roots[656] = (const void *)hxc_l_levelView_h13a3dcf678d7;
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2303 = (*hxc_l_levelView_h13a3dcf678d7).hxc_levelPresentation;
                    hxc_l_gc_roots[657] = (const void *)hxc_l_tmp_class_field_load_result_n2303;
                    if (hxc_l_tmp_class_field_load_result_n2303 == NULL)
                    {
                      abort();
                    }
                    int32_t hxc_l_tmp_class_field_load_result_n2304 = (*hxc_l_tmp_class_field_load_result_n2303).hxc_environmentCloudSeedValue;
                    double hxc_l_tmp_load_result_n2305 = hxc_l_eyeX;
                    double hxc_l_tmp_load_result_n2306 = hxc_l_eyeY;
                    double hxc_l_tmp_load_result_n2307 = hxc_l_eyeZ;
                    hxc_caxecraft_app_CaxecraftApp_drawWorldSunAndClouds(hxc_l_tmp_class_field_load_result_n2283, hxc_l_tmp_class_field_load_result_n2286, hxc_l_tmp_class_field_load_result_n2289, hxc_l_tmp_class_field_load_result_n2292, hxc_l_tmp_class_field_load_result_n2295, hxc_l_tmp_class_field_load_result_n2298, hxc_l_tmp_class_field_load_result_n2301, hxc_l_tmp_class_field_load_result_n2304, hxc_l_tmp_load_result_n2305, hxc_l_tmp_load_result_n2306, hxc_l_tmp_load_result_n2307, (double)hxc_l_completedTicks * 0.05);
                    bool hxc_l_tmp_load_result_n2309 = hxc_l_portalVisible;
                    int32_t hxc_l_tmp_conditional_result_n685 = 0;
                    if (!hxc_l_tmp_load_result_n2309)
                    {
                      struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2310 = hxc_l_levelView_h13a3dcf678d7;
                      hxc_l_gc_roots[658] = (const void *)hxc_l_tmp_load_result_n2310;
                      if (hxc_l_tmp_load_result_n2310 == NULL)
                      {
                        abort();
                      }
                      struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2311 = (*hxc_l_tmp_load_result_n2310).hxc_levelPresentation;
                      hxc_l_gc_roots[659] = (const void *)hxc_l_tmp_class_field_load_result_n2311;
                      if (hxc_l_tmp_class_field_load_result_n2311 == NULL)
                      {
                        abort();
                      }
                      int32_t hxc_l_tmp_class_field_load_result_n2312 = (*hxc_l_tmp_class_field_load_result_n2311).hxc_environmentHorizonMaskValue;
                      hxc_l_tmp_conditional_result_n685 = hxc_l_tmp_class_field_load_result_n2312;
                    }
                    else
                    {
                      struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2313 = hxc_l_levelView_h13a3dcf678d7;
                      hxc_l_gc_roots[660] = (const void *)hxc_l_tmp_load_result_n2313;
                      if (hxc_l_tmp_load_result_n2313 == NULL)
                      {
                        abort();
                      }
                      struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2314 = (*hxc_l_tmp_load_result_n2313).hxc_levelPresentation;
                      hxc_l_gc_roots[661] = (const void *)hxc_l_tmp_class_field_load_result_n2314;
                      if (hxc_l_tmp_class_field_load_result_n2314 == NULL)
                      {
                        abort();
                      }
                      int32_t hxc_l_tmp_class_field_load_result_n2315 = (*hxc_l_tmp_class_field_load_result_n2314).hxc_environmentHorizonMaskValue;
                      struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_tmp_load_result_n2316 = hxc_l_portal_hcc41af925598;
                      hxc_l_gc_roots[662] = (const void *)hxc_l_tmp_load_result_n2316;
                      if (hxc_l_tmp_load_result_n2316 == NULL)
                      {
                        abort();
                      }
                      int32_t hxc_l_tmp_class_field_load_result_n2317 = (*hxc_l_tmp_load_result_n2316).hxc_sourceEdgeMaskValue;
                      hxc_l_tmp_conditional_result_n685 = hxc_i32_bit_and(hxc_l_tmp_class_field_load_result_n2315, hxc_i32_bit_not(hxc_l_tmp_class_field_load_result_n2317));
                    }
                    int32_t hxc_l_horizonMask = hxc_l_tmp_conditional_result_n685;
                    if (hxc_l_self == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_app_DistantHorizonRenderer *hxc_l_tmp_owned_class_field_address_n2319 = &(*hxc_l_self).hxc_distantHorizonRenderer;
                    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2320 = hxc_l_levelView_h13a3dcf678d7;
                    hxc_l_gc_roots[663] = (const void *)hxc_l_tmp_load_result_n2320;
                    if (hxc_l_tmp_load_result_n2320 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2321 = (*hxc_l_tmp_load_result_n2320).hxc_levelPresentation;
                    hxc_l_gc_roots[664] = (const void *)hxc_l_tmp_class_field_load_result_n2321;
                    if (hxc_l_tmp_class_field_load_result_n2321 == NULL)
                    {
                      abort();
                    }
                    int32_t hxc_l_tmp_class_field_load_result_n2322 = (*hxc_l_tmp_class_field_load_result_n2321).hxc_worldWidth;
                    (*hxc_l_tmp_owned_class_field_address_n2319).hxc_descriptorValue = hxc_i32_bit_or(hxc_l_tmp_class_field_load_result_n2322, hxc_i32_shift_left_masked(hxc_l_horizonMask, 8));
                    if (hxc_l_self == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_app_DistantHorizonRenderer *hxc_l_tmp_owned_class_field_address_n2324 = &(*hxc_l_self).hxc_distantHorizonRenderer;
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n2325 = hxc_l_session;
                    hxc_l_gc_roots[665] = (const void *)hxc_l_tmp_load_result_n2325;
                    if (hxc_l_tmp_load_result_n2325 == NULL)
                    {
                      abort();
                    }
                    size_t hxc_l_tmp_length_n2327;
                    const uint8_t *hxc_l_tmp_instance_call_result_n2326 = hxc_caxecraft_domain_GameSession_worldView(hxc_l_tmp_load_result_n2325, &hxc_l_tmp_length_n2327);
                    struct Texture hxc_l_tmp_load_result_n2328 = hxc_l_terrainTexture;
                    bool hxc_l_tmp_load_result_n2329 = hxc_l_terrainTextureReady;
                    struct Texture hxc_l_tmp_load_result_n2330 = hxc_l_adventureTerrainTexture;
                    bool hxc_l_tmp_load_result_n2331 = hxc_l_adventureTerrainTextureReady;
                    hxc_l_gc_roots[666] = (const void *)hxc_l_levelView_h13a3dcf678d7;
                    int32_t hxc_l_tmp_class_field_load_result_n2333 = (*hxc_l_levelView_h13a3dcf678d7).hxc_waterCell;
                    hxc_caxecraft_app_DistantHorizonRenderer_draw(hxc_l_tmp_owned_class_field_address_n2324, hxc_l_tmp_instance_call_result_n2326, hxc_l_tmp_length_n2327, hxc_l_tmp_load_result_n2328, hxc_l_tmp_load_result_n2329, hxc_l_tmp_load_result_n2330, hxc_l_tmp_load_result_n2331, hxc_l_tmp_class_field_load_result_n2333);
                  }
                  if (hxc_l_portalVisible)
                  {
                    hxc_l_gc_roots[667] = (const void *)hxc_l_portal_hcc41af925598;
                    struct hxc_caxecraft_app_StagedPlayableLevel *hxc_l_tmp_class_field_load_result_n2336 = (*hxc_l_portal_hcc41af925598).hxc_stagedValue;
                    hxc_l_gc_roots[668] = (const void *)hxc_l_tmp_class_field_load_result_n2336;
                    struct hxc_caxecraft_app_StagedPlayableLevel *hxc_l_preview_h7add16b05865 = hxc_l_tmp_class_field_load_result_n2336;
                    if (hxc_l_self == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_app_TerrainRenderer *hxc_l_tmp_owned_class_field_address_n2337 = &(*hxc_l_self).hxc_portalTerrainRenderer;
                    struct hxc_caxecraft_app_StagedPlayableLevel *hxc_l_tmp_load_result_n2338 = hxc_l_preview_h7add16b05865;
                    hxc_l_gc_roots[669] = (const void *)hxc_l_tmp_load_result_n2338;
                    if (hxc_l_tmp_load_result_n2338 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_class_field_load_result_n2339 = (*hxc_l_tmp_load_result_n2338).hxc_stagedView;
                    hxc_l_gc_roots[670] = (const void *)hxc_l_tmp_class_field_load_result_n2339;
                    if (hxc_l_tmp_class_field_load_result_n2339 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_content_LoadedContentGeneration *hxc_l_tmp_class_field_load_result_n2340 = (*hxc_l_tmp_class_field_load_result_n2339).hxc_loadedGeneration;
                    hxc_l_gc_roots[671] = (const void *)hxc_l_tmp_class_field_load_result_n2340;
                    if (hxc_l_tmp_class_field_load_result_n2340 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_class_field_load_result_n2341 = (*hxc_l_tmp_class_field_load_result_n2340).hxc_ownedSession;
                    hxc_l_gc_roots[672] = (const void *)hxc_l_tmp_class_field_load_result_n2341;
                    if (hxc_l_tmp_class_field_load_result_n2341 == NULL)
                    {
                      abort();
                    }
                    size_t hxc_l_tmp_length_n2343;
                    const uint8_t *hxc_l_tmp_instance_call_result_n2342 = hxc_caxecraft_domain_GameSession_worldView(hxc_l_tmp_class_field_load_result_n2341, &hxc_l_tmp_length_n2343);
                    struct Texture hxc_l_tmp_load_result_n2344 = hxc_l_terrainTexture;
                    bool hxc_l_tmp_load_result_n2345 = hxc_l_terrainTextureReady;
                    struct Texture hxc_l_tmp_load_result_n2346 = hxc_l_adventureTerrainTexture;
                    bool hxc_l_tmp_load_result_n2347 = hxc_l_adventureTerrainTextureReady;
                    double hxc_l_tmp_record_field_load_result_n2348 = hxc_l_renderPosition.hxc_x;
                    double hxc_l_tmp_record_field_load_result_n2349 = hxc_l_renderPosition.hxc_z;
                    hxc_l_gc_roots[673] = (const void *)hxc_l_portal_hcc41af925598;
                    double hxc_l_tmp_class_field_load_result_n2351 = (*hxc_l_portal_hcc41af925598).hxc_offsetXValue;
                    hxc_l_gc_roots[674] = (const void *)hxc_l_portal_hcc41af925598;
                    double hxc_l_tmp_class_field_load_result_n2353 = (*hxc_l_portal_hcc41af925598).hxc_offsetYValue;
                    hxc_l_gc_roots[675] = (const void *)hxc_l_portal_hcc41af925598;
                    double hxc_l_tmp_class_field_load_result_n2355 = (*hxc_l_portal_hcc41af925598).hxc_offsetZValue;
                    hxc_caxecraft_app_TerrainRenderer_drawTranslated(hxc_l_tmp_owned_class_field_address_n2337, hxc_l_tmp_instance_call_result_n2342, hxc_l_tmp_length_n2343, hxc_l_tmp_load_result_n2344, hxc_l_tmp_load_result_n2345, hxc_l_tmp_load_result_n2346, hxc_l_tmp_load_result_n2347, hxc_l_tmp_record_field_load_result_n2348, hxc_l_tmp_record_field_load_result_n2349, hxc_l_tmp_class_field_load_result_n2351, hxc_l_tmp_class_field_load_result_n2353, hxc_l_tmp_class_field_load_result_n2355);
                  }
                  if (hxc_l_self == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_app_TerrainRenderer *hxc_l_tmp_owned_class_field_address_n2356 = &(*hxc_l_self).hxc_terrainRenderer;
                  struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n2357 = hxc_l_session;
                  hxc_l_gc_roots[676] = (const void *)hxc_l_tmp_load_result_n2357;
                  if (hxc_l_tmp_load_result_n2357 == NULL)
                  {
                    abort();
                  }
                  size_t hxc_l_tmp_length_n2359;
                  const uint8_t *hxc_l_tmp_instance_call_result_n2358 = hxc_caxecraft_domain_GameSession_worldView(hxc_l_tmp_load_result_n2357, &hxc_l_tmp_length_n2359);
                  struct Texture hxc_l_tmp_load_result_n2360 = hxc_l_terrainTexture;
                  bool hxc_l_tmp_load_result_n2361 = hxc_l_terrainTextureReady;
                  struct Texture hxc_l_tmp_load_result_n2362 = hxc_l_adventureTerrainTexture;
                  bool hxc_l_tmp_load_result_n2363 = hxc_l_adventureTerrainTextureReady;
                  double hxc_l_tmp_record_field_load_result_n2364 = hxc_l_renderPosition.hxc_x;
                  struct hxc_caxecraft_app_TerrainRenderCounters hxc_l_tmp_instance_call_result_n2366 = hxc_caxecraft_app_TerrainRenderer_draw(hxc_l_tmp_owned_class_field_address_n2356, hxc_l_tmp_instance_call_result_n2358, hxc_l_tmp_length_n2359, hxc_l_tmp_load_result_n2360, hxc_l_tmp_load_result_n2361, hxc_l_tmp_load_result_n2362, hxc_l_tmp_load_result_n2363, hxc_l_tmp_record_field_load_result_n2364, hxc_l_renderPosition.hxc_z);
                  struct hxc_caxecraft_app_TerrainRenderCounters hxc_l_renderCounters = hxc_l_tmp_instance_call_result_n2366;
                  if (hxc_l_portalVisible)
                  {
                    hxc_l_gc_roots[677] = (const void *)hxc_l_portal_hcc41af925598;
                    struct hxc_caxecraft_app_StagedPlayableLevel *hxc_l_tmp_class_field_load_result_n2369 = (*hxc_l_portal_hcc41af925598).hxc_stagedValue;
                    hxc_l_gc_roots[678] = (const void *)hxc_l_tmp_class_field_load_result_n2369;
                    struct hxc_caxecraft_app_StagedPlayableLevel *hxc_l_preview_h61cf6d7998bb = hxc_l_tmp_class_field_load_result_n2369;
                    if (hxc_l_self == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_app_WaterRenderer *hxc_l_tmp_owned_class_field_address_n2370 = &(*hxc_l_self).hxc_portalWaterRenderer;
                    struct hxc_caxecraft_app_StagedPlayableLevel *hxc_l_tmp_load_result_n2371 = hxc_l_preview_h61cf6d7998bb;
                    hxc_l_gc_roots[679] = (const void *)hxc_l_tmp_load_result_n2371;
                    if (hxc_l_tmp_load_result_n2371 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_class_field_load_result_n2372 = (*hxc_l_tmp_load_result_n2371).hxc_stagedView;
                    hxc_l_gc_roots[680] = (const void *)hxc_l_tmp_class_field_load_result_n2372;
                    if (hxc_l_tmp_class_field_load_result_n2372 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_content_LoadedContentGeneration *hxc_l_tmp_class_field_load_result_n2373 = (*hxc_l_tmp_class_field_load_result_n2372).hxc_loadedGeneration;
                    hxc_l_gc_roots[681] = (const void *)hxc_l_tmp_class_field_load_result_n2373;
                    if (hxc_l_tmp_class_field_load_result_n2373 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_class_field_load_result_n2374 = (*hxc_l_tmp_class_field_load_result_n2373).hxc_ownedSession;
                    hxc_l_gc_roots[682] = (const void *)hxc_l_tmp_class_field_load_result_n2374;
                    if (hxc_l_tmp_class_field_load_result_n2374 == NULL)
                    {
                      abort();
                    }
                    size_t hxc_l_tmp_length_n2376;
                    const uint8_t *hxc_l_tmp_instance_call_result_n2375 = hxc_caxecraft_domain_GameSession_worldView(hxc_l_tmp_class_field_load_result_n2374, &hxc_l_tmp_length_n2376);
                    struct Texture hxc_l_tmp_load_result_n2377 = hxc_l_terrainTexture;
                    bool hxc_l_tmp_load_result_n2378 = hxc_l_terrainTextureReady;
                    hxc_l_gc_roots[683] = (const void *)hxc_l_preview_h61cf6d7998bb;
                    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_class_field_load_result_n2380 = (*hxc_l_preview_h61cf6d7998bb).hxc_stagedView;
                    hxc_l_gc_roots[684] = (const void *)hxc_l_tmp_class_field_load_result_n2380;
                    if (hxc_l_tmp_class_field_load_result_n2380 == NULL)
                    {
                      abort();
                    }
                    int32_t hxc_l_tmp_class_field_load_result_n2381 = (*hxc_l_tmp_class_field_load_result_n2380).hxc_waterCell;
                    double hxc_l_tmp_load_result_n2382 = hxc_l_eyeX;
                    double hxc_l_tmp_load_result_n2383 = hxc_l_eyeY;
                    double hxc_l_tmp_load_result_n2384 = hxc_l_eyeZ;
                    hxc_l_gc_roots[685] = (const void *)hxc_l_portal_hcc41af925598;
                    double hxc_l_tmp_class_field_load_result_n2386 = (*hxc_l_portal_hcc41af925598).hxc_offsetXValue;
                    hxc_l_gc_roots[686] = (const void *)hxc_l_portal_hcc41af925598;
                    double hxc_l_tmp_class_field_load_result_n2388 = (*hxc_l_portal_hcc41af925598).hxc_offsetYValue;
                    hxc_l_gc_roots[687] = (const void *)hxc_l_portal_hcc41af925598;
                    double hxc_l_tmp_class_field_load_result_n2390 = (*hxc_l_portal_hcc41af925598).hxc_offsetZValue;
                    hxc_caxecraft_app_WaterRenderer_drawTranslated(hxc_l_tmp_owned_class_field_address_n2370, hxc_l_tmp_instance_call_result_n2375, hxc_l_tmp_length_n2376, hxc_l_tmp_load_result_n2377, hxc_l_tmp_load_result_n2378, hxc_l_tmp_class_field_load_result_n2381, hxc_l_tmp_load_result_n2382, hxc_l_tmp_load_result_n2383, hxc_l_tmp_load_result_n2384, hxc_l_tmp_class_field_load_result_n2386, hxc_l_tmp_class_field_load_result_n2388, hxc_l_tmp_class_field_load_result_n2390);
                  }
                  if (hxc_l_self == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_app_WaterRenderer *hxc_l_tmp_owned_class_field_address_n2391 = &(*hxc_l_self).hxc_waterRenderer;
                  struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n2392 = hxc_l_session;
                  hxc_l_gc_roots[688] = (const void *)hxc_l_tmp_load_result_n2392;
                  if (hxc_l_tmp_load_result_n2392 == NULL)
                  {
                    abort();
                  }
                  size_t hxc_l_tmp_length_n2394;
                  const uint8_t *hxc_l_tmp_instance_call_result_n2393 = hxc_caxecraft_domain_GameSession_worldView(hxc_l_tmp_load_result_n2392, &hxc_l_tmp_length_n2394);
                  struct Texture hxc_l_tmp_load_result_n2395 = hxc_l_terrainTexture;
                  bool hxc_l_tmp_load_result_n2396 = hxc_l_terrainTextureReady;
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2397 = hxc_l_levelView_h13a3dcf678d7;
                  hxc_l_gc_roots[689] = (const void *)hxc_l_tmp_load_result_n2397;
                  if (hxc_l_tmp_load_result_n2397 == NULL)
                  {
                    abort();
                  }
                  int32_t hxc_l_tmp_class_field_load_result_n2398 = (*hxc_l_tmp_load_result_n2397).hxc_waterCell;
                  double hxc_l_tmp_load_result_n2399 = hxc_l_eyeX;
                  double hxc_l_tmp_load_result_n2400 = hxc_l_eyeY;
                  struct hxc_caxecraft_app_WaterRenderCounters hxc_l_tmp_instance_call_result_n2402 = hxc_caxecraft_app_WaterRenderer_draw(hxc_l_tmp_owned_class_field_address_n2391, hxc_l_tmp_instance_call_result_n2393, hxc_l_tmp_length_n2394, hxc_l_tmp_load_result_n2395, hxc_l_tmp_load_result_n2396, hxc_l_tmp_class_field_load_result_n2398, hxc_l_tmp_load_result_n2399, hxc_l_tmp_load_result_n2400, hxc_l_eyeZ);
                  struct hxc_caxecraft_app_WaterRenderCounters hxc_l_waterCounters = hxc_l_tmp_instance_call_result_n2402;
                  int32_t hxc_l_tmp_record_field_load_result_n2403 = hxc_l_renderCounters.hxc_visible;
                  int32_t hxc_l_totalVisible = hxc_i32_add_wrapping(hxc_l_tmp_record_field_load_result_n2403, hxc_l_waterCounters.hxc_visible);
                  int32_t hxc_l_tmp_record_field_load_result_n2405 = hxc_l_renderCounters.hxc_drawCalls;
                  int32_t hxc_l_totalDrawCalls = hxc_i32_add_wrapping(hxc_l_tmp_record_field_load_result_n2405, hxc_l_waterCounters.hxc_drawCalls);
                  struct hxc_caxecraft_domain_PlayerCameraView hxc_l_tmp_load_result_n2407 = hxc_l_cameraView;
                  int32_t hxc_l_tmp_native_call_result_n2408 = GetScreenWidth();
                  int32_t hxc_l_tmp_native_call_result_n2409 = GetScreenHeight();
                  struct hxc_caxecraft_domain_CameraSight hxc_l_tmp_call_result_n2410 = hxc_caxecraft_domain_CameraSight_cameraSight(hxc_l_tmp_load_result_n2407, (int32_t)hxc_l_tmp_native_call_result_n2408, (int32_t)hxc_l_tmp_native_call_result_n2409);
                  struct hxc_caxecraft_domain_CameraSight hxc_l_sight = hxc_l_tmp_call_result_n2410;
                  struct hxc_caxecraft_domain_CameraSight hxc_l_tmp_load_result_n2411 = hxc_l_sight;
                  struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n2412 = hxc_l_contentRegistry;
                  hxc_l_gc_roots[690] = (const void *)hxc_l_tmp_load_result_n2412;
                  struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n2413 = hxc_l_session;
                  hxc_l_gc_roots[691] = (const void *)hxc_l_tmp_load_result_n2413;
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2414 = hxc_l_levelView_h13a3dcf678d7;
                  hxc_l_gc_roots[692] = (const void *)hxc_l_tmp_load_result_n2414;
                  struct Texture hxc_l_tmp_load_result_n2415 = hxc_l_entityTexture;
                  bool hxc_l_tmp_load_result_n2416 = hxc_l_entityTextureReady;
                  struct Texture hxc_l_tmp_load_result_n2417 = hxc_l_itemTexture;
                  bool hxc_l_tmp_load_result_n2418 = hxc_l_itemTextureReady;
                  struct Texture hxc_l_tmp_load_result_n2419 = hxc_l_adventureItemTexture;
                  bool hxc_l_tmp_load_result_n2420 = hxc_l_adventureItemTextureReady;
                  struct Texture hxc_l_tmp_load_result_n2421 = hxc_l_terrainTexture;
                  bool hxc_l_tmp_load_result_n2422 = hxc_l_terrainTextureReady;
                  struct hxc_caxecraft_app_RuntimeTextureAtlasCatalog *hxc_l_tmp_load_result_n2423 = hxc_l_runtimeTextures;
                  hxc_l_gc_roots[693] = (const void *)hxc_l_tmp_load_result_n2423;
                  struct hxc_caxecraft_app_RuntimeVoxelModelCatalog *hxc_l_tmp_load_result_n2424 = hxc_l_runtimeModels;
                  hxc_l_gc_roots[694] = (const void *)hxc_l_tmp_load_result_n2424;
                  struct hxc_caxecraft_app_VoxelFrameAnimationPlayer *hxc_l_tmp_load_result_n2425 = hxc_l_modelAnimations;
                  struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_load_result_n2426 = hxc_l_frameLevelOwner;
                  hxc_l_gc_roots[695] = (const void *)hxc_l_tmp_load_result_n2426;
                  if (hxc_l_tmp_load_result_n2426 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_ActiveContent *hxc_l_tmp_class_field_load_result_n2427 = (*hxc_l_tmp_load_result_n2426).hxc_content;
                  hxc_l_gc_roots[696] = (const void *)hxc_l_tmp_class_field_load_result_n2427;
                  if (hxc_l_tmp_class_field_load_result_n2427 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_LoadedContentGeneration *hxc_l_tmp_class_field_load_result_n2428 = (*hxc_l_tmp_class_field_load_result_n2427).hxc_active;
                  hxc_l_gc_roots[697] = (const void *)hxc_l_tmp_class_field_load_result_n2428;
                  if (hxc_l_tmp_class_field_load_result_n2428 == NULL)
                  {
                    abort();
                  }
                  int32_t hxc_l_tmp_class_field_load_result_n2429 = (*hxc_l_tmp_class_field_load_result_n2428).hxc_generationIdValue;
                  hxc_caxecraft_app_StatefulObjectRenderer_drawStatefulObjects(hxc_l_tmp_load_result_n2411, hxc_l_tmp_load_result_n2412, hxc_l_tmp_load_result_n2413, hxc_l_tmp_load_result_n2414, hxc_l_tmp_load_result_n2415, hxc_l_tmp_load_result_n2416, hxc_l_tmp_load_result_n2417, hxc_l_tmp_load_result_n2418, hxc_l_tmp_load_result_n2419, hxc_l_tmp_load_result_n2420, hxc_l_tmp_load_result_n2421, hxc_l_tmp_load_result_n2422, hxc_l_tmp_load_result_n2423, hxc_l_tmp_load_result_n2424, hxc_l_tmp_load_result_n2425, hxc_l_tmp_class_field_load_result_n2429, hxc_l_completedTicks);
                  if (hxc_l_cameraView.hxc_avatarVisible)
                  {
                    struct Camera3D hxc_l_tmp_load_result_n2432 = hxc_l_camera;
                    struct hxc_caxecraft_app_RuntimeTextureAtlasCatalog *hxc_l_tmp_load_result_n2433 = hxc_l_runtimeTextures;
                    hxc_l_gc_roots[698] = (const void *)hxc_l_tmp_load_result_n2433;
                    double hxc_l_tmp_record_field_load_result_n2434 = hxc_l_renderPosition.hxc_x;
                    double hxc_l_tmp_record_field_load_result_n2435 = hxc_l_renderPosition.hxc_y;
                    hxc_caxecraft_app_CaxecraftApp_drawPlayerAvatar(hxc_l_tmp_load_result_n2432, hxc_l_tmp_load_result_n2433, hxc_l_tmp_record_field_load_result_n2434, hxc_l_tmp_record_field_load_result_n2435, hxc_l_renderPosition.hxc_z);
                  }
                  struct Camera3D hxc_l_tmp_load_result_n2437 = hxc_l_camera;
                  struct Texture hxc_l_tmp_load_result_n2438 = hxc_l_entityTexture;
                  bool hxc_l_tmp_load_result_n2439 = hxc_l_entityTextureReady;
                  struct hxc_caxecraft_app_RuntimeTextureAtlasCatalog *hxc_l_tmp_load_result_n2440 = hxc_l_runtimeTextures;
                  hxc_l_gc_roots[699] = (const void *)hxc_l_tmp_load_result_n2440;
                  struct hxc_array_ref *hxc_l_tmp_load_result_n2441 = hxc_l_dialogueActors;
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2442 = hxc_l_levelView_h13a3dcf678d7;
                  hxc_l_gc_roots[700] = (const void *)hxc_l_tmp_load_result_n2442;
                  struct hxc_array_ref *hxc_l_tmp_load_result_n2443 = hxc_l_enemies;
                  hxc_caxecraft_app_CaxecraftApp_drawActors(hxc_l_tmp_load_result_n2437, hxc_l_tmp_load_result_n2438, hxc_l_tmp_load_result_n2439, hxc_l_tmp_load_result_n2440, hxc_l_tmp_load_result_n2441, hxc_l_tmp_load_result_n2442, hxc_l_tmp_load_result_n2443, hxc_l_itemDrops);
                  struct Camera3D hxc_l_tmp_load_result_n2445 = hxc_l_camera;
                  struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n2446 = hxc_l_contentRegistry;
                  hxc_l_gc_roots[701] = (const void *)hxc_l_tmp_load_result_n2446;
                  struct hxc_caxecraft_app_RuntimeTextureAtlasCatalog *hxc_l_tmp_load_result_n2447 = hxc_l_runtimeTextures;
                  hxc_l_gc_roots[702] = (const void *)hxc_l_tmp_load_result_n2447;
                  struct hxc_optional_caxecraft_domain_CompanionState hxc_l_tmp_record_field_load_result_n2448 = hxc_l_committedView.hxc_companion;
                  double hxc_l_tmp_load_result_n2449 = hxc_l_lookX;
                  double hxc_l_tmp_load_result_n2450 = hxc_l_lookZ;
                  hxc_caxecraft_app_CompanionRenderer_drawCompanion(hxc_l_tmp_load_result_n2445, hxc_l_tmp_load_result_n2446, hxc_l_tmp_load_result_n2447, hxc_l_tmp_record_field_load_result_n2448, hxc_l_tmp_load_result_n2449, hxc_l_tmp_load_result_n2450, hxc_l_accumulator / 0.05);
                  struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n2452 = hxc_l_contentRegistry;
                  hxc_l_gc_roots[703] = (const void *)hxc_l_tmp_load_result_n2452;
                  struct Camera3D hxc_l_tmp_load_result_n2453 = hxc_l_camera;
                  struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n2454 = hxc_l_session;
                  hxc_l_gc_roots[704] = (const void *)hxc_l_tmp_load_result_n2454;
                  if (hxc_l_tmp_load_result_n2454 == NULL)
                  {
                    abort();
                  }
                  size_t hxc_l_tmp_length_n2456;
                  const int32_t *hxc_l_tmp_instance_call_result_n2455 = hxc_caxecraft_domain_GameSession_authoredItemsView(hxc_l_tmp_load_result_n2454, &hxc_l_tmp_length_n2456);
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2457 = hxc_l_levelView_h13a3dcf678d7;
                  hxc_l_gc_roots[705] = (const void *)hxc_l_tmp_load_result_n2457;
                  struct Texture hxc_l_tmp_load_result_n2458 = hxc_l_itemTexture;
                  bool hxc_l_tmp_load_result_n2459 = hxc_l_itemTextureReady;
                  struct Texture hxc_l_tmp_load_result_n2460 = hxc_l_adventureItemTexture;
                  bool hxc_l_tmp_load_result_n2461 = hxc_l_adventureItemTextureReady;
                  hxc_l_gc_roots[706] = (const void *)hxc_l_runtimeTextures;
                  hxc_caxecraft_app_AuthoredItemRenderer_drawWorldItems(hxc_l_tmp_load_result_n2452, hxc_l_tmp_load_result_n2453, hxc_l_tmp_instance_call_result_n2455, hxc_l_tmp_length_n2456, hxc_l_tmp_load_result_n2457, hxc_l_tmp_load_result_n2458, hxc_l_tmp_load_result_n2459, hxc_l_tmp_load_result_n2460, hxc_l_tmp_load_result_n2461, hxc_l_runtimeTextures);
                  struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n2463 = hxc_l_contentRegistry;
                  hxc_l_gc_roots[707] = (const void *)hxc_l_tmp_load_result_n2463;
                  struct Camera3D hxc_l_tmp_load_result_n2464 = hxc_l_camera;
                  struct hxc_array_ref *hxc_l_tmp_load_result_n2465 = hxc_l_itemDrops;
                  struct Texture hxc_l_tmp_load_result_n2466 = hxc_l_itemTexture;
                  bool hxc_l_tmp_load_result_n2467 = hxc_l_itemTextureReady;
                  struct Texture hxc_l_tmp_load_result_n2468 = hxc_l_adventureItemTexture;
                  bool hxc_l_tmp_load_result_n2469 = hxc_l_adventureItemTextureReady;
                  hxc_l_gc_roots[708] = (const void *)hxc_l_runtimeTextures;
                  hxc_caxecraft_app_AuthoredItemRenderer_drawItemDrops(hxc_l_tmp_load_result_n2463, hxc_l_tmp_load_result_n2464, hxc_l_tmp_load_result_n2465, hxc_l_tmp_load_result_n2466, hxc_l_tmp_load_result_n2467, hxc_l_tmp_load_result_n2468, hxc_l_tmp_load_result_n2469, hxc_l_runtimeTextures);
                  if (hxc_l_hit.hxc_hit)
                  {
                    double hxc_l_y_h5e1aca7b03e2 = (double)hxc_l_hit.hxc_cellY + 0.5;
                    double hxc_l_z_h1440a7f9c530 = (double)hxc_l_hit.hxc_cellZ + 0.5;
                    int32_t hxc_l_tmp_record_field_load_result_n2474 = hxc_l_hit.hxc_cellX;
                    double hxc_l_tmp_load_result_n2475 = hxc_l_y_h5e1aca7b03e2;
                    DrawCubeWires((struct Vector3){ .x = (float)((double)hxc_l_tmp_record_field_load_result_n2474 + 0.5), .y = (float)hxc_l_tmp_load_result_n2475, .z = (float)hxc_l_z_h1440a7f9c530 }, (float)1.04, (float)1.04, (float)1.04, (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 });
                  }
                  EndMode3D();
                  if (hxc_l_cameraWaterBlend > 0.0)
                  {
                    int32_t hxc_l_overlayAlpha = hxc_f64_to_i32_saturating(105.0 * hxc_l_cameraWaterBlend);
                    int32_t hxc_l_tmp_native_call_result_n2481 = GetScreenWidth();
                    int32_t hxc_l_width_hf702af802b71 = (int32_t)hxc_l_tmp_native_call_result_n2481;
                    int32_t hxc_l_tmp_native_call_result_n2482 = GetScreenHeight();
                    int32_t hxc_l_height_h9cbbc12d000d = (int32_t)hxc_l_tmp_native_call_result_n2482;
                    uint8_t hxc_l_red_h2bba4bef7569 = (uint8_t)31;
                    uint8_t hxc_l_green_h215b08f9f9d8 = (uint8_t)115;
                    uint8_t hxc_l_blue_h32d6ecf00eb5 = (uint8_t)154;
                    int32_t hxc_l_tmp_load_result_n2483 = hxc_l_overlayAlpha;
                    int32_t hxc_l_tmp_conditional_result_n702 = 0;
                    if (hxc_l_tmp_load_result_n2483 < 0)
                    {
                      hxc_l_tmp_conditional_result_n702 = 0;
                    }
                    else
                    {
                      int32_t hxc_l_tmp_load_result_n2484 = hxc_l_overlayAlpha;
                      int32_t hxc_l_tmp_conditional_result_n703 = 0;
                      if (hxc_l_tmp_load_result_n2484 > 255)
                      {
                        hxc_l_tmp_conditional_result_n703 = 255;
                      }
                      else
                      {
                        hxc_l_tmp_conditional_result_n703 = hxc_l_overlayAlpha;
                      }
                      hxc_l_tmp_conditional_result_n702 = hxc_l_tmp_conditional_result_n703;
                    }
                    uint8_t hxc_l_alpha_hb3c115add5ce = (uint8_t)hxc_l_tmp_conditional_result_n702;
                    uint8_t hxc_l_tmp_load_result_n2488 = hxc_l_red_h2bba4bef7569;
                    uint8_t hxc_l_tmp_load_result_n2489 = hxc_l_green_h215b08f9f9d8;
                    uint8_t hxc_l_tmp_load_result_n2490 = hxc_l_blue_h32d6ecf00eb5;
                    struct Color hxc_l_this1_h2f030c9202d7 = (struct Color){ .r = hxc_l_tmp_load_result_n2488, .g = hxc_l_tmp_load_result_n2489, .b = hxc_l_tmp_load_result_n2490, .a = hxc_l_alpha_hb3c115add5ce };
                    int32_t hxc_l_tmp_load_result_n2493 = hxc_l_width_hf702af802b71;
                    int32_t hxc_l_tmp_load_result_n2494 = hxc_l_height_h9cbbc12d000d;
                    DrawRectangle((int32_t)0, (int32_t)0, (int32_t)hxc_l_tmp_load_result_n2493, (int32_t)hxc_l_tmp_load_result_n2494, hxc_l_this1_h2f030c9202d7);
                  }
                  struct hxc_optional_caxecraft_app_ConversationState hxc_l_tmp_load_result_n2496 = hxc_l_conversation;
                  bool hxc_l_tmp_short_circuit_result_n706 = !hxc_l_tmp_load_result_n2496.hxc_has_value;
                  if (!!hxc_l_tmp_load_result_n2496.hxc_has_value)
                  {
                    bool hxc_l_tmp_string_null_equality_result_n707 = hxc_l_activeDialogue.data == NULL;
                    hxc_l_tmp_short_circuit_result_n706 = hxc_l_tmp_string_null_equality_result_n707;
                  }
                  bool hxc_l_tmp_short_circuit_load_result_n2499 = hxc_l_tmp_short_circuit_result_n706;
                  hxc_string hxc_l_tmp_conditional_managed_result_n708 = { 0 };
                  if (hxc_l_tmp_short_circuit_load_result_n2499)
                  {
                    hxc_l_tmp_conditional_managed_result_n708 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                    if (hxc_string_retain(hxc_l_tmp_conditional_managed_result_n708) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                  }
                  else
                  {
                    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2500 = hxc_l_levelView_h13a3dcf678d7;
                    hxc_l_gc_roots[709] = (const void *)hxc_l_tmp_load_result_n2500;
                    if (hxc_l_tmp_load_result_n2500 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2501 = (*hxc_l_tmp_load_result_n2500).hxc_levelPresentation;
                    hxc_l_gc_roots[710] = (const void *)hxc_l_tmp_class_field_load_result_n2501;
                    if (hxc_l_tmp_class_field_load_result_n2501 == NULL)
                    {
                      abort();
                    }
                    hxc_string hxc_l_tmp_load_result_n2502 = hxc_l_activeDialogue;
                    struct hxc_optional_caxecraft_app_ConversationState hxc_l_tmp_load_result_n2503 = hxc_l_conversation;
                    if (!hxc_l_tmp_load_result_n2503.hxc_has_value)
                    {
                      abort();
                    }
                    hxc_string hxc_l_tmp_instance_call_result_n2506 = hxc_caxecraft_content_RuntimeLevelPresentation_dialogueSpeaker(hxc_l_tmp_class_field_load_result_n2501, hxc_l_tmp_load_result_n2502, hxc_l_tmp_load_result_n2503.hxc_value.hxc_lineIndex);
                    hxc_l_tmp_conditional_managed_result_n708 = hxc_l_tmp_instance_call_result_n2506;
                  }
                  hxc_string hxc_l_tmp_conditional_managed_move_result_n2507 = hxc_l_tmp_conditional_managed_result_n708;
                  hxc_l_conversationSpeaker = hxc_l_tmp_conditional_managed_move_result_n2507;
                  enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n2508 = hxc_l_screen;
                  enum hxc_caxecraft_app_LevelProblemReader hxc_l_tmp_call_result_n2510 = hxc_caxecraft_app_LevelProblem_levelProblemReader(hxc_l_tmp_load_result_n2508, hxc_l_selectedMode);
                  enum hxc_caxecraft_app_LevelProblemReader hxc_l_problemReader = hxc_l_tmp_call_result_n2510;
                  struct hxc_array_ref *hxc_l_tmp_load_result_n2511 = hxc_l_enemies;
                  double hxc_l_tmp_record_field_load_result_n2512 = hxc_l_character.hxc_body.hxc_x;
                  enum hxc_caxecraft_app_EnemyAlert hxc_l_tmp_call_result_n2514 = hxc_caxecraft_app_EnemyRoster_alertEnemy(hxc_l_tmp_load_result_n2511, hxc_l_tmp_record_field_load_result_n2512, hxc_l_character.hxc_body.hxc_z);
                  enum hxc_caxecraft_app_EnemyAlert hxc_l_enemyAlert = hxc_l_tmp_call_result_n2514;
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2515 = hxc_l_levelView_h13a3dcf678d7;
                  hxc_l_gc_roots[711] = (const void *)hxc_l_tmp_load_result_n2515;
                  if (hxc_l_tmp_load_result_n2515 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2516 = (*hxc_l_tmp_load_result_n2515).hxc_levelPresentation;
                  hxc_l_gc_roots[712] = (const void *)hxc_l_tmp_class_field_load_result_n2516;
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_levelView1_h139108149233 = hxc_l_tmp_class_field_load_result_n2516;
                  hxc_string hxc_l_enemyAlertWords_h035dd22b6688 = { 0 };
                  switch (hxc_l_locale) {
                    case 0:
                      {
                        hxc_l_enemyAlertWords_h035dd22b6688 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                        if (hxc_string_retain(hxc_l_enemyAlertWords_h035dd22b6688) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        break;
                      }
                    case 1:
                      {
                        hxc_l_enemyAlertWords_h035dd22b6688 = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                        if (hxc_string_retain(hxc_l_enemyAlertWords_h035dd22b6688) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        break;
                      }
                    default:
                      {
                        hxc_l_enemyAlertWords_h035dd22b6688 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                        if (hxc_string_retain(hxc_l_enemyAlertWords_h035dd22b6688) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        break;
                      }
                  }
                  hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n2518 = hxc_l_enemyAlertWords_h035dd22b6688;
                  hxc_l_tmp_managed_flow_owner_n713 = hxc_l_tmp_managed_flow_carrier_move_result_n2518;
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n2519 = hxc_l_levelView1_h139108149233;
                  hxc_l_gc_roots[713] = (const void *)hxc_l_tmp_load_result_n2519;
                  enum hxc_caxecraft_app_EnemyAlert hxc_l_tmp_load_result_n2520 = hxc_l_enemyAlert;
                  hxc_string hxc_l_tmp_call_result_n2522 = hxc_caxecraft_app_EnemyRoster_enemyAlertText(hxc_l_tmp_load_result_n2519, hxc_l_tmp_load_result_n2520, hxc_l_tmp_managed_flow_owner_n713);
                  hxc_l_enemyAlertWords_h0ba1c40d7365 = hxc_l_tmp_call_result_n2522;
                  hxc_string hxc_l_tmp_load_result_n2523 = hxc_l_enemyAlertWords_h0ba1c40d7365;
                  if (hxc_l_tmp_load_result_n2523.data == NULL)
                  {
                    abort();
                  }
                  int32_t hxc_l_tmp_string_length_result_n2524;
                  if (hxc_string_haxe_length(hxc_l_tmp_load_result_n2523, &hxc_l_tmp_string_length_result_n2524) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_l_enemyAlertIsShown = hxc_l_tmp_string_length_result_n2524 > 0;
                  double hxc_l_tmp_record_field_x_n716 = hxc_l_character.hxc_body.hxc_x;
                  double hxc_l_tmp_record_field_z_n717 = hxc_l_character.hxc_body.hxc_z;
                  struct hxc_caxecraft_domain_VitalsState hxc_l_tmp_record_field_vitals_n718 = hxc_l_character.hxc_vitals;
                  struct hxc_optional_caxecraft_domain_AquaticEquipment hxc_l_tmp_load_result_n2528 = hxc_l_wornEquipment;
                  int32_t hxc_l_tmp_conditional_result_n719 = 0;
                  if (!hxc_l_tmp_load_result_n2528.hxc_has_value)
                  {
                    hxc_l_tmp_conditional_result_n719 = -1;
                  }
                  else
                  {
                    struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n2529 = hxc_l_contentRegistry;
                    hxc_l_gc_roots[714] = (const void *)hxc_l_tmp_load_result_n2529;
                    if (hxc_l_tmp_load_result_n2529 == NULL)
                    {
                      abort();
                    }
                    struct hxc_optional_caxecraft_domain_AquaticEquipment hxc_l_tmp_load_result_n2530 = hxc_l_wornEquipment;
                    if (!hxc_l_tmp_load_result_n2530.hxc_has_value)
                    {
                      abort();
                    }
                    int32_t hxc_l_tmp_instance_call_result_n2533 = hxc_caxecraft_content_RuntimeContentRegistry_itemStorageCode(hxc_l_tmp_load_result_n2529, hxc_l_tmp_load_result_n2530.hxc_value.hxc_item);
                    hxc_l_tmp_conditional_result_n719 = hxc_l_tmp_instance_call_result_n2533;
                  }
                  int32_t hxc_l_tmp_conditional_load_result_n2534 = hxc_l_tmp_conditional_result_n719;
                  int32_t hxc_l_tmp_load_result_n2535 = hxc_l_aquaticEquipmentFrames;
                  bool hxc_l_tmp_load_result_n2536 = hxc_l_running;
                  struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n2537 = hxc_l_session;
                  hxc_l_gc_roots[715] = (const void *)hxc_l_tmp_load_result_n2537;
                  if (hxc_l_tmp_load_result_n2537 == NULL)
                  {
                    abort();
                  }
                  bool hxc_l_tmp_class_field_load_result_n2538 = (*hxc_l_tmp_load_result_n2537).hxc_playerFlies;
                  bool hxc_l_tmp_record_field_load_result_n2539 = hxc_l_character.hxc_aquatic.hxc_headSubmerged;
                  int32_t hxc_l_tmp_record_field_load_result_n2540 = hxc_l_character.hxc_aquatic.hxc_breathTicks;
                  int32_t hxc_l_tmp_record_field_load_result_n2541 = hxc_l_character.hxc_aquaticProfile.hxc_maximumBreathTicks;
                  struct hxc_caxecraft_domain_VitalsState hxc_l_tmp_record_field_vitals_load_result_n2542 = hxc_l_tmp_record_field_vitals_n718;
                  double hxc_l_tmp_record_field_x_load_result_n2543 = hxc_l_tmp_record_field_x_n716;
                  struct hxc_caxecraft_app_HudCharacterView hxc_l_hudView_h3804a2a48901 = (struct hxc_caxecraft_app_HudCharacterView){ .hxc_aquaticEquipmentCode = hxc_l_tmp_conditional_load_result_n2534, .hxc_aquaticEquipmentVisible = hxc_l_tmp_load_result_n2535 > 0, .hxc_breathTicks = hxc_l_tmp_record_field_load_result_n2540, .hxc_flying = hxc_l_tmp_class_field_load_result_n2538, .hxc_headSubmerged = hxc_l_tmp_record_field_load_result_n2539, .hxc_maximumBreathTicks = hxc_l_tmp_record_field_load_result_n2541, .hxc_running = hxc_l_tmp_load_result_n2536, .hxc_vitals = hxc_l_tmp_record_field_vitals_load_result_n2542, .hxc_x = hxc_l_tmp_record_field_x_load_result_n2543, .hxc_z = hxc_l_tmp_record_field_z_n717 };
                  bool hxc_l_tmp_record_field_placementBlocked_n721 = hxc_l_placementBlockedFrames > 0;
                  bool hxc_l_tmp_record_field_strikeHit_n722 = hxc_l_strikeHitFrames > 0;
                  bool hxc_l_tmp_record_field_enemyDefeated_n723 = hxc_l_enemyDefeatedFrames > 0;
                  struct hxc_caxecraft_app_ShortSigns *hxc_l_tmp_load_result_n2549 = hxc_l_shortSigns;
                  if (hxc_l_tmp_load_result_n2549 == NULL)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_instance_call_result_n2550 = hxc_caxecraft_app_ShortSigns_answerSign(hxc_l_tmp_load_result_n2549);
                  hxc_string hxc_l_tmp_record_field_answerSign_n724 = hxc_l_tmp_instance_call_result_n2550;
                  struct hxc_caxecraft_app_ShortSigns *hxc_l_tmp_load_result_n2551 = hxc_l_shortSigns;
                  hxc_string hxc_l_tmp_instance_call_result_n2553 = hxc_caxecraft_app_ShortSigns_goalSign(hxc_l_tmp_load_result_n2551, hxc_l_enemyAlertIsShown);
                  hxc_string hxc_l_tmp_record_field_goalSign_n725 = hxc_l_tmp_instance_call_result_n2553;
                  bool hxc_l_tmp_record_field_pickedUp_n726 = hxc_l_pickupFrames > 0;
                  int32_t hxc_l_tmp_record_field_pickupAmount_n727 = hxc_l_pickupAmount;
                  int32_t hxc_l_tmp_record_field_inventoryFullReason_n728 = hxc_l_inventoryFullReason;
                  int32_t hxc_l_tmp_record_field_recoveryDecision_n729 = hxc_l_recoveryFeedback;
                  bool hxc_l_tmp_record_field_recoveryVisible_n730 = hxc_l_recoveryFeedbackFrames > 0;
                  struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n2559 = hxc_l_levelProblems;
                  if (hxc_l_tmp_load_result_n2559 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n2560 = hxc_l_uiCatalog;
                  hxc_l_gc_roots[716] = (const void *)hxc_l_tmp_load_result_n2560;
                  int32_t hxc_l_tmp_load_result_n2561 = hxc_l_locale;
                  hxc_string hxc_l_tmp_instance_call_result_n2563 = hxc_caxecraft_app_LevelProblemBoard_text(hxc_l_tmp_load_result_n2559, hxc_l_tmp_load_result_n2560, hxc_l_tmp_load_result_n2561, hxc_l_problemReader);
                  hxc_string hxc_l_tmp_record_field_levelProblem_n731 = hxc_l_tmp_instance_call_result_n2563;
                  hxc_l_gc_roots[717] = (const void *)hxc_l_session;
                  struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_tmp_instance_call_result_n2565 = hxc_caxecraft_domain_GameSession_ruleFailure(hxc_l_session);
                  hxc_l_tmp_optional_null_equality_owner_n732 = hxc_l_tmp_instance_call_result_n2565;
                  struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_tmp_optional_null_equality_borrow_result_n2566 = hxc_l_tmp_optional_null_equality_owner_n732;
                  bool hxc_l_tmp_short_circuit_result_n733 = hxc_l_tmp_optional_null_equality_borrow_result_n2566.hxc_has_value;
                  if (hxc_l_tmp_optional_null_equality_borrow_result_n2566.hxc_has_value)
                  {
                    struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n2567 = hxc_l_levelProblems;
                    if (hxc_l_tmp_load_result_n2567 == NULL)
                    {
                      abort();
                    }
                    struct hxc_optional_caxecraft_app_LevelProblem hxc_l_tmp_instance_call_result_n2568 = hxc_caxecraft_app_LevelProblemBoard_current(hxc_l_tmp_load_result_n2567);
                    hxc_l_tmp_optional_null_equality_owner_n734 = hxc_l_tmp_instance_call_result_n2568;
                    hxc_l_tmp_short_circuit_result_n733 = !hxc_l_tmp_optional_null_equality_owner_n734.hxc_has_value;
                    hxc_optional_ec65b701_destroy(&hxc_l_tmp_optional_null_equality_owner_n734);
                  }
                  bool hxc_l_tmp_short_circuit_load_result_n2570 = hxc_l_tmp_short_circuit_result_n733;
                  hxc_string hxc_l_tmp_conditional_managed_result_n735 = { 0 };
                  if (hxc_l_tmp_short_circuit_load_result_n2570)
                  {
                    struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n2571 = hxc_l_uiCatalog;
                    hxc_l_gc_roots[718] = (const void *)hxc_l_tmp_load_result_n2571;
                    int32_t hxc_l_tmp_load_result_n2572 = hxc_l_locale;
                    hxc_string hxc_l_tmp_call_result_n2574 = hxc_caxecraft_app_LevelProblem_stoppedLevelSign(hxc_l_tmp_load_result_n2571, hxc_l_tmp_load_result_n2572, hxc_l_problemReader);
                    hxc_l_tmp_conditional_managed_result_n735 = hxc_l_tmp_call_result_n2574;
                  }
                  else
                  {
                    hxc_l_tmp_conditional_managed_result_n735 = (hxc_string){ (const uint8_t *)"", 0, true, NULL };
                    if (hxc_string_retain(hxc_l_tmp_conditional_managed_result_n735) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                  }
                  hxc_string hxc_l_tmp_conditional_managed_move_result_n2575 = hxc_l_tmp_conditional_managed_result_n735;
                  hxc_string hxc_l_tmp_record_field_answerSign_load_result_n2576 = hxc_l_tmp_record_field_answerSign_n724;
                  bool hxc_l_tmp_record_field_enemyDefeated_load_result_n2577 = hxc_l_tmp_record_field_enemyDefeated_n723;
                  hxc_string hxc_l_tmp_record_field_goalSign_load_result_n2578 = hxc_l_tmp_record_field_goalSign_n725;
                  int32_t hxc_l_tmp_record_field_inventoryFullReason_load_result_n2579 = hxc_l_tmp_record_field_inventoryFullReason_n728;
                  hxc_string hxc_l_tmp_record_field_levelProblem_load_result_n2580 = hxc_l_tmp_record_field_levelProblem_n731;
                  bool hxc_l_tmp_record_field_pickedUp_load_result_n2581 = hxc_l_tmp_record_field_pickedUp_n726;
                  int32_t hxc_l_tmp_record_field_pickupAmount_load_result_n2582 = hxc_l_tmp_record_field_pickupAmount_n727;
                  bool hxc_l_tmp_record_field_placementBlocked_load_result_n2583 = hxc_l_tmp_record_field_placementBlocked_n721;
                  int32_t hxc_l_tmp_record_field_recoveryDecision_load_result_n2584 = hxc_l_tmp_record_field_recoveryDecision_n729;
                  bool hxc_l_tmp_record_field_recoveryVisible_load_result_n2585 = hxc_l_tmp_record_field_recoveryVisible_n730;
                  hxc_l_hudView1 = (struct hxc_caxecraft_app_HudFeedbackView){ .hxc_answerSign = hxc_l_tmp_record_field_answerSign_load_result_n2576, .hxc_enemyDefeated = hxc_l_tmp_record_field_enemyDefeated_load_result_n2577, .hxc_goalSign = hxc_l_tmp_record_field_goalSign_load_result_n2578, .hxc_inventoryFullReason = hxc_l_tmp_record_field_inventoryFullReason_load_result_n2579, .hxc_levelProblem = hxc_l_tmp_record_field_levelProblem_load_result_n2580, .hxc_pickedUp = hxc_l_tmp_record_field_pickedUp_load_result_n2581, .hxc_pickupAmount = hxc_l_tmp_record_field_pickupAmount_load_result_n2582, .hxc_placementBlocked = hxc_l_tmp_record_field_placementBlocked_load_result_n2583, .hxc_recoveryDecision = hxc_l_tmp_record_field_recoveryDecision_load_result_n2584, .hxc_recoveryVisible = hxc_l_tmp_record_field_recoveryVisible_load_result_n2585, .hxc_stoppedLevelSign = hxc_l_tmp_conditional_managed_move_result_n2575, .hxc_strikeHit = hxc_l_tmp_record_field_strikeHit_n722 };
                  struct hxc_caxecraft_app_PauseMenu *hxc_l_tmp_load_result_n2588 = hxc_l_pauseMenu;
                  if (hxc_l_tmp_load_result_n2588 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_app_PauseMenuView hxc_l_tmp_instance_call_result_n2589 = hxc_caxecraft_app_PauseMenu_view(hxc_l_tmp_load_result_n2588);
                  struct hxc_caxecraft_app_PauseMenuView hxc_l_hudView2 = hxc_l_tmp_instance_call_result_n2589;
                  struct hxc_caxecraft_audio_GameAudio *hxc_l_tmp_load_result_n2590 = hxc_l_audio;
                  hxc_l_gc_roots[719] = (const void *)hxc_l_tmp_load_result_n2590;
                  if (hxc_l_tmp_load_result_n2590 == NULL)
                  {
                    abort();
                  }
                  enum hxc_caxecraft_audio_SoundStatus hxc_l_tmp_instance_call_result_n2591 = hxc_caxecraft_audio_GameAudio_status(hxc_l_tmp_load_result_n2590);
                  enum hxc_caxecraft_audio_SoundStatus hxc_l_hudView3 = hxc_l_tmp_instance_call_result_n2591;
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2592 = hxc_l_levelView_h13a3dcf678d7;
                  hxc_l_gc_roots[720] = (const void *)hxc_l_tmp_load_result_n2592;
                  if (hxc_l_tmp_load_result_n2592 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2593 = (*hxc_l_tmp_load_result_n2592).hxc_levelPresentation;
                  hxc_l_gc_roots[721] = (const void *)hxc_l_tmp_class_field_load_result_n2593;
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_levelView1_hfc0430827dd2 = hxc_l_tmp_class_field_load_result_n2593;
                  hxc_string hxc_l_hudView4_hb5f7eba93562 = { 0 };
                  switch (hxc_l_locale) {
                    case 0:
                      {
                        hxc_l_hudView4_hb5f7eba93562 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                        if (hxc_string_retain(hxc_l_hudView4_hb5f7eba93562) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        break;
                      }
                    case 1:
                      {
                        hxc_l_hudView4_hb5f7eba93562 = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                        if (hxc_string_retain(hxc_l_hudView4_hb5f7eba93562) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        break;
                      }
                    default:
                      {
                        hxc_l_hudView4_hb5f7eba93562 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                        if (hxc_string_retain(hxc_l_hudView4_hb5f7eba93562) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        break;
                      }
                  }
                  hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n2595 = hxc_l_hudView4_hb5f7eba93562;
                  hxc_l_tmp_managed_flow_owner_n740 = hxc_l_tmp_managed_flow_carrier_move_result_n2595;
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n2596 = hxc_l_levelView1_hfc0430827dd2;
                  hxc_l_gc_roots[722] = (const void *)hxc_l_tmp_load_result_n2596;
                  if (hxc_l_tmp_load_result_n2596 == NULL)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_load_result_n2597 = hxc_l_conversationSpeaker;
                  hxc_string hxc_l_tmp_instance_call_result_n2599 = hxc_caxecraft_content_RuntimeLevelPresentation_speakerName(hxc_l_tmp_load_result_n2596, hxc_l_tmp_load_result_n2597, hxc_l_tmp_managed_flow_owner_n740);
                  hxc_l_hudView4_hfc2a4bff4afa = hxc_l_tmp_instance_call_result_n2599;
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2600 = hxc_l_levelView_h13a3dcf678d7;
                  hxc_l_gc_roots[723] = (const void *)hxc_l_tmp_load_result_n2600;
                  if (hxc_l_tmp_load_result_n2600 == NULL)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_instance_call_result_n2602 = hxc_caxecraft_app_PlayableLevelView_dialogueActorPresentationAsset(hxc_l_tmp_load_result_n2600, hxc_l_conversationSpeaker);
                  hxc_l_hudView5 = hxc_l_tmp_instance_call_result_n2602;
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2603 = hxc_l_levelView_h13a3dcf678d7;
                  hxc_l_gc_roots[724] = (const void *)hxc_l_tmp_load_result_n2603;
                  int32_t hxc_l_tmp_instance_call_result_n2605 = hxc_caxecraft_app_PlayableLevelView_dialogueActorPresentationCell(hxc_l_tmp_load_result_n2603, hxc_l_conversationSpeaker);
                  int32_t hxc_l_hudView6 = hxc_l_tmp_instance_call_result_n2605;
                  hxc_string hxc_l_hudView7 = { 0 };
                  if (hxc_l_availableInteractionPrompt == hxc_caxecraft_app_InteractionPrompt_UseInteractionPrompt)
                  {
                    hxc_string hxc_l_hudView_hc8ae0e1c4418 = { 0 };
                    switch (hxc_l_locale) {
                      case 0:
                        {
                          hxc_l_hudView_hc8ae0e1c4418 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                          if (hxc_string_retain(hxc_l_hudView_hc8ae0e1c4418) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          break;
                        }
                      case 1:
                        {
                          hxc_l_hudView_hc8ae0e1c4418 = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                          if (hxc_string_retain(hxc_l_hudView_hc8ae0e1c4418) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          break;
                        }
                      default:
                        {
                          hxc_l_hudView_hc8ae0e1c4418 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                          if (hxc_string_retain(hxc_l_hudView_hc8ae0e1c4418) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          break;
                        }
                    }
                    hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n2609 = hxc_l_hudView_hc8ae0e1c4418;
                    hxc_l_tmp_managed_flow_owner_n746 = hxc_l_tmp_managed_flow_carrier_move_result_n2609;
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n2610 = hxc_l_session;
                    hxc_l_gc_roots[725] = (const void *)hxc_l_tmp_load_result_n2610;
                    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2611 = hxc_l_levelView_h13a3dcf678d7;
                    hxc_l_gc_roots[726] = (const void *)hxc_l_tmp_load_result_n2611;
                    hxc_string hxc_l_tmp_call_result_n2613 = hxc_caxecraft_app_AvailableInteraction_usableObjectName(hxc_l_tmp_load_result_n2610, hxc_l_tmp_load_result_n2611, hxc_l_tmp_managed_flow_owner_n746);
                    hxc_l_hudView7 = hxc_l_tmp_call_result_n2613;
                    if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n746) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                  }
                  else
                  {
                    hxc_l_hudView7 = (hxc_string){ (const uint8_t *)"", 0, true, NULL };
                    if (hxc_string_retain(hxc_l_hudView7) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                  }
                  hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n2614 = hxc_l_hudView7;
                  hxc_l_tmp_managed_flow_owner_n747 = hxc_l_tmp_managed_flow_carrier_move_result_n2614;
                  struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n2615 = hxc_l_session;
                  hxc_l_gc_roots[727] = (const void *)hxc_l_tmp_load_result_n2615;
                  struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n2616 = hxc_l_uiCatalog;
                  hxc_l_gc_roots[728] = (const void *)hxc_l_tmp_load_result_n2616;
                  int32_t hxc_l_tmp_load_result_n2617 = hxc_l_locale;
                  int32_t hxc_l_tmp_load_result_n2618 = hxc_l_promptDevice;
                  double hxc_l_tmp_load_result_n2619 = hxc_l_lookX;
                  hxc_string hxc_l_tmp_call_result_n2621 = hxc_caxecraft_app_CompanionRenderer_companionNotice(hxc_l_tmp_load_result_n2615, hxc_l_tmp_load_result_n2616, hxc_l_tmp_load_result_n2617, hxc_l_tmp_load_result_n2618, hxc_l_tmp_load_result_n2619, hxc_l_lookZ);
                  hxc_l_hudView8 = hxc_l_tmp_call_result_n2621;
                  hxc_string hxc_l_locale1_ha73bb726f726 = { 0 };
                  switch (hxc_l_locale) {
                    case 0:
                      {
                        hxc_l_locale1_ha73bb726f726 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                        if (hxc_string_retain(hxc_l_locale1_ha73bb726f726) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        break;
                      }
                    case 1:
                      {
                        hxc_l_locale1_ha73bb726f726 = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                        if (hxc_string_retain(hxc_l_locale1_ha73bb726f726) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        break;
                      }
                    default:
                      {
                        hxc_l_locale1_ha73bb726f726 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                        if (hxc_string_retain(hxc_l_locale1_ha73bb726f726) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        break;
                      }
                  }
                  hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n2623 = hxc_l_locale1_ha73bb726f726;
                  hxc_l_tmp_managed_flow_owner_n750 = hxc_l_tmp_managed_flow_carrier_move_result_n2623;
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2624 = hxc_l_levelView_h13a3dcf678d7;
                  hxc_l_gc_roots[729] = (const void *)hxc_l_tmp_load_result_n2624;
                  if (hxc_l_tmp_load_result_n2624 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2625 = (*hxc_l_tmp_load_result_n2624).hxc_levelPresentation;
                  hxc_l_gc_roots[730] = (const void *)hxc_l_tmp_class_field_load_result_n2625;
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_this_hc74500cc79b3 = hxc_l_tmp_class_field_load_result_n2625;
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n2626 = hxc_l_this_hc74500cc79b3;
                  hxc_l_gc_roots[731] = (const void *)hxc_l_tmp_load_result_n2626;
                  if (hxc_l_tmp_load_result_n2626 == NULL)
                  {
                    abort();
                  }
                  hxc_l_gc_roots[732] = (const void *)hxc_l_this_hc74500cc79b3;
                  struct hxc_caxecraft_scenario_ScenarioText hxc_l_tmp_class_field_load_result_n2628 = (*hxc_l_this_hc74500cc79b3).hxc_title;
                  hxc_string hxc_l_tmp_instance_call_result_n2630 = hxc_caxecraft_content_RuntimeLevelPresentation_resolve(hxc_l_tmp_load_result_n2626, hxc_l_tmp_class_field_load_result_n2628, hxc_l_tmp_managed_flow_owner_n750);
                  hxc_l_hudView9 = hxc_l_tmp_instance_call_result_n2630;
                  hxc_string hxc_l_locale1_h5b7d6c3888ee = { 0 };
                  switch (hxc_l_locale) {
                    case 0:
                      {
                        hxc_l_locale1_h5b7d6c3888ee = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                        if (hxc_string_retain(hxc_l_locale1_h5b7d6c3888ee) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        break;
                      }
                    case 1:
                      {
                        hxc_l_locale1_h5b7d6c3888ee = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                        if (hxc_string_retain(hxc_l_locale1_h5b7d6c3888ee) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        break;
                      }
                    default:
                      {
                        hxc_l_locale1_h5b7d6c3888ee = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                        if (hxc_string_retain(hxc_l_locale1_h5b7d6c3888ee) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        break;
                      }
                  }
                  hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n2632 = hxc_l_locale1_h5b7d6c3888ee;
                  hxc_l_tmp_managed_flow_owner_n754 = hxc_l_tmp_managed_flow_carrier_move_result_n2632;
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2633 = hxc_l_levelView_h13a3dcf678d7;
                  hxc_l_gc_roots[733] = (const void *)hxc_l_tmp_load_result_n2633;
                  if (hxc_l_tmp_load_result_n2633 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2634 = (*hxc_l_tmp_load_result_n2633).hxc_levelPresentation;
                  hxc_l_gc_roots[734] = (const void *)hxc_l_tmp_class_field_load_result_n2634;
                  if (hxc_l_tmp_class_field_load_result_n2634 == NULL)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_load_result_n2635 = hxc_l_currentObjectiveId;
                  hxc_string hxc_l_tmp_instance_call_result_n2637 = hxc_caxecraft_content_RuntimeLevelPresentation_objectiveTitle(hxc_l_tmp_class_field_load_result_n2634, hxc_l_tmp_load_result_n2635, hxc_l_tmp_managed_flow_owner_n754);
                  hxc_l_hudView10 = hxc_l_tmp_instance_call_result_n2637;
                  bool hxc_l_tmp_string_null_equality_result_n757 = hxc_l_latestJournalId.data != NULL;
                  bool hxc_l_hudView11 = hxc_l_tmp_string_null_equality_result_n757;
                  hxc_string hxc_l_hudView12 = { 0 };
                  bool hxc_l_tmp_string_null_equality_result_n759 = hxc_l_latestJournalId.data == NULL;
                  if (hxc_l_tmp_string_null_equality_result_n759)
                  {
                    hxc_l_hudView12 = (hxc_string){ (const uint8_t *)"", 0, true, NULL };
                    if (hxc_string_retain(hxc_l_hudView12) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                  }
                  else
                  {
                    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2642 = hxc_l_levelView_h13a3dcf678d7;
                    hxc_l_gc_roots[735] = (const void *)hxc_l_tmp_load_result_n2642;
                    if (hxc_l_tmp_load_result_n2642 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2643 = (*hxc_l_tmp_load_result_n2642).hxc_levelPresentation;
                    hxc_l_gc_roots[736] = (const void *)hxc_l_tmp_class_field_load_result_n2643;
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_levelView_hd9657bb67ab6 = hxc_l_tmp_class_field_load_result_n2643;
                    hxc_string hxc_l_hudView_h06e447e7a9be = { 0 };
                    switch (hxc_l_locale) {
                      case 0:
                        {
                          hxc_l_hudView_h06e447e7a9be = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                          if (hxc_string_retain(hxc_l_hudView_h06e447e7a9be) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          break;
                        }
                      case 1:
                        {
                          hxc_l_hudView_h06e447e7a9be = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                          if (hxc_string_retain(hxc_l_hudView_h06e447e7a9be) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          break;
                        }
                      default:
                        {
                          hxc_l_hudView_h06e447e7a9be = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                          if (hxc_string_retain(hxc_l_hudView_h06e447e7a9be) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          break;
                        }
                    }
                    hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n2645 = hxc_l_hudView_h06e447e7a9be;
                    hxc_l_tmp_managed_flow_owner_n762 = hxc_l_tmp_managed_flow_carrier_move_result_n2645;
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n2646 = hxc_l_levelView_hd9657bb67ab6;
                    hxc_l_gc_roots[737] = (const void *)hxc_l_tmp_load_result_n2646;
                    if (hxc_l_tmp_load_result_n2646 == NULL)
                    {
                      abort();
                    }
                    hxc_string hxc_l_tmp_load_result_n2647 = hxc_l_latestJournalId;
                    hxc_string hxc_l_tmp_instance_call_result_n2649 = hxc_caxecraft_content_RuntimeLevelPresentation_journalTitle(hxc_l_tmp_load_result_n2646, hxc_l_tmp_load_result_n2647, hxc_l_tmp_managed_flow_owner_n762);
                    hxc_l_hudView12 = hxc_l_tmp_instance_call_result_n2649;
                    if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n762) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                  }
                  hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n2650 = hxc_l_hudView12;
                  hxc_l_tmp_managed_flow_owner_n763 = hxc_l_tmp_managed_flow_carrier_move_result_n2650;
                  hxc_string hxc_l_hudView13 = { 0 };
                  bool hxc_l_tmp_string_null_equality_result_n765 = hxc_l_latestJournalId.data == NULL;
                  if (hxc_l_tmp_string_null_equality_result_n765)
                  {
                    hxc_l_hudView13 = (hxc_string){ (const uint8_t *)"", 0, true, NULL };
                    if (hxc_string_retain(hxc_l_hudView13) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                  }
                  else
                  {
                    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2653 = hxc_l_levelView_h13a3dcf678d7;
                    hxc_l_gc_roots[738] = (const void *)hxc_l_tmp_load_result_n2653;
                    if (hxc_l_tmp_load_result_n2653 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2654 = (*hxc_l_tmp_load_result_n2653).hxc_levelPresentation;
                    hxc_l_gc_roots[739] = (const void *)hxc_l_tmp_class_field_load_result_n2654;
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_levelView_hef257d6dffd0 = hxc_l_tmp_class_field_load_result_n2654;
                    hxc_string hxc_l_hudView_h9dcd7dc93e60 = { 0 };
                    switch (hxc_l_locale) {
                      case 0:
                        {
                          hxc_l_hudView_h9dcd7dc93e60 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                          if (hxc_string_retain(hxc_l_hudView_h9dcd7dc93e60) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          break;
                        }
                      case 1:
                        {
                          hxc_l_hudView_h9dcd7dc93e60 = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                          if (hxc_string_retain(hxc_l_hudView_h9dcd7dc93e60) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          break;
                        }
                      default:
                        {
                          hxc_l_hudView_h9dcd7dc93e60 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                          if (hxc_string_retain(hxc_l_hudView_h9dcd7dc93e60) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          break;
                        }
                    }
                    hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n2656 = hxc_l_hudView_h9dcd7dc93e60;
                    hxc_l_tmp_managed_flow_owner_n768 = hxc_l_tmp_managed_flow_carrier_move_result_n2656;
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n2657 = hxc_l_levelView_hef257d6dffd0;
                    hxc_l_gc_roots[740] = (const void *)hxc_l_tmp_load_result_n2657;
                    if (hxc_l_tmp_load_result_n2657 == NULL)
                    {
                      abort();
                    }
                    hxc_string hxc_l_tmp_load_result_n2658 = hxc_l_latestJournalId;
                    hxc_string hxc_l_tmp_instance_call_result_n2660 = hxc_caxecraft_content_RuntimeLevelPresentation_journalBody(hxc_l_tmp_load_result_n2657, hxc_l_tmp_load_result_n2658, hxc_l_tmp_managed_flow_owner_n768);
                    hxc_l_hudView13 = hxc_l_tmp_instance_call_result_n2660;
                    if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n768) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                  }
                  hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n2661 = hxc_l_hudView13;
                  hxc_l_tmp_managed_flow_owner_n769 = hxc_l_tmp_managed_flow_carrier_move_result_n2661;
                  bool hxc_l_tmp_load_result_n2662 = hxc_l_debugHudVisible;
                  int32_t hxc_l_tmp_load_result_n2663 = hxc_l_totalVisible;
                  int32_t hxc_l_tmp_load_result_n2664 = hxc_l_totalDrawCalls;
                  int32_t hxc_l_tmp_load_result_n2665 = hxc_l_frameCount;
                  int32_t hxc_l_tmp_load_result_n2666 = hxc_l_completedTicks;
                  struct hxc_caxecraft_app_HudCharacterView hxc_l_tmp_load_result_n2668 = hxc_l_hudView_h3804a2a48901;
                  struct hxc_caxecraft_app_HudFeedbackView hxc_l_tmp_record_field_feedback_owner_n771 = hxc_l_hudView1;
                  if (hxc_record_e3c01207_retain(&hxc_l_tmp_record_field_feedback_owner_n771) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_app_HudFeedbackView hxc_l_tmp_record_field_feedback_owned_load_result_n2670 = hxc_l_tmp_record_field_feedback_owner_n771;
                  bool hxc_l_tmp_load_result_n2671 = hxc_l_paused;
                  struct hxc_caxecraft_app_PauseMenuView hxc_l_tmp_load_result_n2672 = hxc_l_hudView2;
                  enum hxc_caxecraft_audio_SoundStatus hxc_l_tmp_load_result_n2673 = hxc_l_hudView3;
                  bool hxc_l_tmp_load_result_n2674 = hxc_l_captured;
                  int32_t hxc_l_tmp_load_result_n2675 = hxc_l_promptDevice;
                  struct hxc_caxecraft_domain_RaycastHit hxc_l_tmp_load_result_n2676 = hxc_l_hit;
                  int32_t hxc_l_tmp_load_result_n2677 = hxc_l_selectedMode;
                  int32_t hxc_l_tmp_load_result_n2678 = hxc_l_locale;
                  struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_field_inventory_owner_n772 = hxc_l_inventory;
                  if (hxc_record_87f21908_retain(&hxc_l_tmp_record_field_inventory_owner_n772) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_field_inventory_owned_load_result_n2680 = hxc_l_tmp_record_field_inventory_owner_n772;
                  struct hxc_optional_caxecraft_app_ConversationState hxc_l_tmp_load_result_n2681 = hxc_l_conversation;
                  hxc_string hxc_l_tmp_record_field_activeDialogue_owner_n773 = hxc_l_activeDialogue;
                  if (hxc_string_retain(hxc_l_tmp_record_field_activeDialogue_owner_n773) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_record_field_activeDialogue_owned_load_result_n2683 = hxc_l_tmp_record_field_activeDialogue_owner_n773;
                  hxc_string hxc_l_tmp_record_field_conversationSpeaker_owner_n774 = hxc_l_conversationSpeaker;
                  if (hxc_string_retain(hxc_l_tmp_record_field_conversationSpeaker_owner_n774) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_record_field_conversationSpeaker_owned_load_result_n2685 = hxc_l_tmp_record_field_conversationSpeaker_owner_n774;
                  hxc_string hxc_l_tmp_record_field_conversationSpeakerName_owner_n775 = hxc_l_hudView4_hfc2a4bff4afa;
                  if (hxc_string_retain(hxc_l_tmp_record_field_conversationSpeakerName_owner_n775) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_record_field_conversationSpeakerName_owned_load_result_n2687 = hxc_l_tmp_record_field_conversationSpeakerName_owner_n775;
                  hxc_string hxc_l_tmp_record_field_conversationPortraitAsset_owner_n776 = hxc_l_hudView5;
                  if (hxc_string_retain(hxc_l_tmp_record_field_conversationPortraitAsset_owner_n776) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_record_field_conversationPortraitAsset_owned_load_result_n2689 = hxc_l_tmp_record_field_conversationPortraitAsset_owner_n776;
                  int32_t hxc_l_tmp_load_result_n2690 = hxc_l_hudView6;
                  enum hxc_caxecraft_app_InteractionPrompt hxc_l_tmp_load_result_n2691 = hxc_l_availableInteractionPrompt;
                  hxc_string hxc_l_tmp_record_field_interactionName_owner_n777 = hxc_l_tmp_managed_flow_owner_n747;
                  if (hxc_string_retain(hxc_l_tmp_record_field_interactionName_owner_n777) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_record_field_interactionName_owned_load_result_n2693 = hxc_l_tmp_record_field_interactionName_owner_n777;
                  hxc_string hxc_l_tmp_record_field_companionNotice_owner_n778 = hxc_l_hudView8;
                  if (hxc_string_retain(hxc_l_tmp_record_field_companionNotice_owner_n778) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_record_field_companionNotice_owned_load_result_n2695 = hxc_l_tmp_record_field_companionNotice_owner_n778;
                  enum hxc_caxecraft_app_EnemyAlert hxc_l_tmp_load_result_n2696 = hxc_l_enemyAlert;
                  hxc_string hxc_l_tmp_record_field_enemyAlertText_owner_n779 = hxc_l_enemyAlertWords_h0ba1c40d7365;
                  if (hxc_string_retain(hxc_l_tmp_record_field_enemyAlertText_owner_n779) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_record_field_enemyAlertText_owned_load_result_n2698 = hxc_l_tmp_record_field_enemyAlertText_owner_n779;
                  hxc_string hxc_l_tmp_record_field_levelTitle_owner_n780 = hxc_l_hudView9;
                  if (hxc_string_retain(hxc_l_tmp_record_field_levelTitle_owner_n780) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_record_field_levelTitle_owned_load_result_n2700 = hxc_l_tmp_record_field_levelTitle_owner_n780;
                  hxc_string hxc_l_tmp_record_field_objectiveTitle_owner_n781 = hxc_l_hudView10;
                  if (hxc_string_retain(hxc_l_tmp_record_field_objectiveTitle_owner_n781) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_record_field_objectiveTitle_owned_load_result_n2702 = hxc_l_tmp_record_field_objectiveTitle_owner_n781;
                  bool hxc_l_tmp_load_result_n2703 = hxc_l_hudView11;
                  hxc_string hxc_l_tmp_record_field_journalTitle_owner_n782 = hxc_l_tmp_managed_flow_owner_n763;
                  if (hxc_string_retain(hxc_l_tmp_record_field_journalTitle_owner_n782) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_record_field_journalTitle_owned_load_result_n2705 = hxc_l_tmp_record_field_journalTitle_owner_n782;
                  hxc_string hxc_l_tmp_record_field_journalBody_owner_n783 = hxc_l_tmp_managed_flow_owner_n769;
                  if (hxc_string_retain(hxc_l_tmp_record_field_journalBody_owner_n783) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_record_field_journalBody_owned_load_result_n2707 = hxc_l_tmp_record_field_journalBody_owner_n783;
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2708 = hxc_l_levelView_h13a3dcf678d7;
                  hxc_l_gc_roots[741] = (const void *)hxc_l_tmp_load_result_n2708;
                  if (hxc_l_tmp_load_result_n2708 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2709 = (*hxc_l_tmp_load_result_n2708).hxc_levelPresentation;
                  hxc_l_gc_roots[742] = (const void *)hxc_l_tmp_class_field_load_result_n2709;
                  hxc_l_gc_roots[743] = (const void *)(struct hxc_caxecraft_app_HudView){ .hxc_activeDialogue = hxc_l_tmp_record_field_activeDialogue_owned_load_result_n2683, .hxc_character = hxc_l_tmp_load_result_n2668, .hxc_companionNotice = hxc_l_tmp_record_field_companionNotice_owned_load_result_n2695, .hxc_conversation = hxc_l_tmp_load_result_n2681, .hxc_conversationPortraitAsset = hxc_l_tmp_record_field_conversationPortraitAsset_owned_load_result_n2689, .hxc_conversationPortraitCell = hxc_l_tmp_load_result_n2690, .hxc_conversationSpeaker = hxc_l_tmp_record_field_conversationSpeaker_owned_load_result_n2685, .hxc_conversationSpeakerName = hxc_l_tmp_record_field_conversationSpeakerName_owned_load_result_n2687, .hxc_debugMetricsVisible = hxc_l_tmp_load_result_n2662, .hxc_enemyAlert = hxc_l_tmp_load_result_n2696, .hxc_enemyAlertText = hxc_l_tmp_record_field_enemyAlertText_owned_load_result_n2698, .hxc_feedback = hxc_l_tmp_record_field_feedback_owned_load_result_n2670, .hxc_hasJournal = hxc_l_tmp_load_result_n2703, .hxc_hit = hxc_l_tmp_load_result_n2676, .hxc_interactionName = hxc_l_tmp_record_field_interactionName_owned_load_result_n2693, .hxc_interactionPrompt = hxc_l_tmp_load_result_n2691, .hxc_inventory = hxc_l_tmp_record_field_inventory_owned_load_result_n2680, .hxc_journalBody = hxc_l_tmp_record_field_journalBody_owned_load_result_n2707, .hxc_journalTitle = hxc_l_tmp_record_field_journalTitle_owned_load_result_n2705, .hxc_levelTitle = hxc_l_tmp_record_field_levelTitle_owned_load_result_n2700, .hxc_locale = hxc_l_tmp_load_result_n2678, .hxc_metrics = (struct hxc_caxecraft_app_HudMetricsView){ .hxc_completedTicks = hxc_l_tmp_load_result_n2666, .hxc_drawCalls = hxc_l_tmp_load_result_n2664, .hxc_renderedFrames = hxc_l_tmp_load_result_n2665, .hxc_visibleBlocks = hxc_l_tmp_load_result_n2663 }, .hxc_mode = hxc_l_tmp_load_result_n2677, .hxc_objectiveTitle = hxc_l_tmp_record_field_objectiveTitle_owned_load_result_n2702, .hxc_pauseMenu = hxc_l_tmp_load_result_n2672, .hxc_paused = hxc_l_tmp_load_result_n2671, .hxc_pointerCaptured = hxc_l_tmp_load_result_n2674, .hxc_presentation = hxc_l_tmp_class_field_load_result_n2709, .hxc_promptDevice = hxc_l_tmp_load_result_n2675, .hxc_soundStatus = hxc_l_tmp_load_result_n2673 }.hxc_presentation;
                  hxc_l_hudView_h891c64cb9733 = (struct hxc_caxecraft_app_HudView){ .hxc_activeDialogue = hxc_l_tmp_record_field_activeDialogue_owned_load_result_n2683, .hxc_character = hxc_l_tmp_load_result_n2668, .hxc_companionNotice = hxc_l_tmp_record_field_companionNotice_owned_load_result_n2695, .hxc_conversation = hxc_l_tmp_load_result_n2681, .hxc_conversationPortraitAsset = hxc_l_tmp_record_field_conversationPortraitAsset_owned_load_result_n2689, .hxc_conversationPortraitCell = hxc_l_tmp_load_result_n2690, .hxc_conversationSpeaker = hxc_l_tmp_record_field_conversationSpeaker_owned_load_result_n2685, .hxc_conversationSpeakerName = hxc_l_tmp_record_field_conversationSpeakerName_owned_load_result_n2687, .hxc_debugMetricsVisible = hxc_l_tmp_load_result_n2662, .hxc_enemyAlert = hxc_l_tmp_load_result_n2696, .hxc_enemyAlertText = hxc_l_tmp_record_field_enemyAlertText_owned_load_result_n2698, .hxc_feedback = hxc_l_tmp_record_field_feedback_owned_load_result_n2670, .hxc_hasJournal = hxc_l_tmp_load_result_n2703, .hxc_hit = hxc_l_tmp_load_result_n2676, .hxc_interactionName = hxc_l_tmp_record_field_interactionName_owned_load_result_n2693, .hxc_interactionPrompt = hxc_l_tmp_load_result_n2691, .hxc_inventory = hxc_l_tmp_record_field_inventory_owned_load_result_n2680, .hxc_journalBody = hxc_l_tmp_record_field_journalBody_owned_load_result_n2707, .hxc_journalTitle = hxc_l_tmp_record_field_journalTitle_owned_load_result_n2705, .hxc_levelTitle = hxc_l_tmp_record_field_levelTitle_owned_load_result_n2700, .hxc_locale = hxc_l_tmp_load_result_n2678, .hxc_metrics = (struct hxc_caxecraft_app_HudMetricsView){ .hxc_completedTicks = hxc_l_tmp_load_result_n2666, .hxc_drawCalls = hxc_l_tmp_load_result_n2664, .hxc_renderedFrames = hxc_l_tmp_load_result_n2665, .hxc_visibleBlocks = hxc_l_tmp_load_result_n2663 }, .hxc_mode = hxc_l_tmp_load_result_n2677, .hxc_objectiveTitle = hxc_l_tmp_record_field_objectiveTitle_owned_load_result_n2702, .hxc_pauseMenu = hxc_l_tmp_load_result_n2672, .hxc_paused = hxc_l_tmp_load_result_n2671, .hxc_pointerCaptured = hxc_l_tmp_load_result_n2674, .hxc_presentation = hxc_l_tmp_class_field_load_result_n2709, .hxc_promptDevice = hxc_l_tmp_load_result_n2675, .hxc_soundStatus = hxc_l_tmp_load_result_n2673 };
                  struct hxc_caxecraft_app_UiText *hxc_l_tmp_load_result_n2711 = hxc_l_ui;
                  hxc_l_gc_roots[744] = (const void *)hxc_l_tmp_load_result_n2711;
                  struct hxc_caxecraft_app_HudView hxc_l_tmp_load_result_n2712 = hxc_l_hudView_h891c64cb9733;
                  hxc_l_gc_roots[745] = (const void *)hxc_l_tmp_load_result_n2712.hxc_presentation;
                  struct hxc_caxecraft_app_HudResources hxc_l_tmp_load_result_n2713 = hxc_l_hudResources;
                  struct hxc_caxecraft_app_RuntimeTextureAtlasCatalog *hxc_l_tmp_load_result_n2714 = hxc_l_runtimeTextures;
                  hxc_l_gc_roots[746] = (const void *)hxc_l_tmp_load_result_n2714;
                  struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n2715 = hxc_l_contentRegistry;
                  hxc_l_gc_roots[747] = (const void *)hxc_l_tmp_load_result_n2715;
                  hxc_l_gc_roots[748] = (const void *)hxc_l_uiCatalog;
                  hxc_caxecraft_app_CaxecraftApp_drawHud(hxc_l_tmp_load_result_n2711, hxc_l_tmp_load_result_n2712, hxc_l_tmp_load_result_n2713, hxc_l_tmp_load_result_n2714, hxc_l_tmp_load_result_n2715, hxc_l_uiCatalog);
                  hxc_record_3b7921c3_destroy(&hxc_l_hudView_h891c64cb9733);
                  if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n769) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n763) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  if (hxc_string_release(&hxc_l_hudView10) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n754) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  if (hxc_string_release(&hxc_l_hudView9) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n750) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  if (hxc_string_release(&hxc_l_hudView8) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n747) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  if (hxc_string_release(&hxc_l_hudView5) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  if (hxc_string_release(&hxc_l_hudView4_hfc2a4bff4afa) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n740) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_record_e3c01207_destroy(&hxc_l_hudView1);
                  hxc_optional_6514a383_destroy(&hxc_l_tmp_optional_null_equality_owner_n732);
                  if (hxc_string_release(&hxc_l_enemyAlertWords_h0ba1c40d7365) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n713) != HXC_STATUS_OK)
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
        struct hxc_caxecraft_app_UiText *hxc_l_tmp_load_result_n2717 = hxc_l_ui;
        hxc_l_gc_roots[749] = (const void *)hxc_l_tmp_load_result_n2717;
        struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n2718 = hxc_l_uiCatalog;
        hxc_l_gc_roots[750] = (const void *)hxc_l_tmp_load_result_n2718;
        int32_t hxc_l_tmp_load_result_n2719 = hxc_l_locale;
        struct hxc_caxecraft_app_PauseMenu *hxc_l_tmp_load_result_n2720 = hxc_l_pauseMenu;
        if (hxc_l_tmp_load_result_n2720 == NULL)
        {
          abort();
        }
        struct hxc_caxecraft_app_PauseMenuView hxc_l_tmp_instance_call_result_n2721 = hxc_caxecraft_app_PauseMenu_view(hxc_l_tmp_load_result_n2720);
        int32_t hxc_l_tmp_native_call_result_n2722 = GetScreenWidth();
        int32_t hxc_l_tmp_native_call_result_n2723 = GetScreenHeight();
        hxc_caxecraft_app_ChoiceButtons_drawQuestion(hxc_l_tmp_load_result_n2717, hxc_l_tmp_load_result_n2718, hxc_l_tmp_load_result_n2719, hxc_l_tmp_instance_call_result_n2721, (int32_t)hxc_l_tmp_native_call_result_n2722, (int32_t)hxc_l_tmp_native_call_result_n2723);
        EndDrawing();
        if (hxc_l_screen != hxc_caxecraft_app_AppScreen_EditorTestPlay)
        {
          bool hxc_l_tmp_load_result_n2726 = hxc_l_levelFault;
          bool hxc_l_tmp_short_circuit_result_n784 = hxc_l_tmp_load_result_n2726;
          if (hxc_l_tmp_load_result_n2726)
          {
            bool hxc_l_tmp_call_result_n2728 = hxc_caxecraft_app_AppScreen_levelFaultClosesGame(hxc_l_screen);
            hxc_l_tmp_short_circuit_result_n784 = hxc_l_tmp_call_result_n2728;
          }
          if (hxc_l_tmp_short_circuit_result_n784)
          {
            hxc_l_quit = true;
          }
          hxc_l_levelFault = false;
        }
        hxc_l_gc_roots[751] = hxc_l_myWorldsActionForFrame.hxc_tag == hxc_caxecraft_app_MyWorldsAction_EditWorld ? (const void *)hxc_l_myWorldsActionForFrame.hxc_payload.hxc_EditWorld.hxc_editor : NULL;
        switch (hxc_l_myWorldsActionForFrame.hxc_tag) {
          case hxc_caxecraft_app_MyWorldsAction_StayInMyWorlds:
            {
              break;
            }
          case hxc_caxecraft_app_MyWorldsAction_LeaveMyWorlds:
            {
              struct hxc_caxecraft_audio_GameAudio *hxc_l_tmp_load_result_n2731 = hxc_l_audio;
              hxc_l_gc_roots[752] = (const void *)hxc_l_tmp_load_result_n2731;
              if (hxc_l_tmp_load_result_n2731 == NULL)
              {
                abort();
              }
              hxc_caxecraft_audio_GameAudio_play(hxc_l_tmp_load_result_n2731, (hxc_string){ (const uint8_t *)"menu", 4, true, NULL });
              enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n2733 = hxc_caxecraft_app_AppScreen_closeMyWorlds(hxc_l_screen);
              hxc_l_screen = hxc_l_tmp_call_result_n2733;
              break;
            }
          case hxc_caxecraft_app_MyWorldsAction_EditWorld:
            {
              hxc_l_gc_roots[753] = hxc_l_myWorldsActionForFrame.hxc_tag == hxc_caxecraft_app_MyWorldsAction_EditWorld ? (const void *)hxc_l_myWorldsActionForFrame.hxc_payload.hxc_EditWorld.hxc_editor : NULL;
              if (hxc_l_myWorldsActionForFrame.hxc_tag != hxc_caxecraft_app_MyWorldsAction_EditWorld)
              {
                abort();
              }
              struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_enum_payload_project_n2735 = hxc_l_myWorldsActionForFrame.hxc_payload.hxc_EditWorld.hxc_editor;
              hxc_l_gc_roots[754] = (const void *)hxc_l_tmp_enum_payload_project_n2735;
              struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_editor = hxc_l_tmp_enum_payload_project_n2735;
              struct hxc_caxecraft_audio_GameAudio *hxc_l_tmp_load_result_n2736 = hxc_l_audio;
              hxc_l_gc_roots[755] = (const void *)hxc_l_tmp_load_result_n2736;
              if (hxc_l_tmp_load_result_n2736 == NULL)
              {
                abort();
              }
              hxc_caxecraft_audio_GameAudio_play(hxc_l_tmp_load_result_n2736, (hxc_string){ (const uint8_t *)"menu", 4, true, NULL });
              hxc_l_gc_roots[756] = (const void *)hxc_l_editor;
              hxc_l_editorScreen = hxc_l_editor;
              enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n2739 = hxc_caxecraft_app_AppScreen_openEditor(hxc_l_screen);
              hxc_l_screen = hxc_l_tmp_call_result_n2739;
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
              struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n2741 = hxc_l_editorScreen;
              hxc_l_gc_roots[757] = (const void *)hxc_l_tmp_load_result_n2741;
              hxc_l_gc_roots[758] = (const void *)NULL;
              bool hxc_l_tmp_short_circuit_result_n786 = hxc_l_tmp_load_result_n2741 != NULL;
              if (hxc_l_tmp_load_result_n2741 != NULL)
              {
                hxc_l_gc_roots[772] = (const void *)hxc_l_editorScreen;
                bool hxc_l_tmp_class_field_load_result_n2743 = (*hxc_l_editorScreen).hxc_leavingClosesGame;
                hxc_l_tmp_short_circuit_result_n786 = hxc_l_tmp_class_field_load_result_n2743;
              }
              if (hxc_l_tmp_short_circuit_result_n786)
              {
                hxc_l_quit = true;
              }
              struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n2745 = hxc_l_editorScreen;
              hxc_l_gc_roots[773] = (const void *)hxc_l_tmp_load_result_n2745;
              hxc_l_gc_roots[774] = (const void *)NULL;
              int32_t hxc_l_tmp_conditional_result_n788 = 0;
              if (hxc_l_tmp_load_result_n2745 == NULL)
              {
                hxc_l_tmp_conditional_result_n788 = 0;
              }
              else
              {
                struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n2746 = hxc_l_editorScreen;
                hxc_l_gc_roots[775] = (const void *)hxc_l_tmp_load_result_n2746;
                if (hxc_l_tmp_load_result_n2746 == NULL)
                {
                  abort();
                }
                int32_t hxc_l_tmp_class_field_load_result_n2747 = (*hxc_l_tmp_load_result_n2746).hxc_movedNumber;
                hxc_l_tmp_conditional_result_n788 = hxc_l_tmp_class_field_load_result_n2747;
              }
              int32_t hxc_l_movedTo = hxc_l_tmp_conditional_result_n788;
              hxc_l_gc_roots[776] = (const void *)NULL;
              hxc_l_editorScreen = NULL;
              enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n2750 = hxc_caxecraft_app_AppScreen_closeEditor(hxc_l_screen);
              hxc_l_screen = hxc_l_tmp_call_result_n2750;
              struct hxc_caxecraft_app_MyWorldsScreen *hxc_l_tmp_load_result_n2751 = hxc_l_myWorlds;
              hxc_l_gc_roots[777] = (const void *)hxc_l_tmp_load_result_n2751;
              if (hxc_l_tmp_load_result_n2751 == NULL)
              {
                abort();
              }
              hxc_caxecraft_app_MyWorldsScreen_enter(hxc_l_tmp_load_result_n2751, hxc_l_locale);
              if (hxc_l_movedTo > 0)
              {
                struct hxc_caxecraft_app_MyWorldsScreen *hxc_l_tmp_load_result_n2754 = hxc_l_myWorlds;
                hxc_l_gc_roots[778] = (const void *)hxc_l_tmp_load_result_n2754;
                if (hxc_l_tmp_load_result_n2754 == NULL)
                {
                  abort();
                }
                int32_t hxc_l_tmp_load_result_n2755 = hxc_l_locale;
                hxc_caxecraft_app_MyWorldsScreen_tellNewNumber(hxc_l_tmp_load_result_n2754, hxc_l_tmp_load_result_n2755, hxc_l_movedTo);
              }
              break;
            }
          case hxc_caxecraft_app_EditorScreenAction_StartTestPlay:
            {
              if (hxc_l_editorActionForFrame.hxc_tag != hxc_caxecraft_app_EditorScreenAction_StartTestPlay)
              {
                abort();
              }
              struct hxc_bytes_ref *hxc_l_tmp_enum_payload_project_n2758 = hxc_l_editorActionForFrame.hxc_payload.hxc_StartTestPlay.hxc_canonical;
              hxc_l_canonical = hxc_l_tmp_enum_payload_project_n2758;
              if (hxc_bytes_ref_retain(hxc_l_canonical) != HXC_STATUS_OK)
              {
                abort();
              }
              struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_load_result_n2759 = hxc_l_activeLevel;
              hxc_l_gc_roots[759] = (const void *)hxc_l_tmp_load_result_n2759;
              if (hxc_l_tmp_load_result_n2759 == NULL)
              {
                abort();
              }
              struct hxc_caxecraft_content_ActiveContent *hxc_l_tmp_class_field_load_result_n2760 = (*hxc_l_tmp_load_result_n2759).hxc_content;
              hxc_l_gc_roots[760] = (const void *)hxc_l_tmp_class_field_load_result_n2760;
              if (hxc_l_tmp_class_field_load_result_n2760 == NULL)
              {
                abort();
              }
              struct hxc_caxecraft_content_LoadedContentGeneration *hxc_l_tmp_class_field_load_result_n2761 = (*hxc_l_tmp_class_field_load_result_n2760).hxc_active;
              hxc_l_gc_roots[761] = (const void *)hxc_l_tmp_class_field_load_result_n2761;
              if (hxc_l_tmp_class_field_load_result_n2761 == NULL)
              {
                abort();
              }
              struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_class_field_load_result_n2762 = (*hxc_l_tmp_class_field_load_result_n2761).hxc_ownedSession;
              hxc_l_gc_roots[762] = (const void *)hxc_l_tmp_class_field_load_result_n2762;
              if (hxc_l_tmp_class_field_load_result_n2762 == NULL)
              {
                abort();
              }
              struct hxc_caxecraft_domain_GameView hxc_l_tmp_instance_call_result_n2763 = hxc_caxecraft_domain_GameSession_view(hxc_l_tmp_class_field_load_result_n2762);
              hxc_l_tmp_record_field_localPlayer_receiver_owner_n791 = hxc_l_tmp_instance_call_result_n2763;
              struct hxc_caxecraft_domain_Character hxc_l_ordinaryPlayer = hxc_l_tmp_record_field_localPlayer_receiver_owner_n791.hxc_localPlayer;
              struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n2766 = hxc_l_contentRegistry;
              hxc_l_gc_roots[763] = (const void *)hxc_l_tmp_load_result_n2766;
              if (hxc_l_tmp_load_result_n2766 == NULL)
              {
                abort();
              }
              struct hxc_compiler_interface_dispatch_caxecraft_scenario_ScenarioContentRegistry_value hxc_l_tmp_interface_value_n2767 = (struct hxc_compiler_interface_dispatch_caxecraft_scenario_ScenarioContentRegistry_value){ .object = hxc_l_tmp_load_result_n2766, .table = &hxc_itable_compiler_interface_dispatch_caxecraft_content_RuntimeContentRegistry_itable_layout_caxecraf_hb3f384641e1a61bf };
              hxc_l_gc_roots[764] = (const void *)hxc_l_tmp_interface_value_n2767.object;
              hxc_l_gc_roots[765] = (const void *)hxc_l_contentRegistry;
              struct hxc_compiler_interface_dispatch_caxecraft_content_LevelContentResolver_value hxc_l_tmp_interface_value_n2769 = (struct hxc_compiler_interface_dispatch_caxecraft_content_LevelContentResolver_value){ .object = hxc_l_contentRegistry, .table = &hxc_itable_compiler_interface_dispatch_caxecraft_content_RuntimeContentRegistry_itable_layout_caxecraf_h82ca4f24ca7a7b5a };
              hxc_l_gc_roots[766] = (const void *)hxc_l_tmp_interface_value_n2769.object;
              struct hxc_caxecraft_content_ContentGenerationSequence *hxc_l_tmp_load_result_n2770 = hxc_l_generationSequence;
              hxc_l_gc_roots[767] = (const void *)hxc_l_tmp_load_result_n2770;
              struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_managed_class_result_n2771 = NULL;
              if (hxc_gc_allocate(&hxc_program_gc, &hxc_caxecraft_app_EditorTestPlayRuntime_descriptor, (void **)&hxc_l_tmp_managed_class_result_n2771) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_l_gc_roots[768] = (const void *)hxc_l_tmp_managed_class_result_n2771;
              hxc_compiler_constructor_caxecraft_app_EditorTestPlayRuntime(hxc_l_tmp_managed_class_result_n2771, hxc_l_tmp_interface_value_n2767, hxc_l_tmp_interface_value_n2769, hxc_l_tmp_load_result_n2770);
              hxc_l_gc_roots[769] = (const void *)hxc_l_tmp_managed_class_result_n2771;
              struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_proposedRuntime = hxc_l_tmp_managed_class_result_n2771;
              struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_load_result_n2772 = hxc_l_proposedRuntime;
              hxc_l_gc_roots[770] = (const void *)hxc_l_tmp_load_result_n2772;
              if (hxc_l_tmp_load_result_n2772 == NULL)
              {
                abort();
              }
              struct hxc_bytes_ref *hxc_l_tmp_record_field_canonical_owner_n793 = hxc_l_canonical;
              if (hxc_bytes_ref_retain(hxc_l_tmp_record_field_canonical_owner_n793) != HXC_STATUS_OK)
              {
                abort();
              }
              struct hxc_bytes_ref *hxc_l_tmp_record_field_canonical_owned_load_result_n2774 = hxc_l_tmp_record_field_canonical_owner_n793;
              int32_t hxc_l_tmp_record_field_load_result_n2775 = hxc_l_ordinaryPlayer.hxc_id;
              int32_t hxc_l_tmp_record_field_load_result_n2776 = hxc_l_ordinaryPlayer.hxc_vitals.hxc_health;
              struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n2777 = hxc_l_contentRegistry;
              hxc_l_gc_roots[771] = (const void *)hxc_l_tmp_load_result_n2777;
              if (hxc_l_tmp_load_result_n2777 == NULL)
              {
                abort();
              }
              struct hxc_caxecraft_domain_AquaticProfile hxc_l_tmp_instance_call_result_n2778 = hxc_caxecraft_content_RuntimeContentRegistry_defaultAquaticProfile(hxc_l_tmp_load_result_n2777);
              hxc_l_tmp_instance_call_argument_0_owner_n794 = (struct hxc_caxecraft_app_EditorTestPlayRequest){ .hxc_canonical = hxc_l_tmp_record_field_canonical_owned_load_result_n2774, .hxc_playerOptions = (struct hxc_caxecraft_content_LevelPlayerOptions){ .hxc_aquaticProfile = hxc_l_tmp_instance_call_result_n2778, .hxc_entityId = hxc_l_tmp_record_field_load_result_n2775, .hxc_initialHealth = hxc_l_tmp_record_field_load_result_n2776 } };
              struct hxc_caxecraft_app_EditorTestPlayStartResult hxc_l_tmp_instance_call_result_n2782 = hxc_caxecraft_app_EditorTestPlayRuntime_start(hxc_l_tmp_load_result_n2772, hxc_l_tmp_instance_call_argument_0_owner_n794);
              hxc_l_tmp_enum_switch_subject_owner_n795 = hxc_l_tmp_instance_call_result_n2782;
              switch (hxc_l_tmp_enum_switch_subject_owner_n795.hxc_tag) {
                case hxc_caxecraft_app_EditorTestPlayStartResult_EditorTestPlayStarted:
                  {
                    struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_load_result_n2784 = hxc_l_proposedRuntime;
                    hxc_l_gc_roots[779] = (const void *)hxc_l_tmp_load_result_n2784;
                    if (hxc_l_tmp_load_result_n2784 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_class_field_load_result_n2785 = (*hxc_l_tmp_load_result_n2784).hxc_active;
                    hxc_l_gc_roots[780] = (const void *)hxc_l_tmp_class_field_load_result_n2785;
                    struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_testOwner = hxc_l_tmp_class_field_load_result_n2785;
                    hxc_l_gc_roots[781] = (const void *)hxc_l_testOwner;
                    hxc_l_gc_roots[782] = (const void *)NULL;
                    if (hxc_l_testOwner == NULL)
                    {
                      struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n2787 = hxc_l_editorScreen;
                      hxc_l_gc_roots[785] = (const void *)hxc_l_tmp_load_result_n2787;
                      hxc_l_tmp_static_call_argument_2_owner_n797 = (struct hxc_optional_caxecraft_scenario_FlowFailure){ .hxc_has_value = false };
                      hxc_caxecraft_app_CaxecraftApp_finishEditorScreenTest(hxc_l_tmp_load_result_n2787, false, hxc_l_tmp_static_call_argument_2_owner_n797, false);
                      hxc_optional_6514a383_destroy(&hxc_l_tmp_static_call_argument_2_owner_n797);
                    }
                    else
                    {
                      struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_load_result_n2789 = hxc_l_testOwner;
                      hxc_l_gc_roots[786] = (const void *)hxc_l_tmp_load_result_n2789;
                      if (hxc_l_tmp_load_result_n2789 == NULL)
                      {
                        abort();
                      }
                      struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_class_field_load_result_n2790 = (*hxc_l_tmp_load_result_n2789).hxc_activeView;
                      hxc_l_gc_roots[787] = (const void *)hxc_l_tmp_class_field_load_result_n2790;
                      struct hxc_caxecraft_app_PlayableLevelView *hxc_l_testLevel_hdbe835d3c43c = hxc_l_tmp_class_field_load_result_n2790;
                      hxc_l_gc_roots[788] = (const void *)hxc_l_testOwner;
                      struct hxc_caxecraft_content_ActiveContent *hxc_l_tmp_class_field_load_result_n2792 = (*hxc_l_testOwner).hxc_content;
                      hxc_l_gc_roots[789] = (const void *)hxc_l_tmp_class_field_load_result_n2792;
                      if (hxc_l_tmp_class_field_load_result_n2792 == NULL)
                      {
                        abort();
                      }
                      struct hxc_caxecraft_content_LoadedContentGeneration *hxc_l_tmp_class_field_load_result_n2793 = (*hxc_l_tmp_class_field_load_result_n2792).hxc_active;
                      hxc_l_gc_roots[790] = (const void *)hxc_l_tmp_class_field_load_result_n2793;
                      if (hxc_l_tmp_class_field_load_result_n2793 == NULL)
                      {
                        abort();
                      }
                      struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_class_field_load_result_n2794 = (*hxc_l_tmp_class_field_load_result_n2793).hxc_ownedSession;
                      hxc_l_gc_roots[791] = (const void *)hxc_l_tmp_class_field_load_result_n2794;
                      struct hxc_caxecraft_domain_GameSession *hxc_l_testSession = hxc_l_tmp_class_field_load_result_n2794;
                      struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n2795 = hxc_l_testSession;
                      hxc_l_gc_roots[792] = (const void *)hxc_l_tmp_load_result_n2795;
                      if (hxc_l_tmp_load_result_n2795 == NULL)
                      {
                        abort();
                      }
                      struct hxc_caxecraft_domain_GameView hxc_l_tmp_instance_call_result_n2796 = hxc_caxecraft_domain_GameSession_view(hxc_l_tmp_load_result_n2795);
                      hxc_l_testView = hxc_l_tmp_instance_call_result_n2796;
                      hxc_l_gc_roots[793] = (const void *)hxc_l_testSession;
                      struct hxc_array_ref *hxc_l_tmp_instance_call_result_n2798 = hxc_caxecraft_domain_GameSession_actorControllerStateSnapshots(hxc_l_testSession);
                      hxc_l_testPhases = hxc_l_tmp_instance_call_result_n2798;
                      struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n2799 = hxc_l_testSession;
                      hxc_l_gc_roots[794] = (const void *)hxc_l_tmp_load_result_n2799;
                      struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2800 = hxc_l_testLevel_hdbe835d3c43c;
                      hxc_l_gc_roots[795] = (const void *)hxc_l_tmp_load_result_n2800;
                      struct hxc_array_ref *hxc_l_tmp_call_result_n2802 = hxc_caxecraft_app_EnemyRoster_observeEnemies(hxc_l_tmp_load_result_n2799, hxc_l_tmp_load_result_n2800, hxc_l_testPhases);
                      hxc_l_testEnemies = hxc_l_tmp_call_result_n2802;
                      bool hxc_l_tmp_record_field_load_result_n2803 = hxc_l_testView.hxc_valid;
                      bool hxc_l_tmp_short_circuit_result_n803 = !hxc_l_tmp_record_field_load_result_n2803;
                      if (!!hxc_l_tmp_record_field_load_result_n2803)
                      {
                        bool hxc_l_tmp_array_reference_equality_result_n804 = hxc_l_testEnemies == NULL;
                        hxc_l_tmp_short_circuit_result_n803 = hxc_l_tmp_array_reference_equality_result_n804;
                      }
                      bool hxc_l_tmp_short_circuit_load_result_n2806 = hxc_l_tmp_short_circuit_result_n803;
                      bool hxc_l_tmp_short_circuit_result_n805 = hxc_l_tmp_short_circuit_load_result_n2806;
                      if (!hxc_l_tmp_short_circuit_load_result_n2806)
                      {
                        struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n2807 = hxc_l_testSession;
                        hxc_l_gc_roots[796] = (const void *)hxc_l_tmp_load_result_n2807;
                        struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2808 = hxc_l_testLevel_hdbe835d3c43c;
                        hxc_l_gc_roots[797] = (const void *)hxc_l_tmp_load_result_n2808;
                        bool hxc_l_tmp_call_result_n2810 = hxc_caxecraft_app_CaxecraftApp_dialogueActorsAreValid(hxc_l_tmp_load_result_n2807, hxc_l_tmp_load_result_n2808, hxc_l_testPhases);
                        hxc_l_tmp_short_circuit_result_n805 = !hxc_l_tmp_call_result_n2810;
                      }
                      if (hxc_l_tmp_short_circuit_result_n805)
                      {
                        struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_load_result_n2812 = hxc_l_proposedRuntime;
                        hxc_l_gc_roots[798] = (const void *)hxc_l_tmp_load_result_n2812;
                        if (hxc_l_tmp_load_result_n2812 == NULL)
                        {
                          abort();
                        }
                        hxc_caxecraft_app_EditorTestPlayRuntime_stop(hxc_l_tmp_load_result_n2812);
                        struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n2813 = hxc_l_editorScreen;
                        hxc_l_gc_roots[799] = (const void *)hxc_l_tmp_load_result_n2813;
                        hxc_l_tmp_static_call_argument_2_owner_n806 = (struct hxc_optional_caxecraft_scenario_FlowFailure){ .hxc_has_value = false };
                        hxc_caxecraft_app_CaxecraftApp_finishEditorScreenTest(hxc_l_tmp_load_result_n2813, false, hxc_l_tmp_static_call_argument_2_owner_n806, false);
                        hxc_optional_6514a383_destroy(&hxc_l_tmp_static_call_argument_2_owner_n806);
                      }
                      else
                      {
                        struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n2815 = hxc_l_editorScreen;
                        hxc_l_gc_roots[800] = (const void *)hxc_l_tmp_load_result_n2815;
                        hxc_l_gc_roots[801] = (const void *)NULL;
                        bool hxc_l_tmp_short_circuit_result_n807 = hxc_l_tmp_load_result_n2815 == NULL;
                        if (!(hxc_l_tmp_load_result_n2815 == NULL))
                        {
                          struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n2816 = hxc_l_editorScreen;
                          hxc_l_gc_roots[802] = (const void *)hxc_l_tmp_load_result_n2816;
                          if (hxc_l_tmp_load_result_n2816 == NULL)
                          {
                            abort();
                          }
                          bool hxc_l_tmp_instance_call_result_n2817 = hxc_caxecraft_app_CaxecraftEditorScreen_beginTestPlay(hxc_l_tmp_load_result_n2816);
                          hxc_l_tmp_short_circuit_result_n807 = !hxc_l_tmp_instance_call_result_n2817;
                        }
                        if (hxc_l_tmp_short_circuit_result_n807)
                        {
                          struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_load_result_n2819 = hxc_l_proposedRuntime;
                          hxc_l_gc_roots[803] = (const void *)hxc_l_tmp_load_result_n2819;
                          if (hxc_l_tmp_load_result_n2819 == NULL)
                          {
                            abort();
                          }
                          hxc_caxecraft_app_EditorTestPlayRuntime_stop(hxc_l_tmp_load_result_n2819);
                          struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n2820 = hxc_l_editorScreen;
                          hxc_l_gc_roots[804] = (const void *)hxc_l_tmp_load_result_n2820;
                          hxc_l_tmp_static_call_argument_2_owner_n808 = (struct hxc_optional_caxecraft_scenario_FlowFailure){ .hxc_has_value = false };
                          hxc_caxecraft_app_CaxecraftApp_finishEditorScreenTest(hxc_l_tmp_load_result_n2820, false, hxc_l_tmp_static_call_argument_2_owner_n808, false);
                          hxc_optional_6514a383_destroy(&hxc_l_tmp_static_call_argument_2_owner_n808);
                        }
                        else
                        {
                          struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_field_inventory_owner_n810 = hxc_l_inventory;
                          if (hxc_record_87f21908_retain(&hxc_l_tmp_record_field_inventory_owner_n810) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_field_inventory_owned_load_result_n2823 = hxc_l_tmp_record_field_inventory_owner_n810;
                          struct hxc_optional_caxecraft_app_ConversationState hxc_l_tmp_load_result_n2824 = hxc_l_conversation;
                          hxc_string hxc_l_tmp_record_field_activeDialogue_owner_n811 = hxc_l_activeDialogue;
                          if (hxc_string_retain(hxc_l_tmp_record_field_activeDialogue_owner_n811) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_record_field_activeDialogue_owned_load_result_n2826 = hxc_l_tmp_record_field_activeDialogue_owner_n811;
                          struct hxc_array_ref *hxc_l_tmp_record_field_waitingTalks_owner_n812 = hxc_l_waitingTalks;
                          if (hxc_array_ref_retain(hxc_l_tmp_record_field_waitingTalks_owner_n812) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          struct hxc_array_ref *hxc_l_tmp_record_field_waitingTalks_owned_load_result_n2828 = hxc_l_tmp_record_field_waitingTalks_owner_n812;
                          hxc_string hxc_l_tmp_record_field_latestJournalId_owner_n813 = hxc_l_latestJournalId;
                          if (hxc_string_retain(hxc_l_tmp_record_field_latestJournalId_owner_n813) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_record_field_latestJournalId_owned_load_result_n2830 = hxc_l_tmp_record_field_latestJournalId_owner_n813;
                          hxc_string hxc_l_tmp_record_field_currentObjectiveId_owner_n814 = hxc_l_currentObjectiveId;
                          if (hxc_string_retain(hxc_l_tmp_record_field_currentObjectiveId_owner_n814) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_record_field_currentObjectiveId_owned_load_result_n2832 = hxc_l_tmp_record_field_currentObjectiveId_owner_n814;
                          enum hxc_caxecraft_app_InteractionPrompt hxc_l_tmp_load_result_n2833 = hxc_l_availableInteractionPrompt;
                          struct hxc_array_ref *hxc_l_tmp_record_field_enemies_owner_n815 = hxc_l_enemies;
                          if (hxc_array_ref_retain(hxc_l_tmp_record_field_enemies_owner_n815) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          struct hxc_array_ref *hxc_l_tmp_record_field_enemies_owned_load_result_n2835 = hxc_l_tmp_record_field_enemies_owner_n815;
                          struct hxc_caxecraft_gameplay_SwordCombatState hxc_l_tmp_load_result_n2836 = hxc_l_swordCombat;
                          struct hxc_array_ref *hxc_l_tmp_record_field_itemDrops_owner_n816 = hxc_l_itemDrops;
                          if (hxc_array_ref_retain(hxc_l_tmp_record_field_itemDrops_owner_n816) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          struct hxc_array_ref *hxc_l_tmp_record_field_itemDrops_owned_load_result_n2838 = hxc_l_tmp_record_field_itemDrops_owner_n816;
                          double hxc_l_tmp_load_result_n2839 = hxc_l_cameraWaterBlend;
                          enum hxc_caxecraft_domain_PlayerCameraMode hxc_l_tmp_load_result_n2840 = hxc_l_cameraMode;
                          double hxc_l_tmp_load_result_n2841 = hxc_l_lookX;
                          double hxc_l_tmp_load_result_n2842 = hxc_l_lookY;
                          double hxc_l_tmp_load_result_n2843 = hxc_l_lookZ;
                          double hxc_l_tmp_load_result_n2844 = hxc_l_accumulator;
                          struct hxc_caxecraft_app_MotionHistory hxc_l_tmp_load_result_n2845 = hxc_l_motionHistory;
                          bool hxc_l_tmp_load_result_n2846 = hxc_l_jumpQueued;
                          bool hxc_l_tmp_load_result_n2847 = hxc_l_swordQueued;
                          int32_t hxc_l_tmp_load_result_n2848 = hxc_l_placementBlockedFrames;
                          int32_t hxc_l_tmp_load_result_n2849 = hxc_l_strikeHitFrames;
                          int32_t hxc_l_tmp_load_result_n2850 = hxc_l_enemyDefeatedFrames;
                          int32_t hxc_l_tmp_load_result_n2851 = hxc_l_pickupFrames;
                          int32_t hxc_l_tmp_load_result_n2852 = hxc_l_pickupAmount;
                          int32_t hxc_l_tmp_load_result_n2853 = hxc_l_inventoryFullFrames;
                          int32_t hxc_l_tmp_load_result_n2854 = hxc_l_inventoryFullReason;
                          int32_t hxc_l_tmp_load_result_n2855 = hxc_l_recoveryFeedback;
                          int32_t hxc_l_tmp_load_result_n2856 = hxc_l_recoveryFeedbackFrames;
                          int32_t hxc_l_tmp_load_result_n2857 = hxc_l_aquaticEquipmentFrames;
                          struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n2858 = hxc_l_campaignLevel;
                          hxc_l_gc_roots[805] = (const void *)hxc_l_tmp_load_result_n2858;
                          struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n2859 = hxc_l_pendingCampaignLevel;
                          hxc_l_gc_roots[806] = (const void *)hxc_l_tmp_load_result_n2859;
                          struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_tmp_load_result_n2860 = hxc_l_pendingCampaignPortal;
                          hxc_l_gc_roots[807] = (const void *)hxc_l_tmp_load_result_n2860;
                          hxc_string hxc_l_tmp_record_field_pendingCampaignLabel_owner_n817 = hxc_l_pendingCampaignLabel;
                          if (hxc_string_retain(hxc_l_tmp_record_field_pendingCampaignLabel_owner_n817) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_record_field_pendingCampaignLabel_owned_load_result_n2862 = hxc_l_tmp_record_field_pendingCampaignLabel_owner_n817;
                          bool hxc_l_tmp_load_result_n2863 = hxc_l_loadingFramePresented;
                          hxc_string hxc_l_tmp_record_field_levelLabel_owner_n818 = hxc_l_levelLabel;
                          if (hxc_string_retain(hxc_l_tmp_record_field_levelLabel_owner_n818) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_record_field_levelLabel_owned_load_result_n2865 = hxc_l_tmp_record_field_levelLabel_owner_n818;
                          int32_t hxc_l_tmp_load_result_n2866 = hxc_l_selectedCampaignLevelIndex;
                          hxc_l_gc_roots[808] = (const void *)hxc_l_preparedPortal;
                          hxc_l_gc_roots[809] = (const void *)(struct hxc_caxecraft_app_CaxecraftApp_EditorTestPlayShellSnapshot){ .hxc_accumulator = hxc_l_tmp_load_result_n2844, .hxc_activeDialogue = hxc_l_tmp_record_field_activeDialogue_owned_load_result_n2826, .hxc_aquaticEquipmentFrames = hxc_l_tmp_load_result_n2857, .hxc_availableInteractionPrompt = hxc_l_tmp_load_result_n2833, .hxc_cameraMode = hxc_l_tmp_load_result_n2840, .hxc_cameraWaterBlend = hxc_l_tmp_load_result_n2839, .hxc_campaignLevel = hxc_l_tmp_load_result_n2858, .hxc_conversation = hxc_l_tmp_load_result_n2824, .hxc_currentObjectiveId = hxc_l_tmp_record_field_currentObjectiveId_owned_load_result_n2832, .hxc_enemies = hxc_l_tmp_record_field_enemies_owned_load_result_n2835, .hxc_enemyDefeatedFrames = hxc_l_tmp_load_result_n2850, .hxc_inventory = hxc_l_tmp_record_field_inventory_owned_load_result_n2823, .hxc_inventoryFullFrames = hxc_l_tmp_load_result_n2853, .hxc_inventoryFullReason = hxc_l_tmp_load_result_n2854, .hxc_itemDrops = hxc_l_tmp_record_field_itemDrops_owned_load_result_n2838, .hxc_jumpQueued = hxc_l_tmp_load_result_n2846, .hxc_latestJournalId = hxc_l_tmp_record_field_latestJournalId_owned_load_result_n2830, .hxc_levelLabel = hxc_l_tmp_record_field_levelLabel_owned_load_result_n2865, .hxc_loadingFramePresented = hxc_l_tmp_load_result_n2863, .hxc_lookX = hxc_l_tmp_load_result_n2841, .hxc_lookY = hxc_l_tmp_load_result_n2842, .hxc_lookZ = hxc_l_tmp_load_result_n2843, .hxc_motionHistory = hxc_l_tmp_load_result_n2845, .hxc_pendingCampaignLabel = hxc_l_tmp_record_field_pendingCampaignLabel_owned_load_result_n2862, .hxc_pendingCampaignLevel = hxc_l_tmp_load_result_n2859, .hxc_pendingCampaignPortal = hxc_l_tmp_load_result_n2860, .hxc_pickupAmount = hxc_l_tmp_load_result_n2852, .hxc_pickupFrames = hxc_l_tmp_load_result_n2851, .hxc_placementBlockedFrames = hxc_l_tmp_load_result_n2848, .hxc_preparedPortal = hxc_l_preparedPortal, .hxc_recoveryFeedback = hxc_l_tmp_load_result_n2855, .hxc_recoveryFeedbackFrames = hxc_l_tmp_load_result_n2856, .hxc_selectedCampaignLevelIndex = hxc_l_tmp_load_result_n2866, .hxc_strikeHitFrames = hxc_l_tmp_load_result_n2849, .hxc_swordCombat = hxc_l_tmp_load_result_n2836, .hxc_swordQueued = hxc_l_tmp_load_result_n2847, .hxc_waitingTalks = hxc_l_tmp_record_field_waitingTalks_owned_load_result_n2828 }.hxc_campaignLevel;
                          hxc_l_gc_roots[810] = (const void *)(struct hxc_caxecraft_app_CaxecraftApp_EditorTestPlayShellSnapshot){ .hxc_accumulator = hxc_l_tmp_load_result_n2844, .hxc_activeDialogue = hxc_l_tmp_record_field_activeDialogue_owned_load_result_n2826, .hxc_aquaticEquipmentFrames = hxc_l_tmp_load_result_n2857, .hxc_availableInteractionPrompt = hxc_l_tmp_load_result_n2833, .hxc_cameraMode = hxc_l_tmp_load_result_n2840, .hxc_cameraWaterBlend = hxc_l_tmp_load_result_n2839, .hxc_campaignLevel = hxc_l_tmp_load_result_n2858, .hxc_conversation = hxc_l_tmp_load_result_n2824, .hxc_currentObjectiveId = hxc_l_tmp_record_field_currentObjectiveId_owned_load_result_n2832, .hxc_enemies = hxc_l_tmp_record_field_enemies_owned_load_result_n2835, .hxc_enemyDefeatedFrames = hxc_l_tmp_load_result_n2850, .hxc_inventory = hxc_l_tmp_record_field_inventory_owned_load_result_n2823, .hxc_inventoryFullFrames = hxc_l_tmp_load_result_n2853, .hxc_inventoryFullReason = hxc_l_tmp_load_result_n2854, .hxc_itemDrops = hxc_l_tmp_record_field_itemDrops_owned_load_result_n2838, .hxc_jumpQueued = hxc_l_tmp_load_result_n2846, .hxc_latestJournalId = hxc_l_tmp_record_field_latestJournalId_owned_load_result_n2830, .hxc_levelLabel = hxc_l_tmp_record_field_levelLabel_owned_load_result_n2865, .hxc_loadingFramePresented = hxc_l_tmp_load_result_n2863, .hxc_lookX = hxc_l_tmp_load_result_n2841, .hxc_lookY = hxc_l_tmp_load_result_n2842, .hxc_lookZ = hxc_l_tmp_load_result_n2843, .hxc_motionHistory = hxc_l_tmp_load_result_n2845, .hxc_pendingCampaignLabel = hxc_l_tmp_record_field_pendingCampaignLabel_owned_load_result_n2862, .hxc_pendingCampaignLevel = hxc_l_tmp_load_result_n2859, .hxc_pendingCampaignPortal = hxc_l_tmp_load_result_n2860, .hxc_pickupAmount = hxc_l_tmp_load_result_n2852, .hxc_pickupFrames = hxc_l_tmp_load_result_n2851, .hxc_placementBlockedFrames = hxc_l_tmp_load_result_n2848, .hxc_preparedPortal = hxc_l_preparedPortal, .hxc_recoveryFeedback = hxc_l_tmp_load_result_n2855, .hxc_recoveryFeedbackFrames = hxc_l_tmp_load_result_n2856, .hxc_selectedCampaignLevelIndex = hxc_l_tmp_load_result_n2866, .hxc_strikeHitFrames = hxc_l_tmp_load_result_n2849, .hxc_swordCombat = hxc_l_tmp_load_result_n2836, .hxc_swordQueued = hxc_l_tmp_load_result_n2847, .hxc_waitingTalks = hxc_l_tmp_record_field_waitingTalks_owned_load_result_n2828 }.hxc_pendingCampaignLevel;
                          hxc_l_gc_roots[811] = (const void *)(struct hxc_caxecraft_app_CaxecraftApp_EditorTestPlayShellSnapshot){ .hxc_accumulator = hxc_l_tmp_load_result_n2844, .hxc_activeDialogue = hxc_l_tmp_record_field_activeDialogue_owned_load_result_n2826, .hxc_aquaticEquipmentFrames = hxc_l_tmp_load_result_n2857, .hxc_availableInteractionPrompt = hxc_l_tmp_load_result_n2833, .hxc_cameraMode = hxc_l_tmp_load_result_n2840, .hxc_cameraWaterBlend = hxc_l_tmp_load_result_n2839, .hxc_campaignLevel = hxc_l_tmp_load_result_n2858, .hxc_conversation = hxc_l_tmp_load_result_n2824, .hxc_currentObjectiveId = hxc_l_tmp_record_field_currentObjectiveId_owned_load_result_n2832, .hxc_enemies = hxc_l_tmp_record_field_enemies_owned_load_result_n2835, .hxc_enemyDefeatedFrames = hxc_l_tmp_load_result_n2850, .hxc_inventory = hxc_l_tmp_record_field_inventory_owned_load_result_n2823, .hxc_inventoryFullFrames = hxc_l_tmp_load_result_n2853, .hxc_inventoryFullReason = hxc_l_tmp_load_result_n2854, .hxc_itemDrops = hxc_l_tmp_record_field_itemDrops_owned_load_result_n2838, .hxc_jumpQueued = hxc_l_tmp_load_result_n2846, .hxc_latestJournalId = hxc_l_tmp_record_field_latestJournalId_owned_load_result_n2830, .hxc_levelLabel = hxc_l_tmp_record_field_levelLabel_owned_load_result_n2865, .hxc_loadingFramePresented = hxc_l_tmp_load_result_n2863, .hxc_lookX = hxc_l_tmp_load_result_n2841, .hxc_lookY = hxc_l_tmp_load_result_n2842, .hxc_lookZ = hxc_l_tmp_load_result_n2843, .hxc_motionHistory = hxc_l_tmp_load_result_n2845, .hxc_pendingCampaignLabel = hxc_l_tmp_record_field_pendingCampaignLabel_owned_load_result_n2862, .hxc_pendingCampaignLevel = hxc_l_tmp_load_result_n2859, .hxc_pendingCampaignPortal = hxc_l_tmp_load_result_n2860, .hxc_pickupAmount = hxc_l_tmp_load_result_n2852, .hxc_pickupFrames = hxc_l_tmp_load_result_n2851, .hxc_placementBlockedFrames = hxc_l_tmp_load_result_n2848, .hxc_preparedPortal = hxc_l_preparedPortal, .hxc_recoveryFeedback = hxc_l_tmp_load_result_n2855, .hxc_recoveryFeedbackFrames = hxc_l_tmp_load_result_n2856, .hxc_selectedCampaignLevelIndex = hxc_l_tmp_load_result_n2866, .hxc_strikeHitFrames = hxc_l_tmp_load_result_n2849, .hxc_swordCombat = hxc_l_tmp_load_result_n2836, .hxc_swordQueued = hxc_l_tmp_load_result_n2847, .hxc_waitingTalks = hxc_l_tmp_record_field_waitingTalks_owned_load_result_n2828 }.hxc_pendingCampaignPortal;
                          hxc_l_gc_roots[812] = (const void *)(struct hxc_caxecraft_app_CaxecraftApp_EditorTestPlayShellSnapshot){ .hxc_accumulator = hxc_l_tmp_load_result_n2844, .hxc_activeDialogue = hxc_l_tmp_record_field_activeDialogue_owned_load_result_n2826, .hxc_aquaticEquipmentFrames = hxc_l_tmp_load_result_n2857, .hxc_availableInteractionPrompt = hxc_l_tmp_load_result_n2833, .hxc_cameraMode = hxc_l_tmp_load_result_n2840, .hxc_cameraWaterBlend = hxc_l_tmp_load_result_n2839, .hxc_campaignLevel = hxc_l_tmp_load_result_n2858, .hxc_conversation = hxc_l_tmp_load_result_n2824, .hxc_currentObjectiveId = hxc_l_tmp_record_field_currentObjectiveId_owned_load_result_n2832, .hxc_enemies = hxc_l_tmp_record_field_enemies_owned_load_result_n2835, .hxc_enemyDefeatedFrames = hxc_l_tmp_load_result_n2850, .hxc_inventory = hxc_l_tmp_record_field_inventory_owned_load_result_n2823, .hxc_inventoryFullFrames = hxc_l_tmp_load_result_n2853, .hxc_inventoryFullReason = hxc_l_tmp_load_result_n2854, .hxc_itemDrops = hxc_l_tmp_record_field_itemDrops_owned_load_result_n2838, .hxc_jumpQueued = hxc_l_tmp_load_result_n2846, .hxc_latestJournalId = hxc_l_tmp_record_field_latestJournalId_owned_load_result_n2830, .hxc_levelLabel = hxc_l_tmp_record_field_levelLabel_owned_load_result_n2865, .hxc_loadingFramePresented = hxc_l_tmp_load_result_n2863, .hxc_lookX = hxc_l_tmp_load_result_n2841, .hxc_lookY = hxc_l_tmp_load_result_n2842, .hxc_lookZ = hxc_l_tmp_load_result_n2843, .hxc_motionHistory = hxc_l_tmp_load_result_n2845, .hxc_pendingCampaignLabel = hxc_l_tmp_record_field_pendingCampaignLabel_owned_load_result_n2862, .hxc_pendingCampaignLevel = hxc_l_tmp_load_result_n2859, .hxc_pendingCampaignPortal = hxc_l_tmp_load_result_n2860, .hxc_pickupAmount = hxc_l_tmp_load_result_n2852, .hxc_pickupFrames = hxc_l_tmp_load_result_n2851, .hxc_placementBlockedFrames = hxc_l_tmp_load_result_n2848, .hxc_preparedPortal = hxc_l_preparedPortal, .hxc_recoveryFeedback = hxc_l_tmp_load_result_n2855, .hxc_recoveryFeedbackFrames = hxc_l_tmp_load_result_n2856, .hxc_selectedCampaignLevelIndex = hxc_l_tmp_load_result_n2866, .hxc_strikeHitFrames = hxc_l_tmp_load_result_n2849, .hxc_swordCombat = hxc_l_tmp_load_result_n2836, .hxc_swordQueued = hxc_l_tmp_load_result_n2847, .hxc_waitingTalks = hxc_l_tmp_record_field_waitingTalks_owned_load_result_n2828 }.hxc_preparedPortal;
                          hxc_l_snapshot = (struct hxc_caxecraft_app_CaxecraftApp_EditorTestPlayShellSnapshot){ .hxc_accumulator = hxc_l_tmp_load_result_n2844, .hxc_activeDialogue = hxc_l_tmp_record_field_activeDialogue_owned_load_result_n2826, .hxc_aquaticEquipmentFrames = hxc_l_tmp_load_result_n2857, .hxc_availableInteractionPrompt = hxc_l_tmp_load_result_n2833, .hxc_cameraMode = hxc_l_tmp_load_result_n2840, .hxc_cameraWaterBlend = hxc_l_tmp_load_result_n2839, .hxc_campaignLevel = hxc_l_tmp_load_result_n2858, .hxc_conversation = hxc_l_tmp_load_result_n2824, .hxc_currentObjectiveId = hxc_l_tmp_record_field_currentObjectiveId_owned_load_result_n2832, .hxc_enemies = hxc_l_tmp_record_field_enemies_owned_load_result_n2835, .hxc_enemyDefeatedFrames = hxc_l_tmp_load_result_n2850, .hxc_inventory = hxc_l_tmp_record_field_inventory_owned_load_result_n2823, .hxc_inventoryFullFrames = hxc_l_tmp_load_result_n2853, .hxc_inventoryFullReason = hxc_l_tmp_load_result_n2854, .hxc_itemDrops = hxc_l_tmp_record_field_itemDrops_owned_load_result_n2838, .hxc_jumpQueued = hxc_l_tmp_load_result_n2846, .hxc_latestJournalId = hxc_l_tmp_record_field_latestJournalId_owned_load_result_n2830, .hxc_levelLabel = hxc_l_tmp_record_field_levelLabel_owned_load_result_n2865, .hxc_loadingFramePresented = hxc_l_tmp_load_result_n2863, .hxc_lookX = hxc_l_tmp_load_result_n2841, .hxc_lookY = hxc_l_tmp_load_result_n2842, .hxc_lookZ = hxc_l_tmp_load_result_n2843, .hxc_motionHistory = hxc_l_tmp_load_result_n2845, .hxc_pendingCampaignLabel = hxc_l_tmp_record_field_pendingCampaignLabel_owned_load_result_n2862, .hxc_pendingCampaignLevel = hxc_l_tmp_load_result_n2859, .hxc_pendingCampaignPortal = hxc_l_tmp_load_result_n2860, .hxc_pickupAmount = hxc_l_tmp_load_result_n2852, .hxc_pickupFrames = hxc_l_tmp_load_result_n2851, .hxc_placementBlockedFrames = hxc_l_tmp_load_result_n2848, .hxc_preparedPortal = hxc_l_preparedPortal, .hxc_recoveryFeedback = hxc_l_tmp_load_result_n2855, .hxc_recoveryFeedbackFrames = hxc_l_tmp_load_result_n2856, .hxc_selectedCampaignLevelIndex = hxc_l_tmp_load_result_n2866, .hxc_strikeHitFrames = hxc_l_tmp_load_result_n2849, .hxc_swordCombat = hxc_l_tmp_load_result_n2836, .hxc_swordQueued = hxc_l_tmp_load_result_n2847, .hxc_waitingTalks = hxc_l_tmp_record_field_waitingTalks_owned_load_result_n2828 };
                          struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_load_result_n2869 = hxc_l_proposedRuntime;
                          hxc_l_gc_roots[813] = (const void *)hxc_l_tmp_load_result_n2869;
                          hxc_l_gc_roots[814] = (const void *)hxc_l_snapshot.hxc_campaignLevel;
                          hxc_l_gc_roots[815] = (const void *)hxc_l_snapshot.hxc_pendingCampaignLevel;
                          hxc_l_gc_roots[816] = (const void *)hxc_l_snapshot.hxc_pendingCampaignPortal;
                          hxc_l_gc_roots[817] = (const void *)hxc_l_snapshot.hxc_preparedPortal;
                          struct hxc_caxecraft_app_CaxecraftApp_EditorTestPlayShellSnapshot hxc_l_tmp_record_field_snapshot_owner_n819 = hxc_l_snapshot;
                          if (hxc_record_df297857_retain(&hxc_l_tmp_record_field_snapshot_owner_n819) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          struct hxc_caxecraft_app_CaxecraftApp_EditorTestPlayShellSnapshot hxc_l_tmp_record_field_snapshot_owned_load_result_n2871 = hxc_l_tmp_record_field_snapshot_owner_n819;
                          hxc_l_gc_roots[818] = (const void *)hxc_l_tmp_record_field_snapshot_owned_load_result_n2871.hxc_campaignLevel;
                          hxc_l_gc_roots[819] = (const void *)hxc_l_tmp_record_field_snapshot_owned_load_result_n2871.hxc_pendingCampaignLevel;
                          hxc_l_gc_roots[820] = (const void *)hxc_l_tmp_record_field_snapshot_owned_load_result_n2871.hxc_pendingCampaignPortal;
                          hxc_l_gc_roots[821] = (const void *)hxc_l_tmp_record_field_snapshot_owned_load_result_n2871.hxc_preparedPortal;
                          struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_load_result_n2872 = hxc_l_testOwner;
                          hxc_l_gc_roots[822] = (const void *)hxc_l_tmp_load_result_n2872;
                          if (hxc_l_tmp_load_result_n2872 == NULL)
                          {
                            abort();
                          }
                          struct hxc_caxecraft_content_ActiveContent *hxc_l_tmp_class_field_load_result_n2873 = (*hxc_l_tmp_load_result_n2872).hxc_content;
                          hxc_l_gc_roots[823] = (const void *)hxc_l_tmp_class_field_load_result_n2873;
                          if (hxc_l_tmp_class_field_load_result_n2873 == NULL)
                          {
                            abort();
                          }
                          struct hxc_caxecraft_content_LoadedContentGeneration *hxc_l_tmp_class_field_load_result_n2874 = (*hxc_l_tmp_class_field_load_result_n2873).hxc_active;
                          hxc_l_gc_roots[824] = (const void *)hxc_l_tmp_class_field_load_result_n2874;
                          if (hxc_l_tmp_class_field_load_result_n2874 == NULL)
                          {
                            abort();
                          }
                          int32_t hxc_l_tmp_class_field_load_result_n2875 = (*hxc_l_tmp_class_field_load_result_n2874).hxc_generationIdValue;
                          hxc_l_gc_roots[825] = (const void *)(struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2875, .hxc_runtime = hxc_l_tmp_load_result_n2869, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2871 }.hxc_runtime;
                          hxc_l_gc_roots[826] = (const void *)(struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2875, .hxc_runtime = hxc_l_tmp_load_result_n2869, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2871 }.hxc_snapshot.hxc_campaignLevel;
                          hxc_l_gc_roots[827] = (const void *)(struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2875, .hxc_runtime = hxc_l_tmp_load_result_n2869, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2871 }.hxc_snapshot.hxc_pendingCampaignLevel;
                          hxc_l_gc_roots[828] = (const void *)(struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2875, .hxc_runtime = hxc_l_tmp_load_result_n2869, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2871 }.hxc_snapshot.hxc_pendingCampaignPortal;
                          hxc_l_gc_roots[829] = (const void *)(struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2875, .hxc_runtime = hxc_l_tmp_load_result_n2869, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2871 }.hxc_snapshot.hxc_preparedPortal;
                          hxc_l_gc_roots[830] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = true, .hxc_value = (struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2875, .hxc_runtime = hxc_l_tmp_load_result_n2869, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2871 } }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = true, .hxc_value = (struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2875, .hxc_runtime = hxc_l_tmp_load_result_n2869, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2871 } }.hxc_value.hxc_runtime : NULL;
                          hxc_l_gc_roots[831] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = true, .hxc_value = (struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2875, .hxc_runtime = hxc_l_tmp_load_result_n2869, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2871 } }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = true, .hxc_value = (struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2875, .hxc_runtime = hxc_l_tmp_load_result_n2869, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2871 } }.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
                          hxc_l_gc_roots[832] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = true, .hxc_value = (struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2875, .hxc_runtime = hxc_l_tmp_load_result_n2869, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2871 } }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = true, .hxc_value = (struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2875, .hxc_runtime = hxc_l_tmp_load_result_n2869, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2871 } }.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
                          hxc_l_gc_roots[833] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = true, .hxc_value = (struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2875, .hxc_runtime = hxc_l_tmp_load_result_n2869, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2871 } }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = true, .hxc_value = (struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2875, .hxc_runtime = hxc_l_tmp_load_result_n2869, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2871 } }.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
                          hxc_l_gc_roots[834] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = true, .hxc_value = (struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2875, .hxc_runtime = hxc_l_tmp_load_result_n2869, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2871 } }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = true, .hxc_value = (struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2875, .hxc_runtime = hxc_l_tmp_load_result_n2869, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2871 } }.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
                          hxc_optional_d8c3ad0a_destroy(&hxc_l_activeEditorTestPlay);
                          hxc_l_activeEditorTestPlay = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = true, .hxc_value = (struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2875, .hxc_runtime = hxc_l_tmp_load_result_n2869, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2871 } };
                          struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n2878 = hxc_l_contentRegistry;
                          hxc_l_gc_roots[835] = (const void *)hxc_l_tmp_load_result_n2878;
                          if (hxc_l_tmp_load_result_n2878 == NULL)
                          {
                            abort();
                          }
                          struct hxc_compiler_interface_dispatch_caxecraft_scenario_ScenarioContentRegistry_value hxc_l_tmp_interface_value_n2879 = (struct hxc_compiler_interface_dispatch_caxecraft_scenario_ScenarioContentRegistry_value){ .object = hxc_l_tmp_load_result_n2878, .table = &hxc_itable_compiler_interface_dispatch_caxecraft_content_RuntimeContentRegistry_itable_layout_caxecraf_hb3f384641e1a61bf };
                          hxc_l_gc_roots[836] = (const void *)hxc_l_tmp_interface_value_n2879.object;
                          struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_call_result_n2880 = hxc_caxecraft_gameplay_StarterKit_starterInventory(hxc_l_tmp_interface_value_n2879);
                          hxc_record_87f21908_destroy(&hxc_l_inventory);
                          hxc_l_inventory = hxc_l_tmp_call_result_n2880;
                          hxc_l_conversation = (struct hxc_optional_caxecraft_app_ConversationState){ .hxc_has_value = false };
                          hxc_string hxc_l_tmp_string_assignment_replacement_owner_n820 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                          if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n820) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n2881 = hxc_l_tmp_string_assignment_replacement_owner_n820;
                          if (hxc_string_release(&hxc_l_activeDialogue) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_l_activeDialogue = hxc_l_tmp_string_assignment_replacement_owned_load_result_n2881;
                          struct hxc_array_ref *hxc_l_tmp_array_create_result_n2882 = NULL;
                          if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(hxc_string), _Alignof(hxc_string), NULL, hxc_array_4c9e169c_element_copy, hxc_array_4c9e169c_element_assign, hxc_array_4c9e169c_element_destroy }, &hxc_l_tmp_array_create_result_n2882) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          if (hxc_array_ref_release(hxc_l_waitingTalks) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_l_waitingTalks = hxc_l_tmp_array_create_result_n2882;
                          hxc_string hxc_l_tmp_string_assignment_replacement_owner_n821 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                          if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n821) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n2883 = hxc_l_tmp_string_assignment_replacement_owner_n821;
                          if (hxc_string_release(&hxc_l_latestJournalId) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_l_latestJournalId = hxc_l_tmp_string_assignment_replacement_owned_load_result_n2883;
                          struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2884 = hxc_l_testLevel_hdbe835d3c43c;
                          hxc_l_gc_roots[837] = (const void *)hxc_l_tmp_load_result_n2884;
                          if (hxc_l_tmp_load_result_n2884 == NULL)
                          {
                            abort();
                          }
                          struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2885 = (*hxc_l_tmp_load_result_n2884).hxc_levelPresentation;
                          hxc_l_gc_roots[838] = (const void *)hxc_l_tmp_class_field_load_result_n2885;
                          if (hxc_l_tmp_class_field_load_result_n2885 == NULL)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_class_field_load_result_n2886 = (*hxc_l_tmp_class_field_load_result_n2885).hxc_startingObjective;
                          hxc_string hxc_l_tmp_string_assignment_replacement_owner_n822 = hxc_l_tmp_class_field_load_result_n2886;
                          if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n822) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n2887 = hxc_l_tmp_string_assignment_replacement_owner_n822;
                          if (hxc_string_release(&hxc_l_currentObjectiveId) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_l_currentObjectiveId = hxc_l_tmp_string_assignment_replacement_owned_load_result_n2887;
                          struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n2888 = hxc_l_testSession;
                          hxc_l_gc_roots[839] = (const void *)hxc_l_tmp_load_result_n2888;
                          hxc_l_gc_roots[840] = (const void *)hxc_l_testLevel_hdbe835d3c43c;
                          struct hxc_caxecraft_app_AvailableInteractionTarget hxc_l_tmp_call_result_n2890 = hxc_caxecraft_app_AvailableInteraction_nearestAvailableInteraction(hxc_l_tmp_load_result_n2888, hxc_l_testLevel_hdbe835d3c43c);
                          hxc_l_tmp_static_call_argument_0_owner_n823 = hxc_l_tmp_call_result_n2890;
                          enum hxc_caxecraft_app_InteractionPrompt hxc_l_tmp_call_result_n2892 = hxc_caxecraft_app_AvailableInteraction_promptForAvailableInteraction(hxc_l_tmp_static_call_argument_0_owner_n823);
                          hxc_l_availableInteractionPrompt = hxc_l_tmp_call_result_n2892;
                          struct hxc_array_ref *hxc_l_tmp_array_local_assignment_replacement_owner_n824 = hxc_l_testEnemies;
                          if (hxc_array_ref_retain(hxc_l_tmp_array_local_assignment_replacement_owner_n824) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          struct hxc_array_ref *hxc_l_tmp_array_local_assignment_replacement_owned_load_result_n2894 = hxc_l_tmp_array_local_assignment_replacement_owner_n824;
                          if (hxc_array_ref_release(hxc_l_enemies) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_l_enemies = hxc_l_tmp_array_local_assignment_replacement_owned_load_result_n2894;
                          hxc_l_swordCombat = (struct hxc_caxecraft_gameplay_SwordCombatState){ .hxc_cooldownTicks = 0 };
                          struct hxc_array_ref *hxc_l_tmp_array_create_result_n2896 = NULL;
                          if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(struct hxc_caxecraft_gameplay_ItemDropState), _Alignof(struct hxc_caxecraft_gameplay_ItemDropState), NULL, hxc_array_7ef113d8_element_copy, hxc_array_7ef113d8_element_assign, hxc_array_7ef113d8_element_destroy }, &hxc_l_tmp_array_create_result_n2896) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          if (hxc_array_ref_release(hxc_l_itemDrops) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_l_itemDrops = hxc_l_tmp_array_create_result_n2896;
                          hxc_l_cameraWaterBlend = 0.0;
                          hxc_l_cameraMode = hxc_caxecraft_domain_PlayerCameraMode_FirstPerson;
                          struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2898 = hxc_l_testLevel_hdbe835d3c43c;
                          hxc_l_gc_roots[841] = (const void *)hxc_l_tmp_load_result_n2898;
                          if (hxc_l_tmp_load_result_n2898 == NULL)
                          {
                            abort();
                          }
                          struct hxc_caxecraft_scenario_ScenarioTransform hxc_l_tmp_class_field_load_result_n2899 = (*hxc_l_tmp_load_result_n2898).hxc_playerSpawn;
                          struct hxc_caxecraft_domain_CompanionPoint hxc_l_tmp_call_result_n2900 = hxc_caxecraft_app_SpawnCameraHeading_headingForSpawn(hxc_l_tmp_class_field_load_result_n2899);
                          struct hxc_caxecraft_domain_CompanionPoint hxc_l_testHeading = hxc_l_tmp_call_result_n2900;
                          hxc_l_lookX = hxc_l_testHeading.hxc_x;
                          hxc_l_lookY = hxc_l_testHeading.hxc_y;
                          hxc_l_lookZ = hxc_l_testHeading.hxc_z;
                          hxc_l_accumulator = 0.0;
                          struct hxc_caxecraft_app_MotionHistory hxc_l_tmp_call_result_n2905 = hxc_caxecraft_app_MotionInterpolation_start(hxc_l_testView.hxc_localPlayer.hxc_body);
                          hxc_l_motionHistory = hxc_l_tmp_call_result_n2905;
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
                          struct hxc_caxecraft_app_TerrainRenderer *hxc_l_tmp_owned_class_field_address_n2906 = &(*hxc_l_self).hxc_terrainRenderer;
                          struct hxc_caxecraft_app_TerrainChunkCache *hxc_l_tmp_owned_class_field_address_n2907 = &(*hxc_l_tmp_owned_class_field_address_n2906).hxc_cache;
                          hxc_caxecraft_app_TerrainChunkCache_invalidateAll(hxc_l_tmp_owned_class_field_address_n2907);
                          if (hxc_l_self == NULL)
                          {
                            abort();
                          }
                          struct hxc_caxecraft_input_NavigationRepeater *hxc_l_tmp_owned_class_field_address_n2908 = &(*hxc_l_self).hxc_editorNavigation;
                          hxc_caxecraft_input_NavigationRepeater_release(hxc_l_tmp_owned_class_field_address_n2908);
                          struct hxc_caxecraft_app_ShortSigns *hxc_l_tmp_load_result_n2909 = hxc_l_shortSigns;
                          if (hxc_l_tmp_load_result_n2909 == NULL)
                          {
                            abort();
                          }
                          hxc_caxecraft_app_ShortSigns_clear(hxc_l_tmp_load_result_n2909);
                          enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n2911 = hxc_caxecraft_app_AppScreen_beginEditorTestPlay(hxc_l_screen);
                          hxc_l_screen = hxc_l_tmp_call_result_n2911;
                          DisableCursor();
                          hxc_enum_e13ea882_destroy(&hxc_l_tmp_static_call_argument_0_owner_n823);
                          hxc_record_df297857_destroy(&hxc_l_snapshot);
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
                    struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_load_result_n2912 = hxc_l_proposedRuntime;
                    hxc_l_gc_roots[783] = (const void *)hxc_l_tmp_load_result_n2912;
                    if (hxc_l_tmp_load_result_n2912 == NULL)
                    {
                      abort();
                    }
                    hxc_caxecraft_app_EditorTestPlayRuntime_stop(hxc_l_tmp_load_result_n2912);
                    struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n2913 = hxc_l_editorScreen;
                    hxc_l_gc_roots[784] = (const void *)hxc_l_tmp_load_result_n2913;
                    hxc_l_tmp_static_call_argument_2_owner_n826 = (struct hxc_optional_caxecraft_scenario_FlowFailure){ .hxc_has_value = false };
                    hxc_caxecraft_app_CaxecraftApp_finishEditorScreenTest(hxc_l_tmp_load_result_n2913, false, hxc_l_tmp_static_call_argument_2_owner_n826, false);
                    hxc_optional_6514a383_destroy(&hxc_l_tmp_static_call_argument_2_owner_n826);
                    break;
                  }
                default:
                  {
                    abort();
                  }
              }
              hxc_enum_447e0e6e_destroy(&hxc_l_tmp_enum_switch_subject_owner_n795);
              hxc_record_79135587_destroy(&hxc_l_tmp_instance_call_argument_0_owner_n794);
              hxc_record_afcab840_destroy(&hxc_l_tmp_record_field_localPlayer_receiver_owner_n791);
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
        hxc_enum_e13ea882_destroy(&hxc_l_tmp_static_call_argument_0_owner_n572);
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
      hxc_l_run_h1a2c73b922b9 = hxc_l_activeEditorTestPlay;
      if (hxc_optional_d8c3ad0a_retain(&hxc_l_run_h1a2c73b922b9) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_l_gc_roots[226] = hxc_l_run_h1a2c73b922b9.hxc_has_value ? (const void *)hxc_l_run_h1a2c73b922b9.hxc_value.hxc_runtime : NULL;
      hxc_l_gc_roots[227] = hxc_l_run_h1a2c73b922b9.hxc_has_value ? (const void *)hxc_l_run_h1a2c73b922b9.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
      hxc_l_gc_roots[228] = hxc_l_run_h1a2c73b922b9.hxc_has_value ? (const void *)hxc_l_run_h1a2c73b922b9.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
      hxc_l_gc_roots[229] = hxc_l_run_h1a2c73b922b9.hxc_has_value ? (const void *)hxc_l_run_h1a2c73b922b9.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
      hxc_l_gc_roots[230] = hxc_l_run_h1a2c73b922b9.hxc_has_value ? (const void *)hxc_l_run_h1a2c73b922b9.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
      if (!hxc_l_run_h1a2c73b922b9.hxc_has_value)
      {
        if (hxc_io_println((hxc_string){ (const uint8_t *)"caxecraft: editor Test Play stop had no active run", 50, true, NULL }) != HXC_STATUS_OK)
        {
          abort();
        }
        struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n420 = hxc_l_editorScreen;
        hxc_l_gc_roots[233] = (const void *)hxc_l_tmp_load_result_n420;
        hxc_l_tmp_static_call_argument_2_owner_n209 = (struct hxc_optional_caxecraft_scenario_FlowFailure){ .hxc_has_value = false };
        hxc_caxecraft_app_CaxecraftApp_finishEditorScreenTest(hxc_l_tmp_load_result_n420, false, hxc_l_tmp_static_call_argument_2_owner_n209, false);
        enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n423 = hxc_caxecraft_app_AppScreen_finishEditorTestPlay(hxc_l_screen);
        hxc_l_screen = hxc_l_tmp_call_result_n423;
        hxc_optional_6514a383_destroy(&hxc_l_tmp_static_call_argument_2_owner_n209);
      }
      else
      {
        struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_tmp_load_result_n424 = hxc_l_run_h1a2c73b922b9;
        hxc_l_gc_roots[234] = hxc_l_tmp_load_result_n424.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n424.hxc_value.hxc_runtime : NULL;
        hxc_l_gc_roots[235] = hxc_l_tmp_load_result_n424.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n424.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
        hxc_l_gc_roots[236] = hxc_l_tmp_load_result_n424.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n424.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
        hxc_l_gc_roots[237] = hxc_l_tmp_load_result_n424.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n424.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
        hxc_l_gc_roots[238] = hxc_l_tmp_load_result_n424.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n424.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
        if (!hxc_l_tmp_load_result_n424.hxc_has_value)
        {
          abort();
        }
        hxc_l_gc_roots[239] = (const void *)hxc_l_tmp_load_result_n424.hxc_value.hxc_runtime;
        hxc_l_gc_roots[240] = (const void *)hxc_l_tmp_load_result_n424.hxc_value.hxc_snapshot.hxc_campaignLevel;
        hxc_l_gc_roots[241] = (const void *)hxc_l_tmp_load_result_n424.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel;
        hxc_l_gc_roots[242] = (const void *)hxc_l_tmp_load_result_n424.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal;
        hxc_l_gc_roots[243] = (const void *)hxc_l_tmp_load_result_n424.hxc_value.hxc_snapshot.hxc_preparedPortal;
        struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_optional_record_field_project_n426 = hxc_l_tmp_load_result_n424.hxc_value.hxc_runtime;
        hxc_l_gc_roots[244] = (const void *)hxc_l_tmp_optional_record_field_project_n426;
        if (hxc_l_tmp_optional_record_field_project_n426 == NULL)
        {
          abort();
        }
        struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_class_field_load_result_n427 = (*hxc_l_tmp_optional_record_field_project_n426).hxc_active;
        hxc_l_gc_roots[245] = (const void *)hxc_l_tmp_class_field_load_result_n427;
        struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_stoppedLevel = hxc_l_tmp_class_field_load_result_n427;
        struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_load_result_n428 = hxc_l_stoppedLevel;
        hxc_l_gc_roots[246] = (const void *)hxc_l_tmp_load_result_n428;
        hxc_l_gc_roots[247] = (const void *)NULL;
        struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_tmp_conditional_result_n212 = (struct hxc_optional_caxecraft_scenario_FlowFailure){ .hxc_has_value = false };
        if (hxc_l_tmp_load_result_n428 == NULL)
        {
          hxc_l_tmp_conditional_result_n212 = (struct hxc_optional_caxecraft_scenario_FlowFailure){ .hxc_has_value = false };
        }
        else
        {
          struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_load_result_n429 = hxc_l_stoppedLevel;
          hxc_l_gc_roots[248] = (const void *)hxc_l_tmp_load_result_n429;
          if (hxc_l_tmp_load_result_n429 == NULL)
          {
            abort();
          }
          struct hxc_caxecraft_content_ActiveContent *hxc_l_tmp_class_field_load_result_n430 = (*hxc_l_tmp_load_result_n429).hxc_content;
          hxc_l_gc_roots[249] = (const void *)hxc_l_tmp_class_field_load_result_n430;
          if (hxc_l_tmp_class_field_load_result_n430 == NULL)
          {
            abort();
          }
          struct hxc_caxecraft_content_LoadedContentGeneration *hxc_l_tmp_class_field_load_result_n431 = (*hxc_l_tmp_class_field_load_result_n430).hxc_active;
          hxc_l_gc_roots[250] = (const void *)hxc_l_tmp_class_field_load_result_n431;
          if (hxc_l_tmp_class_field_load_result_n431 == NULL)
          {
            abort();
          }
          struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_class_field_load_result_n432 = (*hxc_l_tmp_class_field_load_result_n431).hxc_ownedSession;
          hxc_l_gc_roots[251] = (const void *)hxc_l_tmp_class_field_load_result_n432;
          if (hxc_l_tmp_class_field_load_result_n432 == NULL)
          {
            abort();
          }
          struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_tmp_instance_call_result_n433 = hxc_caxecraft_domain_GameSession_ruleFailure(hxc_l_tmp_class_field_load_result_n432);
          hxc_l_tmp_conditional_result_n212 = hxc_l_tmp_instance_call_result_n433;
        }
        hxc_l_ruleFailure = hxc_l_tmp_conditional_result_n212;
        struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_tmp_load_result_n435 = hxc_l_run_h1a2c73b922b9;
        hxc_l_gc_roots[252] = hxc_l_tmp_load_result_n435.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n435.hxc_value.hxc_runtime : NULL;
        hxc_l_gc_roots[253] = hxc_l_tmp_load_result_n435.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n435.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
        hxc_l_gc_roots[254] = hxc_l_tmp_load_result_n435.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n435.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
        hxc_l_gc_roots[255] = hxc_l_tmp_load_result_n435.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n435.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
        hxc_l_gc_roots[256] = hxc_l_tmp_load_result_n435.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n435.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
        if (!hxc_l_tmp_load_result_n435.hxc_has_value)
        {
          abort();
        }
        hxc_l_gc_roots[257] = (const void *)hxc_l_tmp_load_result_n435.hxc_value.hxc_runtime;
        hxc_l_gc_roots[258] = (const void *)hxc_l_tmp_load_result_n435.hxc_value.hxc_snapshot.hxc_campaignLevel;
        hxc_l_gc_roots[259] = (const void *)hxc_l_tmp_load_result_n435.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel;
        hxc_l_gc_roots[260] = (const void *)hxc_l_tmp_load_result_n435.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal;
        hxc_l_gc_roots[261] = (const void *)hxc_l_tmp_load_result_n435.hxc_value.hxc_snapshot.hxc_preparedPortal;
        struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_optional_record_field_project_n437 = hxc_l_tmp_load_result_n435.hxc_value.hxc_runtime;
        hxc_l_gc_roots[262] = (const void *)hxc_l_tmp_optional_record_field_project_n437;
        if (hxc_l_tmp_optional_record_field_project_n437 == NULL)
        {
          abort();
        }
        hxc_caxecraft_app_EditorTestPlayRuntime_stop(hxc_l_tmp_optional_record_field_project_n437);
        hxc_l_gc_roots[263] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_runtime : NULL;
        hxc_l_gc_roots[264] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
        hxc_l_gc_roots[265] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
        hxc_l_gc_roots[266] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
        hxc_l_gc_roots[267] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
        hxc_optional_d8c3ad0a_destroy(&hxc_l_activeEditorTestPlay);
        hxc_l_activeEditorTestPlay = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false };
        struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n438 = hxc_l_levelProblems;
        if (hxc_l_tmp_load_result_n438 == NULL)
        {
          abort();
        }
        hxc_caxecraft_app_LevelProblemBoard_clear(hxc_l_tmp_load_result_n438);
        struct hxc_caxecraft_app_ShortSigns *hxc_l_tmp_load_result_n439 = hxc_l_shortSigns;
        if (hxc_l_tmp_load_result_n439 == NULL)
        {
          abort();
        }
        hxc_caxecraft_app_ShortSigns_clear(hxc_l_tmp_load_result_n439);
        struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n440 = hxc_l_editorScreen;
        hxc_l_gc_roots[268] = (const void *)hxc_l_tmp_load_result_n440;
        struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_tmp_load_result_n441 = hxc_l_ruleFailure;
        hxc_caxecraft_app_CaxecraftApp_finishEditorScreenTest(hxc_l_tmp_load_result_n440, true, hxc_l_tmp_load_result_n441, hxc_l_levelFault);
        enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n444 = hxc_caxecraft_app_AppScreen_finishEditorTestPlay(hxc_l_screen);
        hxc_l_screen = hxc_l_tmp_call_result_n444;
        struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_tmp_load_result_n445 = hxc_l_run_h1a2c73b922b9;
        hxc_l_gc_roots[269] = hxc_l_tmp_load_result_n445.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n445.hxc_value.hxc_runtime : NULL;
        hxc_l_gc_roots[270] = hxc_l_tmp_load_result_n445.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n445.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
        hxc_l_gc_roots[271] = hxc_l_tmp_load_result_n445.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n445.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
        hxc_l_gc_roots[272] = hxc_l_tmp_load_result_n445.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n445.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
        hxc_l_gc_roots[273] = hxc_l_tmp_load_result_n445.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n445.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
        if (!hxc_l_tmp_load_result_n445.hxc_has_value)
        {
          abort();
        }
        hxc_l_gc_roots[274] = (const void *)hxc_l_tmp_load_result_n445.hxc_value.hxc_runtime;
        hxc_l_gc_roots[275] = (const void *)hxc_l_tmp_load_result_n445.hxc_value.hxc_snapshot.hxc_campaignLevel;
        hxc_l_gc_roots[276] = (const void *)hxc_l_tmp_load_result_n445.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel;
        hxc_l_gc_roots[277] = (const void *)hxc_l_tmp_load_result_n445.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal;
        hxc_l_gc_roots[278] = (const void *)hxc_l_tmp_load_result_n445.hxc_value.hxc_snapshot.hxc_preparedPortal;
        hxc_l_gc_roots[279] = (const void *)hxc_l_tmp_load_result_n445.hxc_value.hxc_snapshot.hxc_campaignLevel;
        hxc_l_gc_roots[280] = (const void *)hxc_l_tmp_load_result_n445.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel;
        hxc_l_gc_roots[281] = (const void *)hxc_l_tmp_load_result_n445.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal;
        hxc_l_gc_roots[282] = (const void *)hxc_l_tmp_load_result_n445.hxc_value.hxc_snapshot.hxc_preparedPortal;
        hxc_l_saved = hxc_l_tmp_load_result_n445.hxc_value.hxc_snapshot;
        if (hxc_record_df297857_retain(&hxc_l_saved) != HXC_STATUS_OK)
        {
          abort();
        }
        struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owner_n214 = hxc_l_saved.hxc_inventory;
        if (hxc_record_87f21908_retain(&hxc_l_tmp_record_assignment_replacement_owner_n214) != HXC_STATUS_OK)
        {
          abort();
        }
        struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owned_load_result_n449 = hxc_l_tmp_record_assignment_replacement_owner_n214;
        hxc_record_87f21908_destroy(&hxc_l_inventory);
        hxc_l_inventory = hxc_l_tmp_record_assignment_replacement_owned_load_result_n449;
        hxc_l_conversation = hxc_l_saved.hxc_conversation;
        hxc_string hxc_l_tmp_string_assignment_replacement_owner_n215 = hxc_l_saved.hxc_activeDialogue;
        if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n215) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n452 = hxc_l_tmp_string_assignment_replacement_owner_n215;
        if (hxc_string_release(&hxc_l_activeDialogue) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_activeDialogue = hxc_l_tmp_string_assignment_replacement_owned_load_result_n452;
        struct hxc_array_ref *hxc_l_tmp_array_local_assignment_replacement_owner_n216 = hxc_l_saved.hxc_waitingTalks;
        if (hxc_array_ref_retain(hxc_l_tmp_array_local_assignment_replacement_owner_n216) != HXC_STATUS_OK)
        {
          abort();
        }
        struct hxc_array_ref *hxc_l_tmp_array_local_assignment_replacement_owned_load_result_n454 = hxc_l_tmp_array_local_assignment_replacement_owner_n216;
        if (hxc_array_ref_release(hxc_l_waitingTalks) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_waitingTalks = hxc_l_tmp_array_local_assignment_replacement_owned_load_result_n454;
        hxc_string hxc_l_tmp_string_assignment_replacement_owner_n217 = hxc_l_saved.hxc_latestJournalId;
        if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n217) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n456 = hxc_l_tmp_string_assignment_replacement_owner_n217;
        if (hxc_string_release(&hxc_l_latestJournalId) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_latestJournalId = hxc_l_tmp_string_assignment_replacement_owned_load_result_n456;
        hxc_string hxc_l_tmp_string_assignment_replacement_owner_n218 = hxc_l_saved.hxc_currentObjectiveId;
        if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n218) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n458 = hxc_l_tmp_string_assignment_replacement_owner_n218;
        if (hxc_string_release(&hxc_l_currentObjectiveId) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_currentObjectiveId = hxc_l_tmp_string_assignment_replacement_owned_load_result_n458;
        hxc_l_availableInteractionPrompt = hxc_l_saved.hxc_availableInteractionPrompt;
        struct hxc_array_ref *hxc_l_tmp_array_local_assignment_replacement_owner_n219 = hxc_l_saved.hxc_enemies;
        if (hxc_array_ref_retain(hxc_l_tmp_array_local_assignment_replacement_owner_n219) != HXC_STATUS_OK)
        {
          abort();
        }
        struct hxc_array_ref *hxc_l_tmp_array_local_assignment_replacement_owned_load_result_n461 = hxc_l_tmp_array_local_assignment_replacement_owner_n219;
        if (hxc_array_ref_release(hxc_l_enemies) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_enemies = hxc_l_tmp_array_local_assignment_replacement_owned_load_result_n461;
        hxc_l_swordCombat = hxc_l_saved.hxc_swordCombat;
        struct hxc_array_ref *hxc_l_tmp_array_local_assignment_replacement_owner_n220 = hxc_l_saved.hxc_itemDrops;
        if (hxc_array_ref_retain(hxc_l_tmp_array_local_assignment_replacement_owner_n220) != HXC_STATUS_OK)
        {
          abort();
        }
        struct hxc_array_ref *hxc_l_tmp_array_local_assignment_replacement_owned_load_result_n464 = hxc_l_tmp_array_local_assignment_replacement_owner_n220;
        if (hxc_array_ref_release(hxc_l_itemDrops) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_itemDrops = hxc_l_tmp_array_local_assignment_replacement_owned_load_result_n464;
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
        hxc_string hxc_l_tmp_string_assignment_replacement_owner_n221 = hxc_l_saved.hxc_pendingCampaignLabel;
        if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n221) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n488 = hxc_l_tmp_string_assignment_replacement_owner_n221;
        if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_pendingCampaignLabel = hxc_l_tmp_string_assignment_replacement_owned_load_result_n488;
        hxc_l_loadingFramePresented = hxc_l_saved.hxc_loadingFramePresented;
        hxc_string hxc_l_tmp_string_assignment_replacement_owner_n222 = hxc_l_saved.hxc_levelLabel;
        if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n222) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n491 = hxc_l_tmp_string_assignment_replacement_owner_n222;
        if (hxc_string_release(&hxc_l_levelLabel) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_levelLabel = hxc_l_tmp_string_assignment_replacement_owned_load_result_n491;
        hxc_l_selectedCampaignLevelIndex = hxc_l_saved.hxc_selectedCampaignLevelIndex;
        hxc_l_gc_roots[286] = (const void *)hxc_l_saved.hxc_preparedPortal;
        hxc_l_preparedPortal = hxc_l_saved.hxc_preparedPortal;
        if (hxc_l_self == NULL)
        {
          abort();
        }
        struct hxc_caxecraft_app_TerrainRenderer *hxc_l_tmp_owned_class_field_address_n494 = &(*hxc_l_self).hxc_terrainRenderer;
        struct hxc_caxecraft_app_TerrainChunkCache *hxc_l_tmp_owned_class_field_address_n495 = &(*hxc_l_tmp_owned_class_field_address_n494).hxc_cache;
        hxc_caxecraft_app_TerrainChunkCache_invalidateAll(hxc_l_tmp_owned_class_field_address_n495);
        if (hxc_l_self == NULL)
        {
          abort();
        }
        struct hxc_caxecraft_input_NavigationRepeater *hxc_l_tmp_owned_class_field_address_n496 = &(*hxc_l_self).hxc_editorNavigation;
        hxc_caxecraft_input_NavigationRepeater_release(hxc_l_tmp_owned_class_field_address_n496);
        EnableCursor();
        hxc_record_df297857_destroy(&hxc_l_saved);
        hxc_optional_6514a383_destroy(&hxc_l_ruleFailure);
      }
      hxc_l_levelFault = false;
      BeginDrawing();
      ClearBackground((struct Color){ .r = 126, .g = 190, .b = 201, .a = 255 });
      EndDrawing();
      hxc_l_frameCount = hxc_i32_add_wrapping(hxc_l_frameCount, 1);
      hxc_optional_d8c3ad0a_destroy(&hxc_l_run_h1a2c73b922b9);
      hxc_record_afcab840_destroy(&hxc_l_initialView);
    }
    hxc_l_gc_roots[142] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_runtime : NULL;
    hxc_l_gc_roots[143] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
    hxc_l_gc_roots[144] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
    hxc_l_gc_roots[145] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
    hxc_l_gc_roots[146] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
    hxc_l_unfinishedEditorTestPlay = hxc_l_activeEditorTestPlay;
    if (hxc_optional_d8c3ad0a_retain(&hxc_l_unfinishedEditorTestPlay) != HXC_STATUS_OK)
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
      struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_tmp_load_result_n2919 = hxc_l_unfinishedEditorTestPlay;
      hxc_l_gc_roots[842] = hxc_l_tmp_load_result_n2919.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n2919.hxc_value.hxc_runtime : NULL;
      hxc_l_gc_roots[843] = hxc_l_tmp_load_result_n2919.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n2919.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
      hxc_l_gc_roots[844] = hxc_l_tmp_load_result_n2919.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n2919.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
      hxc_l_gc_roots[845] = hxc_l_tmp_load_result_n2919.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n2919.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
      hxc_l_gc_roots[846] = hxc_l_tmp_load_result_n2919.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n2919.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
      if (!hxc_l_tmp_load_result_n2919.hxc_has_value)
      {
        abort();
      }
      hxc_l_gc_roots[847] = (const void *)hxc_l_tmp_load_result_n2919.hxc_value.hxc_runtime;
      hxc_l_gc_roots[848] = (const void *)hxc_l_tmp_load_result_n2919.hxc_value.hxc_snapshot.hxc_campaignLevel;
      hxc_l_gc_roots[849] = (const void *)hxc_l_tmp_load_result_n2919.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel;
      hxc_l_gc_roots[850] = (const void *)hxc_l_tmp_load_result_n2919.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal;
      hxc_l_gc_roots[851] = (const void *)hxc_l_tmp_load_result_n2919.hxc_value.hxc_snapshot.hxc_preparedPortal;
      struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_optional_record_field_project_n2921 = hxc_l_tmp_load_result_n2919.hxc_value.hxc_runtime;
      hxc_l_gc_roots[852] = (const void *)hxc_l_tmp_optional_record_field_project_n2921;
      if (hxc_l_tmp_optional_record_field_project_n2921 == NULL)
      {
        abort();
      }
      hxc_caxecraft_app_EditorTestPlayRuntime_stop(hxc_l_tmp_optional_record_field_project_n2921);
      hxc_l_gc_roots[853] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_runtime : NULL;
      hxc_l_gc_roots[854] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
      hxc_l_gc_roots[855] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
      hxc_l_gc_roots[856] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
      hxc_l_gc_roots[857] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
      hxc_optional_d8c3ad0a_destroy(&hxc_l_activeEditorTestPlay);
      hxc_l_activeEditorTestPlay = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false };
      struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n2922 = hxc_l_editorScreen;
      hxc_l_gc_roots[858] = (const void *)hxc_l_tmp_load_result_n2922;
      hxc_l_tmp_static_call_argument_2_owner_n828 = (struct hxc_optional_caxecraft_scenario_FlowFailure){ .hxc_has_value = false };
      hxc_caxecraft_app_CaxecraftApp_finishEditorScreenTest(hxc_l_tmp_load_result_n2922, false, hxc_l_tmp_static_call_argument_2_owner_n828, false);
      hxc_optional_6514a383_destroy(&hxc_l_tmp_static_call_argument_2_owner_n828);
    }
    EnableCursor();
    struct hxc_caxecraft_audio_GameAudio *hxc_l_tmp_load_result_n2924 = hxc_l_audio;
    hxc_l_gc_roots[859] = (const void *)hxc_l_tmp_load_result_n2924;
    if (hxc_l_tmp_load_result_n2924 == NULL)
    {
      abort();
    }
    hxc_caxecraft_audio_GameAudio_close(hxc_l_tmp_load_result_n2924);
    struct hxc_caxecraft_app_RuntimeVoxelModelCatalog *hxc_l_tmp_load_result_n2925 = hxc_l_runtimeModels;
    hxc_l_gc_roots[860] = (const void *)hxc_l_tmp_load_result_n2925;
    if (hxc_l_tmp_load_result_n2925 == NULL)
    {
      abort();
    }
    hxc_caxecraft_app_RuntimeVoxelModelCatalog_unload(hxc_l_tmp_load_result_n2925);
    struct hxc_caxecraft_app_RuntimeTextureAtlasCatalog *hxc_l_tmp_load_result_n2926 = hxc_l_runtimeTextures;
    hxc_l_gc_roots[861] = (const void *)hxc_l_tmp_load_result_n2926;
    if (hxc_l_tmp_load_result_n2926 == NULL)
    {
      abort();
    }
    hxc_caxecraft_app_RuntimeTextureAtlasCatalog_unload(hxc_l_tmp_load_result_n2926);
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
    struct hxc_caxecraft_app_UiText *hxc_l_tmp_load_result_n2943 = hxc_l_ui;
    hxc_l_gc_roots[862] = (const void *)hxc_l_tmp_load_result_n2943;
    if (hxc_l_tmp_load_result_n2943 == NULL)
    {
      abort();
    }
    hxc_caxecraft_app_UiText_unload(hxc_l_tmp_load_result_n2943);
    CloseWindow();
    hxc_optional_d8c3ad0a_destroy(&hxc_l_unfinishedEditorTestPlay);
    if (hxc_string_release(&hxc_l_tmp_object_storage_n150.hxc_answer) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_optional_ec65b701_destroy(&hxc_l_tmp_object_storage_n148.hxc_shown);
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
    hxc_optional_d8c3ad0a_destroy(&hxc_l_activeEditorTestPlay);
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
  struct hxc_caxecraft_app_UiText *hxc_l_tmp_load_result_n206 = hxc_l_ui;
  hxc_l_gc_roots[117] = (const void *)hxc_l_tmp_load_result_n206;
  if (hxc_l_tmp_load_result_n206 == NULL)
  {
    abort();
  }
  hxc_caxecraft_app_UiText_unload(hxc_l_tmp_load_result_n206);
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
  hxc_optional_d8c3ad0a_destroy(&hxc_l_activeEditorTestPlay);
  hxc_record_f6127605_destroy(&hxc_l_tmp_record_field_logicalPath_receiver_owner_n16);
  hxc_enum_fcb4401b_destroy(&hxc_l_g_h14daa0fd57c5);
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return;
}
