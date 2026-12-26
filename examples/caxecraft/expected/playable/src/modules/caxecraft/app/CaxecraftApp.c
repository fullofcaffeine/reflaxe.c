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

hxc_string hxc_caxecraft_app_CaxecraftApp_conversationSpeakerLabel(hxc_string hxc_l_id)
{
  hxc_string hxc_l_tmp_compound_string_left_owner_n15 = { 0 };
  hxc_string hxc_l_tmp_compound_string_left_owner_n16 = { 0 };
  hxc_string hxc_l_tmp_compound_string_right_owner_n20 = { 0 };
  hxc_string hxc_l_stem = { 0 };
  hxc_string hxc_l_output_b = { 0 };
  hxc_string hxc_l_source = hxc_l_id;
  if (hxc_string_retain(hxc_l_source) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_load_result_n0 = hxc_l_source;
  if (hxc_l_tmp_load_result_n0.data == NULL)
  {
    abort();
  }
  if ((hxc_string){ (const uint8_t *)".", 1, true, NULL }.data == NULL)
  {
    abort();
  }
  int32_t hxc_l_tmp_string_last_index_of_result_n1;
  if (hxc_string_last_index_of(hxc_l_tmp_load_result_n0, (hxc_string){ (const uint8_t *)".", 1, true, NULL }, false, 0, &hxc_l_tmp_string_last_index_of_result_n1) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_separator = hxc_l_tmp_string_last_index_of_result_n1;
  int32_t hxc_l_tmp_load_result_n2 = hxc_l_separator;
  bool hxc_l_tmp_short_circuit_result_n4 = hxc_l_tmp_load_result_n2 >= 0;
  if (hxc_l_tmp_load_result_n2 >= 0)
  {
    int32_t hxc_l_tmp_load_result_n3 = hxc_l_separator;
    hxc_string hxc_l_tmp_load_result_n4 = hxc_l_source;
    if (hxc_l_tmp_load_result_n4.data == NULL)
    {
      abort();
    }
    int32_t hxc_l_tmp_string_length_result_n5;
    if (hxc_string_haxe_length(hxc_l_tmp_load_result_n4, &hxc_l_tmp_string_length_result_n5) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_short_circuit_result_n4 = hxc_i32_add_wrapping(hxc_l_tmp_load_result_n3, 1) < hxc_l_tmp_string_length_result_n5;
  }
  bool hxc_l_tmp_short_circuit_load_result_n6 = hxc_l_tmp_short_circuit_result_n4;
  hxc_string hxc_l_tmp_conditional_managed_result_n5 = { 0 };
  if (hxc_l_tmp_short_circuit_load_result_n6)
  {
    hxc_string hxc_l_tmp_load_result_n7 = hxc_l_source;
    if (hxc_l_tmp_load_result_n7.data == NULL)
    {
      abort();
    }
    hxc_string hxc_l_tmp_string_substring_result_n9 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_substring(hxc_l_tmp_load_result_n7, hxc_i32_add_wrapping(hxc_l_separator, 1), false, 0, &hxc_l_tmp_string_substring_result_n9) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_string hxc_l_tmp_string_substring_owner_n6 = { 0 };
    hxc_l_tmp_string_substring_owner_n6 = hxc_l_tmp_string_substring_result_n9;
    if (hxc_string_retain(hxc_l_tmp_string_substring_owner_n6) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_string hxc_l_tmp_string_substring_owned_result_n10 = hxc_l_tmp_string_substring_owner_n6;
    hxc_l_tmp_conditional_managed_result_n5 = hxc_l_tmp_string_substring_owned_result_n10;
  }
  else
  {
    hxc_l_tmp_conditional_managed_result_n5 = hxc_l_source;
    if (hxc_string_retain(hxc_l_tmp_conditional_managed_result_n5) != HXC_STATUS_OK)
    {
      abort();
    }
  }
  hxc_string hxc_l_tmp_conditional_managed_move_result_n12 = hxc_l_tmp_conditional_managed_result_n5;
  hxc_l_stem = hxc_l_tmp_conditional_managed_move_result_n12;
  hxc_l_output_b = (hxc_string){ (const uint8_t *)"", 0, true, NULL };
  if (hxc_string_retain(hxc_l_output_b) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_g = 0;
  hxc_string hxc_l_tmp_load_result_n13 = hxc_l_stem;
  if (hxc_l_tmp_load_result_n13.data == NULL)
  {
    abort();
  }
  int32_t hxc_l_tmp_string_length_result_n14;
  if (hxc_string_haxe_length(hxc_l_tmp_load_result_n13, &hxc_l_tmp_string_length_result_n14) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_g1 = hxc_l_tmp_string_length_result_n14;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n15 = hxc_l_g;
    if (!(hxc_l_tmp_load_result_n15 < hxc_l_g1))
    {
      break;
    }
    int32_t hxc_l_tmp_increment_load_result_n17 = hxc_l_g;
    hxc_l_g = hxc_i32_add_wrapping(hxc_l_tmp_increment_load_result_n17, 1);
    int32_t hxc_l_index = hxc_l_tmp_increment_load_result_n17;
    hxc_string hxc_l_tmp_load_result_n18 = hxc_l_stem;
    if (hxc_l_tmp_load_result_n18.data == NULL)
    {
      abort();
    }
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_string_char_code_at_result_n20 = (struct hxc_optional_value_h76f8e80e9d2b){ .hxc_has_value = false };
    hxc_l_tmp_string_char_code_at_result_n20.hxc_has_value = hxc_string_char_code_at(hxc_l_tmp_load_result_n18, hxc_l_index, &hxc_l_tmp_string_char_code_at_result_n20.hxc_value);
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_code = hxc_l_tmp_string_char_code_at_result_n20;
    struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_optional_scalar_equality_optional_n12 = hxc_l_code;
    int32_t hxc_l_tmp_optional_scalar_equality_scalar_n13 = 45;
    bool hxc_l_tmp_optional_scalar_equality_result_n14 = false;
    if (hxc_l_tmp_optional_scalar_equality_optional_n12.hxc_has_value)
    {
      struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_optional_scalar_compare_optional_load_result_n23 = hxc_l_tmp_optional_scalar_equality_optional_n12;
      int32_t hxc_l_tmp_optional_scalar_compare_scalar_load_result_n24 = hxc_l_tmp_optional_scalar_equality_scalar_n13;
      if (!hxc_l_tmp_optional_scalar_compare_optional_load_result_n23.hxc_has_value)
      {
        abort();
      }
      hxc_l_tmp_optional_scalar_equality_result_n14 = hxc_l_tmp_optional_scalar_compare_optional_load_result_n23.hxc_value == hxc_l_tmp_optional_scalar_compare_scalar_load_result_n24;
    }
    if (hxc_l_tmp_optional_scalar_equality_result_n14)
    {
      hxc_l_tmp_compound_string_left_owner_n15 = hxc_l_output_b;
      if (hxc_string_retain(hxc_l_tmp_compound_string_left_owner_n15) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_string hxc_l_tmp_string_concat_result_n28 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
      if (hxc_string_concat_ref(hxc_l_tmp_compound_string_left_owner_n15, (hxc_string){ (const uint8_t *)" ", 1, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n28) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_output_b) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_l_output_b = hxc_l_tmp_string_concat_result_n28;
      if (hxc_string_release(&hxc_l_tmp_compound_string_left_owner_n15) != HXC_STATUS_OK)
      {
        abort();
      }
    }
    else
    {
      hxc_l_tmp_compound_string_left_owner_n16 = hxc_l_output_b;
      if (hxc_string_retain(hxc_l_tmp_compound_string_left_owner_n16) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_string hxc_l_tmp_compound_string_left_flow_n17 = hxc_l_tmp_compound_string_left_owner_n16;
      struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_load_result_n31 = hxc_l_code;
      if (!hxc_l_tmp_load_result_n31.hxc_has_value)
      {
        abort();
      }
      bool hxc_l_tmp_short_circuit_result_n18 = hxc_l_tmp_load_result_n31.hxc_value >= 97;
      if (hxc_l_tmp_load_result_n31.hxc_value >= 97)
      {
        struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_load_result_n33 = hxc_l_code;
        if (!hxc_l_tmp_load_result_n33.hxc_has_value)
        {
          abort();
        }
        hxc_l_tmp_short_circuit_result_n18 = hxc_l_tmp_load_result_n33.hxc_value <= 122;
      }
      bool hxc_l_tmp_short_circuit_load_result_n35 = hxc_l_tmp_short_circuit_result_n18;
      int32_t hxc_l_tmp_conditional_result_n19 = 0;
      if (hxc_l_tmp_short_circuit_load_result_n35)
      {
        struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_load_result_n36 = hxc_l_code;
        if (!hxc_l_tmp_load_result_n36.hxc_has_value)
        {
          abort();
        }
        hxc_l_tmp_conditional_result_n19 = hxc_i32_subtract_wrapping(hxc_l_tmp_load_result_n36.hxc_value, 32);
      }
      else
      {
        struct hxc_optional_value_h76f8e80e9d2b hxc_l_tmp_load_result_n38 = hxc_l_code;
        if (!hxc_l_tmp_load_result_n38.hxc_has_value)
        {
          abort();
        }
        hxc_l_tmp_conditional_result_n19 = hxc_l_tmp_load_result_n38.hxc_value;
      }
      hxc_string hxc_l_tmp_string_from_scalar_result_n41 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
      if (hxc_string_from_scalar(hxc_l_tmp_conditional_result_n19, hxc_default_allocator(), &hxc_l_tmp_string_from_scalar_result_n41) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_l_tmp_compound_string_right_owner_n20 = hxc_l_tmp_string_from_scalar_result_n41;
      hxc_string hxc_l_tmp_compound_string_right_borrow_result_n42 = hxc_l_tmp_compound_string_right_owner_n20;
      hxc_string hxc_l_tmp_string_concat_result_n44 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
      if (hxc_string_concat_ref(hxc_l_tmp_compound_string_left_flow_n17, hxc_l_tmp_compound_string_right_borrow_result_n42, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n44) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_output_b) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_l_output_b = hxc_l_tmp_string_concat_result_n44;
      if (hxc_string_release(&hxc_l_tmp_compound_string_right_owner_n20) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_tmp_compound_string_left_owner_n16) != HXC_STATUS_OK)
      {
        abort();
      }
    }
  }
  hxc_string hxc_l_tmp_load_result_n45 = hxc_l_output_b;
  if (hxc_string_release(&hxc_l_stem) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_string_release(&hxc_l_source) != HXC_STATUS_OK)
  {
    abort();
  }
  return hxc_l_tmp_load_result_n45;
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

void hxc_caxecraft_app_CaxecraftApp_drawActionNotice(struct hxc_caxecraft_app_HudView hxc_l_view_ha6aad0cdcbd5, struct hxc_caxecraft_app_HudLayout hxc_l_layout, struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_uiCatalog, int32_t hxc_l_locale, struct Color hxc_l_color)
{
  const void *volatile hxc_l_gc_roots[22] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_view_ha6aad0cdcbd5.hxc_presentation;
  hxc_l_gc_roots[1] = (const void *)hxc_l_uiCatalog;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 22, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_value1_hff6dc1a5f25f = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n13 = { 0 };
  hxc_string hxc_l_value1_hbd5f2c531086 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n18 = { 0 };
  hxc_string hxc_l_value1_h099e9b256deb = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n22 = { 0 };
  hxc_string hxc_l_value1_hdffa5d5ad499 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n26 = { 0 };
  hxc_string hxc_l_value1_h5b1952ebb31c = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n30 = { 0 };
  hxc_string hxc_l_value1_ha21699c54586 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n34 = { 0 };
  hxc_string hxc_l_value1_h432308649ee4 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n39 = { 0 };
  hxc_string hxc_l_value1_hf50de6365707 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n43 = { 0 };
  hxc_string hxc_l_value1_h241f5b34d8ed = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n47 = { 0 };
  hxc_string hxc_l_value1_h38122b9635b9 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n53 = { 0 };
  hxc_string hxc_l_tmp_static_call_argument_1_owner_n54 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n9 = { 0 };
  hxc_string hxc_l_value = (hxc_string){ (const uint8_t *)"", 0, true, NULL };
  if (hxc_string_retain(hxc_l_value) != HXC_STATUS_OK)
  {
    abort();
  }
  struct Color hxc_l_noticeColor = hxc_l_color;
  struct hxc_caxecraft_app_HudFeedbackView hxc_l_feedback = hxc_l_view_ha6aad0cdcbd5.hxc_feedback;
  if (hxc_record_7e170af0_retain(&hxc_l_feedback) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_shortSign = hxc_l_feedback.hxc_shortSign;
  if (hxc_string_retain(hxc_l_shortSign) != HXC_STATUS_OK)
  {
    abort();
  }
  if (!hxc_l_view_ha6aad0cdcbd5.hxc_pointerCaptured)
  {
    if (hxc_l_uiCatalog == NULL)
    {
      abort();
    }
    hxc_string hxc_l_tmp_call_result_n4 = hxc_caxecraft_input_ControlPrompts_capturePromptMessage(hxc_l_view_ha6aad0cdcbd5.hxc_promptDevice);
    hxc_l_tmp_instance_call_argument_1_owner_n9 = hxc_l_tmp_call_result_n4;
    hxc_string hxc_l_tmp_instance_call_result_n6 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_locale, hxc_l_tmp_instance_call_argument_1_owner_n9);
    if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_value = hxc_l_tmp_instance_call_result_n6;
    if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n9) != HXC_STATUS_OK)
    {
      abort();
    }
  }
  else
  {
    if (hxc_l_feedback.hxc_enemyAttacked)
    {
      hxc_l_gc_roots[2] = (const void *)hxc_l_view_ha6aad0cdcbd5.hxc_presentation;
      struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_view_heb6c9c299dc9 = hxc_l_view_ha6aad0cdcbd5.hxc_presentation;
      hxc_string hxc_l_tmp_call_result_n9 = hxc_caxecraft_app_GameplayMessage_gameplayMessageId(15);
      hxc_l_value1_hff6dc1a5f25f = hxc_l_tmp_call_result_n9;
      hxc_string hxc_l_value2_hefee84b4b13e = { 0 };
      switch (hxc_l_locale) {
        case 0:
          {
            hxc_l_value2_hefee84b4b13e = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
            if (hxc_string_retain(hxc_l_value2_hefee84b4b13e) != HXC_STATUS_OK)
            {
              abort();
            }
            break;
          }
        case 1:
          {
            hxc_l_value2_hefee84b4b13e = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
            if (hxc_string_retain(hxc_l_value2_hefee84b4b13e) != HXC_STATUS_OK)
            {
              abort();
            }
            break;
          }
        default:
          {
            hxc_l_value2_hefee84b4b13e = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
            if (hxc_string_retain(hxc_l_value2_hefee84b4b13e) != HXC_STATUS_OK)
            {
              abort();
            }
            break;
          }
      }
      hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n10 = hxc_l_value2_hefee84b4b13e;
      hxc_l_tmp_managed_flow_owner_n13 = hxc_l_tmp_managed_flow_carrier_move_result_n10;
      struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n11 = hxc_l_view_heb6c9c299dc9;
      hxc_l_gc_roots[3] = (const void *)hxc_l_tmp_load_result_n11;
      if (hxc_l_tmp_load_result_n11 == NULL)
      {
        abort();
      }
      hxc_string hxc_l_tmp_load_result_n12 = hxc_l_value1_hff6dc1a5f25f;
      hxc_string hxc_l_tmp_instance_call_result_n14 = hxc_caxecraft_content_RuntimeLevelPresentation_message(hxc_l_tmp_load_result_n11, hxc_l_tmp_load_result_n12, hxc_l_tmp_managed_flow_owner_n13);
      if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_l_value = hxc_l_tmp_instance_call_result_n14;
      hxc_l_noticeColor = (struct Color){ .r = 218, .g = 65, .b = 72, .a = 255 };
      if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n13) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_value1_hff6dc1a5f25f) != HXC_STATUS_OK)
      {
        abort();
      }
    }
    else
    {
      bool hxc_l_tmp_string_null_equality_result_n14 = hxc_l_shortSign.data != NULL;
      if (hxc_l_tmp_string_null_equality_result_n14)
      {
        if (hxc_l_uiCatalog == NULL)
        {
          abort();
        }
        hxc_string hxc_l_tmp_instance_call_result_n19 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_locale, hxc_l_shortSign);
        if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_value = hxc_l_tmp_instance_call_result_n19;
      }
      else
      {
        if (hxc_l_feedback.hxc_inventoryFullReason == 1)
        {
          hxc_l_gc_roots[4] = (const void *)hxc_l_view_ha6aad0cdcbd5.hxc_presentation;
          struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_view_h1092890eec6f = hxc_l_view_ha6aad0cdcbd5.hxc_presentation;
          hxc_string hxc_l_tmp_call_result_n22 = hxc_caxecraft_app_GameplayMessage_gameplayMessageId(3);
          hxc_l_value1_hbd5f2c531086 = hxc_l_tmp_call_result_n22;
          hxc_string hxc_l_value2_h7d5aa3de8358 = { 0 };
          switch (hxc_l_locale) {
            case 0:
              {
                hxc_l_value2_h7d5aa3de8358 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                if (hxc_string_retain(hxc_l_value2_h7d5aa3de8358) != HXC_STATUS_OK)
                {
                  abort();
                }
                break;
              }
            case 1:
              {
                hxc_l_value2_h7d5aa3de8358 = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                if (hxc_string_retain(hxc_l_value2_h7d5aa3de8358) != HXC_STATUS_OK)
                {
                  abort();
                }
                break;
              }
            default:
              {
                hxc_l_value2_h7d5aa3de8358 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                if (hxc_string_retain(hxc_l_value2_h7d5aa3de8358) != HXC_STATUS_OK)
                {
                  abort();
                }
                break;
              }
          }
          hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n23 = hxc_l_value2_h7d5aa3de8358;
          hxc_l_tmp_managed_flow_owner_n18 = hxc_l_tmp_managed_flow_carrier_move_result_n23;
          struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n24 = hxc_l_view_h1092890eec6f;
          hxc_l_gc_roots[5] = (const void *)hxc_l_tmp_load_result_n24;
          if (hxc_l_tmp_load_result_n24 == NULL)
          {
            abort();
          }
          hxc_string hxc_l_tmp_load_result_n25 = hxc_l_value1_hbd5f2c531086;
          hxc_string hxc_l_tmp_instance_call_result_n27 = hxc_caxecraft_content_RuntimeLevelPresentation_message(hxc_l_tmp_load_result_n24, hxc_l_tmp_load_result_n25, hxc_l_tmp_managed_flow_owner_n18);
          if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_l_value = hxc_l_tmp_instance_call_result_n27;
          hxc_l_noticeColor = (struct Color){ .r = 238, .g = 113, .b = 78, .a = 255 };
          if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n18) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_value1_hbd5f2c531086) != HXC_STATUS_OK)
          {
            abort();
          }
        }
        else
        {
          if (hxc_l_feedback.hxc_inventoryFullReason == 2)
          {
            hxc_l_gc_roots[6] = (const void *)hxc_l_view_ha6aad0cdcbd5.hxc_presentation;
            struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_view_h3446b2d8ed23 = hxc_l_view_ha6aad0cdcbd5.hxc_presentation;
            hxc_string hxc_l_tmp_call_result_n31 = hxc_caxecraft_app_GameplayMessage_gameplayMessageId(4);
            hxc_l_value1_h099e9b256deb = hxc_l_tmp_call_result_n31;
            hxc_string hxc_l_value2_hf72075dc1de5 = { 0 };
            switch (hxc_l_locale) {
              case 0:
                {
                  hxc_l_value2_hf72075dc1de5 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                  if (hxc_string_retain(hxc_l_value2_hf72075dc1de5) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  break;
                }
              case 1:
                {
                  hxc_l_value2_hf72075dc1de5 = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                  if (hxc_string_retain(hxc_l_value2_hf72075dc1de5) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  break;
                }
              default:
                {
                  hxc_l_value2_hf72075dc1de5 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                  if (hxc_string_retain(hxc_l_value2_hf72075dc1de5) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  break;
                }
            }
            hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n32 = hxc_l_value2_hf72075dc1de5;
            hxc_l_tmp_managed_flow_owner_n22 = hxc_l_tmp_managed_flow_carrier_move_result_n32;
            struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n33 = hxc_l_view_h3446b2d8ed23;
            hxc_l_gc_roots[7] = (const void *)hxc_l_tmp_load_result_n33;
            if (hxc_l_tmp_load_result_n33 == NULL)
            {
              abort();
            }
            hxc_string hxc_l_tmp_load_result_n34 = hxc_l_value1_h099e9b256deb;
            hxc_string hxc_l_tmp_instance_call_result_n36 = hxc_caxecraft_content_RuntimeLevelPresentation_message(hxc_l_tmp_load_result_n33, hxc_l_tmp_load_result_n34, hxc_l_tmp_managed_flow_owner_n22);
            if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_value = hxc_l_tmp_instance_call_result_n36;
            hxc_l_noticeColor = (struct Color){ .r = 238, .g = 113, .b = 78, .a = 255 };
            if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n22) != HXC_STATUS_OK)
            {
              abort();
            }
            if (hxc_string_release(&hxc_l_value1_h099e9b256deb) != HXC_STATUS_OK)
            {
              abort();
            }
          }
          else
          {
            if (hxc_l_feedback.hxc_inventoryFullReason == 3)
            {
              hxc_l_gc_roots[8] = (const void *)hxc_l_view_ha6aad0cdcbd5.hxc_presentation;
              struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_view_h68fbe5c5df6f = hxc_l_view_ha6aad0cdcbd5.hxc_presentation;
              hxc_string hxc_l_tmp_call_result_n40 = hxc_caxecraft_app_GameplayMessage_gameplayMessageId(17);
              hxc_l_value1_hdffa5d5ad499 = hxc_l_tmp_call_result_n40;
              hxc_string hxc_l_value2_ha4c70740a8a9 = { 0 };
              switch (hxc_l_locale) {
                case 0:
                  {
                    hxc_l_value2_ha4c70740a8a9 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                    if (hxc_string_retain(hxc_l_value2_ha4c70740a8a9) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    break;
                  }
                case 1:
                  {
                    hxc_l_value2_ha4c70740a8a9 = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                    if (hxc_string_retain(hxc_l_value2_ha4c70740a8a9) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    break;
                  }
                default:
                  {
                    hxc_l_value2_ha4c70740a8a9 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                    if (hxc_string_retain(hxc_l_value2_ha4c70740a8a9) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    break;
                  }
              }
              hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n41 = hxc_l_value2_ha4c70740a8a9;
              hxc_l_tmp_managed_flow_owner_n26 = hxc_l_tmp_managed_flow_carrier_move_result_n41;
              struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n42 = hxc_l_view_h68fbe5c5df6f;
              hxc_l_gc_roots[9] = (const void *)hxc_l_tmp_load_result_n42;
              if (hxc_l_tmp_load_result_n42 == NULL)
              {
                abort();
              }
              hxc_string hxc_l_tmp_load_result_n43 = hxc_l_value1_hdffa5d5ad499;
              hxc_string hxc_l_tmp_instance_call_result_n45 = hxc_caxecraft_content_RuntimeLevelPresentation_message(hxc_l_tmp_load_result_n42, hxc_l_tmp_load_result_n43, hxc_l_tmp_managed_flow_owner_n26);
              if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_l_value = hxc_l_tmp_instance_call_result_n45;
              hxc_l_noticeColor = (struct Color){ .r = 238, .g = 113, .b = 78, .a = 255 };
              if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n26) != HXC_STATUS_OK)
              {
                abort();
              }
              if (hxc_string_release(&hxc_l_value1_hdffa5d5ad499) != HXC_STATUS_OK)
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
                hxc_string hxc_l_tmp_instance_call_result_n48 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_locale, (hxc_string){ (const uint8_t *)"place_blocked", 13, true, NULL });
                if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_l_value = hxc_l_tmp_instance_call_result_n48;
              }
              else
              {
                if (hxc_l_feedback.hxc_enemyDefeated)
                {
                  hxc_l_gc_roots[10] = (const void *)hxc_l_view_ha6aad0cdcbd5.hxc_presentation;
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_view_hd967be609ec1 = hxc_l_view_ha6aad0cdcbd5.hxc_presentation;
                  hxc_string hxc_l_tmp_call_result_n51 = hxc_caxecraft_app_GameplayMessage_gameplayMessageId(8);
                  hxc_l_value1_h5b1952ebb31c = hxc_l_tmp_call_result_n51;
                  hxc_string hxc_l_value2_h6a8469957697 = { 0 };
                  switch (hxc_l_locale) {
                    case 0:
                      {
                        hxc_l_value2_h6a8469957697 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                        if (hxc_string_retain(hxc_l_value2_h6a8469957697) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        break;
                      }
                    case 1:
                      {
                        hxc_l_value2_h6a8469957697 = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                        if (hxc_string_retain(hxc_l_value2_h6a8469957697) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        break;
                      }
                    default:
                      {
                        hxc_l_value2_h6a8469957697 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                        if (hxc_string_retain(hxc_l_value2_h6a8469957697) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        break;
                      }
                  }
                  hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n52 = hxc_l_value2_h6a8469957697;
                  hxc_l_tmp_managed_flow_owner_n30 = hxc_l_tmp_managed_flow_carrier_move_result_n52;
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n53 = hxc_l_view_hd967be609ec1;
                  hxc_l_gc_roots[11] = (const void *)hxc_l_tmp_load_result_n53;
                  if (hxc_l_tmp_load_result_n53 == NULL)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_load_result_n54 = hxc_l_value1_h5b1952ebb31c;
                  hxc_string hxc_l_tmp_instance_call_result_n56 = hxc_caxecraft_content_RuntimeLevelPresentation_message(hxc_l_tmp_load_result_n53, hxc_l_tmp_load_result_n54, hxc_l_tmp_managed_flow_owner_n30);
                  if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_l_value = hxc_l_tmp_instance_call_result_n56;
                  if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n30) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  if (hxc_string_release(&hxc_l_value1_h5b1952ebb31c) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                }
                else
                {
                  if (hxc_l_feedback.hxc_strikeHit)
                  {
                    hxc_l_gc_roots[12] = (const void *)hxc_l_view_ha6aad0cdcbd5.hxc_presentation;
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_view_h0092fb02c449 = hxc_l_view_ha6aad0cdcbd5.hxc_presentation;
                    hxc_string hxc_l_tmp_call_result_n59 = hxc_caxecraft_app_GameplayMessage_gameplayMessageId(5);
                    hxc_l_value1_ha21699c54586 = hxc_l_tmp_call_result_n59;
                    hxc_string hxc_l_value2_he30cc0c19de7 = { 0 };
                    switch (hxc_l_locale) {
                      case 0:
                        {
                          hxc_l_value2_he30cc0c19de7 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                          if (hxc_string_retain(hxc_l_value2_he30cc0c19de7) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          break;
                        }
                      case 1:
                        {
                          hxc_l_value2_he30cc0c19de7 = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                          if (hxc_string_retain(hxc_l_value2_he30cc0c19de7) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          break;
                        }
                      default:
                        {
                          hxc_l_value2_he30cc0c19de7 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                          if (hxc_string_retain(hxc_l_value2_he30cc0c19de7) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          break;
                        }
                    }
                    hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n60 = hxc_l_value2_he30cc0c19de7;
                    hxc_l_tmp_managed_flow_owner_n34 = hxc_l_tmp_managed_flow_carrier_move_result_n60;
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n61 = hxc_l_view_h0092fb02c449;
                    hxc_l_gc_roots[13] = (const void *)hxc_l_tmp_load_result_n61;
                    if (hxc_l_tmp_load_result_n61 == NULL)
                    {
                      abort();
                    }
                    hxc_string hxc_l_tmp_load_result_n62 = hxc_l_value1_ha21699c54586;
                    hxc_string hxc_l_tmp_instance_call_result_n64 = hxc_caxecraft_content_RuntimeLevelPresentation_message(hxc_l_tmp_load_result_n61, hxc_l_tmp_load_result_n62, hxc_l_tmp_managed_flow_owner_n34);
                    if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_l_value = hxc_l_tmp_instance_call_result_n64;
                    if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n34) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    if (hxc_string_release(&hxc_l_value1_ha21699c54586) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                  }
                  else
                  {
                    if (hxc_l_feedback.hxc_pickedUp)
                    {
                      hxc_l_gc_roots[14] = (const void *)hxc_l_view_ha6aad0cdcbd5.hxc_presentation;
                      struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_view_hf6f9fa534824 = hxc_l_view_ha6aad0cdcbd5.hxc_presentation;
                      int32_t hxc_l_tmp_record_field_load_result_n67 = hxc_l_feedback.hxc_pickupAmount;
                      int32_t hxc_l_tmp_conditional_result_n37 = 0;
                      if (hxc_l_tmp_record_field_load_result_n67 == 1)
                      {
                        hxc_l_tmp_conditional_result_n37 = 0;
                      }
                      else
                      {
                        hxc_l_tmp_conditional_result_n37 = 1;
                      }
                      hxc_string hxc_l_tmp_call_result_n69 = hxc_caxecraft_app_GameplayMessage_gameplayMessageId(hxc_l_tmp_conditional_result_n37);
                      hxc_l_value1_h432308649ee4 = hxc_l_tmp_call_result_n69;
                      hxc_string hxc_l_value2_h6aa00bc0e34d = { 0 };
                      switch (hxc_l_locale) {
                        case 0:
                          {
                            hxc_l_value2_h6aa00bc0e34d = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                            if (hxc_string_retain(hxc_l_value2_h6aa00bc0e34d) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            break;
                          }
                        case 1:
                          {
                            hxc_l_value2_h6aa00bc0e34d = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                            if (hxc_string_retain(hxc_l_value2_h6aa00bc0e34d) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            break;
                          }
                        default:
                          {
                            hxc_l_value2_h6aa00bc0e34d = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                            if (hxc_string_retain(hxc_l_value2_h6aa00bc0e34d) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            break;
                          }
                      }
                      hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n70 = hxc_l_value2_h6aa00bc0e34d;
                      hxc_l_tmp_managed_flow_owner_n39 = hxc_l_tmp_managed_flow_carrier_move_result_n70;
                      struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n71 = hxc_l_view_hf6f9fa534824;
                      hxc_l_gc_roots[15] = (const void *)hxc_l_tmp_load_result_n71;
                      if (hxc_l_tmp_load_result_n71 == NULL)
                      {
                        abort();
                      }
                      hxc_string hxc_l_tmp_load_result_n72 = hxc_l_value1_h432308649ee4;
                      hxc_string hxc_l_tmp_instance_call_result_n74 = hxc_caxecraft_content_RuntimeLevelPresentation_message(hxc_l_tmp_load_result_n71, hxc_l_tmp_load_result_n72, hxc_l_tmp_managed_flow_owner_n39);
                      if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_l_value = hxc_l_tmp_instance_call_result_n74;
                      if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n39) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      if (hxc_string_release(&hxc_l_value1_h432308649ee4) != HXC_STATUS_OK)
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
                          hxc_l_gc_roots[16] = (const void *)hxc_l_view_ha6aad0cdcbd5.hxc_presentation;
                          struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_view_hb65e864e491e = hxc_l_view_ha6aad0cdcbd5.hxc_presentation;
                          hxc_string hxc_l_tmp_call_result_n78 = hxc_caxecraft_app_GameplayMessage_gameplayMessageId(2);
                          hxc_l_value1_hf50de6365707 = hxc_l_tmp_call_result_n78;
                          hxc_string hxc_l_value2_hf137a87bf573 = { 0 };
                          switch (hxc_l_locale) {
                            case 0:
                              {
                                hxc_l_value2_hf137a87bf573 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                                if (hxc_string_retain(hxc_l_value2_hf137a87bf573) != HXC_STATUS_OK)
                                {
                                  abort();
                                }
                                break;
                              }
                            case 1:
                              {
                                hxc_l_value2_hf137a87bf573 = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                                if (hxc_string_retain(hxc_l_value2_hf137a87bf573) != HXC_STATUS_OK)
                                {
                                  abort();
                                }
                                break;
                              }
                            default:
                              {
                                hxc_l_value2_hf137a87bf573 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                                if (hxc_string_retain(hxc_l_value2_hf137a87bf573) != HXC_STATUS_OK)
                                {
                                  abort();
                                }
                                break;
                              }
                          }
                          hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n79 = hxc_l_value2_hf137a87bf573;
                          hxc_l_tmp_managed_flow_owner_n43 = hxc_l_tmp_managed_flow_carrier_move_result_n79;
                          struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n80 = hxc_l_view_hb65e864e491e;
                          hxc_l_gc_roots[17] = (const void *)hxc_l_tmp_load_result_n80;
                          if (hxc_l_tmp_load_result_n80 == NULL)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_load_result_n81 = hxc_l_value1_hf50de6365707;
                          hxc_string hxc_l_tmp_instance_call_result_n83 = hxc_caxecraft_content_RuntimeLevelPresentation_message(hxc_l_tmp_load_result_n80, hxc_l_tmp_load_result_n81, hxc_l_tmp_managed_flow_owner_n43);
                          if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_l_value = hxc_l_tmp_instance_call_result_n83;
                          if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n43) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          if (hxc_string_release(&hxc_l_value1_hf50de6365707) != HXC_STATUS_OK)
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
                            hxc_string hxc_l_tmp_instance_call_result_n85 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_locale, (hxc_string){ (const uint8_t *)"health_full", 11, true, NULL });
                            if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            hxc_l_value = hxc_l_tmp_instance_call_result_n85;
                          }
                          else
                          {
                            if (hxc_l_feedback.hxc_recoveryDecision == 3)
                            {
                              hxc_l_gc_roots[18] = (const void *)hxc_l_view_ha6aad0cdcbd5.hxc_presentation;
                              struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_view_h4197d3347d39 = hxc_l_view_ha6aad0cdcbd5.hxc_presentation;
                              hxc_string hxc_l_tmp_call_result_n88 = hxc_caxecraft_app_GameplayMessage_gameplayMessageId(13);
                              hxc_l_value1_h241f5b34d8ed = hxc_l_tmp_call_result_n88;
                              hxc_string hxc_l_value2_hdf8a4a6e592f = { 0 };
                              switch (hxc_l_locale) {
                                case 0:
                                  {
                                    hxc_l_value2_hdf8a4a6e592f = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                                    if (hxc_string_retain(hxc_l_value2_hdf8a4a6e592f) != HXC_STATUS_OK)
                                    {
                                      abort();
                                    }
                                    break;
                                  }
                                case 1:
                                  {
                                    hxc_l_value2_hdf8a4a6e592f = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                                    if (hxc_string_retain(hxc_l_value2_hdf8a4a6e592f) != HXC_STATUS_OK)
                                    {
                                      abort();
                                    }
                                    break;
                                  }
                                default:
                                  {
                                    hxc_l_value2_hdf8a4a6e592f = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                                    if (hxc_string_retain(hxc_l_value2_hdf8a4a6e592f) != HXC_STATUS_OK)
                                    {
                                      abort();
                                    }
                                    break;
                                  }
                              }
                              hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n89 = hxc_l_value2_hdf8a4a6e592f;
                              hxc_l_tmp_managed_flow_owner_n47 = hxc_l_tmp_managed_flow_carrier_move_result_n89;
                              struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n90 = hxc_l_view_h4197d3347d39;
                              hxc_l_gc_roots[19] = (const void *)hxc_l_tmp_load_result_n90;
                              if (hxc_l_tmp_load_result_n90 == NULL)
                              {
                                abort();
                              }
                              hxc_string hxc_l_tmp_load_result_n91 = hxc_l_value1_h241f5b34d8ed;
                              hxc_string hxc_l_tmp_instance_call_result_n93 = hxc_caxecraft_content_RuntimeLevelPresentation_message(hxc_l_tmp_load_result_n90, hxc_l_tmp_load_result_n91, hxc_l_tmp_managed_flow_owner_n47);
                              if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              hxc_l_value = hxc_l_tmp_instance_call_result_n93;
                              if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n47) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              if (hxc_string_release(&hxc_l_value1_h241f5b34d8ed) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                            }
                          }
                        }
                      }
                      else
                      {
                        if (hxc_l_view_ha6aad0cdcbd5.hxc_character.hxc_aquaticEquipmentVisible)
                        {
                          if (hxc_l_uiCatalog == NULL)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_instance_call_result_n96 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_locale, (hxc_string){ (const uint8_t *)"aquatic_gear_equipped", 21, true, NULL });
                          if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_l_value = hxc_l_tmp_instance_call_result_n96;
                        }
                        else
                        {
                          if (hxc_l_view_ha6aad0cdcbd5.hxc_interactionPrompt != hxc_caxecraft_app_InteractionPrompt_NoInteractionPrompt)
                          {
                            int32_t hxc_l_tmp_conditional_result_n49 = 0;
                            if (hxc_l_view_ha6aad0cdcbd5.hxc_interactionPrompt == hxc_caxecraft_app_InteractionPrompt_TalkInteractionPrompt)
                            {
                              hxc_l_tmp_conditional_result_n49 = 11;
                            }
                            else
                            {
                              hxc_l_tmp_conditional_result_n49 = 12;
                            }
                            int32_t hxc_l_message = hxc_l_tmp_conditional_result_n49;
                            hxc_l_gc_roots[20] = (const void *)hxc_l_view_ha6aad0cdcbd5.hxc_presentation;
                            struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_view1 = hxc_l_view_ha6aad0cdcbd5.hxc_presentation;
                            hxc_string hxc_l_tmp_call_result_n104 = hxc_caxecraft_app_GameplayMessage_gameplayMessageId(hxc_l_message);
                            hxc_l_value1_h38122b9635b9 = hxc_l_tmp_call_result_n104;
                            hxc_string hxc_l_value2_h46db85cf37ad = { 0 };
                            switch (hxc_l_locale) {
                              case 0:
                                {
                                  hxc_l_value2_h46db85cf37ad = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                                  if (hxc_string_retain(hxc_l_value2_h46db85cf37ad) != HXC_STATUS_OK)
                                  {
                                    abort();
                                  }
                                  break;
                                }
                              case 1:
                                {
                                  hxc_l_value2_h46db85cf37ad = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                                  if (hxc_string_retain(hxc_l_value2_h46db85cf37ad) != HXC_STATUS_OK)
                                  {
                                    abort();
                                  }
                                  break;
                                }
                              default:
                                {
                                  hxc_l_value2_h46db85cf37ad = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                                  if (hxc_string_retain(hxc_l_value2_h46db85cf37ad) != HXC_STATUS_OK)
                                  {
                                    abort();
                                  }
                                  break;
                                }
                            }
                            hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n105 = hxc_l_value2_h46db85cf37ad;
                            hxc_l_tmp_managed_flow_owner_n53 = hxc_l_tmp_managed_flow_carrier_move_result_n105;
                            struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n106 = hxc_l_view1;
                            hxc_l_gc_roots[21] = (const void *)hxc_l_tmp_load_result_n106;
                            if (hxc_l_tmp_load_result_n106 == NULL)
                            {
                              abort();
                            }
                            hxc_string hxc_l_tmp_load_result_n107 = hxc_l_value1_h38122b9635b9;
                            hxc_string hxc_l_tmp_instance_call_result_n109 = hxc_caxecraft_content_RuntimeLevelPresentation_message(hxc_l_tmp_load_result_n106, hxc_l_tmp_load_result_n107, hxc_l_tmp_managed_flow_owner_n53);
                            if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            hxc_l_value = hxc_l_tmp_instance_call_result_n109;
                            if (hxc_l_view_ha6aad0cdcbd5.hxc_promptDevice == 1)
                            {
                              hxc_string hxc_l_tmp_load_result_n111 = hxc_l_value;
                              if (hxc_l_uiCatalog == NULL)
                              {
                                abort();
                              }
                              hxc_string hxc_l_tmp_instance_call_result_n112 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_locale, (hxc_string){ (const uint8_t *)"interaction_control_gamepad", 27, true, NULL });
                              hxc_l_tmp_static_call_argument_1_owner_n54 = hxc_l_tmp_instance_call_result_n112;
                              hxc_string hxc_l_tmp_call_result_n114 = hxc_caxecraft_input_ControlPrompts_gamepadInteractionPrompt(hxc_l_tmp_load_result_n111, hxc_l_tmp_static_call_argument_1_owner_n54);
                              if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              hxc_l_value = hxc_l_tmp_call_result_n114;
                              if (hxc_string_release(&hxc_l_tmp_static_call_argument_1_owner_n54) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                            }
                            if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n53) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            if (hxc_string_release(&hxc_l_value1_h38122b9635b9) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                          }
                          else
                          {
                            hxc_string hxc_l_tmp_string_assignment_replacement_owner_n55 = hxc_l_view_ha6aad0cdcbd5.hxc_companionNotice;
                            if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n55) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n116 = hxc_l_tmp_string_assignment_replacement_owner_n55;
                            if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            hxc_l_value = hxc_l_tmp_string_assignment_replacement_owned_load_result_n116;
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
  }
  hxc_string hxc_l_tmp_load_result_n117 = hxc_l_value;
  if (hxc_l_tmp_load_result_n117.data == NULL)
  {
    abort();
  }
  int32_t hxc_l_tmp_string_length_result_n118;
  if (hxc_string_haxe_length(hxc_l_tmp_load_result_n117, &hxc_l_tmp_string_length_result_n118) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_l_tmp_string_length_result_n118 > 0)
  {
    struct hxc_caxecraft_app_HudRectangle hxc_l_tmp_static_call_argument_0_n56 = hxc_l_layout.hxc_action;
    hxc_string hxc_l_tmp_static_call_argument_1_n57 = hxc_l_value;
    int32_t hxc_l_tmp_conditional_result_n58 = 0;
    if (hxc_l_layout.hxc_compact)
    {
      hxc_l_tmp_conditional_result_n58 = 13;
    }
    else
    {
      hxc_l_tmp_conditional_result_n58 = 15;
    }
    int32_t hxc_l_tmp_static_call_argument_2_n59 = hxc_l_tmp_conditional_result_n58;
    struct Color hxc_l_tmp_static_call_argument_3_n60 = hxc_l_noticeColor;
    struct Color hxc_l_tmp_static_call_argument_4_n61 = (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 };
    int32_t hxc_l_tmp_conditional_result_n62 = 0;
    if (hxc_l_layout.hxc_compact)
    {
      hxc_l_tmp_conditional_result_n62 = 31;
    }
    else
    {
      hxc_l_tmp_conditional_result_n62 = 38;
    }
    int32_t hxc_l_tmp_conditional_load_result_n126 = hxc_l_tmp_conditional_result_n62;
    struct hxc_caxecraft_app_HudRectangle hxc_l_tmp_static_call_argument_0_load_result_n127 = hxc_l_tmp_static_call_argument_0_n56;
    hxc_string hxc_l_tmp_static_call_argument_1_load_result_n128 = hxc_l_tmp_static_call_argument_1_n57;
    int32_t hxc_l_tmp_static_call_argument_2_load_result_n129 = hxc_l_tmp_static_call_argument_2_n59;
    struct Color hxc_l_tmp_static_call_argument_3_load_result_n130 = hxc_l_tmp_static_call_argument_3_n60;
    hxc_caxecraft_app_CaxecraftApp_drawNoticePanel(hxc_l_tmp_static_call_argument_0_load_result_n127, hxc_l_tmp_static_call_argument_1_load_result_n128, hxc_l_tmp_static_call_argument_2_load_result_n129, hxc_l_tmp_static_call_argument_3_load_result_n130, hxc_l_tmp_static_call_argument_4_n61, hxc_l_tmp_conditional_load_result_n126, 2);
  }
  if (hxc_string_release(&hxc_l_shortSign) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_record_7e170af0_destroy(&hxc_l_feedback);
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
          struct Color hxc_l_this1_hdba80b1720f3 = (struct Color){ .r = 164, .g = 235, .b = 246, .a = 255 };
          int32_t hxc_l_tmp_load_result_n14 = hxc_l_startX;
          int32_t hxc_l_tmp_load_result_n15 = hxc_l_bubble;
          int32_t hxc_l_tmp_load_result_n16 = hxc_l_y;
          float hxc_l_tmp_load_result_n17 = hxc_l_radius;
          DrawCircle((int32_t)hxc_i32_add_wrapping(hxc_l_tmp_load_result_n14, hxc_i32_multiply_wrapping(hxc_l_tmp_load_result_n15, 18)), (int32_t)hxc_l_tmp_load_result_n16, hxc_l_tmp_load_result_n17, hxc_l_this1_hdba80b1720f3);
          break;
        }
      case hxc_caxecraft_app_HudBreathGlyph_DepletedBreath:
        {
          struct Color hxc_l_this1_h5b00f0086dc9 = (struct Color){ .r = 49, .g = 82, .b = 103, .a = 210 };
          int32_t hxc_l_tmp_load_result_n20 = hxc_l_startX;
          int32_t hxc_l_tmp_load_result_n21 = hxc_l_bubble;
          int32_t hxc_l_tmp_load_result_n22 = hxc_l_y;
          DrawRectangleLines((int32_t)hxc_i32_subtract_wrapping(hxc_i32_add_wrapping(hxc_l_tmp_load_result_n20, hxc_i32_multiply_wrapping(hxc_l_tmp_load_result_n21, 18)), 6), (int32_t)hxc_i32_subtract_wrapping(hxc_l_tmp_load_result_n22, 6), (int32_t)12, (int32_t)12, hxc_l_this1_h5b00f0086dc9);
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

void hxc_caxecraft_app_CaxecraftApp_drawCampaignLoading(hxc_string hxc_l_destinationLabel, int32_t hxc_l_locale, struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_catalog)
{
  const void *volatile hxc_l_gc_roots[1] = { NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_catalog;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 1, &hxc_l_gc_frame) != HXC_STATUS_OK)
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
  struct Color hxc_l_this1_h1eae82e59d2a = (struct Color){ .r = 15, .g = 27, .b = 39, .a = 220 };
  int32_t hxc_l_tmp_load_result_n8 = hxc_l_panelX;
  int32_t hxc_l_tmp_load_result_n9 = hxc_l_panelY;
  int32_t hxc_l_tmp_load_result_n10 = hxc_l_panelWidth;
  int32_t hxc_l_tmp_load_result_n11 = hxc_l_panelHeight;
  DrawRectangle((int32_t)hxc_l_tmp_load_result_n8, (int32_t)hxc_l_tmp_load_result_n9, (int32_t)hxc_l_tmp_load_result_n10, (int32_t)hxc_l_tmp_load_result_n11, hxc_l_this1_h1eae82e59d2a);
  struct Color hxc_l_this1_hf7cac3db3d49 = (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 };
  int32_t hxc_l_tmp_load_result_n14 = hxc_l_panelX;
  int32_t hxc_l_tmp_load_result_n15 = hxc_l_panelY;
  int32_t hxc_l_tmp_load_result_n16 = hxc_l_panelWidth;
  int32_t hxc_l_tmp_load_result_n17 = hxc_l_panelHeight;
  DrawRectangleLines((int32_t)hxc_l_tmp_load_result_n14, (int32_t)hxc_l_tmp_load_result_n15, (int32_t)hxc_l_tmp_load_result_n16, (int32_t)hxc_l_tmp_load_result_n17, hxc_l_this1_hf7cac3db3d49);
  struct Color hxc_l_this1_h85843f7d7a96 = (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 };
  if (hxc_l_catalog == NULL)
  {
    abort();
  }
  hxc_string hxc_l_tmp_instance_call_result_n20 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_catalog, hxc_l_locale, (hxc_string){ (const uint8_t *)"menu_adventure", 14, true, NULL });
  hxc_string hxc_l_tmp_cstring_arg_owner_owner_n12 = hxc_l_tmp_instance_call_result_n20;
  hxc_string hxc_l_tmp_cstring_arg_owner_borrow_result_n21 = hxc_l_tmp_cstring_arg_owner_owner_n12;
  int32_t hxc_l_tmp_load_result_n22 = hxc_l_panelX;
  int32_t hxc_l_tmp_load_result_n23 = hxc_l_panelY;
  struct Color hxc_l_tmp_load_result_n24 = hxc_l_this1_h85843f7d7a96;
  hxc_call_cstring hxc_l_tmp_string_prepare_cstring_result_n25 = HXC_CALL_CSTRING_INITIALIZER;
  if (hxc_string_prepare_call_cstring(&hxc_l_tmp_cstring_arg_owner_borrow_result_n21, hxc_default_allocator(), &hxc_l_tmp_string_prepare_cstring_result_n25) != HXC_STATUS_OK)
  {
    abort();
  }
  DrawText(hxc_l_tmp_string_prepare_cstring_result_n25.data, (int32_t)hxc_i32_add_wrapping(hxc_l_tmp_load_result_n22, 28), (int32_t)hxc_i32_add_wrapping(hxc_l_tmp_load_result_n23, 24), (int32_t)22, hxc_l_tmp_load_result_n24);
  if (hxc_call_cstring_dispose(&hxc_l_tmp_string_prepare_cstring_result_n25) != HXC_STATUS_OK)
  {
    abort();
  }
  struct Color hxc_l_this1_hd6c4b58ab21e = (struct Color){ .r = 228, .g = 239, .b = 227, .a = 255 };
  int32_t hxc_l_tmp_load_result_n27 = hxc_l_panelX;
  int32_t hxc_l_tmp_load_result_n28 = hxc_l_panelY;
  struct Color hxc_l_tmp_load_result_n29 = hxc_l_this1_hd6c4b58ab21e;
  hxc_call_cstring hxc_l_tmp_string_prepare_cstring_result_n30 = HXC_CALL_CSTRING_INITIALIZER;
  if (hxc_string_prepare_call_cstring(&hxc_l_destinationLabel, hxc_default_allocator(), &hxc_l_tmp_string_prepare_cstring_result_n30) != HXC_STATUS_OK)
  {
    abort();
  }
  DrawText(hxc_l_tmp_string_prepare_cstring_result_n30.data, (int32_t)hxc_i32_add_wrapping(hxc_l_tmp_load_result_n27, 28), (int32_t)hxc_i32_add_wrapping(hxc_l_tmp_load_result_n28, 76), (int32_t)30, hxc_l_tmp_load_result_n29);
  if (hxc_call_cstring_dispose(&hxc_l_tmp_string_prepare_cstring_result_n30) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_string_release(&hxc_l_tmp_cstring_arg_owner_owner_n12) != HXC_STATUS_OK)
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

void hxc_caxecraft_app_CaxecraftApp_drawConversation(struct hxc_caxecraft_app_HudView hxc_l_view, struct hxc_caxecraft_app_HudResources hxc_l_resources, struct hxc_caxecraft_app_RuntimeTextureAtlasCatalog *hxc_l_runtimeTextures, struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_uiCatalog, int32_t hxc_l_locale, int32_t hxc_l_width_h5d062e5ac89f, int32_t hxc_l_height_h44a1f4cf4b1c, struct Color hxc_l_color)
{
  const void *volatile hxc_l_gc_roots[6] = { NULL, NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_view.hxc_presentation;
  hxc_l_gc_roots[1] = (const void *)hxc_l_runtimeTextures;
  hxc_l_gc_roots[2] = (const void *)hxc_l_uiCatalog;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 6, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_cstring_arg_owner_owner_n44 = { 0 };
  hxc_string hxc_l_text = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n53 = { 0 };
  hxc_string hxc_l_source_h18f4f01b6959 = { 0 };
  hxc_string hxc_l_visibleText = { 0 };
  hxc_string hxc_l_message = { 0 };
  hxc_string hxc_l_tmp_cstring_arg_owner_owner_n77 = { 0 };
  struct hxc_optional_caxecraft_app_ConversationState hxc_l_conversation = hxc_l_view.hxc_conversation;
  hxc_string hxc_l_activeDialogue = hxc_l_view.hxc_activeDialogue;
  if (hxc_string_retain(hxc_l_activeDialogue) != HXC_STATUS_OK)
  {
    abort();
  }
  struct hxc_optional_caxecraft_app_ConversationState hxc_l_tmp_load_result_n2 = hxc_l_conversation;
  bool hxc_l_tmp_short_circuit_result_n10 = !hxc_l_tmp_load_result_n2.hxc_has_value;
  if (!!hxc_l_tmp_load_result_n2.hxc_has_value)
  {
    bool hxc_l_tmp_string_null_equality_result_n11 = hxc_l_activeDialogue.data == NULL;
    hxc_l_tmp_short_circuit_result_n10 = hxc_l_tmp_string_null_equality_result_n11;
  }
  if (hxc_l_tmp_short_circuit_result_n10)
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
  struct hxc_caxecraft_app_HudModalLayout hxc_l_tmp_call_result_n6 = hxc_caxecraft_app_HudLayout_hudModalLayout(hxc_l_width_h5d062e5ac89f, hxc_l_height_h44a1f4cf4b1c, false);
  struct hxc_caxecraft_app_HudModalLayout hxc_l_layout = hxc_l_tmp_call_result_n6;
  struct hxc_caxecraft_app_HudRectangle hxc_l_panel = hxc_l_layout.hxc_conversation;
  struct hxc_caxecraft_app_HudRectangle hxc_l_portrait = hxc_l_layout.hxc_conversationPortrait;
  struct hxc_caxecraft_app_HudRectangle hxc_l_textArea = hxc_l_layout.hxc_conversationText;
  struct hxc_caxecraft_app_HudRectangle hxc_l_help = hxc_l_layout.hxc_conversationHelp;
  int32_t hxc_l_x_h984267ab5d53 = hxc_l_panel.hxc_x;
  int32_t hxc_l_y_h13d080020bcc = hxc_l_panel.hxc_y;
  int32_t hxc_l_width_h0b40c25d241e = hxc_l_panel.hxc_width;
  int32_t hxc_l_height_h6add06c400b3 = hxc_l_panel.hxc_height;
  struct Color hxc_l_this1_h6780a570b80b = (struct Color){ .r = 15, .g = 27, .b = 39, .a = 220 };
  int32_t hxc_l_tmp_load_result_n16 = hxc_l_x_h984267ab5d53;
  int32_t hxc_l_tmp_load_result_n17 = hxc_l_y_h13d080020bcc;
  int32_t hxc_l_tmp_load_result_n18 = hxc_l_width_h0b40c25d241e;
  int32_t hxc_l_tmp_load_result_n19 = hxc_l_height_h6add06c400b3;
  DrawRectangle((int32_t)hxc_l_tmp_load_result_n16, (int32_t)hxc_l_tmp_load_result_n17, (int32_t)hxc_l_tmp_load_result_n18, (int32_t)hxc_l_tmp_load_result_n19, hxc_l_this1_h6780a570b80b);
  int32_t hxc_l_x_hfa2821b2c871 = hxc_l_panel.hxc_x;
  int32_t hxc_l_y_h9af297510c06 = hxc_l_panel.hxc_y;
  int32_t hxc_l_width_heb966f4a382c = hxc_l_panel.hxc_width;
  int32_t hxc_l_height_ha71488a386d6 = hxc_l_panel.hxc_height;
  struct Color hxc_l_this1_hceaf3f298d93 = (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 };
  int32_t hxc_l_tmp_load_result_n26 = hxc_l_x_hfa2821b2c871;
  int32_t hxc_l_tmp_load_result_n27 = hxc_l_y_h9af297510c06;
  int32_t hxc_l_tmp_load_result_n28 = hxc_l_width_heb966f4a382c;
  int32_t hxc_l_tmp_load_result_n29 = hxc_l_height_ha71488a386d6;
  DrawRectangleLines((int32_t)hxc_l_tmp_load_result_n26, (int32_t)hxc_l_tmp_load_result_n27, (int32_t)hxc_l_tmp_load_result_n28, (int32_t)hxc_l_tmp_load_result_n29, hxc_l_this1_hceaf3f298d93);
  bool hxc_l_portraitDrawn = false;
  bool hxc_l_tmp_string_equality_result_n28 = hxc_l_view.hxc_conversationPortraitAsset.data != NULL && (hxc_l_view.hxc_conversationPortraitAsset.byte_length == (hxc_string){ (const uint8_t *)"entities", 8, true, NULL }.byte_length && (hxc_l_view.hxc_conversationPortraitAsset.byte_length == 0 || memcmp(hxc_l_view.hxc_conversationPortraitAsset.data, (hxc_string){ (const uint8_t *)"entities", 8, true, NULL }.data, hxc_l_view.hxc_conversationPortraitAsset.byte_length) == 0));
  bool hxc_l_tmp_string_equality_result_result_n33 = hxc_l_tmp_string_equality_result_n28;
  bool hxc_l_tmp_short_circuit_result_n29 = hxc_l_tmp_string_equality_result_result_n33;
  if (hxc_l_tmp_string_equality_result_result_n33)
  {
    hxc_l_tmp_short_circuit_result_n29 = hxc_l_resources.hxc_entityTextureReady;
  }
  if (hxc_l_tmp_short_circuit_result_n29)
  {
    int32_t hxc_l_tmp_record_field_load_result_n38 = hxc_l_portrait.hxc_x;
    int32_t hxc_l_tmp_record_field_load_result_n39 = hxc_l_portrait.hxc_y;
    int32_t hxc_l_tmp_record_field_load_result_n40 = hxc_l_portrait.hxc_width;
    bool hxc_l_tmp_call_result_n42 = hxc_caxecraft_app_CaxecraftAtlas_drawEntityPortrait(hxc_l_resources.hxc_entityTexture, hxc_l_view.hxc_conversationPortraitCell, hxc_l_tmp_record_field_load_result_n38, hxc_l_tmp_record_field_load_result_n39, hxc_l_tmp_record_field_load_result_n40, hxc_l_portrait.hxc_height);
    hxc_l_portraitDrawn = hxc_l_tmp_call_result_n42;
  }
  else
  {
    if (hxc_l_runtimeTextures == NULL)
    {
      abort();
    }
    int32_t hxc_l_tmp_record_field_load_result_n45 = hxc_l_portrait.hxc_x;
    int32_t hxc_l_tmp_record_field_load_result_n46 = hxc_l_portrait.hxc_y;
    int32_t hxc_l_tmp_record_field_load_result_n47 = hxc_l_portrait.hxc_width;
    bool hxc_l_tmp_instance_call_result_n49 = hxc_caxecraft_app_RuntimeTextureAtlasCatalog_drawCell(hxc_l_runtimeTextures, hxc_l_view.hxc_conversationPortraitAsset, hxc_l_view.hxc_conversationPortraitCell, hxc_l_tmp_record_field_load_result_n45, hxc_l_tmp_record_field_load_result_n46, hxc_l_tmp_record_field_load_result_n47, hxc_l_portrait.hxc_height);
    hxc_l_portraitDrawn = hxc_l_tmp_instance_call_result_n49;
  }
  if (!hxc_l_portraitDrawn)
  {
    int32_t hxc_l_x_h13bf95c4787e = hxc_l_portrait.hxc_x;
    int32_t hxc_l_y_ha1381f184766 = hxc_l_portrait.hxc_y;
    int32_t hxc_l_width_h262ab09bd7f8 = hxc_l_portrait.hxc_width;
    int32_t hxc_l_height_hc6e4960f6929 = hxc_l_portrait.hxc_height;
    struct Color hxc_l_this1_h289ac70b8b03 = (struct Color){ .r = 126, .g = 190, .b = 201, .a = 255 };
    int32_t hxc_l_tmp_load_result_n56 = hxc_l_x_h13bf95c4787e;
    int32_t hxc_l_tmp_load_result_n57 = hxc_l_y_ha1381f184766;
    int32_t hxc_l_tmp_load_result_n58 = hxc_l_width_h262ab09bd7f8;
    int32_t hxc_l_tmp_load_result_n59 = hxc_l_height_hc6e4960f6929;
    DrawRectangle((int32_t)hxc_l_tmp_load_result_n56, (int32_t)hxc_l_tmp_load_result_n57, (int32_t)hxc_l_tmp_load_result_n58, (int32_t)hxc_l_tmp_load_result_n59, hxc_l_this1_h289ac70b8b03);
    int32_t hxc_l_x_hf75fb25e01db = hxc_l_portrait.hxc_x;
    int32_t hxc_l_y_hebae756e4cf3 = hxc_l_portrait.hxc_y;
    int32_t hxc_l_width_h267ea7d3b350 = hxc_l_portrait.hxc_width;
    int32_t hxc_l_height_h32553708aee9 = hxc_l_portrait.hxc_height;
    struct Color hxc_l_this1_h5366c748d77d = (struct Color){ .r = 228, .g = 239, .b = 227, .a = 255 };
    int32_t hxc_l_tmp_load_result_n66 = hxc_l_x_hf75fb25e01db;
    int32_t hxc_l_tmp_load_result_n67 = hxc_l_y_hebae756e4cf3;
    int32_t hxc_l_tmp_load_result_n68 = hxc_l_width_h267ea7d3b350;
    int32_t hxc_l_tmp_load_result_n69 = hxc_l_height_h32553708aee9;
    DrawRectangleLines((int32_t)hxc_l_tmp_load_result_n66, (int32_t)hxc_l_tmp_load_result_n67, (int32_t)hxc_l_tmp_load_result_n68, (int32_t)hxc_l_tmp_load_result_n69, hxc_l_this1_h5366c748d77d);
  }
  bool hxc_l_tmp_string_null_equality_result_n40 = hxc_l_view.hxc_conversationSpeaker.data == NULL;
  if (hxc_l_tmp_string_null_equality_result_n40)
  {
    int32_t hxc_l_x_hc0a870564d00 = hxc_l_textArea.hxc_x;
    int32_t hxc_l_y_h6b55b8bbdd9c = hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 18);
    struct Color hxc_l_this1_hcc2173b7070c = (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 };
    if (hxc_l_uiCatalog == NULL)
    {
      abort();
    }
    hxc_string hxc_l_tmp_instance_call_result_n76 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_locale, (hxc_string){ (const uint8_t *)"conversation_narrator", 21, true, NULL });
    hxc_l_tmp_cstring_arg_owner_owner_n44 = hxc_l_tmp_instance_call_result_n76;
    hxc_string hxc_l_tmp_cstring_arg_owner_borrow_result_n77 = hxc_l_tmp_cstring_arg_owner_owner_n44;
    int32_t hxc_l_tmp_load_result_n78 = hxc_l_x_hc0a870564d00;
    int32_t hxc_l_tmp_load_result_n79 = hxc_l_y_h6b55b8bbdd9c;
    struct Color hxc_l_tmp_load_result_n80 = hxc_l_this1_hcc2173b7070c;
    hxc_call_cstring hxc_l_tmp_string_prepare_cstring_result_n81 = HXC_CALL_CSTRING_INITIALIZER;
    if (hxc_string_prepare_call_cstring(&hxc_l_tmp_cstring_arg_owner_borrow_result_n77, hxc_default_allocator(), &hxc_l_tmp_string_prepare_cstring_result_n81) != HXC_STATUS_OK)
    {
      abort();
    }
    DrawText(hxc_l_tmp_string_prepare_cstring_result_n81.data, (int32_t)hxc_l_tmp_load_result_n78, (int32_t)hxc_l_tmp_load_result_n79, (int32_t)20, hxc_l_tmp_load_result_n80);
    if (hxc_call_cstring_dispose(&hxc_l_tmp_string_prepare_cstring_result_n81) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_cstring_arg_owner_owner_n44) != HXC_STATUS_OK)
    {
      abort();
    }
  }
  else
  {
    hxc_string hxc_l_tmp_record_field_project_n82 = hxc_l_view.hxc_conversationSpeakerName;
    if (hxc_l_tmp_record_field_project_n82.data == NULL)
    {
      abort();
    }
    int32_t hxc_l_tmp_string_length_result_n83;
    if (hxc_string_haxe_length(hxc_l_tmp_record_field_project_n82, &hxc_l_tmp_string_length_result_n83) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_string hxc_l_tmp_conditional_managed_result_n46 = { 0 };
    if (hxc_l_tmp_string_length_result_n83 == 0)
    {
      hxc_string hxc_l_tmp_call_result_n85 = hxc_caxecraft_app_CaxecraftApp_conversationSpeakerLabel(hxc_l_view.hxc_conversationSpeaker);
      hxc_l_tmp_conditional_managed_result_n46 = hxc_l_tmp_call_result_n85;
    }
    else
    {
      hxc_l_tmp_conditional_managed_result_n46 = hxc_l_view.hxc_conversationSpeakerName;
      if (hxc_string_retain(hxc_l_tmp_conditional_managed_result_n46) != HXC_STATUS_OK)
      {
        abort();
      }
    }
    hxc_string hxc_l_tmp_conditional_managed_move_result_n87 = hxc_l_tmp_conditional_managed_result_n46;
    hxc_l_text = hxc_l_tmp_conditional_managed_move_result_n87;
    int32_t hxc_l_x_h203f11056231 = hxc_l_textArea.hxc_x;
    int32_t hxc_l_y_hf673fc07eebd = hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 18);
    struct Color hxc_l_this1_hfe46b2a09e20 = (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 };
    hxc_string hxc_l_tmp_load_result_n91 = hxc_l_text;
    int32_t hxc_l_tmp_load_result_n92 = hxc_l_x_h203f11056231;
    int32_t hxc_l_tmp_load_result_n93 = hxc_l_y_hf673fc07eebd;
    struct Color hxc_l_tmp_load_result_n94 = hxc_l_this1_hfe46b2a09e20;
    hxc_call_cstring hxc_l_tmp_string_prepare_cstring_result_n95 = HXC_CALL_CSTRING_INITIALIZER;
    if (hxc_string_prepare_call_cstring(&hxc_l_tmp_load_result_n91, hxc_default_allocator(), &hxc_l_tmp_string_prepare_cstring_result_n95) != HXC_STATUS_OK)
    {
      abort();
    }
    DrawText(hxc_l_tmp_string_prepare_cstring_result_n95.data, (int32_t)hxc_l_tmp_load_result_n92, (int32_t)hxc_l_tmp_load_result_n93, (int32_t)20, hxc_l_tmp_load_result_n94);
    if (hxc_call_cstring_dispose(&hxc_l_tmp_string_prepare_cstring_result_n95) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_text) != HXC_STATUS_OK)
    {
      abort();
    }
  }
  hxc_l_gc_roots[3] = (const void *)hxc_l_view.hxc_presentation;
  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_view1 = hxc_l_view.hxc_presentation;
  struct hxc_optional_caxecraft_app_ConversationState hxc_l_tmp_load_result_n97 = hxc_l_conversation;
  if (!hxc_l_tmp_load_result_n97.hxc_has_value)
  {
    abort();
  }
  int32_t hxc_l_conversation1 = hxc_l_tmp_load_result_n97.hxc_value.hxc_lineIndex;
  hxc_string hxc_l_source_h8e181dd5e0b0 = { 0 };
  switch (hxc_l_locale) {
    case 0:
      {
        hxc_l_source_h8e181dd5e0b0 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
        if (hxc_string_retain(hxc_l_source_h8e181dd5e0b0) != HXC_STATUS_OK)
        {
          abort();
        }
        break;
      }
    case 1:
      {
        hxc_l_source_h8e181dd5e0b0 = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
        if (hxc_string_retain(hxc_l_source_h8e181dd5e0b0) != HXC_STATUS_OK)
        {
          abort();
        }
        break;
      }
    default:
      {
        hxc_l_source_h8e181dd5e0b0 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
        if (hxc_string_retain(hxc_l_source_h8e181dd5e0b0) != HXC_STATUS_OK)
        {
          abort();
        }
        break;
      }
  }
  hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n100 = hxc_l_source_h8e181dd5e0b0;
  hxc_l_tmp_managed_flow_owner_n53 = hxc_l_tmp_managed_flow_carrier_move_result_n100;
  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n101 = hxc_l_view1;
  hxc_l_gc_roots[4] = (const void *)hxc_l_tmp_load_result_n101;
  if (hxc_l_tmp_load_result_n101 == NULL)
  {
    abort();
  }
  hxc_string hxc_l_tmp_load_result_n102 = hxc_l_activeDialogue;
  int32_t hxc_l_tmp_load_result_n103 = hxc_l_conversation1;
  hxc_string hxc_l_tmp_instance_call_result_n105 = hxc_caxecraft_content_RuntimeLevelPresentation_dialogueLine(hxc_l_tmp_load_result_n101, hxc_l_tmp_load_result_n102, hxc_l_tmp_load_result_n103, hxc_l_tmp_managed_flow_owner_n53);
  hxc_l_source_h18f4f01b6959 = hxc_l_tmp_instance_call_result_n105;
  struct hxc_optional_caxecraft_app_ConversationState hxc_l_tmp_load_result_n106 = hxc_l_conversation;
  if (!hxc_l_tmp_load_result_n106.hxc_has_value)
  {
    abort();
  }
  hxc_string hxc_l_tmp_load_result_n109 = hxc_l_source_h18f4f01b6959;
  if (hxc_l_tmp_load_result_n109.data == NULL)
  {
    abort();
  }
  int32_t hxc_l_tmp_string_length_result_n110;
  if (hxc_string_haxe_length(hxc_l_tmp_load_result_n109, &hxc_l_tmp_string_length_result_n110) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_tmp_conditional_result_n56 = 0;
  if (hxc_l_tmp_load_result_n106.hxc_value.hxc_visibleCharacters < hxc_l_tmp_string_length_result_n110)
  {
    struct hxc_optional_caxecraft_app_ConversationState hxc_l_tmp_load_result_n111 = hxc_l_conversation;
    if (!hxc_l_tmp_load_result_n111.hxc_has_value)
    {
      abort();
    }
    hxc_l_tmp_conditional_result_n56 = hxc_l_tmp_load_result_n111.hxc_value.hxc_visibleCharacters;
  }
  else
  {
    hxc_string hxc_l_tmp_load_result_n114 = hxc_l_source_h18f4f01b6959;
    if (hxc_l_tmp_load_result_n114.data == NULL)
    {
      abort();
    }
    int32_t hxc_l_tmp_string_length_result_n115;
    if (hxc_string_haxe_length(hxc_l_tmp_load_result_n114, &hxc_l_tmp_string_length_result_n115) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_conditional_result_n56 = hxc_l_tmp_string_length_result_n115;
  }
  int32_t hxc_l_visibleCount = hxc_l_tmp_conditional_result_n56;
  hxc_string hxc_l_tmp_load_result_n117 = hxc_l_source_h18f4f01b6959;
  if (hxc_l_tmp_load_result_n117.data == NULL)
  {
    abort();
  }
  hxc_string hxc_l_tmp_string_substring_result_n119 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
  if (hxc_string_substring(hxc_l_tmp_load_result_n117, 0, true, hxc_l_visibleCount, &hxc_l_tmp_string_substring_result_n119) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_string_substring_owner_n58 = { 0 };
  hxc_l_tmp_string_substring_owner_n58 = hxc_l_tmp_string_substring_result_n119;
  if (hxc_string_retain(hxc_l_tmp_string_substring_owner_n58) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_string_substring_owned_result_n120 = hxc_l_tmp_string_substring_owner_n58;
  hxc_l_visibleText = hxc_l_tmp_string_substring_owned_result_n120;
  int32_t hxc_l_bodySize = 18;
  int32_t hxc_l_lineHeight = 25;
  struct hxc_caxecraft_app_HudRectangle hxc_l_tmp_load_result_n121 = hxc_l_textArea;
  int32_t hxc_l_tmp_call_result_n123 = hxc_caxecraft_app_HudLayout_hudWrappedCharacterLimit(hxc_l_tmp_load_result_n121, hxc_l_bodySize);
  int32_t hxc_l_characterLimit = hxc_l_tmp_call_result_n123;
  struct hxc_caxecraft_app_HudRectangle hxc_l_tmp_load_result_n124 = hxc_l_textArea;
  int32_t hxc_l_tmp_call_result_n126 = hxc_caxecraft_app_HudLayout_hudWrappedLineLimit(hxc_l_tmp_load_result_n124, hxc_l_lineHeight);
  int32_t hxc_l_lineLimit = hxc_l_tmp_call_result_n126;
  hxc_string hxc_l_tmp_static_call_argument_0_n63 = hxc_l_source_h18f4f01b6959;
  int32_t hxc_l_tmp_load_result_n128 = hxc_l_characterLimit;
  int32_t hxc_l_tmp_conditional_result_n64 = 0;
  if (hxc_l_tmp_load_result_n128 < 70)
  {
    hxc_l_tmp_conditional_result_n64 = hxc_l_characterLimit;
  }
  else
  {
    hxc_l_tmp_conditional_result_n64 = 70;
  }
  int32_t hxc_l_tmp_conditional_load_result_n130 = hxc_l_tmp_conditional_result_n64;
  int32_t hxc_l_tmp_load_result_n131 = hxc_l_lineLimit;
  bool hxc_l_tmp_call_result_n133 = hxc_caxecraft_app_HudLayout_hudWrappedTextFits(hxc_l_tmp_static_call_argument_0_n63, hxc_l_tmp_conditional_load_result_n130, hxc_l_tmp_load_result_n131);
  if (!hxc_l_tmp_call_result_n133)
  {
    hxc_l_bodySize = 16;
    hxc_l_lineHeight = 22;
    struct hxc_caxecraft_app_HudRectangle hxc_l_tmp_load_result_n134 = hxc_l_textArea;
    int32_t hxc_l_tmp_call_result_n136 = hxc_caxecraft_app_HudLayout_hudWrappedCharacterLimit(hxc_l_tmp_load_result_n134, hxc_l_bodySize);
    hxc_l_characterLimit = hxc_l_tmp_call_result_n136;
    struct hxc_caxecraft_app_HudRectangle hxc_l_tmp_load_result_n137 = hxc_l_textArea;
    int32_t hxc_l_tmp_call_result_n139 = hxc_caxecraft_app_HudLayout_hudWrappedLineLimit(hxc_l_tmp_load_result_n137, hxc_l_lineHeight);
    hxc_l_lineLimit = hxc_l_tmp_call_result_n139;
  }
  hxc_string hxc_l_tmp_static_call_argument_0_n65 = hxc_l_visibleText;
  int32_t hxc_l_tmp_static_call_argument_1_n66 = hxc_l_textArea.hxc_x;
  int32_t hxc_l_tmp_static_call_argument_2_n67 = hxc_l_textArea.hxc_y;
  int32_t hxc_l_tmp_static_call_argument_3_n68 = hxc_l_bodySize;
  int32_t hxc_l_tmp_load_result_n144 = hxc_l_characterLimit;
  int32_t hxc_l_tmp_conditional_result_n69 = 0;
  if (hxc_l_tmp_load_result_n144 < 70)
  {
    hxc_l_tmp_conditional_result_n69 = hxc_l_characterLimit;
  }
  else
  {
    hxc_l_tmp_conditional_result_n69 = 70;
  }
  int32_t hxc_l_tmp_conditional_load_result_n146 = hxc_l_tmp_conditional_result_n69;
  int32_t hxc_l_tmp_load_result_n147 = hxc_l_lineHeight;
  int32_t hxc_l_tmp_load_result_n148 = hxc_l_lineLimit;
  hxc_string hxc_l_tmp_static_call_argument_0_load_result_n149 = hxc_l_tmp_static_call_argument_0_n65;
  int32_t hxc_l_tmp_static_call_argument_1_load_result_n150 = hxc_l_tmp_static_call_argument_1_n66;
  int32_t hxc_l_tmp_static_call_argument_2_load_result_n151 = hxc_l_tmp_static_call_argument_2_n67;
  hxc_caxecraft_app_CaxecraftApp_drawWrappedText(hxc_l_tmp_static_call_argument_0_load_result_n149, hxc_l_tmp_static_call_argument_1_load_result_n150, hxc_l_tmp_static_call_argument_2_load_result_n151, hxc_l_tmp_static_call_argument_3_n68, hxc_l_tmp_conditional_load_result_n146, hxc_l_tmp_load_result_n147, hxc_l_tmp_load_result_n148, hxc_l_color);
  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_record_field_project_n153 = hxc_l_view.hxc_presentation;
  hxc_l_gc_roots[5] = (const void *)hxc_l_tmp_record_field_project_n153;
  if (hxc_l_tmp_record_field_project_n153 == NULL)
  {
    abort();
  }
  int32_t hxc_l_tmp_instance_call_result_n155 = hxc_caxecraft_content_RuntimeLevelPresentation_dialogueLineCount(hxc_l_tmp_record_field_project_n153, hxc_l_activeDialogue);
  int32_t hxc_l_lineCount = hxc_l_tmp_instance_call_result_n155;
  struct hxc_optional_caxecraft_app_ConversationState hxc_l_tmp_load_result_n156 = hxc_l_conversation;
  if (!hxc_l_tmp_load_result_n156.hxc_has_value)
  {
    abort();
  }
  int32_t hxc_l_tmp_record_field_load_result_n159 = hxc_l_panel.hxc_x;
  int32_t hxc_l_tmp_record_field_load_result_n160 = hxc_l_panel.hxc_width;
  hxc_caxecraft_app_HudDigits_drawNumber(hxc_i32_add_wrapping(hxc_l_tmp_load_result_n156.hxc_value.hxc_lineIndex, 1), hxc_i32_subtract_wrapping(hxc_i32_add_wrapping(hxc_l_tmp_record_field_load_result_n159, hxc_l_tmp_record_field_load_result_n160), 76), hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 17), 1, hxc_l_color);
  int32_t hxc_l_tmp_record_field_load_result_n162 = hxc_l_panel.hxc_x;
  int32_t hxc_l_x_hb651f9c22fea = hxc_i32_subtract_wrapping(hxc_i32_add_wrapping(hxc_l_tmp_record_field_load_result_n162, hxc_l_panel.hxc_width), 52);
  int32_t hxc_l_y_hb9febea4a5f5 = hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 18);
  int32_t hxc_l_tmp_load_result_n165 = hxc_l_x_hb651f9c22fea;
  int32_t hxc_l_tmp_load_result_n166 = hxc_l_y_hb9febea4a5f5;
  hxc_string hxc_l_tmp_cstring_arg_constant_owner_n73 = (hxc_string){ (const uint8_t *)"/", 1, true, NULL };
  hxc_call_cstring hxc_l_tmp_string_prepare_cstring_result_n168 = HXC_CALL_CSTRING_INITIALIZER;
  if (hxc_string_prepare_call_cstring(&hxc_l_tmp_cstring_arg_constant_owner_n73, hxc_default_allocator(), &hxc_l_tmp_string_prepare_cstring_result_n168) != HXC_STATUS_OK)
  {
    abort();
  }
  DrawText(hxc_l_tmp_string_prepare_cstring_result_n168.data, (int32_t)hxc_l_tmp_load_result_n165, (int32_t)hxc_l_tmp_load_result_n166, (int32_t)14, hxc_l_color);
  if (hxc_call_cstring_dispose(&hxc_l_tmp_string_prepare_cstring_result_n168) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_tmp_load_result_n169 = hxc_l_lineCount;
  int32_t hxc_l_tmp_record_field_load_result_n170 = hxc_l_panel.hxc_x;
  int32_t hxc_l_tmp_record_field_load_result_n171 = hxc_l_panel.hxc_width;
  hxc_caxecraft_app_HudDigits_drawNumber(hxc_l_tmp_load_result_n169, hxc_i32_subtract_wrapping(hxc_i32_add_wrapping(hxc_l_tmp_record_field_load_result_n170, hxc_l_tmp_record_field_load_result_n171), 34), hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 17), 1, hxc_l_color);
  hxc_string hxc_l_tmp_call_result_n174 = hxc_caxecraft_input_ControlPrompts_conversationHelpMessage(hxc_l_view.hxc_promptDevice);
  hxc_l_message = hxc_l_tmp_call_result_n174;
  int32_t hxc_l_x_h148ca4e5bb4b = hxc_l_help.hxc_x;
  int32_t hxc_l_y_he36a43334f2a = hxc_l_help.hxc_y;
  if (hxc_l_uiCatalog == NULL)
  {
    abort();
  }
  hxc_string hxc_l_tmp_instance_call_result_n178 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_locale, hxc_l_message);
  hxc_l_tmp_cstring_arg_owner_owner_n77 = hxc_l_tmp_instance_call_result_n178;
  hxc_string hxc_l_tmp_cstring_arg_owner_borrow_result_n179 = hxc_l_tmp_cstring_arg_owner_owner_n77;
  int32_t hxc_l_tmp_load_result_n180 = hxc_l_x_h148ca4e5bb4b;
  int32_t hxc_l_tmp_load_result_n181 = hxc_l_y_he36a43334f2a;
  hxc_call_cstring hxc_l_tmp_string_prepare_cstring_result_n182 = HXC_CALL_CSTRING_INITIALIZER;
  if (hxc_string_prepare_call_cstring(&hxc_l_tmp_cstring_arg_owner_borrow_result_n179, hxc_default_allocator(), &hxc_l_tmp_string_prepare_cstring_result_n182) != HXC_STATUS_OK)
  {
    abort();
  }
  DrawText(hxc_l_tmp_string_prepare_cstring_result_n182.data, (int32_t)hxc_l_tmp_load_result_n180, (int32_t)hxc_l_tmp_load_result_n181, (int32_t)14, hxc_l_color);
  if (hxc_call_cstring_dispose(&hxc_l_tmp_string_prepare_cstring_result_n182) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_string_release(&hxc_l_tmp_cstring_arg_owner_owner_n77) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_string_release(&hxc_l_message) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_string_release(&hxc_l_visibleText) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_string_release(&hxc_l_source_h18f4f01b6959) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n53) != HXC_STATUS_OK)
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

void hxc_caxecraft_app_CaxecraftApp_drawDefeat(struct hxc_caxecraft_app_HudView hxc_l_view, struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_uiCatalog, int32_t hxc_l_width_he0eb90f0562c, int32_t hxc_l_height_h4e2897747e3a, struct Color hxc_l_color)
{
  const void *volatile hxc_l_gc_roots[2] = { NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_view.hxc_presentation;
  hxc_l_gc_roots[1] = (const void *)hxc_l_uiCatalog;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 2, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  struct hxc_caxecraft_app_HudModalLayout hxc_l_tmp_call_result_n0 = hxc_caxecraft_app_HudLayout_hudModalLayout(hxc_l_width_he0eb90f0562c, hxc_l_height_h4e2897747e3a, false);
  struct hxc_caxecraft_app_HudRectangle hxc_l_panel = hxc_l_tmp_call_result_n0.hxc_defeat;
  int32_t hxc_l_x_h7d5f9be14145 = hxc_l_panel.hxc_x;
  int32_t hxc_l_y_h1b4c07fa2325 = hxc_l_panel.hxc_y;
  int32_t hxc_l_width_h8c816fc6b5e0 = hxc_l_panel.hxc_width;
  int32_t hxc_l_height_h088a102033eb = hxc_l_panel.hxc_height;
  struct Color hxc_l_this1_hc134c3a3b0ab = (struct Color){ .r = 15, .g = 27, .b = 39, .a = 220 };
  int32_t hxc_l_tmp_load_result_n7 = hxc_l_x_h7d5f9be14145;
  int32_t hxc_l_tmp_load_result_n8 = hxc_l_y_h1b4c07fa2325;
  int32_t hxc_l_tmp_load_result_n9 = hxc_l_width_h8c816fc6b5e0;
  int32_t hxc_l_tmp_load_result_n10 = hxc_l_height_h088a102033eb;
  DrawRectangle((int32_t)hxc_l_tmp_load_result_n7, (int32_t)hxc_l_tmp_load_result_n8, (int32_t)hxc_l_tmp_load_result_n9, (int32_t)hxc_l_tmp_load_result_n10, hxc_l_this1_hc134c3a3b0ab);
  int32_t hxc_l_x_h2bb7d67527e6 = hxc_l_panel.hxc_x;
  int32_t hxc_l_y_h3d25e8caaaa9 = hxc_l_panel.hxc_y;
  int32_t hxc_l_width_h3d67434f076c = hxc_l_panel.hxc_width;
  int32_t hxc_l_height_ha60befc9fb37 = hxc_l_panel.hxc_height;
  struct Color hxc_l_this1_h37872a98860d = (struct Color){ .r = 218, .g = 65, .b = 72, .a = 255 };
  int32_t hxc_l_tmp_load_result_n17 = hxc_l_x_h2bb7d67527e6;
  int32_t hxc_l_tmp_load_result_n18 = hxc_l_y_h3d25e8caaaa9;
  int32_t hxc_l_tmp_load_result_n19 = hxc_l_width_h3d67434f076c;
  int32_t hxc_l_tmp_load_result_n20 = hxc_l_height_ha60befc9fb37;
  DrawRectangleLines((int32_t)hxc_l_tmp_load_result_n17, (int32_t)hxc_l_tmp_load_result_n18, (int32_t)hxc_l_tmp_load_result_n19, (int32_t)hxc_l_tmp_load_result_n20, hxc_l_this1_h37872a98860d);
  int32_t hxc_l_x_hd3075cd512a2 = hxc_i32_add_wrapping(hxc_l_panel.hxc_x, 28);
  int32_t hxc_l_y_h9389b949ac94 = hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 32);
  if (hxc_l_uiCatalog == NULL)
  {
    abort();
  }
  hxc_string hxc_l_tmp_instance_call_result_n25 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_view.hxc_locale, (hxc_string){ (const uint8_t *)"player_fallen", 13, true, NULL });
  hxc_string hxc_l_tmp_cstring_arg_owner_owner_n18 = hxc_l_tmp_instance_call_result_n25;
  hxc_string hxc_l_tmp_cstring_arg_owner_borrow_result_n26 = hxc_l_tmp_cstring_arg_owner_owner_n18;
  int32_t hxc_l_tmp_load_result_n27 = hxc_l_x_hd3075cd512a2;
  int32_t hxc_l_tmp_load_result_n28 = hxc_l_y_h9389b949ac94;
  hxc_call_cstring hxc_l_tmp_string_prepare_cstring_result_n29 = HXC_CALL_CSTRING_INITIALIZER;
  if (hxc_string_prepare_call_cstring(&hxc_l_tmp_cstring_arg_owner_borrow_result_n26, hxc_default_allocator(), &hxc_l_tmp_string_prepare_cstring_result_n29) != HXC_STATUS_OK)
  {
    abort();
  }
  DrawText(hxc_l_tmp_string_prepare_cstring_result_n29.data, (int32_t)hxc_l_tmp_load_result_n27, (int32_t)hxc_l_tmp_load_result_n28, (int32_t)24, hxc_l_color);
  if (hxc_call_cstring_dispose(&hxc_l_tmp_string_prepare_cstring_result_n29) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_locale = hxc_l_view.hxc_locale;
  hxc_string hxc_l_tmp_call_result_n32 = hxc_caxecraft_input_ControlPrompts_returnPromptMessage(hxc_l_view.hxc_promptDevice);
  hxc_string hxc_l_message = hxc_l_tmp_call_result_n32;
  int32_t hxc_l_x_h55461cf5457b = hxc_i32_add_wrapping(hxc_l_panel.hxc_x, 28);
  int32_t hxc_l_y_habc274c299ba = hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 84);
  struct Color hxc_l_this1_h03b1ae1daa31 = (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 };
  int32_t hxc_l_tmp_load_result_n36 = hxc_l_locale;
  hxc_string hxc_l_tmp_instance_call_result_n38 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_tmp_load_result_n36, hxc_l_message);
  hxc_string hxc_l_tmp_cstring_arg_owner_owner_n24 = hxc_l_tmp_instance_call_result_n38;
  hxc_string hxc_l_tmp_cstring_arg_owner_borrow_result_n39 = hxc_l_tmp_cstring_arg_owner_owner_n24;
  int32_t hxc_l_tmp_load_result_n40 = hxc_l_x_h55461cf5457b;
  int32_t hxc_l_tmp_load_result_n41 = hxc_l_y_habc274c299ba;
  struct Color hxc_l_tmp_load_result_n42 = hxc_l_this1_h03b1ae1daa31;
  hxc_call_cstring hxc_l_tmp_string_prepare_cstring_result_n43 = HXC_CALL_CSTRING_INITIALIZER;
  if (hxc_string_prepare_call_cstring(&hxc_l_tmp_cstring_arg_owner_borrow_result_n39, hxc_default_allocator(), &hxc_l_tmp_string_prepare_cstring_result_n43) != HXC_STATUS_OK)
  {
    abort();
  }
  DrawText(hxc_l_tmp_string_prepare_cstring_result_n43.data, (int32_t)hxc_l_tmp_load_result_n40, (int32_t)hxc_l_tmp_load_result_n41, (int32_t)18, hxc_l_tmp_load_result_n42);
  if (hxc_call_cstring_dispose(&hxc_l_tmp_string_prepare_cstring_result_n43) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_string_release(&hxc_l_tmp_cstring_arg_owner_owner_n24) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_string_release(&hxc_l_message) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_string_release(&hxc_l_tmp_cstring_arg_owner_owner_n18) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return;
}

void hxc_caxecraft_app_CaxecraftApp_drawDiagnostics(struct hxc_caxecraft_app_HudView hxc_l_view, struct hxc_caxecraft_app_HudLayout hxc_l_layout, struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_uiCatalog, int32_t hxc_l_locale, struct Color hxc_l_color)
{
  const void *volatile hxc_l_gc_roots[2] = { NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_view.hxc_presentation;
  hxc_l_gc_roots[1] = (const void *)hxc_l_uiCatalog;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 2, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  struct hxc_caxecraft_app_HudRectangle hxc_l_panel = hxc_l_layout.hxc_diagnostics;
  struct hxc_caxecraft_app_HudMetricsView hxc_l_metrics = hxc_l_view.hxc_metrics;
  int32_t hxc_l_x_hf4124950aecb = hxc_l_panel.hxc_x;
  int32_t hxc_l_y_h7373db7d7f84 = hxc_l_panel.hxc_y;
  int32_t hxc_l_width_h5fd1674a43a8 = hxc_l_panel.hxc_width;
  int32_t hxc_l_height_hace9057c9f82 = hxc_l_panel.hxc_height;
  struct Color hxc_l_this1_h60d108e9e279 = (struct Color){ .r = 15, .g = 27, .b = 39, .a = 220 };
  int32_t hxc_l_tmp_load_result_n7 = hxc_l_x_hf4124950aecb;
  int32_t hxc_l_tmp_load_result_n8 = hxc_l_y_h7373db7d7f84;
  int32_t hxc_l_tmp_load_result_n9 = hxc_l_width_h5fd1674a43a8;
  int32_t hxc_l_tmp_load_result_n10 = hxc_l_height_hace9057c9f82;
  DrawRectangle((int32_t)hxc_l_tmp_load_result_n7, (int32_t)hxc_l_tmp_load_result_n8, (int32_t)hxc_l_tmp_load_result_n9, (int32_t)hxc_l_tmp_load_result_n10, hxc_l_this1_h60d108e9e279);
  int32_t hxc_l_x_hf309e62db1a5 = hxc_l_panel.hxc_x;
  int32_t hxc_l_y_h8d7ffc548203 = hxc_l_panel.hxc_y;
  int32_t hxc_l_width_hf1581e279452 = hxc_l_panel.hxc_width;
  int32_t hxc_l_height_h9be3fc8b060e = hxc_l_panel.hxc_height;
  struct Color hxc_l_this1_h115bf465c21c = (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 };
  int32_t hxc_l_tmp_load_result_n17 = hxc_l_x_hf309e62db1a5;
  int32_t hxc_l_tmp_load_result_n18 = hxc_l_y_h8d7ffc548203;
  int32_t hxc_l_tmp_load_result_n19 = hxc_l_width_hf1581e279452;
  int32_t hxc_l_tmp_load_result_n20 = hxc_l_height_h9be3fc8b060e;
  DrawRectangleLines((int32_t)hxc_l_tmp_load_result_n17, (int32_t)hxc_l_tmp_load_result_n18, (int32_t)hxc_l_tmp_load_result_n19, (int32_t)hxc_l_tmp_load_result_n20, hxc_l_this1_h115bf465c21c);
  int32_t hxc_l_x_h9b1f904b17c7 = hxc_i32_add_wrapping(hxc_l_panel.hxc_x, 10);
  int32_t hxc_l_y_h1c0df2d778d9 = hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 8);
  if (hxc_l_uiCatalog == NULL)
  {
    abort();
  }
  hxc_string hxc_l_tmp_instance_call_result_n24 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_locale, (hxc_string){ (const uint8_t *)"debug_visible", 13, true, NULL });
  hxc_string hxc_l_tmp_cstring_arg_owner_owner_n19 = hxc_l_tmp_instance_call_result_n24;
  hxc_string hxc_l_tmp_cstring_arg_owner_borrow_result_n25 = hxc_l_tmp_cstring_arg_owner_owner_n19;
  int32_t hxc_l_tmp_load_result_n26 = hxc_l_x_h9b1f904b17c7;
  int32_t hxc_l_tmp_load_result_n27 = hxc_l_y_h1c0df2d778d9;
  hxc_call_cstring hxc_l_tmp_string_prepare_cstring_result_n28 = HXC_CALL_CSTRING_INITIALIZER;
  if (hxc_string_prepare_call_cstring(&hxc_l_tmp_cstring_arg_owner_borrow_result_n25, hxc_default_allocator(), &hxc_l_tmp_string_prepare_cstring_result_n28) != HXC_STATUS_OK)
  {
    abort();
  }
  DrawText(hxc_l_tmp_string_prepare_cstring_result_n28.data, (int32_t)hxc_l_tmp_load_result_n26, (int32_t)hxc_l_tmp_load_result_n27, (int32_t)12, hxc_l_color);
  if (hxc_call_cstring_dispose(&hxc_l_tmp_string_prepare_cstring_result_n28) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_tmp_record_field_load_result_n29 = hxc_l_metrics.hxc_visibleBlocks;
  int32_t hxc_l_tmp_record_field_load_result_n30 = hxc_l_panel.hxc_x;
  hxc_caxecraft_app_HudDigits_drawNumber(hxc_l_tmp_record_field_load_result_n29, hxc_i32_add_wrapping(hxc_l_tmp_record_field_load_result_n30, 76), hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 7), 5, (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 });
  int32_t hxc_l_x_hcf3b9a178421 = hxc_i32_add_wrapping(hxc_l_panel.hxc_x, 162);
  int32_t hxc_l_y_hd5abf48f7710 = hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 8);
  hxc_string hxc_l_tmp_instance_call_result_n35 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_locale, (hxc_string){ (const uint8_t *)"debug_draws", 11, true, NULL });
  hxc_string hxc_l_tmp_cstring_arg_owner_owner_n22 = hxc_l_tmp_instance_call_result_n35;
  hxc_string hxc_l_tmp_cstring_arg_owner_borrow_result_n36 = hxc_l_tmp_cstring_arg_owner_owner_n22;
  int32_t hxc_l_tmp_load_result_n37 = hxc_l_x_hcf3b9a178421;
  int32_t hxc_l_tmp_load_result_n38 = hxc_l_y_hd5abf48f7710;
  hxc_call_cstring hxc_l_tmp_string_prepare_cstring_result_n39 = HXC_CALL_CSTRING_INITIALIZER;
  if (hxc_string_prepare_call_cstring(&hxc_l_tmp_cstring_arg_owner_borrow_result_n36, hxc_default_allocator(), &hxc_l_tmp_string_prepare_cstring_result_n39) != HXC_STATUS_OK)
  {
    abort();
  }
  DrawText(hxc_l_tmp_string_prepare_cstring_result_n39.data, (int32_t)hxc_l_tmp_load_result_n37, (int32_t)hxc_l_tmp_load_result_n38, (int32_t)12, hxc_l_color);
  if (hxc_call_cstring_dispose(&hxc_l_tmp_string_prepare_cstring_result_n39) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_tmp_record_field_load_result_n40 = hxc_l_metrics.hxc_drawCalls;
  int32_t hxc_l_tmp_record_field_load_result_n41 = hxc_l_panel.hxc_x;
  hxc_caxecraft_app_HudDigits_drawNumber(hxc_l_tmp_record_field_load_result_n40, hxc_i32_add_wrapping(hxc_l_tmp_record_field_load_result_n41, 214), hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 7), 5, (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 });
  int32_t hxc_l_x_h554aee534943 = hxc_i32_add_wrapping(hxc_l_panel.hxc_x, 10);
  int32_t hxc_l_y_hfe29c4182678 = hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 32);
  hxc_string hxc_l_tmp_instance_call_result_n46 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_locale, (hxc_string){ (const uint8_t *)"debug_frame", 11, true, NULL });
  hxc_string hxc_l_tmp_cstring_arg_owner_owner_n25 = hxc_l_tmp_instance_call_result_n46;
  hxc_string hxc_l_tmp_cstring_arg_owner_borrow_result_n47 = hxc_l_tmp_cstring_arg_owner_owner_n25;
  int32_t hxc_l_tmp_load_result_n48 = hxc_l_x_h554aee534943;
  int32_t hxc_l_tmp_load_result_n49 = hxc_l_y_hfe29c4182678;
  hxc_call_cstring hxc_l_tmp_string_prepare_cstring_result_n50 = HXC_CALL_CSTRING_INITIALIZER;
  if (hxc_string_prepare_call_cstring(&hxc_l_tmp_cstring_arg_owner_borrow_result_n47, hxc_default_allocator(), &hxc_l_tmp_string_prepare_cstring_result_n50) != HXC_STATUS_OK)
  {
    abort();
  }
  DrawText(hxc_l_tmp_string_prepare_cstring_result_n50.data, (int32_t)hxc_l_tmp_load_result_n48, (int32_t)hxc_l_tmp_load_result_n49, (int32_t)12, hxc_l_color);
  if (hxc_call_cstring_dispose(&hxc_l_tmp_string_prepare_cstring_result_n50) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_tmp_record_field_load_result_n51 = hxc_l_metrics.hxc_renderedFrames;
  int32_t hxc_l_tmp_record_field_load_result_n52 = hxc_l_panel.hxc_x;
  hxc_caxecraft_app_HudDigits_drawNumber(hxc_l_tmp_record_field_load_result_n51, hxc_i32_add_wrapping(hxc_l_tmp_record_field_load_result_n52, 62), hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 31), 6, hxc_l_color);
  int32_t hxc_l_x_h19a987aa3c08 = hxc_i32_add_wrapping(hxc_l_panel.hxc_x, 164);
  int32_t hxc_l_y_h2eb185c31332 = hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 32);
  hxc_string hxc_l_tmp_instance_call_result_n56 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_locale, (hxc_string){ (const uint8_t *)"debug_tick", 10, true, NULL });
  hxc_string hxc_l_tmp_cstring_arg_owner_owner_n28 = hxc_l_tmp_instance_call_result_n56;
  hxc_string hxc_l_tmp_cstring_arg_owner_borrow_result_n57 = hxc_l_tmp_cstring_arg_owner_owner_n28;
  int32_t hxc_l_tmp_load_result_n58 = hxc_l_x_h19a987aa3c08;
  int32_t hxc_l_tmp_load_result_n59 = hxc_l_y_h2eb185c31332;
  hxc_call_cstring hxc_l_tmp_string_prepare_cstring_result_n60 = HXC_CALL_CSTRING_INITIALIZER;
  if (hxc_string_prepare_call_cstring(&hxc_l_tmp_cstring_arg_owner_borrow_result_n57, hxc_default_allocator(), &hxc_l_tmp_string_prepare_cstring_result_n60) != HXC_STATUS_OK)
  {
    abort();
  }
  DrawText(hxc_l_tmp_string_prepare_cstring_result_n60.data, (int32_t)hxc_l_tmp_load_result_n58, (int32_t)hxc_l_tmp_load_result_n59, (int32_t)12, hxc_l_color);
  if (hxc_call_cstring_dispose(&hxc_l_tmp_string_prepare_cstring_result_n60) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_tmp_record_field_load_result_n61 = hxc_l_metrics.hxc_completedTicks;
  int32_t hxc_l_tmp_record_field_load_result_n62 = hxc_l_panel.hxc_x;
  hxc_caxecraft_app_HudDigits_drawNumber(hxc_l_tmp_record_field_load_result_n61, hxc_i32_add_wrapping(hxc_l_tmp_record_field_load_result_n62, 206), hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 31), 6, hxc_l_color);
  if (hxc_string_release(&hxc_l_tmp_cstring_arg_owner_owner_n28) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_string_release(&hxc_l_tmp_cstring_arg_owner_owner_n25) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_string_release(&hxc_l_tmp_cstring_arg_owner_owner_n22) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_string_release(&hxc_l_tmp_cstring_arg_owner_owner_n19) != HXC_STATUS_OK)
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

void hxc_caxecraft_app_CaxecraftApp_drawEnemyAlert(struct hxc_caxecraft_app_HudView hxc_l_view_h4fd1f65df004, struct hxc_caxecraft_app_HudLayout hxc_l_layout, int32_t hxc_l_locale, struct Color hxc_l_color)
{
  const void *volatile hxc_l_gc_roots[3] = { NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_view_h4fd1f65df004.hxc_presentation;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 3, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_value_h76ae4a900b57 = { 0 };
  hxc_string hxc_l_value_h21ad7e16688b = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n9 = { 0 };
  int32_t hxc_l_message = 7;
  struct Color hxc_l_border = (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 };
  switch (hxc_l_view_h4fd1f65df004.hxc_enemyAlert) {
    case hxc_caxecraft_app_EnemyAlert_Calm:
      {
        if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
        {
          abort();
        }
        return;
      }
    case hxc_caxecraft_app_EnemyAlert_WindingUp:
      {
        hxc_l_message = 9;
        hxc_l_border = (struct Color){ .r = 218, .g = 65, .b = 72, .a = 255 };
        break;
      }
    case hxc_caxecraft_app_EnemyAlert_Approaching:
      {
        break;
      }
    case hxc_caxecraft_app_EnemyAlert_Attacking:
      {
        hxc_l_message = 15;
        hxc_l_border = (struct Color){ .r = 218, .g = 65, .b = 72, .a = 255 };
        break;
      }
    case hxc_caxecraft_app_EnemyAlert_Vulnerable:
      {
        hxc_l_message = 16;
        break;
      }
    default:
      {
        abort();
      }
  }
  hxc_l_gc_roots[1] = (const void *)hxc_l_view_h4fd1f65df004.hxc_presentation;
  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_view_h5f90fb20f697 = hxc_l_view_h4fd1f65df004.hxc_presentation;
  hxc_string hxc_l_tmp_call_result_n6 = hxc_caxecraft_app_GameplayMessage_gameplayMessageId(hxc_l_message);
  hxc_l_value_h21ad7e16688b = hxc_l_tmp_call_result_n6;
  hxc_string hxc_l_value1 = { 0 };
  switch (hxc_l_locale) {
    case 0:
      {
        hxc_l_value1 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
        if (hxc_string_retain(hxc_l_value1) != HXC_STATUS_OK)
        {
          abort();
        }
        break;
      }
    case 1:
      {
        hxc_l_value1 = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
        if (hxc_string_retain(hxc_l_value1) != HXC_STATUS_OK)
        {
          abort();
        }
        break;
      }
    default:
      {
        hxc_l_value1 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
        if (hxc_string_retain(hxc_l_value1) != HXC_STATUS_OK)
        {
          abort();
        }
        break;
      }
  }
  hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n7 = hxc_l_value1;
  hxc_l_tmp_managed_flow_owner_n9 = hxc_l_tmp_managed_flow_carrier_move_result_n7;
  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n8 = hxc_l_view_h5f90fb20f697;
  hxc_l_gc_roots[2] = (const void *)hxc_l_tmp_load_result_n8;
  if (hxc_l_tmp_load_result_n8 == NULL)
  {
    abort();
  }
  hxc_string hxc_l_tmp_load_result_n9 = hxc_l_value_h21ad7e16688b;
  hxc_string hxc_l_tmp_instance_call_result_n11 = hxc_caxecraft_content_RuntimeLevelPresentation_message(hxc_l_tmp_load_result_n8, hxc_l_tmp_load_result_n9, hxc_l_tmp_managed_flow_owner_n9);
  hxc_l_value_h76ae4a900b57 = hxc_l_tmp_instance_call_result_n11;
  hxc_string hxc_l_tmp_load_result_n12 = hxc_l_value_h76ae4a900b57;
  if (hxc_l_tmp_load_result_n12.data == NULL)
  {
    abort();
  }
  int32_t hxc_l_tmp_string_length_result_n13;
  if (hxc_string_haxe_length(hxc_l_tmp_load_result_n12, &hxc_l_tmp_string_length_result_n13) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_l_tmp_string_length_result_n13 == 0)
  {
    if (hxc_string_release(&hxc_l_value_h76ae4a900b57) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n9) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_value_h21ad7e16688b) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return;
  }
  struct hxc_caxecraft_app_HudRectangle hxc_l_tmp_static_call_argument_0_n11 = hxc_l_layout.hxc_alert;
  hxc_string hxc_l_tmp_static_call_argument_1_n12 = hxc_l_value_h76ae4a900b57;
  int32_t hxc_l_tmp_conditional_result_n13 = 0;
  if (hxc_l_layout.hxc_compact)
  {
    hxc_l_tmp_conditional_result_n13 = 13;
  }
  else
  {
    hxc_l_tmp_conditional_result_n13 = 15;
  }
  int32_t hxc_l_tmp_static_call_argument_2_n14 = hxc_l_tmp_conditional_result_n13;
  struct Color hxc_l_tmp_static_call_argument_3_n15 = hxc_l_color;
  struct Color hxc_l_tmp_static_call_argument_4_n16 = hxc_l_border;
  int32_t hxc_l_tmp_conditional_result_n17 = 0;
  if (hxc_l_layout.hxc_compact)
  {
    hxc_l_tmp_conditional_result_n17 = 34;
  }
  else
  {
    hxc_l_tmp_conditional_result_n17 = 40;
  }
  int32_t hxc_l_tmp_conditional_load_result_n20 = hxc_l_tmp_conditional_result_n17;
  struct hxc_caxecraft_app_HudRectangle hxc_l_tmp_static_call_argument_0_load_result_n21 = hxc_l_tmp_static_call_argument_0_n11;
  hxc_string hxc_l_tmp_static_call_argument_1_load_result_n22 = hxc_l_tmp_static_call_argument_1_n12;
  int32_t hxc_l_tmp_static_call_argument_2_load_result_n23 = hxc_l_tmp_static_call_argument_2_n14;
  struct Color hxc_l_tmp_static_call_argument_3_load_result_n24 = hxc_l_tmp_static_call_argument_3_n15;
  hxc_caxecraft_app_CaxecraftApp_drawNoticePanel(hxc_l_tmp_static_call_argument_0_load_result_n21, hxc_l_tmp_static_call_argument_1_load_result_n22, hxc_l_tmp_static_call_argument_2_load_result_n23, hxc_l_tmp_static_call_argument_3_load_result_n24, hxc_l_tmp_static_call_argument_4_n16, hxc_l_tmp_conditional_load_result_n20, 2);
  if (hxc_string_release(&hxc_l_value_h76ae4a900b57) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n9) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_string_release(&hxc_l_value_h21ad7e16688b) != HXC_STATUS_OK)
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
        int32_t hxc_l_y_h0c13809d4fc5 = hxc_i32_add_wrapping(hxc_l_layout.hxc_health.hxc_y, 4);
        int32_t hxc_l_width_h7307acf58d58 = hxc_i32_subtract_wrapping(hxc_l_layout.hxc_heartSize, 8);
        int32_t hxc_l_height_he588ff385c35 = hxc_i32_subtract_wrapping(hxc_l_layout.hxc_heartSize, 12);
        struct Color hxc_l_this1_h31a37d7b54e3 = (struct Color){ .r = 218, .g = 65, .b = 72, .a = 255 };
        int32_t hxc_l_tmp_load_result_n31 = hxc_l_x;
        int32_t hxc_l_tmp_load_result_n32 = hxc_l_y_h0c13809d4fc5;
        int32_t hxc_l_tmp_load_result_n33 = hxc_l_width_h7307acf58d58;
        int32_t hxc_l_tmp_load_result_n34 = hxc_l_height_he588ff385c35;
        DrawRectangle((int32_t)hxc_l_tmp_load_result_n31, (int32_t)hxc_l_tmp_load_result_n32, (int32_t)hxc_l_tmp_load_result_n33, (int32_t)hxc_l_tmp_load_result_n34, hxc_l_this1_h31a37d7b54e3);
      }
      else
      {
        int32_t hxc_l_y_h7b72b2cf99e7 = hxc_i32_add_wrapping(hxc_l_layout.hxc_health.hxc_y, 4);
        int32_t hxc_l_width_hb69fcc46ceb8 = hxc_i32_subtract_wrapping(hxc_l_layout.hxc_heartSize, 8);
        int32_t hxc_l_height_h079982a23c01 = hxc_i32_subtract_wrapping(hxc_l_layout.hxc_heartSize, 12);
        struct Color hxc_l_this1_he62ac18c152e = (struct Color){ .r = 228, .g = 239, .b = 227, .a = 255 };
        int32_t hxc_l_tmp_load_result_n41 = hxc_l_x;
        int32_t hxc_l_tmp_load_result_n42 = hxc_l_y_h7b72b2cf99e7;
        int32_t hxc_l_tmp_load_result_n43 = hxc_l_width_hb69fcc46ceb8;
        int32_t hxc_l_tmp_load_result_n44 = hxc_l_height_h079982a23c01;
        DrawRectangleLines((int32_t)hxc_l_tmp_load_result_n41, (int32_t)hxc_l_tmp_load_result_n42, (int32_t)hxc_l_tmp_load_result_n43, (int32_t)hxc_l_tmp_load_result_n44, hxc_l_this1_he62ac18c152e);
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

void hxc_caxecraft_app_CaxecraftApp_drawHud(struct hxc_caxecraft_app_HudView hxc_l_view, struct hxc_caxecraft_app_HudResources hxc_l_resources, struct hxc_caxecraft_app_RuntimeTextureAtlasCatalog *hxc_l_runtimeTextures, struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_contentRegistry, struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_uiCatalog)
{
  const void *volatile hxc_l_gc_roots[5] = { NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_view.hxc_presentation;
  hxc_l_gc_roots[1] = (const void *)hxc_l_runtimeTextures;
  hxc_l_gc_roots[2] = (const void *)hxc_l_contentRegistry;
  hxc_l_gc_roots[3] = (const void *)hxc_l_uiCatalog;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 5, &hxc_l_gc_frame) != HXC_STATUS_OK)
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
  hxc_l_gc_roots[4] = (const void *)hxc_l_view.hxc_presentation;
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
        bool hxc_l_tmp_short_circuit_result_n29 = hxc_l_tmp_record_field_project_n35;
        if (!hxc_l_tmp_record_field_project_n35)
        {
          hxc_l_tmp_short_circuit_result_n29 = hxc_l_view.hxc_interactionPrompt != hxc_caxecraft_app_InteractionPrompt_NoInteractionPrompt;
        }
        bool hxc_l_targetAvailable = hxc_l_tmp_short_circuit_result_n29;
        struct hxc_caxecraft_app_HudLayout hxc_l_tmp_load_result_n39 = hxc_l_layout;
        struct Texture hxc_l_tmp_load_result_n40 = hxc_l_hudTexture;
        bool hxc_l_tmp_load_result_n41 = hxc_l_hudTextureReady;
        int32_t hxc_l_tmp_load_result_n42 = hxc_l_centerX;
        int32_t hxc_l_tmp_load_result_n43 = hxc_l_centerY;
        bool hxc_l_tmp_load_result_n44 = hxc_l_targetAvailable;
        hxc_caxecraft_app_CaxecraftApp_drawCrosshair(hxc_l_tmp_load_result_n39, hxc_l_tmp_load_result_n40, hxc_l_tmp_load_result_n41, hxc_l_tmp_load_result_n42, hxc_l_tmp_load_result_n43, hxc_l_tmp_load_result_n44, hxc_l_text);
        int32_t hxc_l_tmp_load_result_n46 = hxc_l_mode;
        bool hxc_l_tmp_short_circuit_result_n30 = hxc_l_tmp_load_result_n46 == 1;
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
          hxc_l_tmp_short_circuit_result_n30 = hxc_l_tmp_string_length_result_n48 > 0;
        }
        if (hxc_l_tmp_short_circuit_result_n30)
        {
          struct hxc_caxecraft_app_HudLayout hxc_l_tmp_load_result_n50 = hxc_l_layout;
          struct Texture hxc_l_tmp_load_result_n53 = hxc_l_hudTexture;
          bool hxc_l_tmp_load_result_n54 = hxc_l_hudTextureReady;
          hxc_caxecraft_app_CaxecraftApp_drawObjective(hxc_l_tmp_load_result_n50, hxc_l_view.hxc_levelTitle, hxc_l_view.hxc_objectiveTitle, hxc_l_tmp_load_result_n53, hxc_l_tmp_load_result_n54, hxc_l_text);
        }
        struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_load_result_n56 = hxc_l_inventory;
        struct Texture hxc_l_tmp_load_result_n57 = hxc_l_hudTexture;
        bool hxc_l_tmp_load_result_n58 = hxc_l_hudTextureReady;
        struct Texture hxc_l_tmp_load_result_n59 = hxc_l_itemTexture;
        bool hxc_l_tmp_load_result_n60 = hxc_l_itemTextureReady;
        struct Texture hxc_l_tmp_load_result_n61 = hxc_l_adventureItemTexture;
        bool hxc_l_tmp_load_result_n62 = hxc_l_adventureItemTextureReady;
        hxc_caxecraft_app_CaxecraftApp_drawHotbar(hxc_l_tmp_load_result_n56, hxc_l_contentRegistry, hxc_l_tmp_load_result_n57, hxc_l_tmp_load_result_n58, hxc_l_tmp_load_result_n59, hxc_l_tmp_load_result_n60, hxc_l_tmp_load_result_n61, hxc_l_tmp_load_result_n62, hxc_l_runtimeTextures, hxc_l_layout);
        struct hxc_caxecraft_domain_VitalsState hxc_l_tmp_load_result_n64 = hxc_l_vitals;
        struct Texture hxc_l_tmp_load_result_n65 = hxc_l_hudTexture;
        bool hxc_l_tmp_load_result_n66 = hxc_l_hudTextureReady;
        hxc_caxecraft_app_CaxecraftApp_drawHealth(hxc_l_tmp_load_result_n64, hxc_l_tmp_load_result_n65, hxc_l_tmp_load_result_n66, hxc_l_layout);
        if (hxc_l_aquaticEquipmentCode >= 0)
        {
          int32_t hxc_l_tmp_load_result_n69 = hxc_l_aquaticEquipmentCode;
          struct Texture hxc_l_tmp_load_result_n70 = hxc_l_itemTexture;
          bool hxc_l_tmp_load_result_n71 = hxc_l_itemTextureReady;
          struct Texture hxc_l_tmp_load_result_n72 = hxc_l_adventureItemTexture;
          bool hxc_l_tmp_load_result_n73 = hxc_l_adventureItemTextureReady;
          int32_t hxc_l_tmp_record_field_load_result_n74 = hxc_l_layout.hxc_equipment.hxc_x;
          int32_t hxc_l_tmp_record_field_load_result_n75 = hxc_l_layout.hxc_equipment.hxc_y;
          hxc_caxecraft_app_AuthoredItemRenderer_drawItemIcon(hxc_l_contentRegistry, hxc_l_tmp_load_result_n69, hxc_l_tmp_load_result_n70, hxc_l_tmp_load_result_n71, hxc_l_tmp_load_result_n72, hxc_l_tmp_load_result_n73, hxc_l_runtimeTextures, hxc_l_tmp_record_field_load_result_n74, hxc_l_tmp_record_field_load_result_n75, hxc_l_layout.hxc_equipment.hxc_width);
        }
        if (hxc_l_headSubmerged)
        {
          int32_t hxc_l_tmp_load_result_n78 = hxc_l_breathTicks;
          int32_t hxc_l_tmp_load_result_n79 = hxc_l_maximumBreathTicks;
          struct hxc_caxecraft_app_HudLayout hxc_l_tmp_load_result_n80 = hxc_l_layout;
          hxc_caxecraft_app_CaxecraftApp_drawBreath(hxc_l_tmp_load_result_n78, hxc_l_tmp_load_result_n79, hxc_l_tmp_load_result_n80, hxc_l_width);
        }
        struct hxc_caxecraft_app_HudLayout hxc_l_tmp_load_result_n82 = hxc_l_layout;
        int32_t hxc_l_tmp_load_result_n83 = hxc_l_locale;
        hxc_caxecraft_app_CaxecraftApp_drawEnemyAlert(hxc_l_view, hxc_l_tmp_load_result_n82, hxc_l_tmp_load_result_n83, hxc_l_text);
        struct hxc_caxecraft_app_HudLayout hxc_l_tmp_load_result_n85 = hxc_l_layout;
        int32_t hxc_l_tmp_load_result_n86 = hxc_l_locale;
        hxc_caxecraft_app_CaxecraftApp_drawActionNotice(hxc_l_view, hxc_l_tmp_load_result_n85, hxc_l_uiCatalog, hxc_l_tmp_load_result_n86, hxc_l_text);
        struct hxc_caxecraft_app_HudRectangle hxc_l_tmp_static_call_argument_0_n31 = hxc_l_layout.hxc_problem;
        bool hxc_l_tmp_record_field_load_result_n89 = hxc_l_layout.hxc_compact;
        int32_t hxc_l_tmp_conditional_result_n32 = 0;
        if (hxc_l_tmp_record_field_load_result_n89)
        {
          hxc_l_tmp_conditional_result_n32 = 13;
        }
        else
        {
          hxc_l_tmp_conditional_result_n32 = 18;
        }
        int32_t hxc_l_tmp_conditional_load_result_n90 = hxc_l_tmp_conditional_result_n32;
        hxc_caxecraft_app_CaxecraftApp_drawLevelProblem(hxc_l_tmp_static_call_argument_0_n31, hxc_l_tmp_conditional_load_result_n90, hxc_l_view.hxc_feedback.hxc_levelProblem);
        hxc_string hxc_l_tmp_record_field_project_n95 = hxc_l_view.hxc_feedback.hxc_stoppedLevelSign;
        if (hxc_l_tmp_record_field_project_n95.data == NULL)
        {
          abort();
        }
        int32_t hxc_l_tmp_string_length_result_n96;
        if (hxc_string_haxe_length(hxc_l_tmp_record_field_project_n95, &hxc_l_tmp_string_length_result_n96) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_l_tmp_string_length_result_n96 > 0)
        {
          struct hxc_caxecraft_app_HudRectangle hxc_l_tmp_static_call_argument_0_n33 = hxc_l_layout.hxc_stoppedSign;
          hxc_string hxc_l_tmp_static_call_argument_1_n34 = hxc_l_view.hxc_feedback.hxc_stoppedLevelSign;
          bool hxc_l_tmp_record_field_load_result_n100 = hxc_l_layout.hxc_compact;
          int32_t hxc_l_tmp_conditional_result_n35 = 0;
          if (hxc_l_tmp_record_field_load_result_n100)
          {
            hxc_l_tmp_conditional_result_n35 = 13;
          }
          else
          {
            hxc_l_tmp_conditional_result_n35 = 15;
          }
          int32_t hxc_l_tmp_conditional_load_result_n101 = hxc_l_tmp_conditional_result_n35;
          struct Color hxc_l_tmp_load_result_n102 = hxc_l_text;
          struct hxc_caxecraft_app_HudRectangle hxc_l_tmp_static_call_argument_0_load_result_n104 = hxc_l_tmp_static_call_argument_0_n33;
          hxc_caxecraft_app_CaxecraftApp_drawNoticePanel(hxc_l_tmp_static_call_argument_0_load_result_n104, hxc_l_tmp_static_call_argument_1_n34, hxc_l_tmp_conditional_load_result_n101, hxc_l_tmp_load_result_n102, (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 }, 36, 2);
        }
        if (hxc_l_view.hxc_debugMetricsVisible)
        {
          struct hxc_caxecraft_app_HudLayout hxc_l_tmp_load_result_n107 = hxc_l_layout;
          int32_t hxc_l_tmp_load_result_n108 = hxc_l_locale;
          hxc_caxecraft_app_CaxecraftApp_drawDiagnostics(hxc_l_view, hxc_l_tmp_load_result_n107, hxc_l_uiCatalog, hxc_l_tmp_load_result_n108, hxc_l_text);
        }
        if (hxc_l_vitals.hxc_safeTicks > 15)
        {
          struct Color hxc_l_this1 = (struct Color){ .r = 218, .g = 65, .b = 72, .a = 255 };
          int32_t hxc_l_tmp_load_result_n112 = hxc_l_width;
          int32_t hxc_l_tmp_load_result_n113 = hxc_l_height;
          DrawRectangleLines((int32_t)4, (int32_t)4, (int32_t)hxc_i32_subtract_wrapping(hxc_l_tmp_load_result_n112, 8), (int32_t)hxc_i32_subtract_wrapping(hxc_l_tmp_load_result_n113, 8), hxc_l_this1);
        }
        break;
      }
    case hxc_caxecraft_app_HudReplacementState_ConversationHud:
      {
        int32_t hxc_l_tmp_load_result_n115 = hxc_l_locale;
        int32_t hxc_l_tmp_load_result_n116 = hxc_l_width;
        int32_t hxc_l_tmp_load_result_n117 = hxc_l_height;
        hxc_caxecraft_app_CaxecraftApp_drawConversation(hxc_l_view, hxc_l_resources, hxc_l_runtimeTextures, hxc_l_uiCatalog, hxc_l_tmp_load_result_n115, hxc_l_tmp_load_result_n116, hxc_l_tmp_load_result_n117, hxc_l_text);
        break;
      }
    case hxc_caxecraft_app_HudReplacementState_PausedHud:
      {
        int32_t hxc_l_tmp_load_result_n119 = hxc_l_width;
        int32_t hxc_l_tmp_load_result_n120 = hxc_l_height;
        hxc_caxecraft_app_CaxecraftApp_drawPause(hxc_l_view, hxc_l_uiCatalog, hxc_l_tmp_load_result_n119, hxc_l_tmp_load_result_n120, hxc_l_text);
        break;
      }
    case hxc_caxecraft_app_HudReplacementState_DefeatedHud:
      {
        int32_t hxc_l_tmp_load_result_n122 = hxc_l_width;
        int32_t hxc_l_tmp_load_result_n123 = hxc_l_height;
        hxc_caxecraft_app_CaxecraftApp_drawDefeat(hxc_l_view, hxc_l_uiCatalog, hxc_l_tmp_load_result_n122, hxc_l_tmp_load_result_n123, hxc_l_text);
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

void hxc_caxecraft_app_CaxecraftApp_drawLevelProblem(struct hxc_caxecraft_app_HudRectangle hxc_l_panel, int32_t hxc_l_fontSize, hxc_string hxc_l_value)
{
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
    hxc_caxecraft_app_CaxecraftApp_drawNoticePanel(hxc_l_panel, hxc_l_value, hxc_l_fontSize, (struct Color){ .r = 228, .g = 239, .b = 227, .a = 255 }, (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 }, 56, 3);
  }
  return;
}

void hxc_caxecraft_app_CaxecraftApp_drawNoticePanel(struct hxc_caxecraft_app_HudRectangle hxc_l_panel, hxc_string hxc_l_value, int32_t hxc_l_fontSize, struct Color hxc_l_color, struct Color hxc_l_border, int32_t hxc_l_maximumCharacters, int32_t hxc_l_maximumLines)
{
  int32_t hxc_l_x = hxc_l_panel.hxc_x;
  int32_t hxc_l_y_h0217688502e7 = hxc_l_panel.hxc_y;
  int32_t hxc_l_width_h5d05d7be425b = hxc_l_panel.hxc_width;
  int32_t hxc_l_height_h523575ee86e8 = hxc_l_panel.hxc_height;
  struct Color hxc_l_this1 = (struct Color){ .r = 15, .g = 27, .b = 39, .a = 220 };
  int32_t hxc_l_tmp_load_result_n5 = hxc_l_x;
  int32_t hxc_l_tmp_load_result_n6 = hxc_l_y_h0217688502e7;
  int32_t hxc_l_tmp_load_result_n7 = hxc_l_width_h5d05d7be425b;
  int32_t hxc_l_tmp_load_result_n8 = hxc_l_height_h523575ee86e8;
  DrawRectangle((int32_t)hxc_l_tmp_load_result_n5, (int32_t)hxc_l_tmp_load_result_n6, (int32_t)hxc_l_tmp_load_result_n7, (int32_t)hxc_l_tmp_load_result_n8, hxc_l_this1);
  int32_t hxc_l_y_hef88a0cdeaca = hxc_l_panel.hxc_y;
  int32_t hxc_l_width_h2468d2b11122 = hxc_l_panel.hxc_width;
  int32_t hxc_l_height_h1c69852ff971 = hxc_l_panel.hxc_height;
  int32_t hxc_l_tmp_load_result_n14 = hxc_l_y_hef88a0cdeaca;
  int32_t hxc_l_tmp_load_result_n15 = hxc_l_width_h2468d2b11122;
  DrawRectangleLines((int32_t)hxc_l_panel.hxc_x, (int32_t)hxc_l_tmp_load_result_n14, (int32_t)hxc_l_tmp_load_result_n15, (int32_t)hxc_l_height_h1c69852ff971, hxc_l_border);
  hxc_caxecraft_app_CaxecraftApp_drawWrappedText(hxc_l_value, hxc_i32_add_wrapping(hxc_l_panel.hxc_x, 12), hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 9), hxc_l_fontSize, hxc_l_maximumCharacters, hxc_i32_add_wrapping(hxc_l_fontSize, 2), hxc_l_maximumLines, hxc_l_color);
  return;
}

void hxc_caxecraft_app_CaxecraftApp_drawObjective(struct hxc_caxecraft_app_HudLayout hxc_l_layout, hxc_string hxc_l_levelLabel, hxc_string hxc_l_objectiveTitle, struct Texture hxc_l_hudTexture, bool hxc_l_hudTextureReady, struct Color hxc_l_color)
{
  struct hxc_caxecraft_app_HudRectangle hxc_l_panel = hxc_l_layout.hxc_objective;
  int32_t hxc_l_x_h65f179e38ad8 = hxc_l_panel.hxc_x;
  int32_t hxc_l_y_h64b74b808d71 = hxc_l_panel.hxc_y;
  int32_t hxc_l_width_h7acdade10476 = hxc_l_panel.hxc_width;
  int32_t hxc_l_height_hc9fba60ea71f = hxc_l_panel.hxc_height;
  struct Color hxc_l_this1_hcd747e956be9 = (struct Color){ .r = 15, .g = 27, .b = 39, .a = 220 };
  int32_t hxc_l_tmp_load_result_n6 = hxc_l_x_h65f179e38ad8;
  int32_t hxc_l_tmp_load_result_n7 = hxc_l_y_h64b74b808d71;
  int32_t hxc_l_tmp_load_result_n8 = hxc_l_width_h7acdade10476;
  int32_t hxc_l_tmp_load_result_n9 = hxc_l_height_hc9fba60ea71f;
  DrawRectangle((int32_t)hxc_l_tmp_load_result_n6, (int32_t)hxc_l_tmp_load_result_n7, (int32_t)hxc_l_tmp_load_result_n8, (int32_t)hxc_l_tmp_load_result_n9, hxc_l_this1_hcd747e956be9);
  int32_t hxc_l_x_hbb55ad299132 = hxc_l_panel.hxc_x;
  int32_t hxc_l_y_h2cb066f49b3f = hxc_l_panel.hxc_y;
  int32_t hxc_l_width_ha2b4d401c2d5 = hxc_l_panel.hxc_width;
  int32_t hxc_l_height_hde80fdca1bed = hxc_l_panel.hxc_height;
  struct Color hxc_l_this1_hf78aac15d106 = (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 };
  int32_t hxc_l_tmp_load_result_n16 = hxc_l_x_hbb55ad299132;
  int32_t hxc_l_tmp_load_result_n17 = hxc_l_y_h2cb066f49b3f;
  int32_t hxc_l_tmp_load_result_n18 = hxc_l_width_ha2b4d401c2d5;
  int32_t hxc_l_tmp_load_result_n19 = hxc_l_height_hde80fdca1bed;
  DrawRectangleLines((int32_t)hxc_l_tmp_load_result_n16, (int32_t)hxc_l_tmp_load_result_n17, (int32_t)hxc_l_tmp_load_result_n18, (int32_t)hxc_l_tmp_load_result_n19, hxc_l_this1_hf78aac15d106);
  if (hxc_l_hudTextureReady)
  {
    struct Texture hxc_l_tmp_static_call_argument_0_n17 = hxc_l_hudTexture;
    enum hxc_caxecraft_app_HudGlyph hxc_l_tmp_static_call_argument_1_n18 = hxc_caxecraft_app_HudGlyph_QuestMarker;
    int32_t hxc_l_tmp_static_call_argument_2_n19 = hxc_i32_add_wrapping(hxc_l_panel.hxc_x, 9);
    int32_t hxc_l_tmp_static_call_argument_3_n20 = hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 9);
    int32_t hxc_l_tmp_conditional_result_n21 = 0;
    if (hxc_l_layout.hxc_compact)
    {
      hxc_l_tmp_conditional_result_n21 = 34;
    }
    else
    {
      hxc_l_tmp_conditional_result_n21 = 44;
    }
    int32_t hxc_l_tmp_conditional_load_result_n25 = hxc_l_tmp_conditional_result_n21;
    struct Texture hxc_l_tmp_static_call_argument_0_load_result_n26 = hxc_l_tmp_static_call_argument_0_n17;
    enum hxc_caxecraft_app_HudGlyph hxc_l_tmp_static_call_argument_1_load_result_n27 = hxc_l_tmp_static_call_argument_1_n18;
    int32_t hxc_l_tmp_static_call_argument_2_load_result_n28 = hxc_l_tmp_static_call_argument_2_n19;
    hxc_caxecraft_app_CaxecraftAtlas_drawHudGlyph(hxc_l_tmp_static_call_argument_0_load_result_n26, hxc_l_tmp_static_call_argument_1_load_result_n27, hxc_l_tmp_static_call_argument_2_load_result_n28, hxc_l_tmp_static_call_argument_3_n20, hxc_l_tmp_conditional_load_result_n25);
  }
  int32_t hxc_l_x_h50fcbc61344b = hxc_i32_add_wrapping(hxc_l_panel.hxc_x, 56);
  int32_t hxc_l_y_h41eeb9e6290f = hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 8);
  int32_t hxc_l_tmp_conditional_result_n25 = 0;
  if (hxc_l_layout.hxc_compact)
  {
    hxc_l_tmp_conditional_result_n25 = 12;
  }
  else
  {
    hxc_l_tmp_conditional_result_n25 = 14;
  }
  int32_t hxc_l_fontSize = hxc_l_tmp_conditional_result_n25;
  struct Color hxc_l_this1_h073e2528b548 = (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 };
  int32_t hxc_l_tmp_load_result_n35 = hxc_l_x_h50fcbc61344b;
  int32_t hxc_l_tmp_load_result_n36 = hxc_l_y_h41eeb9e6290f;
  int32_t hxc_l_tmp_load_result_n37 = hxc_l_fontSize;
  struct Color hxc_l_tmp_load_result_n38 = hxc_l_this1_h073e2528b548;
  hxc_call_cstring hxc_l_tmp_string_prepare_cstring_result_n39 = HXC_CALL_CSTRING_INITIALIZER;
  if (hxc_string_prepare_call_cstring(&hxc_l_levelLabel, hxc_default_allocator(), &hxc_l_tmp_string_prepare_cstring_result_n39) != HXC_STATUS_OK)
  {
    abort();
  }
  DrawText(hxc_l_tmp_string_prepare_cstring_result_n39.data, (int32_t)hxc_l_tmp_load_result_n35, (int32_t)hxc_l_tmp_load_result_n36, (int32_t)hxc_l_tmp_load_result_n37, hxc_l_tmp_load_result_n38);
  if (hxc_call_cstring_dispose(&hxc_l_tmp_string_prepare_cstring_result_n39) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_static_call_argument_0_n27 = hxc_l_objectiveTitle;
  int32_t hxc_l_tmp_static_call_argument_1_n28 = hxc_i32_add_wrapping(hxc_l_panel.hxc_x, 56);
  int32_t hxc_l_tmp_static_call_argument_2_n29 = hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 27);
  int32_t hxc_l_tmp_conditional_result_n30 = 0;
  if (hxc_l_layout.hxc_compact)
  {
    hxc_l_tmp_conditional_result_n30 = 13;
  }
  else
  {
    hxc_l_tmp_conditional_result_n30 = 14;
  }
  int32_t hxc_l_tmp_static_call_argument_3_n31 = hxc_l_tmp_conditional_result_n30;
  int32_t hxc_l_tmp_conditional_result_n32 = 0;
  if (hxc_l_layout.hxc_compact)
  {
    hxc_l_tmp_conditional_result_n32 = 31;
  }
  else
  {
    hxc_l_tmp_conditional_result_n32 = 42;
  }
  int32_t hxc_l_tmp_conditional_load_result_n45 = hxc_l_tmp_conditional_result_n32;
  hxc_string hxc_l_tmp_static_call_argument_0_load_result_n46 = hxc_l_tmp_static_call_argument_0_n27;
  int32_t hxc_l_tmp_static_call_argument_1_load_result_n47 = hxc_l_tmp_static_call_argument_1_n28;
  int32_t hxc_l_tmp_static_call_argument_2_load_result_n48 = hxc_l_tmp_static_call_argument_2_n29;
  hxc_caxecraft_app_CaxecraftApp_drawWrappedText(hxc_l_tmp_static_call_argument_0_load_result_n46, hxc_l_tmp_static_call_argument_1_load_result_n47, hxc_l_tmp_static_call_argument_2_load_result_n48, hxc_l_tmp_static_call_argument_3_n31, hxc_l_tmp_conditional_load_result_n45, 16, 2, hxc_l_color);
  return;
}

void hxc_caxecraft_app_CaxecraftApp_drawPause(struct hxc_caxecraft_app_HudView hxc_l_view, struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_uiCatalog, int32_t hxc_l_width, int32_t hxc_l_height, struct Color hxc_l_color)
{
  const void *volatile hxc_l_gc_roots[2] = { NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_view.hxc_presentation;
  hxc_l_gc_roots[1] = (const void *)hxc_l_uiCatalog;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 2, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_cstring_arg_owner_owner_n20 = { 0 };
  hxc_string hxc_l_message_h853625a5722a = { 0 };
  hxc_string hxc_l_tmp_cstring_arg_owner_owner_n26 = { 0 };
  hxc_string hxc_l_text = { 0 };
  hxc_string hxc_l_message_h8dd3ee4b3c7a = { 0 };
  hxc_string hxc_l_tmp_cstring_arg_owner_owner_n35 = { 0 };
  hxc_string hxc_l_tmp_record_field_project_n0 = hxc_l_view.hxc_journalTitle;
  if (hxc_l_tmp_record_field_project_n0.data == NULL)
  {
    abort();
  }
  int32_t hxc_l_tmp_string_length_result_n1;
  if (hxc_string_haxe_length(hxc_l_tmp_record_field_project_n0, &hxc_l_tmp_string_length_result_n1) != HXC_STATUS_OK)
  {
    abort();
  }
  bool hxc_l_tmp_short_circuit_result_n6 = hxc_l_tmp_string_length_result_n1 > 0;
  if (!(hxc_l_tmp_string_length_result_n1 > 0))
  {
    hxc_string hxc_l_tmp_record_field_project_n2 = hxc_l_view.hxc_journalBody;
    if (hxc_l_tmp_record_field_project_n2.data == NULL)
    {
      abort();
    }
    int32_t hxc_l_tmp_string_length_result_n3;
    if (hxc_string_haxe_length(hxc_l_tmp_record_field_project_n2, &hxc_l_tmp_string_length_result_n3) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_short_circuit_result_n6 = hxc_l_tmp_string_length_result_n3 > 0;
  }
  bool hxc_l_hasJournal = hxc_l_tmp_short_circuit_result_n6;
  struct hxc_caxecraft_app_HudModalLayout hxc_l_tmp_call_result_n6 = hxc_caxecraft_app_HudLayout_hudModalLayout(hxc_l_width, hxc_l_height, hxc_l_hasJournal);
  struct hxc_caxecraft_app_HudRectangle hxc_l_panel = hxc_l_tmp_call_result_n6.hxc_pause;
  int32_t hxc_l_x_hfa351d88ef18 = hxc_l_panel.hxc_x;
  int32_t hxc_l_y_h58316ec58f2a = hxc_l_panel.hxc_y;
  int32_t hxc_l_width1_h087d31efac54 = hxc_l_panel.hxc_width;
  int32_t hxc_l_height1_hc0d892d30fa5 = hxc_l_panel.hxc_height;
  struct Color hxc_l_this1_h0b43dd0084a9 = (struct Color){ .r = 15, .g = 27, .b = 39, .a = 220 };
  int32_t hxc_l_tmp_load_result_n13 = hxc_l_x_hfa351d88ef18;
  int32_t hxc_l_tmp_load_result_n14 = hxc_l_y_h58316ec58f2a;
  int32_t hxc_l_tmp_load_result_n15 = hxc_l_width1_h087d31efac54;
  int32_t hxc_l_tmp_load_result_n16 = hxc_l_height1_hc0d892d30fa5;
  DrawRectangle((int32_t)hxc_l_tmp_load_result_n13, (int32_t)hxc_l_tmp_load_result_n14, (int32_t)hxc_l_tmp_load_result_n15, (int32_t)hxc_l_tmp_load_result_n16, hxc_l_this1_h0b43dd0084a9);
  int32_t hxc_l_x_h96409f433d6e = hxc_l_panel.hxc_x;
  int32_t hxc_l_y_h9dabf37181c6 = hxc_l_panel.hxc_y;
  int32_t hxc_l_width1_h1ea22029ba1a = hxc_l_panel.hxc_width;
  int32_t hxc_l_height1_h1ec7c0e97979 = hxc_l_panel.hxc_height;
  struct Color hxc_l_this1_h460c3756e0cd = (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 };
  int32_t hxc_l_tmp_load_result_n23 = hxc_l_x_h96409f433d6e;
  int32_t hxc_l_tmp_load_result_n24 = hxc_l_y_h9dabf37181c6;
  int32_t hxc_l_tmp_load_result_n25 = hxc_l_width1_h1ea22029ba1a;
  int32_t hxc_l_tmp_load_result_n26 = hxc_l_height1_h1ec7c0e97979;
  DrawRectangleLines((int32_t)hxc_l_tmp_load_result_n23, (int32_t)hxc_l_tmp_load_result_n24, (int32_t)hxc_l_tmp_load_result_n25, (int32_t)hxc_l_tmp_load_result_n26, hxc_l_this1_h460c3756e0cd);
  int32_t hxc_l_x_hbfcabcb73db7 = hxc_i32_add_wrapping(hxc_l_panel.hxc_x, 30);
  int32_t hxc_l_y_ha4bc0d69ebff = hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 18);
  if (hxc_l_uiCatalog == NULL)
  {
    abort();
  }
  hxc_string hxc_l_tmp_instance_call_result_n31 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_view.hxc_locale, (hxc_string){ (const uint8_t *)"pause_title", 11, true, NULL });
  hxc_l_tmp_cstring_arg_owner_owner_n20 = hxc_l_tmp_instance_call_result_n31;
  hxc_string hxc_l_tmp_cstring_arg_owner_borrow_result_n32 = hxc_l_tmp_cstring_arg_owner_owner_n20;
  int32_t hxc_l_tmp_load_result_n33 = hxc_l_x_hbfcabcb73db7;
  int32_t hxc_l_tmp_load_result_n34 = hxc_l_y_ha4bc0d69ebff;
  hxc_call_cstring hxc_l_tmp_string_prepare_cstring_result_n35 = HXC_CALL_CSTRING_INITIALIZER;
  if (hxc_string_prepare_call_cstring(&hxc_l_tmp_cstring_arg_owner_borrow_result_n32, hxc_default_allocator(), &hxc_l_tmp_string_prepare_cstring_result_n35) != HXC_STATUS_OK)
  {
    abort();
  }
  DrawText(hxc_l_tmp_string_prepare_cstring_result_n35.data, (int32_t)hxc_l_tmp_load_result_n33, (int32_t)hxc_l_tmp_load_result_n34, (int32_t)24, hxc_l_color);
  if (hxc_call_cstring_dispose(&hxc_l_tmp_string_prepare_cstring_result_n35) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_locale_h0a235f9fb31f = hxc_l_view.hxc_locale;
  hxc_string hxc_l_tmp_call_result_n38 = hxc_caxecraft_input_ControlPrompts_soundMessage(hxc_l_view.hxc_soundStatus);
  hxc_l_message_h853625a5722a = hxc_l_tmp_call_result_n38;
  int32_t hxc_l_x_h09be69144513 = hxc_i32_add_wrapping(hxc_l_panel.hxc_x, 30);
  int32_t hxc_l_y_h1436721b8579 = hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 46);
  struct Color hxc_l_this1_he71531d23cab = (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 };
  int32_t hxc_l_tmp_load_result_n42 = hxc_l_locale_h0a235f9fb31f;
  hxc_string hxc_l_tmp_instance_call_result_n44 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_tmp_load_result_n42, hxc_l_message_h853625a5722a);
  hxc_l_tmp_cstring_arg_owner_owner_n26 = hxc_l_tmp_instance_call_result_n44;
  hxc_string hxc_l_tmp_cstring_arg_owner_borrow_result_n45 = hxc_l_tmp_cstring_arg_owner_owner_n26;
  int32_t hxc_l_tmp_load_result_n46 = hxc_l_x_h09be69144513;
  int32_t hxc_l_tmp_load_result_n47 = hxc_l_y_h1436721b8579;
  struct Color hxc_l_tmp_load_result_n48 = hxc_l_this1_he71531d23cab;
  hxc_call_cstring hxc_l_tmp_string_prepare_cstring_result_n49 = HXC_CALL_CSTRING_INITIALIZER;
  if (hxc_string_prepare_call_cstring(&hxc_l_tmp_cstring_arg_owner_borrow_result_n45, hxc_default_allocator(), &hxc_l_tmp_string_prepare_cstring_result_n49) != HXC_STATUS_OK)
  {
    abort();
  }
  DrawText(hxc_l_tmp_string_prepare_cstring_result_n49.data, (int32_t)hxc_l_tmp_load_result_n46, (int32_t)hxc_l_tmp_load_result_n47, (int32_t)16, hxc_l_tmp_load_result_n48);
  if (hxc_call_cstring_dispose(&hxc_l_tmp_string_prepare_cstring_result_n49) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_l_hasJournal)
  {
    hxc_l_text = hxc_l_view.hxc_journalTitle;
    if (hxc_string_retain(hxc_l_text) != HXC_STATUS_OK)
    {
      abort();
    }
    int32_t hxc_l_x_hbcdfc73070d3 = hxc_i32_add_wrapping(hxc_l_panel.hxc_x, 30);
    int32_t hxc_l_y_h58485d27d697 = hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 68);
    struct Color hxc_l_this1_h319d9e4d105b = (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 };
    hxc_string hxc_l_tmp_load_result_n55 = hxc_l_text;
    int32_t hxc_l_tmp_load_result_n56 = hxc_l_x_hbcdfc73070d3;
    int32_t hxc_l_tmp_load_result_n57 = hxc_l_y_h58485d27d697;
    struct Color hxc_l_tmp_load_result_n58 = hxc_l_this1_h319d9e4d105b;
    hxc_call_cstring hxc_l_tmp_string_prepare_cstring_result_n59 = HXC_CALL_CSTRING_INITIALIZER;
    if (hxc_string_prepare_call_cstring(&hxc_l_tmp_load_result_n55, hxc_default_allocator(), &hxc_l_tmp_string_prepare_cstring_result_n59) != HXC_STATUS_OK)
    {
      abort();
    }
    DrawText(hxc_l_tmp_string_prepare_cstring_result_n59.data, (int32_t)hxc_l_tmp_load_result_n56, (int32_t)hxc_l_tmp_load_result_n57, (int32_t)18, hxc_l_tmp_load_result_n58);
    if (hxc_call_cstring_dispose(&hxc_l_tmp_string_prepare_cstring_result_n59) != HXC_STATUS_OK)
    {
      abort();
    }
    int32_t hxc_l_tmp_record_field_load_result_n61 = hxc_l_panel.hxc_x;
    int32_t hxc_l_tmp_record_field_load_result_n62 = hxc_l_panel.hxc_y;
    hxc_caxecraft_app_CaxecraftApp_drawWrappedText(hxc_l_view.hxc_journalBody, hxc_i32_add_wrapping(hxc_l_tmp_record_field_load_result_n61, 30), hxc_i32_add_wrapping(hxc_l_tmp_record_field_load_result_n62, 104), 16, hxc_i32_subtract_wrapping(hxc_l_panel.hxc_width, 60) / 8, 22, 3, hxc_l_color);
    if (hxc_string_release(&hxc_l_text) != HXC_STATUS_OK)
    {
      abort();
    }
  }
  int32_t hxc_l_locale_h1ab9d2762064 = hxc_l_view.hxc_locale;
  hxc_string hxc_l_tmp_call_result_n66 = hxc_caxecraft_input_ControlPrompts_pauseHelpMessage(hxc_l_view.hxc_promptDevice);
  hxc_l_message_h8dd3ee4b3c7a = hxc_l_tmp_call_result_n66;
  int32_t hxc_l_x_h0c0525b55263 = hxc_i32_add_wrapping(hxc_l_panel.hxc_x, 30);
  int32_t hxc_l_tmp_record_field_load_result_n68 = hxc_l_panel.hxc_y;
  int32_t hxc_l_y_h1019a577e192 = hxc_i32_subtract_wrapping(hxc_i32_add_wrapping(hxc_l_tmp_record_field_load_result_n68, hxc_l_panel.hxc_height), 34);
  int32_t hxc_l_tmp_load_result_n70 = hxc_l_locale_h1ab9d2762064;
  hxc_string hxc_l_tmp_instance_call_result_n72 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_tmp_load_result_n70, hxc_l_message_h8dd3ee4b3c7a);
  hxc_l_tmp_cstring_arg_owner_owner_n35 = hxc_l_tmp_instance_call_result_n72;
  hxc_string hxc_l_tmp_cstring_arg_owner_borrow_result_n73 = hxc_l_tmp_cstring_arg_owner_owner_n35;
  int32_t hxc_l_tmp_load_result_n74 = hxc_l_x_h0c0525b55263;
  int32_t hxc_l_tmp_load_result_n75 = hxc_l_y_h1019a577e192;
  hxc_call_cstring hxc_l_tmp_string_prepare_cstring_result_n76 = HXC_CALL_CSTRING_INITIALIZER;
  if (hxc_string_prepare_call_cstring(&hxc_l_tmp_cstring_arg_owner_borrow_result_n73, hxc_default_allocator(), &hxc_l_tmp_string_prepare_cstring_result_n76) != HXC_STATUS_OK)
  {
    abort();
  }
  DrawText(hxc_l_tmp_string_prepare_cstring_result_n76.data, (int32_t)hxc_l_tmp_load_result_n74, (int32_t)hxc_l_tmp_load_result_n75, (int32_t)16, hxc_l_color);
  if (hxc_call_cstring_dispose(&hxc_l_tmp_string_prepare_cstring_result_n76) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_record_field_project_n78 = hxc_l_view.hxc_feedback.hxc_leaveLevelHelp;
  if (hxc_l_tmp_record_field_project_n78.data == NULL)
  {
    abort();
  }
  int32_t hxc_l_tmp_string_length_result_n79;
  if (hxc_string_haxe_length(hxc_l_tmp_record_field_project_n78, &hxc_l_tmp_string_length_result_n79) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_l_tmp_string_length_result_n79 > 0)
  {
    struct hxc_caxecraft_app_HudModalLayout hxc_l_tmp_call_result_n81 = hxc_caxecraft_app_HudLayout_hudModalLayout(hxc_l_width, hxc_l_height, hxc_l_hasJournal);
    hxc_caxecraft_app_CaxecraftApp_drawNoticePanel(hxc_l_tmp_call_result_n81.hxc_leaveLevel, hxc_l_view.hxc_feedback.hxc_leaveLevelHelp, 16, hxc_l_color, (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 }, 60, 2);
  }
  if (hxc_string_release(&hxc_l_tmp_cstring_arg_owner_owner_n35) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_string_release(&hxc_l_message_h8dd3ee4b3c7a) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_string_release(&hxc_l_tmp_cstring_arg_owner_owner_n26) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_string_release(&hxc_l_message_h853625a5722a) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_string_release(&hxc_l_tmp_cstring_arg_owner_owner_n20) != HXC_STATUS_OK)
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

void hxc_caxecraft_app_CaxecraftApp_drawWrappedText(hxc_string hxc_l_value, int32_t hxc_l_x, int32_t hxc_l_y, int32_t hxc_l_fontSize, int32_t hxc_l_maximumCharacters, int32_t hxc_l_lineHeight, int32_t hxc_l_maximumLines, struct Color hxc_l_color)
{
  hxc_string hxc_l_word = { 0 };
  hxc_string hxc_l_tmp_array_element_owner_n13 = { 0 };
  hxc_string hxc_l_candidate = { 0 };
  hxc_string hxc_l_tmp_string_concat_left_owner_n16 = { 0 };
  if (hxc_l_value.data == NULL)
  {
    abort();
  }
  if ((hxc_string){ (const uint8_t *)" ", 1, true, NULL }.data == NULL)
  {
    abort();
  }
  struct hxc_array_ref *hxc_l_tmp_string_split_result_n0 = NULL;
  if (hxc_string_split(hxc_l_value, (hxc_string){ (const uint8_t *)" ", 1, true, NULL }, hxc_default_allocator(), (hxc_array_element_ops){ sizeof(hxc_string), _Alignof(hxc_string), NULL, hxc_array_87af1a2c_element_copy, hxc_array_87af1a2c_element_assign, hxc_array_87af1a2c_element_destroy }, &hxc_l_tmp_string_split_result_n0) != HXC_STATUS_OK)
  {
    abort();
  }
  struct hxc_array_ref *hxc_l_words = hxc_l_tmp_string_split_result_n0;
  hxc_string hxc_l_line = (hxc_string){ (const uint8_t *)"", 0, true, NULL };
  if (hxc_string_retain(hxc_l_line) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_lineIndex = 0;
  int32_t hxc_l_g = 0;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n1 = hxc_l_g;
    int32_t hxc_l_tmp_array_length_result_n3;
    if (hxc_array_ref_length(hxc_l_words, &hxc_l_tmp_array_length_result_n3) != HXC_STATUS_OK)
    {
      abort();
    }
    if (!(hxc_l_tmp_load_result_n1 < hxc_l_tmp_array_length_result_n3))
    {
      break;
    }
    struct hxc_array_ref *hxc_l_tmp_load_result_n4 = hxc_l_words;
    hxc_string hxc_l_tmp_array_get_result_n6;
    if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n4, (size_t)hxc_l_g, &hxc_l_tmp_array_get_result_n6) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_array_element_owner_n13 = hxc_l_tmp_array_get_result_n6;
    hxc_l_word = hxc_l_tmp_array_element_owner_n13;
    if (hxc_string_retain(hxc_l_word) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_g = hxc_i32_add_wrapping(hxc_l_g, 1);
    hxc_string hxc_l_tmp_load_result_n9 = hxc_l_line;
    if (hxc_l_tmp_load_result_n9.data == NULL)
    {
      abort();
    }
    int32_t hxc_l_tmp_string_length_result_n10;
    if (hxc_string_haxe_length(hxc_l_tmp_load_result_n9, &hxc_l_tmp_string_length_result_n10) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_string hxc_l_tmp_conditional_managed_result_n15 = { 0 };
    if (hxc_l_tmp_string_length_result_n10 == 0)
    {
      hxc_l_tmp_conditional_managed_result_n15 = hxc_l_word;
      if (hxc_string_retain(hxc_l_tmp_conditional_managed_result_n15) != HXC_STATUS_OK)
      {
        abort();
      }
    }
    else
    {
      hxc_string hxc_l_tmp_string_concat_result_n13 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
      if (hxc_string_concat_ref(hxc_l_line, (hxc_string){ (const uint8_t *)" ", 1, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n13) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_l_tmp_string_concat_left_owner_n16 = hxc_l_tmp_string_concat_result_n13;
      hxc_string hxc_l_tmp_string_concat_left_borrow_result_n14 = hxc_l_tmp_string_concat_left_owner_n16;
      hxc_string hxc_l_tmp_string_concat_result_n16 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
      if (hxc_string_concat_ref(hxc_l_tmp_string_concat_left_borrow_result_n14, hxc_l_word, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n16) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_l_tmp_conditional_managed_result_n15 = hxc_l_tmp_string_concat_result_n16;
      if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n16) != HXC_STATUS_OK)
      {
        abort();
      }
    }
    hxc_string hxc_l_tmp_conditional_managed_move_result_n17 = hxc_l_tmp_conditional_managed_result_n15;
    hxc_l_candidate = hxc_l_tmp_conditional_managed_move_result_n17;
    hxc_string hxc_l_tmp_load_result_n18 = hxc_l_line;
    if (hxc_l_tmp_load_result_n18.data == NULL)
    {
      abort();
    }
    int32_t hxc_l_tmp_string_length_result_n19;
    if (hxc_string_haxe_length(hxc_l_tmp_load_result_n18, &hxc_l_tmp_string_length_result_n19) != HXC_STATUS_OK)
    {
      abort();
    }
    bool hxc_l_tmp_short_circuit_result_n17 = hxc_l_tmp_string_length_result_n19 > 0;
    if (hxc_l_tmp_string_length_result_n19 > 0)
    {
      hxc_string hxc_l_tmp_load_result_n20 = hxc_l_candidate;
      if (hxc_l_tmp_load_result_n20.data == NULL)
      {
        abort();
      }
      int32_t hxc_l_tmp_string_length_result_n21;
      if (hxc_string_haxe_length(hxc_l_tmp_load_result_n20, &hxc_l_tmp_string_length_result_n21) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_l_tmp_short_circuit_result_n17 = hxc_l_tmp_string_length_result_n21 > hxc_l_maximumCharacters;
    }
    if (hxc_l_tmp_short_circuit_result_n17)
    {
      if (hxc_l_lineIndex >= hxc_l_maximumLines)
      {
        if (hxc_string_release(&hxc_l_candidate) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_word) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_tmp_array_element_owner_n13) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_line) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_array_ref_release(hxc_l_words) != HXC_STATUS_OK)
        {
          abort();
        }
        return;
      }
      else
      {
        hxc_string hxc_l_tmp_load_result_n24 = hxc_l_line;
        int32_t hxc_l_tmp_load_result_n25 = hxc_l_lineIndex;
        hxc_call_cstring hxc_l_tmp_string_prepare_cstring_result_n26 = HXC_CALL_CSTRING_INITIALIZER;
        if (hxc_string_prepare_call_cstring(&hxc_l_tmp_load_result_n24, hxc_default_allocator(), &hxc_l_tmp_string_prepare_cstring_result_n26) != HXC_STATUS_OK)
        {
          abort();
        }
        DrawText(hxc_l_tmp_string_prepare_cstring_result_n26.data, (int32_t)hxc_l_x, (int32_t)hxc_i32_add_wrapping(hxc_l_y, hxc_i32_multiply_wrapping(hxc_l_tmp_load_result_n25, hxc_l_lineHeight)), (int32_t)hxc_l_fontSize, hxc_l_color);
        if (hxc_call_cstring_dispose(&hxc_l_tmp_string_prepare_cstring_result_n26) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_lineIndex = hxc_i32_add_wrapping(hxc_l_lineIndex, 1);
        hxc_string hxc_l_tmp_string_assignment_replacement_owner_n18 = hxc_l_word;
        if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n18) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n29 = hxc_l_tmp_string_assignment_replacement_owner_n18;
        if (hxc_string_release(&hxc_l_line) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_line = hxc_l_tmp_string_assignment_replacement_owned_load_result_n29;
      }
    }
    else
    {
      hxc_string hxc_l_tmp_string_assignment_replacement_owner_n19 = hxc_l_candidate;
      if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n19) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n31 = hxc_l_tmp_string_assignment_replacement_owner_n19;
      if (hxc_string_release(&hxc_l_line) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_l_line = hxc_l_tmp_string_assignment_replacement_owned_load_result_n31;
    }
    if (hxc_string_release(&hxc_l_candidate) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_word) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_array_element_owner_n13) != HXC_STATUS_OK)
    {
      abort();
    }
  }
  hxc_string hxc_l_tmp_load_result_n32 = hxc_l_line;
  if (hxc_l_tmp_load_result_n32.data == NULL)
  {
    abort();
  }
  int32_t hxc_l_tmp_string_length_result_n33;
  if (hxc_string_haxe_length(hxc_l_tmp_load_result_n32, &hxc_l_tmp_string_length_result_n33) != HXC_STATUS_OK)
  {
    abort();
  }
  bool hxc_l_tmp_short_circuit_result_n20 = hxc_l_tmp_string_length_result_n33 > 0;
  if (hxc_l_tmp_string_length_result_n33 > 0)
  {
    hxc_l_tmp_short_circuit_result_n20 = hxc_l_lineIndex < hxc_l_maximumLines;
  }
  if (hxc_l_tmp_short_circuit_result_n20)
  {
    hxc_string hxc_l_tmp_load_result_n36 = hxc_l_line;
    int32_t hxc_l_tmp_load_result_n37 = hxc_l_lineIndex;
    hxc_call_cstring hxc_l_tmp_string_prepare_cstring_result_n38 = HXC_CALL_CSTRING_INITIALIZER;
    if (hxc_string_prepare_call_cstring(&hxc_l_tmp_load_result_n36, hxc_default_allocator(), &hxc_l_tmp_string_prepare_cstring_result_n38) != HXC_STATUS_OK)
    {
      abort();
    }
    DrawText(hxc_l_tmp_string_prepare_cstring_result_n38.data, (int32_t)hxc_l_x, (int32_t)hxc_i32_add_wrapping(hxc_l_y, hxc_i32_multiply_wrapping(hxc_l_tmp_load_result_n37, hxc_l_lineHeight)), (int32_t)hxc_l_fontSize, hxc_l_color);
    if (hxc_call_cstring_dispose(&hxc_l_tmp_string_prepare_cstring_result_n38) != HXC_STATUS_OK)
    {
      abort();
    }
  }
  if (hxc_string_release(&hxc_l_line) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_array_ref_release(hxc_l_words) != HXC_STATUS_OK)
  {
    abort();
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

struct hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget hxc_caxecraft_app_CaxecraftApp_nearestAvailableInteraction(struct hxc_caxecraft_domain_GameSession *hxc_l_session, struct hxc_caxecraft_app_PlayableLevelView *hxc_l_level)
{
  struct hxc_caxecraft_app_PlayableDialogueActor hxc_l_tmp_array_element_owner_n11 = { 0 };
  hxc_string hxc_l_id_h33cf02b74d7d = { 0 };
  struct hxc_caxecraft_content_LoadedStatefulObjectBinding hxc_l_tmp_array_element_owner_n21 = { 0 };
  struct hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget hxc_l_selected = { 0 };
  if (hxc_l_session == NULL)
  {
    abort();
  }
  struct hxc_caxecraft_domain_GameView hxc_l_tmp_instance_call_result_n0 = hxc_caxecraft_domain_GameSession_view(hxc_l_session);
  struct hxc_caxecraft_domain_GameView hxc_l_view = hxc_l_tmp_instance_call_result_n0;
  if (!hxc_l_view.hxc_valid)
  {
    hxc_record_afcab840_destroy(&hxc_l_view);
    return (struct hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget){ .hxc_tag = hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget_NoAvailableInteraction };
  }
  struct hxc_caxecraft_domain_Character hxc_l_player = hxc_l_view.hxc_localPlayer;
  hxc_l_selected = (struct hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget){ .hxc_tag = hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget_NoAvailableInteraction };
  bool hxc_l_hasSelection = false;
  double hxc_l_selectedDistance = 0.0;
  int32_t hxc_l_g_h765e84b05247 = 0;
  if (hxc_l_level == NULL)
  {
    abort();
  }
  struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n5 = (*hxc_l_level).hxc_dialogueActors;
  int32_t hxc_l_tmp_array_length_result_n6;
  if (hxc_array_ref_length(hxc_l_tmp_class_field_load_result_n5, &hxc_l_tmp_array_length_result_n6) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_g1_hed0f9a52ee6f = hxc_l_tmp_array_length_result_n6;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n7 = hxc_l_g_h765e84b05247;
    if (!(hxc_l_tmp_load_result_n7 < hxc_l_g1_hed0f9a52ee6f))
    {
      break;
    }
    int32_t hxc_l_tmp_increment_load_result_n9 = hxc_l_g_h765e84b05247;
    hxc_l_g_h765e84b05247 = hxc_i32_add_wrapping(hxc_l_tmp_increment_load_result_n9, 1);
    int32_t hxc_l_index_h8f1651a3f1fe = hxc_l_tmp_increment_load_result_n9;
    struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n10 = (*hxc_l_level).hxc_dialogueActors;
    struct hxc_caxecraft_app_PlayableDialogueActor hxc_l_tmp_array_get_result_n12;
    if (hxc_array_ref_get_copy(hxc_l_tmp_class_field_load_result_n10, (size_t)hxc_l_index_h8f1651a3f1fe, &hxc_l_tmp_array_get_result_n12) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_array_element_owner_n11 = hxc_l_tmp_array_get_result_n12;
    int32_t hxc_l_id_h56714afcdfb2 = hxc_l_tmp_array_element_owner_n11.hxc_entityId;
    bool hxc_l_tmp_instance_call_result_n16 = hxc_caxecraft_domain_GameSession_actorInteractionAvailable(hxc_l_session, hxc_l_id_h56714afcdfb2);
    if (hxc_l_tmp_instance_call_result_n16)
    {
      struct hxc_caxecraft_domain_Character hxc_l_tmp_instance_call_result_n18 = hxc_caxecraft_domain_GameSession_readCharacter(hxc_l_session, hxc_l_id_h56714afcdfb2);
      struct hxc_caxecraft_domain_Character hxc_l_actor = hxc_l_tmp_instance_call_result_n18;
      double hxc_l_tmp_record_field_load_result_n19 = hxc_l_actor.hxc_body.hxc_x;
      double hxc_l_dx_h8617ebe438d1 = hxc_l_tmp_record_field_load_result_n19 - hxc_l_player.hxc_body.hxc_x;
      double hxc_l_tmp_record_field_load_result_n21 = hxc_l_actor.hxc_body.hxc_z;
      double hxc_l_dz_h9de9817f4f27 = hxc_l_tmp_record_field_load_result_n21 - hxc_l_player.hxc_body.hxc_z;
      double hxc_l_tmp_load_result_n23 = hxc_l_dx_h8617ebe438d1;
      double hxc_l_tmp_load_result_n24 = hxc_l_dx_h8617ebe438d1;
      double hxc_l_tmp_load_result_n25 = hxc_l_dz_h9de9817f4f27;
      double hxc_l_distance_hc7d13aad7729 = hxc_l_tmp_load_result_n23 * hxc_l_tmp_load_result_n24 + hxc_l_tmp_load_result_n25 * hxc_l_dz_h9de9817f4f27;
      bool hxc_l_tmp_load_result_n27 = hxc_l_hasSelection;
      bool hxc_l_tmp_short_circuit_result_n16 = !hxc_l_tmp_load_result_n27;
      if (!!hxc_l_tmp_load_result_n27)
      {
        double hxc_l_tmp_load_result_n28 = hxc_l_distance_hc7d13aad7729;
        hxc_l_tmp_short_circuit_result_n16 = hxc_l_tmp_load_result_n28 < hxc_l_selectedDistance;
      }
      if (hxc_l_tmp_short_circuit_result_n16)
      {
        int32_t hxc_l_tmp_load_result_n31 = hxc_l_id_h56714afcdfb2;
        hxc_enum_2c0e695d_destroy(&hxc_l_selected);
        hxc_l_selected = (struct hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget){ .hxc_tag = hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget_DialogueInteraction, .hxc_payload.hxc_DialogueInteraction.hxc_id = hxc_l_tmp_load_result_n31 };
        hxc_l_hasSelection = true;
        hxc_l_selectedDistance = hxc_l_distance_hc7d13aad7729;
      }
    }
    hxc_array_b0c1cde1_element_destroy(NULL, &hxc_l_tmp_array_element_owner_n11);
  }
  int32_t hxc_l_g_he9d1ba1f5d8e = 0;
  struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n34 = (*hxc_l_level).hxc_statefulObjects;
  int32_t hxc_l_tmp_array_length_result_n35;
  if (hxc_array_ref_length(hxc_l_tmp_class_field_load_result_n34, &hxc_l_tmp_array_length_result_n35) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_g1_h545ff4e7dafd = hxc_l_tmp_array_length_result_n35;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n36 = hxc_l_g_he9d1ba1f5d8e;
    if (!(hxc_l_tmp_load_result_n36 < hxc_l_g1_h545ff4e7dafd))
    {
      break;
    }
    int32_t hxc_l_tmp_increment_load_result_n38 = hxc_l_g_he9d1ba1f5d8e;
    hxc_l_g_he9d1ba1f5d8e = hxc_i32_add_wrapping(hxc_l_tmp_increment_load_result_n38, 1);
    int32_t hxc_l_index_hc82eb94a18eb = hxc_l_tmp_increment_load_result_n38;
    struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n39 = (*hxc_l_level).hxc_statefulObjects;
    struct hxc_caxecraft_content_LoadedStatefulObjectBinding hxc_l_tmp_array_get_result_n41;
    if (hxc_array_ref_get_copy(hxc_l_tmp_class_field_load_result_n39, (size_t)hxc_l_index_hc82eb94a18eb, &hxc_l_tmp_array_get_result_n41) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_array_element_owner_n21 = hxc_l_tmp_array_get_result_n41;
    hxc_l_id_h33cf02b74d7d = hxc_l_tmp_array_element_owner_n21.hxc_authoredId;
    if (hxc_string_retain(hxc_l_id_h33cf02b74d7d) != HXC_STATUS_OK)
    {
      abort();
    }
    bool hxc_l_tmp_instance_call_result_n45 = hxc_caxecraft_domain_GameSession_statefulObjectInteractionAvailable(hxc_l_session, hxc_l_id_h33cf02b74d7d);
    if (hxc_l_tmp_instance_call_result_n45)
    {
      struct hxc_caxecraft_scenario_ScenarioTransform hxc_l_tmp_instance_call_result_n47 = hxc_caxecraft_app_PlayableLevelView_statefulObjectTransformAt(hxc_l_level, hxc_l_index_hc82eb94a18eb);
      struct hxc_caxecraft_scenario_ScenarioTransform hxc_l_transform = hxc_l_tmp_instance_call_result_n47;
      int32_t hxc_l_tmp_record_field_load_result_n48 = hxc_l_transform.hxc_xMilli;
      double hxc_l_dx_h80303f4628fd = (double)hxc_l_tmp_record_field_load_result_n48 / 1000.0 - hxc_l_player.hxc_body.hxc_x;
      int32_t hxc_l_tmp_record_field_load_result_n50 = hxc_l_transform.hxc_zMilli;
      double hxc_l_dz_h2f6487e3c701 = (double)hxc_l_tmp_record_field_load_result_n50 / 1000.0 - hxc_l_player.hxc_body.hxc_z;
      double hxc_l_tmp_load_result_n52 = hxc_l_dx_h80303f4628fd;
      double hxc_l_tmp_load_result_n53 = hxc_l_dx_h80303f4628fd;
      double hxc_l_tmp_load_result_n54 = hxc_l_dz_h2f6487e3c701;
      double hxc_l_distance_h8fb6aa6c9ec5 = hxc_l_tmp_load_result_n52 * hxc_l_tmp_load_result_n53 + hxc_l_tmp_load_result_n54 * hxc_l_dz_h2f6487e3c701;
      bool hxc_l_tmp_load_result_n56 = hxc_l_hasSelection;
      bool hxc_l_tmp_short_circuit_result_n26 = !hxc_l_tmp_load_result_n56;
      if (!!hxc_l_tmp_load_result_n56)
      {
        double hxc_l_tmp_load_result_n57 = hxc_l_distance_h8fb6aa6c9ec5;
        hxc_l_tmp_short_circuit_result_n26 = hxc_l_tmp_load_result_n57 < hxc_l_selectedDistance;
      }
      if (hxc_l_tmp_short_circuit_result_n26)
      {
        hxc_string hxc_l_tmp_enum_payload_0_owner_n27 = hxc_l_id_h33cf02b74d7d;
        if (hxc_string_retain(hxc_l_tmp_enum_payload_0_owner_n27) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_string hxc_l_tmp_enum_payload_0_owned_load_result_n61 = hxc_l_tmp_enum_payload_0_owner_n27;
        hxc_enum_2c0e695d_destroy(&hxc_l_selected);
        hxc_l_selected = (struct hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget){ .hxc_tag = hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget_StatefulObjectInteraction, .hxc_payload.hxc_StatefulObjectInteraction.hxc_id = hxc_l_tmp_enum_payload_0_owned_load_result_n61 };
        hxc_l_hasSelection = true;
        hxc_l_selectedDistance = hxc_l_distance_h8fb6aa6c9ec5;
      }
    }
    if (hxc_string_release(&hxc_l_id_h33cf02b74d7d) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_array_4d8613ea_element_destroy(NULL, &hxc_l_tmp_array_element_owner_n21);
  }
  struct hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget hxc_l_tmp_load_result_n64 = hxc_l_selected;
  hxc_record_afcab840_destroy(&hxc_l_view);
  return hxc_l_tmp_load_result_n64;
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

enum hxc_caxecraft_app_InteractionPrompt hxc_caxecraft_app_CaxecraftApp_promptForAvailableInteraction(struct hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget hxc_l_target)
{
  enum hxc_caxecraft_app_InteractionTargetKind hxc_l_tmp = { 0 };
  switch (hxc_l_target.hxc_tag) {
    case hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget_NoAvailableInteraction:
      {
        hxc_l_tmp = hxc_caxecraft_app_InteractionTargetKind_NoInteractionTarget;
        break;
      }
    case hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget_DialogueInteraction:
      {
        hxc_l_tmp = hxc_caxecraft_app_InteractionTargetKind_DialogueInteractionTarget;
        break;
      }
    case hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget_StatefulObjectInteraction:
      {
        hxc_l_tmp = hxc_caxecraft_app_InteractionTargetKind_MechanismInteractionTarget;
        break;
      }
    default:
      {
        abort();
      }
  }
  enum hxc_caxecraft_app_InteractionPrompt hxc_l_tmp_call_result_n4 = hxc_caxecraft_app_InteractionPrompt_interactionPrompt(hxc_l_tmp);
  return hxc_l_tmp_call_result_n4;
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
  const void *volatile hxc_l_gc_roots[823] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 823, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  struct hxc_caxecraft_domain_LevelStart hxc_l_adventureStart = { 0 };
  struct hxc_caxecraft_domain_GameView hxc_l_initialPresentation = { 0 };
  struct hxc_caxecraft_app_CampaignPortalPreloadResult hxc_l_g_h20d6048e709c = { 0 };
  hxc_string hxc_l_tmp_sys_println_string_argument_owner_n116 = { 0 };
  struct hxc_caxecraft_content_RuntimeLevelReceipt hxc_l_tmp_record_field_logicalPath_receiver_owner_n15 = { 0 };
  struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_run_h30b1a35c5dac = { 0 };
  struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_run_h3d2d0d748426 = { 0 };
  struct hxc_caxecraft_domain_GameView hxc_l_initialView = { 0 };
  struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_run_h52a7e80890f3 = { 0 };
  struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_activeEditorTestPlay = { 0 };
  struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_tmp_static_call_argument_2_owner_n200 = { 0 };
  struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_ruleFailure = { 0 };
  struct hxc_caxecraft_app_CaxecraftApp_EditorTestPlayShellSnapshot hxc_l_saved = { 0 };
  hxc_string hxc_l_tmp_sys_println_string_argument_owner_n225 = { 0 };
  hxc_string hxc_l_pendingCampaignLabel = { 0 };
  hxc_string hxc_l_loadProblem = { 0 };
  struct hxc_caxecraft_content_CampaignLevelLoadResult hxc_l_g_h1f08ec7468cf = { 0 };
  struct hxc_caxecraft_content_CampaignLevelLoadError hxc_l_error = { 0 };
  struct hxc_caxecraft_domain_LevelStart hxc_l_nextStart = { 0 };
  struct hxc_caxecraft_content_CampaignPackageLoadResult hxc_l_g_hd92ee3760305 = { 0 };
  struct hxc_caxecraft_domain_PlayerArrival hxc_l_arrival = { 0 };
  struct hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget hxc_l_tmp_static_call_argument_0_owner_n289 = { 0 };
  struct hxc_array_ref *hxc_l_phases = { 0 };
  struct hxc_array_ref *hxc_l_publishedEnemies = { 0 };
  struct hxc_caxecraft_content_RuntimeLevelReceipt hxc_l_tmp_record_field_logicalPath_receiver_owner_n30 = { 0 };
  struct hxc_caxecraft_app_CampaignPortalPreloadResult hxc_l_g_h4e0c5e0753bc = { 0 };
  hxc_string hxc_l_tmp_sys_println_string_argument_owner_n304 = { 0 };
  hxc_string hxc_l_tmp_string_concat_left_owner_n305 = { 0 };
  hxc_string hxc_l_tmp_string_concat_left_owner_n306 = { 0 };
  hxc_string hxc_l_tmp_string_concat_right_owner_n307 = { 0 };
  hxc_string hxc_l_tmp_sys_println_string_argument_owner_n308 = { 0 };
  struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_owner_n315 = { 0 };
  struct hxc_caxecraft_content_CampaignPackageLoadError hxc_l_gerror = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n326 = { 0 };
  hxc_string hxc_l_line_h4fb1dbc2a981 = { 0 };
  hxc_string hxc_l_levelLabel = { 0 };
  struct hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget hxc_l_g_h0238a819f0ce = { 0 };
  struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_owner_n337 = { 0 };
  hxc_string hxc_l_id_hd70653f4f19c = { 0 };
  struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_owner_n339 = { 0 };
  struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_stopped = { 0 };
  struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_instance_call_argument_0_owner_n343 = { 0 };
  struct hxc_caxecraft_content_RuntimeLevelReceipt hxc_l_tmp_record_field_logicalPath_receiver_owner_n35 = { 0 };
  struct hxc_caxecraft_app_EditorScreenAction hxc_l_editorActionForFrame = { 0 };
  struct hxc_caxecraft_domain_GameTickResult hxc_l_gameTick = { 0 };
  struct hxc_caxecraft_domain_GameTickInput hxc_l_tmp_instance_call_argument_0_owner_n382 = { 0 };
  struct hxc_array_ref *hxc_l_g1_h8e07fb22694c = { 0 };
  struct hxc_caxecraft_gameplay_ItemDropState hxc_l_drop_he9097399d83c = { 0 };
  struct hxc_caxecraft_gameplay_ItemDropState hxc_l_tmp_array_element_owner_n387 = { 0 };
  struct hxc_optional_caxecraft_scenario_FlowTickResult hxc_l_flow = { 0 };
  struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_failure = { 0 };
  struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_owner_n393 = { 0 };
  hxc_string hxc_l_tmp_static_call_argument_2_owner_n396 = { 0 };
  struct hxc_array_ref *hxc_l_g1_h1e11531c75ac = { 0 };
  struct hxc_caxecraft_scenario_FlowPresentationEvent hxc_l_event_h789bbda8849d = { 0 };
  struct hxc_caxecraft_scenario_FlowPresentationEvent hxc_l_tmp_array_element_owner_n400 = { 0 };
  hxc_string hxc_l_id_h98d810300769 = { 0 };
  hxc_string hxc_l_id_h3ab715f982f5 = { 0 };
  hxc_string hxc_l_effect = { 0 };
  hxc_string hxc_l_exit = { 0 };
  struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_owner_n410 = { 0 };
  hxc_string hxc_l_tmp_sys_println_string_argument_owner_n412 = { 0 };
  struct hxc_caxecraft_app_CampaignExitResolution hxc_l_g_hc8ec7b359186 = { 0 };
  hxc_string hxc_l_detail = { 0 };
  struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_owner_n426 = { 0 };
  struct hxc_optional_caxecraft_domain_AquaticEquipment hxc_l_equipment = { 0 };
  struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_owner_n434 = { 0 };
  struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_pickedItem = { 0 };
  struct hxc_caxecraft_domain_AuthoredInventoryItemResult hxc_l_pickup_h2fae27cb5985 = { 0 };
  struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_owner_n438 = { 0 };
  struct hxc_caxecraft_content_RuntimeLevelReceipt hxc_l_receipt = { 0 };
  struct hxc_array_ref *hxc_l_g1_hca29120ea618 = { 0 };
  struct hxc_caxecraft_domain_ActorControllerEvent hxc_l_event_ha6ba43a2fd1c = { 0 };
  struct hxc_caxecraft_domain_ActorControllerEvent hxc_l_tmp_array_element_owner_n443 = { 0 };
  hxc_string hxc_l_drop_h21c786538927 = { 0 };
  struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_dropItem = { 0 };
  hxc_string hxc_l_tmp_sys_println_string_argument_owner_n45 = { 0 };
  struct hxc_caxecraft_gameplay_ItemDropState hxc_l_tmp_static_call_argument_1_owner_n453 = { 0 };
  struct hxc_array_ref *hxc_l_actorPhases = { 0 };
  struct hxc_array_ref *hxc_l_tickEnemies = { 0 };
  hxc_string hxc_l_tmp_string_concat_right_owner_n46 = { 0 };
  struct hxc_array_ref *hxc_l_tmp_static_call_argument_3_owner_n462 = { 0 };
  struct hxc_caxecraft_app_EnemyObservation hxc_l_tmp_array_element_owner_n465 = { 0 };
  struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_swordItem = { 0 };
  hxc_string hxc_l_tmp_sys_println_string_argument_owner_n47 = { 0 };
  struct hxc_caxecraft_domain_CharacterDamageCommand hxc_l_tmp_instance_call_argument_0_owner_n470 = { 0 };
  struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_owner_n472 = { 0 };
  hxc_string hxc_l_tmp_string_concat_right_owner_n48 = { 0 };
  struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_minedItem = { 0 };
  struct hxc_caxecraft_gameplay_MiningResult hxc_l_mining = { 0 };
  struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_owner_n485 = { 0 };
  struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_owner_n489 = { 0 };
  hxc_string hxc_l_tmp_sys_println_string_argument_owner_n49 = { 0 };
  struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_selectedItem = { 0 };
  hxc_string hxc_l_selectedItemType = { 0 };
  struct hxc_caxecraft_domain_LocalRecoveryResult hxc_l_recovery = { 0 };
  struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_owner_n497 = { 0 };
  hxc_string hxc_l_placementItemType = { 0 };
  struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_owner_n511 = { 0 };
  struct hxc_caxecraft_gameplay_DropCollection hxc_l_collection = { 0 };
  struct hxc_caxecraft_domain_GameView hxc_l_committedView = { 0 };
  struct hxc_optional_caxecraft_domain_AquaticEquipment hxc_l_wornEquipment = { 0 };
  struct hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget hxc_l_tmp_static_call_argument_0_owner_n518 = { 0 };
  struct hxc_array_ref *hxc_l_presentationActorPhases = { 0 };
  struct hxc_array_ref *hxc_l_presentationEnemies = { 0 };
  struct hxc_array_ref *hxc_l_dialogueActors = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n538 = { 0 };
  hxc_string hxc_l_adventureTagline = { 0 };
  hxc_string hxc_l_tmp_cstring_arg_owner_owner_n560 = { 0 };
  hxc_string hxc_l_tmp_cstring_arg_owner_owner_n569 = { 0 };
  hxc_string hxc_l_tmp_cstring_arg_owner_owner_n578 = { 0 };
  hxc_string hxc_l_tmp_cstring_arg_owner_owner_n586 = { 0 };
  hxc_string hxc_l_message_ha7cf77b6538e = { 0 };
  hxc_string hxc_l_tmp_cstring_arg_owner_owner_n590 = { 0 };
  hxc_string hxc_l_message_h2e55e4b44808 = { 0 };
  hxc_string hxc_l_tmp_cstring_arg_owner_owner_n593 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n600 = { 0 };
  hxc_string hxc_l_tmp = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n604 = { 0 };
  hxc_string hxc_l_tmp_static_call_argument_9_owner_n605 = { 0 };
  hxc_string hxc_l_tmp_static_call_argument_2_owner_n609 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n611 = { 0 };
  hxc_string hxc_l_copiedTitle = { 0 };
  hxc_string hxc_l_conversationSpeaker = { 0 };
  struct hxc_caxecraft_app_HudFeedbackView hxc_l_hudView1 = { 0 };
  struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_tmp_optional_null_equality_owner_n688 = { 0 };
  struct hxc_optional_caxecraft_app_LevelProblem hxc_l_tmp_optional_null_equality_owner_n690 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n698 = { 0 };
  hxc_string hxc_l_hudView3_hcc36e66fd261 = { 0 };
  struct hxc_caxecraft_content_RuntimeContentLoadResult hxc_l_g_h14daa0fd57c5 = { 0 };
  hxc_string hxc_l_hudView4 = { 0 };
  hxc_string hxc_l_hudView6 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n705 = { 0 };
  hxc_string hxc_l_hudView8 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n709 = { 0 };
  hxc_string hxc_l_hudView9 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n715 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n716 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n721 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n722 = { 0 };
  struct hxc_caxecraft_app_HudView hxc_l_hudView_hb8d2a3307c8d = { 0 };
  struct hxc_bytes_ref *hxc_l_canonical = { 0 };
  struct hxc_caxecraft_domain_GameView hxc_l_tmp_record_field_localPlayer_receiver_owner_n742 = { 0 };
  struct hxc_caxecraft_app_EditorTestPlayRequest hxc_l_tmp_instance_call_argument_0_owner_n745 = { 0 };
  struct hxc_caxecraft_app_EditorTestPlayStartResult hxc_l_tmp_enum_switch_subject_owner_n746 = { 0 };
  struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_tmp_static_call_argument_2_owner_n748 = { 0 };
  struct hxc_caxecraft_domain_GameView hxc_l_testView = { 0 };
  struct hxc_array_ref *hxc_l_testPhases = { 0 };
  struct hxc_array_ref *hxc_l_testEnemies = { 0 };
  struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_tmp_static_call_argument_2_owner_n757 = { 0 };
  struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_tmp_static_call_argument_2_owner_n759 = { 0 };
  struct hxc_caxecraft_app_CaxecraftApp_EditorTestPlayShellSnapshot hxc_l_snapshot = { 0 };
  struct hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget hxc_l_tmp_static_call_argument_0_owner_n773 = { 0 };
  struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_tmp_static_call_argument_2_owner_n776 = { 0 };
  struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_unfinishedEditorTestPlay = { 0 };
  struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_tmp_static_call_argument_2_owner_n778 = { 0 };
  struct hxc_caxecraft_gameplay_InventoryState hxc_l_inventory = { 0 };
  hxc_string hxc_l_activeDialogue = { 0 };
  hxc_string hxc_l_latestJournalId = { 0 };
  hxc_string hxc_l_currentObjectiveId = { 0 };
  struct hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget hxc_l_tmp_static_call_argument_0_owner_n90 = { 0 };
  struct hxc_array_ref *hxc_l_initialActorPhases = { 0 };
  struct hxc_array_ref *hxc_l_initialEnemies = { 0 };
  struct hxc_array_ref *hxc_l_enemies = { 0 };
  struct hxc_array_ref *hxc_l_itemDrops = { 0 };
  struct hxc_caxecraft_domain_LevelStart hxc_l_presentStart = { 0 };
  struct hxc_caxecraft_domain_GameView hxc_l_tmp_static_call_argument_0_owner_n99 = { 0 };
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
  struct hxc_caxecraft_content_CreatorWorldStore *hxc_l_tmp_call_result_n26 = hxc_caxecraft_content_CreatorWorldFolder_openCreatorWorldFolder((hxc_string){ (const uint8_t *)".", 1, true, NULL });
  hxc_l_gc_roots[27] = (const void *)hxc_l_tmp_call_result_n26;
  struct hxc_caxecraft_content_ContentPackageStore *hxc_l_tmp_load_result_n27 = hxc_l_contentStore;
  hxc_l_gc_roots[28] = (const void *)hxc_l_tmp_load_result_n27;
  struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n28 = hxc_l_contentRegistry;
  hxc_l_gc_roots[29] = (const void *)hxc_l_tmp_load_result_n28;
  struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n29 = hxc_l_uiCatalog;
  hxc_l_gc_roots[30] = (const void *)hxc_l_tmp_load_result_n29;
  struct hxc_caxecraft_content_RuntimeLevelCandidate *hxc_l_tmp_load_result_n30 = hxc_l_loadedCandidate;
  hxc_l_gc_roots[31] = (const void *)hxc_l_tmp_load_result_n30;
  if (hxc_l_tmp_load_result_n30 == NULL)
  {
    abort();
  }
  struct hxc_caxecraft_content_RuntimeLevelReceipt hxc_l_tmp_instance_call_result_n31 = hxc_caxecraft_content_RuntimeLevelCandidate_receipt(hxc_l_tmp_load_result_n30);
  hxc_l_tmp_record_field_logicalPath_receiver_owner_n15 = hxc_l_tmp_instance_call_result_n31;
  struct hxc_caxecraft_content_RuntimeLevelReceipt hxc_l_tmp_record_field_logicalPath_receiver_borrow_result_n32 = hxc_l_tmp_record_field_logicalPath_receiver_owner_n15;
  struct hxc_caxecraft_app_MyWorldsScreen *hxc_l_tmp_managed_class_result_n34 = NULL;
  if (hxc_gc_allocate(&hxc_program_gc, &hxc_caxecraft_app_MyWorldsScreen_descriptor, (void **)&hxc_l_tmp_managed_class_result_n34) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_gc_roots[32] = (const void *)hxc_l_tmp_managed_class_result_n34;
  hxc_compiler_constructor_caxecraft_app_MyWorldsScreen(hxc_l_tmp_managed_class_result_n34, hxc_l_tmp_call_result_n26, hxc_l_tmp_load_result_n27, hxc_l_tmp_load_result_n28, hxc_l_tmp_load_result_n29, hxc_l_tmp_record_field_logicalPath_receiver_borrow_result_n32.hxc_logicalPath);
  hxc_l_gc_roots[33] = (const void *)hxc_l_tmp_managed_class_result_n34;
  struct hxc_caxecraft_app_MyWorldsScreen *hxc_l_myWorlds = hxc_l_tmp_managed_class_result_n34;
  hxc_l_gc_roots[34] = (const void *)NULL;
  struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_editorScreen = NULL;
  hxc_l_gc_roots[35] = (const void *)NULL;
  struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_activeLevel = NULL;
  hxc_l_gc_roots[36] = (const void *)hxc_l_loadedCandidate;
  struct hxc_caxecraft_app_PlayableLevelCreationResult hxc_l_tmp_call_result_n36 = hxc_caxecraft_app_ActivePlayableLevel_create(hxc_l_loadedCandidate);
  hxc_l_gc_roots[37] = hxc_l_tmp_call_result_n36.hxc_tag == hxc_caxecraft_app_PlayableLevelCreationResult_PlayableLevelCreated ? (const void *)hxc_l_tmp_call_result_n36.hxc_payload.hxc_PlayableLevelCreated.hxc_owner : NULL;
  struct hxc_caxecraft_app_PlayableLevelCreationResult hxc_l_g_h4bd7b60f48f1 = hxc_l_tmp_call_result_n36;
  hxc_l_gc_roots[38] = hxc_l_g_h4bd7b60f48f1.hxc_tag == hxc_caxecraft_app_PlayableLevelCreationResult_PlayableLevelCreated ? (const void *)hxc_l_g_h4bd7b60f48f1.hxc_payload.hxc_PlayableLevelCreated.hxc_owner : NULL;
  switch (hxc_l_g_h4bd7b60f48f1.hxc_tag) {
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
        hxc_record_f6127605_destroy(&hxc_l_tmp_record_field_logicalPath_receiver_owner_n15);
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
  hxc_l_gc_roots[39] = hxc_l_g_h4bd7b60f48f1.hxc_tag == hxc_caxecraft_app_PlayableLevelCreationResult_PlayableLevelCreated ? (const void *)hxc_l_g_h4bd7b60f48f1.hxc_payload.hxc_PlayableLevelCreated.hxc_owner : NULL;
  if (hxc_l_g_h4bd7b60f48f1.hxc_tag != hxc_caxecraft_app_PlayableLevelCreationResult_PlayableLevelCreated)
  {
    abort();
  }
  struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_enum_payload_project_n39 = hxc_l_g_h4bd7b60f48f1.hxc_payload.hxc_PlayableLevelCreated.hxc_owner;
  hxc_l_gc_roots[40] = (const void *)hxc_l_tmp_enum_payload_project_n39;
  struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_value = hxc_l_tmp_enum_payload_project_n39;
  hxc_l_gc_roots[41] = (const void *)hxc_l_value;
  hxc_l_activeLevel = hxc_l_value;
  hxc_l_gc_roots[42] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_runtime : NULL;
  hxc_l_gc_roots[43] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
  hxc_l_gc_roots[44] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
  hxc_l_gc_roots[45] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
  hxc_l_gc_roots[46] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
  hxc_l_activeEditorTestPlay = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false };
  hxc_l_gc_roots[47] = (const void *)NULL;
  struct hxc_caxecraft_content_CampaignManifest *hxc_l_campaign = NULL;
  hxc_l_gc_roots[48] = (const void *)NULL;
  struct hxc_caxecraft_content_CampaignLevel *hxc_l_campaignLevel = NULL;
  hxc_l_gc_roots[49] = (const void *)NULL;
  struct hxc_caxecraft_content_CampaignLevel *hxc_l_pendingCampaignLevel = NULL;
  hxc_l_gc_roots[50] = (const void *)NULL;
  struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_pendingCampaignPortal = NULL;
  hxc_l_pendingCampaignLabel = (hxc_string){ (const uint8_t *)"", 0, true, NULL };
  if (hxc_string_retain(hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
  {
    abort();
  }
  bool hxc_l_loadingFramePresented = false;
  hxc_l_gc_roots[51] = (const void *)hxc_l_contentStore;
  struct hxc_caxecraft_content_CampaignPackageLoadResult hxc_l_tmp_call_result_n42 = hxc_caxecraft_content_CampaignRuntime_loadCampaignManifest(hxc_l_contentStore, (hxc_string){ (const uint8_t *)"campaigns/first-adventure/campaign.json", 39, true, NULL });
  hxc_l_gc_roots[52] = hxc_l_tmp_call_result_n42.hxc_tag == hxc_caxecraft_content_CampaignPackageLoadResult_CampaignPackageReady ? (const void *)hxc_l_tmp_call_result_n42.hxc_payload.hxc_CampaignPackageReady.hxc_manifest : NULL;
  hxc_l_g_hd92ee3760305 = hxc_l_tmp_call_result_n42;
  hxc_l_gc_roots[53] = hxc_l_g_hd92ee3760305.hxc_tag == hxc_caxecraft_content_CampaignPackageLoadResult_CampaignPackageReady ? (const void *)hxc_l_g_hd92ee3760305.hxc_payload.hxc_CampaignPackageReady.hxc_manifest : NULL;
  switch (hxc_l_g_hd92ee3760305.hxc_tag) {
    case hxc_caxecraft_content_CampaignPackageLoadResult_CampaignPackageReady:
      {
        hxc_l_gc_roots[54] = hxc_l_g_hd92ee3760305.hxc_tag == hxc_caxecraft_content_CampaignPackageLoadResult_CampaignPackageReady ? (const void *)hxc_l_g_hd92ee3760305.hxc_payload.hxc_CampaignPackageReady.hxc_manifest : NULL;
        if (hxc_l_g_hd92ee3760305.hxc_tag != hxc_caxecraft_content_CampaignPackageLoadResult_CampaignPackageReady)
        {
          abort();
        }
        struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_enum_payload_project_n45 = hxc_l_g_hd92ee3760305.hxc_payload.hxc_CampaignPackageReady.hxc_manifest;
        hxc_l_gc_roots[55] = (const void *)hxc_l_tmp_enum_payload_project_n45;
        struct hxc_caxecraft_content_CampaignManifest *hxc_l_manifest = hxc_l_tmp_enum_payload_project_n45;
        struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n46 = hxc_l_manifest;
        hxc_l_gc_roots[56] = (const void *)hxc_l_tmp_load_result_n46;
        if (hxc_l_tmp_load_result_n46 == NULL)
        {
          abort();
        }
        struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n47 = (*hxc_l_tmp_load_result_n46).hxc_admittedLevels;
        hxc_l_gc_roots[57] = (const void *)hxc_l_tmp_class_field_load_result_n47;
        hxc_l_gc_roots[58] = (const void *)hxc_l_manifest;
        int32_t hxc_l_tmp_class_field_load_result_n49 = (*hxc_l_manifest).hxc_entryIndexValue;
        struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_array_get_result_n50;
        if (hxc_array_ref_get_copy(hxc_l_tmp_class_field_load_result_n47, (size_t)hxc_l_tmp_class_field_load_result_n49, &hxc_l_tmp_array_get_result_n50) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_gc_roots[59] = (const void *)hxc_l_tmp_array_get_result_n50;
        struct hxc_caxecraft_content_CampaignLevel *hxc_l_entry = hxc_l_tmp_array_get_result_n50;
        struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n51 = hxc_l_entry;
        hxc_l_gc_roots[60] = (const void *)hxc_l_tmp_load_result_n51;
        if (hxc_l_tmp_load_result_n51 == NULL)
        {
          abort();
        }
        hxc_string hxc_l_tmp_class_field_load_result_n52 = (*hxc_l_tmp_load_result_n51).hxc_logicalPath;
        struct hxc_caxecraft_content_RuntimeLevelCandidate *hxc_l_tmp_load_result_n53 = hxc_l_loadedCandidate;
        hxc_l_gc_roots[61] = (const void *)hxc_l_tmp_load_result_n53;
        if (hxc_l_tmp_load_result_n53 == NULL)
        {
          abort();
        }
        struct hxc_caxecraft_content_RuntimeLevelReceipt hxc_l_tmp_instance_call_result_n54 = hxc_caxecraft_content_RuntimeLevelCandidate_receipt(hxc_l_tmp_load_result_n53);
        hxc_l_tmp_record_field_logicalPath_receiver_owner_n30 = hxc_l_tmp_instance_call_result_n54;
        bool hxc_l_tmp_string_equality_result_n31 = !(hxc_l_tmp_class_field_load_result_n52.data == NULL || hxc_l_tmp_record_field_logicalPath_receiver_owner_n30.hxc_logicalPath.data == NULL ? hxc_l_tmp_class_field_load_result_n52.data == hxc_l_tmp_record_field_logicalPath_receiver_owner_n30.hxc_logicalPath.data : hxc_l_tmp_class_field_load_result_n52.byte_length == hxc_l_tmp_record_field_logicalPath_receiver_owner_n30.hxc_logicalPath.byte_length && (hxc_l_tmp_class_field_load_result_n52.byte_length == 0 || memcmp(hxc_l_tmp_class_field_load_result_n52.data, hxc_l_tmp_record_field_logicalPath_receiver_owner_n30.hxc_logicalPath.data, hxc_l_tmp_class_field_load_result_n52.byte_length) == 0));
        bool hxc_l_tmp_string_equality_result_result_n58 = hxc_l_tmp_string_equality_result_n31;
        hxc_record_f6127605_destroy(&hxc_l_tmp_record_field_logicalPath_receiver_owner_n30);
        if (hxc_l_tmp_string_equality_result_result_n58)
        {
          if (hxc_io_println((hxc_string){ (const uint8_t *)"caxecraft: campaign entry does not match the active map", 55, true, NULL }) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_enum_4b68fff2_destroy(&hxc_l_g_hd92ee3760305);
          if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_optional_0b09f110_destroy(&hxc_l_activeEditorTestPlay);
          hxc_record_f6127605_destroy(&hxc_l_tmp_record_field_logicalPath_receiver_owner_n15);
          hxc_enum_fcb4401b_destroy(&hxc_l_g_h14daa0fd57c5);
          if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
          {
            abort();
          }
          return;
        }
        else
        {
          hxc_l_gc_roots[63] = (const void *)hxc_l_manifest;
          hxc_l_campaign = hxc_l_manifest;
          hxc_l_gc_roots[64] = (const void *)hxc_l_entry;
          hxc_l_campaignLevel = hxc_l_entry;
        }
        break;
      }
    case hxc_caxecraft_content_CampaignPackageLoadResult_CampaignPackageRejected:
      {
        hxc_l_gc_roots[62] = hxc_l_g_hd92ee3760305.hxc_tag == hxc_caxecraft_content_CampaignPackageLoadResult_CampaignPackageReady ? (const void *)hxc_l_g_hd92ee3760305.hxc_payload.hxc_CampaignPackageReady.hxc_manifest : NULL;
        if (hxc_l_g_hd92ee3760305.hxc_tag != hxc_caxecraft_content_CampaignPackageLoadResult_CampaignPackageRejected)
        {
          abort();
        }
        struct hxc_caxecraft_content_CampaignPackageLoadError hxc_l_tmp_enum_payload_project_n62 = hxc_l_g_hd92ee3760305.hxc_payload.hxc_CampaignPackageRejected.hxc_error;
        hxc_l_gerror = hxc_l_tmp_enum_payload_project_n62;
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
          struct hxc_caxecraft_content_ContentPackageError hxc_l_tmp_enum_payload_project_n65 = hxc_l_gerror.hxc_payload.hxc_CampaignManifestSourceRejected.hxc_error;
          if (hxc_l_tmp_enum_payload_project_n65.hxc_tag == hxc_caxecraft_content_ContentPackageError_EntryMissing)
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
            hxc_enum_4b68fff2_destroy(&hxc_l_g_hd92ee3760305);
            if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_optional_0b09f110_destroy(&hxc_l_activeEditorTestPlay);
            hxc_record_f6127605_destroy(&hxc_l_tmp_record_field_logicalPath_receiver_owner_n15);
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
          hxc_enum_4b68fff2_destroy(&hxc_l_g_hd92ee3760305);
          if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_optional_0b09f110_destroy(&hxc_l_activeEditorTestPlay);
          hxc_record_f6127605_destroy(&hxc_l_tmp_record_field_logicalPath_receiver_owner_n15);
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
  struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n66 = hxc_l_campaignLevel;
  hxc_l_gc_roots[65] = (const void *)hxc_l_tmp_load_result_n66;
  hxc_l_gc_roots[66] = (const void *)NULL;
  hxc_string hxc_l_tmp_conditional_managed_result_n34 = { 0 };
  if (hxc_l_tmp_load_result_n66 == NULL)
  {
    struct hxc_caxecraft_content_RuntimeLevelCandidate *hxc_l_tmp_load_result_n67 = hxc_l_loadedCandidate;
    hxc_l_gc_roots[67] = (const void *)hxc_l_tmp_load_result_n67;
    if (hxc_l_tmp_load_result_n67 == NULL)
    {
      abort();
    }
    struct hxc_caxecraft_content_RuntimeLevelReceipt hxc_l_tmp_instance_call_result_n68 = hxc_caxecraft_content_RuntimeLevelCandidate_receipt(hxc_l_tmp_load_result_n67);
    hxc_l_tmp_record_field_logicalPath_receiver_owner_n35 = hxc_l_tmp_instance_call_result_n68;
    hxc_l_tmp_conditional_managed_result_n34 = hxc_l_tmp_record_field_logicalPath_receiver_owner_n35.hxc_logicalPath;
    if (hxc_string_retain(hxc_l_tmp_conditional_managed_result_n34) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_record_f6127605_destroy(&hxc_l_tmp_record_field_logicalPath_receiver_owner_n35);
  }
  else
  {
    struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n71 = hxc_l_campaignLevel;
    hxc_l_gc_roots[68] = (const void *)hxc_l_tmp_load_result_n71;
    if (hxc_l_tmp_load_result_n71 == NULL)
    {
      abort();
    }
    hxc_string hxc_l_tmp_class_field_load_result_n72 = (*hxc_l_tmp_load_result_n71).hxc_id;
    hxc_l_tmp_conditional_managed_result_n34 = hxc_l_tmp_class_field_load_result_n72;
    if (hxc_string_retain(hxc_l_tmp_conditional_managed_result_n34) != HXC_STATUS_OK)
    {
      abort();
    }
  }
  hxc_string hxc_l_tmp_conditional_managed_move_result_n73 = hxc_l_tmp_conditional_managed_result_n34;
  hxc_l_levelLabel = hxc_l_tmp_conditional_managed_move_result_n73;
  int32_t hxc_l_selectedCampaignLevelIndex = 0;
  struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n74 = hxc_l_campaign;
  hxc_l_gc_roots[69] = (const void *)hxc_l_tmp_load_result_n74;
  hxc_l_gc_roots[70] = (const void *)NULL;
  bool hxc_l_tmp_short_circuit_result_n37 = hxc_l_tmp_load_result_n74 != NULL;
  if (hxc_l_tmp_load_result_n74 != NULL)
  {
    hxc_l_gc_roots[71] = (const void *)hxc_l_campaignLevel;
    hxc_l_gc_roots[72] = (const void *)NULL;
    hxc_l_tmp_short_circuit_result_n37 = hxc_l_campaignLevel != NULL;
  }
  if (hxc_l_tmp_short_circuit_result_n37)
  {
    int32_t hxc_l_g_h7018ade933ca = 0;
    struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n77 = hxc_l_campaign;
    hxc_l_gc_roots[73] = (const void *)hxc_l_tmp_load_result_n77;
    if (hxc_l_tmp_load_result_n77 == NULL)
    {
      abort();
    }
    struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n78 = (*hxc_l_tmp_load_result_n77).hxc_admittedLevels;
    hxc_l_gc_roots[74] = (const void *)hxc_l_tmp_class_field_load_result_n78;
    int32_t hxc_l_tmp_array_length_result_n79;
    if (hxc_array_ref_length(hxc_l_tmp_class_field_load_result_n78, &hxc_l_tmp_array_length_result_n79) != HXC_STATUS_OK)
    {
      abort();
    }
    int32_t hxc_l_g1_h417493009b7b = hxc_l_tmp_array_length_result_n79;
    while (1)
    {
      int32_t hxc_l_tmp_load_result_n80 = hxc_l_g_h7018ade933ca;
      if (!(hxc_l_tmp_load_result_n80 < hxc_l_g1_h417493009b7b))
      {
        break;
      }
      int32_t hxc_l_tmp_increment_load_result_n82 = hxc_l_g_h7018ade933ca;
      hxc_l_g_h7018ade933ca = hxc_i32_add_wrapping(hxc_l_tmp_increment_load_result_n82, 1);
      int32_t hxc_l_index_ha6ec994b9180 = hxc_l_tmp_increment_load_result_n82;
      struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n83 = hxc_l_campaign;
      hxc_l_gc_roots[85] = (const void *)hxc_l_tmp_load_result_n83;
      if (hxc_l_tmp_load_result_n83 == NULL)
      {
        abort();
      }
      struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n84 = (*hxc_l_tmp_load_result_n83).hxc_admittedLevels;
      hxc_l_gc_roots[86] = (const void *)hxc_l_tmp_class_field_load_result_n84;
      struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_array_get_result_n86;
      if (hxc_array_ref_get_copy(hxc_l_tmp_class_field_load_result_n84, (size_t)hxc_l_index_ha6ec994b9180, &hxc_l_tmp_array_get_result_n86) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_l_gc_roots[87] = (const void *)hxc_l_tmp_array_get_result_n86;
      if (hxc_l_tmp_array_get_result_n86 == NULL)
      {
        abort();
      }
      hxc_string hxc_l_tmp_class_field_load_result_n87 = (*hxc_l_tmp_array_get_result_n86).hxc_id;
      struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n88 = hxc_l_campaignLevel;
      hxc_l_gc_roots[88] = (const void *)hxc_l_tmp_load_result_n88;
      if (hxc_l_tmp_load_result_n88 == NULL)
      {
        abort();
      }
      hxc_string hxc_l_tmp_class_field_load_result_n89 = (*hxc_l_tmp_load_result_n88).hxc_id;
      bool hxc_l_tmp_string_equality_result_n41 = hxc_l_tmp_class_field_load_result_n87.data == NULL || hxc_l_tmp_class_field_load_result_n89.data == NULL ? hxc_l_tmp_class_field_load_result_n87.data == hxc_l_tmp_class_field_load_result_n89.data : hxc_l_tmp_class_field_load_result_n87.byte_length == hxc_l_tmp_class_field_load_result_n89.byte_length && (hxc_l_tmp_class_field_load_result_n87.byte_length == 0 || memcmp(hxc_l_tmp_class_field_load_result_n87.data, hxc_l_tmp_class_field_load_result_n89.data, hxc_l_tmp_class_field_load_result_n87.byte_length) == 0);
      if (hxc_l_tmp_string_equality_result_n41)
      {
        hxc_l_selectedCampaignLevelIndex = hxc_l_index_ha6ec994b9180;
      }
    }
  }
  struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_load_result_n93 = hxc_l_activeLevel;
  hxc_l_gc_roots[75] = (const void *)hxc_l_tmp_load_result_n93;
  if (hxc_l_tmp_load_result_n93 == NULL)
  {
    abort();
  }
  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_class_field_load_result_n94 = (*hxc_l_tmp_load_result_n93).hxc_activeView;
  hxc_l_gc_roots[76] = (const void *)hxc_l_tmp_class_field_load_result_n94;
  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_initialLevel = hxc_l_tmp_class_field_load_result_n94;
  hxc_l_gc_roots[77] = (const void *)hxc_l_activeLevel;
  struct hxc_caxecraft_content_ActiveContent *hxc_l_tmp_class_field_load_result_n96 = (*hxc_l_activeLevel).hxc_content;
  hxc_l_gc_roots[78] = (const void *)hxc_l_tmp_class_field_load_result_n96;
  if (hxc_l_tmp_class_field_load_result_n96 == NULL)
  {
    abort();
  }
  struct hxc_caxecraft_content_LoadedContentGeneration *hxc_l_tmp_class_field_load_result_n97 = (*hxc_l_tmp_class_field_load_result_n96).hxc_active;
  hxc_l_gc_roots[79] = (const void *)hxc_l_tmp_class_field_load_result_n97;
  if (hxc_l_tmp_class_field_load_result_n97 == NULL)
  {
    abort();
  }
  struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_class_field_load_result_n98 = (*hxc_l_tmp_class_field_load_result_n97).hxc_ownedSession;
  hxc_l_gc_roots[80] = (const void *)hxc_l_tmp_class_field_load_result_n98;
  struct hxc_caxecraft_domain_GameSession *hxc_l_initialSession = hxc_l_tmp_class_field_load_result_n98;
  struct hxc_caxecraft_content_RuntimeLevelCandidate *hxc_l_tmp_load_result_n99 = hxc_l_loadedCandidate;
  hxc_l_gc_roots[81] = (const void *)hxc_l_tmp_load_result_n99;
  if (hxc_l_tmp_load_result_n99 == NULL)
  {
    abort();
  }
  struct hxc_caxecraft_content_RuntimeLevelReceipt hxc_l_tmp_instance_call_result_n100 = hxc_caxecraft_content_RuntimeLevelCandidate_receipt(hxc_l_tmp_load_result_n99);
  hxc_l_receipt = hxc_l_tmp_instance_call_result_n100;
  if (hxc_io_println((hxc_string){ (const uint8_t *)"caxecraft: content-source=runtime-package", 41, true, NULL }) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_string_concat_result_n102 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
  if (hxc_string_concat_ref((hxc_string){ (const uint8_t *)"caxecraft: content-path=", 24, true, NULL }, hxc_l_receipt.hxc_logicalPath, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n102) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_tmp_sys_println_string_argument_owner_n45 = hxc_l_tmp_string_concat_result_n102;
  if (hxc_io_println(hxc_l_tmp_sys_println_string_argument_owner_n45) != HXC_STATUS_OK)
  {
    if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n45) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_record_f6127605_destroy(&hxc_l_receipt);
    if (hxc_string_release(&hxc_l_levelLabel) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_enum_4b68fff2_destroy(&hxc_l_g_hd92ee3760305);
    if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_optional_0b09f110_destroy(&hxc_l_activeEditorTestPlay);
    hxc_record_f6127605_destroy(&hxc_l_tmp_record_field_logicalPath_receiver_owner_n15);
    hxc_enum_fcb4401b_destroy(&hxc_l_g_h14daa0fd57c5);
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    abort();
  }
  if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n45) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_std_string_int_result_n105 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
  if (hxc_string_from_int32(hxc_l_receipt.hxc_inputHash, hxc_default_allocator(), &hxc_l_tmp_std_string_int_result_n105) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_tmp_string_concat_right_owner_n46 = hxc_l_tmp_std_string_int_result_n105;
  hxc_string hxc_l_tmp_string_concat_result_n107 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
  if (hxc_string_concat_ref((hxc_string){ (const uint8_t *)"caxecraft: content-input-hash=", 30, true, NULL }, hxc_l_tmp_string_concat_right_owner_n46, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n107) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_tmp_sys_println_string_argument_owner_n47 = hxc_l_tmp_string_concat_result_n107;
  if (hxc_io_println(hxc_l_tmp_sys_println_string_argument_owner_n47) != HXC_STATUS_OK)
  {
    if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n47) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n46) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_record_f6127605_destroy(&hxc_l_receipt);
    if (hxc_string_release(&hxc_l_levelLabel) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_enum_4b68fff2_destroy(&hxc_l_g_hd92ee3760305);
    if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_optional_0b09f110_destroy(&hxc_l_activeEditorTestPlay);
    hxc_record_f6127605_destroy(&hxc_l_tmp_record_field_logicalPath_receiver_owner_n15);
    hxc_enum_fcb4401b_destroy(&hxc_l_g_h14daa0fd57c5);
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    abort();
  }
  if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n47) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n46) != HXC_STATUS_OK)
  {
    abort();
  }
  struct hxc_caxecraft_content_RuntimeContentGeneration *hxc_l_tmp_load_result_n109 = hxc_l_runtimeContent;
  hxc_l_gc_roots[82] = (const void *)hxc_l_tmp_load_result_n109;
  if (hxc_l_tmp_load_result_n109 == NULL)
  {
    abort();
  }
  struct hxc_caxecraft_content_RuntimeLevelCandidate *hxc_l_tmp_class_field_load_result_n110 = (*hxc_l_tmp_load_result_n109).hxc_loadedLevel;
  hxc_l_gc_roots[83] = (const void *)hxc_l_tmp_class_field_load_result_n110;
  if (hxc_l_tmp_class_field_load_result_n110 == NULL)
  {
    abort();
  }
  struct hxc_caxecraft_content_LoadedContentGeneration *hxc_l_tmp_class_field_load_result_n111 = (*hxc_l_tmp_class_field_load_result_n110).hxc_loadedGeneration;
  hxc_l_gc_roots[84] = (const void *)hxc_l_tmp_class_field_load_result_n111;
  if (hxc_l_tmp_class_field_load_result_n111 == NULL)
  {
    abort();
  }
  int32_t hxc_l_tmp_class_field_load_result_n112 = (*hxc_l_tmp_class_field_load_result_n111).hxc_generationIdValue;
  hxc_string hxc_l_tmp_std_string_int_result_n113 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
  if (hxc_string_from_int32(hxc_l_tmp_class_field_load_result_n112, hxc_default_allocator(), &hxc_l_tmp_std_string_int_result_n113) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_tmp_string_concat_right_owner_n48 = hxc_l_tmp_std_string_int_result_n113;
  hxc_string hxc_l_tmp_string_concat_result_n115 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
  if (hxc_string_concat_ref((hxc_string){ (const uint8_t *)"caxecraft: content-generation=", 30, true, NULL }, hxc_l_tmp_string_concat_right_owner_n48, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n115) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_tmp_sys_println_string_argument_owner_n49 = hxc_l_tmp_string_concat_result_n115;
  if (hxc_io_println(hxc_l_tmp_sys_println_string_argument_owner_n49) != HXC_STATUS_OK)
  {
    if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n49) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n48) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_record_f6127605_destroy(&hxc_l_receipt);
    if (hxc_string_release(&hxc_l_levelLabel) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_enum_4b68fff2_destroy(&hxc_l_g_hd92ee3760305);
    if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_optional_0b09f110_destroy(&hxc_l_activeEditorTestPlay);
    hxc_record_f6127605_destroy(&hxc_l_tmp_record_field_logicalPath_receiver_owner_n15);
    hxc_enum_fcb4401b_destroy(&hxc_l_g_h14daa0fd57c5);
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    abort();
  }
  if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n49) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n48) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_windowFlags = hxc_i32_bit_or(64, 4);
  hxc_l_windowFlags = hxc_i32_bit_or(hxc_l_windowFlags, 8192);
  SetConfigFlags((uint32_t)hxc_l_windowFlags);
  InitWindow((int32_t)1280, (int32_t)720, "Caxecraft \342\200\224 Haxe shaped into careful C");
  bool hxc_l_tmp_native_call_result_n119 = IsWindowReady();
  if (!hxc_l_tmp_native_call_result_n119)
  {
    hxc_record_f6127605_destroy(&hxc_l_receipt);
    if (hxc_string_release(&hxc_l_levelLabel) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_enum_4b68fff2_destroy(&hxc_l_g_hd92ee3760305);
    if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_optional_0b09f110_destroy(&hxc_l_activeEditorTestPlay);
    hxc_record_f6127605_destroy(&hxc_l_tmp_record_field_logicalPath_receiver_owner_n15);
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
  hxc_string hxc_l_tmp_cstring_ref_constant_owner_n52 = (hxc_string){ (const uint8_t *)"assets/showcase/title-panorama.png", 34, true, NULL };
  hxc_borrowed_cstring hxc_l_tmp_string_borrow_cstring_result_n121 = HXC_BORROWED_CSTRING_INITIALIZER;
  if (hxc_string_borrow_cstring(&hxc_l_tmp_cstring_ref_constant_owner_n52, &hxc_l_tmp_string_borrow_cstring_result_n121) != HXC_STATUS_OK)
  {
    abort();
  }
  struct Texture hxc_l_tmp_native_call_result_n122 = LoadTexture(hxc_l_tmp_string_borrow_cstring_result_n121.data);
  struct Texture hxc_l_titleTexture = hxc_l_tmp_native_call_result_n122;
  bool hxc_l_tmp_native_call_result_n124 = IsTextureValid(hxc_l_titleTexture);
  bool hxc_l_titleTextureReady = hxc_l_tmp_native_call_result_n124;
  hxc_string hxc_l_tmp_cstring_ref_constant_owner_n55 = (hxc_string){ (const uint8_t *)"assets/branding/caxecraft-wordmark.png", 38, true, NULL };
  hxc_borrowed_cstring hxc_l_tmp_string_borrow_cstring_result_n126 = HXC_BORROWED_CSTRING_INITIALIZER;
  if (hxc_string_borrow_cstring(&hxc_l_tmp_cstring_ref_constant_owner_n55, &hxc_l_tmp_string_borrow_cstring_result_n126) != HXC_STATUS_OK)
  {
    abort();
  }
  struct Texture hxc_l_tmp_native_call_result_n127 = LoadTexture(hxc_l_tmp_string_borrow_cstring_result_n126.data);
  struct Texture hxc_l_wordmarkTexture = hxc_l_tmp_native_call_result_n127;
  bool hxc_l_tmp_native_call_result_n129 = IsTextureValid(hxc_l_wordmarkTexture);
  bool hxc_l_wordmarkTextureReady = hxc_l_tmp_native_call_result_n129;
  hxc_string hxc_l_tmp_cstring_ref_constant_owner_n58 = (hxc_string){ (const uint8_t *)"assets/atlases/hud.png", 22, true, NULL };
  hxc_borrowed_cstring hxc_l_tmp_string_borrow_cstring_result_n131 = HXC_BORROWED_CSTRING_INITIALIZER;
  if (hxc_string_borrow_cstring(&hxc_l_tmp_cstring_ref_constant_owner_n58, &hxc_l_tmp_string_borrow_cstring_result_n131) != HXC_STATUS_OK)
  {
    abort();
  }
  struct Texture hxc_l_tmp_native_call_result_n132 = LoadTexture(hxc_l_tmp_string_borrow_cstring_result_n131.data);
  struct Texture hxc_l_hudTexture = hxc_l_tmp_native_call_result_n132;
  bool hxc_l_tmp_native_call_result_n134 = IsTextureValid(hxc_l_hudTexture);
  bool hxc_l_hudTextureReady = hxc_l_tmp_native_call_result_n134;
  hxc_string hxc_l_tmp_cstring_ref_constant_owner_n61 = (hxc_string){ (const uint8_t *)"assets/atlases/items.png", 24, true, NULL };
  hxc_borrowed_cstring hxc_l_tmp_string_borrow_cstring_result_n136 = HXC_BORROWED_CSTRING_INITIALIZER;
  if (hxc_string_borrow_cstring(&hxc_l_tmp_cstring_ref_constant_owner_n61, &hxc_l_tmp_string_borrow_cstring_result_n136) != HXC_STATUS_OK)
  {
    abort();
  }
  struct Texture hxc_l_tmp_native_call_result_n137 = LoadTexture(hxc_l_tmp_string_borrow_cstring_result_n136.data);
  struct Texture hxc_l_itemTexture = hxc_l_tmp_native_call_result_n137;
  bool hxc_l_tmp_native_call_result_n139 = IsTextureValid(hxc_l_itemTexture);
  bool hxc_l_itemTextureReady = hxc_l_tmp_native_call_result_n139;
  hxc_string hxc_l_tmp_cstring_ref_constant_owner_n64 = (hxc_string){ (const uint8_t *)"assets/atlases/adventure-items.png", 34, true, NULL };
  hxc_borrowed_cstring hxc_l_tmp_string_borrow_cstring_result_n141 = HXC_BORROWED_CSTRING_INITIALIZER;
  if (hxc_string_borrow_cstring(&hxc_l_tmp_cstring_ref_constant_owner_n64, &hxc_l_tmp_string_borrow_cstring_result_n141) != HXC_STATUS_OK)
  {
    abort();
  }
  struct Texture hxc_l_tmp_native_call_result_n142 = LoadTexture(hxc_l_tmp_string_borrow_cstring_result_n141.data);
  struct Texture hxc_l_adventureItemTexture = hxc_l_tmp_native_call_result_n142;
  bool hxc_l_tmp_native_call_result_n144 = IsTextureValid(hxc_l_adventureItemTexture);
  bool hxc_l_adventureItemTextureReady = hxc_l_tmp_native_call_result_n144;
  hxc_string hxc_l_tmp_cstring_ref_constant_owner_n67 = (hxc_string){ (const uint8_t *)"assets/atlases/entities.png", 27, true, NULL };
  hxc_borrowed_cstring hxc_l_tmp_string_borrow_cstring_result_n146 = HXC_BORROWED_CSTRING_INITIALIZER;
  if (hxc_string_borrow_cstring(&hxc_l_tmp_cstring_ref_constant_owner_n67, &hxc_l_tmp_string_borrow_cstring_result_n146) != HXC_STATUS_OK)
  {
    abort();
  }
  struct Texture hxc_l_tmp_native_call_result_n147 = LoadTexture(hxc_l_tmp_string_borrow_cstring_result_n146.data);
  struct Texture hxc_l_entityTexture = hxc_l_tmp_native_call_result_n147;
  bool hxc_l_tmp_native_call_result_n149 = IsTextureValid(hxc_l_entityTexture);
  bool hxc_l_entityTextureReady = hxc_l_tmp_native_call_result_n149;
  struct Texture hxc_l_tmp_load_result_n150 = hxc_l_hudTexture;
  bool hxc_l_tmp_load_result_n151 = hxc_l_hudTextureReady;
  struct Texture hxc_l_tmp_load_result_n152 = hxc_l_itemTexture;
  bool hxc_l_tmp_load_result_n153 = hxc_l_itemTextureReady;
  struct Texture hxc_l_tmp_load_result_n154 = hxc_l_adventureItemTexture;
  bool hxc_l_tmp_load_result_n155 = hxc_l_adventureItemTextureReady;
  struct Texture hxc_l_tmp_load_result_n156 = hxc_l_entityTexture;
  struct hxc_caxecraft_app_HudResources hxc_l_hudResources = (struct hxc_caxecraft_app_HudResources){ .hxc_adventureItemTexture = hxc_l_tmp_load_result_n154, .hxc_adventureItemTextureReady = hxc_l_tmp_load_result_n155, .hxc_entityTexture = hxc_l_tmp_load_result_n156, .hxc_entityTextureReady = hxc_l_entityTextureReady, .hxc_hudTexture = hxc_l_tmp_load_result_n150, .hxc_hudTextureReady = hxc_l_tmp_load_result_n151, .hxc_itemTexture = hxc_l_tmp_load_result_n152, .hxc_itemTextureReady = hxc_l_tmp_load_result_n153 };
  hxc_string hxc_l_tmp_cstring_ref_constant_owner_n71 = (hxc_string){ (const uint8_t *)"assets/atlases/terrain.png", 26, true, NULL };
  hxc_borrowed_cstring hxc_l_tmp_string_borrow_cstring_result_n160 = HXC_BORROWED_CSTRING_INITIALIZER;
  if (hxc_string_borrow_cstring(&hxc_l_tmp_cstring_ref_constant_owner_n71, &hxc_l_tmp_string_borrow_cstring_result_n160) != HXC_STATUS_OK)
  {
    abort();
  }
  struct Texture hxc_l_tmp_native_call_result_n161 = LoadTexture(hxc_l_tmp_string_borrow_cstring_result_n160.data);
  struct Texture hxc_l_terrainTexture = hxc_l_tmp_native_call_result_n161;
  bool hxc_l_tmp_native_call_result_n163 = IsTextureValid(hxc_l_terrainTexture);
  bool hxc_l_terrainTextureReady = hxc_l_tmp_native_call_result_n163;
  hxc_string hxc_l_tmp_cstring_ref_constant_owner_n74 = (hxc_string){ (const uint8_t *)"assets/atlases/adventure-terrain.png", 36, true, NULL };
  hxc_borrowed_cstring hxc_l_tmp_string_borrow_cstring_result_n165 = HXC_BORROWED_CSTRING_INITIALIZER;
  if (hxc_string_borrow_cstring(&hxc_l_tmp_cstring_ref_constant_owner_n74, &hxc_l_tmp_string_borrow_cstring_result_n165) != HXC_STATUS_OK)
  {
    abort();
  }
  struct Texture hxc_l_tmp_native_call_result_n166 = LoadTexture(hxc_l_tmp_string_borrow_cstring_result_n165.data);
  struct Texture hxc_l_adventureTerrainTexture = hxc_l_tmp_native_call_result_n166;
  bool hxc_l_tmp_native_call_result_n168 = IsTextureValid(hxc_l_adventureTerrainTexture);
  bool hxc_l_adventureTerrainTextureReady = hxc_l_tmp_native_call_result_n168;
  struct hxc_caxecraft_app_RuntimeTextureAtlasCatalog *hxc_l_tmp_call_result_n169 = hxc_caxecraft_app_RuntimeTextureAtlasCatalog_load((hxc_string){ (const uint8_t *)"assets/caxecraft-runtime-assets.json", 36, true, NULL });
  hxc_l_gc_roots[89] = (const void *)hxc_l_tmp_call_result_n169;
  struct hxc_caxecraft_app_RuntimeTextureAtlasCatalog *hxc_l_loadedRuntimeTextures = hxc_l_tmp_call_result_n169;
  hxc_l_gc_roots[90] = (const void *)hxc_l_loadedRuntimeTextures;
  hxc_l_gc_roots[91] = (const void *)NULL;
  if (!(hxc_l_loadedRuntimeTextures == NULL))
  {
    hxc_l_gc_roots[92] = (const void *)hxc_l_loadedRuntimeTextures;
    struct hxc_caxecraft_app_RuntimeTextureAtlasCatalog *hxc_l_runtimeTextures = hxc_l_loadedRuntimeTextures;
    struct hxc_caxecraft_app_RuntimeVoxelModelCatalog *hxc_l_tmp_managed_class_result_n188 = NULL;
    if (hxc_gc_allocate(&hxc_program_gc, &hxc_caxecraft_app_RuntimeVoxelModelCatalog_descriptor, (void **)&hxc_l_tmp_managed_class_result_n188) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[93] = (const void *)hxc_l_tmp_managed_class_result_n188;
    hxc_compiler_constructor_caxecraft_app_RuntimeVoxelModelCatalog(hxc_l_tmp_managed_class_result_n188);
    hxc_l_gc_roots[94] = (const void *)hxc_l_tmp_managed_class_result_n188;
    struct hxc_caxecraft_app_RuntimeVoxelModelCatalog *hxc_l_runtimeModels = hxc_l_tmp_managed_class_result_n188;
    struct hxc_caxecraft_app_VoxelFrameAnimationPlayer hxc_l_tmp_object_storage_n80 = { 0 };
    struct hxc_caxecraft_app_VoxelFrameAnimationPlayer *hxc_l_tmp_class_object_address_n189 = &hxc_l_tmp_object_storage_n80;
    hxc_compiler_constructor_caxecraft_app_VoxelFrameAnimationPlayer(hxc_l_tmp_class_object_address_n189);
    struct hxc_caxecraft_app_VoxelFrameAnimationPlayer *hxc_l_modelAnimations = hxc_l_tmp_class_object_address_n189;
    double hxc_l_cameraWaterBlend = 0.0;
    enum hxc_caxecraft_domain_PlayerCameraMode hxc_l_cameraMode = hxc_caxecraft_domain_PlayerCameraMode_FirstPerson;
    bool hxc_l_debugHudVisible = false;
    struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n191 = hxc_l_contentRegistry;
    hxc_l_gc_roots[95] = (const void *)hxc_l_tmp_load_result_n191;
    if (hxc_l_tmp_load_result_n191 == NULL)
    {
      abort();
    }
    struct hxc_compiler_interface_dispatch_caxecraft_scenario_ScenarioContentRegistry_value hxc_l_tmp_interface_value_n192 = (struct hxc_compiler_interface_dispatch_caxecraft_scenario_ScenarioContentRegistry_value){ .object = hxc_l_tmp_load_result_n191, .table = &hxc_itable_compiler_interface_dispatch_caxecraft_content_RuntimeContentRegistry_itable_layout_caxecraf_hb3f384641e1a61bf };
    hxc_l_gc_roots[96] = (const void *)hxc_l_tmp_interface_value_n192.object;
    struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_call_result_n193 = hxc_caxecraft_gameplay_StarterKit_starterInventory(hxc_l_tmp_interface_value_n192);
    hxc_l_inventory = hxc_l_tmp_call_result_n193;
    struct hxc_optional_caxecraft_app_ConversationState hxc_l_conversation = (struct hxc_optional_caxecraft_app_ConversationState){ .hxc_has_value = false };
    hxc_l_activeDialogue = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_retain(hxc_l_activeDialogue) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_latestJournalId = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
    if (hxc_string_retain(hxc_l_latestJournalId) != HXC_STATUS_OK)
    {
      abort();
    }
    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n194 = hxc_l_initialLevel;
    hxc_l_gc_roots[97] = (const void *)hxc_l_tmp_load_result_n194;
    if (hxc_l_tmp_load_result_n194 == NULL)
    {
      abort();
    }
    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n195 = (*hxc_l_tmp_load_result_n194).hxc_levelPresentation;
    hxc_l_gc_roots[98] = (const void *)hxc_l_tmp_class_field_load_result_n195;
    if (hxc_l_tmp_class_field_load_result_n195 == NULL)
    {
      abort();
    }
    hxc_string hxc_l_tmp_class_field_load_result_n196 = (*hxc_l_tmp_class_field_load_result_n195).hxc_startingObjective;
    hxc_l_currentObjectiveId = hxc_l_tmp_class_field_load_result_n196;
    if (hxc_string_retain(hxc_l_currentObjectiveId) != HXC_STATUS_OK)
    {
      abort();
    }
    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n197 = hxc_l_initialSession;
    hxc_l_gc_roots[99] = (const void *)hxc_l_tmp_load_result_n197;
    hxc_l_gc_roots[100] = (const void *)hxc_l_initialLevel;
    struct hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget hxc_l_tmp_call_result_n199 = hxc_caxecraft_app_CaxecraftApp_nearestAvailableInteraction(hxc_l_tmp_load_result_n197, hxc_l_initialLevel);
    hxc_l_tmp_static_call_argument_0_owner_n90 = hxc_l_tmp_call_result_n199;
    enum hxc_caxecraft_app_InteractionPrompt hxc_l_tmp_call_result_n201 = hxc_caxecraft_app_CaxecraftApp_promptForAvailableInteraction(hxc_l_tmp_static_call_argument_0_owner_n90);
    enum hxc_caxecraft_app_InteractionPrompt hxc_l_availableInteractionPrompt = hxc_l_tmp_call_result_n201;
    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n202 = hxc_l_initialSession;
    hxc_l_gc_roots[101] = (const void *)hxc_l_tmp_load_result_n202;
    if (hxc_l_tmp_load_result_n202 == NULL)
    {
      abort();
    }
    struct hxc_array_ref *hxc_l_tmp_instance_call_result_n203 = hxc_caxecraft_domain_GameSession_actorControllerStateSnapshots(hxc_l_tmp_load_result_n202);
    hxc_l_initialActorPhases = hxc_l_tmp_instance_call_result_n203;
    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n204 = hxc_l_initialSession;
    hxc_l_gc_roots[102] = (const void *)hxc_l_tmp_load_result_n204;
    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n205 = hxc_l_initialLevel;
    hxc_l_gc_roots[103] = (const void *)hxc_l_tmp_load_result_n205;
    struct hxc_array_ref *hxc_l_tmp_call_result_n207 = hxc_caxecraft_app_EnemyRoster_observeEnemies(hxc_l_tmp_load_result_n204, hxc_l_tmp_load_result_n205, hxc_l_initialActorPhases);
    hxc_l_initialEnemies = hxc_l_tmp_call_result_n207;
    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n208 = hxc_l_initialSession;
    hxc_l_gc_roots[104] = (const void *)hxc_l_tmp_load_result_n208;
    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n209 = hxc_l_initialLevel;
    hxc_l_gc_roots[105] = (const void *)hxc_l_tmp_load_result_n209;
    bool hxc_l_tmp_call_result_n211 = hxc_caxecraft_app_CaxecraftApp_dialogueActorsAreValid(hxc_l_tmp_load_result_n208, hxc_l_tmp_load_result_n209, hxc_l_initialActorPhases);
    bool hxc_l_tmp_short_circuit_result_n93 = !hxc_l_tmp_call_result_n211;
    if (!!hxc_l_tmp_call_result_n211)
    {
      bool hxc_l_tmp_array_reference_equality_result_n94 = hxc_l_initialEnemies == NULL;
      hxc_l_tmp_short_circuit_result_n93 = hxc_l_tmp_array_reference_equality_result_n94;
    }
    if (hxc_l_tmp_short_circuit_result_n93)
    {
      if (hxc_array_ref_release(hxc_l_initialEnemies) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_ref_release(hxc_l_initialActorPhases) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_enum_2c0e695d_destroy(&hxc_l_tmp_static_call_argument_0_owner_n90);
      if (hxc_string_release(&hxc_l_currentObjectiveId) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_latestJournalId) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_activeDialogue) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_record_87f21908_destroy(&hxc_l_inventory);
      if (hxc_array_ref_release(hxc_l_tmp_object_storage_n80.hxc_stateStartTicks) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_ref_release(hxc_l_tmp_object_storage_n80.hxc_stateIds) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_ref_release(hxc_l_tmp_object_storage_n80.hxc_objectIds) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_record_f6127605_destroy(&hxc_l_receipt);
      if (hxc_string_release(&hxc_l_levelLabel) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_enum_4b68fff2_destroy(&hxc_l_g_hd92ee3760305);
      if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_optional_0b09f110_destroy(&hxc_l_activeEditorTestPlay);
      hxc_record_f6127605_destroy(&hxc_l_tmp_record_field_logicalPath_receiver_owner_n15);
      hxc_enum_fcb4401b_destroy(&hxc_l_g_h14daa0fd57c5);
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return;
    }
    hxc_l_enemies = hxc_l_initialEnemies;
    if (hxc_array_ref_retain(hxc_l_enemies) != HXC_STATUS_OK)
    {
      abort();
    }
    struct hxc_caxecraft_gameplay_SwordCombatState hxc_l_swordCombat = (struct hxc_caxecraft_gameplay_SwordCombatState){ .hxc_cooldownTicks = 0 };
    struct hxc_array_ref *hxc_l_tmp_array_create_result_n217 = NULL;
    if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(struct hxc_caxecraft_gameplay_ItemDropState), _Alignof(struct hxc_caxecraft_gameplay_ItemDropState), NULL, hxc_array_7ef113d8_element_copy, hxc_array_7ef113d8_element_assign, hxc_array_7ef113d8_element_destroy }, &hxc_l_tmp_array_create_result_n217) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_itemDrops = hxc_l_tmp_array_create_result_n217;
    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n218 = hxc_l_initialSession;
    hxc_l_gc_roots[106] = (const void *)hxc_l_tmp_load_result_n218;
    if (hxc_l_tmp_load_result_n218 == NULL)
    {
      abort();
    }
    struct hxc_caxecraft_domain_GameView hxc_l_tmp_instance_call_result_n219 = hxc_caxecraft_domain_GameSession_view(hxc_l_tmp_load_result_n218);
    hxc_l_tmp_static_call_argument_0_owner_n99 = hxc_l_tmp_instance_call_result_n219;
    struct hxc_caxecraft_domain_GameView hxc_l_tmp_static_call_argument_0_borrow_result_n220 = hxc_l_tmp_static_call_argument_0_owner_n99;
    struct hxc_array_ref *hxc_l_tmp_load_result_n221 = hxc_l_itemDrops;
    struct hxc_caxecraft_domain_LevelStart hxc_l_tmp_call_result_n223 = hxc_caxecraft_domain_PlayerBelongings_levelStart(hxc_l_tmp_static_call_argument_0_borrow_result_n220, hxc_l_tmp_load_result_n221, hxc_l_inventory);
    hxc_l_presentStart = hxc_l_tmp_call_result_n223;
    hxc_l_adventureStart = hxc_l_presentStart;
    if (hxc_record_c4001759_retain(&hxc_l_adventureStart) != HXC_STATUS_OK)
    {
      abort();
    }
    bool hxc_l_hasCreativeBuilding = false;
    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n225 = hxc_l_initialLevel;
    hxc_l_gc_roots[107] = (const void *)hxc_l_tmp_load_result_n225;
    if (hxc_l_tmp_load_result_n225 == NULL)
    {
      abort();
    }
    struct hxc_caxecraft_scenario_ScenarioTransform hxc_l_tmp_class_field_load_result_n226 = (*hxc_l_tmp_load_result_n225).hxc_playerSpawn;
    struct hxc_caxecraft_domain_CompanionPoint hxc_l_tmp_call_result_n227 = hxc_caxecraft_app_SpawnCameraHeading_headingForSpawn(hxc_l_tmp_class_field_load_result_n226);
    struct hxc_caxecraft_domain_CompanionPoint hxc_l_initialHeading = hxc_l_tmp_call_result_n227;
    double hxc_l_lookX = hxc_l_initialHeading.hxc_x;
    double hxc_l_lookY = hxc_l_initialHeading.hxc_y;
    double hxc_l_lookZ = hxc_l_initialHeading.hxc_z;
    double hxc_l_accumulator = 0.0;
    hxc_l_gc_roots[108] = (const void *)hxc_l_initialSession;
    struct hxc_caxecraft_domain_GameView hxc_l_tmp_instance_call_result_n232 = hxc_caxecraft_domain_GameSession_view(hxc_l_initialSession);
    hxc_l_initialPresentation = hxc_l_tmp_instance_call_result_n232;
    if (!hxc_l_initialPresentation.hxc_valid)
    {
      hxc_record_afcab840_destroy(&hxc_l_initialPresentation);
      hxc_record_c4001759_destroy(&hxc_l_adventureStart);
      hxc_record_c4001759_destroy(&hxc_l_presentStart);
      hxc_record_afcab840_destroy(&hxc_l_tmp_static_call_argument_0_owner_n99);
      if (hxc_array_ref_release(hxc_l_itemDrops) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_ref_release(hxc_l_enemies) != HXC_STATUS_OK)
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
      hxc_enum_2c0e695d_destroy(&hxc_l_tmp_static_call_argument_0_owner_n90);
      if (hxc_string_release(&hxc_l_currentObjectiveId) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_latestJournalId) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_activeDialogue) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_record_87f21908_destroy(&hxc_l_inventory);
      if (hxc_array_ref_release(hxc_l_tmp_object_storage_n80.hxc_stateStartTicks) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_ref_release(hxc_l_tmp_object_storage_n80.hxc_stateIds) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_ref_release(hxc_l_tmp_object_storage_n80.hxc_objectIds) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_record_f6127605_destroy(&hxc_l_receipt);
      if (hxc_string_release(&hxc_l_levelLabel) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_enum_4b68fff2_destroy(&hxc_l_g_hd92ee3760305);
      if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_optional_0b09f110_destroy(&hxc_l_activeEditorTestPlay);
      hxc_record_f6127605_destroy(&hxc_l_tmp_record_field_logicalPath_receiver_owner_n15);
      hxc_enum_fcb4401b_destroy(&hxc_l_g_h14daa0fd57c5);
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return;
    }
    struct hxc_caxecraft_app_MotionHistory hxc_l_tmp_call_result_n235 = hxc_caxecraft_app_MotionInterpolation_start(hxc_l_initialPresentation.hxc_localPlayer.hxc_body);
    struct hxc_caxecraft_app_MotionHistory hxc_l_motionHistory = hxc_l_tmp_call_result_n235;
    hxc_l_gc_roots[109] = (const void *)NULL;
    struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_preparedPortal = NULL;
    hxc_l_gc_roots[110] = (const void *)hxc_l_campaign;
    struct hxc_caxecraft_content_CampaignManifest *hxc_l_initialCampaign = hxc_l_campaign;
    hxc_l_gc_roots[111] = (const void *)hxc_l_campaignLevel;
    struct hxc_caxecraft_content_CampaignLevel *hxc_l_initialCampaignLevel = hxc_l_campaignLevel;
    struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n238 = hxc_l_initialCampaign;
    hxc_l_gc_roots[112] = (const void *)hxc_l_tmp_load_result_n238;
    hxc_l_gc_roots[113] = (const void *)NULL;
    bool hxc_l_tmp_short_circuit_result_n112 = hxc_l_tmp_load_result_n238 != NULL;
    if (hxc_l_tmp_load_result_n238 != NULL)
    {
      hxc_l_gc_roots[114] = (const void *)hxc_l_initialCampaignLevel;
      hxc_l_gc_roots[115] = (const void *)NULL;
      hxc_l_tmp_short_circuit_result_n112 = hxc_l_initialCampaignLevel != NULL;
    }
    if (hxc_l_tmp_short_circuit_result_n112)
    {
      int32_t hxc_l_tmp_record_field_load_result_n241 = hxc_l_initialPresentation.hxc_localPlayer.hxc_id;
      int32_t hxc_l_tmp_record_field_load_result_n242 = hxc_l_initialPresentation.hxc_localPlayer.hxc_vitals.hxc_health;
      struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n243 = hxc_l_contentRegistry;
      hxc_l_gc_roots[116] = (const void *)hxc_l_tmp_load_result_n243;
      if (hxc_l_tmp_load_result_n243 == NULL)
      {
        abort();
      }
      struct hxc_caxecraft_domain_AquaticProfile hxc_l_tmp_instance_call_result_n244 = hxc_caxecraft_content_RuntimeContentRegistry_defaultAquaticProfile(hxc_l_tmp_load_result_n243);
      struct hxc_caxecraft_content_LevelPlayerOptions hxc_l_portalPlayer = (struct hxc_caxecraft_content_LevelPlayerOptions){ .hxc_aquaticProfile = hxc_l_tmp_instance_call_result_n244, .hxc_entityId = hxc_l_tmp_record_field_load_result_n241, .hxc_initialHealth = hxc_l_tmp_record_field_load_result_n242 };
      struct hxc_caxecraft_content_ContentPackageStore *hxc_l_tmp_load_result_n246 = hxc_l_contentStore;
      hxc_l_gc_roots[117] = (const void *)hxc_l_tmp_load_result_n246;
      struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n247 = hxc_l_initialCampaign;
      hxc_l_gc_roots[118] = (const void *)hxc_l_tmp_load_result_n247;
      struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n248 = hxc_l_initialCampaignLevel;
      hxc_l_gc_roots[119] = (const void *)hxc_l_tmp_load_result_n248;
      struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n249 = hxc_l_initialLevel;
      hxc_l_gc_roots[120] = (const void *)hxc_l_tmp_load_result_n249;
      struct hxc_caxecraft_content_ContentGenerationSequence *hxc_l_tmp_load_result_n250 = hxc_l_generationSequence;
      hxc_l_gc_roots[121] = (const void *)hxc_l_tmp_load_result_n250;
      if (hxc_l_tmp_load_result_n250 == NULL)
      {
        abort();
      }
      int32_t hxc_l_tmp_instance_call_result_n251 = hxc_caxecraft_content_ContentGenerationSequence_allocate(hxc_l_tmp_load_result_n250);
      struct hxc_caxecraft_content_LevelPlayerOptions hxc_l_tmp_load_result_n252 = hxc_l_portalPlayer;
      hxc_l_gc_roots[122] = (const void *)(struct hxc_caxecraft_app_CampaignPortalPreloadRequest){ .hxc_campaign = hxc_l_tmp_load_result_n247, .hxc_nextGeneration = hxc_l_tmp_instance_call_result_n251, .hxc_playerOptions = hxc_l_tmp_load_result_n252, .hxc_sourceLevel = hxc_l_tmp_load_result_n248, .hxc_sourceView = hxc_l_tmp_load_result_n249, .hxc_store = hxc_l_tmp_load_result_n246 }.hxc_campaign;
      hxc_l_gc_roots[123] = (const void *)(struct hxc_caxecraft_app_CampaignPortalPreloadRequest){ .hxc_campaign = hxc_l_tmp_load_result_n247, .hxc_nextGeneration = hxc_l_tmp_instance_call_result_n251, .hxc_playerOptions = hxc_l_tmp_load_result_n252, .hxc_sourceLevel = hxc_l_tmp_load_result_n248, .hxc_sourceView = hxc_l_tmp_load_result_n249, .hxc_store = hxc_l_tmp_load_result_n246 }.hxc_sourceLevel;
      hxc_l_gc_roots[124] = (const void *)(struct hxc_caxecraft_app_CampaignPortalPreloadRequest){ .hxc_campaign = hxc_l_tmp_load_result_n247, .hxc_nextGeneration = hxc_l_tmp_instance_call_result_n251, .hxc_playerOptions = hxc_l_tmp_load_result_n252, .hxc_sourceLevel = hxc_l_tmp_load_result_n248, .hxc_sourceView = hxc_l_tmp_load_result_n249, .hxc_store = hxc_l_tmp_load_result_n246 }.hxc_sourceView;
      hxc_l_gc_roots[125] = (const void *)(struct hxc_caxecraft_app_CampaignPortalPreloadRequest){ .hxc_campaign = hxc_l_tmp_load_result_n247, .hxc_nextGeneration = hxc_l_tmp_instance_call_result_n251, .hxc_playerOptions = hxc_l_tmp_load_result_n252, .hxc_sourceLevel = hxc_l_tmp_load_result_n248, .hxc_sourceView = hxc_l_tmp_load_result_n249, .hxc_store = hxc_l_tmp_load_result_n246 }.hxc_store;
      hxc_l_gc_roots[126] = (const void *)hxc_l_contentRegistry;
      struct hxc_compiler_interface_dispatch_caxecraft_scenario_ScenarioContentRegistry_value hxc_l_tmp_interface_value_n255 = (struct hxc_compiler_interface_dispatch_caxecraft_scenario_ScenarioContentRegistry_value){ .object = hxc_l_contentRegistry, .table = &hxc_itable_compiler_interface_dispatch_caxecraft_content_RuntimeContentRegistry_itable_layout_caxecraf_hb3f384641e1a61bf };
      hxc_l_gc_roots[127] = (const void *)hxc_l_tmp_interface_value_n255.object;
      hxc_l_gc_roots[128] = (const void *)hxc_l_contentRegistry;
      struct hxc_compiler_interface_dispatch_caxecraft_content_LevelContentResolver_value hxc_l_tmp_interface_value_n257 = (struct hxc_compiler_interface_dispatch_caxecraft_content_LevelContentResolver_value){ .object = hxc_l_contentRegistry, .table = &hxc_itable_compiler_interface_dispatch_caxecraft_content_RuntimeContentRegistry_itable_layout_caxecraf_h82ca4f24ca7a7b5a };
      hxc_l_gc_roots[129] = (const void *)hxc_l_tmp_interface_value_n257.object;
      struct hxc_caxecraft_app_CampaignPortalPreloadResult hxc_l_tmp_call_result_n258 = hxc_caxecraft_app_CampaignPortal_preloadCampaignPortal((struct hxc_caxecraft_app_CampaignPortalPreloadRequest){ .hxc_campaign = hxc_l_tmp_load_result_n247, .hxc_nextGeneration = hxc_l_tmp_instance_call_result_n251, .hxc_playerOptions = hxc_l_tmp_load_result_n252, .hxc_sourceLevel = hxc_l_tmp_load_result_n248, .hxc_sourceView = hxc_l_tmp_load_result_n249, .hxc_store = hxc_l_tmp_load_result_n246 }, hxc_l_tmp_interface_value_n255, hxc_l_tmp_interface_value_n257);
      hxc_l_gc_roots[130] = hxc_l_tmp_call_result_n258.hxc_tag == hxc_caxecraft_app_CampaignPortalPreloadResult_CampaignPortalReady ? (const void *)hxc_l_tmp_call_result_n258.hxc_payload.hxc_CampaignPortalReady.hxc_portal : NULL;
      hxc_l_g_h20d6048e709c = hxc_l_tmp_call_result_n258;
      hxc_l_gc_roots[131] = hxc_l_g_h20d6048e709c.hxc_tag == hxc_caxecraft_app_CampaignPortalPreloadResult_CampaignPortalReady ? (const void *)hxc_l_g_h20d6048e709c.hxc_payload.hxc_CampaignPortalReady.hxc_portal : NULL;
      switch (hxc_l_g_h20d6048e709c.hxc_tag) {
        case hxc_caxecraft_app_CampaignPortalPreloadResult_CampaignPortalNotDeclared:
          {
            break;
          }
        case hxc_caxecraft_app_CampaignPortalPreloadResult_CampaignPortalReady:
          {
            hxc_l_gc_roots[132] = hxc_l_g_h20d6048e709c.hxc_tag == hxc_caxecraft_app_CampaignPortalPreloadResult_CampaignPortalReady ? (const void *)hxc_l_g_h20d6048e709c.hxc_payload.hxc_CampaignPortalReady.hxc_portal : NULL;
            if (hxc_l_g_h20d6048e709c.hxc_tag != hxc_caxecraft_app_CampaignPortalPreloadResult_CampaignPortalReady)
            {
              abort();
            }
            struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_tmp_enum_payload_project_n261 = hxc_l_g_h20d6048e709c.hxc_payload.hxc_CampaignPortalReady.hxc_portal;
            hxc_l_gc_roots[133] = (const void *)hxc_l_tmp_enum_payload_project_n261;
            struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_portal_hda9058943127 = hxc_l_tmp_enum_payload_project_n261;
            hxc_l_gc_roots[134] = (const void *)hxc_l_portal_hda9058943127;
            hxc_l_preparedPortal = hxc_l_portal_hda9058943127;
            struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_tmp_load_result_n263 = hxc_l_portal_hda9058943127;
            hxc_l_gc_roots[135] = (const void *)hxc_l_tmp_load_result_n263;
            if (hxc_l_tmp_load_result_n263 == NULL)
            {
              abort();
            }
            struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_class_field_load_result_n264 = (*hxc_l_tmp_load_result_n263).hxc_destinationValue;
            hxc_l_gc_roots[136] = (const void *)hxc_l_tmp_class_field_load_result_n264;
            if (hxc_l_tmp_class_field_load_result_n264 == NULL)
            {
              abort();
            }
            hxc_string hxc_l_tmp_class_field_load_result_n265 = (*hxc_l_tmp_class_field_load_result_n264).hxc_id;
            hxc_string hxc_l_tmp_string_concat_result_n266 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
            if (hxc_string_concat_ref((hxc_string){ (const uint8_t *)"caxecraft: campaign-portal=", 27, true, NULL }, hxc_l_tmp_class_field_load_result_n265, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n266) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_tmp_sys_println_string_argument_owner_n116 = hxc_l_tmp_string_concat_result_n266;
            if (hxc_io_println(hxc_l_tmp_sys_println_string_argument_owner_n116) != HXC_STATUS_OK)
            {
              if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n116) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_enum_9b450cfc_destroy(&hxc_l_g_h20d6048e709c);
              hxc_record_afcab840_destroy(&hxc_l_initialPresentation);
              hxc_record_c4001759_destroy(&hxc_l_adventureStart);
              hxc_record_c4001759_destroy(&hxc_l_presentStart);
              hxc_record_afcab840_destroy(&hxc_l_tmp_static_call_argument_0_owner_n99);
              if (hxc_array_ref_release(hxc_l_itemDrops) != HXC_STATUS_OK)
              {
                abort();
              }
              if (hxc_array_ref_release(hxc_l_enemies) != HXC_STATUS_OK)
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
              hxc_enum_2c0e695d_destroy(&hxc_l_tmp_static_call_argument_0_owner_n90);
              if (hxc_string_release(&hxc_l_currentObjectiveId) != HXC_STATUS_OK)
              {
                abort();
              }
              if (hxc_string_release(&hxc_l_latestJournalId) != HXC_STATUS_OK)
              {
                abort();
              }
              if (hxc_string_release(&hxc_l_activeDialogue) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_record_87f21908_destroy(&hxc_l_inventory);
              if (hxc_array_ref_release(hxc_l_tmp_object_storage_n80.hxc_stateStartTicks) != HXC_STATUS_OK)
              {
                abort();
              }
              if (hxc_array_ref_release(hxc_l_tmp_object_storage_n80.hxc_stateIds) != HXC_STATUS_OK)
              {
                abort();
              }
              if (hxc_array_ref_release(hxc_l_tmp_object_storage_n80.hxc_objectIds) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_record_f6127605_destroy(&hxc_l_receipt);
              if (hxc_string_release(&hxc_l_levelLabel) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_enum_4b68fff2_destroy(&hxc_l_g_hd92ee3760305);
              if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_optional_0b09f110_destroy(&hxc_l_activeEditorTestPlay);
              hxc_record_f6127605_destroy(&hxc_l_tmp_record_field_logicalPath_receiver_owner_n15);
              hxc_enum_fcb4401b_destroy(&hxc_l_g_h14daa0fd57c5);
              if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
              {
                abort();
              }
              abort();
            }
            if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n116) != HXC_STATUS_OK)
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
      hxc_enum_9b450cfc_destroy(&hxc_l_g_h20d6048e709c);
    }
    bool hxc_l_jumpQueued = false;
    bool hxc_l_swordQueued = false;
    bool hxc_l_workQueued = false;
    int32_t hxc_l_selectedMode = 0;
    int32_t hxc_l_locale = 0;
    bool hxc_l_showInitialTitle = true;
    enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n269 = hxc_caxecraft_app_AppScreen_initialScreen(hxc_l_showInitialTitle);
    enum hxc_caxecraft_app_AppScreen hxc_l_screen = hxc_l_tmp_call_result_n269;
    bool hxc_l_tmp_call_result_n271 = hxc_caxecraft_app_AppScreen_capturesPointer(hxc_l_screen);
    if (hxc_l_tmp_call_result_n271)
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
    int32_t hxc_l_enemyAttackFrames = 0;
    int32_t hxc_l_pickupFrames = 0;
    int32_t hxc_l_pickupAmount = 0;
    int32_t hxc_l_inventoryFullFrames = 0;
    int32_t hxc_l_inventoryFullReason = 0;
    int32_t hxc_l_recoveryFeedback = 0;
    int32_t hxc_l_recoveryFeedbackFrames = 0;
    int32_t hxc_l_aquaticEquipmentFrames = 0;
    struct hxc_caxecraft_app_LevelProblemBoard hxc_l_tmp_object_storage_n140 = { 0 };
    struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_class_object_address_n272 = &hxc_l_tmp_object_storage_n140;
    hxc_compiler_constructor_caxecraft_app_LevelProblemBoard(hxc_l_tmp_class_object_address_n272);
    struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_levelProblems = hxc_l_tmp_class_object_address_n272;
    struct hxc_caxecraft_app_ShortSigns hxc_l_tmp_object_storage_n142 = { 0 };
    struct hxc_caxecraft_app_ShortSigns *hxc_l_tmp_class_object_address_n273 = &hxc_l_tmp_object_storage_n142;
    hxc_compiler_constructor_caxecraft_app_ShortSigns(hxc_l_tmp_class_object_address_n273);
    struct hxc_caxecraft_app_ShortSigns *hxc_l_shortSigns = hxc_l_tmp_class_object_address_n273;
    bool hxc_l_noticePanelIsBusy = false;
    struct hxc_caxecraft_audio_GameAudio *hxc_l_tmp_call_result_n274 = hxc_caxecraft_app_GameSound_openGameAudio();
    hxc_l_gc_roots[137] = (const void *)hxc_l_tmp_call_result_n274;
    struct hxc_caxecraft_audio_GameAudio *hxc_l_audio = hxc_l_tmp_call_result_n274;
    bool hxc_l_closeRequested = false;
    while (1)
    {
      if (!!hxc_l_quit)
      {
        break;
      }
      bool hxc_l_tmp_native_call_result_n276 = WindowShouldClose();
      if (hxc_l_tmp_native_call_result_n276)
      {
        hxc_l_closeRequested = true;
      }
      bool hxc_l_tmp_load_result_n277 = hxc_l_closeRequested;
      bool hxc_l_tmp_short_circuit_result_n146 = hxc_l_tmp_load_result_n277;
      if (hxc_l_tmp_load_result_n277)
      {
        hxc_l_tmp_short_circuit_result_n146 = hxc_l_screen != hxc_caxecraft_app_AppScreen_EditorTestPlay;
      }
      if (hxc_l_tmp_short_circuit_result_n146)
      {
        hxc_l_gc_roots[148] = (const void *)hxc_l_editorScreen;
        struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_openWorld = hxc_l_editorScreen;
        struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n282 = hxc_l_openWorld;
        hxc_l_gc_roots[149] = (const void *)hxc_l_tmp_load_result_n282;
        hxc_l_gc_roots[150] = (const void *)NULL;
        bool hxc_l_tmp_short_circuit_result_n148 = hxc_l_tmp_load_result_n282 == NULL;
        if (!(hxc_l_tmp_load_result_n282 == NULL))
        {
          bool hxc_l_tmp_call_result_n284 = hxc_caxecraft_app_AppScreen_showsEditor(hxc_l_screen);
          hxc_l_tmp_short_circuit_result_n148 = !hxc_l_tmp_call_result_n284;
        }
        bool hxc_l_tmp_short_circuit_load_result_n285 = hxc_l_tmp_short_circuit_result_n148;
        bool hxc_l_tmp_short_circuit_result_n149 = hxc_l_tmp_short_circuit_load_result_n285;
        if (!hxc_l_tmp_short_circuit_load_result_n285)
        {
          struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n286 = hxc_l_openWorld;
          hxc_l_gc_roots[151] = (const void *)hxc_l_tmp_load_result_n286;
          if (hxc_l_tmp_load_result_n286 == NULL)
          {
            abort();
          }
          bool hxc_l_tmp_instance_call_result_n287 = hxc_caxecraft_app_CaxecraftEditorScreen_mayCloseGame(hxc_l_tmp_load_result_n286);
          hxc_l_tmp_short_circuit_result_n149 = hxc_l_tmp_instance_call_result_n287;
        }
        if (hxc_l_tmp_short_circuit_result_n149)
        {
          break;
        }
        else
        {
          hxc_l_closeRequested = false;
        }
      }
      bool hxc_l_tmp_call_result_n290 = hxc_caxecraft_app_AppScreen_showsMyWorlds(hxc_l_screen);
      bool hxc_l_myWorldsAtFrameStart = hxc_l_tmp_call_result_n290;
      if (hxc_l_screen == hxc_caxecraft_app_AppScreen_EditorTestPlay)
      {
        hxc_l_gc_roots[152] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_runtime : NULL;
        hxc_l_gc_roots[153] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
        hxc_l_gc_roots[154] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
        hxc_l_gc_roots[155] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
        hxc_l_gc_roots[156] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
        hxc_l_run_h30b1a35c5dac = hxc_l_activeEditorTestPlay;
        if (hxc_optional_0b09f110_retain(&hxc_l_run_h30b1a35c5dac) != HXC_STATUS_OK)
        {
          abort();
        }
        struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_tmp_load_result_n294 = hxc_l_run_h30b1a35c5dac;
        hxc_l_gc_roots[157] = hxc_l_tmp_load_result_n294.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n294.hxc_value.hxc_runtime : NULL;
        hxc_l_gc_roots[158] = hxc_l_tmp_load_result_n294.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n294.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
        hxc_l_gc_roots[159] = hxc_l_tmp_load_result_n294.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n294.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
        hxc_l_gc_roots[160] = hxc_l_tmp_load_result_n294.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n294.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
        hxc_l_gc_roots[161] = hxc_l_tmp_load_result_n294.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n294.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
        bool hxc_l_tmp_short_circuit_result_n152 = !hxc_l_tmp_load_result_n294.hxc_has_value;
        if (!!hxc_l_tmp_load_result_n294.hxc_has_value)
        {
          struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_tmp_load_result_n295 = hxc_l_run_h30b1a35c5dac;
          hxc_l_gc_roots[167] = hxc_l_tmp_load_result_n295.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n295.hxc_value.hxc_runtime : NULL;
          hxc_l_gc_roots[168] = hxc_l_tmp_load_result_n295.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n295.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
          hxc_l_gc_roots[169] = hxc_l_tmp_load_result_n295.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n295.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
          hxc_l_gc_roots[170] = hxc_l_tmp_load_result_n295.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n295.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
          hxc_l_gc_roots[171] = hxc_l_tmp_load_result_n295.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n295.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
          if (!hxc_l_tmp_load_result_n295.hxc_has_value)
          {
            abort();
          }
          hxc_l_gc_roots[172] = (const void *)hxc_l_tmp_load_result_n295.hxc_value.hxc_runtime;
          hxc_l_gc_roots[173] = (const void *)hxc_l_tmp_load_result_n295.hxc_value.hxc_snapshot.hxc_campaignLevel;
          hxc_l_gc_roots[174] = (const void *)hxc_l_tmp_load_result_n295.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel;
          hxc_l_gc_roots[175] = (const void *)hxc_l_tmp_load_result_n295.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal;
          hxc_l_gc_roots[176] = (const void *)hxc_l_tmp_load_result_n295.hxc_value.hxc_snapshot.hxc_preparedPortal;
          struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_optional_record_field_project_n297 = hxc_l_tmp_load_result_n295.hxc_value.hxc_runtime;
          hxc_l_gc_roots[177] = (const void *)hxc_l_tmp_optional_record_field_project_n297;
          if (hxc_l_tmp_optional_record_field_project_n297 == NULL)
          {
            abort();
          }
          struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_class_field_load_result_n298 = (*hxc_l_tmp_optional_record_field_project_n297).hxc_active;
          hxc_l_gc_roots[178] = (const void *)hxc_l_tmp_class_field_load_result_n298;
          hxc_l_gc_roots[179] = (const void *)NULL;
          hxc_l_tmp_short_circuit_result_n152 = hxc_l_tmp_class_field_load_result_n298 == NULL;
        }
        if (hxc_l_tmp_short_circuit_result_n152)
        {
          if (hxc_io_println((hxc_string){ (const uint8_t *)"caxecraft: editor Test Play lost its disposable runtime", 55, true, NULL }) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_l_levelFault = true;
        }
        hxc_optional_0b09f110_destroy(&hxc_l_run_h30b1a35c5dac);
      }
      else
      {
        hxc_l_gc_roots[162] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_runtime : NULL;
        hxc_l_gc_roots[163] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
        hxc_l_gc_roots[164] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
        hxc_l_gc_roots[165] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
        hxc_l_gc_roots[166] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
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
      bool hxc_l_tmp_call_result_n303 = hxc_caxecraft_app_AppScreen_showsLoading(hxc_l_screen);
      bool hxc_l_loadingAtFrameStart = hxc_l_tmp_call_result_n303;
      hxc_l_gc_roots[180] = (const void *)hxc_l_activeLevel;
      struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_frameLevelOwner = hxc_l_activeLevel;
      if (hxc_l_screen == hxc_caxecraft_app_AppScreen_EditorTestPlay)
      {
        hxc_l_gc_roots[181] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_runtime : NULL;
        hxc_l_gc_roots[182] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
        hxc_l_gc_roots[183] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
        hxc_l_gc_roots[184] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
        hxc_l_gc_roots[185] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
        hxc_l_run_h3d2d0d748426 = hxc_l_activeEditorTestPlay;
        if (hxc_optional_0b09f110_retain(&hxc_l_run_h3d2d0d748426) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_gc_roots[186] = hxc_l_run_h3d2d0d748426.hxc_has_value ? (const void *)hxc_l_run_h3d2d0d748426.hxc_value.hxc_runtime : NULL;
        hxc_l_gc_roots[187] = hxc_l_run_h3d2d0d748426.hxc_has_value ? (const void *)hxc_l_run_h3d2d0d748426.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
        hxc_l_gc_roots[188] = hxc_l_run_h3d2d0d748426.hxc_has_value ? (const void *)hxc_l_run_h3d2d0d748426.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
        hxc_l_gc_roots[189] = hxc_l_run_h3d2d0d748426.hxc_has_value ? (const void *)hxc_l_run_h3d2d0d748426.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
        hxc_l_gc_roots[190] = hxc_l_run_h3d2d0d748426.hxc_has_value ? (const void *)hxc_l_run_h3d2d0d748426.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
        if (hxc_l_run_h3d2d0d748426.hxc_has_value)
        {
          struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_tmp_load_result_n309 = hxc_l_run_h3d2d0d748426;
          hxc_l_gc_roots[198] = hxc_l_tmp_load_result_n309.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n309.hxc_value.hxc_runtime : NULL;
          hxc_l_gc_roots[199] = hxc_l_tmp_load_result_n309.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n309.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
          hxc_l_gc_roots[200] = hxc_l_tmp_load_result_n309.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n309.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
          hxc_l_gc_roots[201] = hxc_l_tmp_load_result_n309.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n309.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
          hxc_l_gc_roots[202] = hxc_l_tmp_load_result_n309.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n309.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
          if (!hxc_l_tmp_load_result_n309.hxc_has_value)
          {
            abort();
          }
          hxc_l_gc_roots[203] = (const void *)hxc_l_tmp_load_result_n309.hxc_value.hxc_runtime;
          hxc_l_gc_roots[204] = (const void *)hxc_l_tmp_load_result_n309.hxc_value.hxc_snapshot.hxc_campaignLevel;
          hxc_l_gc_roots[205] = (const void *)hxc_l_tmp_load_result_n309.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel;
          hxc_l_gc_roots[206] = (const void *)hxc_l_tmp_load_result_n309.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal;
          hxc_l_gc_roots[207] = (const void *)hxc_l_tmp_load_result_n309.hxc_value.hxc_snapshot.hxc_preparedPortal;
          struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_optional_record_field_project_n311 = hxc_l_tmp_load_result_n309.hxc_value.hxc_runtime;
          hxc_l_gc_roots[208] = (const void *)hxc_l_tmp_optional_record_field_project_n311;
          if (hxc_l_tmp_optional_record_field_project_n311 == NULL)
          {
            abort();
          }
          struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_class_field_load_result_n312 = (*hxc_l_tmp_optional_record_field_project_n311).hxc_active;
          hxc_l_gc_roots[209] = (const void *)hxc_l_tmp_class_field_load_result_n312;
          struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_testLevel_h7a46bec91c3e = hxc_l_tmp_class_field_load_result_n312;
          hxc_l_gc_roots[210] = (const void *)hxc_l_testLevel_h7a46bec91c3e;
          hxc_l_gc_roots[211] = (const void *)NULL;
          if (hxc_l_testLevel_h7a46bec91c3e != NULL)
          {
            hxc_l_gc_roots[212] = (const void *)hxc_l_testLevel_h7a46bec91c3e;
            hxc_l_frameLevelOwner = hxc_l_testLevel_h7a46bec91c3e;
          }
        }
        hxc_optional_0b09f110_destroy(&hxc_l_run_h3d2d0d748426);
      }
      struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_load_result_n315 = hxc_l_frameLevelOwner;
      hxc_l_gc_roots[191] = (const void *)hxc_l_tmp_load_result_n315;
      if (hxc_l_tmp_load_result_n315 == NULL)
      {
        abort();
      }
      struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_class_field_load_result_n316 = (*hxc_l_tmp_load_result_n315).hxc_activeView;
      hxc_l_gc_roots[192] = (const void *)hxc_l_tmp_class_field_load_result_n316;
      struct hxc_caxecraft_app_PlayableLevelView *hxc_l_levelView_h16c29e5b8478 = hxc_l_tmp_class_field_load_result_n316;
      hxc_l_gc_roots[193] = (const void *)hxc_l_frameLevelOwner;
      struct hxc_caxecraft_content_ActiveContent *hxc_l_tmp_class_field_load_result_n318 = (*hxc_l_frameLevelOwner).hxc_content;
      hxc_l_gc_roots[194] = (const void *)hxc_l_tmp_class_field_load_result_n318;
      if (hxc_l_tmp_class_field_load_result_n318 == NULL)
      {
        abort();
      }
      struct hxc_caxecraft_content_LoadedContentGeneration *hxc_l_tmp_class_field_load_result_n319 = (*hxc_l_tmp_class_field_load_result_n318).hxc_active;
      hxc_l_gc_roots[195] = (const void *)hxc_l_tmp_class_field_load_result_n319;
      if (hxc_l_tmp_class_field_load_result_n319 == NULL)
      {
        abort();
      }
      struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_class_field_load_result_n320 = (*hxc_l_tmp_class_field_load_result_n319).hxc_ownedSession;
      hxc_l_gc_roots[196] = (const void *)hxc_l_tmp_class_field_load_result_n320;
      struct hxc_caxecraft_domain_GameSession *hxc_l_session = hxc_l_tmp_class_field_load_result_n320;
      struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n321 = hxc_l_session;
      hxc_l_gc_roots[197] = (const void *)hxc_l_tmp_load_result_n321;
      if (hxc_l_tmp_load_result_n321 == NULL)
      {
        abort();
      }
      struct hxc_caxecraft_domain_GameView hxc_l_tmp_instance_call_result_n322 = hxc_caxecraft_domain_GameSession_view(hxc_l_tmp_load_result_n321);
      hxc_l_initialView = hxc_l_tmp_instance_call_result_n322;
      if (!hxc_l_initialView.hxc_valid)
      {
        hxc_l_levelFault = true;
      }
      struct hxc_caxecraft_domain_Character hxc_l_character = hxc_l_initialView.hxc_localPlayer;
      bool hxc_l_recapturedThisFrame = false;
      bool hxc_l_resetMotionThisFrame = false;
      float hxc_l_tmp_native_call_result_n325 = GetFrameTime();
      double hxc_l_frameSeconds = (double)hxc_l_tmp_native_call_result_n325;
      if (hxc_l_frameSeconds > 0.25)
      {
        hxc_l_frameSeconds = 0.25;
      }
      struct hxc_caxecraft_audio_GameAudio *hxc_l_tmp_load_result_n327 = hxc_l_audio;
      hxc_l_gc_roots[213] = (const void *)hxc_l_tmp_load_result_n327;
      if (hxc_l_tmp_load_result_n327 == NULL)
      {
        abort();
      }
      hxc_caxecraft_audio_GameAudio_advance(hxc_l_tmp_load_result_n327, hxc_l_frameSeconds);
      bool hxc_l_tmp_native_call_result_n329 = IsWindowFocused();
      bool hxc_l_focused = hxc_l_tmp_native_call_result_n329;
      bool hxc_l_tmp_call_result_n331 = hxc_caxecraft_app_AppScreen_capturesPointer(hxc_l_screen);
      bool hxc_l_tmp_call_result_n333 = hxc_caxecraft_app_AppScreen_pausesSimulation(hxc_l_screen);
      bool hxc_l_tmp_load_result_n334 = hxc_l_focused;
      struct hxc_caxecraft_app_RaylibGameInputSample hxc_l_tmp_call_result_n336 = hxc_caxecraft_app_RaylibGameInput_sampleGameInput(hxc_l_tmp_call_result_n331, hxc_l_tmp_call_result_n333, hxc_l_tmp_load_result_n334, hxc_l_frameSeconds);
      struct hxc_caxecraft_app_RaylibGameInputSample hxc_l_realInput = hxc_l_tmp_call_result_n336;
      struct hxc_caxecraft_pilot_GameInputFrame hxc_l_frameInput = hxc_l_realInput.hxc_frame;
      int32_t hxc_l_promptDevice = hxc_l_realInput.hxc_promptDevice;
      enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n339 = hxc_l_screen;
      bool hxc_l_tmp_load_result_n340 = hxc_l_focused;
      bool hxc_l_tmp_native_call_result_n341 = IsKeyPressed((int32_t)77);
      bool hxc_l_tmp_call_result_n342 = hxc_caxecraft_app_AppScreen_togglesSound(hxc_l_tmp_load_result_n339, hxc_l_tmp_load_result_n340, hxc_l_tmp_native_call_result_n341);
      if (hxc_l_tmp_call_result_n342)
      {
        struct hxc_caxecraft_audio_GameAudio *hxc_l_tmp_load_result_n343 = hxc_l_audio;
        hxc_l_gc_roots[214] = (const void *)hxc_l_tmp_load_result_n343;
        if (hxc_l_tmp_load_result_n343 == NULL)
        {
          abort();
        }
        hxc_caxecraft_audio_GameAudio_toggle(hxc_l_tmp_load_result_n343);
        hxc_l_gc_roots[215] = (const void *)hxc_l_audio;
        hxc_caxecraft_audio_GameAudio_play(hxc_l_audio, (hxc_string){ (const uint8_t *)"menu", 4, true, NULL });
        enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n345 = hxc_l_screen;
        int32_t hxc_l_tmp_record_field_load_result_n346 = hxc_l_character.hxc_vitals.hxc_health;
        bool hxc_l_tmp_call_result_n348 = hxc_caxecraft_app_LevelProblem_stoppedSignIsVisible(hxc_l_tmp_load_result_n345, hxc_l_tmp_record_field_load_result_n346 <= 0, hxc_l_conversation.hxc_has_value);
        if (hxc_l_tmp_call_result_n348)
        {
          struct hxc_caxecraft_app_ShortSigns *hxc_l_tmp_load_result_n349 = hxc_l_shortSigns;
          if (hxc_l_tmp_load_result_n349 == NULL)
          {
            abort();
          }
          struct hxc_caxecraft_audio_GameAudio *hxc_l_tmp_load_result_n350 = hxc_l_audio;
          hxc_l_gc_roots[216] = (const void *)hxc_l_tmp_load_result_n350;
          if (hxc_l_tmp_load_result_n350 == NULL)
          {
            abort();
          }
          enum hxc_caxecraft_audio_SoundStatus hxc_l_tmp_instance_call_result_n351 = hxc_caxecraft_audio_GameAudio_status(hxc_l_tmp_load_result_n350);
          hxc_caxecraft_app_ShortSigns_soundChanged(hxc_l_tmp_load_result_n349, hxc_l_tmp_instance_call_result_n351);
        }
      }
      bool hxc_l_tmp_call_result_n352 = hxc_caxecraft_app_RaylibGameInput_debugHudTogglePressed();
      if (hxc_l_tmp_call_result_n352)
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
      bool hxc_l_tmp_record_field_load_result_n366 = hxc_l_frameInput.hxc_quitPressed;
      bool hxc_l_tmp_short_circuit_result_n181 = hxc_l_tmp_record_field_load_result_n366;
      if (hxc_l_tmp_record_field_load_result_n366)
      {
        bool hxc_l_tmp_call_result_n368 = hxc_caxecraft_app_AppScreen_quitKeyCloses(hxc_l_screen);
        hxc_l_tmp_short_circuit_result_n181 = hxc_l_tmp_call_result_n368;
      }
      bool hxc_l_quitPressed = hxc_l_tmp_short_circuit_result_n181;
      int32_t hxc_l_hotbarSelection = hxc_l_frameInput.hxc_hotbarSelection;
      int32_t hxc_l_hotbarCycle = hxc_l_frameInput.hxc_hotbarCycle;
      bool hxc_l_menuNextPressed = hxc_l_frameInput.hxc_menuNextPressed;
      bool hxc_l_menuConfirmPressed = hxc_l_frameInput.hxc_menuConfirmPressed;
      bool hxc_l_tmp_native_call_result_n374 = IsKeyPressed((int32_t)76);
      bool hxc_l_languagePressed = hxc_l_tmp_native_call_result_n374;
      bool hxc_l_descendHeld = hxc_l_frameInput.hxc_descendHeld;
      bool hxc_l_tmp_call_result_n377 = hxc_caxecraft_app_AppScreen_capturesPointer(hxc_l_screen);
      bool hxc_l_tmp_call_result_n378 = hxc_caxecraft_app_RaylibGameInput_cameraTogglePressed(hxc_l_tmp_call_result_n377);
      bool hxc_l_cameraTogglePressed = hxc_l_tmp_call_result_n378;
      bool hxc_l_tmp_load_result_n379 = hxc_l_focused;
      bool hxc_l_tmp_short_circuit_result_n190 = hxc_l_tmp_load_result_n379;
      if (hxc_l_tmp_load_result_n379)
      {
        bool hxc_l_tmp_call_result_n380 = hxc_caxecraft_app_RaylibGameInput_leaveLevelPressed();
        hxc_l_tmp_short_circuit_result_n190 = hxc_l_tmp_call_result_n380;
      }
      bool hxc_l_leaveLevelPressed = hxc_l_tmp_short_circuit_result_n190;
      bool hxc_l_defeated = hxc_l_character.hxc_vitals.hxc_health <= 0;
      struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n383 = hxc_l_levelProblems;
      if (hxc_l_tmp_load_result_n383 == NULL)
      {
        abort();
      }
      double hxc_l_tmp_load_result_n384 = hxc_l_frameSeconds;
      enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n385 = hxc_l_screen;
      bool hxc_l_tmp_load_result_n386 = hxc_l_defeated;
      bool hxc_l_tmp_call_result_n388 = hxc_caxecraft_app_LevelProblem_levelProblemIsVisible(hxc_l_tmp_load_result_n385, hxc_l_tmp_load_result_n386, hxc_l_conversation.hxc_has_value);
      hxc_caxecraft_app_LevelProblemBoard_advance(hxc_l_tmp_load_result_n383, hxc_l_tmp_load_result_n384, hxc_l_tmp_call_result_n388);
      struct hxc_caxecraft_app_ShortSigns *hxc_l_tmp_load_result_n389 = hxc_l_shortSigns;
      if (hxc_l_tmp_load_result_n389 == NULL)
      {
        abort();
      }
      struct hxc_caxecraft_app_ShortSigns *hxc_l_tmp_instance_call_receiver_n192 = hxc_l_tmp_load_result_n389;
      double hxc_l_tmp_instance_call_argument_0_n193 = hxc_l_frameSeconds;
      int32_t hxc_l_tmp_load_result_n391 = hxc_l_enemyAttackFrames;
      bool hxc_l_tmp_short_circuit_result_n194 = hxc_l_tmp_load_result_n391 == 0;
      if (hxc_l_tmp_load_result_n391 == 0)
      {
        enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n392 = hxc_l_screen;
        bool hxc_l_tmp_load_result_n393 = hxc_l_defeated;
        bool hxc_l_tmp_call_result_n395 = hxc_caxecraft_app_LevelProblem_stoppedSignIsVisible(hxc_l_tmp_load_result_n392, hxc_l_tmp_load_result_n393, hxc_l_conversation.hxc_has_value);
        hxc_l_tmp_short_circuit_result_n194 = hxc_l_tmp_call_result_n395;
      }
      bool hxc_l_tmp_short_circuit_load_result_n396 = hxc_l_tmp_short_circuit_result_n194;
      bool hxc_l_tmp_load_result_n397 = hxc_l_noticePanelIsBusy;
      struct hxc_caxecraft_app_ShortSigns *hxc_l_tmp_instance_call_receiver_load_result_n398 = hxc_l_tmp_instance_call_receiver_n192;
      double hxc_l_tmp_instance_call_argument_0_load_result_n399 = hxc_l_tmp_instance_call_argument_0_n193;
      if (hxc_l_tmp_instance_call_receiver_load_result_n398 == NULL)
      {
        abort();
      }
      hxc_caxecraft_app_ShortSigns_advance(hxc_l_tmp_instance_call_receiver_load_result_n398, hxc_l_tmp_instance_call_argument_0_load_result_n399, hxc_l_tmp_short_circuit_load_result_n396, hxc_l_tmp_load_result_n397);
      enum hxc_caxecraft_app_AppScreen hxc_l_tmp_static_call_argument_0_n195 = hxc_l_screen;
      bool hxc_l_tmp_static_call_argument_1_n196 = hxc_l_focused;
      bool hxc_l_tmp_load_result_n402 = hxc_l_pausePressed;
      bool hxc_l_tmp_short_circuit_result_n197 = hxc_l_tmp_load_result_n402;
      if (!hxc_l_tmp_load_result_n402)
      {
        hxc_l_tmp_short_circuit_result_n197 = hxc_l_closeRequested;
      }
      bool hxc_l_tmp_short_circuit_load_result_n404 = hxc_l_tmp_short_circuit_result_n197;
      bool hxc_l_tmp_short_circuit_result_n198 = hxc_l_tmp_short_circuit_load_result_n404;
      if (!hxc_l_tmp_short_circuit_load_result_n404)
      {
        hxc_l_tmp_short_circuit_result_n198 = hxc_l_levelFault;
      }
      bool hxc_l_tmp_short_circuit_load_result_n406 = hxc_l_tmp_short_circuit_result_n198;
      enum hxc_caxecraft_app_AppScreen hxc_l_tmp_static_call_argument_0_load_result_n407 = hxc_l_tmp_static_call_argument_0_n195;
      bool hxc_l_tmp_call_result_n409 = hxc_caxecraft_app_AppScreen_stopsEditorTestPlay(hxc_l_tmp_static_call_argument_0_load_result_n407, hxc_l_tmp_static_call_argument_1_n196, hxc_l_tmp_short_circuit_load_result_n406);
      if (!hxc_l_tmp_call_result_n409)
      {
        hxc_l_gc_roots[227] = (const void *)NULL;
        struct hxc_caxecraft_content_CampaignLevel *hxc_l_requestedCampaignLevel = NULL;
        hxc_l_gc_roots[228] = (const void *)NULL;
        struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_requestedCampaignPortal = NULL;
        if (hxc_l_screen == hxc_caxecraft_app_AppScreen_Playing)
        {
          hxc_l_gc_roots[283] = (const void *)hxc_l_pendingCampaignPortal;
          hxc_l_requestedCampaignPortal = hxc_l_pendingCampaignPortal;
          hxc_l_gc_roots[284] = (const void *)NULL;
          hxc_l_pendingCampaignPortal = NULL;
        }
        bool hxc_l_tmp_load_result_n493 = hxc_l_loadingAtFrameStart;
        bool hxc_l_tmp_short_circuit_result_n215 = hxc_l_tmp_load_result_n493;
        if (hxc_l_tmp_load_result_n493)
        {
          hxc_l_tmp_short_circuit_result_n215 = hxc_l_loadingFramePresented;
        }
        if (hxc_l_tmp_short_circuit_result_n215)
        {
          hxc_l_gc_roots[285] = (const void *)hxc_l_pendingCampaignLevel;
          hxc_l_requestedCampaignLevel = hxc_l_pendingCampaignLevel;
        }
        bool hxc_l_requestedFromCampaignMenu = false;
        struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n497 = hxc_l_requestedCampaignLevel;
        hxc_l_gc_roots[286] = (const void *)hxc_l_tmp_load_result_n497;
        hxc_l_gc_roots[287] = (const void *)NULL;
        bool hxc_l_tmp_short_circuit_result_n218 = hxc_l_tmp_load_result_n497 != NULL;
        if (hxc_l_tmp_load_result_n497 != NULL)
        {
          hxc_l_tmp_short_circuit_result_n218 = hxc_l_loadingAtFrameStart;
        }
        bool hxc_l_requestedFromAuthoredExit = hxc_l_tmp_short_circuit_result_n218;
        bool hxc_l_tmp_load_result_n500 = hxc_l_levelFault;
        bool hxc_l_tmp_short_circuit_result_n219 = !hxc_l_tmp_load_result_n500;
        if (!hxc_l_tmp_load_result_n500)
        {
          enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n501 = hxc_l_screen;
          bool hxc_l_tmp_call_result_n503 = hxc_caxecraft_app_TitleMenuFlow_allowsCampaignTravel(hxc_l_tmp_load_result_n501, hxc_l_selectedMode);
          hxc_l_tmp_short_circuit_result_n219 = hxc_l_tmp_call_result_n503;
        }
        bool hxc_l_tmp_short_circuit_load_result_n504 = hxc_l_tmp_short_circuit_result_n219;
        bool hxc_l_tmp_short_circuit_result_n220 = hxc_l_tmp_short_circuit_load_result_n504;
        if (hxc_l_tmp_short_circuit_load_result_n504)
        {
          hxc_l_tmp_short_circuit_result_n220 = hxc_l_travelPressed;
        }
        if (hxc_l_tmp_short_circuit_result_n220)
        {
          hxc_l_gc_roots[288] = (const void *)hxc_l_campaign;
          struct hxc_caxecraft_content_CampaignManifest *hxc_l_selectedCampaign_hbe0dd324d46a = hxc_l_campaign;
          hxc_l_gc_roots[289] = (const void *)hxc_l_campaignLevel;
          struct hxc_caxecraft_content_CampaignLevel *hxc_l_sourceLevel = hxc_l_campaignLevel;
          struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n509 = hxc_l_selectedCampaign_hbe0dd324d46a;
          hxc_l_gc_roots[290] = (const void *)hxc_l_tmp_load_result_n509;
          hxc_l_gc_roots[291] = (const void *)NULL;
          bool hxc_l_tmp_short_circuit_result_n223 = hxc_l_tmp_load_result_n509 != NULL;
          if (hxc_l_tmp_load_result_n509 != NULL)
          {
            hxc_l_gc_roots[292] = (const void *)hxc_l_sourceLevel;
            hxc_l_gc_roots[293] = (const void *)NULL;
            hxc_l_tmp_short_circuit_result_n223 = hxc_l_sourceLevel != NULL;
          }
          if (hxc_l_tmp_short_circuit_result_n223)
          {
            struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n512 = hxc_l_selectedCampaign_hbe0dd324d46a;
            hxc_l_gc_roots[294] = (const void *)hxc_l_tmp_load_result_n512;
            if (hxc_l_tmp_load_result_n512 == NULL)
            {
              abort();
            }
            struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n513 = hxc_l_sourceLevel;
            hxc_l_gc_roots[295] = (const void *)hxc_l_tmp_load_result_n513;
            if (hxc_l_tmp_load_result_n513 == NULL)
            {
              abort();
            }
            hxc_string hxc_l_tmp_class_field_load_result_n514 = (*hxc_l_tmp_load_result_n513).hxc_id;
            struct hxc_caxecraft_content_CampaignTransition *hxc_l_tmp_instance_call_result_n515 = hxc_caxecraft_content_CampaignManifest_unambiguousTransitionFrom(hxc_l_tmp_load_result_n512, hxc_l_tmp_class_field_load_result_n514);
            hxc_l_gc_roots[296] = (const void *)hxc_l_tmp_instance_call_result_n515;
            struct hxc_caxecraft_content_CampaignTransition *hxc_l_transition_hbf4f9cfcba87 = hxc_l_tmp_instance_call_result_n515;
            hxc_l_gc_roots[297] = (const void *)hxc_l_transition_hbf4f9cfcba87;
            hxc_l_gc_roots[298] = (const void *)NULL;
            if (hxc_l_transition_hbf4f9cfcba87 == NULL)
            {
              struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n517 = hxc_l_sourceLevel;
              hxc_l_gc_roots[299] = (const void *)hxc_l_tmp_load_result_n517;
              if (hxc_l_tmp_load_result_n517 == NULL)
              {
                abort();
              }
              hxc_string hxc_l_tmp_class_field_load_result_n518 = (*hxc_l_tmp_load_result_n517).hxc_id;
              hxc_string hxc_l_tmp_string_concat_result_n519 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
              if (hxc_string_concat_ref((hxc_string){ (const uint8_t *)"caxecraft: campaign travel requires exactly one outgoing transition from ", 73, true, NULL }, hxc_l_tmp_class_field_load_result_n518, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n519) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_l_tmp_sys_println_string_argument_owner_n225 = hxc_l_tmp_string_concat_result_n519;
              if (hxc_io_println(hxc_l_tmp_sys_println_string_argument_owner_n225) != HXC_STATUS_OK)
              {
                if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n225) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_record_afcab840_destroy(&hxc_l_initialView);
                hxc_optional_ec65b701_destroy(&hxc_l_tmp_object_storage_n140.hxc_shown);
                hxc_record_afcab840_destroy(&hxc_l_initialPresentation);
                hxc_record_c4001759_destroy(&hxc_l_adventureStart);
                hxc_record_c4001759_destroy(&hxc_l_presentStart);
                hxc_record_afcab840_destroy(&hxc_l_tmp_static_call_argument_0_owner_n99);
                if (hxc_array_ref_release(hxc_l_itemDrops) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_array_ref_release(hxc_l_enemies) != HXC_STATUS_OK)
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
                hxc_enum_2c0e695d_destroy(&hxc_l_tmp_static_call_argument_0_owner_n90);
                if (hxc_string_release(&hxc_l_currentObjectiveId) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_string_release(&hxc_l_latestJournalId) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_string_release(&hxc_l_activeDialogue) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_record_87f21908_destroy(&hxc_l_inventory);
                if (hxc_array_ref_release(hxc_l_tmp_object_storage_n80.hxc_stateStartTicks) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_array_ref_release(hxc_l_tmp_object_storage_n80.hxc_stateIds) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_array_ref_release(hxc_l_tmp_object_storage_n80.hxc_objectIds) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_record_f6127605_destroy(&hxc_l_receipt);
                if (hxc_string_release(&hxc_l_levelLabel) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_enum_4b68fff2_destroy(&hxc_l_g_hd92ee3760305);
                if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_optional_0b09f110_destroy(&hxc_l_activeEditorTestPlay);
                hxc_record_f6127605_destroy(&hxc_l_tmp_record_field_logicalPath_receiver_owner_n15);
                hxc_enum_fcb4401b_destroy(&hxc_l_g_h14daa0fd57c5);
                if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
                {
                  abort();
                }
                abort();
              }
              if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n225) != HXC_STATUS_OK)
              {
                abort();
              }
            }
            else
            {
              struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n521 = hxc_l_selectedCampaign_hbe0dd324d46a;
              hxc_l_gc_roots[300] = (const void *)hxc_l_tmp_load_result_n521;
              if (hxc_l_tmp_load_result_n521 == NULL)
              {
                abort();
              }
              struct hxc_caxecraft_content_CampaignTransition *hxc_l_tmp_load_result_n522 = hxc_l_transition_hbf4f9cfcba87;
              hxc_l_gc_roots[301] = (const void *)hxc_l_tmp_load_result_n522;
              if (hxc_l_tmp_load_result_n522 == NULL)
              {
                abort();
              }
              hxc_string hxc_l_tmp_class_field_load_result_n523 = (*hxc_l_tmp_load_result_n522).hxc_destinationLevel;
              struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_instance_call_result_n524 = hxc_caxecraft_content_CampaignManifest_level(hxc_l_tmp_load_result_n521, hxc_l_tmp_class_field_load_result_n523);
              hxc_l_gc_roots[302] = (const void *)hxc_l_tmp_instance_call_result_n524;
              struct hxc_caxecraft_content_CampaignLevel *hxc_l_destination_h0d1fdb1e5aab = hxc_l_tmp_instance_call_result_n524;
              hxc_l_gc_roots[303] = (const void *)hxc_l_destination_h0d1fdb1e5aab;
              hxc_l_gc_roots[304] = (const void *)NULL;
              if (hxc_l_destination_h0d1fdb1e5aab == NULL)
              {
                if (hxc_io_println((hxc_string){ (const uint8_t *)"caxecraft: campaign destination disappeared after manifest validation", 69, true, NULL }) != HXC_STATUS_OK)
                {
                  abort();
                }
              }
              else
              {
                hxc_l_gc_roots[305] = (const void *)hxc_l_destination_h0d1fdb1e5aab;
                hxc_l_requestedCampaignLevel = hxc_l_destination_h0d1fdb1e5aab;
              }
            }
          }
        }
        bool hxc_l_tmp_call_result_n528 = hxc_caxecraft_app_AppScreen_showsCampaignSelection(hxc_l_screen);
        bool hxc_l_tmp_short_circuit_result_n227 = hxc_l_tmp_call_result_n528;
        if (hxc_l_tmp_call_result_n528)
        {
          hxc_l_tmp_short_circuit_result_n227 = hxc_l_focused;
        }
        if (hxc_l_tmp_short_circuit_result_n227)
        {
          if (hxc_l_languagePressed)
          {
            struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n532 = hxc_l_uiCatalog;
            hxc_l_gc_roots[306] = (const void *)hxc_l_tmp_load_result_n532;
            if (hxc_l_tmp_load_result_n532 == NULL)
            {
              abort();
            }
            int32_t hxc_l_tmp_instance_call_result_n534 = hxc_caxecraft_localization_RuntimeUiCatalog_nextLocale(hxc_l_tmp_load_result_n532, hxc_l_locale);
            hxc_l_locale = hxc_l_tmp_instance_call_result_n534;
          }
          struct Vector2 hxc_l_tmp_native_call_result_n535 = GetMousePosition();
          struct Vector2 hxc_l_campaignMouse = hxc_l_tmp_native_call_result_n535;
          double hxc_l_tmp_static_call_argument_0_n230 = (double)hxc_l_campaignMouse.x;
          double hxc_l_tmp_static_call_argument_1_n231 = (double)hxc_l_campaignMouse.y;
          int32_t hxc_l_tmp_native_call_result_n540 = GetScreenWidth();
          int32_t hxc_l_tmp_static_call_argument_2_n232 = (int32_t)hxc_l_tmp_native_call_result_n540;
          int32_t hxc_l_tmp_native_call_result_n541 = GetScreenHeight();
          int32_t hxc_l_tmp_static_call_argument_3_n233 = (int32_t)hxc_l_tmp_native_call_result_n541;
          struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n542 = hxc_l_campaign;
          hxc_l_gc_roots[307] = (const void *)hxc_l_tmp_load_result_n542;
          hxc_l_gc_roots[308] = (const void *)NULL;
          int32_t hxc_l_tmp_conditional_result_n234 = 0;
          if (hxc_l_tmp_load_result_n542 == NULL)
          {
            hxc_l_tmp_conditional_result_n234 = 0;
          }
          else
          {
            struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n543 = hxc_l_campaign;
            hxc_l_gc_roots[309] = (const void *)hxc_l_tmp_load_result_n543;
            if (hxc_l_tmp_load_result_n543 == NULL)
            {
              abort();
            }
            struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n544 = (*hxc_l_tmp_load_result_n543).hxc_admittedLevels;
            hxc_l_gc_roots[310] = (const void *)hxc_l_tmp_class_field_load_result_n544;
            int32_t hxc_l_tmp_array_length_result_n545;
            if (hxc_array_ref_length(hxc_l_tmp_class_field_load_result_n544, &hxc_l_tmp_array_length_result_n545) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_tmp_conditional_result_n234 = hxc_l_tmp_array_length_result_n545;
          }
          int32_t hxc_l_tmp_conditional_load_result_n546 = hxc_l_tmp_conditional_result_n234;
          int32_t hxc_l_tmp_load_result_n547 = hxc_l_selectedCampaignLevelIndex;
          double hxc_l_tmp_static_call_argument_0_load_result_n548 = hxc_l_tmp_static_call_argument_0_n230;
          double hxc_l_tmp_static_call_argument_1_load_result_n549 = hxc_l_tmp_static_call_argument_1_n231;
          int32_t hxc_l_tmp_static_call_argument_2_load_result_n550 = hxc_l_tmp_static_call_argument_2_n232;
          struct hxc_caxecraft_app_CampaignMenuHit hxc_l_tmp_call_result_n552 = hxc_caxecraft_app_CampaignMenu_selectionAt(hxc_l_tmp_static_call_argument_0_load_result_n548, hxc_l_tmp_static_call_argument_1_load_result_n549, hxc_l_tmp_static_call_argument_2_load_result_n550, hxc_l_tmp_static_call_argument_3_n233, hxc_l_tmp_conditional_load_result_n546, hxc_l_tmp_load_result_n547);
          struct hxc_caxecraft_app_CampaignMenuHit hxc_l_campaignChoice = hxc_l_tmp_call_result_n552;
          bool hxc_l_tmp_native_call_result_n553 = IsMouseButtonPressed((int32_t)0);
          bool hxc_l_campaignPointerPressed = hxc_l_tmp_native_call_result_n553;
          int32_t hxc_l_tmp_record_field_selectedLevelIndex_n237 = hxc_l_selectedCampaignLevelIndex;
          struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n555 = hxc_l_campaign;
          hxc_l_gc_roots[311] = (const void *)hxc_l_tmp_load_result_n555;
          hxc_l_gc_roots[312] = (const void *)NULL;
          int32_t hxc_l_tmp_conditional_result_n238 = 0;
          if (hxc_l_tmp_load_result_n555 == NULL)
          {
            hxc_l_tmp_conditional_result_n238 = 0;
          }
          else
          {
            struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n556 = hxc_l_campaign;
            hxc_l_gc_roots[313] = (const void *)hxc_l_tmp_load_result_n556;
            if (hxc_l_tmp_load_result_n556 == NULL)
            {
              abort();
            }
            struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n557 = (*hxc_l_tmp_load_result_n556).hxc_admittedLevels;
            hxc_l_gc_roots[314] = (const void *)hxc_l_tmp_class_field_load_result_n557;
            int32_t hxc_l_tmp_array_length_result_n558;
            if (hxc_array_ref_length(hxc_l_tmp_class_field_load_result_n557, &hxc_l_tmp_array_length_result_n558) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_tmp_conditional_result_n238 = hxc_l_tmp_array_length_result_n558;
          }
          int32_t hxc_l_tmp_conditional_load_result_n559 = hxc_l_tmp_conditional_result_n238;
          bool hxc_l_tmp_load_result_n560 = hxc_l_menuNextPressed;
          bool hxc_l_tmp_load_result_n561 = hxc_l_menuConfirmPressed;
          bool hxc_l_tmp_load_result_n562 = hxc_l_pausePressed;
          struct hxc_caxecraft_app_CampaignMenuHit hxc_l_tmp_load_result_n563 = hxc_l_campaignChoice;
          bool hxc_l_tmp_load_result_n564 = hxc_l_campaignPointerPressed;
          struct hxc_caxecraft_app_CampaignMenuFrameOutcome hxc_l_tmp_call_result_n567 = hxc_caxecraft_app_CampaignMenuFlow_advanceCampaignMenuFrame((struct hxc_caxecraft_app_CampaignMenuFrameInput){ .hxc_cancelSelection = hxc_l_tmp_load_result_n562, .hxc_confirmSelection = hxc_l_tmp_load_result_n561, .hxc_cycleSelection = hxc_l_tmp_load_result_n560, .hxc_levelCount = hxc_l_tmp_conditional_load_result_n559, .hxc_pointerHit = hxc_l_tmp_load_result_n563, .hxc_pointerPressed = hxc_l_tmp_load_result_n564, .hxc_selectedLevelIndex = hxc_l_tmp_record_field_selectedLevelIndex_n237, .hxc_selectionEnabled = true });
          struct hxc_caxecraft_app_CampaignMenuFrameOutcome hxc_l_campaignFrame = hxc_l_tmp_call_result_n567;
          int32_t hxc_l_tmp_record_field_load_result_n568 = hxc_l_campaignFrame.hxc_selectedLevelIndex;
          int32_t hxc_l_tmp_load_result_n569 = hxc_l_selectedCampaignLevelIndex;
          bool hxc_l_tmp_short_circuit_result_n239 = hxc_l_tmp_record_field_load_result_n568 != hxc_l_tmp_load_result_n569;
          if (!(hxc_l_tmp_record_field_load_result_n568 != hxc_l_tmp_load_result_n569))
          {
            hxc_l_tmp_short_circuit_result_n239 = hxc_l_campaignFrame.hxc_backRequested;
          }
          bool hxc_l_tmp_short_circuit_load_result_n571 = hxc_l_tmp_short_circuit_result_n239;
          bool hxc_l_tmp_short_circuit_result_n240 = hxc_l_tmp_short_circuit_load_result_n571;
          if (!hxc_l_tmp_short_circuit_load_result_n571)
          {
            hxc_l_tmp_short_circuit_result_n240 = hxc_l_campaignFrame.hxc_launchRequested;
          }
          if (hxc_l_tmp_short_circuit_result_n240)
          {
            struct hxc_caxecraft_audio_GameAudio *hxc_l_tmp_load_result_n574 = hxc_l_audio;
            hxc_l_gc_roots[315] = (const void *)hxc_l_tmp_load_result_n574;
            if (hxc_l_tmp_load_result_n574 == NULL)
            {
              abort();
            }
            hxc_caxecraft_audio_GameAudio_play(hxc_l_tmp_load_result_n574, (hxc_string){ (const uint8_t *)"menu", 4, true, NULL });
          }
          hxc_l_selectedCampaignLevelIndex = hxc_l_campaignFrame.hxc_selectedLevelIndex;
          if (hxc_l_campaignFrame.hxc_backRequested)
          {
            enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n578 = hxc_caxecraft_app_AppScreen_closeCampaignSelection(hxc_l_screen);
            hxc_l_screen = hxc_l_tmp_call_result_n578;
            hxc_l_accumulator = 0.0;
            hxc_l_resetMotionThisFrame = true;
          }
          else
          {
            struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n579 = hxc_l_campaign;
            hxc_l_gc_roots[316] = (const void *)hxc_l_tmp_load_result_n579;
            hxc_l_gc_roots[317] = (const void *)NULL;
            bool hxc_l_tmp_short_circuit_result_n241 = hxc_l_tmp_load_result_n579 != NULL;
            if (hxc_l_tmp_load_result_n579 != NULL)
            {
              hxc_l_tmp_short_circuit_result_n241 = hxc_l_campaignFrame.hxc_launchRequested;
            }
            if (hxc_l_tmp_short_circuit_result_n241)
            {
              struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n582 = hxc_l_campaign;
              hxc_l_gc_roots[318] = (const void *)hxc_l_tmp_load_result_n582;
              if (hxc_l_tmp_load_result_n582 == NULL)
              {
                abort();
              }
              struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n583 = (*hxc_l_tmp_load_result_n582).hxc_admittedLevels;
              hxc_l_gc_roots[319] = (const void *)hxc_l_tmp_class_field_load_result_n583;
              struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_array_get_result_n585;
              if (hxc_array_ref_get_copy(hxc_l_tmp_class_field_load_result_n583, (size_t)hxc_l_selectedCampaignLevelIndex, &hxc_l_tmp_array_get_result_n585) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_l_gc_roots[320] = (const void *)hxc_l_tmp_array_get_result_n585;
              hxc_l_requestedCampaignLevel = hxc_l_tmp_array_get_result_n585;
              hxc_l_requestedFromCampaignMenu = true;
            }
          }
        }
        bool hxc_l_tmp_call_result_n587 = hxc_caxecraft_app_AppScreen_showsTitle(hxc_l_screen);
        bool hxc_l_tmp_short_circuit_result_n242 = hxc_l_tmp_call_result_n587;
        if (hxc_l_tmp_call_result_n587)
        {
          hxc_l_tmp_short_circuit_result_n242 = hxc_l_focused;
        }
        if (hxc_l_tmp_short_circuit_result_n242)
        {
          enum hxc_caxecraft_app_AppScreen hxc_l_screenBeforeMenu = hxc_l_screen;
          int32_t hxc_l_modeBeforeMenu = hxc_l_selectedMode;
          if (hxc_l_languagePressed)
          {
            struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n593 = hxc_l_uiCatalog;
            hxc_l_gc_roots[324] = (const void *)hxc_l_tmp_load_result_n593;
            if (hxc_l_tmp_load_result_n593 == NULL)
            {
              abort();
            }
            int32_t hxc_l_tmp_instance_call_result_n595 = hxc_caxecraft_localization_RuntimeUiCatalog_nextLocale(hxc_l_tmp_load_result_n593, hxc_l_locale);
            hxc_l_locale = hxc_l_tmp_instance_call_result_n595;
          }
          struct Vector2 hxc_l_tmp_native_call_result_n596 = GetMousePosition();
          struct Vector2 hxc_l_menuMouse = hxc_l_tmp_native_call_result_n596;
          struct Vector2 hxc_l_tmp_load_result_n597 = hxc_l_menuMouse;
          struct Vector2 hxc_l_tmp_load_result_n599 = hxc_l_menuMouse;
          int32_t hxc_l_tmp_native_call_result_n601 = GetScreenWidth();
          int32_t hxc_l_tmp_native_call_result_n602 = GetScreenHeight();
          int32_t hxc_l_tmp_call_result_n603 = hxc_caxecraft_app_TitleMenu_selectionAt((double)hxc_l_tmp_load_result_n597.x, (double)hxc_l_tmp_load_result_n599.y, (int32_t)hxc_l_tmp_native_call_result_n601, (int32_t)hxc_l_tmp_native_call_result_n602);
          int32_t hxc_l_hovered = hxc_l_tmp_call_result_n603;
          int32_t hxc_l_tmp_load_result_n604 = hxc_l_hovered;
          bool hxc_l_tmp_short_circuit_result_n248 = hxc_l_tmp_load_result_n604 >= 0;
          if (hxc_l_tmp_load_result_n604 >= 0)
          {
            bool hxc_l_tmp_native_call_result_n605 = IsMouseButtonPressed((int32_t)0);
            hxc_l_tmp_short_circuit_result_n248 = hxc_l_tmp_native_call_result_n605;
          }
          bool hxc_l_pointerPressed = hxc_l_tmp_short_circuit_result_n248;
          enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n607 = hxc_l_screen;
          int32_t hxc_l_tmp_load_result_n608 = hxc_l_selectedMode;
          struct hxc_caxecraft_app_TitleMenuState hxc_l_tmp_call_result_n610 = hxc_caxecraft_app_TitleMenuFlow_titleMenuState(hxc_l_tmp_load_result_n607, hxc_l_tmp_load_result_n608, hxc_l_myWorldsHighlighted);
          struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n611 = hxc_l_campaign;
          hxc_l_gc_roots[325] = (const void *)hxc_l_tmp_load_result_n611;
          hxc_l_gc_roots[326] = (const void *)NULL;
          bool hxc_l_tmp_load_result_n612 = hxc_l_menuNextPressed;
          bool hxc_l_tmp_load_result_n613 = hxc_l_menuConfirmPressed;
          int32_t hxc_l_tmp_load_result_n614 = hxc_l_hovered;
          struct hxc_caxecraft_app_TitleMenuState hxc_l_tmp_call_result_n617 = hxc_caxecraft_app_TitleMenuFlow_advanceTitleMenuFrame((struct hxc_caxecraft_app_TitleMenuFrameInput){ .hxc_campaignAvailable = hxc_l_tmp_load_result_n611 != NULL, .hxc_confirmMode = hxc_l_tmp_load_result_n613, .hxc_cycleMode = hxc_l_tmp_load_result_n612, .hxc_pointerChoice = hxc_l_tmp_load_result_n614, .hxc_pointerPressed = hxc_l_pointerPressed, .hxc_state = hxc_l_tmp_call_result_n610 });
          struct hxc_caxecraft_app_TitleMenuState hxc_l_menuState = hxc_l_tmp_call_result_n617;
          enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n618 = hxc_l_screen;
          int32_t hxc_l_tmp_load_result_n619 = hxc_l_selectedMode;
          struct hxc_caxecraft_app_TitleMenuState hxc_l_tmp_call_result_n621 = hxc_caxecraft_app_TitleMenuFlow_titleMenuState(hxc_l_tmp_load_result_n618, hxc_l_tmp_load_result_n619, hxc_l_myWorldsHighlighted);
          bool hxc_l_tmp_call_result_n623 = hxc_caxecraft_app_TitleMenuFlow_titleMenuChanged(hxc_l_tmp_call_result_n621, hxc_l_menuState);
          if (hxc_l_tmp_call_result_n623)
          {
            struct hxc_caxecraft_audio_GameAudio *hxc_l_tmp_load_result_n624 = hxc_l_audio;
            hxc_l_gc_roots[327] = (const void *)hxc_l_tmp_load_result_n624;
            if (hxc_l_tmp_load_result_n624 == NULL)
            {
              abort();
            }
            hxc_caxecraft_audio_GameAudio_play(hxc_l_tmp_load_result_n624, (hxc_string){ (const uint8_t *)"menu", 4, true, NULL });
          }
          hxc_l_screen = hxc_l_menuState.hxc_screen;
          hxc_l_selectedMode = hxc_l_menuState.hxc_mode;
          hxc_l_myWorldsHighlighted = hxc_l_menuState.hxc_myWorldsHighlighted;
          enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n628 = hxc_l_screen;
          enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n629 = hxc_l_screenBeforeMenu;
          bool hxc_l_tmp_short_circuit_result_n250 = hxc_l_tmp_load_result_n628 != hxc_l_tmp_load_result_n629;
          if (!(hxc_l_tmp_load_result_n628 != hxc_l_tmp_load_result_n629))
          {
            int32_t hxc_l_tmp_load_result_n630 = hxc_l_selectedMode;
            hxc_l_tmp_short_circuit_result_n250 = hxc_l_tmp_load_result_n630 != hxc_l_modeBeforeMenu;
          }
          if (hxc_l_tmp_short_circuit_result_n250)
          {
            hxc_l_accumulator = 0.0;
            hxc_l_resetMotionThisFrame = true;
          }
          enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n633 = hxc_l_screenBeforeMenu;
          bool hxc_l_tmp_short_circuit_result_n251 = hxc_l_tmp_load_result_n633 == hxc_caxecraft_app_AppScreen_Title;
          if (hxc_l_tmp_load_result_n633 == hxc_caxecraft_app_AppScreen_Title)
          {
            bool hxc_l_tmp_call_result_n636 = hxc_caxecraft_app_AppScreen_isPlaying(hxc_l_screen);
            hxc_l_tmp_short_circuit_result_n251 = hxc_l_tmp_call_result_n636;
          }
          if (hxc_l_tmp_short_circuit_result_n251)
          {
            hxc_l_recapturedThisFrame = true;
            DisableCursor();
          }
          else
          {
            bool hxc_l_tmp_call_result_n639 = hxc_caxecraft_app_AppScreen_showsMyWorlds(hxc_l_screen);
            if (hxc_l_tmp_call_result_n639)
            {
              struct hxc_caxecraft_app_MyWorldsScreen *hxc_l_tmp_load_result_n640 = hxc_l_myWorlds;
              hxc_l_gc_roots[328] = (const void *)hxc_l_tmp_load_result_n640;
              if (hxc_l_tmp_load_result_n640 == NULL)
              {
                abort();
              }
              hxc_caxecraft_app_MyWorldsScreen_enter(hxc_l_tmp_load_result_n640, hxc_l_locale);
              EnableCursor();
            }
          }
        }
        hxc_l_gc_roots[321] = (const void *)hxc_l_requestedCampaignLevel;
        struct hxc_caxecraft_content_CampaignLevel *hxc_l_destination_h91b7a3cfc93b = hxc_l_requestedCampaignLevel;
        hxc_l_gc_roots[322] = (const void *)hxc_l_requestedCampaignPortal;
        hxc_l_gc_roots[323] = (const void *)NULL;
        if (hxc_l_requestedCampaignPortal != NULL)
        {
          hxc_l_gc_roots[329] = (const void *)hxc_l_requestedCampaignPortal;
          struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_class_field_load_result_n645 = (*hxc_l_requestedCampaignPortal).hxc_destinationValue;
          hxc_l_gc_roots[330] = (const void *)hxc_l_tmp_class_field_load_result_n645;
          hxc_l_destination_h91b7a3cfc93b = hxc_l_tmp_class_field_load_result_n645;
        }
        hxc_l_gc_roots[331] = (const void *)hxc_l_destination_h91b7a3cfc93b;
        hxc_l_gc_roots[332] = (const void *)NULL;
        if (hxc_l_destination_h91b7a3cfc93b != NULL)
        {
          int32_t hxc_l_tmp_record_field_load_result_n647 = hxc_l_character.hxc_id;
          int32_t hxc_l_tmp_record_field_load_result_n648 = hxc_l_character.hxc_vitals.hxc_health;
          struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n649 = hxc_l_contentRegistry;
          hxc_l_gc_roots[333] = (const void *)hxc_l_tmp_load_result_n649;
          if (hxc_l_tmp_load_result_n649 == NULL)
          {
            abort();
          }
          struct hxc_caxecraft_domain_AquaticProfile hxc_l_tmp_instance_call_result_n650 = hxc_caxecraft_content_RuntimeContentRegistry_defaultAquaticProfile(hxc_l_tmp_load_result_n649);
          struct hxc_caxecraft_content_LevelPlayerOptions hxc_l_playerOptions = (struct hxc_caxecraft_content_LevelPlayerOptions){ .hxc_aquaticProfile = hxc_l_tmp_instance_call_result_n650, .hxc_entityId = hxc_l_tmp_record_field_load_result_n647, .hxc_initialHealth = hxc_l_tmp_record_field_load_result_n648 };
          struct hxc_caxecraft_content_ContentGenerationSequence *hxc_l_tmp_load_result_n652 = hxc_l_generationSequence;
          hxc_l_gc_roots[334] = (const void *)hxc_l_tmp_load_result_n652;
          if (hxc_l_tmp_load_result_n652 == NULL)
          {
            abort();
          }
          int32_t hxc_l_tmp_instance_call_result_n653 = hxc_caxecraft_content_ContentGenerationSequence_allocate(hxc_l_tmp_load_result_n652);
          int32_t hxc_l_nextGeneration = hxc_l_tmp_instance_call_result_n653;
          hxc_l_gc_roots[335] = (const void *)NULL;
          struct hxc_caxecraft_app_StagedPlayableLevel *hxc_l_stagedDestination = NULL;
          hxc_l_loadProblem = (hxc_string){ (const uint8_t *)"the prepared level could not replace the active level", 53, true, NULL };
          if (hxc_string_retain(hxc_l_loadProblem) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_l_gc_roots[336] = (const void *)hxc_l_requestedCampaignPortal;
          hxc_l_gc_roots[337] = (const void *)NULL;
          if (hxc_l_requestedCampaignPortal != NULL)
          {
            hxc_l_gc_roots[339] = (const void *)hxc_l_requestedCampaignPortal;
            struct hxc_caxecraft_app_StagedPlayableLevel *hxc_l_tmp_class_field_load_result_n656 = (*hxc_l_requestedCampaignPortal).hxc_stagedValue;
            hxc_l_gc_roots[340] = (const void *)hxc_l_tmp_class_field_load_result_n656;
            hxc_l_stagedDestination = hxc_l_tmp_class_field_load_result_n656;
          }
          hxc_l_gc_roots[341] = (const void *)hxc_l_stagedDestination;
          hxc_l_gc_roots[342] = (const void *)NULL;
          if (hxc_l_stagedDestination == NULL)
          {
            struct hxc_caxecraft_content_ContentPackageStore *hxc_l_tmp_load_result_n658 = hxc_l_contentStore;
            hxc_l_gc_roots[343] = (const void *)hxc_l_tmp_load_result_n658;
            struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n659 = hxc_l_destination_h91b7a3cfc93b;
            hxc_l_gc_roots[344] = (const void *)hxc_l_tmp_load_result_n659;
            int32_t hxc_l_tmp_load_result_n660 = hxc_l_nextGeneration;
            struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n661 = hxc_l_contentRegistry;
            hxc_l_gc_roots[345] = (const void *)hxc_l_tmp_load_result_n661;
            if (hxc_l_tmp_load_result_n661 == NULL)
            {
              abort();
            }
            struct hxc_compiler_interface_dispatch_caxecraft_scenario_ScenarioContentRegistry_value hxc_l_tmp_interface_value_n662 = (struct hxc_compiler_interface_dispatch_caxecraft_scenario_ScenarioContentRegistry_value){ .object = hxc_l_tmp_load_result_n661, .table = &hxc_itable_compiler_interface_dispatch_caxecraft_content_RuntimeContentRegistry_itable_layout_caxecraf_hb3f384641e1a61bf };
            hxc_l_gc_roots[346] = (const void *)hxc_l_tmp_interface_value_n662.object;
            hxc_l_gc_roots[347] = (const void *)hxc_l_contentRegistry;
            struct hxc_compiler_interface_dispatch_caxecraft_content_LevelContentResolver_value hxc_l_tmp_interface_value_n664 = (struct hxc_compiler_interface_dispatch_caxecraft_content_LevelContentResolver_value){ .object = hxc_l_contentRegistry, .table = &hxc_itable_compiler_interface_dispatch_caxecraft_content_RuntimeContentRegistry_itable_layout_caxecraf_h82ca4f24ca7a7b5a };
            hxc_l_gc_roots[348] = (const void *)hxc_l_tmp_interface_value_n664.object;
            struct hxc_caxecraft_content_CampaignLevelLoadResult hxc_l_tmp_call_result_n666 = hxc_caxecraft_content_CampaignRuntime_loadCampaignLevel(hxc_l_tmp_load_result_n658, hxc_l_tmp_load_result_n659, hxc_l_tmp_load_result_n660, hxc_l_tmp_interface_value_n662, hxc_l_tmp_interface_value_n664, hxc_l_playerOptions);
            hxc_l_gc_roots[349] = hxc_l_tmp_call_result_n666.hxc_tag == hxc_caxecraft_content_CampaignLevelLoadResult_CampaignLevelReady ? (const void *)hxc_l_tmp_call_result_n666.hxc_payload.hxc_CampaignLevelReady.hxc_candidate : NULL;
            hxc_l_g_h1f08ec7468cf = hxc_l_tmp_call_result_n666;
            hxc_l_gc_roots[350] = hxc_l_g_h1f08ec7468cf.hxc_tag == hxc_caxecraft_content_CampaignLevelLoadResult_CampaignLevelReady ? (const void *)hxc_l_g_h1f08ec7468cf.hxc_payload.hxc_CampaignLevelReady.hxc_candidate : NULL;
            switch (hxc_l_g_h1f08ec7468cf.hxc_tag) {
              case hxc_caxecraft_content_CampaignLevelLoadResult_CampaignLevelReady:
                {
                  hxc_l_gc_roots[354] = hxc_l_g_h1f08ec7468cf.hxc_tag == hxc_caxecraft_content_CampaignLevelLoadResult_CampaignLevelReady ? (const void *)hxc_l_g_h1f08ec7468cf.hxc_payload.hxc_CampaignLevelReady.hxc_candidate : NULL;
                  if (hxc_l_g_h1f08ec7468cf.hxc_tag != hxc_caxecraft_content_CampaignLevelLoadResult_CampaignLevelReady)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_RuntimeLevelCandidate *hxc_l_tmp_enum_payload_project_n669 = hxc_l_g_h1f08ec7468cf.hxc_payload.hxc_CampaignLevelReady.hxc_candidate;
                  hxc_l_gc_roots[355] = (const void *)hxc_l_tmp_enum_payload_project_n669;
                  struct hxc_caxecraft_content_RuntimeLevelCandidate *hxc_l_candidate_h98da726045ef = hxc_l_tmp_enum_payload_project_n669;
                  hxc_l_gc_roots[356] = (const void *)hxc_l_candidate_h98da726045ef;
                  struct hxc_caxecraft_app_PlayableLevelStageResult hxc_l_tmp_call_result_n671 = hxc_caxecraft_app_ActivePlayableLevel_stage(hxc_l_candidate_h98da726045ef);
                  hxc_l_gc_roots[357] = hxc_l_tmp_call_result_n671.hxc_tag == hxc_caxecraft_app_PlayableLevelStageResult_PlayableLevelStaged ? (const void *)hxc_l_tmp_call_result_n671.hxc_payload.hxc_PlayableLevelStaged.hxc_stage : NULL;
                  struct hxc_caxecraft_app_PlayableLevelStageResult hxc_l_g_hff7fb6e9172a = hxc_l_tmp_call_result_n671;
                  hxc_l_gc_roots[358] = hxc_l_g_hff7fb6e9172a.hxc_tag == hxc_caxecraft_app_PlayableLevelStageResult_PlayableLevelStaged ? (const void *)hxc_l_g_hff7fb6e9172a.hxc_payload.hxc_PlayableLevelStaged.hxc_stage : NULL;
                  switch (hxc_l_g_hff7fb6e9172a.hxc_tag) {
                    case hxc_caxecraft_app_PlayableLevelStageResult_PlayableLevelStaged:
                      {
                        hxc_l_gc_roots[360] = hxc_l_g_hff7fb6e9172a.hxc_tag == hxc_caxecraft_app_PlayableLevelStageResult_PlayableLevelStaged ? (const void *)hxc_l_g_hff7fb6e9172a.hxc_payload.hxc_PlayableLevelStaged.hxc_stage : NULL;
                        if (hxc_l_g_hff7fb6e9172a.hxc_tag != hxc_caxecraft_app_PlayableLevelStageResult_PlayableLevelStaged)
                        {
                          abort();
                        }
                        struct hxc_caxecraft_app_StagedPlayableLevel *hxc_l_tmp_enum_payload_project_n674 = hxc_l_g_hff7fb6e9172a.hxc_payload.hxc_PlayableLevelStaged.hxc_stage;
                        hxc_l_gc_roots[361] = (const void *)hxc_l_tmp_enum_payload_project_n674;
                        struct hxc_caxecraft_app_StagedPlayableLevel *hxc_l_staged = hxc_l_tmp_enum_payload_project_n674;
                        hxc_l_gc_roots[362] = (const void *)hxc_l_staged;
                        hxc_l_stagedDestination = hxc_l_staged;
                        break;
                      }
                    case hxc_caxecraft_app_PlayableLevelStageResult_PlayableLevelStageRejected:
                      {
                        struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n676 = hxc_l_destination_h91b7a3cfc93b;
                        hxc_l_gc_roots[363] = (const void *)hxc_l_tmp_load_result_n676;
                        if (hxc_l_tmp_load_result_n676 == NULL)
                        {
                          abort();
                        }
                        hxc_string hxc_l_tmp_class_field_load_result_n677 = (*hxc_l_tmp_load_result_n676).hxc_id;
                        hxc_string hxc_l_tmp_string_concat_result_n678 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                        if (hxc_string_concat_ref(hxc_l_tmp_class_field_load_result_n677, (hxc_string){ (const uint8_t *)" lacks required playable bindings", 33, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n678) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        if (hxc_string_release(&hxc_l_loadProblem) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        hxc_l_loadProblem = hxc_l_tmp_string_concat_result_n678;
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
                  hxc_l_gc_roots[359] = hxc_l_g_h1f08ec7468cf.hxc_tag == hxc_caxecraft_content_CampaignLevelLoadResult_CampaignLevelReady ? (const void *)hxc_l_g_h1f08ec7468cf.hxc_payload.hxc_CampaignLevelReady.hxc_candidate : NULL;
                  if (hxc_l_g_h1f08ec7468cf.hxc_tag != hxc_caxecraft_content_CampaignLevelLoadResult_CampaignLevelRejected)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_CampaignLevelLoadError hxc_l_tmp_enum_payload_project_n680 = hxc_l_g_h1f08ec7468cf.hxc_payload.hxc_CampaignLevelRejected.hxc_error;
                  hxc_l_error = hxc_l_tmp_enum_payload_project_n680;
                  if (hxc_enum_40863044_retain(&hxc_l_error) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_call_result_n682 = hxc_caxecraft_app_CaxecraftApp_campaignLevelLoadFailure(hxc_l_error);
                  if (hxc_string_release(&hxc_l_loadProblem) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_l_loadProblem = hxc_l_tmp_call_result_n682;
                  hxc_enum_40863044_destroy(&hxc_l_error);
                  break;
                }
              default:
                {
                  abort();
                }
            }
            hxc_enum_5543d34a_destroy(&hxc_l_g_h1f08ec7468cf);
          }
          hxc_l_gc_roots[351] = (const void *)hxc_l_stagedDestination;
          struct hxc_caxecraft_app_StagedPlayableLevel *hxc_l_readyDestination = hxc_l_stagedDestination;
          hxc_l_gc_roots[352] = (const void *)hxc_l_campaignLevel;
          struct hxc_caxecraft_content_CampaignLevel *hxc_l_startedFrom = hxc_l_campaignLevel;
          hxc_l_gc_roots[353] = (const void *)hxc_l_campaign;
          struct hxc_caxecraft_content_CampaignManifest *hxc_l_startedIn = hxc_l_campaign;
          bool hxc_l_tmp_load_result_n686 = hxc_l_requestedFromCampaignMenu;
          struct hxc_caxecraft_domain_LevelStart hxc_l_tmp_conditional_managed_result_n266 = { 0 };
          if (hxc_l_tmp_load_result_n686)
          {
            struct hxc_caxecraft_domain_LevelStart hxc_l_tmp_static_call_argument_0_n267 = hxc_l_presentStart;
            struct hxc_caxecraft_domain_LevelStart hxc_l_tmp_static_call_argument_1_n268 = hxc_l_adventureStart;
            struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n689 = hxc_l_startedFrom;
            hxc_l_gc_roots[364] = (const void *)hxc_l_tmp_load_result_n689;
            hxc_l_gc_roots[365] = (const void *)NULL;
            bool hxc_l_tmp_short_circuit_result_n269 = hxc_l_tmp_load_result_n689 != NULL;
            if (hxc_l_tmp_load_result_n689 != NULL)
            {
              hxc_l_gc_roots[368] = (const void *)hxc_l_startedFrom;
              hxc_string hxc_l_tmp_class_field_load_result_n691 = (*hxc_l_startedFrom).hxc_id;
              struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n692 = hxc_l_destination_h91b7a3cfc93b;
              hxc_l_gc_roots[369] = (const void *)hxc_l_tmp_load_result_n692;
              if (hxc_l_tmp_load_result_n692 == NULL)
              {
                abort();
              }
              hxc_string hxc_l_tmp_class_field_load_result_n693 = (*hxc_l_tmp_load_result_n692).hxc_id;
              bool hxc_l_tmp_string_equality_result_n270 = hxc_l_tmp_class_field_load_result_n691.data == NULL || hxc_l_tmp_class_field_load_result_n693.data == NULL ? hxc_l_tmp_class_field_load_result_n691.data == hxc_l_tmp_class_field_load_result_n693.data : hxc_l_tmp_class_field_load_result_n691.byte_length == hxc_l_tmp_class_field_load_result_n693.byte_length && (hxc_l_tmp_class_field_load_result_n691.byte_length == 0 || memcmp(hxc_l_tmp_class_field_load_result_n691.data, hxc_l_tmp_class_field_load_result_n693.data, hxc_l_tmp_class_field_load_result_n691.byte_length) == 0);
              hxc_l_tmp_short_circuit_result_n269 = hxc_l_tmp_string_equality_result_n270;
            }
            bool hxc_l_tmp_static_call_argument_2_n271 = hxc_l_tmp_short_circuit_result_n269;
            struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n697 = hxc_l_startedIn;
            hxc_l_gc_roots[370] = (const void *)hxc_l_tmp_load_result_n697;
            hxc_l_gc_roots[371] = (const void *)NULL;
            bool hxc_l_tmp_short_circuit_result_n272 = hxc_l_tmp_load_result_n697 != NULL;
            if (hxc_l_tmp_load_result_n697 != NULL)
            {
              hxc_l_gc_roots[372] = (const void *)hxc_l_startedIn;
              hxc_string hxc_l_tmp_class_field_load_result_n699 = (*hxc_l_startedIn).hxc_entryId;
              struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n700 = hxc_l_destination_h91b7a3cfc93b;
              hxc_l_gc_roots[373] = (const void *)hxc_l_tmp_load_result_n700;
              if (hxc_l_tmp_load_result_n700 == NULL)
              {
                abort();
              }
              hxc_string hxc_l_tmp_class_field_load_result_n701 = (*hxc_l_tmp_load_result_n700).hxc_id;
              bool hxc_l_tmp_string_equality_result_n273 = hxc_l_tmp_class_field_load_result_n699.data == NULL || hxc_l_tmp_class_field_load_result_n701.data == NULL ? hxc_l_tmp_class_field_load_result_n699.data == hxc_l_tmp_class_field_load_result_n701.data : hxc_l_tmp_class_field_load_result_n699.byte_length == hxc_l_tmp_class_field_load_result_n701.byte_length && (hxc_l_tmp_class_field_load_result_n699.byte_length == 0 || memcmp(hxc_l_tmp_class_field_load_result_n699.data, hxc_l_tmp_class_field_load_result_n701.data, hxc_l_tmp_class_field_load_result_n699.byte_length) == 0);
              hxc_l_tmp_short_circuit_result_n272 = hxc_l_tmp_string_equality_result_n273;
            }
            bool hxc_l_tmp_short_circuit_load_result_n704 = hxc_l_tmp_short_circuit_result_n272;
            struct hxc_caxecraft_domain_LevelStart hxc_l_tmp_static_call_argument_0_load_result_n705 = hxc_l_tmp_static_call_argument_0_n267;
            struct hxc_caxecraft_domain_LevelStart hxc_l_tmp_static_call_argument_1_load_result_n706 = hxc_l_tmp_static_call_argument_1_n268;
            struct hxc_caxecraft_domain_LevelStart hxc_l_tmp_call_result_n708 = hxc_caxecraft_domain_PlayerBelongings_menuStart(hxc_l_tmp_static_call_argument_0_load_result_n705, hxc_l_tmp_static_call_argument_1_load_result_n706, hxc_l_tmp_static_call_argument_2_n271, hxc_l_tmp_short_circuit_load_result_n704);
            hxc_l_tmp_conditional_managed_result_n266 = hxc_l_tmp_call_result_n708;
          }
          else
          {
            struct hxc_caxecraft_domain_GameView hxc_l_tmp_load_result_n709 = hxc_l_initialView;
            struct hxc_array_ref *hxc_l_tmp_load_result_n710 = hxc_l_itemDrops;
            struct hxc_caxecraft_domain_LevelStart hxc_l_tmp_call_result_n712 = hxc_caxecraft_domain_PlayerBelongings_levelStart(hxc_l_tmp_load_result_n709, hxc_l_tmp_load_result_n710, hxc_l_inventory);
            hxc_l_tmp_conditional_managed_result_n266 = hxc_l_tmp_call_result_n712;
          }
          struct hxc_caxecraft_domain_LevelStart hxc_l_tmp_conditional_managed_move_result_n713 = hxc_l_tmp_conditional_managed_result_n266;
          hxc_l_nextStart = hxc_l_tmp_conditional_managed_move_result_n713;
          bool hxc_l_destinationPublished = false;
          hxc_l_gc_roots[366] = (const void *)hxc_l_readyDestination;
          hxc_l_gc_roots[367] = (const void *)NULL;
          if (hxc_l_readyDestination != NULL)
          {
            struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_load_result_n715 = hxc_l_activeLevel;
            hxc_l_gc_roots[374] = (const void *)hxc_l_tmp_load_result_n715;
            if (hxc_l_tmp_load_result_n715 == NULL)
            {
              abort();
            }
            hxc_l_gc_roots[375] = (const void *)hxc_l_readyDestination;
            struct hxc_caxecraft_app_PlayableLevelPublicationResult hxc_l_tmp_instance_call_result_n717 = hxc_caxecraft_app_ActivePlayableLevel_publishStaged(hxc_l_tmp_load_result_n715, hxc_l_readyDestination);
            struct hxc_caxecraft_app_PlayableLevelPublicationResult hxc_l_g_h130f8909e6ec = hxc_l_tmp_instance_call_result_n717;
            switch (hxc_l_g_h130f8909e6ec.hxc_tag) {
              case hxc_caxecraft_app_PlayableLevelPublicationResult_PlayableLevelPublished:
                {
                  if (hxc_l_g_h130f8909e6ec.hxc_tag != hxc_caxecraft_app_PlayableLevelPublicationResult_PlayableLevelPublished)
                  {
                    abort();
                  }
                  int32_t hxc_l_tmp_enum_payload_project_n720 = hxc_l_g_h130f8909e6ec.hxc_payload.hxc_PlayableLevelPublished.hxc_active;
                  int32_t hxc_l_selected = hxc_l_tmp_enum_payload_project_n720;
                  hxc_l_destinationPublished = true;
                  struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n721 = hxc_l_levelProblems;
                  if (hxc_l_tmp_load_result_n721 == NULL)
                  {
                    abort();
                  }
                  hxc_caxecraft_app_LevelProblemBoard_clear(hxc_l_tmp_load_result_n721);
                  if (hxc_l_requestedFromCampaignMenu)
                  {
                    struct hxc_caxecraft_app_ShortSigns *hxc_l_tmp_load_result_n723 = hxc_l_shortSigns;
                    if (hxc_l_tmp_load_result_n723 == NULL)
                    {
                      abort();
                    }
                    hxc_caxecraft_app_ShortSigns_clear(hxc_l_tmp_load_result_n723);
                  }
                  hxc_l_gc_roots[378] = (const void *)hxc_l_destination_h91b7a3cfc93b;
                  hxc_l_campaignLevel = hxc_l_destination_h91b7a3cfc93b;
                  struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n725 = hxc_l_destination_h91b7a3cfc93b;
                  hxc_l_gc_roots[379] = (const void *)hxc_l_tmp_load_result_n725;
                  if (hxc_l_tmp_load_result_n725 == NULL)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_class_field_load_result_n726 = (*hxc_l_tmp_load_result_n725).hxc_id;
                  hxc_string hxc_l_tmp_string_assignment_replacement_owner_n277 = hxc_l_tmp_class_field_load_result_n726;
                  if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n277) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n727 = hxc_l_tmp_string_assignment_replacement_owner_n277;
                  if (hxc_string_release(&hxc_l_levelLabel) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_l_levelLabel = hxc_l_tmp_string_assignment_replacement_owned_load_result_n727;
                  hxc_l_gc_roots[380] = (const void *)hxc_l_campaign;
                  struct hxc_caxecraft_content_CampaignManifest *hxc_l_selectedCampaign_hc2a9fc221da6 = hxc_l_campaign;
                  hxc_l_gc_roots[381] = (const void *)hxc_l_selectedCampaign_hc2a9fc221da6;
                  hxc_l_gc_roots[382] = (const void *)NULL;
                  if (hxc_l_selectedCampaign_hc2a9fc221da6 != NULL)
                  {
                    int32_t hxc_l_g_h3302d987166f = 0;
                    struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n730 = hxc_l_selectedCampaign_hc2a9fc221da6;
                    hxc_l_gc_roots[383] = (const void *)hxc_l_tmp_load_result_n730;
                    if (hxc_l_tmp_load_result_n730 == NULL)
                    {
                      abort();
                    }
                    struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n731 = (*hxc_l_tmp_load_result_n730).hxc_admittedLevels;
                    hxc_l_gc_roots[384] = (const void *)hxc_l_tmp_class_field_load_result_n731;
                    int32_t hxc_l_tmp_array_length_result_n732;
                    if (hxc_array_ref_length(hxc_l_tmp_class_field_load_result_n731, &hxc_l_tmp_array_length_result_n732) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    int32_t hxc_l_g1_hf7cd887ccedc = hxc_l_tmp_array_length_result_n732;
                    while (1)
                    {
                      int32_t hxc_l_tmp_load_result_n733 = hxc_l_g_h3302d987166f;
                      if (!(hxc_l_tmp_load_result_n733 < hxc_l_g1_hf7cd887ccedc))
                      {
                        break;
                      }
                      int32_t hxc_l_tmp_increment_load_result_n735 = hxc_l_g_h3302d987166f;
                      hxc_l_g_h3302d987166f = hxc_i32_add_wrapping(hxc_l_tmp_increment_load_result_n735, 1);
                      int32_t hxc_l_index_h7cc860dd9b8b = hxc_l_tmp_increment_load_result_n735;
                      struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n736 = hxc_l_selectedCampaign_hc2a9fc221da6;
                      hxc_l_gc_roots[392] = (const void *)hxc_l_tmp_load_result_n736;
                      if (hxc_l_tmp_load_result_n736 == NULL)
                      {
                        abort();
                      }
                      struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n737 = (*hxc_l_tmp_load_result_n736).hxc_admittedLevels;
                      hxc_l_gc_roots[393] = (const void *)hxc_l_tmp_class_field_load_result_n737;
                      struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_array_get_result_n739;
                      if (hxc_array_ref_get_copy(hxc_l_tmp_class_field_load_result_n737, (size_t)hxc_l_index_h7cc860dd9b8b, &hxc_l_tmp_array_get_result_n739) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_l_gc_roots[394] = (const void *)hxc_l_tmp_array_get_result_n739;
                      if (hxc_l_tmp_array_get_result_n739 == NULL)
                      {
                        abort();
                      }
                      hxc_string hxc_l_tmp_class_field_load_result_n740 = (*hxc_l_tmp_array_get_result_n739).hxc_id;
                      struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n741 = hxc_l_destination_h91b7a3cfc93b;
                      hxc_l_gc_roots[395] = (const void *)hxc_l_tmp_load_result_n741;
                      if (hxc_l_tmp_load_result_n741 == NULL)
                      {
                        abort();
                      }
                      hxc_string hxc_l_tmp_class_field_load_result_n742 = (*hxc_l_tmp_load_result_n741).hxc_id;
                      bool hxc_l_tmp_string_equality_result_n282 = hxc_l_tmp_class_field_load_result_n740.data == NULL || hxc_l_tmp_class_field_load_result_n742.data == NULL ? hxc_l_tmp_class_field_load_result_n740.data == hxc_l_tmp_class_field_load_result_n742.data : hxc_l_tmp_class_field_load_result_n740.byte_length == hxc_l_tmp_class_field_load_result_n742.byte_length && (hxc_l_tmp_class_field_load_result_n740.byte_length == 0 || memcmp(hxc_l_tmp_class_field_load_result_n740.data, hxc_l_tmp_class_field_load_result_n742.data, hxc_l_tmp_class_field_load_result_n740.byte_length) == 0);
                      if (hxc_l_tmp_string_equality_result_n282)
                      {
                        hxc_l_selectedCampaignLevelIndex = hxc_l_index_h7cc860dd9b8b;
                      }
                    }
                  }
                  struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_load_result_n746 = hxc_l_activeLevel;
                  hxc_l_gc_roots[385] = (const void *)hxc_l_tmp_load_result_n746;
                  if (hxc_l_tmp_load_result_n746 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_class_field_load_result_n747 = (*hxc_l_tmp_load_result_n746).hxc_activeView;
                  hxc_l_gc_roots[386] = (const void *)hxc_l_tmp_class_field_load_result_n747;
                  hxc_l_levelView_h16c29e5b8478 = hxc_l_tmp_class_field_load_result_n747;
                  hxc_l_gc_roots[387] = (const void *)hxc_l_activeLevel;
                  struct hxc_caxecraft_content_ActiveContent *hxc_l_tmp_class_field_load_result_n749 = (*hxc_l_activeLevel).hxc_content;
                  hxc_l_gc_roots[388] = (const void *)hxc_l_tmp_class_field_load_result_n749;
                  if (hxc_l_tmp_class_field_load_result_n749 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_LoadedContentGeneration *hxc_l_tmp_class_field_load_result_n750 = (*hxc_l_tmp_class_field_load_result_n749).hxc_active;
                  hxc_l_gc_roots[389] = (const void *)hxc_l_tmp_class_field_load_result_n750;
                  if (hxc_l_tmp_class_field_load_result_n750 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_class_field_load_result_n751 = (*hxc_l_tmp_class_field_load_result_n750).hxc_ownedSession;
                  hxc_l_gc_roots[390] = (const void *)hxc_l_tmp_class_field_load_result_n751;
                  hxc_l_session = hxc_l_tmp_class_field_load_result_n751;
                  struct hxc_caxecraft_domain_LevelStart hxc_l_tmp_record_assignment_replacement_owner_n283 = hxc_l_nextStart;
                  if (hxc_record_c4001759_retain(&hxc_l_tmp_record_assignment_replacement_owner_n283) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_domain_LevelStart hxc_l_tmp_record_assignment_replacement_owned_load_result_n753 = hxc_l_tmp_record_assignment_replacement_owner_n283;
                  hxc_record_c4001759_destroy(&hxc_l_presentStart);
                  hxc_l_presentStart = hxc_l_tmp_record_assignment_replacement_owned_load_result_n753;
                  hxc_l_hasCreativeBuilding = false;
                  struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owner_n284 = hxc_l_nextStart.hxc_hotbar;
                  if (hxc_record_87f21908_retain(&hxc_l_tmp_record_assignment_replacement_owner_n284) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owned_load_result_n755 = hxc_l_tmp_record_assignment_replacement_owner_n284;
                  hxc_record_87f21908_destroy(&hxc_l_inventory);
                  hxc_l_inventory = hxc_l_tmp_record_assignment_replacement_owned_load_result_n755;
                  struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n756 = hxc_l_session;
                  hxc_l_gc_roots[391] = (const void *)hxc_l_tmp_load_result_n756;
                  struct hxc_caxecraft_domain_PlayerArrival hxc_l_tmp_call_result_n758 = hxc_caxecraft_domain_PlayerBelongings_unpackBelongings(hxc_l_tmp_load_result_n756, hxc_l_nextStart.hxc_belongings);
                  hxc_l_arrival = hxc_l_tmp_call_result_n758;
                  if (!hxc_l_arrival.hxc_resolved)
                  {
                    hxc_l_quit = true;
                  }
                  struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n760 = hxc_l_session;
                  hxc_l_gc_roots[396] = (const void *)hxc_l_tmp_load_result_n760;
                  if (hxc_l_tmp_load_result_n760 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_domain_GameView hxc_l_tmp_instance_call_result_n761 = hxc_caxecraft_domain_GameSession_view(hxc_l_tmp_load_result_n760);
                  hxc_record_afcab840_destroy(&hxc_l_initialView);
                  hxc_l_initialView = hxc_l_tmp_instance_call_result_n761;
                  if (!hxc_l_initialView.hxc_valid)
                  {
                    hxc_l_quit = true;
                  }
                  else
                  {
                    hxc_l_character = hxc_l_initialView.hxc_localPlayer;
                    hxc_l_conversation = (struct hxc_optional_caxecraft_app_ConversationState){ .hxc_has_value = false };
                    hxc_string hxc_l_tmp_string_assignment_replacement_owner_n286 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                    if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n286) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n764 = hxc_l_tmp_string_assignment_replacement_owner_n286;
                    if (hxc_string_release(&hxc_l_activeDialogue) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_l_activeDialogue = hxc_l_tmp_string_assignment_replacement_owned_load_result_n764;
                    hxc_string hxc_l_tmp_string_assignment_replacement_owner_n287 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                    if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n287) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n765 = hxc_l_tmp_string_assignment_replacement_owner_n287;
                    if (hxc_string_release(&hxc_l_latestJournalId) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_l_latestJournalId = hxc_l_tmp_string_assignment_replacement_owned_load_result_n765;
                    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n766 = hxc_l_levelView_h16c29e5b8478;
                    hxc_l_gc_roots[397] = (const void *)hxc_l_tmp_load_result_n766;
                    if (hxc_l_tmp_load_result_n766 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n767 = (*hxc_l_tmp_load_result_n766).hxc_levelPresentation;
                    hxc_l_gc_roots[398] = (const void *)hxc_l_tmp_class_field_load_result_n767;
                    if (hxc_l_tmp_class_field_load_result_n767 == NULL)
                    {
                      abort();
                    }
                    hxc_string hxc_l_tmp_class_field_load_result_n768 = (*hxc_l_tmp_class_field_load_result_n767).hxc_startingObjective;
                    hxc_string hxc_l_tmp_string_assignment_replacement_owner_n288 = hxc_l_tmp_class_field_load_result_n768;
                    if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n288) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n769 = hxc_l_tmp_string_assignment_replacement_owner_n288;
                    if (hxc_string_release(&hxc_l_currentObjectiveId) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_l_currentObjectiveId = hxc_l_tmp_string_assignment_replacement_owned_load_result_n769;
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n770 = hxc_l_session;
                    hxc_l_gc_roots[399] = (const void *)hxc_l_tmp_load_result_n770;
                    hxc_l_gc_roots[400] = (const void *)hxc_l_levelView_h16c29e5b8478;
                    struct hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget hxc_l_tmp_call_result_n772 = hxc_caxecraft_app_CaxecraftApp_nearestAvailableInteraction(hxc_l_tmp_load_result_n770, hxc_l_levelView_h16c29e5b8478);
                    hxc_l_tmp_static_call_argument_0_owner_n289 = hxc_l_tmp_call_result_n772;
                    enum hxc_caxecraft_app_InteractionPrompt hxc_l_tmp_call_result_n774 = hxc_caxecraft_app_CaxecraftApp_promptForAvailableInteraction(hxc_l_tmp_static_call_argument_0_owner_n289);
                    hxc_l_availableInteractionPrompt = hxc_l_tmp_call_result_n774;
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n775 = hxc_l_session;
                    hxc_l_gc_roots[401] = (const void *)hxc_l_tmp_load_result_n775;
                    if (hxc_l_tmp_load_result_n775 == NULL)
                    {
                      abort();
                    }
                    struct hxc_array_ref *hxc_l_tmp_instance_call_result_n776 = hxc_caxecraft_domain_GameSession_actorControllerStateSnapshots(hxc_l_tmp_load_result_n775);
                    hxc_l_phases = hxc_l_tmp_instance_call_result_n776;
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n777 = hxc_l_session;
                    hxc_l_gc_roots[402] = (const void *)hxc_l_tmp_load_result_n777;
                    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n778 = hxc_l_levelView_h16c29e5b8478;
                    hxc_l_gc_roots[403] = (const void *)hxc_l_tmp_load_result_n778;
                    struct hxc_array_ref *hxc_l_tmp_call_result_n780 = hxc_caxecraft_app_EnemyRoster_observeEnemies(hxc_l_tmp_load_result_n777, hxc_l_tmp_load_result_n778, hxc_l_phases);
                    hxc_l_publishedEnemies = hxc_l_tmp_call_result_n780;
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n781 = hxc_l_session;
                    hxc_l_gc_roots[404] = (const void *)hxc_l_tmp_load_result_n781;
                    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n782 = hxc_l_levelView_h16c29e5b8478;
                    hxc_l_gc_roots[405] = (const void *)hxc_l_tmp_load_result_n782;
                    bool hxc_l_tmp_call_result_n784 = hxc_caxecraft_app_CaxecraftApp_dialogueActorsAreValid(hxc_l_tmp_load_result_n781, hxc_l_tmp_load_result_n782, hxc_l_phases);
                    bool hxc_l_tmp_short_circuit_result_n292 = !hxc_l_tmp_call_result_n784;
                    if (!!hxc_l_tmp_call_result_n784)
                    {
                      bool hxc_l_tmp_array_reference_equality_result_n293 = hxc_l_publishedEnemies == NULL;
                      hxc_l_tmp_short_circuit_result_n292 = hxc_l_tmp_array_reference_equality_result_n293;
                    }
                    if (hxc_l_tmp_short_circuit_result_n292)
                    {
                      hxc_l_quit = true;
                    }
                    bool hxc_l_tmp_array_reference_equality_result_n294 = hxc_l_publishedEnemies == NULL;
                    bool hxc_l_tmp_array_reference_equality_result_result_n789 = hxc_l_tmp_array_reference_equality_result_n294;
                    struct hxc_array_ref *hxc_l_tmp_conditional_managed_result_n295 = { 0 };
                    if (hxc_l_tmp_array_reference_equality_result_result_n789)
                    {
                      struct hxc_array_ref *hxc_l_tmp_array_create_result_n790 = NULL;
                      if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(struct hxc_caxecraft_app_EnemyObservation), _Alignof(struct hxc_caxecraft_app_EnemyObservation), NULL, hxc_array_d2712f07_element_copy, hxc_array_d2712f07_element_assign, hxc_array_d2712f07_element_destroy }, &hxc_l_tmp_array_create_result_n790) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_l_tmp_conditional_managed_result_n295 = hxc_l_tmp_array_create_result_n790;
                    }
                    else
                    {
                      hxc_l_tmp_conditional_managed_result_n295 = hxc_l_publishedEnemies;
                      if (hxc_array_ref_retain(hxc_l_tmp_conditional_managed_result_n295) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                    }
                    struct hxc_array_ref *hxc_l_tmp_conditional_managed_move_result_n792 = hxc_l_tmp_conditional_managed_result_n295;
                    if (hxc_array_ref_release(hxc_l_enemies) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_l_enemies = hxc_l_tmp_conditional_managed_move_result_n792;
                    hxc_l_swordCombat = (struct hxc_caxecraft_gameplay_SwordCombatState){ .hxc_cooldownTicks = 0 };
                    struct hxc_array_ref *hxc_l_tmp_array_local_assignment_replacement_owner_n296 = hxc_l_arrival.hxc_itemDrops;
                    if (hxc_array_ref_retain(hxc_l_tmp_array_local_assignment_replacement_owner_n296) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    struct hxc_array_ref *hxc_l_tmp_array_local_assignment_replacement_owned_load_result_n795 = hxc_l_tmp_array_local_assignment_replacement_owner_n296;
                    if (hxc_array_ref_release(hxc_l_itemDrops) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_l_itemDrops = hxc_l_tmp_array_local_assignment_replacement_owned_load_result_n795;
                    hxc_l_cameraWaterBlend = 0.0;
                    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n796 = hxc_l_levelView_h16c29e5b8478;
                    hxc_l_gc_roots[406] = (const void *)hxc_l_tmp_load_result_n796;
                    if (hxc_l_tmp_load_result_n796 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_scenario_ScenarioTransform hxc_l_tmp_class_field_load_result_n797 = (*hxc_l_tmp_load_result_n796).hxc_playerSpawn;
                    struct hxc_caxecraft_domain_CompanionPoint hxc_l_tmp_call_result_n798 = hxc_caxecraft_app_SpawnCameraHeading_headingForSpawn(hxc_l_tmp_class_field_load_result_n797);
                    struct hxc_caxecraft_domain_CompanionPoint hxc_l_publishedHeading = hxc_l_tmp_call_result_n798;
                    hxc_l_lookX = hxc_l_publishedHeading.hxc_x;
                    hxc_l_lookY = hxc_l_publishedHeading.hxc_y;
                    hxc_l_lookZ = hxc_l_publishedHeading.hxc_z;
                    hxc_l_accumulator = 0.0;
                    struct hxc_caxecraft_app_MotionHistory hxc_l_tmp_call_result_n803 = hxc_caxecraft_app_MotionInterpolation_start(hxc_l_character.hxc_body);
                    hxc_l_motionHistory = hxc_l_tmp_call_result_n803;
                    hxc_l_jumpQueued = false;
                    hxc_l_swordQueued = false;
                    hxc_l_placementBlockedFrames = 0;
                    hxc_l_strikeHitFrames = 0;
                    hxc_l_enemyDefeatedFrames = 0;
                    hxc_l_enemyAttackFrames = 0;
                    hxc_l_pickupFrames = 0;
                    hxc_l_inventoryFullFrames = 0;
                    hxc_l_inventoryFullReason = 0;
                    hxc_l_recoveryFeedbackFrames = 0;
                    hxc_l_aquaticEquipmentFrames = 0;
                    if (hxc_l_self == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_app_TerrainRenderer *hxc_l_tmp_owned_class_field_address_n804 = &(*hxc_l_self).hxc_terrainRenderer;
                    struct hxc_caxecraft_app_TerrainChunkCache *hxc_l_tmp_owned_class_field_address_n805 = &(*hxc_l_tmp_owned_class_field_address_n804).hxc_cache;
                    hxc_caxecraft_app_TerrainChunkCache_invalidateAll(hxc_l_tmp_owned_class_field_address_n805);
                    hxc_l_gc_roots[407] = (const void *)NULL;
                    hxc_l_preparedPortal = NULL;
                    if (hxc_l_self == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_app_TerrainRenderer *hxc_l_tmp_owned_class_field_address_n806 = &(*hxc_l_self).hxc_portalTerrainRenderer;
                    struct hxc_caxecraft_app_TerrainChunkCache *hxc_l_tmp_owned_class_field_address_n807 = &(*hxc_l_tmp_owned_class_field_address_n806).hxc_cache;
                    hxc_caxecraft_app_TerrainChunkCache_invalidateAll(hxc_l_tmp_owned_class_field_address_n807);
                    hxc_l_gc_roots[408] = (const void *)hxc_l_campaign;
                    struct hxc_caxecraft_content_CampaignManifest *hxc_l_nextCampaign = hxc_l_campaign;
                    hxc_l_gc_roots[409] = (const void *)hxc_l_campaignLevel;
                    struct hxc_caxecraft_content_CampaignLevel *hxc_l_nextCampaignLevel = hxc_l_campaignLevel;
                    struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n810 = hxc_l_nextCampaign;
                    hxc_l_gc_roots[410] = (const void *)hxc_l_tmp_load_result_n810;
                    hxc_l_gc_roots[411] = (const void *)NULL;
                    bool hxc_l_tmp_short_circuit_result_n300 = hxc_l_tmp_load_result_n810 != NULL;
                    if (hxc_l_tmp_load_result_n810 != NULL)
                    {
                      hxc_l_gc_roots[412] = (const void *)hxc_l_nextCampaignLevel;
                      hxc_l_gc_roots[413] = (const void *)NULL;
                      hxc_l_tmp_short_circuit_result_n300 = hxc_l_nextCampaignLevel != NULL;
                    }
                    if (hxc_l_tmp_short_circuit_result_n300)
                    {
                      int32_t hxc_l_tmp_record_field_load_result_n813 = hxc_l_character.hxc_id;
                      int32_t hxc_l_tmp_record_field_load_result_n814 = hxc_l_character.hxc_vitals.hxc_health;
                      struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n815 = hxc_l_contentRegistry;
                      hxc_l_gc_roots[414] = (const void *)hxc_l_tmp_load_result_n815;
                      if (hxc_l_tmp_load_result_n815 == NULL)
                      {
                        abort();
                      }
                      struct hxc_caxecraft_domain_AquaticProfile hxc_l_tmp_instance_call_result_n816 = hxc_caxecraft_content_RuntimeContentRegistry_defaultAquaticProfile(hxc_l_tmp_load_result_n815);
                      struct hxc_caxecraft_content_LevelPlayerOptions hxc_l_nextPortalPlayer = (struct hxc_caxecraft_content_LevelPlayerOptions){ .hxc_aquaticProfile = hxc_l_tmp_instance_call_result_n816, .hxc_entityId = hxc_l_tmp_record_field_load_result_n813, .hxc_initialHealth = hxc_l_tmp_record_field_load_result_n814 };
                      struct hxc_caxecraft_content_ContentPackageStore *hxc_l_tmp_load_result_n818 = hxc_l_contentStore;
                      hxc_l_gc_roots[415] = (const void *)hxc_l_tmp_load_result_n818;
                      struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n819 = hxc_l_nextCampaign;
                      hxc_l_gc_roots[416] = (const void *)hxc_l_tmp_load_result_n819;
                      struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n820 = hxc_l_nextCampaignLevel;
                      hxc_l_gc_roots[417] = (const void *)hxc_l_tmp_load_result_n820;
                      struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n821 = hxc_l_levelView_h16c29e5b8478;
                      hxc_l_gc_roots[418] = (const void *)hxc_l_tmp_load_result_n821;
                      struct hxc_caxecraft_content_ContentGenerationSequence *hxc_l_tmp_load_result_n822 = hxc_l_generationSequence;
                      hxc_l_gc_roots[419] = (const void *)hxc_l_tmp_load_result_n822;
                      if (hxc_l_tmp_load_result_n822 == NULL)
                      {
                        abort();
                      }
                      int32_t hxc_l_tmp_instance_call_result_n823 = hxc_caxecraft_content_ContentGenerationSequence_allocate(hxc_l_tmp_load_result_n822);
                      struct hxc_caxecraft_content_LevelPlayerOptions hxc_l_tmp_load_result_n824 = hxc_l_nextPortalPlayer;
                      hxc_l_gc_roots[420] = (const void *)(struct hxc_caxecraft_app_CampaignPortalPreloadRequest){ .hxc_campaign = hxc_l_tmp_load_result_n819, .hxc_nextGeneration = hxc_l_tmp_instance_call_result_n823, .hxc_playerOptions = hxc_l_tmp_load_result_n824, .hxc_sourceLevel = hxc_l_tmp_load_result_n820, .hxc_sourceView = hxc_l_tmp_load_result_n821, .hxc_store = hxc_l_tmp_load_result_n818 }.hxc_campaign;
                      hxc_l_gc_roots[421] = (const void *)(struct hxc_caxecraft_app_CampaignPortalPreloadRequest){ .hxc_campaign = hxc_l_tmp_load_result_n819, .hxc_nextGeneration = hxc_l_tmp_instance_call_result_n823, .hxc_playerOptions = hxc_l_tmp_load_result_n824, .hxc_sourceLevel = hxc_l_tmp_load_result_n820, .hxc_sourceView = hxc_l_tmp_load_result_n821, .hxc_store = hxc_l_tmp_load_result_n818 }.hxc_sourceLevel;
                      hxc_l_gc_roots[422] = (const void *)(struct hxc_caxecraft_app_CampaignPortalPreloadRequest){ .hxc_campaign = hxc_l_tmp_load_result_n819, .hxc_nextGeneration = hxc_l_tmp_instance_call_result_n823, .hxc_playerOptions = hxc_l_tmp_load_result_n824, .hxc_sourceLevel = hxc_l_tmp_load_result_n820, .hxc_sourceView = hxc_l_tmp_load_result_n821, .hxc_store = hxc_l_tmp_load_result_n818 }.hxc_sourceView;
                      hxc_l_gc_roots[423] = (const void *)(struct hxc_caxecraft_app_CampaignPortalPreloadRequest){ .hxc_campaign = hxc_l_tmp_load_result_n819, .hxc_nextGeneration = hxc_l_tmp_instance_call_result_n823, .hxc_playerOptions = hxc_l_tmp_load_result_n824, .hxc_sourceLevel = hxc_l_tmp_load_result_n820, .hxc_sourceView = hxc_l_tmp_load_result_n821, .hxc_store = hxc_l_tmp_load_result_n818 }.hxc_store;
                      hxc_l_gc_roots[424] = (const void *)hxc_l_contentRegistry;
                      struct hxc_compiler_interface_dispatch_caxecraft_scenario_ScenarioContentRegistry_value hxc_l_tmp_interface_value_n827 = (struct hxc_compiler_interface_dispatch_caxecraft_scenario_ScenarioContentRegistry_value){ .object = hxc_l_contentRegistry, .table = &hxc_itable_compiler_interface_dispatch_caxecraft_content_RuntimeContentRegistry_itable_layout_caxecraf_hb3f384641e1a61bf };
                      hxc_l_gc_roots[425] = (const void *)hxc_l_tmp_interface_value_n827.object;
                      hxc_l_gc_roots[426] = (const void *)hxc_l_contentRegistry;
                      struct hxc_compiler_interface_dispatch_caxecraft_content_LevelContentResolver_value hxc_l_tmp_interface_value_n829 = (struct hxc_compiler_interface_dispatch_caxecraft_content_LevelContentResolver_value){ .object = hxc_l_contentRegistry, .table = &hxc_itable_compiler_interface_dispatch_caxecraft_content_RuntimeContentRegistry_itable_layout_caxecraf_h82ca4f24ca7a7b5a };
                      hxc_l_gc_roots[427] = (const void *)hxc_l_tmp_interface_value_n829.object;
                      struct hxc_caxecraft_app_CampaignPortalPreloadResult hxc_l_tmp_call_result_n830 = hxc_caxecraft_app_CampaignPortal_preloadCampaignPortal((struct hxc_caxecraft_app_CampaignPortalPreloadRequest){ .hxc_campaign = hxc_l_tmp_load_result_n819, .hxc_nextGeneration = hxc_l_tmp_instance_call_result_n823, .hxc_playerOptions = hxc_l_tmp_load_result_n824, .hxc_sourceLevel = hxc_l_tmp_load_result_n820, .hxc_sourceView = hxc_l_tmp_load_result_n821, .hxc_store = hxc_l_tmp_load_result_n818 }, hxc_l_tmp_interface_value_n827, hxc_l_tmp_interface_value_n829);
                      hxc_l_gc_roots[428] = hxc_l_tmp_call_result_n830.hxc_tag == hxc_caxecraft_app_CampaignPortalPreloadResult_CampaignPortalReady ? (const void *)hxc_l_tmp_call_result_n830.hxc_payload.hxc_CampaignPortalReady.hxc_portal : NULL;
                      hxc_l_g_h4e0c5e0753bc = hxc_l_tmp_call_result_n830;
                      hxc_l_gc_roots[429] = hxc_l_g_h4e0c5e0753bc.hxc_tag == hxc_caxecraft_app_CampaignPortalPreloadResult_CampaignPortalReady ? (const void *)hxc_l_g_h4e0c5e0753bc.hxc_payload.hxc_CampaignPortalReady.hxc_portal : NULL;
                      switch (hxc_l_g_h4e0c5e0753bc.hxc_tag) {
                        case hxc_caxecraft_app_CampaignPortalPreloadResult_CampaignPortalNotDeclared:
                          {
                            break;
                          }
                        case hxc_caxecraft_app_CampaignPortalPreloadResult_CampaignPortalReady:
                          {
                            hxc_l_gc_roots[430] = hxc_l_g_h4e0c5e0753bc.hxc_tag == hxc_caxecraft_app_CampaignPortalPreloadResult_CampaignPortalReady ? (const void *)hxc_l_g_h4e0c5e0753bc.hxc_payload.hxc_CampaignPortalReady.hxc_portal : NULL;
                            if (hxc_l_g_h4e0c5e0753bc.hxc_tag != hxc_caxecraft_app_CampaignPortalPreloadResult_CampaignPortalReady)
                            {
                              abort();
                            }
                            struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_tmp_enum_payload_project_n833 = hxc_l_g_h4e0c5e0753bc.hxc_payload.hxc_CampaignPortalReady.hxc_portal;
                            hxc_l_gc_roots[431] = (const void *)hxc_l_tmp_enum_payload_project_n833;
                            struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_portal_hf7dde944da80 = hxc_l_tmp_enum_payload_project_n833;
                            hxc_l_gc_roots[432] = (const void *)hxc_l_portal_hf7dde944da80;
                            hxc_l_preparedPortal = hxc_l_portal_hf7dde944da80;
                            struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_tmp_load_result_n835 = hxc_l_portal_hf7dde944da80;
                            hxc_l_gc_roots[433] = (const void *)hxc_l_tmp_load_result_n835;
                            if (hxc_l_tmp_load_result_n835 == NULL)
                            {
                              abort();
                            }
                            struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_class_field_load_result_n836 = (*hxc_l_tmp_load_result_n835).hxc_destinationValue;
                            hxc_l_gc_roots[434] = (const void *)hxc_l_tmp_class_field_load_result_n836;
                            if (hxc_l_tmp_class_field_load_result_n836 == NULL)
                            {
                              abort();
                            }
                            hxc_string hxc_l_tmp_class_field_load_result_n837 = (*hxc_l_tmp_class_field_load_result_n836).hxc_id;
                            hxc_string hxc_l_tmp_string_concat_result_n838 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                            if (hxc_string_concat_ref((hxc_string){ (const uint8_t *)"caxecraft: campaign-portal=", 27, true, NULL }, hxc_l_tmp_class_field_load_result_n837, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n838) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            hxc_l_tmp_sys_println_string_argument_owner_n304 = hxc_l_tmp_string_concat_result_n838;
                            if (hxc_io_println(hxc_l_tmp_sys_println_string_argument_owner_n304) != HXC_STATUS_OK)
                            {
                              if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n304) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              hxc_enum_9b450cfc_destroy(&hxc_l_g_h4e0c5e0753bc);
                              if (hxc_array_ref_release(hxc_l_publishedEnemies) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              if (hxc_array_ref_release(hxc_l_phases) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              hxc_enum_2c0e695d_destroy(&hxc_l_tmp_static_call_argument_0_owner_n289);
                              hxc_record_b103f3ac_destroy(&hxc_l_arrival);
                              hxc_record_c4001759_destroy(&hxc_l_nextStart);
                              if (hxc_string_release(&hxc_l_loadProblem) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              hxc_record_afcab840_destroy(&hxc_l_initialView);
                              hxc_optional_ec65b701_destroy(&hxc_l_tmp_object_storage_n140.hxc_shown);
                              hxc_record_afcab840_destroy(&hxc_l_initialPresentation);
                              hxc_record_c4001759_destroy(&hxc_l_adventureStart);
                              hxc_record_c4001759_destroy(&hxc_l_presentStart);
                              hxc_record_afcab840_destroy(&hxc_l_tmp_static_call_argument_0_owner_n99);
                              if (hxc_array_ref_release(hxc_l_itemDrops) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              if (hxc_array_ref_release(hxc_l_enemies) != HXC_STATUS_OK)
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
                              hxc_enum_2c0e695d_destroy(&hxc_l_tmp_static_call_argument_0_owner_n90);
                              if (hxc_string_release(&hxc_l_currentObjectiveId) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              if (hxc_string_release(&hxc_l_latestJournalId) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              if (hxc_string_release(&hxc_l_activeDialogue) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              hxc_record_87f21908_destroy(&hxc_l_inventory);
                              if (hxc_array_ref_release(hxc_l_tmp_object_storage_n80.hxc_stateStartTicks) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              if (hxc_array_ref_release(hxc_l_tmp_object_storage_n80.hxc_stateIds) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              if (hxc_array_ref_release(hxc_l_tmp_object_storage_n80.hxc_objectIds) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              hxc_record_f6127605_destroy(&hxc_l_receipt);
                              if (hxc_string_release(&hxc_l_levelLabel) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              hxc_enum_4b68fff2_destroy(&hxc_l_g_hd92ee3760305);
                              if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              hxc_optional_0b09f110_destroy(&hxc_l_activeEditorTestPlay);
                              hxc_record_f6127605_destroy(&hxc_l_tmp_record_field_logicalPath_receiver_owner_n15);
                              hxc_enum_fcb4401b_destroy(&hxc_l_g_h14daa0fd57c5);
                              if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              abort();
                            }
                            if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n304) != HXC_STATUS_OK)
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
                      hxc_enum_9b450cfc_destroy(&hxc_l_g_h4e0c5e0753bc);
                    }
                    hxc_l_resetMotionThisFrame = true;
                    if (hxc_l_requestedFromCampaignMenu)
                    {
                      enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n842 = hxc_caxecraft_app_AppScreen_startSelectedCampaign(hxc_l_screen);
                      hxc_l_screen = hxc_l_tmp_call_result_n842;
                      hxc_l_recapturedThisFrame = true;
                      DisableCursor();
                    }
                    hxc_string hxc_l_tmp_string_concat_result_n844 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                    if (hxc_string_concat_ref((hxc_string){ (const uint8_t *)"caxecraft: campaign-level=", 26, true, NULL }, hxc_l_levelLabel, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n844) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_l_tmp_string_concat_left_owner_n305 = hxc_l_tmp_string_concat_result_n844;
                    hxc_string hxc_l_tmp_string_concat_result_n846 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                    if (hxc_string_concat_ref(hxc_l_tmp_string_concat_left_owner_n305, (hxc_string){ (const uint8_t *)" generation=", 12, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n846) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_l_tmp_string_concat_left_owner_n306 = hxc_l_tmp_string_concat_result_n846;
                    hxc_string hxc_l_tmp_string_concat_left_borrow_result_n847 = hxc_l_tmp_string_concat_left_owner_n306;
                    hxc_string hxc_l_tmp_std_string_int_result_n849 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                    if (hxc_string_from_int32(hxc_l_selected, hxc_default_allocator(), &hxc_l_tmp_std_string_int_result_n849) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_l_tmp_string_concat_right_owner_n307 = hxc_l_tmp_std_string_int_result_n849;
                    hxc_string hxc_l_tmp_string_concat_result_n851 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                    if (hxc_string_concat_ref(hxc_l_tmp_string_concat_left_borrow_result_n847, hxc_l_tmp_string_concat_right_owner_n307, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n851) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_l_tmp_sys_println_string_argument_owner_n308 = hxc_l_tmp_string_concat_result_n851;
                    if (hxc_io_println(hxc_l_tmp_sys_println_string_argument_owner_n308) != HXC_STATUS_OK)
                    {
                      if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n308) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n307) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n306) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n305) != HXC_STATUS_OK)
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
                      hxc_enum_2c0e695d_destroy(&hxc_l_tmp_static_call_argument_0_owner_n289);
                      hxc_record_b103f3ac_destroy(&hxc_l_arrival);
                      hxc_record_c4001759_destroy(&hxc_l_nextStart);
                      if (hxc_string_release(&hxc_l_loadProblem) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_record_afcab840_destroy(&hxc_l_initialView);
                      hxc_optional_ec65b701_destroy(&hxc_l_tmp_object_storage_n140.hxc_shown);
                      hxc_record_afcab840_destroy(&hxc_l_initialPresentation);
                      hxc_record_c4001759_destroy(&hxc_l_adventureStart);
                      hxc_record_c4001759_destroy(&hxc_l_presentStart);
                      hxc_record_afcab840_destroy(&hxc_l_tmp_static_call_argument_0_owner_n99);
                      if (hxc_array_ref_release(hxc_l_itemDrops) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      if (hxc_array_ref_release(hxc_l_enemies) != HXC_STATUS_OK)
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
                      hxc_enum_2c0e695d_destroy(&hxc_l_tmp_static_call_argument_0_owner_n90);
                      if (hxc_string_release(&hxc_l_currentObjectiveId) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      if (hxc_string_release(&hxc_l_latestJournalId) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      if (hxc_string_release(&hxc_l_activeDialogue) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_record_87f21908_destroy(&hxc_l_inventory);
                      if (hxc_array_ref_release(hxc_l_tmp_object_storage_n80.hxc_stateStartTicks) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      if (hxc_array_ref_release(hxc_l_tmp_object_storage_n80.hxc_stateIds) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      if (hxc_array_ref_release(hxc_l_tmp_object_storage_n80.hxc_objectIds) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_record_f6127605_destroy(&hxc_l_receipt);
                      if (hxc_string_release(&hxc_l_levelLabel) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_enum_4b68fff2_destroy(&hxc_l_g_hd92ee3760305);
                      if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_optional_0b09f110_destroy(&hxc_l_activeEditorTestPlay);
                      hxc_record_f6127605_destroy(&hxc_l_tmp_record_field_logicalPath_receiver_owner_n15);
                      hxc_enum_fcb4401b_destroy(&hxc_l_g_h14daa0fd57c5);
                      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      abort();
                    }
                    if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n308) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n307) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n306) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n305) != HXC_STATUS_OK)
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
                    hxc_enum_2c0e695d_destroy(&hxc_l_tmp_static_call_argument_0_owner_n289);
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
          struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_tmp_load_result_n853 = hxc_l_requestedCampaignPortal;
          hxc_l_gc_roots[376] = (const void *)hxc_l_tmp_load_result_n853;
          hxc_l_gc_roots[377] = (const void *)NULL;
          bool hxc_l_tmp_short_circuit_result_n309 = hxc_l_tmp_load_result_n853 != NULL;
          if (hxc_l_tmp_load_result_n853 != NULL)
          {
            hxc_l_tmp_short_circuit_result_n309 = !hxc_l_destinationPublished;
          }
          if (hxc_l_tmp_short_circuit_result_n309)
          {
            hxc_l_gc_roots[435] = (const void *)hxc_l_destination_h91b7a3cfc93b;
            hxc_l_pendingCampaignLevel = hxc_l_destination_h91b7a3cfc93b;
            struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n857 = hxc_l_destination_h91b7a3cfc93b;
            hxc_l_gc_roots[436] = (const void *)hxc_l_tmp_load_result_n857;
            if (hxc_l_tmp_load_result_n857 == NULL)
            {
              abort();
            }
            hxc_string hxc_l_tmp_class_field_load_result_n858 = (*hxc_l_tmp_load_result_n857).hxc_id;
            hxc_string hxc_l_tmp_string_assignment_replacement_owner_n310 = hxc_l_tmp_class_field_load_result_n858;
            if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n310) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n859 = hxc_l_tmp_string_assignment_replacement_owner_n310;
            if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_pendingCampaignLabel = hxc_l_tmp_string_assignment_replacement_owned_load_result_n859;
            hxc_l_loadingFramePresented = false;
            enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n861 = hxc_caxecraft_app_AppScreen_beginLoading(hxc_l_screen);
            hxc_l_screen = hxc_l_tmp_call_result_n861;
            EnableCursor();
          }
          else
          {
            if (!hxc_l_destinationPublished)
            {
              if (hxc_l_requestedFromAuthoredExit)
              {
                struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n864 = hxc_l_session;
                hxc_l_gc_roots[437] = (const void *)hxc_l_tmp_load_result_n864;
                if (hxc_l_tmp_load_result_n864 == NULL)
                {
                  abort();
                }
                hxc_caxecraft_domain_GameSession_keepExitOpen(hxc_l_tmp_load_result_n864);
              }
              struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_static_call_argument_0_n311 = hxc_l_levelProblems;
              bool hxc_l_tmp_load_result_n866 = hxc_l_requestedFromAuthoredExit;
              struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_conditional_managed_result_n312 = { 0 };
              if (hxc_l_tmp_load_result_n866)
              {
                hxc_string hxc_l_tmp_enum_payload_0_owner_n313 = hxc_l_loadProblem;
                if (hxc_string_retain(hxc_l_tmp_enum_payload_0_owner_n313) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_l_tmp_conditional_managed_result_n312 = (struct hxc_caxecraft_app_LevelProblem){ .hxc_tag = hxc_caxecraft_app_LevelProblem_NextLevelUnavailable, .hxc_payload.hxc_NextLevelUnavailable.hxc_detail = hxc_l_tmp_enum_payload_0_owner_n313 };
              }
              else
              {
                hxc_string hxc_l_tmp_enum_payload_0_owner_n314 = hxc_l_loadProblem;
                if (hxc_string_retain(hxc_l_tmp_enum_payload_0_owner_n314) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_l_tmp_conditional_managed_result_n312 = (struct hxc_caxecraft_app_LevelProblem){ .hxc_tag = hxc_caxecraft_app_LevelProblem_ChosenLevelUnavailable, .hxc_payload.hxc_ChosenLevelUnavailable.hxc_detail = hxc_l_tmp_enum_payload_0_owner_n314 };
              }
              struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_conditional_managed_move_result_n873 = hxc_l_tmp_conditional_managed_result_n312;
              hxc_l_tmp_static_call_argument_1_owner_n315 = hxc_l_tmp_conditional_managed_move_result_n873;
              struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_borrow_result_n874 = hxc_l_tmp_static_call_argument_1_owner_n315;
              hxc_string hxc_l_tmp_load_result_n875 = hxc_l_levelLabel;
              struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n876 = hxc_l_uiCatalog;
              hxc_l_gc_roots[438] = (const void *)hxc_l_tmp_load_result_n876;
              hxc_caxecraft_app_CaxecraftApp_showLevelProblem(hxc_l_tmp_static_call_argument_0_n311, hxc_l_tmp_static_call_argument_1_borrow_result_n874, hxc_l_tmp_load_result_n875, hxc_l_tmp_load_result_n876);
              hxc_enum_d1b7194a_destroy(&hxc_l_tmp_static_call_argument_1_owner_n315);
            }
          }
          if (hxc_l_requestedFromAuthoredExit)
          {
            hxc_l_gc_roots[439] = (const void *)NULL;
            hxc_l_pendingCampaignLevel = NULL;
            hxc_string hxc_l_tmp_string_assignment_replacement_owner_n316 = (hxc_string){ (const uint8_t *)"", 0, true, NULL };
            if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n316) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n879 = hxc_l_tmp_string_assignment_replacement_owner_n316;
            if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_pendingCampaignLabel = hxc_l_tmp_string_assignment_replacement_owned_load_result_n879;
            hxc_l_loadingFramePresented = false;
            enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n881 = hxc_caxecraft_app_AppScreen_finishLoading(hxc_l_screen);
            hxc_l_screen = hxc_l_tmp_call_result_n881;
            hxc_l_recapturedThisFrame = true;
            DisableCursor();
          }
          hxc_record_c4001759_destroy(&hxc_l_nextStart);
          if (hxc_string_release(&hxc_l_loadProblem) != HXC_STATUS_OK)
          {
            abort();
          }
        }
        struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n882 = hxc_l_levelView_h16c29e5b8478;
        hxc_l_gc_roots[338] = (const void *)hxc_l_tmp_load_result_n882;
        if (hxc_l_tmp_load_result_n882 == NULL)
        {
          abort();
        }
        struct hxc_caxecraft_scenario_ScenarioTransform hxc_l_tmp_class_field_load_result_n883 = (*hxc_l_tmp_load_result_n882).hxc_playerSpawn;
        struct hxc_caxecraft_scenario_ScenarioTransform hxc_l_spawnTransform = hxc_l_tmp_class_field_load_result_n883;
        if (hxc_l_quitPressed)
        {
          hxc_l_quit = true;
        }
        if (hxc_l_hotbarSelection >= 0)
        {
          struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_load_result_n886 = hxc_l_inventory;
          struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_call_result_n888 = hxc_caxecraft_gameplay_Inventory_select(hxc_l_tmp_load_result_n886, hxc_l_hotbarSelection);
          hxc_record_87f21908_destroy(&hxc_l_inventory);
          hxc_l_inventory = hxc_l_tmp_call_result_n888;
        }
        if (hxc_l_hotbarCycle != 0)
        {
          struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_load_result_n890 = hxc_l_inventory;
          struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_call_result_n892 = hxc_caxecraft_gameplay_Inventory_cycle(hxc_l_tmp_load_result_n890, hxc_l_hotbarCycle);
          hxc_record_87f21908_destroy(&hxc_l_inventory);
          hxc_l_inventory = hxc_l_tmp_call_result_n892;
        }
        bool hxc_l_conversationOwnedInput = false;
        struct hxc_optional_caxecraft_app_ConversationState hxc_l_openConversation = hxc_l_conversation;
        bool hxc_l_tmp_call_result_n895 = hxc_caxecraft_app_AppScreen_isPlaying(hxc_l_screen);
        bool hxc_l_tmp_short_circuit_result_n320 = hxc_l_tmp_call_result_n895;
        if (hxc_l_tmp_call_result_n895)
        {
          hxc_l_tmp_short_circuit_result_n320 = hxc_l_openConversation.hxc_has_value;
        }
        bool hxc_l_tmp_short_circuit_load_result_n897 = hxc_l_tmp_short_circuit_result_n320;
        bool hxc_l_tmp_short_circuit_result_n321 = hxc_l_tmp_short_circuit_load_result_n897;
        if (hxc_l_tmp_short_circuit_load_result_n897)
        {
          bool hxc_l_tmp_string_null_equality_result_n322 = hxc_l_activeDialogue.data != NULL;
          hxc_l_tmp_short_circuit_result_n321 = hxc_l_tmp_string_null_equality_result_n322;
        }
        if (hxc_l_tmp_short_circuit_result_n321)
        {
          hxc_l_conversationOwnedInput = true;
          struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n901 = hxc_l_levelView_h16c29e5b8478;
          hxc_l_gc_roots[440] = (const void *)hxc_l_tmp_load_result_n901;
          if (hxc_l_tmp_load_result_n901 == NULL)
          {
            abort();
          }
          struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n902 = (*hxc_l_tmp_load_result_n901).hxc_levelPresentation;
          hxc_l_gc_roots[441] = (const void *)hxc_l_tmp_class_field_load_result_n902;
          struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_levelView1_h38ea3f9441be = hxc_l_tmp_class_field_load_result_n902;
          struct hxc_optional_caxecraft_app_ConversationState hxc_l_tmp_load_result_n903 = hxc_l_openConversation;
          if (!hxc_l_tmp_load_result_n903.hxc_has_value)
          {
            abort();
          }
          int32_t hxc_l_openConversation1 = hxc_l_tmp_load_result_n903.hxc_value.hxc_lineIndex;
          hxc_string hxc_l_line_h58f1d9bf90e2 = { 0 };
          switch (hxc_l_locale) {
            case 0:
              {
                hxc_l_line_h58f1d9bf90e2 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                if (hxc_string_retain(hxc_l_line_h58f1d9bf90e2) != HXC_STATUS_OK)
                {
                  abort();
                }
                break;
              }
            case 1:
              {
                hxc_l_line_h58f1d9bf90e2 = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                if (hxc_string_retain(hxc_l_line_h58f1d9bf90e2) != HXC_STATUS_OK)
                {
                  abort();
                }
                break;
              }
            default:
              {
                hxc_l_line_h58f1d9bf90e2 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                if (hxc_string_retain(hxc_l_line_h58f1d9bf90e2) != HXC_STATUS_OK)
                {
                  abort();
                }
                break;
              }
          }
          hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n907 = hxc_l_line_h58f1d9bf90e2;
          hxc_l_tmp_managed_flow_owner_n326 = hxc_l_tmp_managed_flow_carrier_move_result_n907;
          struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n908 = hxc_l_levelView1_h38ea3f9441be;
          hxc_l_gc_roots[442] = (const void *)hxc_l_tmp_load_result_n908;
          if (hxc_l_tmp_load_result_n908 == NULL)
          {
            abort();
          }
          hxc_string hxc_l_tmp_load_result_n909 = hxc_l_activeDialogue;
          int32_t hxc_l_tmp_load_result_n910 = hxc_l_openConversation1;
          hxc_string hxc_l_tmp_instance_call_result_n912 = hxc_caxecraft_content_RuntimeLevelPresentation_dialogueLine(hxc_l_tmp_load_result_n908, hxc_l_tmp_load_result_n909, hxc_l_tmp_load_result_n910, hxc_l_tmp_managed_flow_owner_n326);
          hxc_l_line_h4fb1dbc2a981 = hxc_l_tmp_instance_call_result_n912;
          struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n913 = hxc_l_levelView_h16c29e5b8478;
          hxc_l_gc_roots[443] = (const void *)hxc_l_tmp_load_result_n913;
          if (hxc_l_tmp_load_result_n913 == NULL)
          {
            abort();
          }
          struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n914 = (*hxc_l_tmp_load_result_n913).hxc_levelPresentation;
          hxc_l_gc_roots[444] = (const void *)hxc_l_tmp_class_field_load_result_n914;
          if (hxc_l_tmp_class_field_load_result_n914 == NULL)
          {
            abort();
          }
          int32_t hxc_l_tmp_instance_call_result_n916 = hxc_caxecraft_content_RuntimeLevelPresentation_dialogueLineCount(hxc_l_tmp_class_field_load_result_n914, hxc_l_activeDialogue);
          int32_t hxc_l_lineCount = hxc_l_tmp_instance_call_result_n916;
          struct hxc_optional_caxecraft_app_ConversationState hxc_l_tmp_load_result_n917 = hxc_l_openConversation;
          if (!hxc_l_tmp_load_result_n917.hxc_has_value)
          {
            abort();
          }
          hxc_string hxc_l_tmp_load_result_n919 = hxc_l_line_h4fb1dbc2a981;
          if (hxc_l_tmp_load_result_n919.data == NULL)
          {
            abort();
          }
          int32_t hxc_l_tmp_string_length_result_n920;
          if (hxc_string_haxe_length(hxc_l_tmp_load_result_n919, &hxc_l_tmp_string_length_result_n920) != HXC_STATUS_OK)
          {
            abort();
          }
          int32_t hxc_l_tmp_load_result_n921 = hxc_l_lineCount;
          double hxc_l_tmp_load_result_n922 = hxc_l_frameSeconds;
          bool hxc_l_tmp_load_result_n923 = hxc_l_interactPressed;
          struct hxc_caxecraft_app_ConversationAdvance hxc_l_tmp_call_result_n925 = hxc_caxecraft_app_ConversationFlow_advanceConversation(hxc_l_tmp_load_result_n917.hxc_value, hxc_l_tmp_string_length_result_n920, hxc_l_tmp_load_result_n921, hxc_f64_to_i32_saturating(hxc_l_tmp_load_result_n922 * 1000.0), hxc_l_tmp_load_result_n923, hxc_l_riseHeld);
          struct hxc_caxecraft_app_ConversationAdvance hxc_l_g_h257eff8dcb77 = hxc_l_tmp_call_result_n925;
          switch (hxc_l_g_h257eff8dcb77.hxc_tag) {
            case hxc_caxecraft_app_ConversationAdvance_ConversationContinues:
              {
                if (hxc_l_g_h257eff8dcb77.hxc_tag != hxc_caxecraft_app_ConversationAdvance_ConversationContinues)
                {
                  abort();
                }
                struct hxc_caxecraft_app_ConversationState hxc_l_tmp_enum_payload_project_n928 = hxc_l_g_h257eff8dcb77.hxc_payload.hxc_ConversationContinues.hxc_state;
                struct hxc_caxecraft_app_ConversationState hxc_l_next = hxc_l_tmp_enum_payload_project_n928;
                hxc_l_conversation = (struct hxc_optional_caxecraft_app_ConversationState){ .hxc_has_value = true, .hxc_value = hxc_l_next };
                break;
              }
            case hxc_caxecraft_app_ConversationAdvance_ConversationCloses:
              {
                hxc_l_conversation = (struct hxc_optional_caxecraft_app_ConversationState){ .hxc_has_value = false };
                hxc_string hxc_l_tmp_string_assignment_replacement_owner_n331 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n331) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n931 = hxc_l_tmp_string_assignment_replacement_owner_n331;
                if (hxc_string_release(&hxc_l_activeDialogue) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_l_activeDialogue = hxc_l_tmp_string_assignment_replacement_owned_load_result_n931;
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
          if (hxc_string_release(&hxc_l_line_h4fb1dbc2a981) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n326) != HXC_STATUS_OK)
          {
            abort();
          }
        }
        else
        {
          bool hxc_l_tmp_call_result_n933 = hxc_caxecraft_app_AppScreen_isPlaying(hxc_l_screen);
          bool hxc_l_tmp_short_circuit_result_n332 = hxc_l_tmp_call_result_n933;
          if (hxc_l_tmp_call_result_n933)
          {
            hxc_l_tmp_short_circuit_result_n332 = hxc_l_interactPressed;
          }
          if (hxc_l_tmp_short_circuit_result_n332)
          {
            if (hxc_l_character.hxc_vitals.hxc_health <= 0)
            {
              struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n937 = hxc_l_session;
              hxc_l_gc_roots[445] = (const void *)hxc_l_tmp_load_result_n937;
              if (hxc_l_tmp_load_result_n937 == NULL)
              {
                abort();
              }
              hxc_l_gc_roots[446] = (const void *)hxc_l_session;
              size_t hxc_l_tmp_length_n940;
              const uint8_t *hxc_l_tmp_instance_call_result_n939 = hxc_caxecraft_domain_GameSession_worldView(hxc_l_session, &hxc_l_tmp_length_n940);
              struct hxc_caxecraft_domain_CharacterBody hxc_l_tmp_call_result_n942 = hxc_caxecraft_app_CaxecraftApp_spawnPlayer(hxc_l_tmp_instance_call_result_n939, hxc_l_tmp_length_n940, hxc_l_spawnTransform);
              struct hxc_caxecraft_domain_LocalCharacterCommandResult hxc_l_tmp_instance_call_result_n943 = hxc_caxecraft_domain_GameSession_reviveLocalPlayerAt(hxc_l_tmp_load_result_n937, hxc_l_tmp_call_result_n942);
              struct hxc_caxecraft_domain_LocalCharacterCommandResult hxc_l_revival = hxc_l_tmp_instance_call_result_n943;
              hxc_l_character = hxc_l_revival.hxc_character;
              if (!hxc_l_revival.hxc_resolved)
              {
                hxc_l_levelFault = true;
              }
              else
              {
                struct hxc_caxecraft_domain_CompanionPoint hxc_l_tmp_call_result_n947 = hxc_caxecraft_app_SpawnCameraHeading_headingForSpawn(hxc_l_spawnTransform);
                struct hxc_caxecraft_domain_CompanionPoint hxc_l_revivedHeading = hxc_l_tmp_call_result_n947;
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
              struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n951 = hxc_l_session;
              hxc_l_gc_roots[447] = (const void *)hxc_l_tmp_load_result_n951;
              hxc_l_gc_roots[448] = (const void *)hxc_l_levelView_h16c29e5b8478;
              struct hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget hxc_l_tmp_call_result_n953 = hxc_caxecraft_app_CaxecraftApp_nearestAvailableInteraction(hxc_l_tmp_load_result_n951, hxc_l_levelView_h16c29e5b8478);
              hxc_l_g_h0238a819f0ce = hxc_l_tmp_call_result_n953;
              switch (hxc_l_g_h0238a819f0ce.hxc_tag) {
                case hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget_NoAvailableInteraction:
                  {
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n955 = hxc_l_session;
                    hxc_l_gc_roots[449] = (const void *)hxc_l_tmp_load_result_n955;
                    if (hxc_l_tmp_load_result_n955 == NULL)
                    {
                      abort();
                    }
                    double hxc_l_tmp_load_result_n956 = hxc_l_lookX;
                    hxc_caxecraft_domain_GameSession_askCompanion(hxc_l_tmp_load_result_n955, hxc_l_tmp_load_result_n956, hxc_l_lookZ);
                    break;
                  }
                case hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget_DialogueInteraction:
                  {
                    if (hxc_l_g_h0238a819f0ce.hxc_tag != hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget_DialogueInteraction)
                    {
                      abort();
                    }
                    int32_t hxc_l_tmp_enum_payload_project_n959 = hxc_l_g_h0238a819f0ce.hxc_payload.hxc_DialogueInteraction.hxc_id;
                    int32_t hxc_l_id_h34314649f4a5 = hxc_l_tmp_enum_payload_project_n959;
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n960 = hxc_l_session;
                    hxc_l_gc_roots[450] = (const void *)hxc_l_tmp_load_result_n960;
                    if (hxc_l_tmp_load_result_n960 == NULL)
                    {
                      abort();
                    }
                    bool hxc_l_tmp_instance_call_result_n962 = hxc_caxecraft_domain_GameSession_interactWithActor(hxc_l_tmp_load_result_n960, hxc_l_id_h34314649f4a5);
                    if (!hxc_l_tmp_instance_call_result_n962)
                    {
                      struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n963 = hxc_l_levelProblems;
                      hxc_l_tmp_static_call_argument_1_owner_n337 = (struct hxc_caxecraft_app_LevelProblem){ .hxc_tag = hxc_caxecraft_app_LevelProblem_RulesBusy };
                      struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_borrow_result_n965 = hxc_l_tmp_static_call_argument_1_owner_n337;
                      hxc_string hxc_l_tmp_load_result_n966 = hxc_l_levelLabel;
                      hxc_l_gc_roots[452] = (const void *)hxc_l_uiCatalog;
                      hxc_caxecraft_app_CaxecraftApp_showLevelProblem(hxc_l_tmp_load_result_n963, hxc_l_tmp_static_call_argument_1_borrow_result_n965, hxc_l_tmp_load_result_n966, hxc_l_uiCatalog);
                      hxc_enum_d1b7194a_destroy(&hxc_l_tmp_static_call_argument_1_owner_n337);
                    }
                    break;
                  }
                case hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget_StatefulObjectInteraction:
                  {
                    if (hxc_l_g_h0238a819f0ce.hxc_tag != hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget_StatefulObjectInteraction)
                    {
                      abort();
                    }
                    hxc_string hxc_l_tmp_enum_payload_project_n969 = hxc_l_g_h0238a819f0ce.hxc_payload.hxc_StatefulObjectInteraction.hxc_id;
                    hxc_l_id_hd70653f4f19c = hxc_l_tmp_enum_payload_project_n969;
                    if (hxc_string_retain(hxc_l_id_hd70653f4f19c) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n970 = hxc_l_session;
                    hxc_l_gc_roots[451] = (const void *)hxc_l_tmp_load_result_n970;
                    if (hxc_l_tmp_load_result_n970 == NULL)
                    {
                      abort();
                    }
                    bool hxc_l_tmp_instance_call_result_n972 = hxc_caxecraft_domain_GameSession_interactWithStatefulObject(hxc_l_tmp_load_result_n970, hxc_l_id_hd70653f4f19c);
                    if (!hxc_l_tmp_instance_call_result_n972)
                    {
                      struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n973 = hxc_l_levelProblems;
                      hxc_l_tmp_static_call_argument_1_owner_n339 = (struct hxc_caxecraft_app_LevelProblem){ .hxc_tag = hxc_caxecraft_app_LevelProblem_RulesBusy };
                      struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_borrow_result_n975 = hxc_l_tmp_static_call_argument_1_owner_n339;
                      hxc_string hxc_l_tmp_load_result_n976 = hxc_l_levelLabel;
                      hxc_l_gc_roots[453] = (const void *)hxc_l_uiCatalog;
                      hxc_caxecraft_app_CaxecraftApp_showLevelProblem(hxc_l_tmp_load_result_n973, hxc_l_tmp_static_call_argument_1_borrow_result_n975, hxc_l_tmp_load_result_n976, hxc_l_uiCatalog);
                      hxc_enum_d1b7194a_destroy(&hxc_l_tmp_static_call_argument_1_owner_n339);
                    }
                    if (hxc_string_release(&hxc_l_id_hd70653f4f19c) != HXC_STATUS_OK)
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
              struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n978 = hxc_l_session;
              hxc_l_gc_roots[454] = (const void *)hxc_l_tmp_load_result_n978;
              if (hxc_l_tmp_load_result_n978 == NULL)
              {
                abort();
              }
              struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_tmp_instance_call_result_n979 = hxc_caxecraft_domain_GameSession_ruleFailure(hxc_l_tmp_load_result_n978);
              hxc_l_stopped = hxc_l_tmp_instance_call_result_n979;
              struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_tmp_load_result_n980 = hxc_l_stopped;
              bool hxc_l_tmp_short_circuit_result_n341 = hxc_l_tmp_load_result_n980.hxc_has_value;
              if (hxc_l_tmp_load_result_n980.hxc_has_value)
              {
                hxc_l_tmp_short_circuit_result_n341 = hxc_l_availableInteractionPrompt != hxc_caxecraft_app_InteractionPrompt_NoInteractionPrompt;
              }
              if (hxc_l_tmp_short_circuit_result_n341)
              {
                struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n984 = hxc_l_levelProblems;
                if (hxc_l_tmp_load_result_n984 == NULL)
                {
                  abort();
                }
                struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_tmp_load_result_n985 = hxc_l_stopped;
                if (!hxc_l_tmp_load_result_n985.hxc_has_value)
                {
                  abort();
                }
                struct hxc_caxecraft_scenario_FlowFailure hxc_l_tmp_enum_payload_0_owner_n342 = hxc_l_tmp_load_result_n985.hxc_value;
                if (hxc_record_74cb1b98_retain(&hxc_l_tmp_enum_payload_0_owner_n342) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_l_tmp_instance_call_argument_0_owner_n343 = (struct hxc_caxecraft_app_LevelProblem){ .hxc_tag = hxc_caxecraft_app_LevelProblem_RulesStopped, .hxc_payload.hxc_RulesStopped.hxc_failure = hxc_l_tmp_enum_payload_0_owner_n342 };
                hxc_caxecraft_app_LevelProblemBoard_report(hxc_l_tmp_load_result_n984, hxc_l_tmp_instance_call_argument_0_owner_n343);
                hxc_enum_d1b7194a_destroy(&hxc_l_tmp_instance_call_argument_0_owner_n343);
              }
              hxc_optional_6514a383_destroy(&hxc_l_stopped);
              hxc_enum_2c0e695d_destroy(&hxc_l_g_h0238a819f0ce);
            }
          }
        }
        enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n990 = hxc_l_screen;
        bool hxc_l_tmp_load_result_n991 = hxc_l_focused;
        int32_t hxc_l_tmp_record_field_load_result_n992 = hxc_l_character.hxc_vitals.hxc_health;
        bool hxc_l_tmp_load_result_n993 = hxc_l_pausePressed;
        struct hxc_caxecraft_app_PlayScreenFrameOutcome hxc_l_tmp_call_result_n996 = hxc_caxecraft_app_AppScreen_advancePlayScreenFrame((struct hxc_caxecraft_app_PlayScreenFrameInput){ .hxc_capturePressed = hxc_l_capturePressed, .hxc_focused = hxc_l_tmp_load_result_n991, .hxc_pausePressed = hxc_l_tmp_load_result_n993, .hxc_playerDefeated = hxc_l_tmp_record_field_load_result_n992 <= 0, .hxc_screen = hxc_l_tmp_load_result_n990 });
        struct hxc_caxecraft_app_PlayScreenFrameOutcome hxc_l_playScreenFrame = hxc_l_tmp_call_result_n996;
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
        enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n1003 = hxc_l_screen;
        bool hxc_l_tmp_short_circuit_result_n345 = hxc_l_tmp_load_result_n1003 == hxc_caxecraft_app_AppScreen_Paused;
        if (hxc_l_tmp_load_result_n1003 == hxc_caxecraft_app_AppScreen_Paused)
        {
          hxc_l_tmp_short_circuit_result_n345 = hxc_l_leaveLevelPressed;
        }
        bool hxc_l_tmp_short_circuit_load_result_n1006 = hxc_l_tmp_short_circuit_result_n345;
        bool hxc_l_tmp_short_circuit_result_n346 = hxc_l_tmp_short_circuit_load_result_n1006;
        if (hxc_l_tmp_short_circuit_load_result_n1006)
        {
          struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1007 = hxc_l_session;
          hxc_l_gc_roots[455] = (const void *)hxc_l_tmp_load_result_n1007;
          if (hxc_l_tmp_load_result_n1007 == NULL)
          {
            abort();
          }
          bool hxc_l_tmp_instance_call_result_n1008 = hxc_caxecraft_domain_GameSession_hasLevelProblem(hxc_l_tmp_load_result_n1007);
          hxc_l_tmp_short_circuit_result_n346 = hxc_l_tmp_instance_call_result_n1008;
        }
        if (hxc_l_tmp_short_circuit_result_n346)
        {
          enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n1011 = hxc_caxecraft_app_AppScreen_leavePausedLevel(hxc_l_screen);
          hxc_l_screen = hxc_l_tmp_call_result_n1011;
          struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n1012 = hxc_l_levelProblems;
          if (hxc_l_tmp_load_result_n1012 == NULL)
          {
            abort();
          }
          hxc_caxecraft_app_LevelProblemBoard_clear(hxc_l_tmp_load_result_n1012);
        }
        bool hxc_l_tmp_call_result_n1014 = hxc_caxecraft_app_AppScreen_showsTitle(hxc_l_screen);
        bool hxc_l_onTitle = hxc_l_tmp_call_result_n1014;
        bool hxc_l_tmp_call_result_n1016 = hxc_caxecraft_app_AppScreen_showsCampaignSelection(hxc_l_screen);
        bool hxc_l_onCampaignSelect = hxc_l_tmp_call_result_n1016;
        bool hxc_l_tmp_call_result_n1018 = hxc_caxecraft_app_AppScreen_showsLoading(hxc_l_screen);
        bool hxc_l_onLoading = hxc_l_tmp_call_result_n1018;
        bool hxc_l_tmp_call_result_n1020 = hxc_caxecraft_app_AppScreen_showsMyWorlds(hxc_l_screen);
        bool hxc_l_onMyWorlds = hxc_l_tmp_call_result_n1020;
        bool hxc_l_tmp_call_result_n1022 = hxc_caxecraft_app_AppScreen_showsEditor(hxc_l_screen);
        bool hxc_l_onEditor = hxc_l_tmp_call_result_n1022;
        bool hxc_l_tmp_call_result_n1024 = hxc_caxecraft_app_AppScreen_pausesSimulation(hxc_l_screen);
        bool hxc_l_paused = hxc_l_tmp_call_result_n1024;
        bool hxc_l_tmp_call_result_n1026 = hxc_caxecraft_app_AppScreen_capturesPointer(hxc_l_screen);
        bool hxc_l_captured = hxc_l_tmp_call_result_n1026;
        int32_t hxc_l_editorNavigationCommand = 0;
        hxc_l_editorActionForFrame = (struct hxc_caxecraft_app_EditorScreenAction){ .hxc_tag = hxc_caxecraft_app_EditorScreenAction_StayInEditor };
        hxc_l_gc_roots[456] = (struct hxc_caxecraft_app_MyWorldsAction){ .hxc_tag = hxc_caxecraft_app_MyWorldsAction_StayInMyWorlds }.hxc_tag == hxc_caxecraft_app_MyWorldsAction_EditWorld ? (const void *)(struct hxc_caxecraft_app_MyWorldsAction){ .hxc_tag = hxc_caxecraft_app_MyWorldsAction_StayInMyWorlds }.hxc_payload.hxc_EditWorld.hxc_editor : NULL;
        struct hxc_caxecraft_app_MyWorldsAction hxc_l_myWorldsActionForFrame = (struct hxc_caxecraft_app_MyWorldsAction){ .hxc_tag = hxc_caxecraft_app_MyWorldsAction_StayInMyWorlds };
        bool hxc_l_tmp_load_result_n1029 = hxc_l_onEditor;
        bool hxc_l_tmp_short_circuit_result_n357 = hxc_l_tmp_load_result_n1029;
        if (!hxc_l_tmp_load_result_n1029)
        {
          hxc_l_tmp_short_circuit_result_n357 = hxc_l_onMyWorlds;
        }
        if (hxc_l_tmp_short_circuit_result_n357)
        {
          if (hxc_l_self == NULL)
          {
            abort();
          }
          struct hxc_caxecraft_input_NavigationRepeater *hxc_l_tmp_owned_class_field_address_n1032 = &(*hxc_l_self).hxc_editorNavigation;
          struct hxc_caxecraft_input_NavigationSample hxc_l_tmp_call_result_n1033 = hxc_caxecraft_app_RaylibNavigationInput_samplePrimaryGamepad();
          int32_t hxc_l_tmp_instance_call_result_n1035 = hxc_caxecraft_input_NavigationRepeater_advance(hxc_l_tmp_owned_class_field_address_n1032, hxc_l_tmp_call_result_n1033, hxc_l_frameSeconds);
          hxc_l_editorNavigationCommand = hxc_l_tmp_instance_call_result_n1035;
        }
        else
        {
          if (hxc_l_self == NULL)
          {
            abort();
          }
          struct hxc_caxecraft_input_NavigationRepeater *hxc_l_tmp_owned_class_field_address_n1036 = &(*hxc_l_self).hxc_editorNavigation;
          hxc_caxecraft_input_NavigationRepeater_release(hxc_l_tmp_owned_class_field_address_n1036);
        }
        enum hxc_caxecraft_domain_PlayerCameraMode hxc_l_tmp_load_result_n1037 = hxc_l_cameraMode;
        double hxc_l_tmp_load_result_n1038 = hxc_l_lookX;
        double hxc_l_tmp_load_result_n1039 = hxc_l_lookY;
        double hxc_l_tmp_load_result_n1040 = hxc_l_lookZ;
        bool hxc_l_tmp_load_result_n1041 = hxc_l_captured;
        bool hxc_l_tmp_load_result_n1042 = hxc_l_conversationOwnedInput;
        bool hxc_l_tmp_load_result_n1043 = hxc_l_cameraTogglePressed;
        double hxc_l_tmp_load_result_n1044 = hxc_l_lookYaw;
        double hxc_l_tmp_load_result_n1045 = hxc_l_lookPitch;
        bool hxc_l_tmp_load_result_n1046 = hxc_l_jumpPressed;
        struct hxc_caxecraft_domain_PlayerLookFrameOutcome hxc_l_tmp_call_result_n1049 = hxc_caxecraft_domain_PlayerCamera_advancePlayerLookFrame((struct hxc_caxecraft_domain_PlayerLookFrameInput){ .hxc_blockedByConversation = hxc_l_tmp_load_result_n1042, .hxc_captured = hxc_l_tmp_load_result_n1041, .hxc_jumpPressed = hxc_l_tmp_load_result_n1046, .hxc_jumpQueued = hxc_l_jumpQueued, .hxc_lookX = hxc_l_tmp_load_result_n1038, .hxc_lookY = hxc_l_tmp_load_result_n1039, .hxc_lookZ = hxc_l_tmp_load_result_n1040, .hxc_mode = hxc_l_tmp_load_result_n1037, .hxc_pitchDelta = hxc_l_tmp_load_result_n1045, .hxc_togglePressed = hxc_l_tmp_load_result_n1043, .hxc_yawDelta = hxc_l_tmp_load_result_n1044 });
        struct hxc_caxecraft_domain_PlayerLookFrameOutcome hxc_l_lookFrame = hxc_l_tmp_call_result_n1049;
        hxc_l_cameraMode = hxc_l_lookFrame.hxc_mode;
        hxc_l_lookX = hxc_l_lookFrame.hxc_lookX;
        hxc_l_lookY = hxc_l_lookFrame.hxc_lookY;
        hxc_l_lookZ = hxc_l_lookFrame.hxc_lookZ;
        hxc_l_jumpQueued = hxc_l_lookFrame.hxc_jumpQueued;
        bool hxc_l_tmp_load_result_n1055 = hxc_l_captured;
        bool hxc_l_tmp_short_circuit_result_n359 = hxc_l_tmp_load_result_n1055;
        if (hxc_l_tmp_load_result_n1055)
        {
          hxc_l_tmp_short_circuit_result_n359 = !hxc_l_conversationOwnedInput;
        }
        bool hxc_l_tmp_short_circuit_load_result_n1057 = hxc_l_tmp_short_circuit_result_n359;
        bool hxc_l_tmp_short_circuit_result_n360 = hxc_l_tmp_short_circuit_load_result_n1057;
        if (hxc_l_tmp_short_circuit_load_result_n1057)
        {
          hxc_l_tmp_short_circuit_result_n360 = !hxc_l_recapturedThisFrame;
        }
        bool hxc_l_tmp_short_circuit_load_result_n1059 = hxc_l_tmp_short_circuit_result_n360;
        bool hxc_l_tmp_short_circuit_result_n361 = hxc_l_tmp_short_circuit_load_result_n1059;
        if (hxc_l_tmp_short_circuit_load_result_n1059)
        {
          hxc_l_tmp_short_circuit_result_n361 = hxc_l_primaryPressed;
        }
        bool hxc_l_tmp_short_circuit_load_result_n1061 = hxc_l_tmp_short_circuit_result_n361;
        bool hxc_l_tmp_short_circuit_result_n362 = hxc_l_tmp_short_circuit_load_result_n1061;
        if (hxc_l_tmp_short_circuit_load_result_n1061)
        {
          hxc_l_tmp_short_circuit_result_n362 = hxc_l_selectedMode == 1;
        }
        bool hxc_l_tmp_short_circuit_load_result_n1063 = hxc_l_tmp_short_circuit_result_n362;
        bool hxc_l_tmp_short_circuit_result_n363 = hxc_l_tmp_short_circuit_load_result_n1063;
        if (hxc_l_tmp_short_circuit_load_result_n1063)
        {
          enum hxc_caxecraft_gameplay_ItemUse hxc_l_tmp_call_result_n1065 = hxc_caxecraft_gameplay_Inventory_selectedUse(hxc_l_inventory);
          hxc_l_tmp_short_circuit_result_n363 = hxc_l_tmp_call_result_n1065 == hxc_caxecraft_gameplay_ItemUse_MeleeSword;
        }
        if (hxc_l_tmp_short_circuit_result_n363)
        {
          hxc_l_swordQueued = true;
        }
        bool hxc_l_tmp_load_result_n1068 = hxc_l_captured;
        bool hxc_l_tmp_short_circuit_result_n364 = hxc_l_tmp_load_result_n1068;
        if (hxc_l_tmp_load_result_n1068)
        {
          hxc_l_tmp_short_circuit_result_n364 = !hxc_l_conversationOwnedInput;
        }
        bool hxc_l_tmp_short_circuit_load_result_n1070 = hxc_l_tmp_short_circuit_result_n364;
        bool hxc_l_tmp_short_circuit_result_n365 = hxc_l_tmp_short_circuit_load_result_n1070;
        if (hxc_l_tmp_short_circuit_load_result_n1070)
        {
          hxc_l_tmp_short_circuit_result_n365 = !hxc_l_recapturedThisFrame;
        }
        bool hxc_l_tmp_short_circuit_load_result_n1072 = hxc_l_tmp_short_circuit_result_n365;
        bool hxc_l_tmp_short_circuit_result_n366 = hxc_l_tmp_short_circuit_load_result_n1072;
        if (hxc_l_tmp_short_circuit_load_result_n1072)
        {
          bool hxc_l_tmp_load_result_n1073 = hxc_l_primaryPressed;
          bool hxc_l_tmp_short_circuit_result_n367 = hxc_l_tmp_load_result_n1073;
          if (!hxc_l_tmp_load_result_n1073)
          {
            hxc_l_tmp_short_circuit_result_n367 = hxc_l_secondaryPressed;
          }
          hxc_l_tmp_short_circuit_result_n366 = hxc_l_tmp_short_circuit_result_n367;
        }
        if (hxc_l_tmp_short_circuit_result_n366)
        {
          hxc_l_workQueued = true;
        }
        bool hxc_l_tmp_load_result_n1077 = hxc_l_paused;
        bool hxc_l_tmp_short_circuit_result_n368 = !hxc_l_tmp_load_result_n1077;
        if (!hxc_l_tmp_load_result_n1077)
        {
          hxc_l_tmp_short_circuit_result_n368 = !hxc_l_conversationOwnedInput;
        }
        if (hxc_l_tmp_short_circuit_result_n368)
        {
          double hxc_l_tmp_compound_load_result_n1080 = hxc_l_accumulator;
          hxc_l_accumulator = hxc_l_tmp_compound_load_result_n1080 + hxc_l_frameSeconds;
        }
        while (1)
        {
          bool hxc_l_tmp_load_result_n1082 = hxc_l_levelFault;
          bool hxc_l_tmp_short_circuit_result_n369 = !hxc_l_tmp_load_result_n1082;
          if (!hxc_l_tmp_load_result_n1082)
          {
            bool hxc_l_tmp_call_result_n1084 = hxc_caxecraft_app_AppScreen_pausesSimulation(hxc_l_screen);
            hxc_l_tmp_short_circuit_result_n369 = !hxc_l_tmp_call_result_n1084;
          }
          bool hxc_l_tmp_short_circuit_load_result_n1085 = hxc_l_tmp_short_circuit_result_n369;
          bool hxc_l_tmp_short_circuit_result_n370 = hxc_l_tmp_short_circuit_load_result_n1085;
          if (hxc_l_tmp_short_circuit_load_result_n1085)
          {
            hxc_l_tmp_short_circuit_result_n370 = !hxc_l_conversation.hxc_has_value;
          }
          bool hxc_l_tmp_short_circuit_load_result_n1087 = hxc_l_tmp_short_circuit_result_n370;
          bool hxc_l_tmp_short_circuit_result_n371 = hxc_l_tmp_short_circuit_load_result_n1087;
          if (hxc_l_tmp_short_circuit_load_result_n1087)
          {
            hxc_l_tmp_short_circuit_result_n371 = hxc_l_accumulator >= 0.05;
          }
          if (!hxc_l_tmp_short_circuit_result_n371)
          {
            break;
          }
          double hxc_l_tmp_load_result_n1090 = hxc_l_moveForward;
          double hxc_l_tmp_load_result_n1091 = hxc_l_lookX;
          double hxc_l_tmp_load_result_n1092 = hxc_l_moveRight;
          double hxc_l_moveX = hxc_l_tmp_load_result_n1090 * hxc_l_tmp_load_result_n1091 - hxc_l_tmp_load_result_n1092 * hxc_l_lookZ;
          double hxc_l_tmp_load_result_n1094 = hxc_l_moveForward;
          double hxc_l_tmp_load_result_n1095 = hxc_l_lookZ;
          double hxc_l_tmp_load_result_n1096 = hxc_l_moveRight;
          double hxc_l_moveZ = hxc_l_tmp_load_result_n1094 * hxc_l_tmp_load_result_n1095 + hxc_l_tmp_load_result_n1096 * hxc_l_lookX;
          double hxc_l_tmp_load_result_n1098 = hxc_l_moveForward;
          bool hxc_l_tmp_short_circuit_result_n374 = hxc_l_tmp_load_result_n1098 != 0.0;
          if (hxc_l_tmp_load_result_n1098 != 0.0)
          {
            hxc_l_tmp_short_circuit_result_n374 = hxc_l_moveRight != 0.0;
          }
          if (hxc_l_tmp_short_circuit_result_n374)
          {
            hxc_l_moveX = hxc_l_moveX * 0.7071067811865476;
            hxc_l_moveZ = hxc_l_moveZ * 0.7071067811865476;
          }
          int32_t hxc_l_tmp_load_result_n1103 = hxc_l_selectedMode;
          int32_t hxc_l_tmp_conditional_result_n376 = 0;
          if (hxc_l_tmp_load_result_n1103 == 1)
          {
            hxc_l_tmp_conditional_result_n376 = 1;
          }
          else
          {
            hxc_l_tmp_conditional_result_n376 = 0;
          }
          int32_t hxc_l_damagePolicy = hxc_l_tmp_conditional_result_n376;
          bool hxc_l_tmp_load_result_n1105 = hxc_l_jumpQueued;
          bool hxc_l_tmp_short_circuit_result_n378 = hxc_l_tmp_load_result_n1105;
          if (!hxc_l_tmp_load_result_n1105)
          {
            int32_t hxc_l_tmp_record_field_load_result_n1106 = hxc_l_character.hxc_aquatic.hxc_medium;
            bool hxc_l_tmp_short_circuit_result_n379 = hxc_l_tmp_record_field_load_result_n1106 != 0;
            if (hxc_l_tmp_record_field_load_result_n1106 != 0)
            {
              hxc_l_tmp_short_circuit_result_n379 = hxc_l_riseHeld;
            }
            hxc_l_tmp_short_circuit_result_n378 = hxc_l_tmp_short_circuit_result_n379;
          }
          bool hxc_l_rising = hxc_l_tmp_short_circuit_result_n378;
          struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1110 = hxc_l_session;
          hxc_l_gc_roots[459] = (const void *)hxc_l_tmp_load_result_n1110;
          if (hxc_l_tmp_load_result_n1110 == NULL)
          {
            abort();
          }
          double hxc_l_tmp_load_result_n1111 = hxc_l_moveX;
          double hxc_l_tmp_load_result_n1112 = hxc_l_moveZ;
          bool hxc_l_tmp_load_result_n1113 = hxc_l_rising;
          struct hxc_caxecraft_domain_CharacterIntent hxc_l_tmp_call_result_n1115 = hxc_caxecraft_domain_Aquatics_input(hxc_l_tmp_load_result_n1111, hxc_l_tmp_load_result_n1112, hxc_l_tmp_load_result_n1113, hxc_l_descendHeld);
          int32_t hxc_l_tmp_load_result_n1116 = hxc_l_damagePolicy;
          struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_field_inventory_owner_n381 = hxc_l_inventory;
          if (hxc_record_87f21908_retain(&hxc_l_tmp_record_field_inventory_owner_n381) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_l_tmp_instance_call_argument_0_owner_n382 = (struct hxc_caxecraft_domain_GameTickInput){ .hxc_damagePolicy = hxc_l_tmp_load_result_n1116, .hxc_intent = hxc_l_tmp_call_result_n1115, .hxc_inventory = hxc_l_tmp_record_field_inventory_owner_n381, .hxc_waterUpdateBudget = 64 };
          struct hxc_caxecraft_domain_GameTickResult hxc_l_tmp_instance_call_result_n1121 = hxc_caxecraft_domain_GameSession_tick(hxc_l_tmp_load_result_n1110, hxc_l_tmp_instance_call_argument_0_owner_n382);
          hxc_l_gameTick = hxc_l_tmp_instance_call_result_n1121;
          hxc_l_character = hxc_l_gameTick.hxc_character;
          struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owner_n383 = hxc_l_gameTick.hxc_inventory;
          if (hxc_record_87f21908_retain(&hxc_l_tmp_record_assignment_replacement_owner_n383) != HXC_STATUS_OK)
          {
            abort();
          }
          struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owned_load_result_n1124 = hxc_l_tmp_record_assignment_replacement_owner_n383;
          hxc_record_87f21908_destroy(&hxc_l_inventory);
          hxc_l_inventory = hxc_l_tmp_record_assignment_replacement_owned_load_result_n1124;
          int32_t hxc_l_g_hba444a40a211 = 0;
          hxc_l_g1_h8e07fb22694c = hxc_l_gameTick.hxc_itemDrops;
          if (hxc_array_ref_retain(hxc_l_g1_h8e07fb22694c) != HXC_STATUS_OK)
          {
            abort();
          }
          while (1)
          {
            int32_t hxc_l_tmp_load_result_n1126 = hxc_l_g_hba444a40a211;
            int32_t hxc_l_tmp_array_length_result_n1128;
            if (hxc_array_ref_length(hxc_l_g1_h8e07fb22694c, &hxc_l_tmp_array_length_result_n1128) != HXC_STATUS_OK)
            {
              abort();
            }
            if (!(hxc_l_tmp_load_result_n1126 < hxc_l_tmp_array_length_result_n1128))
            {
              break;
            }
            struct hxc_array_ref *hxc_l_tmp_load_result_n1129 = hxc_l_g1_h8e07fb22694c;
            struct hxc_caxecraft_gameplay_ItemDropState hxc_l_tmp_array_get_result_n1131;
            if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n1129, (size_t)hxc_l_g_hba444a40a211, &hxc_l_tmp_array_get_result_n1131) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_tmp_array_element_owner_n387 = hxc_l_tmp_array_get_result_n1131;
            hxc_l_drop_he9097399d83c = hxc_l_tmp_array_element_owner_n387;
            if (hxc_record_aadcc2cb_retain(&hxc_l_drop_he9097399d83c) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_g_hba444a40a211 = hxc_i32_add_wrapping(hxc_l_g_hba444a40a211, 1);
            struct hxc_array_ref *hxc_l_tmp_load_result_n1134 = hxc_l_itemDrops;
            struct hxc_array_ref *hxc_l_tmp_call_result_n1136 = hxc_caxecraft_gameplay_ItemDrop_withDrop(hxc_l_tmp_load_result_n1134, hxc_l_drop_he9097399d83c);
            if (hxc_array_ref_release(hxc_l_itemDrops) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_itemDrops = hxc_l_tmp_call_result_n1136;
            hxc_record_aadcc2cb_destroy(&hxc_l_drop_he9097399d83c);
            hxc_array_7ef113d8_element_destroy(NULL, &hxc_l_tmp_array_element_owner_n387);
          }
          struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1137 = hxc_l_session;
          hxc_l_gc_roots[460] = (const void *)hxc_l_tmp_load_result_n1137;
          if (hxc_l_tmp_load_result_n1137 == NULL)
          {
            abort();
          }
          struct hxc_array_ref *hxc_l_tmp_instance_call_result_n1139 = hxc_caxecraft_domain_GameSession_settleGifts(hxc_l_tmp_load_result_n1137, hxc_l_itemDrops);
          if (hxc_array_ref_release(hxc_l_itemDrops) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_l_itemDrops = hxc_l_tmp_instance_call_result_n1139;
          struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1140 = hxc_l_session;
          hxc_l_gc_roots[461] = (const void *)hxc_l_tmp_load_result_n1140;
          double hxc_l_tmp_load_result_n1141 = hxc_l_lookX;
          double hxc_l_tmp_load_result_n1142 = hxc_l_lookZ;
          hxc_caxecraft_domain_GameSession_stepCompanion(hxc_l_tmp_load_result_n1140, hxc_l_tmp_load_result_n1141, hxc_l_tmp_load_result_n1142, hxc_l_workQueued);
          hxc_l_workQueued = false;
          hxc_l_flow = hxc_l_gameTick.hxc_flow;
          if (hxc_optional_34701df8_retain(&hxc_l_flow) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_l_flow.hxc_has_value)
          {
            enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n1146 = hxc_l_screen;
            bool hxc_l_tmp_short_circuit_result_n389 = hxc_l_tmp_load_result_n1146 == hxc_caxecraft_app_AppScreen_EditorTestPlay;
            if (hxc_l_tmp_load_result_n1146 == hxc_caxecraft_app_AppScreen_EditorTestPlay)
            {
              hxc_l_gc_roots[462] = (const void *)hxc_l_editorScreen;
              hxc_l_gc_roots[463] = (const void *)NULL;
              hxc_l_tmp_short_circuit_result_n389 = hxc_l_editorScreen != NULL;
            }
            if (hxc_l_tmp_short_circuit_result_n389)
            {
              struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n1150 = hxc_l_editorScreen;
              hxc_l_gc_roots[464] = (const void *)hxc_l_tmp_load_result_n1150;
              if (hxc_l_tmp_load_result_n1150 == NULL)
              {
                abort();
              }
              struct hxc_optional_caxecraft_scenario_FlowTickResult hxc_l_tmp_load_result_n1151 = hxc_l_flow;
              if (!hxc_l_tmp_load_result_n1151.hxc_has_value)
              {
                abort();
              }
              hxc_caxecraft_app_CaxecraftEditorScreen_observeFlowTrace(hxc_l_tmp_load_result_n1150, hxc_l_tmp_load_result_n1151.hxc_value.hxc_trace);
            }
            struct hxc_optional_caxecraft_scenario_FlowTickResult hxc_l_tmp_load_result_n1154 = hxc_l_flow;
            if (!hxc_l_tmp_load_result_n1154.hxc_has_value)
            {
              abort();
            }
            hxc_l_failure = hxc_l_tmp_load_result_n1154.hxc_value.hxc_failure;
            if (hxc_optional_6514a383_retain(&hxc_l_failure) != HXC_STATUS_OK)
            {
              abort();
            }
            if (hxc_l_failure.hxc_has_value)
            {
              struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_static_call_argument_0_n391 = hxc_l_levelProblems;
              struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_tmp_load_result_n1159 = hxc_l_failure;
              if (!hxc_l_tmp_load_result_n1159.hxc_has_value)
              {
                abort();
              }
              struct hxc_caxecraft_scenario_FlowFailure hxc_l_tmp_enum_payload_0_owner_n392 = hxc_l_tmp_load_result_n1159.hxc_value;
              if (hxc_record_74cb1b98_retain(&hxc_l_tmp_enum_payload_0_owner_n392) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_l_tmp_static_call_argument_1_owner_n393 = (struct hxc_caxecraft_app_LevelProblem){ .hxc_tag = hxc_caxecraft_app_LevelProblem_RulesStopped, .hxc_payload.hxc_RulesStopped.hxc_failure = hxc_l_tmp_enum_payload_0_owner_n392 };
              struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_n394 = hxc_l_tmp_static_call_argument_1_owner_n393;
              enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n1164 = hxc_l_screen;
              hxc_string hxc_l_tmp_conditional_managed_result_n395 = { 0 };
              if (hxc_l_tmp_load_result_n1164 == hxc_caxecraft_app_AppScreen_EditorTestPlay)
              {
                hxc_l_tmp_conditional_managed_result_n395 = (hxc_string){ (const uint8_t *)"editor Test Play", 16, true, NULL };
                if (hxc_string_retain(hxc_l_tmp_conditional_managed_result_n395) != HXC_STATUS_OK)
                {
                  abort();
                }
              }
              else
              {
                hxc_l_tmp_conditional_managed_result_n395 = hxc_l_levelLabel;
                if (hxc_string_retain(hxc_l_tmp_conditional_managed_result_n395) != HXC_STATUS_OK)
                {
                  abort();
                }
              }
              hxc_string hxc_l_tmp_conditional_managed_move_result_n1167 = hxc_l_tmp_conditional_managed_result_n395;
              hxc_l_tmp_static_call_argument_2_owner_n396 = hxc_l_tmp_conditional_managed_move_result_n1167;
              hxc_string hxc_l_tmp_static_call_argument_2_borrow_result_n1168 = hxc_l_tmp_static_call_argument_2_owner_n396;
              struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n1169 = hxc_l_uiCatalog;
              hxc_l_gc_roots[465] = (const void *)hxc_l_tmp_load_result_n1169;
              struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_static_call_argument_0_load_result_n1170 = hxc_l_tmp_static_call_argument_0_n391;
              hxc_caxecraft_app_CaxecraftApp_showLevelProblem(hxc_l_tmp_static_call_argument_0_load_result_n1170, hxc_l_tmp_static_call_argument_1_n394, hxc_l_tmp_static_call_argument_2_borrow_result_n1168, hxc_l_tmp_load_result_n1169);
              if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n396) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_enum_d1b7194a_destroy(&hxc_l_tmp_static_call_argument_1_owner_n393);
            }
            struct hxc_optional_caxecraft_scenario_FlowTickResult hxc_l_tmp_load_result_n1172 = hxc_l_flow;
            if (!hxc_l_tmp_load_result_n1172.hxc_has_value)
            {
              abort();
            }
            int32_t hxc_l_tmp_array_length_result_n1175;
            if (hxc_array_ref_length(hxc_l_tmp_load_result_n1172.hxc_value.hxc_diagnostics, &hxc_l_tmp_array_length_result_n1175) != HXC_STATUS_OK)
            {
              abort();
            }
            if (hxc_l_tmp_array_length_result_n1175 == 0)
            {
              int32_t hxc_l_g_hcc7687b96741 = 0;
              struct hxc_optional_caxecraft_scenario_FlowTickResult hxc_l_tmp_load_result_n1176 = hxc_l_flow;
              if (!hxc_l_tmp_load_result_n1176.hxc_has_value)
              {
                abort();
              }
              hxc_l_g1_h1e11531c75ac = hxc_l_tmp_load_result_n1176.hxc_value.hxc_presentation;
              if (hxc_array_ref_retain(hxc_l_g1_h1e11531c75ac) != HXC_STATUS_OK)
              {
                abort();
              }
              while (1)
              {
                int32_t hxc_l_tmp_load_result_n1179 = hxc_l_g_hcc7687b96741;
                int32_t hxc_l_tmp_array_length_result_n1181;
                if (hxc_array_ref_length(hxc_l_g1_h1e11531c75ac, &hxc_l_tmp_array_length_result_n1181) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (!(hxc_l_tmp_load_result_n1179 < hxc_l_tmp_array_length_result_n1181))
                {
                  break;
                }
                struct hxc_array_ref *hxc_l_tmp_load_result_n1182 = hxc_l_g1_h1e11531c75ac;
                struct hxc_caxecraft_scenario_FlowPresentationEvent hxc_l_tmp_array_get_result_n1184;
                if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n1182, (size_t)hxc_l_g_hcc7687b96741, &hxc_l_tmp_array_get_result_n1184) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_l_tmp_array_element_owner_n400 = hxc_l_tmp_array_get_result_n1184;
                hxc_l_event_h789bbda8849d = hxc_l_tmp_array_element_owner_n400;
                if (hxc_enum_147eda7c_retain(&hxc_l_event_h789bbda8849d) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_l_g_hcc7687b96741 = hxc_i32_add_wrapping(hxc_l_g_hcc7687b96741, 1);
                switch (hxc_l_event_h789bbda8849d.hxc_tag) {
                  case hxc_caxecraft_scenario_FlowPresentationEvent_DialogueRequested:
                    {
                      if (hxc_l_event_h789bbda8849d.hxc_tag != hxc_caxecraft_scenario_FlowPresentationEvent_DialogueRequested)
                      {
                        abort();
                      }
                      hxc_string hxc_l_tmp_enum_payload_project_n1189 = hxc_l_event_h789bbda8849d.hxc_payload.hxc_DialogueRequested.hxc_id;
                      hxc_l_id_h98d810300769 = hxc_l_tmp_enum_payload_project_n1189;
                      if (hxc_string_retain(hxc_l_id_h98d810300769) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_string hxc_l_tmp_string_assignment_replacement_owner_n402 = hxc_l_id_h98d810300769;
                      if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n402) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n1191 = hxc_l_tmp_string_assignment_replacement_owner_n402;
                      if (hxc_string_release(&hxc_l_activeDialogue) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_l_activeDialogue = hxc_l_tmp_string_assignment_replacement_owned_load_result_n1191;
                      struct hxc_caxecraft_app_ConversationState hxc_l_tmp_call_result_n1192 = hxc_caxecraft_app_ConversationFlow_beginConversation();
                      hxc_l_conversation = (struct hxc_optional_caxecraft_app_ConversationState){ .hxc_has_value = true, .hxc_value = hxc_l_tmp_call_result_n1192 };
                      if (hxc_string_release(&hxc_l_id_h98d810300769) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      break;
                    }
                  case hxc_caxecraft_scenario_FlowPresentationEvent_JournalAdded:
                    {
                      if (hxc_l_event_h789bbda8849d.hxc_tag != hxc_caxecraft_scenario_FlowPresentationEvent_JournalAdded)
                      {
                        abort();
                      }
                      hxc_string hxc_l_tmp_enum_payload_project_n1195 = hxc_l_event_h789bbda8849d.hxc_payload.hxc_JournalAdded.hxc_id;
                      hxc_l_id_h3ab715f982f5 = hxc_l_tmp_enum_payload_project_n1195;
                      if (hxc_string_retain(hxc_l_id_h3ab715f982f5) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_string hxc_l_tmp_string_assignment_replacement_owner_n404 = hxc_l_id_h3ab715f982f5;
                      if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n404) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n1197 = hxc_l_tmp_string_assignment_replacement_owner_n404;
                      if (hxc_string_release(&hxc_l_latestJournalId) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_l_latestJournalId = hxc_l_tmp_string_assignment_replacement_owned_load_result_n1197;
                      if (hxc_string_release(&hxc_l_id_h3ab715f982f5) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      break;
                    }
                  case hxc_caxecraft_scenario_FlowPresentationEvent_ObjectiveChanged:
                    {
                      if (hxc_l_event_h789bbda8849d.hxc_tag != hxc_caxecraft_scenario_FlowPresentationEvent_ObjectiveChanged)
                      {
                        abort();
                      }
                      enum hxc_caxecraft_scenario_ObjectiveState hxc_l_tmp_enum_payload_project_n1199 = hxc_l_event_h789bbda8849d.hxc_payload.hxc_ObjectiveChanged.hxc_value;
                      if (hxc_l_tmp_enum_payload_project_n1199 == hxc_caxecraft_scenario_ObjectiveState_Complete)
                      {
                        struct hxc_caxecraft_audio_GameAudio *hxc_l_tmp_load_result_n1200 = hxc_l_audio;
                        hxc_l_gc_roots[467] = (const void *)hxc_l_tmp_load_result_n1200;
                        if (hxc_l_tmp_load_result_n1200 == NULL)
                        {
                          abort();
                        }
                        hxc_caxecraft_audio_GameAudio_play(hxc_l_tmp_load_result_n1200, (hxc_string){ (const uint8_t *)"goal", 4, true, NULL });
                        struct hxc_caxecraft_app_ShortSigns *hxc_l_tmp_load_result_n1201 = hxc_l_shortSigns;
                        if (hxc_l_tmp_load_result_n1201 == NULL)
                        {
                          abort();
                        }
                        hxc_caxecraft_app_ShortSigns_goalReached(hxc_l_tmp_load_result_n1201);
                      }
                      break;
                    }
                  case hxc_caxecraft_scenario_FlowPresentationEvent_EffectRequested:
                    {
                      if (hxc_l_event_h789bbda8849d.hxc_tag != hxc_caxecraft_scenario_FlowPresentationEvent_EffectRequested)
                      {
                        abort();
                      }
                      hxc_string hxc_l_tmp_enum_payload_project_n1203 = hxc_l_event_h789bbda8849d.hxc_payload.hxc_EffectRequested.hxc_effect;
                      hxc_l_effect = hxc_l_tmp_enum_payload_project_n1203;
                      if (hxc_string_retain(hxc_l_effect) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      struct hxc_caxecraft_audio_GameAudio *hxc_l_tmp_load_result_n1204 = hxc_l_audio;
                      hxc_l_gc_roots[466] = (const void *)hxc_l_tmp_load_result_n1204;
                      if (hxc_l_tmp_load_result_n1204 == NULL)
                      {
                        abort();
                      }
                      hxc_caxecraft_audio_GameAudio_playEffect(hxc_l_tmp_load_result_n1204, hxc_l_effect);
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
                hxc_enum_147eda7c_destroy(&hxc_l_event_h789bbda8849d);
                hxc_array_ce94fc36_element_destroy(NULL, &hxc_l_tmp_array_element_owner_n400);
              }
              struct hxc_optional_caxecraft_scenario_FlowTickResult hxc_l_tmp_load_result_n1206 = hxc_l_flow;
              if (!hxc_l_tmp_load_result_n1206.hxc_has_value)
              {
                abort();
              }
              hxc_string hxc_l_tmp_string_assignment_replacement_owner_n406 = hxc_l_tmp_load_result_n1206.hxc_value.hxc_activeObjective;
              if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n406) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n1209 = hxc_l_tmp_string_assignment_replacement_owner_n406;
              if (hxc_string_release(&hxc_l_currentObjectiveId) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_l_currentObjectiveId = hxc_l_tmp_string_assignment_replacement_owned_load_result_n1209;
              if (hxc_array_ref_release(hxc_l_g1_h1e11531c75ac) != HXC_STATUS_OK)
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
          bool hxc_l_tmp_string_null_equality_result_n408 = hxc_l_exit.data != NULL;
          if (hxc_l_tmp_string_null_equality_result_n408)
          {
            if (hxc_l_screen == hxc_caxecraft_app_AppScreen_EditorTestPlay)
            {
              struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n1215 = hxc_l_levelProblems;
              hxc_string hxc_l_tmp_enum_payload_0_owner_n409 = hxc_l_exit;
              if (hxc_string_retain(hxc_l_tmp_enum_payload_0_owner_n409) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_l_tmp_static_call_argument_1_owner_n410 = (struct hxc_caxecraft_app_LevelProblem){ .hxc_tag = hxc_caxecraft_app_LevelProblem_ExitInTestPlay, .hxc_payload.hxc_ExitInTestPlay.hxc_exit = hxc_l_tmp_enum_payload_0_owner_n409 };
              struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_borrow_result_n1219 = hxc_l_tmp_static_call_argument_1_owner_n410;
              hxc_l_gc_roots[468] = (const void *)hxc_l_uiCatalog;
              hxc_caxecraft_app_CaxecraftApp_showLevelProblem(hxc_l_tmp_load_result_n1215, hxc_l_tmp_static_call_argument_1_borrow_result_n1219, (hxc_string){ (const uint8_t *)"editor Test Play", 16, true, NULL }, hxc_l_uiCatalog);
              hxc_enum_d1b7194a_destroy(&hxc_l_tmp_static_call_argument_1_owner_n410);
            }
            else
            {
              int32_t hxc_l_tmp_load_result_n1221 = hxc_l_selectedMode;
              bool hxc_l_tmp_short_circuit_result_n411 = hxc_l_tmp_load_result_n1221 != 1;
              if (!(hxc_l_tmp_load_result_n1221 != 1))
              {
                bool hxc_l_tmp_call_result_n1223 = hxc_caxecraft_app_AppScreen_acceptsCampaignExit(hxc_l_screen);
                hxc_l_tmp_short_circuit_result_n411 = !hxc_l_tmp_call_result_n1223;
              }
              if (hxc_l_tmp_short_circuit_result_n411)
              {
                hxc_string hxc_l_tmp_string_concat_result_n1226 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                if (hxc_string_concat_ref((hxc_string){ (const uint8_t *)"caxecraft: ignored campaign exit outside active Adventure play: ", 64, true, NULL }, hxc_l_exit, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n1226) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_l_tmp_sys_println_string_argument_owner_n412 = hxc_l_tmp_string_concat_result_n1226;
                if (hxc_io_println(hxc_l_tmp_sys_println_string_argument_owner_n412) != HXC_STATUS_OK)
                {
                  if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n412) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  if (hxc_string_release(&hxc_l_exit) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_optional_34701df8_destroy(&hxc_l_flow);
                  if (hxc_array_ref_release(hxc_l_g1_h8e07fb22694c) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_record_e2727b0d_destroy(&hxc_l_gameTick);
                  hxc_record_07303bf4_destroy(&hxc_l_tmp_instance_call_argument_0_owner_n382);
                  hxc_enum_59188943_destroy(&hxc_l_editorActionForFrame);
                  hxc_record_afcab840_destroy(&hxc_l_initialView);
                  hxc_optional_ec65b701_destroy(&hxc_l_tmp_object_storage_n140.hxc_shown);
                  hxc_record_afcab840_destroy(&hxc_l_initialPresentation);
                  hxc_record_c4001759_destroy(&hxc_l_adventureStart);
                  hxc_record_c4001759_destroy(&hxc_l_presentStart);
                  hxc_record_afcab840_destroy(&hxc_l_tmp_static_call_argument_0_owner_n99);
                  if (hxc_array_ref_release(hxc_l_itemDrops) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  if (hxc_array_ref_release(hxc_l_enemies) != HXC_STATUS_OK)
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
                  hxc_enum_2c0e695d_destroy(&hxc_l_tmp_static_call_argument_0_owner_n90);
                  if (hxc_string_release(&hxc_l_currentObjectiveId) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  if (hxc_string_release(&hxc_l_latestJournalId) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  if (hxc_string_release(&hxc_l_activeDialogue) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_record_87f21908_destroy(&hxc_l_inventory);
                  if (hxc_array_ref_release(hxc_l_tmp_object_storage_n80.hxc_stateStartTicks) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  if (hxc_array_ref_release(hxc_l_tmp_object_storage_n80.hxc_stateIds) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  if (hxc_array_ref_release(hxc_l_tmp_object_storage_n80.hxc_objectIds) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_record_f6127605_destroy(&hxc_l_receipt);
                  if (hxc_string_release(&hxc_l_levelLabel) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_enum_4b68fff2_destroy(&hxc_l_g_hd92ee3760305);
                  if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_optional_0b09f110_destroy(&hxc_l_activeEditorTestPlay);
                  hxc_record_f6127605_destroy(&hxc_l_tmp_record_field_logicalPath_receiver_owner_n15);
                  hxc_enum_fcb4401b_destroy(&hxc_l_g_h14daa0fd57c5);
                  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  abort();
                }
                if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n412) != HXC_STATUS_OK)
                {
                  abort();
                }
              }
              else
              {
                struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n1228 = hxc_l_campaign;
                hxc_l_gc_roots[469] = (const void *)hxc_l_tmp_load_result_n1228;
                struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n1229 = hxc_l_campaignLevel;
                hxc_l_gc_roots[470] = (const void *)hxc_l_tmp_load_result_n1229;
                struct hxc_caxecraft_app_CampaignExitResolution hxc_l_tmp_call_result_n1231 = hxc_caxecraft_app_LevelProblem_resolveCampaignExit(hxc_l_tmp_load_result_n1228, hxc_l_tmp_load_result_n1229, hxc_l_exit);
                hxc_l_gc_roots[471] = hxc_l_tmp_call_result_n1231.hxc_tag == hxc_caxecraft_app_CampaignExitResolution_ExitLeadsTo ? (const void *)hxc_l_tmp_call_result_n1231.hxc_payload.hxc_ExitLeadsTo.hxc_transition : NULL;
                hxc_l_gc_roots[472] = hxc_l_tmp_call_result_n1231.hxc_tag == hxc_caxecraft_app_CampaignExitResolution_ExitLeadsTo ? (const void *)hxc_l_tmp_call_result_n1231.hxc_payload.hxc_ExitLeadsTo.hxc_level : NULL;
                hxc_l_g_hc8ec7b359186 = hxc_l_tmp_call_result_n1231;
                hxc_l_gc_roots[473] = hxc_l_g_hc8ec7b359186.hxc_tag == hxc_caxecraft_app_CampaignExitResolution_ExitLeadsTo ? (const void *)hxc_l_g_hc8ec7b359186.hxc_payload.hxc_ExitLeadsTo.hxc_transition : NULL;
                hxc_l_gc_roots[474] = hxc_l_g_hc8ec7b359186.hxc_tag == hxc_caxecraft_app_CampaignExitResolution_ExitLeadsTo ? (const void *)hxc_l_g_hc8ec7b359186.hxc_payload.hxc_ExitLeadsTo.hxc_level : NULL;
                switch (hxc_l_g_hc8ec7b359186.hxc_tag) {
                  case hxc_caxecraft_app_CampaignExitResolution_ExitLeadsTo:
                    {
                      hxc_l_gc_roots[475] = hxc_l_g_hc8ec7b359186.hxc_tag == hxc_caxecraft_app_CampaignExitResolution_ExitLeadsTo ? (const void *)hxc_l_g_hc8ec7b359186.hxc_payload.hxc_ExitLeadsTo.hxc_transition : NULL;
                      hxc_l_gc_roots[476] = hxc_l_g_hc8ec7b359186.hxc_tag == hxc_caxecraft_app_CampaignExitResolution_ExitLeadsTo ? (const void *)hxc_l_g_hc8ec7b359186.hxc_payload.hxc_ExitLeadsTo.hxc_level : NULL;
                      if (hxc_l_g_hc8ec7b359186.hxc_tag != hxc_caxecraft_app_CampaignExitResolution_ExitLeadsTo)
                      {
                        abort();
                      }
                      struct hxc_caxecraft_content_CampaignTransition *hxc_l_tmp_enum_payload_project_n1234 = hxc_l_g_hc8ec7b359186.hxc_payload.hxc_ExitLeadsTo.hxc_transition;
                      hxc_l_gc_roots[477] = (const void *)hxc_l_tmp_enum_payload_project_n1234;
                      struct hxc_caxecraft_content_CampaignTransition *hxc_l_transition_h39fdb0d964e2 = hxc_l_tmp_enum_payload_project_n1234;
                      hxc_l_gc_roots[478] = hxc_l_g_hc8ec7b359186.hxc_tag == hxc_caxecraft_app_CampaignExitResolution_ExitLeadsTo ? (const void *)hxc_l_g_hc8ec7b359186.hxc_payload.hxc_ExitLeadsTo.hxc_transition : NULL;
                      hxc_l_gc_roots[479] = hxc_l_g_hc8ec7b359186.hxc_tag == hxc_caxecraft_app_CampaignExitResolution_ExitLeadsTo ? (const void *)hxc_l_g_hc8ec7b359186.hxc_payload.hxc_ExitLeadsTo.hxc_level : NULL;
                      if (hxc_l_g_hc8ec7b359186.hxc_tag != hxc_caxecraft_app_CampaignExitResolution_ExitLeadsTo)
                      {
                        abort();
                      }
                      struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_enum_payload_project_n1236 = hxc_l_g_hc8ec7b359186.hxc_payload.hxc_ExitLeadsTo.hxc_level;
                      hxc_l_gc_roots[480] = (const void *)hxc_l_tmp_enum_payload_project_n1236;
                      struct hxc_caxecraft_content_CampaignLevel *hxc_l_nextLevel = hxc_l_tmp_enum_payload_project_n1236;
                      hxc_l_gc_roots[481] = (const void *)hxc_l_preparedPortal;
                      struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_portal_h3efc1da5059d = hxc_l_preparedPortal;
                      struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_tmp_load_result_n1238 = hxc_l_portal_h3efc1da5059d;
                      hxc_l_gc_roots[482] = (const void *)hxc_l_tmp_load_result_n1238;
                      hxc_l_gc_roots[483] = (const void *)NULL;
                      bool hxc_l_tmp_short_circuit_result_n417 = hxc_l_tmp_load_result_n1238 != NULL;
                      if (hxc_l_tmp_load_result_n1238 != NULL)
                      {
                        hxc_l_gc_roots[488] = (const void *)hxc_l_portal_h3efc1da5059d;
                        struct hxc_caxecraft_content_CampaignTransition *hxc_l_tmp_class_field_load_result_n1240 = (*hxc_l_portal_h3efc1da5059d).hxc_transitionValue;
                        hxc_l_gc_roots[489] = (const void *)hxc_l_tmp_class_field_load_result_n1240;
                        if (hxc_l_tmp_class_field_load_result_n1240 == NULL)
                        {
                          abort();
                        }
                        hxc_string hxc_l_tmp_class_field_load_result_n1241 = (*hxc_l_tmp_class_field_load_result_n1240).hxc_exit;
                        struct hxc_caxecraft_content_CampaignTransition *hxc_l_tmp_load_result_n1242 = hxc_l_transition_h39fdb0d964e2;
                        hxc_l_gc_roots[490] = (const void *)hxc_l_tmp_load_result_n1242;
                        if (hxc_l_tmp_load_result_n1242 == NULL)
                        {
                          abort();
                        }
                        hxc_string hxc_l_tmp_class_field_load_result_n1243 = (*hxc_l_tmp_load_result_n1242).hxc_exit;
                        bool hxc_l_tmp_string_equality_result_n418 = hxc_l_tmp_class_field_load_result_n1241.data == NULL || hxc_l_tmp_class_field_load_result_n1243.data == NULL ? hxc_l_tmp_class_field_load_result_n1241.data == hxc_l_tmp_class_field_load_result_n1243.data : hxc_l_tmp_class_field_load_result_n1241.byte_length == hxc_l_tmp_class_field_load_result_n1243.byte_length && (hxc_l_tmp_class_field_load_result_n1241.byte_length == 0 || memcmp(hxc_l_tmp_class_field_load_result_n1241.data, hxc_l_tmp_class_field_load_result_n1243.data, hxc_l_tmp_class_field_load_result_n1241.byte_length) == 0);
                        bool hxc_l_tmp_string_equality_result_result_n1245 = hxc_l_tmp_string_equality_result_n418;
                        bool hxc_l_tmp_short_circuit_result_n419 = hxc_l_tmp_string_equality_result_result_n1245;
                        if (hxc_l_tmp_string_equality_result_result_n1245)
                        {
                          hxc_l_gc_roots[491] = (const void *)hxc_l_portal_h3efc1da5059d;
                          struct hxc_caxecraft_content_CampaignTransition *hxc_l_tmp_class_field_load_result_n1247 = (*hxc_l_portal_h3efc1da5059d).hxc_transitionValue;
                          hxc_l_gc_roots[492] = (const void *)hxc_l_tmp_class_field_load_result_n1247;
                          if (hxc_l_tmp_class_field_load_result_n1247 == NULL)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_class_field_load_result_n1248 = (*hxc_l_tmp_class_field_load_result_n1247).hxc_sourceLevel;
                          struct hxc_caxecraft_content_CampaignTransition *hxc_l_tmp_load_result_n1249 = hxc_l_transition_h39fdb0d964e2;
                          hxc_l_gc_roots[493] = (const void *)hxc_l_tmp_load_result_n1249;
                          if (hxc_l_tmp_load_result_n1249 == NULL)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_class_field_load_result_n1250 = (*hxc_l_tmp_load_result_n1249).hxc_sourceLevel;
                          bool hxc_l_tmp_string_equality_result_n420 = hxc_l_tmp_class_field_load_result_n1248.data == NULL || hxc_l_tmp_class_field_load_result_n1250.data == NULL ? hxc_l_tmp_class_field_load_result_n1248.data == hxc_l_tmp_class_field_load_result_n1250.data : hxc_l_tmp_class_field_load_result_n1248.byte_length == hxc_l_tmp_class_field_load_result_n1250.byte_length && (hxc_l_tmp_class_field_load_result_n1248.byte_length == 0 || memcmp(hxc_l_tmp_class_field_load_result_n1248.data, hxc_l_tmp_class_field_load_result_n1250.data, hxc_l_tmp_class_field_load_result_n1248.byte_length) == 0);
                          hxc_l_tmp_short_circuit_result_n419 = hxc_l_tmp_string_equality_result_n420;
                        }
                        bool hxc_l_tmp_short_circuit_load_result_n1253 = hxc_l_tmp_short_circuit_result_n419;
                        bool hxc_l_tmp_short_circuit_result_n421 = hxc_l_tmp_short_circuit_load_result_n1253;
                        if (hxc_l_tmp_short_circuit_load_result_n1253)
                        {
                          hxc_l_gc_roots[494] = (const void *)hxc_l_portal_h3efc1da5059d;
                          struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_class_field_load_result_n1255 = (*hxc_l_portal_h3efc1da5059d).hxc_destinationValue;
                          hxc_l_gc_roots[495] = (const void *)hxc_l_tmp_class_field_load_result_n1255;
                          if (hxc_l_tmp_class_field_load_result_n1255 == NULL)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_class_field_load_result_n1256 = (*hxc_l_tmp_class_field_load_result_n1255).hxc_id;
                          struct hxc_caxecraft_content_CampaignTransition *hxc_l_tmp_load_result_n1257 = hxc_l_transition_h39fdb0d964e2;
                          hxc_l_gc_roots[496] = (const void *)hxc_l_tmp_load_result_n1257;
                          if (hxc_l_tmp_load_result_n1257 == NULL)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_class_field_load_result_n1258 = (*hxc_l_tmp_load_result_n1257).hxc_destinationLevel;
                          bool hxc_l_tmp_string_equality_result_n422 = hxc_l_tmp_class_field_load_result_n1256.data == NULL || hxc_l_tmp_class_field_load_result_n1258.data == NULL ? hxc_l_tmp_class_field_load_result_n1256.data == hxc_l_tmp_class_field_load_result_n1258.data : hxc_l_tmp_class_field_load_result_n1256.byte_length == hxc_l_tmp_class_field_load_result_n1258.byte_length && (hxc_l_tmp_class_field_load_result_n1256.byte_length == 0 || memcmp(hxc_l_tmp_class_field_load_result_n1256.data, hxc_l_tmp_class_field_load_result_n1258.data, hxc_l_tmp_class_field_load_result_n1256.byte_length) == 0);
                          hxc_l_tmp_short_circuit_result_n421 = hxc_l_tmp_string_equality_result_n422;
                        }
                        hxc_l_tmp_short_circuit_result_n417 = hxc_l_tmp_short_circuit_result_n421;
                      }
                      if (hxc_l_tmp_short_circuit_result_n417)
                      {
                        hxc_l_gc_roots[497] = (const void *)hxc_l_portal_h3efc1da5059d;
                        hxc_l_pendingCampaignPortal = hxc_l_portal_h3efc1da5059d;
                        hxc_l_gc_roots[498] = (const void *)NULL;
                        hxc_l_preparedPortal = NULL;
                      }
                      else
                      {
                        hxc_l_gc_roots[499] = (const void *)hxc_l_nextLevel;
                        hxc_l_pendingCampaignLevel = hxc_l_nextLevel;
                        struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n1265 = hxc_l_nextLevel;
                        hxc_l_gc_roots[500] = (const void *)hxc_l_tmp_load_result_n1265;
                        if (hxc_l_tmp_load_result_n1265 == NULL)
                        {
                          abort();
                        }
                        hxc_string hxc_l_tmp_class_field_load_result_n1266 = (*hxc_l_tmp_load_result_n1265).hxc_id;
                        hxc_string hxc_l_tmp_string_assignment_replacement_owner_n423 = hxc_l_tmp_class_field_load_result_n1266;
                        if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n423) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n1267 = hxc_l_tmp_string_assignment_replacement_owner_n423;
                        if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        hxc_l_pendingCampaignLabel = hxc_l_tmp_string_assignment_replacement_owned_load_result_n1267;
                        hxc_l_loadingFramePresented = false;
                        enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n1269 = hxc_caxecraft_app_AppScreen_beginLoading(hxc_l_screen);
                        hxc_l_screen = hxc_l_tmp_call_result_n1269;
                        EnableCursor();
                      }
                      hxc_l_accumulator = 0.0;
                      hxc_l_jumpQueued = false;
                      break;
                    }
                  case hxc_caxecraft_app_CampaignExitResolution_ExitUnavailable:
                    {
                      hxc_l_gc_roots[484] = hxc_l_g_hc8ec7b359186.hxc_tag == hxc_caxecraft_app_CampaignExitResolution_ExitLeadsTo ? (const void *)hxc_l_g_hc8ec7b359186.hxc_payload.hxc_ExitLeadsTo.hxc_transition : NULL;
                      hxc_l_gc_roots[485] = hxc_l_g_hc8ec7b359186.hxc_tag == hxc_caxecraft_app_CampaignExitResolution_ExitLeadsTo ? (const void *)hxc_l_g_hc8ec7b359186.hxc_payload.hxc_ExitLeadsTo.hxc_level : NULL;
                      if (hxc_l_g_hc8ec7b359186.hxc_tag != hxc_caxecraft_app_CampaignExitResolution_ExitUnavailable)
                      {
                        abort();
                      }
                      hxc_string hxc_l_tmp_enum_payload_project_n1271 = hxc_l_g_hc8ec7b359186.hxc_payload.hxc_ExitUnavailable.hxc_detail;
                      hxc_l_detail = hxc_l_tmp_enum_payload_project_n1271;
                      if (hxc_string_retain(hxc_l_detail) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1272 = hxc_l_session;
                      hxc_l_gc_roots[486] = (const void *)hxc_l_tmp_load_result_n1272;
                      if (hxc_l_tmp_load_result_n1272 == NULL)
                      {
                        abort();
                      }
                      hxc_caxecraft_domain_GameSession_keepExitOpen(hxc_l_tmp_load_result_n1272);
                      struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n1273 = hxc_l_levelProblems;
                      hxc_string hxc_l_tmp_enum_payload_0_owner_n425 = hxc_l_detail;
                      if (hxc_string_retain(hxc_l_tmp_enum_payload_0_owner_n425) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_l_tmp_static_call_argument_1_owner_n426 = (struct hxc_caxecraft_app_LevelProblem){ .hxc_tag = hxc_caxecraft_app_LevelProblem_NextLevelUnavailable, .hxc_payload.hxc_NextLevelUnavailable.hxc_detail = hxc_l_tmp_enum_payload_0_owner_n425 };
                      struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_borrow_result_n1277 = hxc_l_tmp_static_call_argument_1_owner_n426;
                      hxc_string hxc_l_tmp_load_result_n1278 = hxc_l_levelLabel;
                      hxc_l_gc_roots[487] = (const void *)hxc_l_uiCatalog;
                      hxc_caxecraft_app_CaxecraftApp_showLevelProblem(hxc_l_tmp_load_result_n1273, hxc_l_tmp_static_call_argument_1_borrow_result_n1277, hxc_l_tmp_load_result_n1278, hxc_l_uiCatalog);
                      hxc_enum_d1b7194a_destroy(&hxc_l_tmp_static_call_argument_1_owner_n426);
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
                hxc_enum_177414fb_destroy(&hxc_l_g_hc8ec7b359186);
              }
            }
          }
          if (hxc_l_gameTick.hxc_committed)
          {
            struct hxc_caxecraft_app_MotionHistory hxc_l_tmp_load_result_n1281 = hxc_l_motionHistory;
            struct hxc_caxecraft_app_MotionHistory hxc_l_tmp_call_result_n1283 = hxc_caxecraft_app_MotionInterpolation_advance(hxc_l_tmp_load_result_n1281, hxc_l_character.hxc_body);
            hxc_l_motionHistory = hxc_l_tmp_call_result_n1283;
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
              int32_t hxc_l_tmp_load_result_n1287 = hxc_l_pickupIndex;
              struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1288 = hxc_l_levelView_h16c29e5b8478;
              hxc_l_gc_roots[501] = (const void *)hxc_l_tmp_load_result_n1288;
              if (hxc_l_tmp_load_result_n1288 == NULL)
              {
                abort();
              }
              struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n1289 = (*hxc_l_tmp_load_result_n1288).hxc_items;
              int32_t hxc_l_tmp_array_length_result_n1290;
              if (hxc_array_ref_length(hxc_l_tmp_class_field_load_result_n1289, &hxc_l_tmp_array_length_result_n1290) != HXC_STATUS_OK)
              {
                abort();
              }
              if (!(hxc_l_tmp_load_result_n1287 < hxc_l_tmp_array_length_result_n1290))
              {
                break;
              }
              struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1291 = hxc_l_levelView_h16c29e5b8478;
              hxc_l_gc_roots[502] = (const void *)hxc_l_tmp_load_result_n1291;
              if (hxc_l_tmp_load_result_n1291 == NULL)
              {
                abort();
              }
              struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n1292 = (*hxc_l_tmp_load_result_n1291).hxc_items;
              struct hxc_caxecraft_app_LoadedWorldItem hxc_l_tmp_array_get_result_n1294;
              if (hxc_array_ref_get_copy(hxc_l_tmp_class_field_load_result_n1292, (size_t)hxc_l_pickupIndex, &hxc_l_tmp_array_get_result_n1294) != HXC_STATUS_OK)
              {
                abort();
              }
              struct hxc_caxecraft_app_LoadedWorldItem hxc_l_loadedItem = hxc_l_tmp_array_get_result_n1294;
              struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1295 = hxc_l_session;
              hxc_l_gc_roots[503] = (const void *)hxc_l_tmp_load_result_n1295;
              if (hxc_l_tmp_load_result_n1295 == NULL)
              {
                abort();
              }
              bool hxc_l_tmp_instance_call_result_n1297 = hxc_caxecraft_domain_GameSession_authoredItemIsActive(hxc_l_tmp_load_result_n1295, hxc_l_pickupIndex);
              bool hxc_l_tmp_short_circuit_result_n429 = hxc_l_tmp_instance_call_result_n1297;
              if (hxc_l_tmp_instance_call_result_n1297)
              {
                double hxc_l_tmp_record_field_load_result_n1298 = hxc_l_character.hxc_body.hxc_x;
                double hxc_l_tmp_record_field_load_result_n1299 = hxc_l_character.hxc_body.hxc_y;
                double hxc_l_tmp_record_field_load_result_n1300 = hxc_l_character.hxc_body.hxc_z;
                int32_t hxc_l_tmp_record_field_load_result_n1301 = hxc_l_loadedItem.hxc_xMilli;
                int32_t hxc_l_tmp_record_field_load_result_n1302 = hxc_l_loadedItem.hxc_yMilli;
                bool hxc_l_tmp_call_result_n1304 = hxc_caxecraft_gameplay_WorldItemPickup_isInRange(hxc_l_tmp_record_field_load_result_n1298, hxc_l_tmp_record_field_load_result_n1299, hxc_l_tmp_record_field_load_result_n1300, hxc_l_tmp_record_field_load_result_n1301, hxc_l_tmp_record_field_load_result_n1302, hxc_l_loadedItem.hxc_zMilli);
                hxc_l_tmp_short_circuit_result_n429 = hxc_l_tmp_call_result_n1304;
              }
              if (hxc_l_tmp_short_circuit_result_n429)
              {
                int32_t hxc_l_itemCode = hxc_l_loadedItem.hxc_storageCode;
                struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n1307 = hxc_l_contentRegistry;
                hxc_l_gc_roots[504] = (const void *)hxc_l_tmp_load_result_n1307;
                if (hxc_l_tmp_load_result_n1307 == NULL)
                {
                  abort();
                }
                struct hxc_optional_caxecraft_domain_AquaticEquipment hxc_l_tmp_instance_call_result_n1309 = hxc_caxecraft_content_RuntimeContentRegistry_itemAquaticEquipment(hxc_l_tmp_load_result_n1307, hxc_l_itemCode);
                hxc_l_equipment = hxc_l_tmp_instance_call_result_n1309;
                struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n1310 = hxc_l_contentRegistry;
                hxc_l_gc_roots[505] = (const void *)hxc_l_tmp_load_result_n1310;
                enum hxc_caxecraft_gameplay_ItemUse hxc_l_tmp_instance_call_result_n1312 = hxc_caxecraft_content_RuntimeContentRegistry_itemUseProfile(hxc_l_tmp_load_result_n1310, hxc_l_itemCode);
                bool hxc_l_tmp_short_circuit_result_n432 = hxc_l_tmp_instance_call_result_n1312 == hxc_caxecraft_gameplay_ItemUse_EquipAquatic;
                if (hxc_l_tmp_instance_call_result_n1312 == hxc_caxecraft_gameplay_ItemUse_EquipAquatic)
                {
                  hxc_l_tmp_short_circuit_result_n432 = hxc_l_equipment.hxc_has_value;
                }
                if (hxc_l_tmp_short_circuit_result_n432)
                {
                  struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1316 = hxc_l_session;
                  hxc_l_gc_roots[506] = (const void *)hxc_l_tmp_load_result_n1316;
                  if (hxc_l_tmp_load_result_n1316 == NULL)
                  {
                    abort();
                  }
                  int32_t hxc_l_tmp_load_result_n1317 = hxc_l_pickupIndex;
                  struct hxc_optional_caxecraft_domain_AquaticEquipment hxc_l_tmp_load_result_n1318 = hxc_l_equipment;
                  if (!hxc_l_tmp_load_result_n1318.hxc_has_value)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_domain_AuthoredAquaticEquipmentResult hxc_l_tmp_instance_call_result_n1320 = hxc_caxecraft_domain_GameSession_collectAuthoredAquaticEquipment(hxc_l_tmp_load_result_n1316, hxc_l_tmp_load_result_n1317, hxc_l_tmp_load_result_n1318.hxc_value);
                  struct hxc_caxecraft_domain_AuthoredAquaticEquipmentResult hxc_l_pickup_h90dd34f1f932 = hxc_l_tmp_instance_call_result_n1320;
                  hxc_l_character = hxc_l_pickup_h90dd34f1f932.hxc_character;
                  if (!hxc_l_pickup_h90dd34f1f932.hxc_resolved)
                  {
                    struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n1323 = hxc_l_levelProblems;
                    hxc_l_tmp_static_call_argument_1_owner_n434 = (struct hxc_caxecraft_app_LevelProblem){ .hxc_tag = hxc_caxecraft_app_LevelProblem_RulesBusy };
                    struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_borrow_result_n1325 = hxc_l_tmp_static_call_argument_1_owner_n434;
                    hxc_string hxc_l_tmp_load_result_n1326 = hxc_l_levelLabel;
                    hxc_l_gc_roots[508] = (const void *)hxc_l_uiCatalog;
                    hxc_caxecraft_app_CaxecraftApp_showLevelProblem(hxc_l_tmp_load_result_n1323, hxc_l_tmp_static_call_argument_1_borrow_result_n1325, hxc_l_tmp_load_result_n1326, hxc_l_uiCatalog);
                    hxc_enum_d1b7194a_destroy(&hxc_l_tmp_static_call_argument_1_owner_n434);
                  }
                  else
                  {
                    if (hxc_l_pickup_h90dd34f1f932.hxc_collected)
                    {
                      hxc_l_aquaticEquipmentFrames = 120;
                      struct hxc_caxecraft_audio_GameAudio *hxc_l_tmp_load_result_n1329 = hxc_l_audio;
                      hxc_l_gc_roots[509] = (const void *)hxc_l_tmp_load_result_n1329;
                      if (hxc_l_tmp_load_result_n1329 == NULL)
                      {
                        abort();
                      }
                      hxc_caxecraft_audio_GameAudio_play(hxc_l_tmp_load_result_n1329, (hxc_string){ (const uint8_t *)"pick-up", 7, true, NULL });
                    }
                  }
                }
                else
                {
                  struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n1330 = hxc_l_contentRegistry;
                  hxc_l_gc_roots[507] = (const void *)hxc_l_tmp_load_result_n1330;
                  if (hxc_l_tmp_load_result_n1330 == NULL)
                  {
                    abort();
                  }
                  struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_tmp_instance_call_result_n1332 = hxc_caxecraft_content_RuntimeContentRegistry_itemDefinitionAt(hxc_l_tmp_load_result_n1330, hxc_l_itemCode);
                  hxc_l_pickedItem = hxc_l_tmp_instance_call_result_n1332;
                  if (hxc_l_pickedItem.hxc_has_value)
                  {
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1334 = hxc_l_session;
                    hxc_l_gc_roots[510] = (const void *)hxc_l_tmp_load_result_n1334;
                    if (hxc_l_tmp_load_result_n1334 == NULL)
                    {
                      abort();
                    }
                    int32_t hxc_l_tmp_load_result_n1335 = hxc_l_pickupIndex;
                    struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_load_result_n1336 = hxc_l_inventory;
                    struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_tmp_load_result_n1337 = hxc_l_pickedItem;
                    if (!hxc_l_tmp_load_result_n1337.hxc_has_value)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_domain_AuthoredInventoryItemResult hxc_l_tmp_instance_call_result_n1340 = hxc_caxecraft_domain_GameSession_collectAuthoredInventoryItem(hxc_l_tmp_load_result_n1334, hxc_l_tmp_load_result_n1335, hxc_l_tmp_load_result_n1336, hxc_l_tmp_load_result_n1337.hxc_value, hxc_l_loadedItem.hxc_quantity);
                    hxc_l_pickup_h2fae27cb5985 = hxc_l_tmp_instance_call_result_n1340;
                    struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owner_n437 = hxc_l_pickup_h2fae27cb5985.hxc_inventory;
                    if (hxc_record_87f21908_retain(&hxc_l_tmp_record_assignment_replacement_owner_n437) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owned_load_result_n1342 = hxc_l_tmp_record_assignment_replacement_owner_n437;
                    hxc_record_87f21908_destroy(&hxc_l_inventory);
                    hxc_l_inventory = hxc_l_tmp_record_assignment_replacement_owned_load_result_n1342;
                    if (!hxc_l_pickup_h2fae27cb5985.hxc_resolved)
                    {
                      struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n1344 = hxc_l_levelProblems;
                      hxc_l_tmp_static_call_argument_1_owner_n438 = (struct hxc_caxecraft_app_LevelProblem){ .hxc_tag = hxc_caxecraft_app_LevelProblem_RulesBusy };
                      struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_borrow_result_n1346 = hxc_l_tmp_static_call_argument_1_owner_n438;
                      hxc_string hxc_l_tmp_load_result_n1347 = hxc_l_levelLabel;
                      hxc_l_gc_roots[511] = (const void *)hxc_l_uiCatalog;
                      hxc_caxecraft_app_CaxecraftApp_showLevelProblem(hxc_l_tmp_load_result_n1344, hxc_l_tmp_static_call_argument_1_borrow_result_n1346, hxc_l_tmp_load_result_n1347, hxc_l_uiCatalog);
                      hxc_enum_d1b7194a_destroy(&hxc_l_tmp_static_call_argument_1_owner_n438);
                    }
                    else
                    {
                      if (hxc_l_pickup_h2fae27cb5985.hxc_collected > 0)
                      {
                        struct hxc_caxecraft_audio_GameAudio *hxc_l_tmp_load_result_n1350 = hxc_l_audio;
                        hxc_l_gc_roots[512] = (const void *)hxc_l_tmp_load_result_n1350;
                        if (hxc_l_tmp_load_result_n1350 == NULL)
                        {
                          abort();
                        }
                        hxc_caxecraft_audio_GameAudio_play(hxc_l_tmp_load_result_n1350, (hxc_string){ (const uint8_t *)"pick-up", 7, true, NULL });
                      }
                    }
                    hxc_record_e37a1cb5_destroy(&hxc_l_pickup_h2fae27cb5985);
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
              struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1354 = hxc_l_session;
              hxc_l_gc_roots[513] = (const void *)hxc_l_tmp_load_result_n1354;
              if (hxc_l_tmp_load_result_n1354 == NULL)
              {
                abort();
              }
              int32_t hxc_l_tmp_record_field_load_result_n1355 = hxc_l_gameTick.hxc_tickIndex;
              struct hxc_caxecraft_domain_ActorControllerTickResult hxc_l_tmp_instance_call_result_n1357 = hxc_caxecraft_domain_GameSession_stepAuthoredActorControllers(hxc_l_tmp_load_result_n1354, hxc_l_tmp_record_field_load_result_n1355, hxc_l_damagePolicy);
              struct hxc_caxecraft_domain_ActorControllerTickResult hxc_l_actorTick = hxc_l_tmp_instance_call_result_n1357;
              switch (hxc_l_actorTick.hxc_status.hxc_tag) {
                case hxc_caxecraft_domain_ActorControllerTickStatus_ControllersAdvanced:
                  {
                    hxc_l_availableInteractionPrompt = hxc_caxecraft_app_InteractionPrompt_NoInteractionPrompt;
                    int32_t hxc_l_g_h32146fdab6af = 0;
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1360 = hxc_l_session;
                    hxc_l_gc_roots[519] = (const void *)hxc_l_tmp_load_result_n1360;
                    if (hxc_l_tmp_load_result_n1360 == NULL)
                    {
                      abort();
                    }
                    struct hxc_array_ref *hxc_l_tmp_instance_call_result_n1361 = hxc_caxecraft_domain_GameSession_actorControllerEventSnapshots(hxc_l_tmp_load_result_n1360);
                    hxc_l_g1_hca29120ea618 = hxc_l_tmp_instance_call_result_n1361;
                    while (1)
                    {
                      int32_t hxc_l_tmp_load_result_n1362 = hxc_l_g_h32146fdab6af;
                      int32_t hxc_l_tmp_array_length_result_n1364;
                      if (hxc_array_ref_length(hxc_l_g1_hca29120ea618, &hxc_l_tmp_array_length_result_n1364) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      if (!(hxc_l_tmp_load_result_n1362 < hxc_l_tmp_array_length_result_n1364))
                      {
                        break;
                      }
                      struct hxc_array_ref *hxc_l_tmp_load_result_n1365 = hxc_l_g1_hca29120ea618;
                      struct hxc_caxecraft_domain_ActorControllerEvent hxc_l_tmp_array_get_result_n1367;
                      if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n1365, (size_t)hxc_l_g_h32146fdab6af, &hxc_l_tmp_array_get_result_n1367) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_l_tmp_array_element_owner_n443 = hxc_l_tmp_array_get_result_n1367;
                      hxc_l_event_ha6ba43a2fd1c = hxc_l_tmp_array_element_owner_n443;
                      if (hxc_enum_8b2a26b8_retain(&hxc_l_event_ha6ba43a2fd1c) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_l_g_h32146fdab6af = hxc_i32_add_wrapping(hxc_l_g_h32146fdab6af, 1);
                      switch (hxc_l_event_ha6ba43a2fd1c.hxc_tag) {
                        case hxc_caxecraft_domain_ActorControllerEvent_NoControllerEvent:
                          {
                            break;
                          }
                        case hxc_caxecraft_domain_ActorControllerEvent_InteractionAvailable:
                          {
                            if (hxc_l_event_ha6ba43a2fd1c.hxc_tag != hxc_caxecraft_domain_ActorControllerEvent_InteractionAvailable)
                            {
                              abort();
                            }
                            int32_t hxc_l_tmp_enum_payload_project_n1372 = hxc_l_event_ha6ba43a2fd1c.hxc_payload.hxc_InteractionAvailable.hxc_characterId;
                            int32_t hxc_l_source_h82da252f5fab = hxc_l_tmp_enum_payload_project_n1372;
                            struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1373 = hxc_l_levelView_h16c29e5b8478;
                            hxc_l_gc_roots[520] = (const void *)hxc_l_tmp_load_result_n1373;
                            if (hxc_l_tmp_load_result_n1373 == NULL)
                            {
                              abort();
                            }
                            bool hxc_l_tmp_instance_call_result_n1375 = hxc_caxecraft_app_PlayableLevelView_hasDialogueActor(hxc_l_tmp_load_result_n1373, hxc_l_source_h82da252f5fab);
                            if (hxc_l_tmp_instance_call_result_n1375)
                            {
                              hxc_l_availableInteractionPrompt = hxc_caxecraft_app_InteractionPrompt_TalkInteractionPrompt;
                            }
                            break;
                          }
                        case hxc_caxecraft_domain_ActorControllerEvent_LocalPlayerAttack:
                          {
                            if (hxc_l_event_ha6ba43a2fd1c.hxc_tag != hxc_caxecraft_domain_ActorControllerEvent_LocalPlayerAttack)
                            {
                              abort();
                            }
                            int32_t hxc_l_tmp_enum_payload_project_n1378 = hxc_l_event_ha6ba43a2fd1c.hxc_payload.hxc_LocalPlayerAttack.hxc_characterId;
                            int32_t hxc_l_source_he3bb0be0268a = hxc_l_tmp_enum_payload_project_n1378;
                            struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1379 = hxc_l_levelView_h16c29e5b8478;
                            hxc_l_gc_roots[521] = (const void *)hxc_l_tmp_load_result_n1379;
                            if (hxc_l_tmp_load_result_n1379 == NULL)
                            {
                              abort();
                            }
                            bool hxc_l_tmp_instance_call_result_n1381 = hxc_caxecraft_app_PlayableLevelView_hasEnemyActor(hxc_l_tmp_load_result_n1379, hxc_l_source_he3bb0be0268a);
                            if (hxc_l_tmp_instance_call_result_n1381)
                            {
                              hxc_l_enemyAttackFrames = 120;
                            }
                            break;
                          }
                        case hxc_caxecraft_domain_ActorControllerEvent_DropRequested:
                          {
                            if (hxc_l_event_ha6ba43a2fd1c.hxc_tag != hxc_caxecraft_domain_ActorControllerEvent_DropRequested)
                            {
                              abort();
                            }
                            int32_t hxc_l_tmp_enum_payload_project_n1383 = hxc_l_event_ha6ba43a2fd1c.hxc_payload.hxc_DropRequested.hxc_characterId;
                            int32_t hxc_l_source_h52a1e53641f0 = hxc_l_tmp_enum_payload_project_n1383;
                            if (hxc_l_event_ha6ba43a2fd1c.hxc_tag != hxc_caxecraft_domain_ActorControllerEvent_DropRequested)
                            {
                              abort();
                            }
                            hxc_string hxc_l_tmp_enum_payload_project_n1385 = hxc_l_event_ha6ba43a2fd1c.hxc_payload.hxc_DropRequested.hxc_drop;
                            hxc_l_drop_h21c786538927 = hxc_l_tmp_enum_payload_project_n1385;
                            if (hxc_string_retain(hxc_l_drop_h21c786538927) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n1386 = hxc_l_contentRegistry;
                            hxc_l_gc_roots[522] = (const void *)hxc_l_tmp_load_result_n1386;
                            if (hxc_l_tmp_load_result_n1386 == NULL)
                            {
                              abort();
                            }
                            struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_tmp_instance_call_result_n1388 = hxc_caxecraft_content_RuntimeContentRegistry_dropItemById(hxc_l_tmp_load_result_n1386, hxc_l_drop_h21c786538927);
                            hxc_l_dropItem = hxc_l_tmp_instance_call_result_n1388;
                            struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n1389 = hxc_l_contentRegistry;
                            hxc_l_gc_roots[523] = (const void *)hxc_l_tmp_load_result_n1389;
                            int32_t hxc_l_tmp_instance_call_result_n1391 = hxc_caxecraft_content_RuntimeContentRegistry_dropQuantityById(hxc_l_tmp_load_result_n1389, hxc_l_drop_h21c786538927);
                            int32_t hxc_l_quantity = hxc_l_tmp_instance_call_result_n1391;
                            struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1392 = hxc_l_session;
                            hxc_l_gc_roots[524] = (const void *)hxc_l_tmp_load_result_n1392;
                            if (hxc_l_tmp_load_result_n1392 == NULL)
                            {
                              abort();
                            }
                            struct hxc_caxecraft_domain_Character hxc_l_tmp_instance_call_result_n1394 = hxc_caxecraft_domain_GameSession_readCharacter(hxc_l_tmp_load_result_n1392, hxc_l_source_h52a1e53641f0);
                            struct hxc_caxecraft_domain_Character hxc_l_defeatedActor = hxc_l_tmp_instance_call_result_n1394;
                            struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_tmp_load_result_n1395 = hxc_l_dropItem;
                            bool hxc_l_tmp_short_circuit_result_n451 = !hxc_l_tmp_load_result_n1395.hxc_has_value;
                            if (!!hxc_l_tmp_load_result_n1395.hxc_has_value)
                            {
                              hxc_l_tmp_short_circuit_result_n451 = hxc_l_quantity <= 0;
                            }
                            bool hxc_l_tmp_short_circuit_load_result_n1397 = hxc_l_tmp_short_circuit_result_n451;
                            bool hxc_l_tmp_short_circuit_result_n452 = hxc_l_tmp_short_circuit_load_result_n1397;
                            if (!hxc_l_tmp_short_circuit_load_result_n1397)
                            {
                              hxc_l_tmp_short_circuit_result_n452 = hxc_l_defeatedActor.hxc_id <= 0;
                            }
                            if (hxc_l_tmp_short_circuit_result_n452)
                            {
                              hxc_l_levelFault = true;
                            }
                            else
                            {
                              struct hxc_array_ref *hxc_l_tmp_load_result_n1400 = hxc_l_itemDrops;
                              struct hxc_caxecraft_domain_Character hxc_l_tmp_load_result_n1401 = hxc_l_defeatedActor;
                              struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_tmp_load_result_n1402 = hxc_l_dropItem;
                              if (!hxc_l_tmp_load_result_n1402.hxc_has_value)
                              {
                                abort();
                              }
                              struct hxc_caxecraft_gameplay_ItemDropState hxc_l_tmp_call_result_n1405 = hxc_caxecraft_gameplay_ItemDrop_fromDefeatedCharacter(hxc_l_tmp_load_result_n1401, hxc_l_tmp_load_result_n1402.hxc_value, hxc_l_quantity);
                              hxc_l_tmp_static_call_argument_1_owner_n453 = hxc_l_tmp_call_result_n1405;
                              struct hxc_array_ref *hxc_l_tmp_call_result_n1407 = hxc_caxecraft_gameplay_ItemDrop_withDrop(hxc_l_tmp_load_result_n1400, hxc_l_tmp_static_call_argument_1_owner_n453);
                              if (hxc_array_ref_release(hxc_l_itemDrops) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              hxc_l_itemDrops = hxc_l_tmp_call_result_n1407;
                              hxc_l_enemyDefeatedFrames = 120;
                              hxc_record_aadcc2cb_destroy(&hxc_l_tmp_static_call_argument_1_owner_n453);
                            }
                            hxc_optional_455d283d_destroy(&hxc_l_dropItem);
                            if (hxc_string_release(&hxc_l_drop_h21c786538927) != HXC_STATUS_OK)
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
                      hxc_enum_8b2a26b8_destroy(&hxc_l_event_ha6ba43a2fd1c);
                      hxc_array_43e9f8ca_element_destroy(NULL, &hxc_l_tmp_array_element_owner_n443);
                    }
                    if (hxc_array_ref_release(hxc_l_g1_hca29120ea618) != HXC_STATUS_OK)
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
            struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1408 = hxc_l_session;
            hxc_l_gc_roots[514] = (const void *)hxc_l_tmp_load_result_n1408;
            if (hxc_l_tmp_load_result_n1408 == NULL)
            {
              abort();
            }
            struct hxc_array_ref *hxc_l_tmp_instance_call_result_n1409 = hxc_caxecraft_domain_GameSession_actorControllerStateSnapshots(hxc_l_tmp_load_result_n1408);
            hxc_l_actorPhases = hxc_l_tmp_instance_call_result_n1409;
            struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1410 = hxc_l_session;
            hxc_l_gc_roots[515] = (const void *)hxc_l_tmp_load_result_n1410;
            struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1411 = hxc_l_levelView_h16c29e5b8478;
            hxc_l_gc_roots[516] = (const void *)hxc_l_tmp_load_result_n1411;
            struct hxc_array_ref *hxc_l_tmp_call_result_n1413 = hxc_caxecraft_app_EnemyRoster_observeEnemies(hxc_l_tmp_load_result_n1410, hxc_l_tmp_load_result_n1411, hxc_l_actorPhases);
            hxc_l_tickEnemies = hxc_l_tmp_call_result_n1413;
            struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1414 = hxc_l_session;
            hxc_l_gc_roots[517] = (const void *)hxc_l_tmp_load_result_n1414;
            struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1415 = hxc_l_levelView_h16c29e5b8478;
            hxc_l_gc_roots[518] = (const void *)hxc_l_tmp_load_result_n1415;
            bool hxc_l_tmp_call_result_n1417 = hxc_caxecraft_app_CaxecraftApp_dialogueActorsAreValid(hxc_l_tmp_load_result_n1414, hxc_l_tmp_load_result_n1415, hxc_l_actorPhases);
            bool hxc_l_tmp_short_circuit_result_n456 = !hxc_l_tmp_call_result_n1417;
            if (!!hxc_l_tmp_call_result_n1417)
            {
              bool hxc_l_tmp_array_reference_equality_result_n457 = hxc_l_tickEnemies == NULL;
              hxc_l_tmp_short_circuit_result_n456 = hxc_l_tmp_array_reference_equality_result_n457;
            }
            if (hxc_l_tmp_short_circuit_result_n456)
            {
              hxc_l_levelFault = true;
            }
            bool hxc_l_tmp_array_reference_equality_result_n458 = hxc_l_tickEnemies == NULL;
            bool hxc_l_tmp_array_reference_equality_result_result_n1422 = hxc_l_tmp_array_reference_equality_result_n458;
            struct hxc_array_ref *hxc_l_tmp_conditional_managed_result_n459 = { 0 };
            if (hxc_l_tmp_array_reference_equality_result_result_n1422)
            {
              struct hxc_array_ref *hxc_l_tmp_array_create_result_n1423 = NULL;
              if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(struct hxc_caxecraft_app_EnemyObservation), _Alignof(struct hxc_caxecraft_app_EnemyObservation), NULL, hxc_array_d2712f07_element_copy, hxc_array_d2712f07_element_assign, hxc_array_d2712f07_element_destroy }, &hxc_l_tmp_array_create_result_n1423) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_l_tmp_conditional_managed_result_n459 = hxc_l_tmp_array_create_result_n1423;
            }
            else
            {
              hxc_l_tmp_conditional_managed_result_n459 = hxc_l_tickEnemies;
              if (hxc_array_ref_retain(hxc_l_tmp_conditional_managed_result_n459) != HXC_STATUS_OK)
              {
                abort();
              }
            }
            struct hxc_array_ref *hxc_l_tmp_conditional_managed_move_result_n1425 = hxc_l_tmp_conditional_managed_result_n459;
            if (hxc_array_ref_release(hxc_l_enemies) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_enemies = hxc_l_tmp_conditional_managed_move_result_n1425;
            struct hxc_caxecraft_gameplay_SwordCombatState hxc_l_tmp_call_result_n1427 = hxc_caxecraft_gameplay_SwordCombat_step(hxc_l_swordCombat);
            hxc_l_swordCombat = hxc_l_tmp_call_result_n1427;
            bool hxc_l_tmp_load_result_n1428 = hxc_l_swordQueued;
            bool hxc_l_tmp_short_circuit_result_n460 = hxc_l_tmp_load_result_n1428;
            if (hxc_l_tmp_load_result_n1428)
            {
              hxc_l_tmp_short_circuit_result_n460 = !hxc_l_conversation.hxc_has_value;
            }
            if (hxc_l_tmp_short_circuit_result_n460)
            {
              struct hxc_caxecraft_gameplay_SwordCombatState hxc_l_tmp_load_result_n1431 = hxc_l_swordCombat;
              struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_load_result_n1432 = hxc_l_inventory;
              struct hxc_caxecraft_domain_VitalsState hxc_l_tmp_record_field_load_result_n1433 = hxc_l_character.hxc_vitals;
              struct hxc_array_ref *hxc_l_tmp_call_result_n1435 = hxc_caxecraft_app_EnemyRoster_enemyCharacters(hxc_l_enemies);
              hxc_l_tmp_static_call_argument_3_owner_n462 = hxc_l_tmp_call_result_n1435;
              struct hxc_array_ref *hxc_l_tmp_static_call_argument_3_borrow_result_n1436 = hxc_l_tmp_static_call_argument_3_owner_n462;
              double hxc_l_tmp_record_field_load_result_n1437 = hxc_l_character.hxc_body.hxc_x;
              double hxc_l_tmp_record_field_load_result_n1438 = hxc_l_character.hxc_body.hxc_z;
              double hxc_l_tmp_load_result_n1439 = hxc_l_lookX;
              struct hxc_caxecraft_gameplay_SwordStrike hxc_l_tmp_call_result_n1441 = hxc_caxecraft_gameplay_SwordCombat_decideAmong(hxc_l_tmp_load_result_n1431, hxc_l_tmp_load_result_n1432, hxc_l_tmp_record_field_load_result_n1433, hxc_l_tmp_static_call_argument_3_borrow_result_n1436, hxc_l_tmp_record_field_load_result_n1437, hxc_l_tmp_record_field_load_result_n1438, hxc_l_tmp_load_result_n1439, hxc_l_lookZ);
              struct hxc_caxecraft_gameplay_SwordStrike hxc_l_swordStrike = hxc_l_tmp_call_result_n1441;
              switch (hxc_l_swordStrike.hxc_tag) {
                case hxc_caxecraft_gameplay_SwordStrike_Struck:
                  {
                    if (hxc_l_swordStrike.hxc_tag != hxc_caxecraft_gameplay_SwordStrike_Struck)
                    {
                      abort();
                    }
                    int32_t hxc_l_tmp_enum_payload_project_n1444 = hxc_l_swordStrike.hxc_payload.hxc_Struck.hxc_targetIndex;
                    int32_t hxc_l_targetIndex = hxc_l_tmp_enum_payload_project_n1444;
                    struct hxc_array_ref *hxc_l_tmp_load_result_n1445 = hxc_l_enemies;
                    struct hxc_caxecraft_app_EnemyObservation hxc_l_tmp_array_get_result_n1447;
                    if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n1445, (size_t)hxc_l_targetIndex, &hxc_l_tmp_array_get_result_n1447) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_l_tmp_array_element_owner_n465 = hxc_l_tmp_array_get_result_n1447;
                    int32_t hxc_l_struckEnemyId = hxc_l_tmp_array_element_owner_n465.hxc_entityId;
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1450 = hxc_l_session;
                    hxc_l_gc_roots[525] = (const void *)hxc_l_tmp_load_result_n1450;
                    if (hxc_l_tmp_load_result_n1450 == NULL)
                    {
                      abort();
                    }
                    bool hxc_l_tmp_instance_call_result_n1452 = hxc_caxecraft_domain_GameSession_characterAcceptsMeleeDamage(hxc_l_tmp_load_result_n1450, hxc_l_struckEnemyId);
                    if (hxc_l_tmp_instance_call_result_n1452)
                    {
                      struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_tmp_call_result_n1454 = hxc_caxecraft_gameplay_Inventory_selectedItem(hxc_l_inventory);
                      hxc_l_swordItem = hxc_l_tmp_call_result_n1454;
                      struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_tmp_load_result_n1455 = hxc_l_swordItem;
                      struct hxc_optional_caxecraft_domain_CharacterDamageResult hxc_l_tmp_conditional_result_n468 = (struct hxc_optional_caxecraft_domain_CharacterDamageResult){ .hxc_has_value = false };
                      if (!hxc_l_tmp_load_result_n1455.hxc_has_value)
                      {
                        hxc_l_tmp_conditional_result_n468 = (struct hxc_optional_caxecraft_domain_CharacterDamageResult){ .hxc_has_value = false };
                      }
                      else
                      {
                        struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1456 = hxc_l_session;
                        hxc_l_gc_roots[526] = (const void *)hxc_l_tmp_load_result_n1456;
                        if (hxc_l_tmp_load_result_n1456 == NULL)
                        {
                          abort();
                        }
                        int32_t hxc_l_tmp_load_result_n1457 = hxc_l_struckEnemyId;
                        struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_tmp_load_result_n1458 = hxc_l_swordItem;
                        if (!hxc_l_tmp_load_result_n1458.hxc_has_value)
                        {
                          abort();
                        }
                        hxc_string hxc_l_tmp_enum_payload_0_owner_n469 = hxc_l_tmp_load_result_n1458.hxc_value.hxc_id;
                        if (hxc_string_retain(hxc_l_tmp_enum_payload_0_owner_n469) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        hxc_l_tmp_instance_call_argument_0_owner_n470 = (struct hxc_caxecraft_domain_CharacterDamageCommand){ .hxc_amount = 1, .hxc_cause = (struct hxc_caxecraft_domain_CharacterDamageCause){ .hxc_tag = hxc_caxecraft_domain_CharacterDamageCause_LocalPlayerItem, .hxc_payload.hxc_LocalPlayerItem.hxc_itemType = hxc_l_tmp_enum_payload_0_owner_n469 }, .hxc_target = hxc_l_tmp_load_result_n1457 };
                        struct hxc_caxecraft_domain_CharacterDamageResult hxc_l_tmp_instance_call_result_n1465 = hxc_caxecraft_domain_GameSession_damageCharacter(hxc_l_tmp_load_result_n1456, hxc_l_tmp_instance_call_argument_0_owner_n470);
                        hxc_l_tmp_conditional_result_n468 = (struct hxc_optional_caxecraft_domain_CharacterDamageResult){ .hxc_has_value = true, .hxc_value = hxc_l_tmp_instance_call_result_n1465 };
                        hxc_record_d86f2bdc_destroy(&hxc_l_tmp_instance_call_argument_0_owner_n470);
                      }
                      struct hxc_optional_caxecraft_domain_CharacterDamageResult hxc_l_damage = hxc_l_tmp_conditional_result_n468;
                      struct hxc_optional_caxecraft_domain_CharacterDamageResult hxc_l_tmp_load_result_n1468 = hxc_l_damage;
                      bool hxc_l_tmp_short_circuit_result_n471 = !hxc_l_tmp_load_result_n1468.hxc_has_value;
                      if (!!hxc_l_tmp_load_result_n1468.hxc_has_value)
                      {
                        struct hxc_optional_caxecraft_domain_CharacterDamageResult hxc_l_tmp_load_result_n1469 = hxc_l_damage;
                        if (!hxc_l_tmp_load_result_n1469.hxc_has_value)
                        {
                          abort();
                        }
                        hxc_l_tmp_short_circuit_result_n471 = !hxc_l_tmp_load_result_n1469.hxc_value.hxc_resolved;
                      }
                      if (hxc_l_tmp_short_circuit_result_n471)
                      {
                        struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n1473 = hxc_l_levelProblems;
                        hxc_l_tmp_static_call_argument_1_owner_n472 = (struct hxc_caxecraft_app_LevelProblem){ .hxc_tag = hxc_caxecraft_app_LevelProblem_RulesBusy };
                        struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_borrow_result_n1475 = hxc_l_tmp_static_call_argument_1_owner_n472;
                        hxc_string hxc_l_tmp_load_result_n1476 = hxc_l_levelLabel;
                        hxc_l_gc_roots[527] = (const void *)hxc_l_uiCatalog;
                        hxc_caxecraft_app_CaxecraftApp_showLevelProblem(hxc_l_tmp_load_result_n1473, hxc_l_tmp_static_call_argument_1_borrow_result_n1475, hxc_l_tmp_load_result_n1476, hxc_l_uiCatalog);
                        hxc_enum_d1b7194a_destroy(&hxc_l_tmp_static_call_argument_1_owner_n472);
                      }
                      else
                      {
                        struct hxc_optional_caxecraft_domain_CharacterDamageResult hxc_l_tmp_load_result_n1478 = hxc_l_damage;
                        if (!hxc_l_tmp_load_result_n1478.hxc_has_value)
                        {
                          abort();
                        }
                        if (hxc_l_tmp_load_result_n1478.hxc_value.hxc_damageApplied > 0)
                        {
                          hxc_l_strikeHitFrames = 16;
                        }
                      }
                      hxc_optional_455d283d_destroy(&hxc_l_swordItem);
                    }
                    hxc_array_d2712f07_element_destroy(NULL, &hxc_l_tmp_array_element_owner_n465);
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
              int32_t hxc_l_tmp_call_result_n1482 = hxc_caxecraft_gameplay_SwordCombat_strikeDecision(hxc_l_swordStrike);
              struct hxc_caxecraft_gameplay_SwordCombatState hxc_l_tmp_call_result_n1484 = hxc_caxecraft_gameplay_SwordCombat_after(hxc_l_tmp_call_result_n1482, hxc_l_swordCombat);
              hxc_l_swordCombat = hxc_l_tmp_call_result_n1484;
              hxc_l_swordQueued = false;
              if (hxc_array_ref_release(hxc_l_tmp_static_call_argument_3_owner_n462) != HXC_STATUS_OK)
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
          if (hxc_array_ref_release(hxc_l_g1_h8e07fb22694c) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_record_e2727b0d_destroy(&hxc_l_gameTick);
          hxc_record_07303bf4_destroy(&hxc_l_tmp_instance_call_argument_0_owner_n382);
        }
        struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1486 = hxc_l_session;
        hxc_l_gc_roots[457] = (const void *)hxc_l_tmp_load_result_n1486;
        if (hxc_l_tmp_load_result_n1486 == NULL)
        {
          abort();
        }
        struct hxc_caxecraft_domain_CharacterBody hxc_l_tmp_record_field_load_result_n1488 = hxc_l_character.hxc_body;
        double hxc_l_tmp_load_result_n1489 = hxc_l_lookX;
        double hxc_l_tmp_load_result_n1490 = hxc_l_lookY;
        struct hxc_caxecraft_domain_PlayerCameraView hxc_l_tmp_instance_call_result_n1492 = hxc_caxecraft_domain_GameSession_playerCamera(hxc_l_tmp_load_result_n1486, hxc_caxecraft_domain_PlayerCameraMode_FirstPerson, hxc_l_tmp_record_field_load_result_n1488, hxc_l_tmp_load_result_n1489, hxc_l_tmp_load_result_n1490, hxc_l_lookZ);
        struct hxc_caxecraft_domain_PlayerCameraView hxc_l_interactionView = hxc_l_tmp_instance_call_result_n1492;
        hxc_l_gc_roots[458] = (const void *)hxc_l_session;
        size_t hxc_l_tmp_length_n1495;
        const uint8_t *hxc_l_tmp_instance_call_result_n1494 = hxc_caxecraft_domain_GameSession_worldView(hxc_l_session, &hxc_l_tmp_length_n1495);
        double hxc_l_tmp_record_field_load_result_n1496 = hxc_l_interactionView.hxc_interactionOriginX;
        double hxc_l_tmp_record_field_load_result_n1497 = hxc_l_interactionView.hxc_interactionOriginY;
        double hxc_l_tmp_record_field_load_result_n1498 = hxc_l_interactionView.hxc_interactionOriginZ;
        double hxc_l_tmp_record_field_load_result_n1499 = hxc_l_interactionView.hxc_interactionDirectionX;
        double hxc_l_tmp_record_field_load_result_n1500 = hxc_l_interactionView.hxc_interactionDirectionY;
        struct hxc_caxecraft_domain_RaycastHit hxc_l_tmp_call_result_n1502 = hxc_caxecraft_domain_VoxelRaycast_trace(hxc_l_tmp_instance_call_result_n1494, hxc_l_tmp_length_n1495, hxc_l_tmp_record_field_load_result_n1496, hxc_l_tmp_record_field_load_result_n1497, hxc_l_tmp_record_field_load_result_n1498, hxc_l_tmp_record_field_load_result_n1499, hxc_l_tmp_record_field_load_result_n1500, hxc_l_interactionView.hxc_interactionDirectionZ, 7.0);
        struct hxc_caxecraft_domain_RaycastHit hxc_l_hit = hxc_l_tmp_call_result_n1502;
        bool hxc_l_tmp_call_result_n1504 = hxc_caxecraft_app_AppScreen_capturesPointer(hxc_l_screen);
        bool hxc_l_tmp_short_circuit_result_n475 = hxc_l_tmp_call_result_n1504;
        if (hxc_l_tmp_call_result_n1504)
        {
          hxc_l_tmp_short_circuit_result_n475 = !hxc_l_conversation.hxc_has_value;
        }
        bool hxc_l_tmp_short_circuit_load_result_n1506 = hxc_l_tmp_short_circuit_result_n475;
        bool hxc_l_tmp_short_circuit_result_n476 = hxc_l_tmp_short_circuit_load_result_n1506;
        if (hxc_l_tmp_short_circuit_load_result_n1506)
        {
          hxc_l_tmp_short_circuit_result_n476 = !hxc_l_conversationOwnedInput;
        }
        bool hxc_l_tmp_short_circuit_load_result_n1508 = hxc_l_tmp_short_circuit_result_n476;
        bool hxc_l_tmp_short_circuit_result_n477 = hxc_l_tmp_short_circuit_load_result_n1508;
        if (hxc_l_tmp_short_circuit_load_result_n1508)
        {
          hxc_l_tmp_short_circuit_result_n477 = !hxc_l_recapturedThisFrame;
        }
        bool hxc_l_tmp_short_circuit_load_result_n1510 = hxc_l_tmp_short_circuit_result_n477;
        bool hxc_l_tmp_short_circuit_result_n478 = hxc_l_tmp_short_circuit_load_result_n1510;
        if (hxc_l_tmp_short_circuit_load_result_n1510)
        {
          hxc_l_tmp_short_circuit_result_n478 = hxc_l_primaryPressed;
        }
        if (hxc_l_tmp_short_circuit_result_n478)
        {
          if (hxc_l_character.hxc_vitals.hxc_health > 0)
          {
            if (hxc_l_selectedMode == 1)
            {
              enum hxc_caxecraft_gameplay_ItemUse hxc_l_tmp_call_result_n1516 = hxc_caxecraft_gameplay_Inventory_selectedUse(hxc_l_inventory);
              bool hxc_l_tmp_short_circuit_result_n479 = hxc_l_tmp_call_result_n1516 != hxc_caxecraft_gameplay_ItemUse_MeleeSword;
              if (hxc_l_tmp_call_result_n1516 != hxc_caxecraft_gameplay_ItemUse_MeleeSword)
              {
                hxc_l_tmp_short_circuit_result_n479 = hxc_l_hit.hxc_hit;
              }
              bool hxc_l_tmp_short_circuit_load_result_n1519 = hxc_l_tmp_short_circuit_result_n479;
              bool hxc_l_tmp_short_circuit_result_n480 = hxc_l_tmp_short_circuit_load_result_n1519;
              if (hxc_l_tmp_short_circuit_load_result_n1519)
              {
                struct hxc_caxecraft_domain_AquaticState hxc_l_tmp_record_field_load_result_n1520 = hxc_l_character.hxc_aquatic;
                bool hxc_l_tmp_call_result_n1522 = hxc_caxecraft_domain_Aquatics_canMine(hxc_l_tmp_record_field_load_result_n1520, hxc_l_character.hxc_aquaticProfile);
                hxc_l_tmp_short_circuit_result_n480 = hxc_l_tmp_call_result_n1522;
              }
              if (hxc_l_tmp_short_circuit_result_n480)
              {
                int32_t hxc_l_tmp_record_field_load_result_n1524 = hxc_l_hit.hxc_cellX;
                int32_t hxc_l_tmp_record_field_load_result_n1525 = hxc_l_hit.hxc_cellY;
                struct hxc_caxecraft_scenario_VoxelPoint hxc_l_tmp_call_result_n1527 = hxc_caxecraft_domain_World_coord(hxc_l_tmp_record_field_load_result_n1524, hxc_l_tmp_record_field_load_result_n1525, hxc_l_hit.hxc_cellZ);
                struct hxc_caxecraft_scenario_VoxelPoint hxc_l_minedCoordinate = hxc_l_tmp_call_result_n1527;
                struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n1528 = hxc_l_contentRegistry;
                hxc_l_gc_roots[528] = (const void *)hxc_l_tmp_load_result_n1528;
                if (hxc_l_tmp_load_result_n1528 == NULL)
                {
                  abort();
                }
                struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1529 = hxc_l_session;
                hxc_l_gc_roots[529] = (const void *)hxc_l_tmp_load_result_n1529;
                if (hxc_l_tmp_load_result_n1529 == NULL)
                {
                  abort();
                }
                size_t hxc_l_tmp_length_n1531;
                const uint8_t *hxc_l_tmp_instance_call_result_n1530 = hxc_caxecraft_domain_GameSession_worldView(hxc_l_tmp_load_result_n1529, &hxc_l_tmp_length_n1531);
                enum hxc_caxecraft_domain_BlockKind hxc_l_tmp_call_result_n1533 = hxc_caxecraft_domain_WorldRead_query(hxc_l_tmp_instance_call_result_n1530, hxc_l_tmp_length_n1531, hxc_l_minedCoordinate);
                struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_tmp_instance_call_result_n1534 = hxc_caxecraft_content_RuntimeContentRegistry_itemDroppedByBlock(hxc_l_tmp_load_result_n1528, hxc_l_tmp_call_result_n1533);
                hxc_l_minedItem = hxc_l_tmp_instance_call_result_n1534;
                struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1535 = hxc_l_session;
                hxc_l_gc_roots[530] = (const void *)hxc_l_tmp_load_result_n1535;
                struct hxc_caxecraft_scenario_VoxelPoint hxc_l_tmp_load_result_n1536 = hxc_l_minedCoordinate;
                struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_load_result_n1537 = hxc_l_inventory;
                struct hxc_caxecraft_gameplay_MiningResult hxc_l_tmp_instance_call_result_n1539 = hxc_caxecraft_domain_GameSession_mineTerrain(hxc_l_tmp_load_result_n1535, hxc_l_tmp_load_result_n1536, hxc_l_tmp_load_result_n1537, hxc_l_minedItem);
                hxc_l_mining = hxc_l_tmp_instance_call_result_n1539;
                struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owner_n484 = hxc_l_mining.hxc_inventory;
                if (hxc_record_87f21908_retain(&hxc_l_tmp_record_assignment_replacement_owner_n484) != HXC_STATUS_OK)
                {
                  abort();
                }
                struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owned_load_result_n1541 = hxc_l_tmp_record_assignment_replacement_owner_n484;
                hxc_record_87f21908_destroy(&hxc_l_inventory);
                hxc_l_inventory = hxc_l_tmp_record_assignment_replacement_owned_load_result_n1541;
                if (hxc_l_mining.hxc_outcome == 2)
                {
                  if (hxc_l_self == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_app_TerrainRenderer *hxc_l_tmp_owned_class_field_address_n1543 = &(*hxc_l_self).hxc_terrainRenderer;
                  struct hxc_caxecraft_app_TerrainChunkCache *hxc_l_tmp_owned_class_field_address_n1544 = &(*hxc_l_tmp_owned_class_field_address_n1543).hxc_cache;
                  hxc_caxecraft_app_TerrainChunkCache_invalidate(hxc_l_tmp_owned_class_field_address_n1544, hxc_l_minedCoordinate);
                  struct hxc_caxecraft_audio_GameAudio *hxc_l_tmp_load_result_n1546 = hxc_l_audio;
                  hxc_l_gc_roots[531] = (const void *)hxc_l_tmp_load_result_n1546;
                  if (hxc_l_tmp_load_result_n1546 == NULL)
                  {
                    abort();
                  }
                  hxc_caxecraft_audio_GameAudio_play(hxc_l_tmp_load_result_n1546, (hxc_string){ (const uint8_t *)"mine", 4, true, NULL });
                }
                if (hxc_l_mining.hxc_outcome == 1)
                {
                  hxc_l_inventoryFullReason = 2;
                  hxc_l_inventoryFullFrames = 90;
                }
                if (hxc_l_mining.hxc_outcome == 3)
                {
                  struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n1549 = hxc_l_levelProblems;
                  hxc_l_tmp_static_call_argument_1_owner_n485 = (struct hxc_caxecraft_app_LevelProblem){ .hxc_tag = hxc_caxecraft_app_LevelProblem_RulesBusy };
                  struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_borrow_result_n1551 = hxc_l_tmp_static_call_argument_1_owner_n485;
                  hxc_string hxc_l_tmp_load_result_n1552 = hxc_l_levelLabel;
                  hxc_l_gc_roots[532] = (const void *)hxc_l_uiCatalog;
                  hxc_caxecraft_app_CaxecraftApp_showLevelProblem(hxc_l_tmp_load_result_n1549, hxc_l_tmp_static_call_argument_1_borrow_result_n1551, hxc_l_tmp_load_result_n1552, hxc_l_uiCatalog);
                  hxc_enum_d1b7194a_destroy(&hxc_l_tmp_static_call_argument_1_owner_n485);
                }
                hxc_record_7e1579c7_destroy(&hxc_l_mining);
                hxc_optional_455d283d_destroy(&hxc_l_minedItem);
              }
            }
            else
            {
              if (hxc_l_hit.hxc_hit)
              {
                int32_t hxc_l_tmp_record_field_load_result_n1555 = hxc_l_hit.hxc_cellX;
                int32_t hxc_l_tmp_record_field_load_result_n1556 = hxc_l_hit.hxc_cellY;
                struct hxc_caxecraft_scenario_VoxelPoint hxc_l_tmp_call_result_n1558 = hxc_caxecraft_domain_World_coord(hxc_l_tmp_record_field_load_result_n1555, hxc_l_tmp_record_field_load_result_n1556, hxc_l_hit.hxc_cellZ);
                struct hxc_caxecraft_scenario_VoxelPoint hxc_l_removedCoordinate = hxc_l_tmp_call_result_n1558;
                struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1559 = hxc_l_session;
                hxc_l_gc_roots[533] = (const void *)hxc_l_tmp_load_result_n1559;
                if (hxc_l_tmp_load_result_n1559 == NULL)
                {
                  abort();
                }
                bool hxc_l_tmp_instance_call_result_n1561 = hxc_caxecraft_domain_GameSession_removeTerrain(hxc_l_tmp_load_result_n1559, hxc_l_removedCoordinate);
                bool hxc_l_removed = hxc_l_tmp_instance_call_result_n1561;
                if (hxc_l_removed)
                {
                  if (hxc_l_self == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_app_TerrainRenderer *hxc_l_tmp_owned_class_field_address_n1563 = &(*hxc_l_self).hxc_terrainRenderer;
                  struct hxc_caxecraft_app_TerrainChunkCache *hxc_l_tmp_owned_class_field_address_n1564 = &(*hxc_l_tmp_owned_class_field_address_n1563).hxc_cache;
                  hxc_caxecraft_app_TerrainChunkCache_invalidate(hxc_l_tmp_owned_class_field_address_n1564, hxc_l_removedCoordinate);
                  struct hxc_caxecraft_audio_GameAudio *hxc_l_tmp_load_result_n1566 = hxc_l_audio;
                  hxc_l_gc_roots[534] = (const void *)hxc_l_tmp_load_result_n1566;
                  if (hxc_l_tmp_load_result_n1566 == NULL)
                  {
                    abort();
                  }
                  hxc_caxecraft_audio_GameAudio_play(hxc_l_tmp_load_result_n1566, (hxc_string){ (const uint8_t *)"mine", 4, true, NULL });
                  bool hxc_l_tmp_load_result_n1567 = hxc_l_hasCreativeBuilding;
                  bool hxc_l_tmp_short_circuit_result_n488 = hxc_l_tmp_load_result_n1567;
                  if (!hxc_l_tmp_load_result_n1567)
                  {
                    hxc_l_tmp_short_circuit_result_n488 = hxc_l_screen == hxc_caxecraft_app_AppScreen_Playing;
                  }
                  hxc_l_hasCreativeBuilding = hxc_l_tmp_short_circuit_result_n488;
                }
                else
                {
                  struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1571 = hxc_l_session;
                  hxc_l_gc_roots[535] = (const void *)hxc_l_tmp_load_result_n1571;
                  if (hxc_l_tmp_load_result_n1571 == NULL)
                  {
                    abort();
                  }
                  bool hxc_l_tmp_instance_call_result_n1574 = hxc_caxecraft_domain_GameSession_rulesHaveRoomForBlockChange(hxc_l_tmp_load_result_n1571, hxc_l_removedCoordinate, hxc_caxecraft_domain_BlockKind_Air, (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL });
                  if (!hxc_l_tmp_instance_call_result_n1574)
                  {
                    struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n1575 = hxc_l_levelProblems;
                    hxc_l_tmp_static_call_argument_1_owner_n489 = (struct hxc_caxecraft_app_LevelProblem){ .hxc_tag = hxc_caxecraft_app_LevelProblem_RulesBusy };
                    struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_borrow_result_n1577 = hxc_l_tmp_static_call_argument_1_owner_n489;
                    hxc_string hxc_l_tmp_load_result_n1578 = hxc_l_levelLabel;
                    hxc_l_gc_roots[536] = (const void *)hxc_l_uiCatalog;
                    hxc_caxecraft_app_CaxecraftApp_showLevelProblem(hxc_l_tmp_load_result_n1575, hxc_l_tmp_static_call_argument_1_borrow_result_n1577, hxc_l_tmp_load_result_n1578, hxc_l_uiCatalog);
                    hxc_enum_d1b7194a_destroy(&hxc_l_tmp_static_call_argument_1_owner_n489);
                  }
                }
              }
            }
          }
        }
        bool hxc_l_tmp_call_result_n1581 = hxc_caxecraft_app_AppScreen_capturesPointer(hxc_l_screen);
        bool hxc_l_tmp_short_circuit_result_n490 = hxc_l_tmp_call_result_n1581;
        if (hxc_l_tmp_call_result_n1581)
        {
          hxc_l_tmp_short_circuit_result_n490 = !hxc_l_conversation.hxc_has_value;
        }
        bool hxc_l_tmp_short_circuit_load_result_n1583 = hxc_l_tmp_short_circuit_result_n490;
        bool hxc_l_tmp_short_circuit_result_n491 = hxc_l_tmp_short_circuit_load_result_n1583;
        if (hxc_l_tmp_short_circuit_load_result_n1583)
        {
          hxc_l_tmp_short_circuit_result_n491 = !hxc_l_conversationOwnedInput;
        }
        bool hxc_l_tmp_short_circuit_load_result_n1585 = hxc_l_tmp_short_circuit_result_n491;
        bool hxc_l_tmp_short_circuit_result_n492 = hxc_l_tmp_short_circuit_load_result_n1585;
        if (hxc_l_tmp_short_circuit_load_result_n1585)
        {
          hxc_l_tmp_short_circuit_result_n492 = hxc_l_secondaryPressed;
        }
        if (hxc_l_tmp_short_circuit_result_n492)
        {
          if (hxc_l_character.hxc_vitals.hxc_health > 0)
          {
            struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_tmp_call_result_n1590 = hxc_caxecraft_gameplay_Inventory_selectedItem(hxc_l_inventory);
            hxc_l_selectedItem = hxc_l_tmp_call_result_n1590;
            struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_tmp_load_result_n1591 = hxc_l_selectedItem;
            hxc_string hxc_l_tmp_conditional_managed_result_n495 = { 0 };
            if (!hxc_l_tmp_load_result_n1591.hxc_has_value)
            {
              hxc_l_tmp_conditional_managed_result_n495 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
              if (hxc_string_retain(hxc_l_tmp_conditional_managed_result_n495) != HXC_STATUS_OK)
              {
                abort();
              }
            }
            else
            {
              struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_tmp_load_result_n1592 = hxc_l_selectedItem;
              if (!hxc_l_tmp_load_result_n1592.hxc_has_value)
              {
                abort();
              }
              hxc_l_tmp_conditional_managed_result_n495 = hxc_l_tmp_load_result_n1592.hxc_value.hxc_id;
              if (hxc_string_retain(hxc_l_tmp_conditional_managed_result_n495) != HXC_STATUS_OK)
              {
                abort();
              }
            }
            hxc_string hxc_l_tmp_conditional_managed_move_result_n1595 = hxc_l_tmp_conditional_managed_result_n495;
            hxc_l_selectedItemType = hxc_l_tmp_conditional_managed_move_result_n1595;
            struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1596 = hxc_l_session;
            hxc_l_gc_roots[537] = (const void *)hxc_l_tmp_load_result_n1596;
            if (hxc_l_tmp_load_result_n1596 == NULL)
            {
              abort();
            }
            struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_load_result_n1597 = hxc_l_inventory;
            struct hxc_caxecraft_domain_LocalRecoveryResult hxc_l_tmp_instance_call_result_n1599 = hxc_caxecraft_domain_GameSession_useSelectedRecovery(hxc_l_tmp_load_result_n1596, hxc_l_tmp_load_result_n1597, hxc_l_selectedItemType);
            hxc_l_recovery = hxc_l_tmp_instance_call_result_n1599;
            hxc_l_character = hxc_l_recovery.hxc_character;
            if (!hxc_l_recovery.hxc_resolved)
            {
              struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n1602 = hxc_l_levelProblems;
              hxc_l_tmp_static_call_argument_1_owner_n497 = (struct hxc_caxecraft_app_LevelProblem){ .hxc_tag = hxc_caxecraft_app_LevelProblem_RulesBusy };
              struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_borrow_result_n1604 = hxc_l_tmp_static_call_argument_1_owner_n497;
              hxc_string hxc_l_tmp_load_result_n1605 = hxc_l_levelLabel;
              hxc_l_gc_roots[538] = (const void *)hxc_l_uiCatalog;
              hxc_caxecraft_app_CaxecraftApp_showLevelProblem(hxc_l_tmp_load_result_n1602, hxc_l_tmp_static_call_argument_1_borrow_result_n1604, hxc_l_tmp_load_result_n1605, hxc_l_uiCatalog);
              hxc_enum_d1b7194a_destroy(&hxc_l_tmp_static_call_argument_1_owner_n497);
            }
            else
            {
              if (hxc_l_recovery.hxc_decision != 0)
              {
                hxc_l_recoveryFeedback = hxc_l_recovery.hxc_decision;
                hxc_l_recoveryFeedbackFrames = 90;
                struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owner_n498 = hxc_l_recovery.hxc_inventory;
                if (hxc_record_87f21908_retain(&hxc_l_tmp_record_assignment_replacement_owner_n498) != HXC_STATUS_OK)
                {
                  abort();
                }
                struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owned_load_result_n1610 = hxc_l_tmp_record_assignment_replacement_owner_n498;
                hxc_record_87f21908_destroy(&hxc_l_inventory);
                hxc_l_inventory = hxc_l_tmp_record_assignment_replacement_owned_load_result_n1610;
              }
              else
              {
                if (hxc_l_hit.hxc_hit)
                {
                  int32_t hxc_l_tmp_record_field_load_result_n1612 = hxc_l_hit.hxc_previousX;
                  int32_t hxc_l_tmp_record_field_load_result_n1613 = hxc_l_hit.hxc_previousY;
                  struct hxc_caxecraft_scenario_VoxelPoint hxc_l_tmp_call_result_n1615 = hxc_caxecraft_domain_World_coord(hxc_l_tmp_record_field_load_result_n1612, hxc_l_tmp_record_field_load_result_n1613, hxc_l_hit.hxc_previousZ);
                  struct hxc_caxecraft_scenario_VoxelPoint hxc_l_placement = hxc_l_tmp_call_result_n1615;
                  enum hxc_caxecraft_domain_BlockKind hxc_l_tmp_call_result_n1617 = hxc_caxecraft_gameplay_Inventory_selectedBlock(hxc_l_inventory);
                  enum hxc_caxecraft_domain_BlockKind hxc_l_selectedBlock = hxc_l_tmp_call_result_n1617;
                  struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_load_result_n1618 = hxc_l_inventory;
                  int32_t hxc_l_tmp_call_result_n1620 = hxc_caxecraft_gameplay_Inventory_countAt(hxc_l_tmp_load_result_n1618, hxc_l_inventory.hxc_selected);
                  bool hxc_l_hasItem = hxc_l_tmp_call_result_n1620 > 0;
                  int32_t hxc_l_tmp_load_result_n1621 = hxc_l_selectedMode;
                  hxc_string hxc_l_tmp_conditional_managed_result_n503 = { 0 };
                  if (hxc_l_tmp_load_result_n1621 == 1)
                  {
                    hxc_l_tmp_conditional_managed_result_n503 = hxc_l_selectedItemType;
                    if (hxc_string_retain(hxc_l_tmp_conditional_managed_result_n503) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                  }
                  else
                  {
                    hxc_l_tmp_conditional_managed_result_n503 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                    if (hxc_string_retain(hxc_l_tmp_conditional_managed_result_n503) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                  }
                  hxc_string hxc_l_tmp_conditional_managed_move_result_n1623 = hxc_l_tmp_conditional_managed_result_n503;
                  hxc_l_placementItemType = hxc_l_tmp_conditional_managed_move_result_n1623;
                  bool hxc_l_tmp_load_result_n1624 = hxc_l_hasItem;
                  bool hxc_l_tmp_short_circuit_result_n504 = !hxc_l_tmp_load_result_n1624;
                  if (!!hxc_l_tmp_load_result_n1624)
                  {
                    bool hxc_l_tmp_call_result_n1626 = hxc_caxecraft_domain_World_isPlaceable(hxc_l_selectedBlock);
                    hxc_l_tmp_short_circuit_result_n504 = !hxc_l_tmp_call_result_n1626;
                  }
                  bool hxc_l_tmp_short_circuit_load_result_n1627 = hxc_l_tmp_short_circuit_result_n504;
                  bool hxc_l_tmp_short_circuit_result_n505 = hxc_l_tmp_short_circuit_load_result_n1627;
                  if (!hxc_l_tmp_short_circuit_load_result_n1627)
                  {
                    struct hxc_caxecraft_domain_CharacterBody hxc_l_tmp_record_field_load_result_n1628 = hxc_l_character.hxc_body;
                    bool hxc_l_tmp_call_result_n1630 = hxc_caxecraft_domain_CharacterPhysics_canPlaceAt(hxc_l_tmp_record_field_load_result_n1628, hxc_l_placement);
                    hxc_l_tmp_short_circuit_result_n505 = !hxc_l_tmp_call_result_n1630;
                  }
                  bool hxc_l_tmp_short_circuit_load_result_n1631 = hxc_l_tmp_short_circuit_result_n505;
                  bool hxc_l_tmp_short_circuit_result_n506 = hxc_l_tmp_short_circuit_load_result_n1631;
                  if (!hxc_l_tmp_short_circuit_load_result_n1631)
                  {
                    int32_t hxc_l_tmp_load_result_n1632 = hxc_l_selectedMode;
                    bool hxc_l_tmp_short_circuit_result_n507 = hxc_l_tmp_load_result_n1632 == 1;
                    if (hxc_l_tmp_load_result_n1632 == 1)
                    {
                      bool hxc_l_tmp_string_null_equality_result_n508 = hxc_l_placementItemType.data == NULL;
                      hxc_l_tmp_short_circuit_result_n507 = hxc_l_tmp_string_null_equality_result_n508;
                    }
                    hxc_l_tmp_short_circuit_result_n506 = hxc_l_tmp_short_circuit_result_n507;
                  }
                  bool hxc_l_tmp_short_circuit_load_result_n1636 = hxc_l_tmp_short_circuit_result_n506;
                  bool hxc_l_tmp_short_circuit_result_n509 = hxc_l_tmp_short_circuit_load_result_n1636;
                  if (!hxc_l_tmp_short_circuit_load_result_n1636)
                  {
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1637 = hxc_l_session;
                    hxc_l_gc_roots[539] = (const void *)hxc_l_tmp_load_result_n1637;
                    if (hxc_l_tmp_load_result_n1637 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_scenario_VoxelPoint hxc_l_tmp_load_result_n1638 = hxc_l_placement;
                    enum hxc_caxecraft_domain_BlockKind hxc_l_tmp_load_result_n1639 = hxc_l_selectedBlock;
                    bool hxc_l_tmp_instance_call_result_n1641 = hxc_caxecraft_domain_GameSession_placeTerrain(hxc_l_tmp_load_result_n1637, hxc_l_tmp_load_result_n1638, hxc_l_tmp_load_result_n1639, hxc_l_placementItemType);
                    hxc_l_tmp_short_circuit_result_n509 = !hxc_l_tmp_instance_call_result_n1641;
                  }
                  if (hxc_l_tmp_short_circuit_result_n509)
                  {
                    bool hxc_l_tmp_load_result_n1643 = hxc_l_hasItem;
                    bool hxc_l_tmp_short_circuit_result_n510 = hxc_l_tmp_load_result_n1643;
                    if (hxc_l_tmp_load_result_n1643)
                    {
                      struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1644 = hxc_l_session;
                      hxc_l_gc_roots[541] = (const void *)hxc_l_tmp_load_result_n1644;
                      if (hxc_l_tmp_load_result_n1644 == NULL)
                      {
                        abort();
                      }
                      struct hxc_caxecraft_scenario_VoxelPoint hxc_l_tmp_load_result_n1645 = hxc_l_placement;
                      enum hxc_caxecraft_domain_BlockKind hxc_l_tmp_load_result_n1646 = hxc_l_selectedBlock;
                      bool hxc_l_tmp_instance_call_result_n1648 = hxc_caxecraft_domain_GameSession_rulesHaveRoomForBlockChange(hxc_l_tmp_load_result_n1644, hxc_l_tmp_load_result_n1645, hxc_l_tmp_load_result_n1646, hxc_l_placementItemType);
                      hxc_l_tmp_short_circuit_result_n510 = !hxc_l_tmp_instance_call_result_n1648;
                    }
                    if (hxc_l_tmp_short_circuit_result_n510)
                    {
                      struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n1650 = hxc_l_levelProblems;
                      hxc_l_tmp_static_call_argument_1_owner_n511 = (struct hxc_caxecraft_app_LevelProblem){ .hxc_tag = hxc_caxecraft_app_LevelProblem_RulesBusy };
                      struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_borrow_result_n1652 = hxc_l_tmp_static_call_argument_1_owner_n511;
                      hxc_string hxc_l_tmp_load_result_n1653 = hxc_l_levelLabel;
                      hxc_l_gc_roots[542] = (const void *)hxc_l_uiCatalog;
                      hxc_caxecraft_app_CaxecraftApp_showLevelProblem(hxc_l_tmp_load_result_n1650, hxc_l_tmp_static_call_argument_1_borrow_result_n1652, hxc_l_tmp_load_result_n1653, hxc_l_uiCatalog);
                      hxc_enum_d1b7194a_destroy(&hxc_l_tmp_static_call_argument_1_owner_n511);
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
                    struct hxc_caxecraft_app_TerrainRenderer *hxc_l_tmp_owned_class_field_address_n1655 = &(*hxc_l_self).hxc_terrainRenderer;
                    struct hxc_caxecraft_app_TerrainChunkCache *hxc_l_tmp_owned_class_field_address_n1656 = &(*hxc_l_tmp_owned_class_field_address_n1655).hxc_cache;
                    hxc_caxecraft_app_TerrainChunkCache_invalidate(hxc_l_tmp_owned_class_field_address_n1656, hxc_l_placement);
                    struct hxc_caxecraft_audio_GameAudio *hxc_l_tmp_load_result_n1658 = hxc_l_audio;
                    hxc_l_gc_roots[540] = (const void *)hxc_l_tmp_load_result_n1658;
                    if (hxc_l_tmp_load_result_n1658 == NULL)
                    {
                      abort();
                    }
                    hxc_caxecraft_audio_GameAudio_play(hxc_l_tmp_load_result_n1658, (hxc_string){ (const uint8_t *)"place", 5, true, NULL });
                    if (hxc_l_selectedMode == 1)
                    {
                      struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_call_result_n1661 = hxc_caxecraft_gameplay_Inventory_consumeSelected(hxc_l_inventory);
                      hxc_record_87f21908_destroy(&hxc_l_inventory);
                      hxc_l_inventory = hxc_l_tmp_call_result_n1661;
                    }
                    else
                    {
                      bool hxc_l_tmp_load_result_n1662 = hxc_l_hasCreativeBuilding;
                      bool hxc_l_tmp_short_circuit_result_n512 = hxc_l_tmp_load_result_n1662;
                      if (!hxc_l_tmp_load_result_n1662)
                      {
                        hxc_l_tmp_short_circuit_result_n512 = hxc_l_screen == hxc_caxecraft_app_AppScreen_Playing;
                      }
                      hxc_l_hasCreativeBuilding = hxc_l_tmp_short_circuit_result_n512;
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
        bool hxc_l_tmp_call_result_n1669 = hxc_caxecraft_app_AppScreen_pausesSimulation(hxc_l_screen);
        if (!hxc_l_tmp_call_result_n1669)
        {
          struct hxc_array_ref *hxc_l_tmp_load_result_n1670 = hxc_l_itemDrops;
          double hxc_l_tmp_record_field_load_result_n1671 = hxc_l_character.hxc_body.hxc_x;
          double hxc_l_tmp_record_field_load_result_n1672 = hxc_l_character.hxc_body.hxc_y;
          bool hxc_l_tmp_call_result_n1674 = hxc_caxecraft_gameplay_ItemDrop_anyInRange(hxc_l_tmp_load_result_n1670, hxc_l_tmp_record_field_load_result_n1671, hxc_l_tmp_record_field_load_result_n1672, hxc_l_character.hxc_body.hxc_z);
          if (hxc_l_tmp_call_result_n1674)
          {
            struct hxc_array_ref *hxc_l_tmp_load_result_n1675 = hxc_l_itemDrops;
            struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_load_result_n1676 = hxc_l_inventory;
            double hxc_l_tmp_record_field_load_result_n1677 = hxc_l_character.hxc_body.hxc_x;
            double hxc_l_tmp_record_field_load_result_n1678 = hxc_l_character.hxc_body.hxc_y;
            struct hxc_caxecraft_gameplay_DropCollection hxc_l_tmp_call_result_n1680 = hxc_caxecraft_gameplay_ItemDrop_collectInRange(hxc_l_tmp_load_result_n1675, hxc_l_tmp_load_result_n1676, hxc_l_tmp_record_field_load_result_n1677, hxc_l_tmp_record_field_load_result_n1678, hxc_l_character.hxc_body.hxc_z);
            hxc_l_collection = hxc_l_tmp_call_result_n1680;
            struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owner_n514 = hxc_l_collection.hxc_inventory;
            if (hxc_record_87f21908_retain(&hxc_l_tmp_record_assignment_replacement_owner_n514) != HXC_STATUS_OK)
            {
              abort();
            }
            struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owned_load_result_n1682 = hxc_l_tmp_record_assignment_replacement_owner_n514;
            hxc_record_87f21908_destroy(&hxc_l_inventory);
            hxc_l_inventory = hxc_l_tmp_record_assignment_replacement_owned_load_result_n1682;
            struct hxc_array_ref *hxc_l_tmp_array_local_assignment_replacement_owner_n515 = hxc_l_collection.hxc_remaining;
            if (hxc_array_ref_retain(hxc_l_tmp_array_local_assignment_replacement_owner_n515) != HXC_STATUS_OK)
            {
              abort();
            }
            struct hxc_array_ref *hxc_l_tmp_array_local_assignment_replacement_owned_load_result_n1684 = hxc_l_tmp_array_local_assignment_replacement_owner_n515;
            if (hxc_array_ref_release(hxc_l_itemDrops) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_itemDrops = hxc_l_tmp_array_local_assignment_replacement_owned_load_result_n1684;
            if (hxc_l_collection.hxc_collected > 0)
            {
              struct hxc_caxecraft_audio_GameAudio *hxc_l_tmp_load_result_n1686 = hxc_l_audio;
              hxc_l_gc_roots[543] = (const void *)hxc_l_tmp_load_result_n1686;
              if (hxc_l_tmp_load_result_n1686 == NULL)
              {
                abort();
              }
              hxc_caxecraft_audio_GameAudio_play(hxc_l_tmp_load_result_n1686, (hxc_string){ (const uint8_t *)"pick-up", 7, true, NULL });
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
        if (hxc_l_enemyAttackFrames > 0)
        {
          hxc_l_enemyAttackFrames = hxc_i32_subtract_wrapping(hxc_l_enemyAttackFrames, 1);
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
        struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1706 = hxc_l_session;
        hxc_l_gc_roots[544] = (const void *)hxc_l_tmp_load_result_n1706;
        if (hxc_l_tmp_load_result_n1706 == NULL)
        {
          abort();
        }
        struct hxc_caxecraft_domain_GameView hxc_l_tmp_instance_call_result_n1707 = hxc_caxecraft_domain_GameSession_view(hxc_l_tmp_load_result_n1706);
        hxc_l_committedView = hxc_l_tmp_instance_call_result_n1707;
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
        struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1711 = hxc_l_session;
        hxc_l_gc_roots[545] = (const void *)hxc_l_tmp_load_result_n1711;
        hxc_l_gc_roots[546] = (const void *)hxc_l_levelView_h16c29e5b8478;
        struct hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget hxc_l_tmp_call_result_n1713 = hxc_caxecraft_app_CaxecraftApp_nearestAvailableInteraction(hxc_l_tmp_load_result_n1711, hxc_l_levelView_h16c29e5b8478);
        hxc_l_tmp_static_call_argument_0_owner_n518 = hxc_l_tmp_call_result_n1713;
        enum hxc_caxecraft_app_InteractionPrompt hxc_l_tmp_call_result_n1715 = hxc_caxecraft_app_CaxecraftApp_promptForAvailableInteraction(hxc_l_tmp_static_call_argument_0_owner_n518);
        hxc_l_availableInteractionPrompt = hxc_l_tmp_call_result_n1715;
        struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1716 = hxc_l_session;
        hxc_l_gc_roots[547] = (const void *)hxc_l_tmp_load_result_n1716;
        if (hxc_l_tmp_load_result_n1716 == NULL)
        {
          abort();
        }
        struct hxc_array_ref *hxc_l_tmp_instance_call_result_n1717 = hxc_caxecraft_domain_GameSession_actorControllerStateSnapshots(hxc_l_tmp_load_result_n1716);
        hxc_l_presentationActorPhases = hxc_l_tmp_instance_call_result_n1717;
        struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1718 = hxc_l_session;
        hxc_l_gc_roots[548] = (const void *)hxc_l_tmp_load_result_n1718;
        struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1719 = hxc_l_levelView_h16c29e5b8478;
        hxc_l_gc_roots[549] = (const void *)hxc_l_tmp_load_result_n1719;
        struct hxc_array_ref *hxc_l_tmp_call_result_n1721 = hxc_caxecraft_app_EnemyRoster_observeEnemies(hxc_l_tmp_load_result_n1718, hxc_l_tmp_load_result_n1719, hxc_l_presentationActorPhases);
        hxc_l_presentationEnemies = hxc_l_tmp_call_result_n1721;
        struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1722 = hxc_l_session;
        hxc_l_gc_roots[550] = (const void *)hxc_l_tmp_load_result_n1722;
        struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1723 = hxc_l_levelView_h16c29e5b8478;
        hxc_l_gc_roots[551] = (const void *)hxc_l_tmp_load_result_n1723;
        bool hxc_l_tmp_call_result_n1725 = hxc_caxecraft_app_CaxecraftApp_dialogueActorsAreValid(hxc_l_tmp_load_result_n1722, hxc_l_tmp_load_result_n1723, hxc_l_presentationActorPhases);
        bool hxc_l_tmp_short_circuit_result_n521 = !hxc_l_tmp_call_result_n1725;
        if (!!hxc_l_tmp_call_result_n1725)
        {
          bool hxc_l_tmp_array_reference_equality_result_n522 = hxc_l_presentationEnemies == NULL;
          hxc_l_tmp_short_circuit_result_n521 = hxc_l_tmp_array_reference_equality_result_n522;
        }
        if (hxc_l_tmp_short_circuit_result_n521)
        {
          hxc_l_levelFault = true;
        }
        bool hxc_l_tmp_array_reference_equality_result_n523 = hxc_l_presentationEnemies == NULL;
        bool hxc_l_tmp_array_reference_equality_result_result_n1730 = hxc_l_tmp_array_reference_equality_result_n523;
        struct hxc_array_ref *hxc_l_tmp_conditional_managed_result_n524 = { 0 };
        if (hxc_l_tmp_array_reference_equality_result_result_n1730)
        {
          struct hxc_array_ref *hxc_l_tmp_array_create_result_n1731 = NULL;
          if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(struct hxc_caxecraft_app_EnemyObservation), _Alignof(struct hxc_caxecraft_app_EnemyObservation), NULL, hxc_array_d2712f07_element_copy, hxc_array_d2712f07_element_assign, hxc_array_d2712f07_element_destroy }, &hxc_l_tmp_array_create_result_n1731) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_l_tmp_conditional_managed_result_n524 = hxc_l_tmp_array_create_result_n1731;
        }
        else
        {
          hxc_l_tmp_conditional_managed_result_n524 = hxc_l_presentationEnemies;
          if (hxc_array_ref_retain(hxc_l_tmp_conditional_managed_result_n524) != HXC_STATUS_OK)
          {
            abort();
          }
        }
        struct hxc_array_ref *hxc_l_tmp_conditional_managed_move_result_n1733 = hxc_l_tmp_conditional_managed_result_n524;
        if (hxc_array_ref_release(hxc_l_enemies) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_enemies = hxc_l_tmp_conditional_managed_move_result_n1733;
        struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1734 = hxc_l_session;
        hxc_l_gc_roots[552] = (const void *)hxc_l_tmp_load_result_n1734;
        hxc_l_gc_roots[553] = (const void *)hxc_l_levelView_h16c29e5b8478;
        struct hxc_array_ref *hxc_l_tmp_call_result_n1736 = hxc_caxecraft_app_CaxecraftApp_dialogueActorSnapshots(hxc_l_tmp_load_result_n1734, hxc_l_levelView_h16c29e5b8478);
        hxc_l_dialogueActors = hxc_l_tmp_call_result_n1736;
        int32_t hxc_l_completedTicks = hxc_l_committedView.hxc_completedTicks;
        if (hxc_l_resetMotionThisFrame)
        {
          struct hxc_caxecraft_app_MotionHistory hxc_l_tmp_call_result_n1740 = hxc_caxecraft_app_MotionInterpolation_start(hxc_l_character.hxc_body);
          hxc_l_motionHistory = hxc_l_tmp_call_result_n1740;
        }
        struct hxc_caxecraft_app_MotionHistory hxc_l_tmp_load_result_n1741 = hxc_l_motionHistory;
        struct hxc_caxecraft_domain_CompanionPoint hxc_l_tmp_call_result_n1743 = hxc_caxecraft_app_MotionInterpolation_sample(hxc_l_tmp_load_result_n1741, hxc_l_accumulator, 0.05);
        struct hxc_caxecraft_domain_CompanionPoint hxc_l_renderPosition = hxc_l_tmp_call_result_n1743;
        double hxc_l_tmp_record_field_load_result_n1744 = hxc_l_renderPosition.hxc_x;
        double hxc_l_tmp_record_field_load_result_n1745 = hxc_l_renderPosition.hxc_y;
        struct hxc_caxecraft_domain_CharacterBody hxc_l_tmp_call_result_n1747 = hxc_caxecraft_domain_CharacterPhysics_body(hxc_l_tmp_record_field_load_result_n1744, hxc_l_tmp_record_field_load_result_n1745, hxc_l_renderPosition.hxc_z);
        struct hxc_caxecraft_domain_CharacterBody hxc_l_presentationBody = hxc_l_tmp_call_result_n1747;
        struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1748 = hxc_l_session;
        hxc_l_gc_roots[554] = (const void *)hxc_l_tmp_load_result_n1748;
        if (hxc_l_tmp_load_result_n1748 == NULL)
        {
          abort();
        }
        enum hxc_caxecraft_domain_PlayerCameraMode hxc_l_tmp_load_result_n1749 = hxc_l_cameraMode;
        struct hxc_caxecraft_domain_CharacterBody hxc_l_tmp_load_result_n1750 = hxc_l_presentationBody;
        double hxc_l_tmp_load_result_n1751 = hxc_l_lookX;
        double hxc_l_tmp_load_result_n1752 = hxc_l_lookY;
        struct hxc_caxecraft_domain_PlayerCameraView hxc_l_tmp_instance_call_result_n1754 = hxc_caxecraft_domain_GameSession_playerCamera(hxc_l_tmp_load_result_n1748, hxc_l_tmp_load_result_n1749, hxc_l_tmp_load_result_n1750, hxc_l_tmp_load_result_n1751, hxc_l_tmp_load_result_n1752, hxc_l_lookZ);
        struct hxc_caxecraft_domain_PlayerCameraView hxc_l_cameraView = hxc_l_tmp_instance_call_result_n1754;
        double hxc_l_eyeX = hxc_l_cameraView.hxc_positionX;
        double hxc_l_eyeY = hxc_l_cameraView.hxc_positionY;
        double hxc_l_eyeZ = hxc_l_cameraView.hxc_positionZ;
        double hxc_l_tmp_load_result_n1758 = hxc_l_eyeX;
        double hxc_l_tmp_load_result_n1759 = hxc_l_eyeY;
        struct Vector3 hxc_l_this1_h35e8c82fbc4f = (struct Vector3){ .x = (float)hxc_l_tmp_load_result_n1758, .y = (float)hxc_l_tmp_load_result_n1759, .z = (float)hxc_l_eyeZ };
        double hxc_l_y_h81c987cdd9f5 = hxc_l_cameraView.hxc_targetY;
        double hxc_l_z_h3fce20fcb0c0 = hxc_l_cameraView.hxc_targetZ;
        struct Vector3 hxc_l_tmp_load_result_n1764 = hxc_l_this1_h35e8c82fbc4f;
        double hxc_l_tmp_record_field_load_result_n1765 = hxc_l_cameraView.hxc_targetX;
        double hxc_l_tmp_load_result_n1766 = hxc_l_y_h81c987cdd9f5;
        struct Camera3D hxc_l_camera = (struct Camera3D){ .position = hxc_l_tmp_load_result_n1764, .target = (struct Vector3){ .x = (float)hxc_l_tmp_record_field_load_result_n1765, .y = (float)hxc_l_tmp_load_result_n1766, .z = (float)hxc_l_z_h3fce20fcb0c0 }, .up = (struct Vector3){ .x = (float)0.0, .y = (float)1.0, .z = (float)0.0 }, .fovy = (float)70.0, .projection = 0 };
        BeginDrawing();
        if (hxc_l_onTitle)
        {
          hxc_string hxc_l_locale1_h4d97edac394b = { 0 };
          switch (hxc_l_locale) {
            case 0:
              {
                hxc_l_locale1_h4d97edac394b = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                if (hxc_string_retain(hxc_l_locale1_h4d97edac394b) != HXC_STATUS_OK)
                {
                  abort();
                }
                break;
              }
            case 1:
              {
                hxc_l_locale1_h4d97edac394b = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                if (hxc_string_retain(hxc_l_locale1_h4d97edac394b) != HXC_STATUS_OK)
                {
                  abort();
                }
                break;
              }
            default:
              {
                hxc_l_locale1_h4d97edac394b = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                if (hxc_string_retain(hxc_l_locale1_h4d97edac394b) != HXC_STATUS_OK)
                {
                  abort();
                }
                break;
              }
          }
          hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n1773 = hxc_l_locale1_h4d97edac394b;
          hxc_l_tmp_managed_flow_owner_n538 = hxc_l_tmp_managed_flow_carrier_move_result_n1773;
          struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1774 = hxc_l_levelView_h16c29e5b8478;
          hxc_l_gc_roots[555] = (const void *)hxc_l_tmp_load_result_n1774;
          if (hxc_l_tmp_load_result_n1774 == NULL)
          {
            abort();
          }
          struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n1775 = (*hxc_l_tmp_load_result_n1774).hxc_levelPresentation;
          hxc_l_gc_roots[556] = (const void *)hxc_l_tmp_class_field_load_result_n1775;
          if (hxc_l_tmp_class_field_load_result_n1775 == NULL)
          {
            abort();
          }
          hxc_string hxc_l_tmp_instance_call_result_n1777 = hxc_caxecraft_content_RuntimeLevelPresentation_message(hxc_l_tmp_class_field_load_result_n1775, (hxc_string){ (const uint8_t *)"adventure_tagline", 17, true, NULL }, hxc_l_tmp_managed_flow_owner_n538);
          hxc_l_adventureTagline = hxc_l_tmp_instance_call_result_n1777;
          int32_t hxc_l_tmp_native_call_result_n1778 = GetScreenWidth();
          int32_t hxc_l_width_hcc06c2ce2b3d = (int32_t)hxc_l_tmp_native_call_result_n1778;
          int32_t hxc_l_tmp_native_call_result_n1779 = GetScreenHeight();
          int32_t hxc_l_height_hb85bff5ae612 = (int32_t)hxc_l_tmp_native_call_result_n1779;
          if (hxc_l_titleTextureReady)
          {
            struct Color hxc_l_this1_h9db294ddc03c = (struct Color){ .r = 255, .g = 255, .b = 255, .a = 255 };
            struct Texture hxc_l_tmp_load_result_n1782 = hxc_l_titleTexture;
            double hxc_l_imageAspect = hxc_f64_divide_zero_safe((double)(int32_t)hxc_l_tmp_load_result_n1782.width, (double)(int32_t)hxc_l_titleTexture.height);
            int32_t hxc_l_tmp_load_result_n1786 = hxc_l_width_hcc06c2ce2b3d;
            double hxc_l_screenAspect = hxc_f64_divide_zero_safe((double)hxc_l_tmp_load_result_n1786, (double)hxc_l_height_hb85bff5ae612);
            double hxc_l_sourceX = 0.0;
            double hxc_l_sourceY = 0.0;
            double hxc_l_sourceWidth = (double)(int32_t)hxc_l_titleTexture.width;
            double hxc_l_sourceHeight = (double)(int32_t)hxc_l_titleTexture.height;
            double hxc_l_tmp_load_result_n1792 = hxc_l_screenAspect;
            if (hxc_l_tmp_load_result_n1792 > hxc_l_imageAspect)
            {
              struct Texture hxc_l_tmp_load_result_n1794 = hxc_l_titleTexture;
              hxc_l_sourceHeight = hxc_f64_divide_zero_safe((double)(int32_t)hxc_l_tmp_load_result_n1794.width, hxc_l_screenAspect);
              struct Texture hxc_l_tmp_load_result_n1797 = hxc_l_titleTexture;
              hxc_l_sourceY = ((double)(int32_t)hxc_l_tmp_load_result_n1797.height - hxc_l_sourceHeight) * 0.5;
            }
            else
            {
              struct Texture hxc_l_tmp_load_result_n1800 = hxc_l_titleTexture;
              hxc_l_sourceWidth = (double)(int32_t)hxc_l_tmp_load_result_n1800.height * hxc_l_screenAspect;
              struct Texture hxc_l_tmp_load_result_n1803 = hxc_l_titleTexture;
              hxc_l_sourceX = ((double)(int32_t)hxc_l_tmp_load_result_n1803.width - hxc_l_sourceWidth) * 0.5;
            }
            struct Texture hxc_l_tmp_load_result_n1806 = hxc_l_titleTexture;
            double hxc_l_tmp_load_result_n1807 = hxc_l_sourceX;
            double hxc_l_tmp_load_result_n1808 = hxc_l_sourceY;
            double hxc_l_tmp_load_result_n1809 = hxc_l_sourceWidth;
            double hxc_l_tmp_load_result_n1810 = hxc_l_sourceHeight;
            int32_t hxc_l_tmp_load_result_n1812 = hxc_l_width_hcc06c2ce2b3d;
            int32_t hxc_l_tmp_load_result_n1813 = hxc_l_height_hb85bff5ae612;
            DrawTexturePro(hxc_l_tmp_load_result_n1806, (struct Rectangle){ .x = (float)hxc_l_tmp_load_result_n1807, .y = (float)hxc_l_tmp_load_result_n1808, .width = (float)hxc_l_tmp_load_result_n1809, .height = (float)hxc_l_tmp_load_result_n1810 }, (struct Rectangle){ .x = (float)0.0, .y = (float)0.0, .width = (float)((double)hxc_l_tmp_load_result_n1812 + 0.0), .height = (float)((double)hxc_l_tmp_load_result_n1813 + 0.0) }, (struct Vector2){ .x = (float)0.0, .y = (float)0.0 }, (float)0.0, hxc_l_this1_h9db294ddc03c);
          }
          else
          {
            ClearBackground((struct Color){ .r = 126, .g = 190, .b = 201, .a = 255 });
          }
          struct Color hxc_l_this1_ha9de08294e32 = (struct Color){ .r = 4, .g = 14, .b = 23, .a = 132 };
          int32_t hxc_l_tmp_load_result_n1819 = hxc_l_width_hcc06c2ce2b3d;
          int32_t hxc_l_tmp_load_result_n1820 = hxc_l_height_hb85bff5ae612;
          DrawRectangle((int32_t)0, (int32_t)0, (int32_t)hxc_l_tmp_load_result_n1819, (int32_t)hxc_l_tmp_load_result_n1820, hxc_l_this1_ha9de08294e32);
          if (hxc_l_wordmarkTextureReady)
          {
            int32_t hxc_l_centerX = hxc_l_width_hcc06c2ce2b3d / 2;
            struct Color hxc_l_this1_hd9ff2abb5528 = (struct Color){ .r = 255, .g = 255, .b = 255, .a = 255 };
            double hxc_l_scale = hxc_f64_divide_zero_safe((double)560, (double)(int32_t)hxc_l_wordmarkTexture.width);
            double hxc_l_heightScale = hxc_f64_divide_zero_safe((double)132, (double)(int32_t)hxc_l_wordmarkTexture.height);
            double hxc_l_tmp_load_result_n1829 = hxc_l_heightScale;
            if (hxc_l_tmp_load_result_n1829 < hxc_l_scale)
            {
              hxc_l_scale = hxc_l_heightScale;
            }
            struct Texture hxc_l_tmp_load_result_n1832 = hxc_l_wordmarkTexture;
            double hxc_l_width_hd313262f82e9 = (double)(int32_t)hxc_l_tmp_load_result_n1832.width * hxc_l_scale;
            struct Texture hxc_l_tmp_load_result_n1835 = hxc_l_wordmarkTexture;
            double hxc_l_height_ha223dc127913 = (double)(int32_t)hxc_l_tmp_load_result_n1835.height * hxc_l_scale;
            double hxc_l_width1 = (double)(int32_t)hxc_l_wordmarkTexture.width + 0.0;
            double hxc_l_height1 = (double)(int32_t)hxc_l_wordmarkTexture.height + 0.0;
            struct Texture hxc_l_tmp_load_result_n1842 = hxc_l_wordmarkTexture;
            double hxc_l_tmp_load_result_n1843 = hxc_l_width1;
            double hxc_l_tmp_load_result_n1844 = hxc_l_height1;
            int32_t hxc_l_tmp_load_result_n1846 = hxc_l_centerX;
            double hxc_l_tmp_load_result_n1847 = hxc_l_width_hd313262f82e9;
            double hxc_l_tmp_load_result_n1848 = hxc_l_width_hd313262f82e9;
            double hxc_l_tmp_load_result_n1849 = hxc_l_height_ha223dc127913;
            DrawTexturePro(hxc_l_tmp_load_result_n1842, (struct Rectangle){ .x = (float)0.0, .y = (float)0.0, .width = (float)hxc_l_tmp_load_result_n1843, .height = (float)hxc_l_tmp_load_result_n1844 }, (struct Rectangle){ .x = (float)((double)hxc_l_tmp_load_result_n1846 - hxc_l_tmp_load_result_n1847 * 0.5), .y = (float)28.0, .width = (float)hxc_l_tmp_load_result_n1848, .height = (float)hxc_l_tmp_load_result_n1849 }, (struct Vector2){ .x = (float)0.0, .y = (float)0.0 }, (float)0.0, hxc_l_this1_hd9ff2abb5528);
          }
          else
          {
            int32_t hxc_l_x_hb3b4f01e2920 = hxc_i32_subtract_wrapping(hxc_l_width_hcc06c2ce2b3d / 2, 92);
            struct Color hxc_l_this1_h195ce7316e68 = (struct Color){ .r = 242, .g = 249, .b = 245, .a = 255 };
            struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n1855 = hxc_l_uiCatalog;
            hxc_l_gc_roots[557] = (const void *)hxc_l_tmp_load_result_n1855;
            if (hxc_l_tmp_load_result_n1855 == NULL)
            {
              abort();
            }
            hxc_string hxc_l_tmp_instance_call_result_n1857 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_tmp_load_result_n1855, hxc_l_locale, (hxc_string){ (const uint8_t *)"title_fallback", 14, true, NULL });
            hxc_l_tmp_cstring_arg_owner_owner_n560 = hxc_l_tmp_instance_call_result_n1857;
            hxc_string hxc_l_tmp_cstring_arg_owner_borrow_result_n1858 = hxc_l_tmp_cstring_arg_owner_owner_n560;
            int32_t hxc_l_tmp_load_result_n1859 = hxc_l_x_hb3b4f01e2920;
            struct Color hxc_l_tmp_load_result_n1860 = hxc_l_this1_h195ce7316e68;
            hxc_call_cstring hxc_l_tmp_string_prepare_cstring_result_n1861 = HXC_CALL_CSTRING_INITIALIZER;
            if (hxc_string_prepare_call_cstring(&hxc_l_tmp_cstring_arg_owner_borrow_result_n1858, hxc_default_allocator(), &hxc_l_tmp_string_prepare_cstring_result_n1861) != HXC_STATUS_OK)
            {
              abort();
            }
            DrawText(hxc_l_tmp_string_prepare_cstring_result_n1861.data, (int32_t)hxc_l_tmp_load_result_n1859, (int32_t)52, (int32_t)34, hxc_l_tmp_load_result_n1860);
            if (hxc_call_cstring_dispose(&hxc_l_tmp_string_prepare_cstring_result_n1861) != HXC_STATUS_OK)
            {
              abort();
            }
            if (hxc_string_release(&hxc_l_tmp_cstring_arg_owner_owner_n560) != HXC_STATUS_OK)
            {
              abort();
            }
          }
          int32_t hxc_l_firstTop = hxc_i32_subtract_wrapping(hxc_l_height_hb85bff5ae612, 293);
          int32_t hxc_l_left_h214efdb936f7 = hxc_i32_subtract_wrapping(hxc_l_width_hcc06c2ce2b3d / 2, 180);
          bool hxc_l_tmp_load_result_n1864 = hxc_l_myWorldsHighlighted;
          bool hxc_l_tmp_short_circuit_result_n563 = !hxc_l_tmp_load_result_n1864;
          if (!hxc_l_tmp_load_result_n1864)
          {
            hxc_l_tmp_short_circuit_result_n563 = hxc_l_selectedMode == 0;
          }
          if (hxc_l_tmp_short_circuit_result_n563)
          {
            struct Color hxc_l_this1_h5594d8841273 = (struct Color){ .r = 16, .g = 88, .b = 102, .a = 232 };
            int32_t hxc_l_tmp_load_result_n1868 = hxc_l_left_h214efdb936f7;
            int32_t hxc_l_tmp_load_result_n1869 = hxc_l_firstTop;
            DrawRectangle((int32_t)hxc_l_tmp_load_result_n1868, (int32_t)hxc_l_tmp_load_result_n1869, (int32_t)360, (int32_t)54, hxc_l_this1_h5594d8841273);
            struct Color hxc_l_this1_h4d4d5a0fa06a = (struct Color){ .r = 255, .g = 190, .b = 55, .a = 255 };
            int32_t hxc_l_tmp_load_result_n1872 = hxc_l_left_h214efdb936f7;
            int32_t hxc_l_tmp_load_result_n1873 = hxc_l_firstTop;
            DrawRectangleLines((int32_t)hxc_l_tmp_load_result_n1872, (int32_t)hxc_l_tmp_load_result_n1873, (int32_t)360, (int32_t)54, hxc_l_this1_h4d4d5a0fa06a);
          }
          else
          {
            struct Color hxc_l_this1_hddca74b97d82 = (struct Color){ .r = 6, .g = 26, .b = 36, .a = 218 };
            int32_t hxc_l_tmp_load_result_n1876 = hxc_l_left_h214efdb936f7;
            int32_t hxc_l_tmp_load_result_n1877 = hxc_l_firstTop;
            DrawRectangle((int32_t)hxc_l_tmp_load_result_n1876, (int32_t)hxc_l_tmp_load_result_n1877, (int32_t)360, (int32_t)54, hxc_l_this1_hddca74b97d82);
            struct Color hxc_l_this1_h12124f23f24d = (struct Color){ .r = 92, .g = 194, .b = 188, .a = 255 };
            int32_t hxc_l_tmp_load_result_n1880 = hxc_l_left_h214efdb936f7;
            int32_t hxc_l_tmp_load_result_n1881 = hxc_l_firstTop;
            DrawRectangleLines((int32_t)hxc_l_tmp_load_result_n1880, (int32_t)hxc_l_tmp_load_result_n1881, (int32_t)360, (int32_t)54, hxc_l_this1_h12124f23f24d);
          }
          struct Color hxc_l_this1_hfc197968b885 = (struct Color){ .r = 242, .g = 249, .b = 245, .a = 255 };
          struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n1884 = hxc_l_uiCatalog;
          hxc_l_gc_roots[558] = (const void *)hxc_l_tmp_load_result_n1884;
          if (hxc_l_tmp_load_result_n1884 == NULL)
          {
            abort();
          }
          hxc_string hxc_l_tmp_instance_call_result_n1886 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_tmp_load_result_n1884, hxc_l_locale, (hxc_string){ (const uint8_t *)"menu_creative", 13, true, NULL });
          hxc_l_tmp_cstring_arg_owner_owner_n569 = hxc_l_tmp_instance_call_result_n1886;
          hxc_string hxc_l_tmp_cstring_arg_owner_borrow_result_n1887 = hxc_l_tmp_cstring_arg_owner_owner_n569;
          int32_t hxc_l_tmp_load_result_n1888 = hxc_l_left_h214efdb936f7;
          int32_t hxc_l_tmp_load_result_n1889 = hxc_l_firstTop;
          struct Color hxc_l_tmp_load_result_n1890 = hxc_l_this1_hfc197968b885;
          hxc_call_cstring hxc_l_tmp_string_prepare_cstring_result_n1891 = HXC_CALL_CSTRING_INITIALIZER;
          if (hxc_string_prepare_call_cstring(&hxc_l_tmp_cstring_arg_owner_borrow_result_n1887, hxc_default_allocator(), &hxc_l_tmp_string_prepare_cstring_result_n1891) != HXC_STATUS_OK)
          {
            abort();
          }
          DrawText(hxc_l_tmp_string_prepare_cstring_result_n1891.data, (int32_t)hxc_i32_add_wrapping(hxc_l_tmp_load_result_n1888, 28), (int32_t)hxc_i32_add_wrapping(hxc_l_tmp_load_result_n1889, 16), (int32_t)21, hxc_l_tmp_load_result_n1890);
          if (hxc_call_cstring_dispose(&hxc_l_tmp_string_prepare_cstring_result_n1891) != HXC_STATUS_OK)
          {
            abort();
          }
          int32_t hxc_l_top_h5251e48cc2c1 = hxc_i32_add_wrapping(hxc_i32_add_wrapping(hxc_l_firstTop, 54), 14);
          int32_t hxc_l_left_h56829c4b1291 = hxc_i32_subtract_wrapping(hxc_l_width_hcc06c2ce2b3d / 2, 180);
          bool hxc_l_tmp_load_result_n1894 = hxc_l_myWorldsHighlighted;
          bool hxc_l_tmp_short_circuit_result_n572 = !hxc_l_tmp_load_result_n1894;
          if (!hxc_l_tmp_load_result_n1894)
          {
            hxc_l_tmp_short_circuit_result_n572 = hxc_l_selectedMode == 1;
          }
          if (hxc_l_tmp_short_circuit_result_n572)
          {
            struct Color hxc_l_this1_h61b0fa5b9593 = (struct Color){ .r = 16, .g = 88, .b = 102, .a = 232 };
            int32_t hxc_l_tmp_load_result_n1898 = hxc_l_left_h56829c4b1291;
            int32_t hxc_l_tmp_load_result_n1899 = hxc_l_top_h5251e48cc2c1;
            DrawRectangle((int32_t)hxc_l_tmp_load_result_n1898, (int32_t)hxc_l_tmp_load_result_n1899, (int32_t)360, (int32_t)54, hxc_l_this1_h61b0fa5b9593);
            struct Color hxc_l_this1_hb0ad7cf263e1 = (struct Color){ .r = 255, .g = 190, .b = 55, .a = 255 };
            int32_t hxc_l_tmp_load_result_n1902 = hxc_l_left_h56829c4b1291;
            int32_t hxc_l_tmp_load_result_n1903 = hxc_l_top_h5251e48cc2c1;
            DrawRectangleLines((int32_t)hxc_l_tmp_load_result_n1902, (int32_t)hxc_l_tmp_load_result_n1903, (int32_t)360, (int32_t)54, hxc_l_this1_hb0ad7cf263e1);
          }
          else
          {
            struct Color hxc_l_this1_hfdff10c89e67 = (struct Color){ .r = 6, .g = 26, .b = 36, .a = 218 };
            int32_t hxc_l_tmp_load_result_n1906 = hxc_l_left_h56829c4b1291;
            int32_t hxc_l_tmp_load_result_n1907 = hxc_l_top_h5251e48cc2c1;
            DrawRectangle((int32_t)hxc_l_tmp_load_result_n1906, (int32_t)hxc_l_tmp_load_result_n1907, (int32_t)360, (int32_t)54, hxc_l_this1_hfdff10c89e67);
            struct Color hxc_l_this1_h69610a43ffaa = (struct Color){ .r = 92, .g = 194, .b = 188, .a = 255 };
            int32_t hxc_l_tmp_load_result_n1910 = hxc_l_left_h56829c4b1291;
            int32_t hxc_l_tmp_load_result_n1911 = hxc_l_top_h5251e48cc2c1;
            DrawRectangleLines((int32_t)hxc_l_tmp_load_result_n1910, (int32_t)hxc_l_tmp_load_result_n1911, (int32_t)360, (int32_t)54, hxc_l_this1_h69610a43ffaa);
          }
          struct Color hxc_l_this1_he32b788055e1 = (struct Color){ .r = 242, .g = 249, .b = 245, .a = 255 };
          struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n1914 = hxc_l_uiCatalog;
          hxc_l_gc_roots[559] = (const void *)hxc_l_tmp_load_result_n1914;
          if (hxc_l_tmp_load_result_n1914 == NULL)
          {
            abort();
          }
          hxc_string hxc_l_tmp_instance_call_result_n1916 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_tmp_load_result_n1914, hxc_l_locale, (hxc_string){ (const uint8_t *)"menu_adventure", 14, true, NULL });
          hxc_l_tmp_cstring_arg_owner_owner_n578 = hxc_l_tmp_instance_call_result_n1916;
          hxc_string hxc_l_tmp_cstring_arg_owner_borrow_result_n1917 = hxc_l_tmp_cstring_arg_owner_owner_n578;
          int32_t hxc_l_tmp_load_result_n1918 = hxc_l_left_h56829c4b1291;
          int32_t hxc_l_tmp_load_result_n1919 = hxc_l_top_h5251e48cc2c1;
          struct Color hxc_l_tmp_load_result_n1920 = hxc_l_this1_he32b788055e1;
          hxc_call_cstring hxc_l_tmp_string_prepare_cstring_result_n1921 = HXC_CALL_CSTRING_INITIALIZER;
          if (hxc_string_prepare_call_cstring(&hxc_l_tmp_cstring_arg_owner_borrow_result_n1917, hxc_default_allocator(), &hxc_l_tmp_string_prepare_cstring_result_n1921) != HXC_STATUS_OK)
          {
            abort();
          }
          DrawText(hxc_l_tmp_string_prepare_cstring_result_n1921.data, (int32_t)hxc_i32_add_wrapping(hxc_l_tmp_load_result_n1918, 28), (int32_t)hxc_i32_add_wrapping(hxc_l_tmp_load_result_n1919, 16), (int32_t)21, hxc_l_tmp_load_result_n1920);
          if (hxc_call_cstring_dispose(&hxc_l_tmp_string_prepare_cstring_result_n1921) != HXC_STATUS_OK)
          {
            abort();
          }
          int32_t hxc_l_top_hd93476cd95e2 = hxc_i32_add_wrapping(hxc_l_firstTop, 136);
          int32_t hxc_l_left_h2ab70185bd7e = hxc_i32_subtract_wrapping(hxc_l_width_hcc06c2ce2b3d / 2, 180);
          if (hxc_l_myWorldsHighlighted)
          {
            struct Color hxc_l_this1_hb118a57da976 = (struct Color){ .r = 16, .g = 88, .b = 102, .a = 232 };
            int32_t hxc_l_tmp_load_result_n1926 = hxc_l_left_h2ab70185bd7e;
            int32_t hxc_l_tmp_load_result_n1927 = hxc_l_top_hd93476cd95e2;
            DrawRectangle((int32_t)hxc_l_tmp_load_result_n1926, (int32_t)hxc_l_tmp_load_result_n1927, (int32_t)360, (int32_t)54, hxc_l_this1_hb118a57da976);
            struct Color hxc_l_this1_hb76e44bb4ebe = (struct Color){ .r = 255, .g = 190, .b = 55, .a = 255 };
            int32_t hxc_l_tmp_load_result_n1930 = hxc_l_left_h2ab70185bd7e;
            int32_t hxc_l_tmp_load_result_n1931 = hxc_l_top_hd93476cd95e2;
            DrawRectangleLines((int32_t)hxc_l_tmp_load_result_n1930, (int32_t)hxc_l_tmp_load_result_n1931, (int32_t)360, (int32_t)54, hxc_l_this1_hb76e44bb4ebe);
          }
          else
          {
            struct Color hxc_l_this1_h54e66daa2fe8 = (struct Color){ .r = 6, .g = 26, .b = 36, .a = 218 };
            int32_t hxc_l_tmp_load_result_n1934 = hxc_l_left_h2ab70185bd7e;
            int32_t hxc_l_tmp_load_result_n1935 = hxc_l_top_hd93476cd95e2;
            DrawRectangle((int32_t)hxc_l_tmp_load_result_n1934, (int32_t)hxc_l_tmp_load_result_n1935, (int32_t)360, (int32_t)54, hxc_l_this1_h54e66daa2fe8);
            struct Color hxc_l_this1_h3fac06f3af52 = (struct Color){ .r = 92, .g = 194, .b = 188, .a = 255 };
            int32_t hxc_l_tmp_load_result_n1938 = hxc_l_left_h2ab70185bd7e;
            int32_t hxc_l_tmp_load_result_n1939 = hxc_l_top_hd93476cd95e2;
            DrawRectangleLines((int32_t)hxc_l_tmp_load_result_n1938, (int32_t)hxc_l_tmp_load_result_n1939, (int32_t)360, (int32_t)54, hxc_l_this1_h3fac06f3af52);
          }
          struct Color hxc_l_this1_h1bf7c38ad792 = (struct Color){ .r = 242, .g = 249, .b = 245, .a = 255 };
          struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n1942 = hxc_l_uiCatalog;
          hxc_l_gc_roots[560] = (const void *)hxc_l_tmp_load_result_n1942;
          if (hxc_l_tmp_load_result_n1942 == NULL)
          {
            abort();
          }
          hxc_string hxc_l_tmp_instance_call_result_n1944 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_tmp_load_result_n1942, hxc_l_locale, (hxc_string){ (const uint8_t *)"menu_editor", 11, true, NULL });
          hxc_l_tmp_cstring_arg_owner_owner_n586 = hxc_l_tmp_instance_call_result_n1944;
          hxc_string hxc_l_tmp_cstring_arg_owner_borrow_result_n1945 = hxc_l_tmp_cstring_arg_owner_owner_n586;
          int32_t hxc_l_tmp_load_result_n1946 = hxc_l_left_h2ab70185bd7e;
          int32_t hxc_l_tmp_load_result_n1947 = hxc_l_top_hd93476cd95e2;
          struct Color hxc_l_tmp_load_result_n1948 = hxc_l_this1_h1bf7c38ad792;
          hxc_call_cstring hxc_l_tmp_string_prepare_cstring_result_n1949 = HXC_CALL_CSTRING_INITIALIZER;
          if (hxc_string_prepare_call_cstring(&hxc_l_tmp_cstring_arg_owner_borrow_result_n1945, hxc_default_allocator(), &hxc_l_tmp_string_prepare_cstring_result_n1949) != HXC_STATUS_OK)
          {
            abort();
          }
          DrawText(hxc_l_tmp_string_prepare_cstring_result_n1949.data, (int32_t)hxc_i32_add_wrapping(hxc_l_tmp_load_result_n1946, 28), (int32_t)hxc_i32_add_wrapping(hxc_l_tmp_load_result_n1947, 16), (int32_t)21, hxc_l_tmp_load_result_n1948);
          if (hxc_call_cstring_dispose(&hxc_l_tmp_string_prepare_cstring_result_n1949) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_string hxc_l_tmp_call_result_n1951 = hxc_caxecraft_input_ControlPrompts_menuInstructionsMessage(hxc_l_promptDevice);
          hxc_l_message_ha7cf77b6538e = hxc_l_tmp_call_result_n1951;
          int32_t hxc_l_x_h60ac9b57ee59 = hxc_i32_subtract_wrapping(hxc_l_width_hcc06c2ce2b3d / 2, 330);
          struct Color hxc_l_this1_haa38554bca33 = (struct Color){ .r = 229, .g = 241, .b = 235, .a = 255 };
          struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n1954 = hxc_l_uiCatalog;
          hxc_l_gc_roots[561] = (const void *)hxc_l_tmp_load_result_n1954;
          if (hxc_l_tmp_load_result_n1954 == NULL)
          {
            abort();
          }
          int32_t hxc_l_tmp_load_result_n1955 = hxc_l_locale;
          hxc_string hxc_l_tmp_instance_call_result_n1957 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_tmp_load_result_n1954, hxc_l_tmp_load_result_n1955, hxc_l_message_ha7cf77b6538e);
          hxc_l_tmp_cstring_arg_owner_owner_n590 = hxc_l_tmp_instance_call_result_n1957;
          hxc_string hxc_l_tmp_cstring_arg_owner_borrow_result_n1958 = hxc_l_tmp_cstring_arg_owner_owner_n590;
          int32_t hxc_l_tmp_load_result_n1959 = hxc_l_x_h60ac9b57ee59;
          int32_t hxc_l_tmp_load_result_n1960 = hxc_l_height_hb85bff5ae612;
          struct Color hxc_l_tmp_load_result_n1961 = hxc_l_this1_haa38554bca33;
          hxc_call_cstring hxc_l_tmp_string_prepare_cstring_result_n1962 = HXC_CALL_CSTRING_INITIALIZER;
          if (hxc_string_prepare_call_cstring(&hxc_l_tmp_cstring_arg_owner_borrow_result_n1958, hxc_default_allocator(), &hxc_l_tmp_string_prepare_cstring_result_n1962) != HXC_STATUS_OK)
          {
            abort();
          }
          DrawText(hxc_l_tmp_string_prepare_cstring_result_n1962.data, (int32_t)hxc_l_tmp_load_result_n1959, (int32_t)hxc_i32_subtract_wrapping(hxc_l_tmp_load_result_n1960, 58), (int32_t)16, hxc_l_tmp_load_result_n1961);
          if (hxc_call_cstring_dispose(&hxc_l_tmp_string_prepare_cstring_result_n1962) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_string hxc_l_tmp_call_result_n1964 = hxc_caxecraft_input_ControlPrompts_controlsMessage(hxc_l_promptDevice);
          hxc_l_message_h2e55e4b44808 = hxc_l_tmp_call_result_n1964;
          struct Color hxc_l_this1_h95ddb2cfcbff = (struct Color){ .r = 142, .g = 210, .b = 205, .a = 255 };
          struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n1966 = hxc_l_uiCatalog;
          hxc_l_gc_roots[562] = (const void *)hxc_l_tmp_load_result_n1966;
          if (hxc_l_tmp_load_result_n1966 == NULL)
          {
            abort();
          }
          int32_t hxc_l_tmp_load_result_n1967 = hxc_l_locale;
          hxc_string hxc_l_tmp_instance_call_result_n1969 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_tmp_load_result_n1966, hxc_l_tmp_load_result_n1967, hxc_l_message_h2e55e4b44808);
          hxc_l_tmp_cstring_arg_owner_owner_n593 = hxc_l_tmp_instance_call_result_n1969;
          hxc_string hxc_l_tmp_cstring_arg_owner_borrow_result_n1970 = hxc_l_tmp_cstring_arg_owner_owner_n593;
          int32_t hxc_l_tmp_load_result_n1971 = hxc_l_height_hb85bff5ae612;
          struct Color hxc_l_tmp_load_result_n1972 = hxc_l_this1_h95ddb2cfcbff;
          hxc_call_cstring hxc_l_tmp_string_prepare_cstring_result_n1973 = HXC_CALL_CSTRING_INITIALIZER;
          if (hxc_string_prepare_call_cstring(&hxc_l_tmp_cstring_arg_owner_borrow_result_n1970, hxc_default_allocator(), &hxc_l_tmp_string_prepare_cstring_result_n1973) != HXC_STATUS_OK)
          {
            abort();
          }
          DrawText(hxc_l_tmp_string_prepare_cstring_result_n1973.data, (int32_t)18, (int32_t)hxc_i32_subtract_wrapping(hxc_l_tmp_load_result_n1971, 30), (int32_t)13, hxc_l_tmp_load_result_n1972);
          if (hxc_call_cstring_dispose(&hxc_l_tmp_string_prepare_cstring_result_n1973) != HXC_STATUS_OK)
          {
            abort();
          }
          bool hxc_l_tmp_load_result_n1974 = hxc_l_myWorldsHighlighted;
          bool hxc_l_tmp_short_circuit_result_n594 = !hxc_l_tmp_load_result_n1974;
          if (!hxc_l_tmp_load_result_n1974)
          {
            hxc_l_tmp_short_circuit_result_n594 = hxc_l_selectedMode == 1;
          }
          bool hxc_l_tmp_short_circuit_load_result_n1976 = hxc_l_tmp_short_circuit_result_n594;
          bool hxc_l_tmp_short_circuit_result_n595 = hxc_l_tmp_short_circuit_load_result_n1976;
          if (hxc_l_tmp_short_circuit_load_result_n1976)
          {
            hxc_string hxc_l_tmp_load_result_n1977 = hxc_l_adventureTagline;
            if (hxc_l_tmp_load_result_n1977.data == NULL)
            {
              abort();
            }
            int32_t hxc_l_tmp_string_length_result_n1978;
            if (hxc_string_haxe_length(hxc_l_tmp_load_result_n1977, &hxc_l_tmp_string_length_result_n1978) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_tmp_short_circuit_result_n595 = hxc_l_tmp_string_length_result_n1978 > 0;
          }
          if (hxc_l_tmp_short_circuit_result_n595)
          {
            int32_t hxc_l_x_h3e425cb11308 = hxc_i32_subtract_wrapping(hxc_l_width_hcc06c2ce2b3d / 2, 230);
            struct Color hxc_l_this1_hba1079ac5f03 = (struct Color){ .r = 255, .g = 205, .b = 91, .a = 255 };
            hxc_string hxc_l_tmp_load_result_n1982 = hxc_l_adventureTagline;
            int32_t hxc_l_tmp_load_result_n1983 = hxc_l_x_h3e425cb11308;
            int32_t hxc_l_tmp_load_result_n1984 = hxc_l_firstTop;
            struct Color hxc_l_tmp_load_result_n1985 = hxc_l_this1_hba1079ac5f03;
            hxc_call_cstring hxc_l_tmp_string_prepare_cstring_result_n1986 = HXC_CALL_CSTRING_INITIALIZER;
            if (hxc_string_prepare_call_cstring(&hxc_l_tmp_load_result_n1982, hxc_default_allocator(), &hxc_l_tmp_string_prepare_cstring_result_n1986) != HXC_STATUS_OK)
            {
              abort();
            }
            DrawText(hxc_l_tmp_string_prepare_cstring_result_n1986.data, (int32_t)hxc_l_tmp_load_result_n1983, (int32_t)hxc_i32_subtract_wrapping(hxc_l_tmp_load_result_n1984, 36), (int32_t)17, hxc_l_tmp_load_result_n1985);
            if (hxc_call_cstring_dispose(&hxc_l_tmp_string_prepare_cstring_result_n1986) != HXC_STATUS_OK)
            {
              abort();
            }
          }
          if (hxc_string_release(&hxc_l_tmp_cstring_arg_owner_owner_n593) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_message_h2e55e4b44808) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_cstring_arg_owner_owner_n590) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_message_ha7cf77b6538e) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_cstring_arg_owner_owner_n586) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_cstring_arg_owner_owner_n578) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_cstring_arg_owner_owner_n569) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_adventureTagline) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n538) != HXC_STATUS_OK)
          {
            abort();
          }
        }
        else
        {
          if (hxc_l_onCampaignSelect)
          {
            hxc_l_gc_roots[563] = (const void *)hxc_l_campaign;
            struct hxc_caxecraft_content_CampaignManifest *hxc_l_selectedCampaign_he3e1991da391 = hxc_l_campaign;
            hxc_l_gc_roots[564] = (const void *)hxc_l_selectedCampaign_he3e1991da391;
            hxc_l_gc_roots[565] = (const void *)NULL;
            if (hxc_l_selectedCampaign_he3e1991da391 == NULL)
            {
              enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n1991 = hxc_caxecraft_app_AppScreen_closeCampaignSelection(hxc_l_screen);
              hxc_l_screen = hxc_l_tmp_call_result_n1991;
            }
            else
            {
              hxc_string hxc_l_locale1_h6eb1c828c211 = { 0 };
              switch (hxc_l_locale) {
                case 0:
                  {
                    hxc_l_locale1_h6eb1c828c211 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                    if (hxc_string_retain(hxc_l_locale1_h6eb1c828c211) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    break;
                  }
                case 1:
                  {
                    hxc_l_locale1_h6eb1c828c211 = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                    if (hxc_string_retain(hxc_l_locale1_h6eb1c828c211) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    break;
                  }
                default:
                  {
                    hxc_l_locale1_h6eb1c828c211 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                    if (hxc_string_retain(hxc_l_locale1_h6eb1c828c211) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    break;
                  }
              }
              hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n1993 = hxc_l_locale1_h6eb1c828c211;
              hxc_l_tmp_managed_flow_owner_n600 = hxc_l_tmp_managed_flow_carrier_move_result_n1993;
              struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1994 = hxc_l_levelView_h16c29e5b8478;
              hxc_l_gc_roots[566] = (const void *)hxc_l_tmp_load_result_n1994;
              if (hxc_l_tmp_load_result_n1994 == NULL)
              {
                abort();
              }
              struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n1995 = (*hxc_l_tmp_load_result_n1994).hxc_levelPresentation;
              hxc_l_gc_roots[567] = (const void *)hxc_l_tmp_class_field_load_result_n1995;
              struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_this_h8c55d3ea05c1 = hxc_l_tmp_class_field_load_result_n1995;
              struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n1996 = hxc_l_this_h8c55d3ea05c1;
              hxc_l_gc_roots[568] = (const void *)hxc_l_tmp_load_result_n1996;
              if (hxc_l_tmp_load_result_n1996 == NULL)
              {
                abort();
              }
              hxc_l_gc_roots[569] = (const void *)hxc_l_this_h8c55d3ea05c1;
              struct hxc_caxecraft_scenario_ScenarioText hxc_l_tmp_class_field_load_result_n1998 = (*hxc_l_this_h8c55d3ea05c1).hxc_title;
              hxc_string hxc_l_tmp_instance_call_result_n2000 = hxc_caxecraft_content_RuntimeLevelPresentation_resolve(hxc_l_tmp_load_result_n1996, hxc_l_tmp_class_field_load_result_n1998, hxc_l_tmp_managed_flow_owner_n600);
              hxc_l_tmp = hxc_l_tmp_instance_call_result_n2000;
              hxc_string hxc_l_locale1_h42b83bf9e4f5 = { 0 };
              switch (hxc_l_locale) {
                case 0:
                  {
                    hxc_l_locale1_h42b83bf9e4f5 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                    if (hxc_string_retain(hxc_l_locale1_h42b83bf9e4f5) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    break;
                  }
                case 1:
                  {
                    hxc_l_locale1_h42b83bf9e4f5 = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                    if (hxc_string_retain(hxc_l_locale1_h42b83bf9e4f5) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    break;
                  }
                default:
                  {
                    hxc_l_locale1_h42b83bf9e4f5 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                    if (hxc_string_retain(hxc_l_locale1_h42b83bf9e4f5) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    break;
                  }
              }
              hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n2002 = hxc_l_locale1_h42b83bf9e4f5;
              hxc_l_tmp_managed_flow_owner_n604 = hxc_l_tmp_managed_flow_carrier_move_result_n2002;
              struct Texture hxc_l_tmp_load_result_n2003 = hxc_l_titleTexture;
              bool hxc_l_tmp_load_result_n2004 = hxc_l_titleTextureReady;
              struct Texture hxc_l_tmp_load_result_n2005 = hxc_l_wordmarkTexture;
              bool hxc_l_tmp_load_result_n2006 = hxc_l_wordmarkTextureReady;
              struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n2007 = hxc_l_selectedCampaign_he3e1991da391;
              hxc_l_gc_roots[570] = (const void *)hxc_l_tmp_load_result_n2007;
              int32_t hxc_l_tmp_load_result_n2008 = hxc_l_locale;
              struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n2009 = hxc_l_uiCatalog;
              hxc_l_gc_roots[571] = (const void *)hxc_l_tmp_load_result_n2009;
              int32_t hxc_l_tmp_load_result_n2010 = hxc_l_selectedCampaignLevelIndex;
              hxc_string hxc_l_tmp_load_result_n2011 = hxc_l_tmp;
              struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2012 = hxc_l_levelView_h16c29e5b8478;
              hxc_l_gc_roots[572] = (const void *)hxc_l_tmp_load_result_n2012;
              if (hxc_l_tmp_load_result_n2012 == NULL)
              {
                abort();
              }
              struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2013 = (*hxc_l_tmp_load_result_n2012).hxc_levelPresentation;
              hxc_l_gc_roots[573] = (const void *)hxc_l_tmp_class_field_load_result_n2013;
              if (hxc_l_tmp_class_field_load_result_n2013 == NULL)
              {
                abort();
              }
              hxc_string hxc_l_tmp_instance_call_result_n2015 = hxc_caxecraft_content_RuntimeLevelPresentation_message(hxc_l_tmp_class_field_load_result_n2013, (hxc_string){ (const uint8_t *)"adventure_tagline", 17, true, NULL }, hxc_l_tmp_managed_flow_owner_n604);
              hxc_l_tmp_static_call_argument_9_owner_n605 = hxc_l_tmp_instance_call_result_n2015;
              hxc_string hxc_l_tmp_static_call_argument_9_borrow_result_n2016 = hxc_l_tmp_static_call_argument_9_owner_n605;
              hxc_caxecraft_app_CampaignMenu_draw(hxc_l_tmp_load_result_n2003, hxc_l_tmp_load_result_n2004, hxc_l_tmp_load_result_n2005, hxc_l_tmp_load_result_n2006, hxc_l_tmp_load_result_n2007, hxc_l_tmp_load_result_n2008, hxc_l_tmp_load_result_n2009, hxc_l_tmp_load_result_n2010, hxc_l_tmp_load_result_n2011, hxc_l_tmp_static_call_argument_9_borrow_result_n2016, hxc_l_promptDevice);
              if (hxc_string_release(&hxc_l_tmp_static_call_argument_9_owner_n605) != HXC_STATUS_OK)
              {
                abort();
              }
              if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n604) != HXC_STATUS_OK)
              {
                abort();
              }
              if (hxc_string_release(&hxc_l_tmp) != HXC_STATUS_OK)
              {
                abort();
              }
              if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n600) != HXC_STATUS_OK)
              {
                abort();
              }
            }
            int32_t hxc_l_tmp_native_call_result_n2018 = GetScreenWidth();
            int32_t hxc_l_tmp_static_call_argument_0_n606 = (int32_t)hxc_l_tmp_native_call_result_n2018;
            int32_t hxc_l_tmp_native_call_result_n2019 = GetScreenHeight();
            int32_t hxc_l_tmp_static_call_argument_1_n607 = (int32_t)hxc_l_tmp_native_call_result_n2019;
            struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n2020 = hxc_l_selectedCampaign_he3e1991da391;
            hxc_l_gc_roots[574] = (const void *)hxc_l_tmp_load_result_n2020;
            hxc_l_gc_roots[575] = (const void *)NULL;
            int32_t hxc_l_tmp_conditional_result_n608 = 0;
            if (hxc_l_tmp_load_result_n2020 == NULL)
            {
              hxc_l_tmp_conditional_result_n608 = 0;
            }
            else
            {
              struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n2021 = hxc_l_selectedCampaign_he3e1991da391;
              hxc_l_gc_roots[576] = (const void *)hxc_l_tmp_load_result_n2021;
              if (hxc_l_tmp_load_result_n2021 == NULL)
              {
                abort();
              }
              struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n2022 = (*hxc_l_tmp_load_result_n2021).hxc_admittedLevels;
              hxc_l_gc_roots[577] = (const void *)hxc_l_tmp_class_field_load_result_n2022;
              int32_t hxc_l_tmp_array_length_result_n2023;
              if (hxc_array_ref_length(hxc_l_tmp_class_field_load_result_n2022, &hxc_l_tmp_array_length_result_n2023) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_l_tmp_conditional_result_n608 = hxc_l_tmp_array_length_result_n2023;
            }
            int32_t hxc_l_tmp_conditional_load_result_n2024 = hxc_l_tmp_conditional_result_n608;
            int32_t hxc_l_tmp_static_call_argument_0_load_result_n2025 = hxc_l_tmp_static_call_argument_0_n606;
            struct hxc_caxecraft_app_CampaignMenuLayout hxc_l_tmp_call_result_n2027 = hxc_caxecraft_app_CampaignMenu_campaignMenuLayout(hxc_l_tmp_static_call_argument_0_load_result_n2025, hxc_l_tmp_static_call_argument_1_n607, hxc_l_tmp_conditional_load_result_n2024, 0);
            struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n2029 = hxc_l_uiCatalog;
            hxc_l_gc_roots[578] = (const void *)hxc_l_tmp_load_result_n2029;
            int32_t hxc_l_tmp_load_result_n2030 = hxc_l_locale;
            struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n2031 = hxc_l_levelProblems;
            hxc_string hxc_l_tmp_call_result_n2033 = hxc_caxecraft_app_LevelProblem_campaignMenuNotice(hxc_l_tmp_load_result_n2029, hxc_l_tmp_load_result_n2030, hxc_l_tmp_load_result_n2031, hxc_l_hasCreativeBuilding);
            hxc_l_tmp_static_call_argument_2_owner_n609 = hxc_l_tmp_call_result_n2033;
            hxc_caxecraft_app_CaxecraftApp_drawLevelProblem(hxc_l_tmp_call_result_n2027.hxc_problem, 18, hxc_l_tmp_static_call_argument_2_owner_n609);
            if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n609) != HXC_STATUS_OK)
            {
              abort();
            }
          }
          else
          {
            if (hxc_l_onLoading)
            {
              hxc_string hxc_l_tmp_load_result_n2036 = hxc_l_pendingCampaignLabel;
              int32_t hxc_l_tmp_load_result_n2037 = hxc_l_locale;
              hxc_l_gc_roots[579] = (const void *)hxc_l_uiCatalog;
              hxc_caxecraft_app_CaxecraftApp_drawCampaignLoading(hxc_l_tmp_load_result_n2036, hxc_l_tmp_load_result_n2037, hxc_l_uiCatalog);
            }
            else
            {
              if (hxc_l_onMyWorlds)
              {
                hxc_string hxc_l_locale1_habd506dd68c3 = { 0 };
                switch (hxc_l_locale) {
                  case 0:
                    {
                      hxc_l_locale1_habd506dd68c3 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                      if (hxc_string_retain(hxc_l_locale1_habd506dd68c3) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      break;
                    }
                  case 1:
                    {
                      hxc_l_locale1_habd506dd68c3 = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                      if (hxc_string_retain(hxc_l_locale1_habd506dd68c3) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      break;
                    }
                  default:
                    {
                      hxc_l_locale1_habd506dd68c3 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                      if (hxc_string_retain(hxc_l_locale1_habd506dd68c3) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      break;
                    }
                }
                hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n2041 = hxc_l_locale1_habd506dd68c3;
                hxc_l_tmp_managed_flow_owner_n611 = hxc_l_tmp_managed_flow_carrier_move_result_n2041;
                struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2042 = hxc_l_levelView_h16c29e5b8478;
                hxc_l_gc_roots[580] = (const void *)hxc_l_tmp_load_result_n2042;
                if (hxc_l_tmp_load_result_n2042 == NULL)
                {
                  abort();
                }
                struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2043 = (*hxc_l_tmp_load_result_n2042).hxc_levelPresentation;
                hxc_l_gc_roots[581] = (const void *)hxc_l_tmp_class_field_load_result_n2043;
                struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_this_ha655ee6c5c7d = hxc_l_tmp_class_field_load_result_n2043;
                struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n2044 = hxc_l_this_ha655ee6c5c7d;
                hxc_l_gc_roots[582] = (const void *)hxc_l_tmp_load_result_n2044;
                if (hxc_l_tmp_load_result_n2044 == NULL)
                {
                  abort();
                }
                hxc_l_gc_roots[583] = (const void *)hxc_l_this_ha655ee6c5c7d;
                struct hxc_caxecraft_scenario_ScenarioText hxc_l_tmp_class_field_load_result_n2046 = (*hxc_l_this_ha655ee6c5c7d).hxc_title;
                hxc_string hxc_l_tmp_instance_call_result_n2048 = hxc_caxecraft_content_RuntimeLevelPresentation_resolve(hxc_l_tmp_load_result_n2044, hxc_l_tmp_class_field_load_result_n2046, hxc_l_tmp_managed_flow_owner_n611);
                hxc_l_copiedTitle = hxc_l_tmp_instance_call_result_n2048;
                if (hxc_l_languagePressed)
                {
                  struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n2050 = hxc_l_uiCatalog;
                  hxc_l_gc_roots[584] = (const void *)hxc_l_tmp_load_result_n2050;
                  if (hxc_l_tmp_load_result_n2050 == NULL)
                  {
                    abort();
                  }
                  int32_t hxc_l_tmp_instance_call_result_n2052 = hxc_caxecraft_localization_RuntimeUiCatalog_nextLocale(hxc_l_tmp_load_result_n2050, hxc_l_locale);
                  hxc_l_locale = hxc_l_tmp_instance_call_result_n2052;
                }
                bool hxc_l_tmp_load_result_n2053 = hxc_l_myWorldsAtFrameStart;
                bool hxc_l_tmp_short_circuit_result_n614 = hxc_l_tmp_load_result_n2053;
                if (hxc_l_tmp_load_result_n2053)
                {
                  hxc_l_tmp_short_circuit_result_n614 = hxc_l_focused;
                }
                if (hxc_l_tmp_short_circuit_result_n614)
                {
                  struct hxc_caxecraft_app_MyWorldsScreen *hxc_l_tmp_load_result_n2056 = hxc_l_myWorlds;
                  hxc_l_gc_roots[585] = (const void *)hxc_l_tmp_load_result_n2056;
                  if (hxc_l_tmp_load_result_n2056 == NULL)
                  {
                    abort();
                  }
                  int32_t hxc_l_tmp_instance_call_result_n2057 = hxc_caxecraft_app_MyWorldsScreen_selection(hxc_l_tmp_load_result_n2056);
                  int32_t hxc_l_rowBefore = hxc_l_tmp_instance_call_result_n2057;
                  struct hxc_caxecraft_app_MyWorldsScreen *hxc_l_tmp_load_result_n2058 = hxc_l_myWorlds;
                  hxc_l_gc_roots[586] = (const void *)hxc_l_tmp_load_result_n2058;
                  int32_t hxc_l_tmp_load_result_n2059 = hxc_l_editorNavigationCommand;
                  int32_t hxc_l_tmp_load_result_n2060 = hxc_l_locale;
                  struct hxc_caxecraft_app_MyWorldsAction hxc_l_tmp_instance_call_result_n2062 = hxc_caxecraft_app_MyWorldsScreen_advance(hxc_l_tmp_load_result_n2058, hxc_l_tmp_load_result_n2059, hxc_l_tmp_load_result_n2060, hxc_l_copiedTitle);
                  hxc_l_gc_roots[587] = hxc_l_tmp_instance_call_result_n2062.hxc_tag == hxc_caxecraft_app_MyWorldsAction_EditWorld ? (const void *)hxc_l_tmp_instance_call_result_n2062.hxc_payload.hxc_EditWorld.hxc_editor : NULL;
                  hxc_l_myWorldsActionForFrame = hxc_l_tmp_instance_call_result_n2062;
                  hxc_l_gc_roots[588] = (const void *)hxc_l_myWorlds;
                  int32_t hxc_l_tmp_instance_call_result_n2064 = hxc_caxecraft_app_MyWorldsScreen_selection(hxc_l_myWorlds);
                  if (hxc_l_tmp_instance_call_result_n2064 != hxc_l_rowBefore)
                  {
                    struct hxc_caxecraft_audio_GameAudio *hxc_l_tmp_load_result_n2066 = hxc_l_audio;
                    hxc_l_gc_roots[590] = (const void *)hxc_l_tmp_load_result_n2066;
                    if (hxc_l_tmp_load_result_n2066 == NULL)
                    {
                      abort();
                    }
                    hxc_caxecraft_audio_GameAudio_play(hxc_l_tmp_load_result_n2066, (hxc_string){ (const uint8_t *)"menu", 4, true, NULL });
                  }
                }
                struct hxc_caxecraft_app_MyWorldsScreen *hxc_l_tmp_load_result_n2067 = hxc_l_myWorlds;
                hxc_l_gc_roots[589] = (const void *)hxc_l_tmp_load_result_n2067;
                if (hxc_l_tmp_load_result_n2067 == NULL)
                {
                  abort();
                }
                struct Texture hxc_l_tmp_load_result_n2068 = hxc_l_titleTexture;
                bool hxc_l_tmp_load_result_n2069 = hxc_l_titleTextureReady;
                int32_t hxc_l_tmp_load_result_n2070 = hxc_l_locale;
                hxc_caxecraft_app_MyWorldsScreen_draw(hxc_l_tmp_load_result_n2067, hxc_l_tmp_load_result_n2068, hxc_l_tmp_load_result_n2069, hxc_l_tmp_load_result_n2070, hxc_l_copiedTitle);
                if (hxc_string_release(&hxc_l_copiedTitle) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n611) != HXC_STATUS_OK)
                {
                  abort();
                }
              }
              else
              {
                bool hxc_l_tmp_load_result_n2072 = hxc_l_onEditor;
                bool hxc_l_tmp_short_circuit_result_n616 = hxc_l_tmp_load_result_n2072;
                if (hxc_l_tmp_load_result_n2072)
                {
                  hxc_l_gc_roots[591] = (const void *)hxc_l_editorScreen;
                  hxc_l_gc_roots[592] = (const void *)NULL;
                  hxc_l_tmp_short_circuit_result_n616 = hxc_l_editorScreen != NULL;
                }
                if (hxc_l_tmp_short_circuit_result_n616)
                {
                  struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n2075 = hxc_l_editorScreen;
                  hxc_l_gc_roots[593] = (const void *)hxc_l_tmp_load_result_n2075;
                  if (hxc_l_tmp_load_result_n2075 == NULL)
                  {
                    abort();
                  }
                  int32_t hxc_l_tmp_load_result_n2076 = hxc_l_locale;
                  int32_t hxc_l_tmp_load_result_n2077 = hxc_l_editorNavigationCommand;
                  struct hxc_caxecraft_app_HudResources hxc_l_tmp_load_result_n2078 = hxc_l_hudResources;
                  struct Texture hxc_l_tmp_load_result_n2079 = hxc_l_terrainTexture;
                  bool hxc_l_tmp_load_result_n2080 = hxc_l_terrainTextureReady;
                  struct Texture hxc_l_tmp_load_result_n2081 = hxc_l_adventureTerrainTexture;
                  bool hxc_l_tmp_load_result_n2082 = hxc_l_adventureTerrainTextureReady;
                  hxc_l_gc_roots[594] = (const void *)hxc_l_runtimeTextures;
                  hxc_l_gc_roots[595] = (const void *)(struct hxc_caxecraft_app_EditorRenderResources){ .hxc_adventureTerrainTexture = hxc_l_tmp_load_result_n2081, .hxc_adventureTerrainTextureReady = hxc_l_tmp_load_result_n2082, .hxc_runtimeTextures = hxc_l_runtimeTextures, .hxc_shared = hxc_l_tmp_load_result_n2078, .hxc_terrainTexture = hxc_l_tmp_load_result_n2079, .hxc_terrainTextureReady = hxc_l_tmp_load_result_n2080 }.hxc_runtimeTextures;
                  struct hxc_caxecraft_app_EditorScreenAction hxc_l_tmp_instance_call_result_n2085 = hxc_caxecraft_app_CaxecraftEditorScreen_draw(hxc_l_tmp_load_result_n2075, hxc_l_tmp_load_result_n2076, hxc_l_tmp_load_result_n2077, (struct hxc_caxecraft_app_EditorRenderResources){ .hxc_adventureTerrainTexture = hxc_l_tmp_load_result_n2081, .hxc_adventureTerrainTextureReady = hxc_l_tmp_load_result_n2082, .hxc_runtimeTextures = hxc_l_runtimeTextures, .hxc_shared = hxc_l_tmp_load_result_n2078, .hxc_terrainTexture = hxc_l_tmp_load_result_n2079, .hxc_terrainTextureReady = hxc_l_tmp_load_result_n2080 });
                  hxc_enum_59188943_destroy(&hxc_l_editorActionForFrame);
                  hxc_l_editorActionForFrame = hxc_l_tmp_instance_call_result_n2085;
                }
                else
                {
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2086 = hxc_l_levelView_h16c29e5b8478;
                  hxc_l_gc_roots[596] = (const void *)hxc_l_tmp_load_result_n2086;
                  if (hxc_l_tmp_load_result_n2086 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2087 = (*hxc_l_tmp_load_result_n2086).hxc_levelPresentation;
                  hxc_l_gc_roots[597] = (const void *)hxc_l_tmp_class_field_load_result_n2087;
                  if (hxc_l_tmp_class_field_load_result_n2087 == NULL)
                  {
                    abort();
                  }
                  bool hxc_l_tmp_class_field_load_result_n2088 = (*hxc_l_tmp_class_field_load_result_n2087).hxc_environmentAuthored;
                  bool hxc_l_hasEnvironment = hxc_l_tmp_class_field_load_result_n2088;
                  struct Color hxc_l_color = { 0 };
                  if (hxc_l_hasEnvironment)
                  {
                    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2090 = hxc_l_levelView_h16c29e5b8478;
                    hxc_l_gc_roots[598] = (const void *)hxc_l_tmp_load_result_n2090;
                    if (hxc_l_tmp_load_result_n2090 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2091 = (*hxc_l_tmp_load_result_n2090).hxc_levelPresentation;
                    hxc_l_gc_roots[599] = (const void *)hxc_l_tmp_class_field_load_result_n2091;
                    if (hxc_l_tmp_class_field_load_result_n2091 == NULL)
                    {
                      abort();
                    }
                    int32_t hxc_l_tmp_class_field_load_result_n2092 = (*hxc_l_tmp_class_field_load_result_n2091).hxc_environmentSkyRedValue;
                    int32_t hxc_l_r = hxc_l_tmp_class_field_load_result_n2092;
                    hxc_l_gc_roots[600] = (const void *)hxc_l_levelView_h16c29e5b8478;
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2094 = (*hxc_l_levelView_h16c29e5b8478).hxc_levelPresentation;
                    hxc_l_gc_roots[601] = (const void *)hxc_l_tmp_class_field_load_result_n2094;
                    if (hxc_l_tmp_class_field_load_result_n2094 == NULL)
                    {
                      abort();
                    }
                    int32_t hxc_l_tmp_class_field_load_result_n2095 = (*hxc_l_tmp_class_field_load_result_n2094).hxc_environmentSkyGreenValue;
                    int32_t hxc_l_g_hfff1e23a38ea = hxc_l_tmp_class_field_load_result_n2095;
                    hxc_l_gc_roots[602] = (const void *)hxc_l_levelView_h16c29e5b8478;
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2097 = (*hxc_l_levelView_h16c29e5b8478).hxc_levelPresentation;
                    hxc_l_gc_roots[603] = (const void *)hxc_l_tmp_class_field_load_result_n2097;
                    if (hxc_l_tmp_class_field_load_result_n2097 == NULL)
                    {
                      abort();
                    }
                    int32_t hxc_l_tmp_class_field_load_result_n2098 = (*hxc_l_tmp_class_field_load_result_n2097).hxc_environmentSkyBlueValue;
                    int32_t hxc_l_b = hxc_l_tmp_class_field_load_result_n2098;
                    int32_t hxc_l_a = 255;
                    int32_t hxc_l_tmp_load_result_n2099 = hxc_l_r;
                    int32_t hxc_l_tmp_conditional_result_n624 = 0;
                    if (hxc_l_tmp_load_result_n2099 < 0)
                    {
                      hxc_l_tmp_conditional_result_n624 = 0;
                    }
                    else
                    {
                      int32_t hxc_l_tmp_load_result_n2100 = hxc_l_r;
                      int32_t hxc_l_tmp_conditional_result_n625 = 0;
                      if (hxc_l_tmp_load_result_n2100 > 255)
                      {
                        hxc_l_tmp_conditional_result_n625 = 255;
                      }
                      else
                      {
                        hxc_l_tmp_conditional_result_n625 = hxc_l_r;
                      }
                      hxc_l_tmp_conditional_result_n624 = hxc_l_tmp_conditional_result_n625;
                    }
                    uint8_t hxc_l_red_h903d6f4bfbd4 = (uint8_t)hxc_l_tmp_conditional_result_n624;
                    int32_t hxc_l_tmp_load_result_n2104 = hxc_l_g_hfff1e23a38ea;
                    int32_t hxc_l_tmp_conditional_result_n627 = 0;
                    if (hxc_l_tmp_load_result_n2104 < 0)
                    {
                      hxc_l_tmp_conditional_result_n627 = 0;
                    }
                    else
                    {
                      int32_t hxc_l_tmp_load_result_n2105 = hxc_l_g_hfff1e23a38ea;
                      int32_t hxc_l_tmp_conditional_result_n628 = 0;
                      if (hxc_l_tmp_load_result_n2105 > 255)
                      {
                        hxc_l_tmp_conditional_result_n628 = 255;
                      }
                      else
                      {
                        hxc_l_tmp_conditional_result_n628 = hxc_l_g_hfff1e23a38ea;
                      }
                      hxc_l_tmp_conditional_result_n627 = hxc_l_tmp_conditional_result_n628;
                    }
                    uint8_t hxc_l_green_hc90f46eb9e96 = (uint8_t)hxc_l_tmp_conditional_result_n627;
                    int32_t hxc_l_tmp_load_result_n2109 = hxc_l_b;
                    int32_t hxc_l_tmp_conditional_result_n630 = 0;
                    if (hxc_l_tmp_load_result_n2109 < 0)
                    {
                      hxc_l_tmp_conditional_result_n630 = 0;
                    }
                    else
                    {
                      int32_t hxc_l_tmp_load_result_n2110 = hxc_l_b;
                      int32_t hxc_l_tmp_conditional_result_n631 = 0;
                      if (hxc_l_tmp_load_result_n2110 > 255)
                      {
                        hxc_l_tmp_conditional_result_n631 = 255;
                      }
                      else
                      {
                        hxc_l_tmp_conditional_result_n631 = hxc_l_b;
                      }
                      hxc_l_tmp_conditional_result_n630 = hxc_l_tmp_conditional_result_n631;
                    }
                    uint8_t hxc_l_blue_hb54a9d520b83 = (uint8_t)hxc_l_tmp_conditional_result_n630;
                    int32_t hxc_l_tmp_load_result_n2114 = hxc_l_a;
                    int32_t hxc_l_tmp_conditional_result_n633 = 0;
                    if (hxc_l_tmp_load_result_n2114 < 0)
                    {
                      hxc_l_tmp_conditional_result_n633 = 0;
                    }
                    else
                    {
                      int32_t hxc_l_tmp_load_result_n2115 = hxc_l_a;
                      int32_t hxc_l_tmp_conditional_result_n634 = 0;
                      if (hxc_l_tmp_load_result_n2115 > 255)
                      {
                        hxc_l_tmp_conditional_result_n634 = 255;
                      }
                      else
                      {
                        hxc_l_tmp_conditional_result_n634 = hxc_l_a;
                      }
                      hxc_l_tmp_conditional_result_n633 = hxc_l_tmp_conditional_result_n634;
                    }
                    uint8_t hxc_l_alpha_h48374a2318d2 = (uint8_t)hxc_l_tmp_conditional_result_n633;
                    uint8_t hxc_l_tmp_load_result_n2119 = hxc_l_red_h903d6f4bfbd4;
                    uint8_t hxc_l_tmp_load_result_n2120 = hxc_l_green_hc90f46eb9e96;
                    uint8_t hxc_l_tmp_load_result_n2121 = hxc_l_blue_hb54a9d520b83;
                    hxc_l_color = (struct Color){ .r = hxc_l_tmp_load_result_n2119, .g = hxc_l_tmp_load_result_n2120, .b = hxc_l_tmp_load_result_n2121, .a = hxc_l_alpha_h48374a2318d2 };
                  }
                  else
                  {
                    hxc_l_color = (struct Color){ .r = 126, .g = 190, .b = 201, .a = 255 };
                  }
                  ClearBackground(hxc_l_color);
                  BeginMode3D(hxc_l_camera);
                  hxc_l_gc_roots[604] = (const void *)hxc_l_preparedPortal;
                  struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_portal_h5ff48594769a = hxc_l_preparedPortal;
                  if (hxc_l_screen == hxc_caxecraft_app_AppScreen_EditorTestPlay)
                  {
                    hxc_l_gc_roots[605] = (const void *)NULL;
                    hxc_l_portal_h5ff48594769a = NULL;
                  }
                  bool hxc_l_portalVisible = { 0 };
                  hxc_l_gc_roots[606] = (const void *)hxc_l_portal_h5ff48594769a;
                  hxc_l_gc_roots[607] = (const void *)NULL;
                  if (hxc_l_portal_h5ff48594769a != NULL)
                  {
                    double hxc_l_tmp_record_field_load_result_n2131 = hxc_l_renderPosition.hxc_x;
                    hxc_l_gc_roots[608] = (const void *)hxc_l_portal_h5ff48594769a;
                    double hxc_l_tmp_class_field_load_result_n2133 = (*hxc_l_portal_h5ff48594769a).hxc_sourceCenterXValue;
                    double hxc_l_dx = hxc_l_tmp_record_field_load_result_n2131 - hxc_l_tmp_class_field_load_result_n2133;
                    double hxc_l_tmp_record_field_load_result_n2134 = hxc_l_renderPosition.hxc_z;
                    hxc_l_gc_roots[609] = (const void *)hxc_l_portal_h5ff48594769a;
                    double hxc_l_tmp_class_field_load_result_n2136 = (*hxc_l_portal_h5ff48594769a).hxc_sourceCenterZValue;
                    double hxc_l_dz = hxc_l_tmp_record_field_load_result_n2134 - hxc_l_tmp_class_field_load_result_n2136;
                    double hxc_l_tmp_load_result_n2137 = hxc_l_dx;
                    double hxc_l_tmp_load_result_n2138 = hxc_l_dx;
                    double hxc_l_tmp_load_result_n2139 = hxc_l_dz;
                    hxc_l_portalVisible = hxc_l_tmp_load_result_n2137 * hxc_l_tmp_load_result_n2138 + hxc_l_tmp_load_result_n2139 * hxc_l_dz <= 100.0;
                  }
                  else
                  {
                    hxc_l_portalVisible = false;
                  }
                  if (hxc_l_hasEnvironment)
                  {
                    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2142 = hxc_l_levelView_h16c29e5b8478;
                    hxc_l_gc_roots[610] = (const void *)hxc_l_tmp_load_result_n2142;
                    if (hxc_l_tmp_load_result_n2142 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2143 = (*hxc_l_tmp_load_result_n2142).hxc_levelPresentation;
                    hxc_l_gc_roots[611] = (const void *)hxc_l_tmp_class_field_load_result_n2143;
                    if (hxc_l_tmp_class_field_load_result_n2143 == NULL)
                    {
                      abort();
                    }
                    bool hxc_l_tmp_class_field_load_result_n2144 = (*hxc_l_tmp_class_field_load_result_n2143).hxc_environmentHasSunValue;
                    hxc_l_gc_roots[612] = (const void *)hxc_l_levelView_h16c29e5b8478;
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2146 = (*hxc_l_levelView_h16c29e5b8478).hxc_levelPresentation;
                    hxc_l_gc_roots[613] = (const void *)hxc_l_tmp_class_field_load_result_n2146;
                    if (hxc_l_tmp_class_field_load_result_n2146 == NULL)
                    {
                      abort();
                    }
                    int32_t hxc_l_tmp_class_field_load_result_n2147 = (*hxc_l_tmp_class_field_load_result_n2146).hxc_environmentSunXValue;
                    hxc_l_gc_roots[614] = (const void *)hxc_l_levelView_h16c29e5b8478;
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2149 = (*hxc_l_levelView_h16c29e5b8478).hxc_levelPresentation;
                    hxc_l_gc_roots[615] = (const void *)hxc_l_tmp_class_field_load_result_n2149;
                    if (hxc_l_tmp_class_field_load_result_n2149 == NULL)
                    {
                      abort();
                    }
                    int32_t hxc_l_tmp_class_field_load_result_n2150 = (*hxc_l_tmp_class_field_load_result_n2149).hxc_environmentSunYValue;
                    hxc_l_gc_roots[616] = (const void *)hxc_l_levelView_h16c29e5b8478;
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2152 = (*hxc_l_levelView_h16c29e5b8478).hxc_levelPresentation;
                    hxc_l_gc_roots[617] = (const void *)hxc_l_tmp_class_field_load_result_n2152;
                    if (hxc_l_tmp_class_field_load_result_n2152 == NULL)
                    {
                      abort();
                    }
                    int32_t hxc_l_tmp_class_field_load_result_n2153 = (*hxc_l_tmp_class_field_load_result_n2152).hxc_environmentSunZValue;
                    hxc_l_gc_roots[618] = (const void *)hxc_l_levelView_h16c29e5b8478;
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2155 = (*hxc_l_levelView_h16c29e5b8478).hxc_levelPresentation;
                    hxc_l_gc_roots[619] = (const void *)hxc_l_tmp_class_field_load_result_n2155;
                    if (hxc_l_tmp_class_field_load_result_n2155 == NULL)
                    {
                      abort();
                    }
                    int32_t hxc_l_tmp_class_field_load_result_n2156 = (*hxc_l_tmp_class_field_load_result_n2155).hxc_environmentSunRadiusMilliValue;
                    hxc_l_gc_roots[620] = (const void *)hxc_l_levelView_h16c29e5b8478;
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2158 = (*hxc_l_levelView_h16c29e5b8478).hxc_levelPresentation;
                    hxc_l_gc_roots[621] = (const void *)hxc_l_tmp_class_field_load_result_n2158;
                    if (hxc_l_tmp_class_field_load_result_n2158 == NULL)
                    {
                      abort();
                    }
                    int32_t hxc_l_tmp_class_field_load_result_n2159 = (*hxc_l_tmp_class_field_load_result_n2158).hxc_environmentCloudCountValue;
                    hxc_l_gc_roots[622] = (const void *)hxc_l_levelView_h16c29e5b8478;
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2161 = (*hxc_l_levelView_h16c29e5b8478).hxc_levelPresentation;
                    hxc_l_gc_roots[623] = (const void *)hxc_l_tmp_class_field_load_result_n2161;
                    if (hxc_l_tmp_class_field_load_result_n2161 == NULL)
                    {
                      abort();
                    }
                    int32_t hxc_l_tmp_class_field_load_result_n2162 = (*hxc_l_tmp_class_field_load_result_n2161).hxc_environmentCloudSpeedMilliValue;
                    hxc_l_gc_roots[624] = (const void *)hxc_l_levelView_h16c29e5b8478;
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2164 = (*hxc_l_levelView_h16c29e5b8478).hxc_levelPresentation;
                    hxc_l_gc_roots[625] = (const void *)hxc_l_tmp_class_field_load_result_n2164;
                    if (hxc_l_tmp_class_field_load_result_n2164 == NULL)
                    {
                      abort();
                    }
                    int32_t hxc_l_tmp_class_field_load_result_n2165 = (*hxc_l_tmp_class_field_load_result_n2164).hxc_environmentCloudSeedValue;
                    double hxc_l_tmp_load_result_n2166 = hxc_l_eyeX;
                    double hxc_l_tmp_load_result_n2167 = hxc_l_eyeY;
                    double hxc_l_tmp_load_result_n2168 = hxc_l_eyeZ;
                    hxc_caxecraft_app_CaxecraftApp_drawWorldSunAndClouds(hxc_l_tmp_class_field_load_result_n2144, hxc_l_tmp_class_field_load_result_n2147, hxc_l_tmp_class_field_load_result_n2150, hxc_l_tmp_class_field_load_result_n2153, hxc_l_tmp_class_field_load_result_n2156, hxc_l_tmp_class_field_load_result_n2159, hxc_l_tmp_class_field_load_result_n2162, hxc_l_tmp_class_field_load_result_n2165, hxc_l_tmp_load_result_n2166, hxc_l_tmp_load_result_n2167, hxc_l_tmp_load_result_n2168, (double)hxc_l_completedTicks * 0.05);
                    bool hxc_l_tmp_load_result_n2170 = hxc_l_portalVisible;
                    int32_t hxc_l_tmp_conditional_result_n640 = 0;
                    if (!hxc_l_tmp_load_result_n2170)
                    {
                      struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2171 = hxc_l_levelView_h16c29e5b8478;
                      hxc_l_gc_roots[626] = (const void *)hxc_l_tmp_load_result_n2171;
                      if (hxc_l_tmp_load_result_n2171 == NULL)
                      {
                        abort();
                      }
                      struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2172 = (*hxc_l_tmp_load_result_n2171).hxc_levelPresentation;
                      hxc_l_gc_roots[627] = (const void *)hxc_l_tmp_class_field_load_result_n2172;
                      if (hxc_l_tmp_class_field_load_result_n2172 == NULL)
                      {
                        abort();
                      }
                      int32_t hxc_l_tmp_class_field_load_result_n2173 = (*hxc_l_tmp_class_field_load_result_n2172).hxc_environmentHorizonMaskValue;
                      hxc_l_tmp_conditional_result_n640 = hxc_l_tmp_class_field_load_result_n2173;
                    }
                    else
                    {
                      struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2174 = hxc_l_levelView_h16c29e5b8478;
                      hxc_l_gc_roots[628] = (const void *)hxc_l_tmp_load_result_n2174;
                      if (hxc_l_tmp_load_result_n2174 == NULL)
                      {
                        abort();
                      }
                      struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2175 = (*hxc_l_tmp_load_result_n2174).hxc_levelPresentation;
                      hxc_l_gc_roots[629] = (const void *)hxc_l_tmp_class_field_load_result_n2175;
                      if (hxc_l_tmp_class_field_load_result_n2175 == NULL)
                      {
                        abort();
                      }
                      int32_t hxc_l_tmp_class_field_load_result_n2176 = (*hxc_l_tmp_class_field_load_result_n2175).hxc_environmentHorizonMaskValue;
                      struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_tmp_load_result_n2177 = hxc_l_portal_h5ff48594769a;
                      hxc_l_gc_roots[630] = (const void *)hxc_l_tmp_load_result_n2177;
                      if (hxc_l_tmp_load_result_n2177 == NULL)
                      {
                        abort();
                      }
                      int32_t hxc_l_tmp_class_field_load_result_n2178 = (*hxc_l_tmp_load_result_n2177).hxc_sourceEdgeMaskValue;
                      hxc_l_tmp_conditional_result_n640 = hxc_i32_bit_and(hxc_l_tmp_class_field_load_result_n2176, hxc_i32_bit_not(hxc_l_tmp_class_field_load_result_n2178));
                    }
                    int32_t hxc_l_horizonMask = hxc_l_tmp_conditional_result_n640;
                    if (hxc_l_self == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_app_DistantHorizonRenderer *hxc_l_tmp_owned_class_field_address_n2180 = &(*hxc_l_self).hxc_distantHorizonRenderer;
                    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2181 = hxc_l_levelView_h16c29e5b8478;
                    hxc_l_gc_roots[631] = (const void *)hxc_l_tmp_load_result_n2181;
                    if (hxc_l_tmp_load_result_n2181 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2182 = (*hxc_l_tmp_load_result_n2181).hxc_levelPresentation;
                    hxc_l_gc_roots[632] = (const void *)hxc_l_tmp_class_field_load_result_n2182;
                    if (hxc_l_tmp_class_field_load_result_n2182 == NULL)
                    {
                      abort();
                    }
                    int32_t hxc_l_tmp_class_field_load_result_n2183 = (*hxc_l_tmp_class_field_load_result_n2182).hxc_worldWidth;
                    (*hxc_l_tmp_owned_class_field_address_n2180).hxc_descriptorValue = hxc_i32_bit_or(hxc_l_tmp_class_field_load_result_n2183, hxc_i32_shift_left_masked(hxc_l_horizonMask, 8));
                    if (hxc_l_self == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_app_DistantHorizonRenderer *hxc_l_tmp_owned_class_field_address_n2185 = &(*hxc_l_self).hxc_distantHorizonRenderer;
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n2186 = hxc_l_session;
                    hxc_l_gc_roots[633] = (const void *)hxc_l_tmp_load_result_n2186;
                    if (hxc_l_tmp_load_result_n2186 == NULL)
                    {
                      abort();
                    }
                    size_t hxc_l_tmp_length_n2188;
                    const uint8_t *hxc_l_tmp_instance_call_result_n2187 = hxc_caxecraft_domain_GameSession_worldView(hxc_l_tmp_load_result_n2186, &hxc_l_tmp_length_n2188);
                    struct Texture hxc_l_tmp_load_result_n2189 = hxc_l_terrainTexture;
                    bool hxc_l_tmp_load_result_n2190 = hxc_l_terrainTextureReady;
                    struct Texture hxc_l_tmp_load_result_n2191 = hxc_l_adventureTerrainTexture;
                    bool hxc_l_tmp_load_result_n2192 = hxc_l_adventureTerrainTextureReady;
                    hxc_l_gc_roots[634] = (const void *)hxc_l_levelView_h16c29e5b8478;
                    int32_t hxc_l_tmp_class_field_load_result_n2194 = (*hxc_l_levelView_h16c29e5b8478).hxc_waterCell;
                    hxc_caxecraft_app_DistantHorizonRenderer_draw(hxc_l_tmp_owned_class_field_address_n2185, hxc_l_tmp_instance_call_result_n2187, hxc_l_tmp_length_n2188, hxc_l_tmp_load_result_n2189, hxc_l_tmp_load_result_n2190, hxc_l_tmp_load_result_n2191, hxc_l_tmp_load_result_n2192, hxc_l_tmp_class_field_load_result_n2194);
                  }
                  if (hxc_l_portalVisible)
                  {
                    hxc_l_gc_roots[635] = (const void *)hxc_l_portal_h5ff48594769a;
                    struct hxc_caxecraft_app_StagedPlayableLevel *hxc_l_tmp_class_field_load_result_n2197 = (*hxc_l_portal_h5ff48594769a).hxc_stagedValue;
                    hxc_l_gc_roots[636] = (const void *)hxc_l_tmp_class_field_load_result_n2197;
                    struct hxc_caxecraft_app_StagedPlayableLevel *hxc_l_preview_hd4ccd6c87172 = hxc_l_tmp_class_field_load_result_n2197;
                    if (hxc_l_self == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_app_TerrainRenderer *hxc_l_tmp_owned_class_field_address_n2198 = &(*hxc_l_self).hxc_portalTerrainRenderer;
                    struct hxc_caxecraft_app_StagedPlayableLevel *hxc_l_tmp_load_result_n2199 = hxc_l_preview_hd4ccd6c87172;
                    hxc_l_gc_roots[637] = (const void *)hxc_l_tmp_load_result_n2199;
                    if (hxc_l_tmp_load_result_n2199 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_class_field_load_result_n2200 = (*hxc_l_tmp_load_result_n2199).hxc_stagedView;
                    hxc_l_gc_roots[638] = (const void *)hxc_l_tmp_class_field_load_result_n2200;
                    if (hxc_l_tmp_class_field_load_result_n2200 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_content_LoadedContentGeneration *hxc_l_tmp_class_field_load_result_n2201 = (*hxc_l_tmp_class_field_load_result_n2200).hxc_loadedGeneration;
                    hxc_l_gc_roots[639] = (const void *)hxc_l_tmp_class_field_load_result_n2201;
                    if (hxc_l_tmp_class_field_load_result_n2201 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_class_field_load_result_n2202 = (*hxc_l_tmp_class_field_load_result_n2201).hxc_ownedSession;
                    hxc_l_gc_roots[640] = (const void *)hxc_l_tmp_class_field_load_result_n2202;
                    if (hxc_l_tmp_class_field_load_result_n2202 == NULL)
                    {
                      abort();
                    }
                    size_t hxc_l_tmp_length_n2204;
                    const uint8_t *hxc_l_tmp_instance_call_result_n2203 = hxc_caxecraft_domain_GameSession_worldView(hxc_l_tmp_class_field_load_result_n2202, &hxc_l_tmp_length_n2204);
                    struct Texture hxc_l_tmp_load_result_n2205 = hxc_l_terrainTexture;
                    bool hxc_l_tmp_load_result_n2206 = hxc_l_terrainTextureReady;
                    struct Texture hxc_l_tmp_load_result_n2207 = hxc_l_adventureTerrainTexture;
                    bool hxc_l_tmp_load_result_n2208 = hxc_l_adventureTerrainTextureReady;
                    double hxc_l_tmp_record_field_load_result_n2209 = hxc_l_renderPosition.hxc_x;
                    double hxc_l_tmp_record_field_load_result_n2210 = hxc_l_renderPosition.hxc_z;
                    hxc_l_gc_roots[641] = (const void *)hxc_l_portal_h5ff48594769a;
                    double hxc_l_tmp_class_field_load_result_n2212 = (*hxc_l_portal_h5ff48594769a).hxc_offsetXValue;
                    hxc_l_gc_roots[642] = (const void *)hxc_l_portal_h5ff48594769a;
                    double hxc_l_tmp_class_field_load_result_n2214 = (*hxc_l_portal_h5ff48594769a).hxc_offsetYValue;
                    hxc_l_gc_roots[643] = (const void *)hxc_l_portal_h5ff48594769a;
                    double hxc_l_tmp_class_field_load_result_n2216 = (*hxc_l_portal_h5ff48594769a).hxc_offsetZValue;
                    hxc_caxecraft_app_TerrainRenderer_drawTranslated(hxc_l_tmp_owned_class_field_address_n2198, hxc_l_tmp_instance_call_result_n2203, hxc_l_tmp_length_n2204, hxc_l_tmp_load_result_n2205, hxc_l_tmp_load_result_n2206, hxc_l_tmp_load_result_n2207, hxc_l_tmp_load_result_n2208, hxc_l_tmp_record_field_load_result_n2209, hxc_l_tmp_record_field_load_result_n2210, hxc_l_tmp_class_field_load_result_n2212, hxc_l_tmp_class_field_load_result_n2214, hxc_l_tmp_class_field_load_result_n2216);
                  }
                  if (hxc_l_self == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_app_TerrainRenderer *hxc_l_tmp_owned_class_field_address_n2217 = &(*hxc_l_self).hxc_terrainRenderer;
                  struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n2218 = hxc_l_session;
                  hxc_l_gc_roots[644] = (const void *)hxc_l_tmp_load_result_n2218;
                  if (hxc_l_tmp_load_result_n2218 == NULL)
                  {
                    abort();
                  }
                  size_t hxc_l_tmp_length_n2220;
                  const uint8_t *hxc_l_tmp_instance_call_result_n2219 = hxc_caxecraft_domain_GameSession_worldView(hxc_l_tmp_load_result_n2218, &hxc_l_tmp_length_n2220);
                  struct Texture hxc_l_tmp_load_result_n2221 = hxc_l_terrainTexture;
                  bool hxc_l_tmp_load_result_n2222 = hxc_l_terrainTextureReady;
                  struct Texture hxc_l_tmp_load_result_n2223 = hxc_l_adventureTerrainTexture;
                  bool hxc_l_tmp_load_result_n2224 = hxc_l_adventureTerrainTextureReady;
                  double hxc_l_tmp_record_field_load_result_n2225 = hxc_l_renderPosition.hxc_x;
                  struct hxc_caxecraft_app_TerrainRenderCounters hxc_l_tmp_instance_call_result_n2227 = hxc_caxecraft_app_TerrainRenderer_draw(hxc_l_tmp_owned_class_field_address_n2217, hxc_l_tmp_instance_call_result_n2219, hxc_l_tmp_length_n2220, hxc_l_tmp_load_result_n2221, hxc_l_tmp_load_result_n2222, hxc_l_tmp_load_result_n2223, hxc_l_tmp_load_result_n2224, hxc_l_tmp_record_field_load_result_n2225, hxc_l_renderPosition.hxc_z);
                  struct hxc_caxecraft_app_TerrainRenderCounters hxc_l_renderCounters = hxc_l_tmp_instance_call_result_n2227;
                  if (hxc_l_portalVisible)
                  {
                    hxc_l_gc_roots[645] = (const void *)hxc_l_portal_h5ff48594769a;
                    struct hxc_caxecraft_app_StagedPlayableLevel *hxc_l_tmp_class_field_load_result_n2230 = (*hxc_l_portal_h5ff48594769a).hxc_stagedValue;
                    hxc_l_gc_roots[646] = (const void *)hxc_l_tmp_class_field_load_result_n2230;
                    struct hxc_caxecraft_app_StagedPlayableLevel *hxc_l_preview_h97679e7bcf16 = hxc_l_tmp_class_field_load_result_n2230;
                    if (hxc_l_self == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_app_WaterRenderer *hxc_l_tmp_owned_class_field_address_n2231 = &(*hxc_l_self).hxc_portalWaterRenderer;
                    struct hxc_caxecraft_app_StagedPlayableLevel *hxc_l_tmp_load_result_n2232 = hxc_l_preview_h97679e7bcf16;
                    hxc_l_gc_roots[647] = (const void *)hxc_l_tmp_load_result_n2232;
                    if (hxc_l_tmp_load_result_n2232 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_class_field_load_result_n2233 = (*hxc_l_tmp_load_result_n2232).hxc_stagedView;
                    hxc_l_gc_roots[648] = (const void *)hxc_l_tmp_class_field_load_result_n2233;
                    if (hxc_l_tmp_class_field_load_result_n2233 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_content_LoadedContentGeneration *hxc_l_tmp_class_field_load_result_n2234 = (*hxc_l_tmp_class_field_load_result_n2233).hxc_loadedGeneration;
                    hxc_l_gc_roots[649] = (const void *)hxc_l_tmp_class_field_load_result_n2234;
                    if (hxc_l_tmp_class_field_load_result_n2234 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_class_field_load_result_n2235 = (*hxc_l_tmp_class_field_load_result_n2234).hxc_ownedSession;
                    hxc_l_gc_roots[650] = (const void *)hxc_l_tmp_class_field_load_result_n2235;
                    if (hxc_l_tmp_class_field_load_result_n2235 == NULL)
                    {
                      abort();
                    }
                    size_t hxc_l_tmp_length_n2237;
                    const uint8_t *hxc_l_tmp_instance_call_result_n2236 = hxc_caxecraft_domain_GameSession_worldView(hxc_l_tmp_class_field_load_result_n2235, &hxc_l_tmp_length_n2237);
                    struct Texture hxc_l_tmp_load_result_n2238 = hxc_l_terrainTexture;
                    bool hxc_l_tmp_load_result_n2239 = hxc_l_terrainTextureReady;
                    hxc_l_gc_roots[651] = (const void *)hxc_l_preview_h97679e7bcf16;
                    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_class_field_load_result_n2241 = (*hxc_l_preview_h97679e7bcf16).hxc_stagedView;
                    hxc_l_gc_roots[652] = (const void *)hxc_l_tmp_class_field_load_result_n2241;
                    if (hxc_l_tmp_class_field_load_result_n2241 == NULL)
                    {
                      abort();
                    }
                    int32_t hxc_l_tmp_class_field_load_result_n2242 = (*hxc_l_tmp_class_field_load_result_n2241).hxc_waterCell;
                    double hxc_l_tmp_load_result_n2243 = hxc_l_eyeX;
                    double hxc_l_tmp_load_result_n2244 = hxc_l_eyeY;
                    double hxc_l_tmp_load_result_n2245 = hxc_l_eyeZ;
                    hxc_l_gc_roots[653] = (const void *)hxc_l_portal_h5ff48594769a;
                    double hxc_l_tmp_class_field_load_result_n2247 = (*hxc_l_portal_h5ff48594769a).hxc_offsetXValue;
                    hxc_l_gc_roots[654] = (const void *)hxc_l_portal_h5ff48594769a;
                    double hxc_l_tmp_class_field_load_result_n2249 = (*hxc_l_portal_h5ff48594769a).hxc_offsetYValue;
                    hxc_l_gc_roots[655] = (const void *)hxc_l_portal_h5ff48594769a;
                    double hxc_l_tmp_class_field_load_result_n2251 = (*hxc_l_portal_h5ff48594769a).hxc_offsetZValue;
                    hxc_caxecraft_app_WaterRenderer_drawTranslated(hxc_l_tmp_owned_class_field_address_n2231, hxc_l_tmp_instance_call_result_n2236, hxc_l_tmp_length_n2237, hxc_l_tmp_load_result_n2238, hxc_l_tmp_load_result_n2239, hxc_l_tmp_class_field_load_result_n2242, hxc_l_tmp_load_result_n2243, hxc_l_tmp_load_result_n2244, hxc_l_tmp_load_result_n2245, hxc_l_tmp_class_field_load_result_n2247, hxc_l_tmp_class_field_load_result_n2249, hxc_l_tmp_class_field_load_result_n2251);
                  }
                  if (hxc_l_self == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_app_WaterRenderer *hxc_l_tmp_owned_class_field_address_n2252 = &(*hxc_l_self).hxc_waterRenderer;
                  struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n2253 = hxc_l_session;
                  hxc_l_gc_roots[656] = (const void *)hxc_l_tmp_load_result_n2253;
                  if (hxc_l_tmp_load_result_n2253 == NULL)
                  {
                    abort();
                  }
                  size_t hxc_l_tmp_length_n2255;
                  const uint8_t *hxc_l_tmp_instance_call_result_n2254 = hxc_caxecraft_domain_GameSession_worldView(hxc_l_tmp_load_result_n2253, &hxc_l_tmp_length_n2255);
                  struct Texture hxc_l_tmp_load_result_n2256 = hxc_l_terrainTexture;
                  bool hxc_l_tmp_load_result_n2257 = hxc_l_terrainTextureReady;
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2258 = hxc_l_levelView_h16c29e5b8478;
                  hxc_l_gc_roots[657] = (const void *)hxc_l_tmp_load_result_n2258;
                  if (hxc_l_tmp_load_result_n2258 == NULL)
                  {
                    abort();
                  }
                  int32_t hxc_l_tmp_class_field_load_result_n2259 = (*hxc_l_tmp_load_result_n2258).hxc_waterCell;
                  double hxc_l_tmp_load_result_n2260 = hxc_l_eyeX;
                  double hxc_l_tmp_load_result_n2261 = hxc_l_eyeY;
                  struct hxc_caxecraft_app_WaterRenderCounters hxc_l_tmp_instance_call_result_n2263 = hxc_caxecraft_app_WaterRenderer_draw(hxc_l_tmp_owned_class_field_address_n2252, hxc_l_tmp_instance_call_result_n2254, hxc_l_tmp_length_n2255, hxc_l_tmp_load_result_n2256, hxc_l_tmp_load_result_n2257, hxc_l_tmp_class_field_load_result_n2259, hxc_l_tmp_load_result_n2260, hxc_l_tmp_load_result_n2261, hxc_l_eyeZ);
                  struct hxc_caxecraft_app_WaterRenderCounters hxc_l_waterCounters = hxc_l_tmp_instance_call_result_n2263;
                  int32_t hxc_l_tmp_record_field_load_result_n2264 = hxc_l_renderCounters.hxc_visible;
                  int32_t hxc_l_totalVisible = hxc_i32_add_wrapping(hxc_l_tmp_record_field_load_result_n2264, hxc_l_waterCounters.hxc_visible);
                  int32_t hxc_l_tmp_record_field_load_result_n2266 = hxc_l_renderCounters.hxc_drawCalls;
                  int32_t hxc_l_totalDrawCalls = hxc_i32_add_wrapping(hxc_l_tmp_record_field_load_result_n2266, hxc_l_waterCounters.hxc_drawCalls);
                  struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n2268 = hxc_l_contentRegistry;
                  hxc_l_gc_roots[658] = (const void *)hxc_l_tmp_load_result_n2268;
                  struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n2269 = hxc_l_session;
                  hxc_l_gc_roots[659] = (const void *)hxc_l_tmp_load_result_n2269;
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2270 = hxc_l_levelView_h16c29e5b8478;
                  hxc_l_gc_roots[660] = (const void *)hxc_l_tmp_load_result_n2270;
                  struct Texture hxc_l_tmp_load_result_n2271 = hxc_l_entityTexture;
                  bool hxc_l_tmp_load_result_n2272 = hxc_l_entityTextureReady;
                  struct Texture hxc_l_tmp_load_result_n2273 = hxc_l_itemTexture;
                  bool hxc_l_tmp_load_result_n2274 = hxc_l_itemTextureReady;
                  struct Texture hxc_l_tmp_load_result_n2275 = hxc_l_adventureItemTexture;
                  bool hxc_l_tmp_load_result_n2276 = hxc_l_adventureItemTextureReady;
                  struct Texture hxc_l_tmp_load_result_n2277 = hxc_l_terrainTexture;
                  bool hxc_l_tmp_load_result_n2278 = hxc_l_terrainTextureReady;
                  struct hxc_caxecraft_app_RuntimeTextureAtlasCatalog *hxc_l_tmp_load_result_n2279 = hxc_l_runtimeTextures;
                  hxc_l_gc_roots[661] = (const void *)hxc_l_tmp_load_result_n2279;
                  struct hxc_caxecraft_app_RuntimeVoxelModelCatalog *hxc_l_tmp_load_result_n2280 = hxc_l_runtimeModels;
                  hxc_l_gc_roots[662] = (const void *)hxc_l_tmp_load_result_n2280;
                  struct hxc_caxecraft_app_VoxelFrameAnimationPlayer *hxc_l_tmp_load_result_n2281 = hxc_l_modelAnimations;
                  struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_load_result_n2282 = hxc_l_frameLevelOwner;
                  hxc_l_gc_roots[663] = (const void *)hxc_l_tmp_load_result_n2282;
                  if (hxc_l_tmp_load_result_n2282 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_ActiveContent *hxc_l_tmp_class_field_load_result_n2283 = (*hxc_l_tmp_load_result_n2282).hxc_content;
                  hxc_l_gc_roots[664] = (const void *)hxc_l_tmp_class_field_load_result_n2283;
                  if (hxc_l_tmp_class_field_load_result_n2283 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_LoadedContentGeneration *hxc_l_tmp_class_field_load_result_n2284 = (*hxc_l_tmp_class_field_load_result_n2283).hxc_active;
                  hxc_l_gc_roots[665] = (const void *)hxc_l_tmp_class_field_load_result_n2284;
                  if (hxc_l_tmp_class_field_load_result_n2284 == NULL)
                  {
                    abort();
                  }
                  int32_t hxc_l_tmp_class_field_load_result_n2285 = (*hxc_l_tmp_class_field_load_result_n2284).hxc_generationIdValue;
                  hxc_caxecraft_app_StatefulObjectRenderer_drawStatefulObjects(hxc_l_tmp_load_result_n2268, hxc_l_tmp_load_result_n2269, hxc_l_tmp_load_result_n2270, hxc_l_tmp_load_result_n2271, hxc_l_tmp_load_result_n2272, hxc_l_tmp_load_result_n2273, hxc_l_tmp_load_result_n2274, hxc_l_tmp_load_result_n2275, hxc_l_tmp_load_result_n2276, hxc_l_tmp_load_result_n2277, hxc_l_tmp_load_result_n2278, hxc_l_tmp_load_result_n2279, hxc_l_tmp_load_result_n2280, hxc_l_tmp_load_result_n2281, hxc_l_tmp_class_field_load_result_n2285, hxc_l_completedTicks);
                  if (hxc_l_cameraView.hxc_avatarVisible)
                  {
                    struct Camera3D hxc_l_tmp_load_result_n2288 = hxc_l_camera;
                    struct hxc_caxecraft_app_RuntimeTextureAtlasCatalog *hxc_l_tmp_load_result_n2289 = hxc_l_runtimeTextures;
                    hxc_l_gc_roots[666] = (const void *)hxc_l_tmp_load_result_n2289;
                    double hxc_l_tmp_record_field_load_result_n2290 = hxc_l_renderPosition.hxc_x;
                    double hxc_l_tmp_record_field_load_result_n2291 = hxc_l_renderPosition.hxc_y;
                    hxc_caxecraft_app_CaxecraftApp_drawPlayerAvatar(hxc_l_tmp_load_result_n2288, hxc_l_tmp_load_result_n2289, hxc_l_tmp_record_field_load_result_n2290, hxc_l_tmp_record_field_load_result_n2291, hxc_l_renderPosition.hxc_z);
                  }
                  struct Camera3D hxc_l_tmp_load_result_n2293 = hxc_l_camera;
                  struct Texture hxc_l_tmp_load_result_n2294 = hxc_l_entityTexture;
                  bool hxc_l_tmp_load_result_n2295 = hxc_l_entityTextureReady;
                  struct hxc_caxecraft_app_RuntimeTextureAtlasCatalog *hxc_l_tmp_load_result_n2296 = hxc_l_runtimeTextures;
                  hxc_l_gc_roots[667] = (const void *)hxc_l_tmp_load_result_n2296;
                  struct hxc_array_ref *hxc_l_tmp_load_result_n2297 = hxc_l_dialogueActors;
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2298 = hxc_l_levelView_h16c29e5b8478;
                  hxc_l_gc_roots[668] = (const void *)hxc_l_tmp_load_result_n2298;
                  struct hxc_array_ref *hxc_l_tmp_load_result_n2299 = hxc_l_enemies;
                  hxc_caxecraft_app_CaxecraftApp_drawActors(hxc_l_tmp_load_result_n2293, hxc_l_tmp_load_result_n2294, hxc_l_tmp_load_result_n2295, hxc_l_tmp_load_result_n2296, hxc_l_tmp_load_result_n2297, hxc_l_tmp_load_result_n2298, hxc_l_tmp_load_result_n2299, hxc_l_itemDrops);
                  struct Camera3D hxc_l_tmp_load_result_n2301 = hxc_l_camera;
                  struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n2302 = hxc_l_contentRegistry;
                  hxc_l_gc_roots[669] = (const void *)hxc_l_tmp_load_result_n2302;
                  struct hxc_caxecraft_app_RuntimeTextureAtlasCatalog *hxc_l_tmp_load_result_n2303 = hxc_l_runtimeTextures;
                  hxc_l_gc_roots[670] = (const void *)hxc_l_tmp_load_result_n2303;
                  struct hxc_optional_caxecraft_domain_CompanionState hxc_l_tmp_record_field_load_result_n2304 = hxc_l_committedView.hxc_companion;
                  double hxc_l_tmp_load_result_n2305 = hxc_l_lookX;
                  double hxc_l_tmp_load_result_n2306 = hxc_l_lookZ;
                  hxc_caxecraft_app_CompanionRenderer_drawCompanion(hxc_l_tmp_load_result_n2301, hxc_l_tmp_load_result_n2302, hxc_l_tmp_load_result_n2303, hxc_l_tmp_record_field_load_result_n2304, hxc_l_tmp_load_result_n2305, hxc_l_tmp_load_result_n2306, hxc_l_accumulator / 0.05);
                  struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n2308 = hxc_l_contentRegistry;
                  hxc_l_gc_roots[671] = (const void *)hxc_l_tmp_load_result_n2308;
                  struct Camera3D hxc_l_tmp_load_result_n2309 = hxc_l_camera;
                  struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n2310 = hxc_l_session;
                  hxc_l_gc_roots[672] = (const void *)hxc_l_tmp_load_result_n2310;
                  if (hxc_l_tmp_load_result_n2310 == NULL)
                  {
                    abort();
                  }
                  size_t hxc_l_tmp_length_n2312;
                  const int32_t *hxc_l_tmp_instance_call_result_n2311 = hxc_caxecraft_domain_GameSession_authoredItemsView(hxc_l_tmp_load_result_n2310, &hxc_l_tmp_length_n2312);
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2313 = hxc_l_levelView_h16c29e5b8478;
                  hxc_l_gc_roots[673] = (const void *)hxc_l_tmp_load_result_n2313;
                  struct Texture hxc_l_tmp_load_result_n2314 = hxc_l_itemTexture;
                  bool hxc_l_tmp_load_result_n2315 = hxc_l_itemTextureReady;
                  struct Texture hxc_l_tmp_load_result_n2316 = hxc_l_adventureItemTexture;
                  bool hxc_l_tmp_load_result_n2317 = hxc_l_adventureItemTextureReady;
                  hxc_l_gc_roots[674] = (const void *)hxc_l_runtimeTextures;
                  hxc_caxecraft_app_AuthoredItemRenderer_drawWorldItems(hxc_l_tmp_load_result_n2308, hxc_l_tmp_load_result_n2309, hxc_l_tmp_instance_call_result_n2311, hxc_l_tmp_length_n2312, hxc_l_tmp_load_result_n2313, hxc_l_tmp_load_result_n2314, hxc_l_tmp_load_result_n2315, hxc_l_tmp_load_result_n2316, hxc_l_tmp_load_result_n2317, hxc_l_runtimeTextures);
                  struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n2319 = hxc_l_contentRegistry;
                  hxc_l_gc_roots[675] = (const void *)hxc_l_tmp_load_result_n2319;
                  struct Camera3D hxc_l_tmp_load_result_n2320 = hxc_l_camera;
                  struct hxc_array_ref *hxc_l_tmp_load_result_n2321 = hxc_l_itemDrops;
                  struct Texture hxc_l_tmp_load_result_n2322 = hxc_l_itemTexture;
                  bool hxc_l_tmp_load_result_n2323 = hxc_l_itemTextureReady;
                  struct Texture hxc_l_tmp_load_result_n2324 = hxc_l_adventureItemTexture;
                  bool hxc_l_tmp_load_result_n2325 = hxc_l_adventureItemTextureReady;
                  hxc_l_gc_roots[676] = (const void *)hxc_l_runtimeTextures;
                  hxc_caxecraft_app_AuthoredItemRenderer_drawItemDrops(hxc_l_tmp_load_result_n2319, hxc_l_tmp_load_result_n2320, hxc_l_tmp_load_result_n2321, hxc_l_tmp_load_result_n2322, hxc_l_tmp_load_result_n2323, hxc_l_tmp_load_result_n2324, hxc_l_tmp_load_result_n2325, hxc_l_runtimeTextures);
                  if (hxc_l_hit.hxc_hit)
                  {
                    double hxc_l_y_h3c4f6a6674f7 = (double)hxc_l_hit.hxc_cellY + 0.5;
                    double hxc_l_z_h043bd4bd2c3e = (double)hxc_l_hit.hxc_cellZ + 0.5;
                    int32_t hxc_l_tmp_record_field_load_result_n2330 = hxc_l_hit.hxc_cellX;
                    double hxc_l_tmp_load_result_n2331 = hxc_l_y_h3c4f6a6674f7;
                    DrawCubeWires((struct Vector3){ .x = (float)((double)hxc_l_tmp_record_field_load_result_n2330 + 0.5), .y = (float)hxc_l_tmp_load_result_n2331, .z = (float)hxc_l_z_h043bd4bd2c3e }, (float)1.04, (float)1.04, (float)1.04, (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 });
                  }
                  EndMode3D();
                  if (hxc_l_cameraWaterBlend > 0.0)
                  {
                    int32_t hxc_l_overlayAlpha = hxc_f64_to_i32_saturating(105.0 * hxc_l_cameraWaterBlend);
                    int32_t hxc_l_tmp_native_call_result_n2337 = GetScreenWidth();
                    int32_t hxc_l_width_h89e4fdfb33e6 = (int32_t)hxc_l_tmp_native_call_result_n2337;
                    int32_t hxc_l_tmp_native_call_result_n2338 = GetScreenHeight();
                    int32_t hxc_l_height_h3e5ed772ac3c = (int32_t)hxc_l_tmp_native_call_result_n2338;
                    uint8_t hxc_l_red_h13666d426826 = (uint8_t)31;
                    uint8_t hxc_l_green_h33ced10642a4 = (uint8_t)115;
                    uint8_t hxc_l_blue_h2d18551df269 = (uint8_t)154;
                    int32_t hxc_l_tmp_load_result_n2339 = hxc_l_overlayAlpha;
                    int32_t hxc_l_tmp_conditional_result_n656 = 0;
                    if (hxc_l_tmp_load_result_n2339 < 0)
                    {
                      hxc_l_tmp_conditional_result_n656 = 0;
                    }
                    else
                    {
                      int32_t hxc_l_tmp_load_result_n2340 = hxc_l_overlayAlpha;
                      int32_t hxc_l_tmp_conditional_result_n657 = 0;
                      if (hxc_l_tmp_load_result_n2340 > 255)
                      {
                        hxc_l_tmp_conditional_result_n657 = 255;
                      }
                      else
                      {
                        hxc_l_tmp_conditional_result_n657 = hxc_l_overlayAlpha;
                      }
                      hxc_l_tmp_conditional_result_n656 = hxc_l_tmp_conditional_result_n657;
                    }
                    uint8_t hxc_l_alpha_h132e5f066a12 = (uint8_t)hxc_l_tmp_conditional_result_n656;
                    uint8_t hxc_l_tmp_load_result_n2344 = hxc_l_red_h13666d426826;
                    uint8_t hxc_l_tmp_load_result_n2345 = hxc_l_green_h33ced10642a4;
                    uint8_t hxc_l_tmp_load_result_n2346 = hxc_l_blue_h2d18551df269;
                    struct Color hxc_l_this1_h78298ba3ae1d = (struct Color){ .r = hxc_l_tmp_load_result_n2344, .g = hxc_l_tmp_load_result_n2345, .b = hxc_l_tmp_load_result_n2346, .a = hxc_l_alpha_h132e5f066a12 };
                    int32_t hxc_l_tmp_load_result_n2349 = hxc_l_width_h89e4fdfb33e6;
                    int32_t hxc_l_tmp_load_result_n2350 = hxc_l_height_h3e5ed772ac3c;
                    DrawRectangle((int32_t)0, (int32_t)0, (int32_t)hxc_l_tmp_load_result_n2349, (int32_t)hxc_l_tmp_load_result_n2350, hxc_l_this1_h78298ba3ae1d);
                  }
                  struct hxc_optional_caxecraft_app_ConversationState hxc_l_tmp_load_result_n2352 = hxc_l_conversation;
                  bool hxc_l_tmp_short_circuit_result_n660 = !hxc_l_tmp_load_result_n2352.hxc_has_value;
                  if (!!hxc_l_tmp_load_result_n2352.hxc_has_value)
                  {
                    bool hxc_l_tmp_string_null_equality_result_n661 = hxc_l_activeDialogue.data == NULL;
                    hxc_l_tmp_short_circuit_result_n660 = hxc_l_tmp_string_null_equality_result_n661;
                  }
                  bool hxc_l_tmp_short_circuit_load_result_n2355 = hxc_l_tmp_short_circuit_result_n660;
                  hxc_string hxc_l_tmp_conditional_managed_result_n662 = { 0 };
                  if (hxc_l_tmp_short_circuit_load_result_n2355)
                  {
                    hxc_l_tmp_conditional_managed_result_n662 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                    if (hxc_string_retain(hxc_l_tmp_conditional_managed_result_n662) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                  }
                  else
                  {
                    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2356 = hxc_l_levelView_h16c29e5b8478;
                    hxc_l_gc_roots[677] = (const void *)hxc_l_tmp_load_result_n2356;
                    if (hxc_l_tmp_load_result_n2356 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2357 = (*hxc_l_tmp_load_result_n2356).hxc_levelPresentation;
                    hxc_l_gc_roots[678] = (const void *)hxc_l_tmp_class_field_load_result_n2357;
                    if (hxc_l_tmp_class_field_load_result_n2357 == NULL)
                    {
                      abort();
                    }
                    hxc_string hxc_l_tmp_load_result_n2358 = hxc_l_activeDialogue;
                    struct hxc_optional_caxecraft_app_ConversationState hxc_l_tmp_load_result_n2359 = hxc_l_conversation;
                    if (!hxc_l_tmp_load_result_n2359.hxc_has_value)
                    {
                      abort();
                    }
                    hxc_string hxc_l_tmp_instance_call_result_n2362 = hxc_caxecraft_content_RuntimeLevelPresentation_dialogueSpeaker(hxc_l_tmp_class_field_load_result_n2357, hxc_l_tmp_load_result_n2358, hxc_l_tmp_load_result_n2359.hxc_value.hxc_lineIndex);
                    hxc_l_tmp_conditional_managed_result_n662 = hxc_l_tmp_instance_call_result_n2362;
                  }
                  hxc_string hxc_l_tmp_conditional_managed_move_result_n2363 = hxc_l_tmp_conditional_managed_result_n662;
                  hxc_l_conversationSpeaker = hxc_l_tmp_conditional_managed_move_result_n2363;
                  enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n2364 = hxc_l_screen;
                  enum hxc_caxecraft_app_LevelProblemReader hxc_l_tmp_call_result_n2366 = hxc_caxecraft_app_LevelProblem_levelProblemReader(hxc_l_tmp_load_result_n2364, hxc_l_selectedMode);
                  enum hxc_caxecraft_app_LevelProblemReader hxc_l_problemReader = hxc_l_tmp_call_result_n2366;
                  int32_t hxc_l_tmp_load_result_n2367 = hxc_l_inventoryFullReason;
                  bool hxc_l_tmp_short_circuit_result_n664 = hxc_l_tmp_load_result_n2367 != 0;
                  if (!(hxc_l_tmp_load_result_n2367 != 0))
                  {
                    hxc_l_tmp_short_circuit_result_n664 = hxc_l_placementBlockedFrames > 0;
                  }
                  bool hxc_l_tmp_short_circuit_load_result_n2369 = hxc_l_tmp_short_circuit_result_n664;
                  bool hxc_l_tmp_short_circuit_result_n665 = hxc_l_tmp_short_circuit_load_result_n2369;
                  if (!hxc_l_tmp_short_circuit_load_result_n2369)
                  {
                    hxc_l_tmp_short_circuit_result_n665 = hxc_l_enemyDefeatedFrames > 0;
                  }
                  bool hxc_l_tmp_short_circuit_load_result_n2371 = hxc_l_tmp_short_circuit_result_n665;
                  bool hxc_l_tmp_short_circuit_result_n666 = hxc_l_tmp_short_circuit_load_result_n2371;
                  if (!hxc_l_tmp_short_circuit_load_result_n2371)
                  {
                    hxc_l_tmp_short_circuit_result_n666 = hxc_l_strikeHitFrames > 0;
                  }
                  bool hxc_l_tmp_short_circuit_load_result_n2373 = hxc_l_tmp_short_circuit_result_n666;
                  bool hxc_l_tmp_short_circuit_result_n667 = hxc_l_tmp_short_circuit_load_result_n2373;
                  if (!hxc_l_tmp_short_circuit_load_result_n2373)
                  {
                    hxc_l_tmp_short_circuit_result_n667 = hxc_l_pickupFrames > 0;
                  }
                  bool hxc_l_tmp_short_circuit_load_result_n2375 = hxc_l_tmp_short_circuit_result_n667;
                  bool hxc_l_tmp_short_circuit_result_n668 = hxc_l_tmp_short_circuit_load_result_n2375;
                  if (!hxc_l_tmp_short_circuit_load_result_n2375)
                  {
                    hxc_l_tmp_short_circuit_result_n668 = hxc_l_recoveryFeedbackFrames > 0;
                  }
                  bool hxc_l_tmp_short_circuit_load_result_n2377 = hxc_l_tmp_short_circuit_result_n668;
                  bool hxc_l_tmp_short_circuit_result_n669 = hxc_l_tmp_short_circuit_load_result_n2377;
                  if (!hxc_l_tmp_short_circuit_load_result_n2377)
                  {
                    hxc_l_tmp_short_circuit_result_n669 = hxc_l_aquaticEquipmentFrames > 0;
                  }
                  bool hxc_l_tmp_short_circuit_load_result_n2379 = hxc_l_tmp_short_circuit_result_n669;
                  bool hxc_l_tmp_short_circuit_result_n670 = hxc_l_tmp_short_circuit_load_result_n2379;
                  if (!hxc_l_tmp_short_circuit_load_result_n2379)
                  {
                    hxc_l_tmp_short_circuit_result_n670 = hxc_l_availableInteractionPrompt != hxc_caxecraft_app_InteractionPrompt_NoInteractionPrompt;
                  }
                  hxc_l_noticePanelIsBusy = hxc_l_tmp_short_circuit_result_n670;
                  double hxc_l_tmp_record_field_x_n672 = hxc_l_character.hxc_body.hxc_x;
                  double hxc_l_tmp_record_field_z_n673 = hxc_l_character.hxc_body.hxc_z;
                  struct hxc_caxecraft_domain_VitalsState hxc_l_tmp_record_field_vitals_n674 = hxc_l_character.hxc_vitals;
                  struct hxc_optional_caxecraft_domain_AquaticEquipment hxc_l_tmp_load_result_n2386 = hxc_l_wornEquipment;
                  int32_t hxc_l_tmp_conditional_result_n675 = 0;
                  if (!hxc_l_tmp_load_result_n2386.hxc_has_value)
                  {
                    hxc_l_tmp_conditional_result_n675 = -1;
                  }
                  else
                  {
                    struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n2387 = hxc_l_contentRegistry;
                    hxc_l_gc_roots[679] = (const void *)hxc_l_tmp_load_result_n2387;
                    if (hxc_l_tmp_load_result_n2387 == NULL)
                    {
                      abort();
                    }
                    struct hxc_optional_caxecraft_domain_AquaticEquipment hxc_l_tmp_load_result_n2388 = hxc_l_wornEquipment;
                    if (!hxc_l_tmp_load_result_n2388.hxc_has_value)
                    {
                      abort();
                    }
                    int32_t hxc_l_tmp_instance_call_result_n2391 = hxc_caxecraft_content_RuntimeContentRegistry_itemStorageCode(hxc_l_tmp_load_result_n2387, hxc_l_tmp_load_result_n2388.hxc_value.hxc_item);
                    hxc_l_tmp_conditional_result_n675 = hxc_l_tmp_instance_call_result_n2391;
                  }
                  int32_t hxc_l_tmp_conditional_load_result_n2392 = hxc_l_tmp_conditional_result_n675;
                  int32_t hxc_l_tmp_load_result_n2393 = hxc_l_aquaticEquipmentFrames;
                  bool hxc_l_tmp_record_field_load_result_n2394 = hxc_l_character.hxc_aquatic.hxc_headSubmerged;
                  int32_t hxc_l_tmp_record_field_load_result_n2395 = hxc_l_character.hxc_aquatic.hxc_breathTicks;
                  int32_t hxc_l_tmp_record_field_load_result_n2396 = hxc_l_character.hxc_aquaticProfile.hxc_maximumBreathTicks;
                  struct hxc_caxecraft_domain_VitalsState hxc_l_tmp_record_field_vitals_load_result_n2397 = hxc_l_tmp_record_field_vitals_n674;
                  double hxc_l_tmp_record_field_x_load_result_n2398 = hxc_l_tmp_record_field_x_n672;
                  struct hxc_caxecraft_app_HudCharacterView hxc_l_hudView_h41f305a4244d = (struct hxc_caxecraft_app_HudCharacterView){ .hxc_aquaticEquipmentCode = hxc_l_tmp_conditional_load_result_n2392, .hxc_aquaticEquipmentVisible = hxc_l_tmp_load_result_n2393 > 0, .hxc_breathTicks = hxc_l_tmp_record_field_load_result_n2395, .hxc_headSubmerged = hxc_l_tmp_record_field_load_result_n2394, .hxc_maximumBreathTicks = hxc_l_tmp_record_field_load_result_n2396, .hxc_vitals = hxc_l_tmp_record_field_vitals_load_result_n2397, .hxc_x = hxc_l_tmp_record_field_x_load_result_n2398, .hxc_z = hxc_l_tmp_record_field_z_n673 };
                  bool hxc_l_tmp_record_field_placementBlocked_n677 = hxc_l_placementBlockedFrames > 0;
                  bool hxc_l_tmp_record_field_strikeHit_n678 = hxc_l_strikeHitFrames > 0;
                  bool hxc_l_tmp_record_field_enemyDefeated_n679 = hxc_l_enemyDefeatedFrames > 0;
                  bool hxc_l_tmp_record_field_enemyAttacked_n680 = hxc_l_enemyAttackFrames > 0;
                  struct hxc_caxecraft_app_ShortSigns *hxc_l_tmp_load_result_n2405 = hxc_l_shortSigns;
                  if (hxc_l_tmp_load_result_n2405 == NULL)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_instance_call_result_n2407 = hxc_caxecraft_app_ShortSigns_current(hxc_l_tmp_load_result_n2405, hxc_l_noticePanelIsBusy);
                  hxc_string hxc_l_tmp_record_field_shortSign_n681 = hxc_l_tmp_instance_call_result_n2407;
                  bool hxc_l_tmp_record_field_pickedUp_n682 = hxc_l_pickupFrames > 0;
                  int32_t hxc_l_tmp_record_field_pickupAmount_n683 = hxc_l_pickupAmount;
                  int32_t hxc_l_tmp_record_field_inventoryFullReason_n684 = hxc_l_inventoryFullReason;
                  int32_t hxc_l_tmp_record_field_recoveryDecision_n685 = hxc_l_recoveryFeedback;
                  bool hxc_l_tmp_record_field_recoveryVisible_n686 = hxc_l_recoveryFeedbackFrames > 0;
                  struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n2413 = hxc_l_levelProblems;
                  if (hxc_l_tmp_load_result_n2413 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n2414 = hxc_l_uiCatalog;
                  hxc_l_gc_roots[680] = (const void *)hxc_l_tmp_load_result_n2414;
                  int32_t hxc_l_tmp_load_result_n2415 = hxc_l_locale;
                  hxc_string hxc_l_tmp_instance_call_result_n2417 = hxc_caxecraft_app_LevelProblemBoard_text(hxc_l_tmp_load_result_n2413, hxc_l_tmp_load_result_n2414, hxc_l_tmp_load_result_n2415, hxc_l_problemReader);
                  hxc_string hxc_l_tmp_record_field_levelProblem_n687 = hxc_l_tmp_instance_call_result_n2417;
                  struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n2418 = hxc_l_session;
                  hxc_l_gc_roots[681] = (const void *)hxc_l_tmp_load_result_n2418;
                  if (hxc_l_tmp_load_result_n2418 == NULL)
                  {
                    abort();
                  }
                  struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_tmp_instance_call_result_n2419 = hxc_caxecraft_domain_GameSession_ruleFailure(hxc_l_tmp_load_result_n2418);
                  hxc_l_tmp_optional_null_equality_owner_n688 = hxc_l_tmp_instance_call_result_n2419;
                  struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_tmp_optional_null_equality_borrow_result_n2420 = hxc_l_tmp_optional_null_equality_owner_n688;
                  bool hxc_l_tmp_short_circuit_result_n689 = hxc_l_tmp_optional_null_equality_borrow_result_n2420.hxc_has_value;
                  if (hxc_l_tmp_optional_null_equality_borrow_result_n2420.hxc_has_value)
                  {
                    struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n2421 = hxc_l_levelProblems;
                    if (hxc_l_tmp_load_result_n2421 == NULL)
                    {
                      abort();
                    }
                    struct hxc_optional_caxecraft_app_LevelProblem hxc_l_tmp_instance_call_result_n2422 = hxc_caxecraft_app_LevelProblemBoard_current(hxc_l_tmp_load_result_n2421);
                    hxc_l_tmp_optional_null_equality_owner_n690 = hxc_l_tmp_instance_call_result_n2422;
                    hxc_l_tmp_short_circuit_result_n689 = !hxc_l_tmp_optional_null_equality_owner_n690.hxc_has_value;
                    hxc_optional_ec65b701_destroy(&hxc_l_tmp_optional_null_equality_owner_n690);
                  }
                  bool hxc_l_tmp_short_circuit_load_result_n2424 = hxc_l_tmp_short_circuit_result_n689;
                  hxc_string hxc_l_tmp_conditional_managed_result_n691 = { 0 };
                  if (hxc_l_tmp_short_circuit_load_result_n2424)
                  {
                    struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n2425 = hxc_l_uiCatalog;
                    hxc_l_gc_roots[682] = (const void *)hxc_l_tmp_load_result_n2425;
                    int32_t hxc_l_tmp_load_result_n2426 = hxc_l_locale;
                    hxc_string hxc_l_tmp_call_result_n2428 = hxc_caxecraft_app_LevelProblem_stoppedLevelSign(hxc_l_tmp_load_result_n2425, hxc_l_tmp_load_result_n2426, hxc_l_problemReader);
                    hxc_l_tmp_conditional_managed_result_n691 = hxc_l_tmp_call_result_n2428;
                  }
                  else
                  {
                    hxc_l_tmp_conditional_managed_result_n691 = (hxc_string){ (const uint8_t *)"", 0, true, NULL };
                    if (hxc_string_retain(hxc_l_tmp_conditional_managed_result_n691) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                  }
                  hxc_string hxc_l_tmp_conditional_managed_move_result_n2429 = hxc_l_tmp_conditional_managed_result_n691;
                  hxc_string hxc_l_tmp_record_field_stoppedLevelSign_n692 = hxc_l_tmp_conditional_managed_move_result_n2429;
                  bool hxc_l_tmp_load_result_n2430 = hxc_l_paused;
                  bool hxc_l_tmp_short_circuit_result_n693 = hxc_l_tmp_load_result_n2430;
                  if (hxc_l_tmp_load_result_n2430)
                  {
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n2431 = hxc_l_session;
                    hxc_l_gc_roots[683] = (const void *)hxc_l_tmp_load_result_n2431;
                    if (hxc_l_tmp_load_result_n2431 == NULL)
                    {
                      abort();
                    }
                    bool hxc_l_tmp_instance_call_result_n2432 = hxc_caxecraft_domain_GameSession_hasLevelProblem(hxc_l_tmp_load_result_n2431);
                    hxc_l_tmp_short_circuit_result_n693 = hxc_l_tmp_instance_call_result_n2432;
                  }
                  bool hxc_l_tmp_short_circuit_load_result_n2433 = hxc_l_tmp_short_circuit_result_n693;
                  hxc_string hxc_l_tmp_conditional_managed_result_n694 = { 0 };
                  if (hxc_l_tmp_short_circuit_load_result_n2433)
                  {
                    struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n2434 = hxc_l_uiCatalog;
                    hxc_l_gc_roots[684] = (const void *)hxc_l_tmp_load_result_n2434;
                    int32_t hxc_l_tmp_load_result_n2435 = hxc_l_locale;
                    int32_t hxc_l_tmp_load_result_n2436 = hxc_l_promptDevice;
                    hxc_string hxc_l_tmp_call_result_n2438 = hxc_caxecraft_app_LevelProblem_leaveLevelText(hxc_l_tmp_load_result_n2434, hxc_l_tmp_load_result_n2435, hxc_l_tmp_load_result_n2436 == 1, hxc_l_problemReader);
                    hxc_l_tmp_conditional_managed_result_n694 = hxc_l_tmp_call_result_n2438;
                  }
                  else
                  {
                    hxc_l_tmp_conditional_managed_result_n694 = (hxc_string){ (const uint8_t *)"", 0, true, NULL };
                    if (hxc_string_retain(hxc_l_tmp_conditional_managed_result_n694) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                  }
                  hxc_string hxc_l_tmp_conditional_managed_move_result_n2439 = hxc_l_tmp_conditional_managed_result_n694;
                  bool hxc_l_tmp_record_field_enemyAttacked_load_result_n2440 = hxc_l_tmp_record_field_enemyAttacked_n680;
                  bool hxc_l_tmp_record_field_enemyDefeated_load_result_n2441 = hxc_l_tmp_record_field_enemyDefeated_n679;
                  int32_t hxc_l_tmp_record_field_inventoryFullReason_load_result_n2442 = hxc_l_tmp_record_field_inventoryFullReason_n684;
                  hxc_string hxc_l_tmp_record_field_levelProblem_load_result_n2443 = hxc_l_tmp_record_field_levelProblem_n687;
                  bool hxc_l_tmp_record_field_pickedUp_load_result_n2444 = hxc_l_tmp_record_field_pickedUp_n682;
                  int32_t hxc_l_tmp_record_field_pickupAmount_load_result_n2445 = hxc_l_tmp_record_field_pickupAmount_n683;
                  bool hxc_l_tmp_record_field_placementBlocked_load_result_n2446 = hxc_l_tmp_record_field_placementBlocked_n677;
                  int32_t hxc_l_tmp_record_field_recoveryDecision_load_result_n2447 = hxc_l_tmp_record_field_recoveryDecision_n685;
                  bool hxc_l_tmp_record_field_recoveryVisible_load_result_n2448 = hxc_l_tmp_record_field_recoveryVisible_n686;
                  hxc_string hxc_l_tmp_record_field_shortSign_load_result_n2449 = hxc_l_tmp_record_field_shortSign_n681;
                  hxc_string hxc_l_tmp_record_field_stoppedLevelSign_load_result_n2450 = hxc_l_tmp_record_field_stoppedLevelSign_n692;
                  hxc_l_hudView1 = (struct hxc_caxecraft_app_HudFeedbackView){ .hxc_enemyAttacked = hxc_l_tmp_record_field_enemyAttacked_load_result_n2440, .hxc_enemyDefeated = hxc_l_tmp_record_field_enemyDefeated_load_result_n2441, .hxc_inventoryFullReason = hxc_l_tmp_record_field_inventoryFullReason_load_result_n2442, .hxc_leaveLevelHelp = hxc_l_tmp_conditional_managed_move_result_n2439, .hxc_levelProblem = hxc_l_tmp_record_field_levelProblem_load_result_n2443, .hxc_pickedUp = hxc_l_tmp_record_field_pickedUp_load_result_n2444, .hxc_pickupAmount = hxc_l_tmp_record_field_pickupAmount_load_result_n2445, .hxc_placementBlocked = hxc_l_tmp_record_field_placementBlocked_load_result_n2446, .hxc_recoveryDecision = hxc_l_tmp_record_field_recoveryDecision_load_result_n2447, .hxc_recoveryVisible = hxc_l_tmp_record_field_recoveryVisible_load_result_n2448, .hxc_shortSign = hxc_l_tmp_record_field_shortSign_load_result_n2449, .hxc_stoppedLevelSign = hxc_l_tmp_record_field_stoppedLevelSign_load_result_n2450, .hxc_strikeHit = hxc_l_tmp_record_field_strikeHit_n678 };
                  struct hxc_caxecraft_audio_GameAudio *hxc_l_tmp_load_result_n2453 = hxc_l_audio;
                  hxc_l_gc_roots[685] = (const void *)hxc_l_tmp_load_result_n2453;
                  if (hxc_l_tmp_load_result_n2453 == NULL)
                  {
                    abort();
                  }
                  enum hxc_caxecraft_audio_SoundStatus hxc_l_tmp_instance_call_result_n2454 = hxc_caxecraft_audio_GameAudio_status(hxc_l_tmp_load_result_n2453);
                  enum hxc_caxecraft_audio_SoundStatus hxc_l_hudView2 = hxc_l_tmp_instance_call_result_n2454;
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2455 = hxc_l_levelView_h16c29e5b8478;
                  hxc_l_gc_roots[686] = (const void *)hxc_l_tmp_load_result_n2455;
                  if (hxc_l_tmp_load_result_n2455 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2456 = (*hxc_l_tmp_load_result_n2455).hxc_levelPresentation;
                  hxc_l_gc_roots[687] = (const void *)hxc_l_tmp_class_field_load_result_n2456;
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_levelView1_h6439579f3d58 = hxc_l_tmp_class_field_load_result_n2456;
                  hxc_string hxc_l_hudView3_h43912658f5e8 = { 0 };
                  switch (hxc_l_locale) {
                    case 0:
                      {
                        hxc_l_hudView3_h43912658f5e8 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                        if (hxc_string_retain(hxc_l_hudView3_h43912658f5e8) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        break;
                      }
                    case 1:
                      {
                        hxc_l_hudView3_h43912658f5e8 = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                        if (hxc_string_retain(hxc_l_hudView3_h43912658f5e8) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        break;
                      }
                    default:
                      {
                        hxc_l_hudView3_h43912658f5e8 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                        if (hxc_string_retain(hxc_l_hudView3_h43912658f5e8) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        break;
                      }
                  }
                  hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n2458 = hxc_l_hudView3_h43912658f5e8;
                  hxc_l_tmp_managed_flow_owner_n698 = hxc_l_tmp_managed_flow_carrier_move_result_n2458;
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n2459 = hxc_l_levelView1_h6439579f3d58;
                  hxc_l_gc_roots[688] = (const void *)hxc_l_tmp_load_result_n2459;
                  if (hxc_l_tmp_load_result_n2459 == NULL)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_load_result_n2460 = hxc_l_conversationSpeaker;
                  hxc_string hxc_l_tmp_instance_call_result_n2462 = hxc_caxecraft_content_RuntimeLevelPresentation_speakerName(hxc_l_tmp_load_result_n2459, hxc_l_tmp_load_result_n2460, hxc_l_tmp_managed_flow_owner_n698);
                  hxc_l_hudView3_hcc36e66fd261 = hxc_l_tmp_instance_call_result_n2462;
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2463 = hxc_l_levelView_h16c29e5b8478;
                  hxc_l_gc_roots[689] = (const void *)hxc_l_tmp_load_result_n2463;
                  if (hxc_l_tmp_load_result_n2463 == NULL)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_instance_call_result_n2465 = hxc_caxecraft_app_PlayableLevelView_dialogueActorPresentationAsset(hxc_l_tmp_load_result_n2463, hxc_l_conversationSpeaker);
                  hxc_l_hudView4 = hxc_l_tmp_instance_call_result_n2465;
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2466 = hxc_l_levelView_h16c29e5b8478;
                  hxc_l_gc_roots[690] = (const void *)hxc_l_tmp_load_result_n2466;
                  int32_t hxc_l_tmp_instance_call_result_n2468 = hxc_caxecraft_app_PlayableLevelView_dialogueActorPresentationCell(hxc_l_tmp_load_result_n2466, hxc_l_conversationSpeaker);
                  int32_t hxc_l_hudView5 = hxc_l_tmp_instance_call_result_n2468;
                  struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n2469 = hxc_l_session;
                  hxc_l_gc_roots[691] = (const void *)hxc_l_tmp_load_result_n2469;
                  struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n2470 = hxc_l_uiCatalog;
                  hxc_l_gc_roots[692] = (const void *)hxc_l_tmp_load_result_n2470;
                  int32_t hxc_l_tmp_load_result_n2471 = hxc_l_locale;
                  int32_t hxc_l_tmp_load_result_n2472 = hxc_l_promptDevice;
                  double hxc_l_tmp_load_result_n2473 = hxc_l_lookX;
                  hxc_string hxc_l_tmp_call_result_n2475 = hxc_caxecraft_app_CompanionRenderer_companionNotice(hxc_l_tmp_load_result_n2469, hxc_l_tmp_load_result_n2470, hxc_l_tmp_load_result_n2471, hxc_l_tmp_load_result_n2472, hxc_l_tmp_load_result_n2473, hxc_l_lookZ);
                  hxc_l_hudView6 = hxc_l_tmp_call_result_n2475;
                  struct hxc_array_ref *hxc_l_tmp_load_result_n2476 = hxc_l_enemies;
                  double hxc_l_tmp_record_field_load_result_n2477 = hxc_l_character.hxc_body.hxc_x;
                  enum hxc_caxecraft_app_EnemyAlert hxc_l_tmp_call_result_n2479 = hxc_caxecraft_app_EnemyRoster_alertEnemy(hxc_l_tmp_load_result_n2476, hxc_l_tmp_record_field_load_result_n2477, hxc_l_character.hxc_body.hxc_z);
                  enum hxc_caxecraft_app_EnemyAlert hxc_l_hudView7 = hxc_l_tmp_call_result_n2479;
                  hxc_string hxc_l_locale1_h5f682001b0af = { 0 };
                  switch (hxc_l_locale) {
                    case 0:
                      {
                        hxc_l_locale1_h5f682001b0af = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                        if (hxc_string_retain(hxc_l_locale1_h5f682001b0af) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        break;
                      }
                    case 1:
                      {
                        hxc_l_locale1_h5f682001b0af = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                        if (hxc_string_retain(hxc_l_locale1_h5f682001b0af) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        break;
                      }
                    default:
                      {
                        hxc_l_locale1_h5f682001b0af = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                        if (hxc_string_retain(hxc_l_locale1_h5f682001b0af) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        break;
                      }
                  }
                  hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n2481 = hxc_l_locale1_h5f682001b0af;
                  hxc_l_tmp_managed_flow_owner_n705 = hxc_l_tmp_managed_flow_carrier_move_result_n2481;
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2482 = hxc_l_levelView_h16c29e5b8478;
                  hxc_l_gc_roots[693] = (const void *)hxc_l_tmp_load_result_n2482;
                  if (hxc_l_tmp_load_result_n2482 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2483 = (*hxc_l_tmp_load_result_n2482).hxc_levelPresentation;
                  hxc_l_gc_roots[694] = (const void *)hxc_l_tmp_class_field_load_result_n2483;
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_this_hd5105208f0cd = hxc_l_tmp_class_field_load_result_n2483;
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n2484 = hxc_l_this_hd5105208f0cd;
                  hxc_l_gc_roots[695] = (const void *)hxc_l_tmp_load_result_n2484;
                  if (hxc_l_tmp_load_result_n2484 == NULL)
                  {
                    abort();
                  }
                  hxc_l_gc_roots[696] = (const void *)hxc_l_this_hd5105208f0cd;
                  struct hxc_caxecraft_scenario_ScenarioText hxc_l_tmp_class_field_load_result_n2486 = (*hxc_l_this_hd5105208f0cd).hxc_title;
                  hxc_string hxc_l_tmp_instance_call_result_n2488 = hxc_caxecraft_content_RuntimeLevelPresentation_resolve(hxc_l_tmp_load_result_n2484, hxc_l_tmp_class_field_load_result_n2486, hxc_l_tmp_managed_flow_owner_n705);
                  hxc_l_hudView8 = hxc_l_tmp_instance_call_result_n2488;
                  hxc_string hxc_l_locale1_h335b83482b60 = { 0 };
                  switch (hxc_l_locale) {
                    case 0:
                      {
                        hxc_l_locale1_h335b83482b60 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                        if (hxc_string_retain(hxc_l_locale1_h335b83482b60) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        break;
                      }
                    case 1:
                      {
                        hxc_l_locale1_h335b83482b60 = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                        if (hxc_string_retain(hxc_l_locale1_h335b83482b60) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        break;
                      }
                    default:
                      {
                        hxc_l_locale1_h335b83482b60 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                        if (hxc_string_retain(hxc_l_locale1_h335b83482b60) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        break;
                      }
                  }
                  hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n2490 = hxc_l_locale1_h335b83482b60;
                  hxc_l_tmp_managed_flow_owner_n709 = hxc_l_tmp_managed_flow_carrier_move_result_n2490;
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2491 = hxc_l_levelView_h16c29e5b8478;
                  hxc_l_gc_roots[697] = (const void *)hxc_l_tmp_load_result_n2491;
                  if (hxc_l_tmp_load_result_n2491 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2492 = (*hxc_l_tmp_load_result_n2491).hxc_levelPresentation;
                  hxc_l_gc_roots[698] = (const void *)hxc_l_tmp_class_field_load_result_n2492;
                  if (hxc_l_tmp_class_field_load_result_n2492 == NULL)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_load_result_n2493 = hxc_l_currentObjectiveId;
                  hxc_string hxc_l_tmp_instance_call_result_n2495 = hxc_caxecraft_content_RuntimeLevelPresentation_objectiveTitle(hxc_l_tmp_class_field_load_result_n2492, hxc_l_tmp_load_result_n2493, hxc_l_tmp_managed_flow_owner_n709);
                  hxc_l_hudView9 = hxc_l_tmp_instance_call_result_n2495;
                  hxc_string hxc_l_hudView10 = { 0 };
                  bool hxc_l_tmp_string_null_equality_result_n712 = hxc_l_latestJournalId.data == NULL;
                  if (hxc_l_tmp_string_null_equality_result_n712)
                  {
                    hxc_l_hudView10 = (hxc_string){ (const uint8_t *)"", 0, true, NULL };
                    if (hxc_string_retain(hxc_l_hudView10) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                  }
                  else
                  {
                    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2498 = hxc_l_levelView_h16c29e5b8478;
                    hxc_l_gc_roots[699] = (const void *)hxc_l_tmp_load_result_n2498;
                    if (hxc_l_tmp_load_result_n2498 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2499 = (*hxc_l_tmp_load_result_n2498).hxc_levelPresentation;
                    hxc_l_gc_roots[700] = (const void *)hxc_l_tmp_class_field_load_result_n2499;
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_levelView_hd9f5c90197ca = hxc_l_tmp_class_field_load_result_n2499;
                    hxc_string hxc_l_hudView_h3cc82b7da42c = { 0 };
                    switch (hxc_l_locale) {
                      case 0:
                        {
                          hxc_l_hudView_h3cc82b7da42c = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                          if (hxc_string_retain(hxc_l_hudView_h3cc82b7da42c) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          break;
                        }
                      case 1:
                        {
                          hxc_l_hudView_h3cc82b7da42c = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                          if (hxc_string_retain(hxc_l_hudView_h3cc82b7da42c) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          break;
                        }
                      default:
                        {
                          hxc_l_hudView_h3cc82b7da42c = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                          if (hxc_string_retain(hxc_l_hudView_h3cc82b7da42c) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          break;
                        }
                    }
                    hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n2501 = hxc_l_hudView_h3cc82b7da42c;
                    hxc_l_tmp_managed_flow_owner_n715 = hxc_l_tmp_managed_flow_carrier_move_result_n2501;
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n2502 = hxc_l_levelView_hd9f5c90197ca;
                    hxc_l_gc_roots[701] = (const void *)hxc_l_tmp_load_result_n2502;
                    if (hxc_l_tmp_load_result_n2502 == NULL)
                    {
                      abort();
                    }
                    hxc_string hxc_l_tmp_load_result_n2503 = hxc_l_latestJournalId;
                    hxc_string hxc_l_tmp_instance_call_result_n2505 = hxc_caxecraft_content_RuntimeLevelPresentation_journalTitle(hxc_l_tmp_load_result_n2502, hxc_l_tmp_load_result_n2503, hxc_l_tmp_managed_flow_owner_n715);
                    hxc_l_hudView10 = hxc_l_tmp_instance_call_result_n2505;
                    if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n715) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                  }
                  hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n2506 = hxc_l_hudView10;
                  hxc_l_tmp_managed_flow_owner_n716 = hxc_l_tmp_managed_flow_carrier_move_result_n2506;
                  hxc_string hxc_l_hudView11 = { 0 };
                  bool hxc_l_tmp_string_null_equality_result_n718 = hxc_l_latestJournalId.data == NULL;
                  if (hxc_l_tmp_string_null_equality_result_n718)
                  {
                    hxc_l_hudView11 = (hxc_string){ (const uint8_t *)"", 0, true, NULL };
                    if (hxc_string_retain(hxc_l_hudView11) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                  }
                  else
                  {
                    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2509 = hxc_l_levelView_h16c29e5b8478;
                    hxc_l_gc_roots[702] = (const void *)hxc_l_tmp_load_result_n2509;
                    if (hxc_l_tmp_load_result_n2509 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2510 = (*hxc_l_tmp_load_result_n2509).hxc_levelPresentation;
                    hxc_l_gc_roots[703] = (const void *)hxc_l_tmp_class_field_load_result_n2510;
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_levelView_h262acaf6c7a1 = hxc_l_tmp_class_field_load_result_n2510;
                    hxc_string hxc_l_hudView_hae34549a8576 = { 0 };
                    switch (hxc_l_locale) {
                      case 0:
                        {
                          hxc_l_hudView_hae34549a8576 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                          if (hxc_string_retain(hxc_l_hudView_hae34549a8576) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          break;
                        }
                      case 1:
                        {
                          hxc_l_hudView_hae34549a8576 = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                          if (hxc_string_retain(hxc_l_hudView_hae34549a8576) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          break;
                        }
                      default:
                        {
                          hxc_l_hudView_hae34549a8576 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                          if (hxc_string_retain(hxc_l_hudView_hae34549a8576) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          break;
                        }
                    }
                    hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n2512 = hxc_l_hudView_hae34549a8576;
                    hxc_l_tmp_managed_flow_owner_n721 = hxc_l_tmp_managed_flow_carrier_move_result_n2512;
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n2513 = hxc_l_levelView_h262acaf6c7a1;
                    hxc_l_gc_roots[704] = (const void *)hxc_l_tmp_load_result_n2513;
                    if (hxc_l_tmp_load_result_n2513 == NULL)
                    {
                      abort();
                    }
                    hxc_string hxc_l_tmp_load_result_n2514 = hxc_l_latestJournalId;
                    hxc_string hxc_l_tmp_instance_call_result_n2516 = hxc_caxecraft_content_RuntimeLevelPresentation_journalBody(hxc_l_tmp_load_result_n2513, hxc_l_tmp_load_result_n2514, hxc_l_tmp_managed_flow_owner_n721);
                    hxc_l_hudView11 = hxc_l_tmp_instance_call_result_n2516;
                    if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n721) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                  }
                  hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n2517 = hxc_l_hudView11;
                  hxc_l_tmp_managed_flow_owner_n722 = hxc_l_tmp_managed_flow_carrier_move_result_n2517;
                  bool hxc_l_tmp_load_result_n2518 = hxc_l_debugHudVisible;
                  int32_t hxc_l_tmp_load_result_n2519 = hxc_l_totalVisible;
                  int32_t hxc_l_tmp_load_result_n2520 = hxc_l_totalDrawCalls;
                  int32_t hxc_l_tmp_load_result_n2521 = hxc_l_frameCount;
                  int32_t hxc_l_tmp_load_result_n2522 = hxc_l_completedTicks;
                  struct hxc_caxecraft_app_HudCharacterView hxc_l_tmp_load_result_n2524 = hxc_l_hudView_h41f305a4244d;
                  struct hxc_caxecraft_app_HudFeedbackView hxc_l_tmp_record_field_feedback_owner_n724 = hxc_l_hudView1;
                  if (hxc_record_7e170af0_retain(&hxc_l_tmp_record_field_feedback_owner_n724) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_app_HudFeedbackView hxc_l_tmp_record_field_feedback_owned_load_result_n2526 = hxc_l_tmp_record_field_feedback_owner_n724;
                  bool hxc_l_tmp_load_result_n2527 = hxc_l_paused;
                  enum hxc_caxecraft_audio_SoundStatus hxc_l_tmp_load_result_n2528 = hxc_l_hudView2;
                  bool hxc_l_tmp_load_result_n2529 = hxc_l_captured;
                  int32_t hxc_l_tmp_load_result_n2530 = hxc_l_promptDevice;
                  struct hxc_caxecraft_domain_RaycastHit hxc_l_tmp_load_result_n2531 = hxc_l_hit;
                  int32_t hxc_l_tmp_load_result_n2532 = hxc_l_selectedMode;
                  int32_t hxc_l_tmp_load_result_n2533 = hxc_l_locale;
                  struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_field_inventory_owner_n725 = hxc_l_inventory;
                  if (hxc_record_87f21908_retain(&hxc_l_tmp_record_field_inventory_owner_n725) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_field_inventory_owned_load_result_n2535 = hxc_l_tmp_record_field_inventory_owner_n725;
                  struct hxc_optional_caxecraft_app_ConversationState hxc_l_tmp_load_result_n2536 = hxc_l_conversation;
                  hxc_string hxc_l_tmp_record_field_activeDialogue_owner_n726 = hxc_l_activeDialogue;
                  if (hxc_string_retain(hxc_l_tmp_record_field_activeDialogue_owner_n726) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_record_field_activeDialogue_owned_load_result_n2538 = hxc_l_tmp_record_field_activeDialogue_owner_n726;
                  hxc_string hxc_l_tmp_record_field_conversationSpeaker_owner_n727 = hxc_l_conversationSpeaker;
                  if (hxc_string_retain(hxc_l_tmp_record_field_conversationSpeaker_owner_n727) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_record_field_conversationSpeaker_owned_load_result_n2540 = hxc_l_tmp_record_field_conversationSpeaker_owner_n727;
                  hxc_string hxc_l_tmp_record_field_conversationSpeakerName_owner_n728 = hxc_l_hudView3_hcc36e66fd261;
                  if (hxc_string_retain(hxc_l_tmp_record_field_conversationSpeakerName_owner_n728) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_record_field_conversationSpeakerName_owned_load_result_n2542 = hxc_l_tmp_record_field_conversationSpeakerName_owner_n728;
                  hxc_string hxc_l_tmp_record_field_conversationPortraitAsset_owner_n729 = hxc_l_hudView4;
                  if (hxc_string_retain(hxc_l_tmp_record_field_conversationPortraitAsset_owner_n729) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_record_field_conversationPortraitAsset_owned_load_result_n2544 = hxc_l_tmp_record_field_conversationPortraitAsset_owner_n729;
                  int32_t hxc_l_tmp_load_result_n2545 = hxc_l_hudView5;
                  enum hxc_caxecraft_app_InteractionPrompt hxc_l_tmp_load_result_n2546 = hxc_l_availableInteractionPrompt;
                  hxc_string hxc_l_tmp_record_field_companionNotice_owner_n730 = hxc_l_hudView6;
                  if (hxc_string_retain(hxc_l_tmp_record_field_companionNotice_owner_n730) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_record_field_companionNotice_owned_load_result_n2548 = hxc_l_tmp_record_field_companionNotice_owner_n730;
                  enum hxc_caxecraft_app_EnemyAlert hxc_l_tmp_load_result_n2549 = hxc_l_hudView7;
                  hxc_string hxc_l_tmp_record_field_levelTitle_owner_n731 = hxc_l_hudView8;
                  if (hxc_string_retain(hxc_l_tmp_record_field_levelTitle_owner_n731) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_record_field_levelTitle_owned_load_result_n2551 = hxc_l_tmp_record_field_levelTitle_owner_n731;
                  hxc_string hxc_l_tmp_record_field_objectiveTitle_owner_n732 = hxc_l_hudView9;
                  if (hxc_string_retain(hxc_l_tmp_record_field_objectiveTitle_owner_n732) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_record_field_objectiveTitle_owned_load_result_n2553 = hxc_l_tmp_record_field_objectiveTitle_owner_n732;
                  hxc_string hxc_l_tmp_record_field_journalTitle_owner_n733 = hxc_l_tmp_managed_flow_owner_n716;
                  if (hxc_string_retain(hxc_l_tmp_record_field_journalTitle_owner_n733) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_record_field_journalTitle_owned_load_result_n2555 = hxc_l_tmp_record_field_journalTitle_owner_n733;
                  hxc_string hxc_l_tmp_record_field_journalBody_owner_n734 = hxc_l_tmp_managed_flow_owner_n722;
                  if (hxc_string_retain(hxc_l_tmp_record_field_journalBody_owner_n734) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_record_field_journalBody_owned_load_result_n2557 = hxc_l_tmp_record_field_journalBody_owner_n734;
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2558 = hxc_l_levelView_h16c29e5b8478;
                  hxc_l_gc_roots[705] = (const void *)hxc_l_tmp_load_result_n2558;
                  if (hxc_l_tmp_load_result_n2558 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2559 = (*hxc_l_tmp_load_result_n2558).hxc_levelPresentation;
                  hxc_l_gc_roots[706] = (const void *)hxc_l_tmp_class_field_load_result_n2559;
                  hxc_l_gc_roots[707] = (const void *)(struct hxc_caxecraft_app_HudView){ .hxc_activeDialogue = hxc_l_tmp_record_field_activeDialogue_owned_load_result_n2538, .hxc_character = hxc_l_tmp_load_result_n2524, .hxc_companionNotice = hxc_l_tmp_record_field_companionNotice_owned_load_result_n2548, .hxc_conversation = hxc_l_tmp_load_result_n2536, .hxc_conversationPortraitAsset = hxc_l_tmp_record_field_conversationPortraitAsset_owned_load_result_n2544, .hxc_conversationPortraitCell = hxc_l_tmp_load_result_n2545, .hxc_conversationSpeaker = hxc_l_tmp_record_field_conversationSpeaker_owned_load_result_n2540, .hxc_conversationSpeakerName = hxc_l_tmp_record_field_conversationSpeakerName_owned_load_result_n2542, .hxc_debugMetricsVisible = hxc_l_tmp_load_result_n2518, .hxc_enemyAlert = hxc_l_tmp_load_result_n2549, .hxc_feedback = hxc_l_tmp_record_field_feedback_owned_load_result_n2526, .hxc_hit = hxc_l_tmp_load_result_n2531, .hxc_interactionPrompt = hxc_l_tmp_load_result_n2546, .hxc_inventory = hxc_l_tmp_record_field_inventory_owned_load_result_n2535, .hxc_journalBody = hxc_l_tmp_record_field_journalBody_owned_load_result_n2557, .hxc_journalTitle = hxc_l_tmp_record_field_journalTitle_owned_load_result_n2555, .hxc_levelTitle = hxc_l_tmp_record_field_levelTitle_owned_load_result_n2551, .hxc_locale = hxc_l_tmp_load_result_n2533, .hxc_metrics = (struct hxc_caxecraft_app_HudMetricsView){ .hxc_completedTicks = hxc_l_tmp_load_result_n2522, .hxc_drawCalls = hxc_l_tmp_load_result_n2520, .hxc_renderedFrames = hxc_l_tmp_load_result_n2521, .hxc_visibleBlocks = hxc_l_tmp_load_result_n2519 }, .hxc_mode = hxc_l_tmp_load_result_n2532, .hxc_objectiveTitle = hxc_l_tmp_record_field_objectiveTitle_owned_load_result_n2553, .hxc_paused = hxc_l_tmp_load_result_n2527, .hxc_pointerCaptured = hxc_l_tmp_load_result_n2529, .hxc_presentation = hxc_l_tmp_class_field_load_result_n2559, .hxc_promptDevice = hxc_l_tmp_load_result_n2530, .hxc_soundStatus = hxc_l_tmp_load_result_n2528 }.hxc_presentation;
                  hxc_l_hudView_hb8d2a3307c8d = (struct hxc_caxecraft_app_HudView){ .hxc_activeDialogue = hxc_l_tmp_record_field_activeDialogue_owned_load_result_n2538, .hxc_character = hxc_l_tmp_load_result_n2524, .hxc_companionNotice = hxc_l_tmp_record_field_companionNotice_owned_load_result_n2548, .hxc_conversation = hxc_l_tmp_load_result_n2536, .hxc_conversationPortraitAsset = hxc_l_tmp_record_field_conversationPortraitAsset_owned_load_result_n2544, .hxc_conversationPortraitCell = hxc_l_tmp_load_result_n2545, .hxc_conversationSpeaker = hxc_l_tmp_record_field_conversationSpeaker_owned_load_result_n2540, .hxc_conversationSpeakerName = hxc_l_tmp_record_field_conversationSpeakerName_owned_load_result_n2542, .hxc_debugMetricsVisible = hxc_l_tmp_load_result_n2518, .hxc_enemyAlert = hxc_l_tmp_load_result_n2549, .hxc_feedback = hxc_l_tmp_record_field_feedback_owned_load_result_n2526, .hxc_hit = hxc_l_tmp_load_result_n2531, .hxc_interactionPrompt = hxc_l_tmp_load_result_n2546, .hxc_inventory = hxc_l_tmp_record_field_inventory_owned_load_result_n2535, .hxc_journalBody = hxc_l_tmp_record_field_journalBody_owned_load_result_n2557, .hxc_journalTitle = hxc_l_tmp_record_field_journalTitle_owned_load_result_n2555, .hxc_levelTitle = hxc_l_tmp_record_field_levelTitle_owned_load_result_n2551, .hxc_locale = hxc_l_tmp_load_result_n2533, .hxc_metrics = (struct hxc_caxecraft_app_HudMetricsView){ .hxc_completedTicks = hxc_l_tmp_load_result_n2522, .hxc_drawCalls = hxc_l_tmp_load_result_n2520, .hxc_renderedFrames = hxc_l_tmp_load_result_n2521, .hxc_visibleBlocks = hxc_l_tmp_load_result_n2519 }, .hxc_mode = hxc_l_tmp_load_result_n2532, .hxc_objectiveTitle = hxc_l_tmp_record_field_objectiveTitle_owned_load_result_n2553, .hxc_paused = hxc_l_tmp_load_result_n2527, .hxc_pointerCaptured = hxc_l_tmp_load_result_n2529, .hxc_presentation = hxc_l_tmp_class_field_load_result_n2559, .hxc_promptDevice = hxc_l_tmp_load_result_n2530, .hxc_soundStatus = hxc_l_tmp_load_result_n2528 };
                  struct hxc_caxecraft_app_HudView hxc_l_tmp_load_result_n2561 = hxc_l_hudView_hb8d2a3307c8d;
                  hxc_l_gc_roots[708] = (const void *)hxc_l_tmp_load_result_n2561.hxc_presentation;
                  struct hxc_caxecraft_app_HudResources hxc_l_tmp_load_result_n2562 = hxc_l_hudResources;
                  struct hxc_caxecraft_app_RuntimeTextureAtlasCatalog *hxc_l_tmp_load_result_n2563 = hxc_l_runtimeTextures;
                  hxc_l_gc_roots[709] = (const void *)hxc_l_tmp_load_result_n2563;
                  struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n2564 = hxc_l_contentRegistry;
                  hxc_l_gc_roots[710] = (const void *)hxc_l_tmp_load_result_n2564;
                  hxc_l_gc_roots[711] = (const void *)hxc_l_uiCatalog;
                  hxc_caxecraft_app_CaxecraftApp_drawHud(hxc_l_tmp_load_result_n2561, hxc_l_tmp_load_result_n2562, hxc_l_tmp_load_result_n2563, hxc_l_tmp_load_result_n2564, hxc_l_uiCatalog);
                  hxc_record_e29f8b5f_destroy(&hxc_l_hudView_hb8d2a3307c8d);
                  if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n722) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n716) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  if (hxc_string_release(&hxc_l_hudView9) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n709) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  if (hxc_string_release(&hxc_l_hudView8) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n705) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  if (hxc_string_release(&hxc_l_hudView6) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  if (hxc_string_release(&hxc_l_hudView4) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  if (hxc_string_release(&hxc_l_hudView3_hcc36e66fd261) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n698) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_record_7e170af0_destroy(&hxc_l_hudView1);
                  hxc_optional_6514a383_destroy(&hxc_l_tmp_optional_null_equality_owner_n688);
                  if (hxc_string_release(&hxc_l_conversationSpeaker) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                }
              }
            }
          }
        }
        EndDrawing();
        if (hxc_l_screen != hxc_caxecraft_app_AppScreen_EditorTestPlay)
        {
          bool hxc_l_tmp_load_result_n2568 = hxc_l_levelFault;
          bool hxc_l_tmp_short_circuit_result_n735 = hxc_l_tmp_load_result_n2568;
          if (hxc_l_tmp_load_result_n2568)
          {
            bool hxc_l_tmp_call_result_n2570 = hxc_caxecraft_app_AppScreen_levelFaultClosesGame(hxc_l_screen);
            hxc_l_tmp_short_circuit_result_n735 = hxc_l_tmp_call_result_n2570;
          }
          if (hxc_l_tmp_short_circuit_result_n735)
          {
            hxc_l_quit = true;
          }
          hxc_l_levelFault = false;
        }
        hxc_l_gc_roots[712] = hxc_l_myWorldsActionForFrame.hxc_tag == hxc_caxecraft_app_MyWorldsAction_EditWorld ? (const void *)hxc_l_myWorldsActionForFrame.hxc_payload.hxc_EditWorld.hxc_editor : NULL;
        switch (hxc_l_myWorldsActionForFrame.hxc_tag) {
          case hxc_caxecraft_app_MyWorldsAction_StayInMyWorlds:
            {
              break;
            }
          case hxc_caxecraft_app_MyWorldsAction_LeaveMyWorlds:
            {
              struct hxc_caxecraft_audio_GameAudio *hxc_l_tmp_load_result_n2573 = hxc_l_audio;
              hxc_l_gc_roots[713] = (const void *)hxc_l_tmp_load_result_n2573;
              if (hxc_l_tmp_load_result_n2573 == NULL)
              {
                abort();
              }
              hxc_caxecraft_audio_GameAudio_play(hxc_l_tmp_load_result_n2573, (hxc_string){ (const uint8_t *)"menu", 4, true, NULL });
              enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n2575 = hxc_caxecraft_app_AppScreen_closeMyWorlds(hxc_l_screen);
              hxc_l_screen = hxc_l_tmp_call_result_n2575;
              break;
            }
          case hxc_caxecraft_app_MyWorldsAction_EditWorld:
            {
              hxc_l_gc_roots[714] = hxc_l_myWorldsActionForFrame.hxc_tag == hxc_caxecraft_app_MyWorldsAction_EditWorld ? (const void *)hxc_l_myWorldsActionForFrame.hxc_payload.hxc_EditWorld.hxc_editor : NULL;
              if (hxc_l_myWorldsActionForFrame.hxc_tag != hxc_caxecraft_app_MyWorldsAction_EditWorld)
              {
                abort();
              }
              struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_enum_payload_project_n2577 = hxc_l_myWorldsActionForFrame.hxc_payload.hxc_EditWorld.hxc_editor;
              hxc_l_gc_roots[715] = (const void *)hxc_l_tmp_enum_payload_project_n2577;
              struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_editor = hxc_l_tmp_enum_payload_project_n2577;
              struct hxc_caxecraft_audio_GameAudio *hxc_l_tmp_load_result_n2578 = hxc_l_audio;
              hxc_l_gc_roots[716] = (const void *)hxc_l_tmp_load_result_n2578;
              if (hxc_l_tmp_load_result_n2578 == NULL)
              {
                abort();
              }
              hxc_caxecraft_audio_GameAudio_play(hxc_l_tmp_load_result_n2578, (hxc_string){ (const uint8_t *)"menu", 4, true, NULL });
              hxc_l_gc_roots[717] = (const void *)hxc_l_editor;
              hxc_l_editorScreen = hxc_l_editor;
              enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n2581 = hxc_caxecraft_app_AppScreen_openEditor(hxc_l_screen);
              hxc_l_screen = hxc_l_tmp_call_result_n2581;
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
              struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n2583 = hxc_l_editorScreen;
              hxc_l_gc_roots[718] = (const void *)hxc_l_tmp_load_result_n2583;
              hxc_l_gc_roots[719] = (const void *)NULL;
              bool hxc_l_tmp_short_circuit_result_n737 = hxc_l_tmp_load_result_n2583 != NULL;
              if (hxc_l_tmp_load_result_n2583 != NULL)
              {
                hxc_l_gc_roots[733] = (const void *)hxc_l_editorScreen;
                bool hxc_l_tmp_class_field_load_result_n2585 = (*hxc_l_editorScreen).hxc_leavingClosesGame;
                hxc_l_tmp_short_circuit_result_n737 = hxc_l_tmp_class_field_load_result_n2585;
              }
              if (hxc_l_tmp_short_circuit_result_n737)
              {
                hxc_l_quit = true;
              }
              struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n2587 = hxc_l_editorScreen;
              hxc_l_gc_roots[734] = (const void *)hxc_l_tmp_load_result_n2587;
              hxc_l_gc_roots[735] = (const void *)NULL;
              int32_t hxc_l_tmp_conditional_result_n739 = 0;
              if (hxc_l_tmp_load_result_n2587 == NULL)
              {
                hxc_l_tmp_conditional_result_n739 = 0;
              }
              else
              {
                struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n2588 = hxc_l_editorScreen;
                hxc_l_gc_roots[736] = (const void *)hxc_l_tmp_load_result_n2588;
                if (hxc_l_tmp_load_result_n2588 == NULL)
                {
                  abort();
                }
                int32_t hxc_l_tmp_class_field_load_result_n2589 = (*hxc_l_tmp_load_result_n2588).hxc_movedNumber;
                hxc_l_tmp_conditional_result_n739 = hxc_l_tmp_class_field_load_result_n2589;
              }
              int32_t hxc_l_movedTo = hxc_l_tmp_conditional_result_n739;
              hxc_l_gc_roots[737] = (const void *)NULL;
              hxc_l_editorScreen = NULL;
              enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n2592 = hxc_caxecraft_app_AppScreen_closeEditor(hxc_l_screen);
              hxc_l_screen = hxc_l_tmp_call_result_n2592;
              struct hxc_caxecraft_app_MyWorldsScreen *hxc_l_tmp_load_result_n2593 = hxc_l_myWorlds;
              hxc_l_gc_roots[738] = (const void *)hxc_l_tmp_load_result_n2593;
              if (hxc_l_tmp_load_result_n2593 == NULL)
              {
                abort();
              }
              hxc_caxecraft_app_MyWorldsScreen_enter(hxc_l_tmp_load_result_n2593, hxc_l_locale);
              if (hxc_l_movedTo > 0)
              {
                struct hxc_caxecraft_app_MyWorldsScreen *hxc_l_tmp_load_result_n2596 = hxc_l_myWorlds;
                hxc_l_gc_roots[739] = (const void *)hxc_l_tmp_load_result_n2596;
                if (hxc_l_tmp_load_result_n2596 == NULL)
                {
                  abort();
                }
                int32_t hxc_l_tmp_load_result_n2597 = hxc_l_locale;
                hxc_caxecraft_app_MyWorldsScreen_tellNewNumber(hxc_l_tmp_load_result_n2596, hxc_l_tmp_load_result_n2597, hxc_l_movedTo);
              }
              break;
            }
          case hxc_caxecraft_app_EditorScreenAction_StartTestPlay:
            {
              if (hxc_l_editorActionForFrame.hxc_tag != hxc_caxecraft_app_EditorScreenAction_StartTestPlay)
              {
                abort();
              }
              struct hxc_bytes_ref *hxc_l_tmp_enum_payload_project_n2600 = hxc_l_editorActionForFrame.hxc_payload.hxc_StartTestPlay.hxc_canonical;
              hxc_l_canonical = hxc_l_tmp_enum_payload_project_n2600;
              if (hxc_bytes_ref_retain(hxc_l_canonical) != HXC_STATUS_OK)
              {
                abort();
              }
              struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_load_result_n2601 = hxc_l_activeLevel;
              hxc_l_gc_roots[720] = (const void *)hxc_l_tmp_load_result_n2601;
              if (hxc_l_tmp_load_result_n2601 == NULL)
              {
                abort();
              }
              struct hxc_caxecraft_content_ActiveContent *hxc_l_tmp_class_field_load_result_n2602 = (*hxc_l_tmp_load_result_n2601).hxc_content;
              hxc_l_gc_roots[721] = (const void *)hxc_l_tmp_class_field_load_result_n2602;
              if (hxc_l_tmp_class_field_load_result_n2602 == NULL)
              {
                abort();
              }
              struct hxc_caxecraft_content_LoadedContentGeneration *hxc_l_tmp_class_field_load_result_n2603 = (*hxc_l_tmp_class_field_load_result_n2602).hxc_active;
              hxc_l_gc_roots[722] = (const void *)hxc_l_tmp_class_field_load_result_n2603;
              if (hxc_l_tmp_class_field_load_result_n2603 == NULL)
              {
                abort();
              }
              struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_class_field_load_result_n2604 = (*hxc_l_tmp_class_field_load_result_n2603).hxc_ownedSession;
              hxc_l_gc_roots[723] = (const void *)hxc_l_tmp_class_field_load_result_n2604;
              if (hxc_l_tmp_class_field_load_result_n2604 == NULL)
              {
                abort();
              }
              struct hxc_caxecraft_domain_GameView hxc_l_tmp_instance_call_result_n2605 = hxc_caxecraft_domain_GameSession_view(hxc_l_tmp_class_field_load_result_n2604);
              hxc_l_tmp_record_field_localPlayer_receiver_owner_n742 = hxc_l_tmp_instance_call_result_n2605;
              struct hxc_caxecraft_domain_Character hxc_l_ordinaryPlayer = hxc_l_tmp_record_field_localPlayer_receiver_owner_n742.hxc_localPlayer;
              struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n2608 = hxc_l_contentRegistry;
              hxc_l_gc_roots[724] = (const void *)hxc_l_tmp_load_result_n2608;
              if (hxc_l_tmp_load_result_n2608 == NULL)
              {
                abort();
              }
              struct hxc_compiler_interface_dispatch_caxecraft_scenario_ScenarioContentRegistry_value hxc_l_tmp_interface_value_n2609 = (struct hxc_compiler_interface_dispatch_caxecraft_scenario_ScenarioContentRegistry_value){ .object = hxc_l_tmp_load_result_n2608, .table = &hxc_itable_compiler_interface_dispatch_caxecraft_content_RuntimeContentRegistry_itable_layout_caxecraf_hb3f384641e1a61bf };
              hxc_l_gc_roots[725] = (const void *)hxc_l_tmp_interface_value_n2609.object;
              hxc_l_gc_roots[726] = (const void *)hxc_l_contentRegistry;
              struct hxc_compiler_interface_dispatch_caxecraft_content_LevelContentResolver_value hxc_l_tmp_interface_value_n2611 = (struct hxc_compiler_interface_dispatch_caxecraft_content_LevelContentResolver_value){ .object = hxc_l_contentRegistry, .table = &hxc_itable_compiler_interface_dispatch_caxecraft_content_RuntimeContentRegistry_itable_layout_caxecraf_h82ca4f24ca7a7b5a };
              hxc_l_gc_roots[727] = (const void *)hxc_l_tmp_interface_value_n2611.object;
              struct hxc_caxecraft_content_ContentGenerationSequence *hxc_l_tmp_load_result_n2612 = hxc_l_generationSequence;
              hxc_l_gc_roots[728] = (const void *)hxc_l_tmp_load_result_n2612;
              struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_managed_class_result_n2613 = NULL;
              if (hxc_gc_allocate(&hxc_program_gc, &hxc_caxecraft_app_EditorTestPlayRuntime_descriptor, (void **)&hxc_l_tmp_managed_class_result_n2613) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_l_gc_roots[729] = (const void *)hxc_l_tmp_managed_class_result_n2613;
              hxc_compiler_constructor_caxecraft_app_EditorTestPlayRuntime(hxc_l_tmp_managed_class_result_n2613, hxc_l_tmp_interface_value_n2609, hxc_l_tmp_interface_value_n2611, hxc_l_tmp_load_result_n2612);
              hxc_l_gc_roots[730] = (const void *)hxc_l_tmp_managed_class_result_n2613;
              struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_proposedRuntime = hxc_l_tmp_managed_class_result_n2613;
              struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_load_result_n2614 = hxc_l_proposedRuntime;
              hxc_l_gc_roots[731] = (const void *)hxc_l_tmp_load_result_n2614;
              if (hxc_l_tmp_load_result_n2614 == NULL)
              {
                abort();
              }
              struct hxc_bytes_ref *hxc_l_tmp_record_field_canonical_owner_n744 = hxc_l_canonical;
              if (hxc_bytes_ref_retain(hxc_l_tmp_record_field_canonical_owner_n744) != HXC_STATUS_OK)
              {
                abort();
              }
              struct hxc_bytes_ref *hxc_l_tmp_record_field_canonical_owned_load_result_n2616 = hxc_l_tmp_record_field_canonical_owner_n744;
              int32_t hxc_l_tmp_record_field_load_result_n2617 = hxc_l_ordinaryPlayer.hxc_id;
              int32_t hxc_l_tmp_record_field_load_result_n2618 = hxc_l_ordinaryPlayer.hxc_vitals.hxc_health;
              struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n2619 = hxc_l_contentRegistry;
              hxc_l_gc_roots[732] = (const void *)hxc_l_tmp_load_result_n2619;
              if (hxc_l_tmp_load_result_n2619 == NULL)
              {
                abort();
              }
              struct hxc_caxecraft_domain_AquaticProfile hxc_l_tmp_instance_call_result_n2620 = hxc_caxecraft_content_RuntimeContentRegistry_defaultAquaticProfile(hxc_l_tmp_load_result_n2619);
              hxc_l_tmp_instance_call_argument_0_owner_n745 = (struct hxc_caxecraft_app_EditorTestPlayRequest){ .hxc_canonical = hxc_l_tmp_record_field_canonical_owned_load_result_n2616, .hxc_playerOptions = (struct hxc_caxecraft_content_LevelPlayerOptions){ .hxc_aquaticProfile = hxc_l_tmp_instance_call_result_n2620, .hxc_entityId = hxc_l_tmp_record_field_load_result_n2617, .hxc_initialHealth = hxc_l_tmp_record_field_load_result_n2618 } };
              struct hxc_caxecraft_app_EditorTestPlayStartResult hxc_l_tmp_instance_call_result_n2624 = hxc_caxecraft_app_EditorTestPlayRuntime_start(hxc_l_tmp_load_result_n2614, hxc_l_tmp_instance_call_argument_0_owner_n745);
              hxc_l_tmp_enum_switch_subject_owner_n746 = hxc_l_tmp_instance_call_result_n2624;
              switch (hxc_l_tmp_enum_switch_subject_owner_n746.hxc_tag) {
                case hxc_caxecraft_app_EditorTestPlayStartResult_EditorTestPlayStarted:
                  {
                    struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_load_result_n2626 = hxc_l_proposedRuntime;
                    hxc_l_gc_roots[740] = (const void *)hxc_l_tmp_load_result_n2626;
                    if (hxc_l_tmp_load_result_n2626 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_class_field_load_result_n2627 = (*hxc_l_tmp_load_result_n2626).hxc_active;
                    hxc_l_gc_roots[741] = (const void *)hxc_l_tmp_class_field_load_result_n2627;
                    struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_testOwner = hxc_l_tmp_class_field_load_result_n2627;
                    hxc_l_gc_roots[742] = (const void *)hxc_l_testOwner;
                    hxc_l_gc_roots[743] = (const void *)NULL;
                    if (hxc_l_testOwner == NULL)
                    {
                      struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n2629 = hxc_l_editorScreen;
                      hxc_l_gc_roots[746] = (const void *)hxc_l_tmp_load_result_n2629;
                      hxc_l_tmp_static_call_argument_2_owner_n748 = (struct hxc_optional_caxecraft_scenario_FlowFailure){ .hxc_has_value = false };
                      hxc_caxecraft_app_CaxecraftApp_finishEditorScreenTest(hxc_l_tmp_load_result_n2629, false, hxc_l_tmp_static_call_argument_2_owner_n748, false);
                      hxc_optional_6514a383_destroy(&hxc_l_tmp_static_call_argument_2_owner_n748);
                    }
                    else
                    {
                      struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_load_result_n2631 = hxc_l_testOwner;
                      hxc_l_gc_roots[747] = (const void *)hxc_l_tmp_load_result_n2631;
                      if (hxc_l_tmp_load_result_n2631 == NULL)
                      {
                        abort();
                      }
                      struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_class_field_load_result_n2632 = (*hxc_l_tmp_load_result_n2631).hxc_activeView;
                      hxc_l_gc_roots[748] = (const void *)hxc_l_tmp_class_field_load_result_n2632;
                      struct hxc_caxecraft_app_PlayableLevelView *hxc_l_testLevel_h438f01dd0699 = hxc_l_tmp_class_field_load_result_n2632;
                      hxc_l_gc_roots[749] = (const void *)hxc_l_testOwner;
                      struct hxc_caxecraft_content_ActiveContent *hxc_l_tmp_class_field_load_result_n2634 = (*hxc_l_testOwner).hxc_content;
                      hxc_l_gc_roots[750] = (const void *)hxc_l_tmp_class_field_load_result_n2634;
                      if (hxc_l_tmp_class_field_load_result_n2634 == NULL)
                      {
                        abort();
                      }
                      struct hxc_caxecraft_content_LoadedContentGeneration *hxc_l_tmp_class_field_load_result_n2635 = (*hxc_l_tmp_class_field_load_result_n2634).hxc_active;
                      hxc_l_gc_roots[751] = (const void *)hxc_l_tmp_class_field_load_result_n2635;
                      if (hxc_l_tmp_class_field_load_result_n2635 == NULL)
                      {
                        abort();
                      }
                      struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_class_field_load_result_n2636 = (*hxc_l_tmp_class_field_load_result_n2635).hxc_ownedSession;
                      hxc_l_gc_roots[752] = (const void *)hxc_l_tmp_class_field_load_result_n2636;
                      struct hxc_caxecraft_domain_GameSession *hxc_l_testSession = hxc_l_tmp_class_field_load_result_n2636;
                      struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n2637 = hxc_l_testSession;
                      hxc_l_gc_roots[753] = (const void *)hxc_l_tmp_load_result_n2637;
                      if (hxc_l_tmp_load_result_n2637 == NULL)
                      {
                        abort();
                      }
                      struct hxc_caxecraft_domain_GameView hxc_l_tmp_instance_call_result_n2638 = hxc_caxecraft_domain_GameSession_view(hxc_l_tmp_load_result_n2637);
                      hxc_l_testView = hxc_l_tmp_instance_call_result_n2638;
                      hxc_l_gc_roots[754] = (const void *)hxc_l_testSession;
                      struct hxc_array_ref *hxc_l_tmp_instance_call_result_n2640 = hxc_caxecraft_domain_GameSession_actorControllerStateSnapshots(hxc_l_testSession);
                      hxc_l_testPhases = hxc_l_tmp_instance_call_result_n2640;
                      struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n2641 = hxc_l_testSession;
                      hxc_l_gc_roots[755] = (const void *)hxc_l_tmp_load_result_n2641;
                      struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2642 = hxc_l_testLevel_h438f01dd0699;
                      hxc_l_gc_roots[756] = (const void *)hxc_l_tmp_load_result_n2642;
                      struct hxc_array_ref *hxc_l_tmp_call_result_n2644 = hxc_caxecraft_app_EnemyRoster_observeEnemies(hxc_l_tmp_load_result_n2641, hxc_l_tmp_load_result_n2642, hxc_l_testPhases);
                      hxc_l_testEnemies = hxc_l_tmp_call_result_n2644;
                      bool hxc_l_tmp_record_field_load_result_n2645 = hxc_l_testView.hxc_valid;
                      bool hxc_l_tmp_short_circuit_result_n754 = !hxc_l_tmp_record_field_load_result_n2645;
                      if (!!hxc_l_tmp_record_field_load_result_n2645)
                      {
                        bool hxc_l_tmp_array_reference_equality_result_n755 = hxc_l_testEnemies == NULL;
                        hxc_l_tmp_short_circuit_result_n754 = hxc_l_tmp_array_reference_equality_result_n755;
                      }
                      bool hxc_l_tmp_short_circuit_load_result_n2648 = hxc_l_tmp_short_circuit_result_n754;
                      bool hxc_l_tmp_short_circuit_result_n756 = hxc_l_tmp_short_circuit_load_result_n2648;
                      if (!hxc_l_tmp_short_circuit_load_result_n2648)
                      {
                        struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n2649 = hxc_l_testSession;
                        hxc_l_gc_roots[757] = (const void *)hxc_l_tmp_load_result_n2649;
                        struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2650 = hxc_l_testLevel_h438f01dd0699;
                        hxc_l_gc_roots[758] = (const void *)hxc_l_tmp_load_result_n2650;
                        bool hxc_l_tmp_call_result_n2652 = hxc_caxecraft_app_CaxecraftApp_dialogueActorsAreValid(hxc_l_tmp_load_result_n2649, hxc_l_tmp_load_result_n2650, hxc_l_testPhases);
                        hxc_l_tmp_short_circuit_result_n756 = !hxc_l_tmp_call_result_n2652;
                      }
                      if (hxc_l_tmp_short_circuit_result_n756)
                      {
                        struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_load_result_n2654 = hxc_l_proposedRuntime;
                        hxc_l_gc_roots[759] = (const void *)hxc_l_tmp_load_result_n2654;
                        if (hxc_l_tmp_load_result_n2654 == NULL)
                        {
                          abort();
                        }
                        hxc_caxecraft_app_EditorTestPlayRuntime_stop(hxc_l_tmp_load_result_n2654);
                        struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n2655 = hxc_l_editorScreen;
                        hxc_l_gc_roots[760] = (const void *)hxc_l_tmp_load_result_n2655;
                        hxc_l_tmp_static_call_argument_2_owner_n757 = (struct hxc_optional_caxecraft_scenario_FlowFailure){ .hxc_has_value = false };
                        hxc_caxecraft_app_CaxecraftApp_finishEditorScreenTest(hxc_l_tmp_load_result_n2655, false, hxc_l_tmp_static_call_argument_2_owner_n757, false);
                        hxc_optional_6514a383_destroy(&hxc_l_tmp_static_call_argument_2_owner_n757);
                      }
                      else
                      {
                        struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n2657 = hxc_l_editorScreen;
                        hxc_l_gc_roots[761] = (const void *)hxc_l_tmp_load_result_n2657;
                        hxc_l_gc_roots[762] = (const void *)NULL;
                        bool hxc_l_tmp_short_circuit_result_n758 = hxc_l_tmp_load_result_n2657 == NULL;
                        if (!(hxc_l_tmp_load_result_n2657 == NULL))
                        {
                          struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n2658 = hxc_l_editorScreen;
                          hxc_l_gc_roots[763] = (const void *)hxc_l_tmp_load_result_n2658;
                          if (hxc_l_tmp_load_result_n2658 == NULL)
                          {
                            abort();
                          }
                          bool hxc_l_tmp_instance_call_result_n2659 = hxc_caxecraft_app_CaxecraftEditorScreen_beginTestPlay(hxc_l_tmp_load_result_n2658);
                          hxc_l_tmp_short_circuit_result_n758 = !hxc_l_tmp_instance_call_result_n2659;
                        }
                        if (hxc_l_tmp_short_circuit_result_n758)
                        {
                          struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_load_result_n2661 = hxc_l_proposedRuntime;
                          hxc_l_gc_roots[764] = (const void *)hxc_l_tmp_load_result_n2661;
                          if (hxc_l_tmp_load_result_n2661 == NULL)
                          {
                            abort();
                          }
                          hxc_caxecraft_app_EditorTestPlayRuntime_stop(hxc_l_tmp_load_result_n2661);
                          struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n2662 = hxc_l_editorScreen;
                          hxc_l_gc_roots[765] = (const void *)hxc_l_tmp_load_result_n2662;
                          hxc_l_tmp_static_call_argument_2_owner_n759 = (struct hxc_optional_caxecraft_scenario_FlowFailure){ .hxc_has_value = false };
                          hxc_caxecraft_app_CaxecraftApp_finishEditorScreenTest(hxc_l_tmp_load_result_n2662, false, hxc_l_tmp_static_call_argument_2_owner_n759, false);
                          hxc_optional_6514a383_destroy(&hxc_l_tmp_static_call_argument_2_owner_n759);
                        }
                        else
                        {
                          struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_field_inventory_owner_n761 = hxc_l_inventory;
                          if (hxc_record_87f21908_retain(&hxc_l_tmp_record_field_inventory_owner_n761) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_field_inventory_owned_load_result_n2665 = hxc_l_tmp_record_field_inventory_owner_n761;
                          struct hxc_optional_caxecraft_app_ConversationState hxc_l_tmp_load_result_n2666 = hxc_l_conversation;
                          hxc_string hxc_l_tmp_record_field_activeDialogue_owner_n762 = hxc_l_activeDialogue;
                          if (hxc_string_retain(hxc_l_tmp_record_field_activeDialogue_owner_n762) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_record_field_activeDialogue_owned_load_result_n2668 = hxc_l_tmp_record_field_activeDialogue_owner_n762;
                          hxc_string hxc_l_tmp_record_field_latestJournalId_owner_n763 = hxc_l_latestJournalId;
                          if (hxc_string_retain(hxc_l_tmp_record_field_latestJournalId_owner_n763) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_record_field_latestJournalId_owned_load_result_n2670 = hxc_l_tmp_record_field_latestJournalId_owner_n763;
                          hxc_string hxc_l_tmp_record_field_currentObjectiveId_owner_n764 = hxc_l_currentObjectiveId;
                          if (hxc_string_retain(hxc_l_tmp_record_field_currentObjectiveId_owner_n764) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_record_field_currentObjectiveId_owned_load_result_n2672 = hxc_l_tmp_record_field_currentObjectiveId_owner_n764;
                          enum hxc_caxecraft_app_InteractionPrompt hxc_l_tmp_load_result_n2673 = hxc_l_availableInteractionPrompt;
                          struct hxc_array_ref *hxc_l_tmp_record_field_enemies_owner_n765 = hxc_l_enemies;
                          if (hxc_array_ref_retain(hxc_l_tmp_record_field_enemies_owner_n765) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          struct hxc_array_ref *hxc_l_tmp_record_field_enemies_owned_load_result_n2675 = hxc_l_tmp_record_field_enemies_owner_n765;
                          struct hxc_caxecraft_gameplay_SwordCombatState hxc_l_tmp_load_result_n2676 = hxc_l_swordCombat;
                          struct hxc_array_ref *hxc_l_tmp_record_field_itemDrops_owner_n766 = hxc_l_itemDrops;
                          if (hxc_array_ref_retain(hxc_l_tmp_record_field_itemDrops_owner_n766) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          struct hxc_array_ref *hxc_l_tmp_record_field_itemDrops_owned_load_result_n2678 = hxc_l_tmp_record_field_itemDrops_owner_n766;
                          double hxc_l_tmp_load_result_n2679 = hxc_l_cameraWaterBlend;
                          enum hxc_caxecraft_domain_PlayerCameraMode hxc_l_tmp_load_result_n2680 = hxc_l_cameraMode;
                          double hxc_l_tmp_load_result_n2681 = hxc_l_lookX;
                          double hxc_l_tmp_load_result_n2682 = hxc_l_lookY;
                          double hxc_l_tmp_load_result_n2683 = hxc_l_lookZ;
                          double hxc_l_tmp_load_result_n2684 = hxc_l_accumulator;
                          struct hxc_caxecraft_app_MotionHistory hxc_l_tmp_load_result_n2685 = hxc_l_motionHistory;
                          bool hxc_l_tmp_load_result_n2686 = hxc_l_jumpQueued;
                          bool hxc_l_tmp_load_result_n2687 = hxc_l_swordQueued;
                          int32_t hxc_l_tmp_load_result_n2688 = hxc_l_placementBlockedFrames;
                          int32_t hxc_l_tmp_load_result_n2689 = hxc_l_strikeHitFrames;
                          int32_t hxc_l_tmp_load_result_n2690 = hxc_l_enemyDefeatedFrames;
                          int32_t hxc_l_tmp_load_result_n2691 = hxc_l_enemyAttackFrames;
                          int32_t hxc_l_tmp_load_result_n2692 = hxc_l_pickupFrames;
                          int32_t hxc_l_tmp_load_result_n2693 = hxc_l_pickupAmount;
                          int32_t hxc_l_tmp_load_result_n2694 = hxc_l_inventoryFullFrames;
                          int32_t hxc_l_tmp_load_result_n2695 = hxc_l_inventoryFullReason;
                          int32_t hxc_l_tmp_load_result_n2696 = hxc_l_recoveryFeedback;
                          int32_t hxc_l_tmp_load_result_n2697 = hxc_l_recoveryFeedbackFrames;
                          int32_t hxc_l_tmp_load_result_n2698 = hxc_l_aquaticEquipmentFrames;
                          struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n2699 = hxc_l_campaignLevel;
                          hxc_l_gc_roots[766] = (const void *)hxc_l_tmp_load_result_n2699;
                          struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n2700 = hxc_l_pendingCampaignLevel;
                          hxc_l_gc_roots[767] = (const void *)hxc_l_tmp_load_result_n2700;
                          struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_tmp_load_result_n2701 = hxc_l_pendingCampaignPortal;
                          hxc_l_gc_roots[768] = (const void *)hxc_l_tmp_load_result_n2701;
                          hxc_string hxc_l_tmp_record_field_pendingCampaignLabel_owner_n767 = hxc_l_pendingCampaignLabel;
                          if (hxc_string_retain(hxc_l_tmp_record_field_pendingCampaignLabel_owner_n767) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_record_field_pendingCampaignLabel_owned_load_result_n2703 = hxc_l_tmp_record_field_pendingCampaignLabel_owner_n767;
                          bool hxc_l_tmp_load_result_n2704 = hxc_l_loadingFramePresented;
                          hxc_string hxc_l_tmp_record_field_levelLabel_owner_n768 = hxc_l_levelLabel;
                          if (hxc_string_retain(hxc_l_tmp_record_field_levelLabel_owner_n768) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_record_field_levelLabel_owned_load_result_n2706 = hxc_l_tmp_record_field_levelLabel_owner_n768;
                          int32_t hxc_l_tmp_load_result_n2707 = hxc_l_selectedCampaignLevelIndex;
                          hxc_l_gc_roots[769] = (const void *)hxc_l_preparedPortal;
                          hxc_l_gc_roots[770] = (const void *)(struct hxc_caxecraft_app_CaxecraftApp_EditorTestPlayShellSnapshot){ .hxc_accumulator = hxc_l_tmp_load_result_n2684, .hxc_activeDialogue = hxc_l_tmp_record_field_activeDialogue_owned_load_result_n2668, .hxc_aquaticEquipmentFrames = hxc_l_tmp_load_result_n2698, .hxc_availableInteractionPrompt = hxc_l_tmp_load_result_n2673, .hxc_cameraMode = hxc_l_tmp_load_result_n2680, .hxc_cameraWaterBlend = hxc_l_tmp_load_result_n2679, .hxc_campaignLevel = hxc_l_tmp_load_result_n2699, .hxc_conversation = hxc_l_tmp_load_result_n2666, .hxc_currentObjectiveId = hxc_l_tmp_record_field_currentObjectiveId_owned_load_result_n2672, .hxc_enemies = hxc_l_tmp_record_field_enemies_owned_load_result_n2675, .hxc_enemyAttackFrames = hxc_l_tmp_load_result_n2691, .hxc_enemyDefeatedFrames = hxc_l_tmp_load_result_n2690, .hxc_inventory = hxc_l_tmp_record_field_inventory_owned_load_result_n2665, .hxc_inventoryFullFrames = hxc_l_tmp_load_result_n2694, .hxc_inventoryFullReason = hxc_l_tmp_load_result_n2695, .hxc_itemDrops = hxc_l_tmp_record_field_itemDrops_owned_load_result_n2678, .hxc_jumpQueued = hxc_l_tmp_load_result_n2686, .hxc_latestJournalId = hxc_l_tmp_record_field_latestJournalId_owned_load_result_n2670, .hxc_levelLabel = hxc_l_tmp_record_field_levelLabel_owned_load_result_n2706, .hxc_loadingFramePresented = hxc_l_tmp_load_result_n2704, .hxc_lookX = hxc_l_tmp_load_result_n2681, .hxc_lookY = hxc_l_tmp_load_result_n2682, .hxc_lookZ = hxc_l_tmp_load_result_n2683, .hxc_motionHistory = hxc_l_tmp_load_result_n2685, .hxc_pendingCampaignLabel = hxc_l_tmp_record_field_pendingCampaignLabel_owned_load_result_n2703, .hxc_pendingCampaignLevel = hxc_l_tmp_load_result_n2700, .hxc_pendingCampaignPortal = hxc_l_tmp_load_result_n2701, .hxc_pickupAmount = hxc_l_tmp_load_result_n2693, .hxc_pickupFrames = hxc_l_tmp_load_result_n2692, .hxc_placementBlockedFrames = hxc_l_tmp_load_result_n2688, .hxc_preparedPortal = hxc_l_preparedPortal, .hxc_recoveryFeedback = hxc_l_tmp_load_result_n2696, .hxc_recoveryFeedbackFrames = hxc_l_tmp_load_result_n2697, .hxc_selectedCampaignLevelIndex = hxc_l_tmp_load_result_n2707, .hxc_strikeHitFrames = hxc_l_tmp_load_result_n2689, .hxc_swordCombat = hxc_l_tmp_load_result_n2676, .hxc_swordQueued = hxc_l_tmp_load_result_n2687 }.hxc_campaignLevel;
                          hxc_l_gc_roots[771] = (const void *)(struct hxc_caxecraft_app_CaxecraftApp_EditorTestPlayShellSnapshot){ .hxc_accumulator = hxc_l_tmp_load_result_n2684, .hxc_activeDialogue = hxc_l_tmp_record_field_activeDialogue_owned_load_result_n2668, .hxc_aquaticEquipmentFrames = hxc_l_tmp_load_result_n2698, .hxc_availableInteractionPrompt = hxc_l_tmp_load_result_n2673, .hxc_cameraMode = hxc_l_tmp_load_result_n2680, .hxc_cameraWaterBlend = hxc_l_tmp_load_result_n2679, .hxc_campaignLevel = hxc_l_tmp_load_result_n2699, .hxc_conversation = hxc_l_tmp_load_result_n2666, .hxc_currentObjectiveId = hxc_l_tmp_record_field_currentObjectiveId_owned_load_result_n2672, .hxc_enemies = hxc_l_tmp_record_field_enemies_owned_load_result_n2675, .hxc_enemyAttackFrames = hxc_l_tmp_load_result_n2691, .hxc_enemyDefeatedFrames = hxc_l_tmp_load_result_n2690, .hxc_inventory = hxc_l_tmp_record_field_inventory_owned_load_result_n2665, .hxc_inventoryFullFrames = hxc_l_tmp_load_result_n2694, .hxc_inventoryFullReason = hxc_l_tmp_load_result_n2695, .hxc_itemDrops = hxc_l_tmp_record_field_itemDrops_owned_load_result_n2678, .hxc_jumpQueued = hxc_l_tmp_load_result_n2686, .hxc_latestJournalId = hxc_l_tmp_record_field_latestJournalId_owned_load_result_n2670, .hxc_levelLabel = hxc_l_tmp_record_field_levelLabel_owned_load_result_n2706, .hxc_loadingFramePresented = hxc_l_tmp_load_result_n2704, .hxc_lookX = hxc_l_tmp_load_result_n2681, .hxc_lookY = hxc_l_tmp_load_result_n2682, .hxc_lookZ = hxc_l_tmp_load_result_n2683, .hxc_motionHistory = hxc_l_tmp_load_result_n2685, .hxc_pendingCampaignLabel = hxc_l_tmp_record_field_pendingCampaignLabel_owned_load_result_n2703, .hxc_pendingCampaignLevel = hxc_l_tmp_load_result_n2700, .hxc_pendingCampaignPortal = hxc_l_tmp_load_result_n2701, .hxc_pickupAmount = hxc_l_tmp_load_result_n2693, .hxc_pickupFrames = hxc_l_tmp_load_result_n2692, .hxc_placementBlockedFrames = hxc_l_tmp_load_result_n2688, .hxc_preparedPortal = hxc_l_preparedPortal, .hxc_recoveryFeedback = hxc_l_tmp_load_result_n2696, .hxc_recoveryFeedbackFrames = hxc_l_tmp_load_result_n2697, .hxc_selectedCampaignLevelIndex = hxc_l_tmp_load_result_n2707, .hxc_strikeHitFrames = hxc_l_tmp_load_result_n2689, .hxc_swordCombat = hxc_l_tmp_load_result_n2676, .hxc_swordQueued = hxc_l_tmp_load_result_n2687 }.hxc_pendingCampaignLevel;
                          hxc_l_gc_roots[772] = (const void *)(struct hxc_caxecraft_app_CaxecraftApp_EditorTestPlayShellSnapshot){ .hxc_accumulator = hxc_l_tmp_load_result_n2684, .hxc_activeDialogue = hxc_l_tmp_record_field_activeDialogue_owned_load_result_n2668, .hxc_aquaticEquipmentFrames = hxc_l_tmp_load_result_n2698, .hxc_availableInteractionPrompt = hxc_l_tmp_load_result_n2673, .hxc_cameraMode = hxc_l_tmp_load_result_n2680, .hxc_cameraWaterBlend = hxc_l_tmp_load_result_n2679, .hxc_campaignLevel = hxc_l_tmp_load_result_n2699, .hxc_conversation = hxc_l_tmp_load_result_n2666, .hxc_currentObjectiveId = hxc_l_tmp_record_field_currentObjectiveId_owned_load_result_n2672, .hxc_enemies = hxc_l_tmp_record_field_enemies_owned_load_result_n2675, .hxc_enemyAttackFrames = hxc_l_tmp_load_result_n2691, .hxc_enemyDefeatedFrames = hxc_l_tmp_load_result_n2690, .hxc_inventory = hxc_l_tmp_record_field_inventory_owned_load_result_n2665, .hxc_inventoryFullFrames = hxc_l_tmp_load_result_n2694, .hxc_inventoryFullReason = hxc_l_tmp_load_result_n2695, .hxc_itemDrops = hxc_l_tmp_record_field_itemDrops_owned_load_result_n2678, .hxc_jumpQueued = hxc_l_tmp_load_result_n2686, .hxc_latestJournalId = hxc_l_tmp_record_field_latestJournalId_owned_load_result_n2670, .hxc_levelLabel = hxc_l_tmp_record_field_levelLabel_owned_load_result_n2706, .hxc_loadingFramePresented = hxc_l_tmp_load_result_n2704, .hxc_lookX = hxc_l_tmp_load_result_n2681, .hxc_lookY = hxc_l_tmp_load_result_n2682, .hxc_lookZ = hxc_l_tmp_load_result_n2683, .hxc_motionHistory = hxc_l_tmp_load_result_n2685, .hxc_pendingCampaignLabel = hxc_l_tmp_record_field_pendingCampaignLabel_owned_load_result_n2703, .hxc_pendingCampaignLevel = hxc_l_tmp_load_result_n2700, .hxc_pendingCampaignPortal = hxc_l_tmp_load_result_n2701, .hxc_pickupAmount = hxc_l_tmp_load_result_n2693, .hxc_pickupFrames = hxc_l_tmp_load_result_n2692, .hxc_placementBlockedFrames = hxc_l_tmp_load_result_n2688, .hxc_preparedPortal = hxc_l_preparedPortal, .hxc_recoveryFeedback = hxc_l_tmp_load_result_n2696, .hxc_recoveryFeedbackFrames = hxc_l_tmp_load_result_n2697, .hxc_selectedCampaignLevelIndex = hxc_l_tmp_load_result_n2707, .hxc_strikeHitFrames = hxc_l_tmp_load_result_n2689, .hxc_swordCombat = hxc_l_tmp_load_result_n2676, .hxc_swordQueued = hxc_l_tmp_load_result_n2687 }.hxc_pendingCampaignPortal;
                          hxc_l_gc_roots[773] = (const void *)(struct hxc_caxecraft_app_CaxecraftApp_EditorTestPlayShellSnapshot){ .hxc_accumulator = hxc_l_tmp_load_result_n2684, .hxc_activeDialogue = hxc_l_tmp_record_field_activeDialogue_owned_load_result_n2668, .hxc_aquaticEquipmentFrames = hxc_l_tmp_load_result_n2698, .hxc_availableInteractionPrompt = hxc_l_tmp_load_result_n2673, .hxc_cameraMode = hxc_l_tmp_load_result_n2680, .hxc_cameraWaterBlend = hxc_l_tmp_load_result_n2679, .hxc_campaignLevel = hxc_l_tmp_load_result_n2699, .hxc_conversation = hxc_l_tmp_load_result_n2666, .hxc_currentObjectiveId = hxc_l_tmp_record_field_currentObjectiveId_owned_load_result_n2672, .hxc_enemies = hxc_l_tmp_record_field_enemies_owned_load_result_n2675, .hxc_enemyAttackFrames = hxc_l_tmp_load_result_n2691, .hxc_enemyDefeatedFrames = hxc_l_tmp_load_result_n2690, .hxc_inventory = hxc_l_tmp_record_field_inventory_owned_load_result_n2665, .hxc_inventoryFullFrames = hxc_l_tmp_load_result_n2694, .hxc_inventoryFullReason = hxc_l_tmp_load_result_n2695, .hxc_itemDrops = hxc_l_tmp_record_field_itemDrops_owned_load_result_n2678, .hxc_jumpQueued = hxc_l_tmp_load_result_n2686, .hxc_latestJournalId = hxc_l_tmp_record_field_latestJournalId_owned_load_result_n2670, .hxc_levelLabel = hxc_l_tmp_record_field_levelLabel_owned_load_result_n2706, .hxc_loadingFramePresented = hxc_l_tmp_load_result_n2704, .hxc_lookX = hxc_l_tmp_load_result_n2681, .hxc_lookY = hxc_l_tmp_load_result_n2682, .hxc_lookZ = hxc_l_tmp_load_result_n2683, .hxc_motionHistory = hxc_l_tmp_load_result_n2685, .hxc_pendingCampaignLabel = hxc_l_tmp_record_field_pendingCampaignLabel_owned_load_result_n2703, .hxc_pendingCampaignLevel = hxc_l_tmp_load_result_n2700, .hxc_pendingCampaignPortal = hxc_l_tmp_load_result_n2701, .hxc_pickupAmount = hxc_l_tmp_load_result_n2693, .hxc_pickupFrames = hxc_l_tmp_load_result_n2692, .hxc_placementBlockedFrames = hxc_l_tmp_load_result_n2688, .hxc_preparedPortal = hxc_l_preparedPortal, .hxc_recoveryFeedback = hxc_l_tmp_load_result_n2696, .hxc_recoveryFeedbackFrames = hxc_l_tmp_load_result_n2697, .hxc_selectedCampaignLevelIndex = hxc_l_tmp_load_result_n2707, .hxc_strikeHitFrames = hxc_l_tmp_load_result_n2689, .hxc_swordCombat = hxc_l_tmp_load_result_n2676, .hxc_swordQueued = hxc_l_tmp_load_result_n2687 }.hxc_preparedPortal;
                          hxc_l_snapshot = (struct hxc_caxecraft_app_CaxecraftApp_EditorTestPlayShellSnapshot){ .hxc_accumulator = hxc_l_tmp_load_result_n2684, .hxc_activeDialogue = hxc_l_tmp_record_field_activeDialogue_owned_load_result_n2668, .hxc_aquaticEquipmentFrames = hxc_l_tmp_load_result_n2698, .hxc_availableInteractionPrompt = hxc_l_tmp_load_result_n2673, .hxc_cameraMode = hxc_l_tmp_load_result_n2680, .hxc_cameraWaterBlend = hxc_l_tmp_load_result_n2679, .hxc_campaignLevel = hxc_l_tmp_load_result_n2699, .hxc_conversation = hxc_l_tmp_load_result_n2666, .hxc_currentObjectiveId = hxc_l_tmp_record_field_currentObjectiveId_owned_load_result_n2672, .hxc_enemies = hxc_l_tmp_record_field_enemies_owned_load_result_n2675, .hxc_enemyAttackFrames = hxc_l_tmp_load_result_n2691, .hxc_enemyDefeatedFrames = hxc_l_tmp_load_result_n2690, .hxc_inventory = hxc_l_tmp_record_field_inventory_owned_load_result_n2665, .hxc_inventoryFullFrames = hxc_l_tmp_load_result_n2694, .hxc_inventoryFullReason = hxc_l_tmp_load_result_n2695, .hxc_itemDrops = hxc_l_tmp_record_field_itemDrops_owned_load_result_n2678, .hxc_jumpQueued = hxc_l_tmp_load_result_n2686, .hxc_latestJournalId = hxc_l_tmp_record_field_latestJournalId_owned_load_result_n2670, .hxc_levelLabel = hxc_l_tmp_record_field_levelLabel_owned_load_result_n2706, .hxc_loadingFramePresented = hxc_l_tmp_load_result_n2704, .hxc_lookX = hxc_l_tmp_load_result_n2681, .hxc_lookY = hxc_l_tmp_load_result_n2682, .hxc_lookZ = hxc_l_tmp_load_result_n2683, .hxc_motionHistory = hxc_l_tmp_load_result_n2685, .hxc_pendingCampaignLabel = hxc_l_tmp_record_field_pendingCampaignLabel_owned_load_result_n2703, .hxc_pendingCampaignLevel = hxc_l_tmp_load_result_n2700, .hxc_pendingCampaignPortal = hxc_l_tmp_load_result_n2701, .hxc_pickupAmount = hxc_l_tmp_load_result_n2693, .hxc_pickupFrames = hxc_l_tmp_load_result_n2692, .hxc_placementBlockedFrames = hxc_l_tmp_load_result_n2688, .hxc_preparedPortal = hxc_l_preparedPortal, .hxc_recoveryFeedback = hxc_l_tmp_load_result_n2696, .hxc_recoveryFeedbackFrames = hxc_l_tmp_load_result_n2697, .hxc_selectedCampaignLevelIndex = hxc_l_tmp_load_result_n2707, .hxc_strikeHitFrames = hxc_l_tmp_load_result_n2689, .hxc_swordCombat = hxc_l_tmp_load_result_n2676, .hxc_swordQueued = hxc_l_tmp_load_result_n2687 };
                          struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_load_result_n2710 = hxc_l_proposedRuntime;
                          hxc_l_gc_roots[774] = (const void *)hxc_l_tmp_load_result_n2710;
                          hxc_l_gc_roots[775] = (const void *)hxc_l_snapshot.hxc_campaignLevel;
                          hxc_l_gc_roots[776] = (const void *)hxc_l_snapshot.hxc_pendingCampaignLevel;
                          hxc_l_gc_roots[777] = (const void *)hxc_l_snapshot.hxc_pendingCampaignPortal;
                          hxc_l_gc_roots[778] = (const void *)hxc_l_snapshot.hxc_preparedPortal;
                          struct hxc_caxecraft_app_CaxecraftApp_EditorTestPlayShellSnapshot hxc_l_tmp_record_field_snapshot_owner_n769 = hxc_l_snapshot;
                          if (hxc_record_fc6cf068_retain(&hxc_l_tmp_record_field_snapshot_owner_n769) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          struct hxc_caxecraft_app_CaxecraftApp_EditorTestPlayShellSnapshot hxc_l_tmp_record_field_snapshot_owned_load_result_n2712 = hxc_l_tmp_record_field_snapshot_owner_n769;
                          hxc_l_gc_roots[779] = (const void *)hxc_l_tmp_record_field_snapshot_owned_load_result_n2712.hxc_campaignLevel;
                          hxc_l_gc_roots[780] = (const void *)hxc_l_tmp_record_field_snapshot_owned_load_result_n2712.hxc_pendingCampaignLevel;
                          hxc_l_gc_roots[781] = (const void *)hxc_l_tmp_record_field_snapshot_owned_load_result_n2712.hxc_pendingCampaignPortal;
                          hxc_l_gc_roots[782] = (const void *)hxc_l_tmp_record_field_snapshot_owned_load_result_n2712.hxc_preparedPortal;
                          struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_load_result_n2713 = hxc_l_testOwner;
                          hxc_l_gc_roots[783] = (const void *)hxc_l_tmp_load_result_n2713;
                          if (hxc_l_tmp_load_result_n2713 == NULL)
                          {
                            abort();
                          }
                          struct hxc_caxecraft_content_ActiveContent *hxc_l_tmp_class_field_load_result_n2714 = (*hxc_l_tmp_load_result_n2713).hxc_content;
                          hxc_l_gc_roots[784] = (const void *)hxc_l_tmp_class_field_load_result_n2714;
                          if (hxc_l_tmp_class_field_load_result_n2714 == NULL)
                          {
                            abort();
                          }
                          struct hxc_caxecraft_content_LoadedContentGeneration *hxc_l_tmp_class_field_load_result_n2715 = (*hxc_l_tmp_class_field_load_result_n2714).hxc_active;
                          hxc_l_gc_roots[785] = (const void *)hxc_l_tmp_class_field_load_result_n2715;
                          if (hxc_l_tmp_class_field_load_result_n2715 == NULL)
                          {
                            abort();
                          }
                          int32_t hxc_l_tmp_class_field_load_result_n2716 = (*hxc_l_tmp_class_field_load_result_n2715).hxc_generationIdValue;
                          hxc_l_gc_roots[786] = (const void *)(struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2716, .hxc_runtime = hxc_l_tmp_load_result_n2710, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2712 }.hxc_runtime;
                          hxc_l_gc_roots[787] = (const void *)(struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2716, .hxc_runtime = hxc_l_tmp_load_result_n2710, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2712 }.hxc_snapshot.hxc_campaignLevel;
                          hxc_l_gc_roots[788] = (const void *)(struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2716, .hxc_runtime = hxc_l_tmp_load_result_n2710, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2712 }.hxc_snapshot.hxc_pendingCampaignLevel;
                          hxc_l_gc_roots[789] = (const void *)(struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2716, .hxc_runtime = hxc_l_tmp_load_result_n2710, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2712 }.hxc_snapshot.hxc_pendingCampaignPortal;
                          hxc_l_gc_roots[790] = (const void *)(struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2716, .hxc_runtime = hxc_l_tmp_load_result_n2710, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2712 }.hxc_snapshot.hxc_preparedPortal;
                          hxc_l_gc_roots[791] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = true, .hxc_value = (struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2716, .hxc_runtime = hxc_l_tmp_load_result_n2710, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2712 } }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = true, .hxc_value = (struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2716, .hxc_runtime = hxc_l_tmp_load_result_n2710, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2712 } }.hxc_value.hxc_runtime : NULL;
                          hxc_l_gc_roots[792] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = true, .hxc_value = (struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2716, .hxc_runtime = hxc_l_tmp_load_result_n2710, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2712 } }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = true, .hxc_value = (struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2716, .hxc_runtime = hxc_l_tmp_load_result_n2710, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2712 } }.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
                          hxc_l_gc_roots[793] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = true, .hxc_value = (struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2716, .hxc_runtime = hxc_l_tmp_load_result_n2710, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2712 } }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = true, .hxc_value = (struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2716, .hxc_runtime = hxc_l_tmp_load_result_n2710, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2712 } }.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
                          hxc_l_gc_roots[794] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = true, .hxc_value = (struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2716, .hxc_runtime = hxc_l_tmp_load_result_n2710, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2712 } }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = true, .hxc_value = (struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2716, .hxc_runtime = hxc_l_tmp_load_result_n2710, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2712 } }.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
                          hxc_l_gc_roots[795] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = true, .hxc_value = (struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2716, .hxc_runtime = hxc_l_tmp_load_result_n2710, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2712 } }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = true, .hxc_value = (struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2716, .hxc_runtime = hxc_l_tmp_load_result_n2710, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2712 } }.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
                          hxc_optional_0b09f110_destroy(&hxc_l_activeEditorTestPlay);
                          hxc_l_activeEditorTestPlay = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = true, .hxc_value = (struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2716, .hxc_runtime = hxc_l_tmp_load_result_n2710, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2712 } };
                          struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n2719 = hxc_l_contentRegistry;
                          hxc_l_gc_roots[796] = (const void *)hxc_l_tmp_load_result_n2719;
                          if (hxc_l_tmp_load_result_n2719 == NULL)
                          {
                            abort();
                          }
                          struct hxc_compiler_interface_dispatch_caxecraft_scenario_ScenarioContentRegistry_value hxc_l_tmp_interface_value_n2720 = (struct hxc_compiler_interface_dispatch_caxecraft_scenario_ScenarioContentRegistry_value){ .object = hxc_l_tmp_load_result_n2719, .table = &hxc_itable_compiler_interface_dispatch_caxecraft_content_RuntimeContentRegistry_itable_layout_caxecraf_hb3f384641e1a61bf };
                          hxc_l_gc_roots[797] = (const void *)hxc_l_tmp_interface_value_n2720.object;
                          struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_call_result_n2721 = hxc_caxecraft_gameplay_StarterKit_starterInventory(hxc_l_tmp_interface_value_n2720);
                          hxc_record_87f21908_destroy(&hxc_l_inventory);
                          hxc_l_inventory = hxc_l_tmp_call_result_n2721;
                          hxc_l_conversation = (struct hxc_optional_caxecraft_app_ConversationState){ .hxc_has_value = false };
                          hxc_string hxc_l_tmp_string_assignment_replacement_owner_n770 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                          if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n770) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n2722 = hxc_l_tmp_string_assignment_replacement_owner_n770;
                          if (hxc_string_release(&hxc_l_activeDialogue) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_l_activeDialogue = hxc_l_tmp_string_assignment_replacement_owned_load_result_n2722;
                          hxc_string hxc_l_tmp_string_assignment_replacement_owner_n771 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                          if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n771) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n2723 = hxc_l_tmp_string_assignment_replacement_owner_n771;
                          if (hxc_string_release(&hxc_l_latestJournalId) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_l_latestJournalId = hxc_l_tmp_string_assignment_replacement_owned_load_result_n2723;
                          struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2724 = hxc_l_testLevel_h438f01dd0699;
                          hxc_l_gc_roots[798] = (const void *)hxc_l_tmp_load_result_n2724;
                          if (hxc_l_tmp_load_result_n2724 == NULL)
                          {
                            abort();
                          }
                          struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2725 = (*hxc_l_tmp_load_result_n2724).hxc_levelPresentation;
                          hxc_l_gc_roots[799] = (const void *)hxc_l_tmp_class_field_load_result_n2725;
                          if (hxc_l_tmp_class_field_load_result_n2725 == NULL)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_class_field_load_result_n2726 = (*hxc_l_tmp_class_field_load_result_n2725).hxc_startingObjective;
                          hxc_string hxc_l_tmp_string_assignment_replacement_owner_n772 = hxc_l_tmp_class_field_load_result_n2726;
                          if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n772) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n2727 = hxc_l_tmp_string_assignment_replacement_owner_n772;
                          if (hxc_string_release(&hxc_l_currentObjectiveId) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_l_currentObjectiveId = hxc_l_tmp_string_assignment_replacement_owned_load_result_n2727;
                          struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n2728 = hxc_l_testSession;
                          hxc_l_gc_roots[800] = (const void *)hxc_l_tmp_load_result_n2728;
                          hxc_l_gc_roots[801] = (const void *)hxc_l_testLevel_h438f01dd0699;
                          struct hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget hxc_l_tmp_call_result_n2730 = hxc_caxecraft_app_CaxecraftApp_nearestAvailableInteraction(hxc_l_tmp_load_result_n2728, hxc_l_testLevel_h438f01dd0699);
                          hxc_l_tmp_static_call_argument_0_owner_n773 = hxc_l_tmp_call_result_n2730;
                          enum hxc_caxecraft_app_InteractionPrompt hxc_l_tmp_call_result_n2732 = hxc_caxecraft_app_CaxecraftApp_promptForAvailableInteraction(hxc_l_tmp_static_call_argument_0_owner_n773);
                          hxc_l_availableInteractionPrompt = hxc_l_tmp_call_result_n2732;
                          struct hxc_array_ref *hxc_l_tmp_array_local_assignment_replacement_owner_n774 = hxc_l_testEnemies;
                          if (hxc_array_ref_retain(hxc_l_tmp_array_local_assignment_replacement_owner_n774) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          struct hxc_array_ref *hxc_l_tmp_array_local_assignment_replacement_owned_load_result_n2734 = hxc_l_tmp_array_local_assignment_replacement_owner_n774;
                          if (hxc_array_ref_release(hxc_l_enemies) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_l_enemies = hxc_l_tmp_array_local_assignment_replacement_owned_load_result_n2734;
                          hxc_l_swordCombat = (struct hxc_caxecraft_gameplay_SwordCombatState){ .hxc_cooldownTicks = 0 };
                          struct hxc_array_ref *hxc_l_tmp_array_create_result_n2736 = NULL;
                          if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(struct hxc_caxecraft_gameplay_ItemDropState), _Alignof(struct hxc_caxecraft_gameplay_ItemDropState), NULL, hxc_array_7ef113d8_element_copy, hxc_array_7ef113d8_element_assign, hxc_array_7ef113d8_element_destroy }, &hxc_l_tmp_array_create_result_n2736) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          if (hxc_array_ref_release(hxc_l_itemDrops) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_l_itemDrops = hxc_l_tmp_array_create_result_n2736;
                          hxc_l_cameraWaterBlend = 0.0;
                          hxc_l_cameraMode = hxc_caxecraft_domain_PlayerCameraMode_FirstPerson;
                          struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2738 = hxc_l_testLevel_h438f01dd0699;
                          hxc_l_gc_roots[802] = (const void *)hxc_l_tmp_load_result_n2738;
                          if (hxc_l_tmp_load_result_n2738 == NULL)
                          {
                            abort();
                          }
                          struct hxc_caxecraft_scenario_ScenarioTransform hxc_l_tmp_class_field_load_result_n2739 = (*hxc_l_tmp_load_result_n2738).hxc_playerSpawn;
                          struct hxc_caxecraft_domain_CompanionPoint hxc_l_tmp_call_result_n2740 = hxc_caxecraft_app_SpawnCameraHeading_headingForSpawn(hxc_l_tmp_class_field_load_result_n2739);
                          struct hxc_caxecraft_domain_CompanionPoint hxc_l_testHeading = hxc_l_tmp_call_result_n2740;
                          hxc_l_lookX = hxc_l_testHeading.hxc_x;
                          hxc_l_lookY = hxc_l_testHeading.hxc_y;
                          hxc_l_lookZ = hxc_l_testHeading.hxc_z;
                          hxc_l_accumulator = 0.0;
                          struct hxc_caxecraft_app_MotionHistory hxc_l_tmp_call_result_n2745 = hxc_caxecraft_app_MotionInterpolation_start(hxc_l_testView.hxc_localPlayer.hxc_body);
                          hxc_l_motionHistory = hxc_l_tmp_call_result_n2745;
                          hxc_l_jumpQueued = false;
                          hxc_l_swordQueued = false;
                          hxc_l_placementBlockedFrames = 0;
                          hxc_l_strikeHitFrames = 0;
                          hxc_l_enemyDefeatedFrames = 0;
                          hxc_l_enemyAttackFrames = 0;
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
                          struct hxc_caxecraft_app_TerrainRenderer *hxc_l_tmp_owned_class_field_address_n2746 = &(*hxc_l_self).hxc_terrainRenderer;
                          struct hxc_caxecraft_app_TerrainChunkCache *hxc_l_tmp_owned_class_field_address_n2747 = &(*hxc_l_tmp_owned_class_field_address_n2746).hxc_cache;
                          hxc_caxecraft_app_TerrainChunkCache_invalidateAll(hxc_l_tmp_owned_class_field_address_n2747);
                          if (hxc_l_self == NULL)
                          {
                            abort();
                          }
                          struct hxc_caxecraft_input_NavigationRepeater *hxc_l_tmp_owned_class_field_address_n2748 = &(*hxc_l_self).hxc_editorNavigation;
                          hxc_caxecraft_input_NavigationRepeater_release(hxc_l_tmp_owned_class_field_address_n2748);
                          struct hxc_caxecraft_app_ShortSigns *hxc_l_tmp_load_result_n2749 = hxc_l_shortSigns;
                          if (hxc_l_tmp_load_result_n2749 == NULL)
                          {
                            abort();
                          }
                          hxc_caxecraft_app_ShortSigns_clear(hxc_l_tmp_load_result_n2749);
                          enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n2751 = hxc_caxecraft_app_AppScreen_beginEditorTestPlay(hxc_l_screen);
                          hxc_l_screen = hxc_l_tmp_call_result_n2751;
                          DisableCursor();
                          hxc_enum_2c0e695d_destroy(&hxc_l_tmp_static_call_argument_0_owner_n773);
                          hxc_record_fc6cf068_destroy(&hxc_l_snapshot);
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
                    struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_load_result_n2752 = hxc_l_proposedRuntime;
                    hxc_l_gc_roots[744] = (const void *)hxc_l_tmp_load_result_n2752;
                    if (hxc_l_tmp_load_result_n2752 == NULL)
                    {
                      abort();
                    }
                    hxc_caxecraft_app_EditorTestPlayRuntime_stop(hxc_l_tmp_load_result_n2752);
                    struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n2753 = hxc_l_editorScreen;
                    hxc_l_gc_roots[745] = (const void *)hxc_l_tmp_load_result_n2753;
                    hxc_l_tmp_static_call_argument_2_owner_n776 = (struct hxc_optional_caxecraft_scenario_FlowFailure){ .hxc_has_value = false };
                    hxc_caxecraft_app_CaxecraftApp_finishEditorScreenTest(hxc_l_tmp_load_result_n2753, false, hxc_l_tmp_static_call_argument_2_owner_n776, false);
                    hxc_optional_6514a383_destroy(&hxc_l_tmp_static_call_argument_2_owner_n776);
                    break;
                  }
                default:
                  {
                    abort();
                  }
              }
              hxc_enum_447e0e6e_destroy(&hxc_l_tmp_enum_switch_subject_owner_n746);
              hxc_record_79135587_destroy(&hxc_l_tmp_instance_call_argument_0_owner_n745);
              hxc_record_afcab840_destroy(&hxc_l_tmp_record_field_localPlayer_receiver_owner_n742);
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
        hxc_enum_2c0e695d_destroy(&hxc_l_tmp_static_call_argument_0_owner_n518);
        hxc_optional_9b155619_destroy(&hxc_l_wornEquipment);
        hxc_record_afcab840_destroy(&hxc_l_committedView);
        hxc_enum_59188943_destroy(&hxc_l_editorActionForFrame);
        hxc_record_afcab840_destroy(&hxc_l_initialView);
        continue;
      }
      hxc_l_gc_roots[217] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_runtime : NULL;
      hxc_l_gc_roots[218] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
      hxc_l_gc_roots[219] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
      hxc_l_gc_roots[220] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
      hxc_l_gc_roots[221] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
      hxc_l_run_h52a7e80890f3 = hxc_l_activeEditorTestPlay;
      if (hxc_optional_0b09f110_retain(&hxc_l_run_h52a7e80890f3) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_l_gc_roots[222] = hxc_l_run_h52a7e80890f3.hxc_has_value ? (const void *)hxc_l_run_h52a7e80890f3.hxc_value.hxc_runtime : NULL;
      hxc_l_gc_roots[223] = hxc_l_run_h52a7e80890f3.hxc_has_value ? (const void *)hxc_l_run_h52a7e80890f3.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
      hxc_l_gc_roots[224] = hxc_l_run_h52a7e80890f3.hxc_has_value ? (const void *)hxc_l_run_h52a7e80890f3.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
      hxc_l_gc_roots[225] = hxc_l_run_h52a7e80890f3.hxc_has_value ? (const void *)hxc_l_run_h52a7e80890f3.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
      hxc_l_gc_roots[226] = hxc_l_run_h52a7e80890f3.hxc_has_value ? (const void *)hxc_l_run_h52a7e80890f3.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
      if (!hxc_l_run_h52a7e80890f3.hxc_has_value)
      {
        if (hxc_io_println((hxc_string){ (const uint8_t *)"caxecraft: editor Test Play stop had no active run", 50, true, NULL }) != HXC_STATUS_OK)
        {
          abort();
        }
        struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n412 = hxc_l_editorScreen;
        hxc_l_gc_roots[229] = (const void *)hxc_l_tmp_load_result_n412;
        hxc_l_tmp_static_call_argument_2_owner_n200 = (struct hxc_optional_caxecraft_scenario_FlowFailure){ .hxc_has_value = false };
        hxc_caxecraft_app_CaxecraftApp_finishEditorScreenTest(hxc_l_tmp_load_result_n412, false, hxc_l_tmp_static_call_argument_2_owner_n200, false);
        enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n415 = hxc_caxecraft_app_AppScreen_finishEditorTestPlay(hxc_l_screen);
        hxc_l_screen = hxc_l_tmp_call_result_n415;
        hxc_optional_6514a383_destroy(&hxc_l_tmp_static_call_argument_2_owner_n200);
      }
      else
      {
        struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_tmp_load_result_n416 = hxc_l_run_h52a7e80890f3;
        hxc_l_gc_roots[230] = hxc_l_tmp_load_result_n416.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n416.hxc_value.hxc_runtime : NULL;
        hxc_l_gc_roots[231] = hxc_l_tmp_load_result_n416.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n416.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
        hxc_l_gc_roots[232] = hxc_l_tmp_load_result_n416.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n416.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
        hxc_l_gc_roots[233] = hxc_l_tmp_load_result_n416.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n416.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
        hxc_l_gc_roots[234] = hxc_l_tmp_load_result_n416.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n416.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
        if (!hxc_l_tmp_load_result_n416.hxc_has_value)
        {
          abort();
        }
        hxc_l_gc_roots[235] = (const void *)hxc_l_tmp_load_result_n416.hxc_value.hxc_runtime;
        hxc_l_gc_roots[236] = (const void *)hxc_l_tmp_load_result_n416.hxc_value.hxc_snapshot.hxc_campaignLevel;
        hxc_l_gc_roots[237] = (const void *)hxc_l_tmp_load_result_n416.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel;
        hxc_l_gc_roots[238] = (const void *)hxc_l_tmp_load_result_n416.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal;
        hxc_l_gc_roots[239] = (const void *)hxc_l_tmp_load_result_n416.hxc_value.hxc_snapshot.hxc_preparedPortal;
        struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_optional_record_field_project_n418 = hxc_l_tmp_load_result_n416.hxc_value.hxc_runtime;
        hxc_l_gc_roots[240] = (const void *)hxc_l_tmp_optional_record_field_project_n418;
        if (hxc_l_tmp_optional_record_field_project_n418 == NULL)
        {
          abort();
        }
        struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_class_field_load_result_n419 = (*hxc_l_tmp_optional_record_field_project_n418).hxc_active;
        hxc_l_gc_roots[241] = (const void *)hxc_l_tmp_class_field_load_result_n419;
        struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_stoppedLevel = hxc_l_tmp_class_field_load_result_n419;
        struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_load_result_n420 = hxc_l_stoppedLevel;
        hxc_l_gc_roots[242] = (const void *)hxc_l_tmp_load_result_n420;
        hxc_l_gc_roots[243] = (const void *)NULL;
        struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_tmp_conditional_result_n203 = (struct hxc_optional_caxecraft_scenario_FlowFailure){ .hxc_has_value = false };
        if (hxc_l_tmp_load_result_n420 == NULL)
        {
          hxc_l_tmp_conditional_result_n203 = (struct hxc_optional_caxecraft_scenario_FlowFailure){ .hxc_has_value = false };
        }
        else
        {
          struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_load_result_n421 = hxc_l_stoppedLevel;
          hxc_l_gc_roots[244] = (const void *)hxc_l_tmp_load_result_n421;
          if (hxc_l_tmp_load_result_n421 == NULL)
          {
            abort();
          }
          struct hxc_caxecraft_content_ActiveContent *hxc_l_tmp_class_field_load_result_n422 = (*hxc_l_tmp_load_result_n421).hxc_content;
          hxc_l_gc_roots[245] = (const void *)hxc_l_tmp_class_field_load_result_n422;
          if (hxc_l_tmp_class_field_load_result_n422 == NULL)
          {
            abort();
          }
          struct hxc_caxecraft_content_LoadedContentGeneration *hxc_l_tmp_class_field_load_result_n423 = (*hxc_l_tmp_class_field_load_result_n422).hxc_active;
          hxc_l_gc_roots[246] = (const void *)hxc_l_tmp_class_field_load_result_n423;
          if (hxc_l_tmp_class_field_load_result_n423 == NULL)
          {
            abort();
          }
          struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_class_field_load_result_n424 = (*hxc_l_tmp_class_field_load_result_n423).hxc_ownedSession;
          hxc_l_gc_roots[247] = (const void *)hxc_l_tmp_class_field_load_result_n424;
          if (hxc_l_tmp_class_field_load_result_n424 == NULL)
          {
            abort();
          }
          struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_tmp_instance_call_result_n425 = hxc_caxecraft_domain_GameSession_ruleFailure(hxc_l_tmp_class_field_load_result_n424);
          hxc_l_tmp_conditional_result_n203 = hxc_l_tmp_instance_call_result_n425;
        }
        hxc_l_ruleFailure = hxc_l_tmp_conditional_result_n203;
        struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_tmp_load_result_n427 = hxc_l_run_h52a7e80890f3;
        hxc_l_gc_roots[248] = hxc_l_tmp_load_result_n427.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n427.hxc_value.hxc_runtime : NULL;
        hxc_l_gc_roots[249] = hxc_l_tmp_load_result_n427.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n427.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
        hxc_l_gc_roots[250] = hxc_l_tmp_load_result_n427.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n427.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
        hxc_l_gc_roots[251] = hxc_l_tmp_load_result_n427.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n427.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
        hxc_l_gc_roots[252] = hxc_l_tmp_load_result_n427.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n427.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
        if (!hxc_l_tmp_load_result_n427.hxc_has_value)
        {
          abort();
        }
        hxc_l_gc_roots[253] = (const void *)hxc_l_tmp_load_result_n427.hxc_value.hxc_runtime;
        hxc_l_gc_roots[254] = (const void *)hxc_l_tmp_load_result_n427.hxc_value.hxc_snapshot.hxc_campaignLevel;
        hxc_l_gc_roots[255] = (const void *)hxc_l_tmp_load_result_n427.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel;
        hxc_l_gc_roots[256] = (const void *)hxc_l_tmp_load_result_n427.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal;
        hxc_l_gc_roots[257] = (const void *)hxc_l_tmp_load_result_n427.hxc_value.hxc_snapshot.hxc_preparedPortal;
        struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_optional_record_field_project_n429 = hxc_l_tmp_load_result_n427.hxc_value.hxc_runtime;
        hxc_l_gc_roots[258] = (const void *)hxc_l_tmp_optional_record_field_project_n429;
        if (hxc_l_tmp_optional_record_field_project_n429 == NULL)
        {
          abort();
        }
        hxc_caxecraft_app_EditorTestPlayRuntime_stop(hxc_l_tmp_optional_record_field_project_n429);
        hxc_l_gc_roots[259] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_runtime : NULL;
        hxc_l_gc_roots[260] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
        hxc_l_gc_roots[261] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
        hxc_l_gc_roots[262] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
        hxc_l_gc_roots[263] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
        hxc_optional_0b09f110_destroy(&hxc_l_activeEditorTestPlay);
        hxc_l_activeEditorTestPlay = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false };
        struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n430 = hxc_l_levelProblems;
        if (hxc_l_tmp_load_result_n430 == NULL)
        {
          abort();
        }
        hxc_caxecraft_app_LevelProblemBoard_clear(hxc_l_tmp_load_result_n430);
        struct hxc_caxecraft_app_ShortSigns *hxc_l_tmp_load_result_n431 = hxc_l_shortSigns;
        if (hxc_l_tmp_load_result_n431 == NULL)
        {
          abort();
        }
        hxc_caxecraft_app_ShortSigns_clear(hxc_l_tmp_load_result_n431);
        struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n432 = hxc_l_editorScreen;
        hxc_l_gc_roots[264] = (const void *)hxc_l_tmp_load_result_n432;
        struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_tmp_load_result_n433 = hxc_l_ruleFailure;
        hxc_caxecraft_app_CaxecraftApp_finishEditorScreenTest(hxc_l_tmp_load_result_n432, true, hxc_l_tmp_load_result_n433, hxc_l_levelFault);
        enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n436 = hxc_caxecraft_app_AppScreen_finishEditorTestPlay(hxc_l_screen);
        hxc_l_screen = hxc_l_tmp_call_result_n436;
        struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_tmp_load_result_n437 = hxc_l_run_h52a7e80890f3;
        hxc_l_gc_roots[265] = hxc_l_tmp_load_result_n437.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n437.hxc_value.hxc_runtime : NULL;
        hxc_l_gc_roots[266] = hxc_l_tmp_load_result_n437.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n437.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
        hxc_l_gc_roots[267] = hxc_l_tmp_load_result_n437.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n437.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
        hxc_l_gc_roots[268] = hxc_l_tmp_load_result_n437.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n437.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
        hxc_l_gc_roots[269] = hxc_l_tmp_load_result_n437.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n437.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
        if (!hxc_l_tmp_load_result_n437.hxc_has_value)
        {
          abort();
        }
        hxc_l_gc_roots[270] = (const void *)hxc_l_tmp_load_result_n437.hxc_value.hxc_runtime;
        hxc_l_gc_roots[271] = (const void *)hxc_l_tmp_load_result_n437.hxc_value.hxc_snapshot.hxc_campaignLevel;
        hxc_l_gc_roots[272] = (const void *)hxc_l_tmp_load_result_n437.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel;
        hxc_l_gc_roots[273] = (const void *)hxc_l_tmp_load_result_n437.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal;
        hxc_l_gc_roots[274] = (const void *)hxc_l_tmp_load_result_n437.hxc_value.hxc_snapshot.hxc_preparedPortal;
        hxc_l_gc_roots[275] = (const void *)hxc_l_tmp_load_result_n437.hxc_value.hxc_snapshot.hxc_campaignLevel;
        hxc_l_gc_roots[276] = (const void *)hxc_l_tmp_load_result_n437.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel;
        hxc_l_gc_roots[277] = (const void *)hxc_l_tmp_load_result_n437.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal;
        hxc_l_gc_roots[278] = (const void *)hxc_l_tmp_load_result_n437.hxc_value.hxc_snapshot.hxc_preparedPortal;
        hxc_l_saved = hxc_l_tmp_load_result_n437.hxc_value.hxc_snapshot;
        if (hxc_record_fc6cf068_retain(&hxc_l_saved) != HXC_STATUS_OK)
        {
          abort();
        }
        struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owner_n205 = hxc_l_saved.hxc_inventory;
        if (hxc_record_87f21908_retain(&hxc_l_tmp_record_assignment_replacement_owner_n205) != HXC_STATUS_OK)
        {
          abort();
        }
        struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owned_load_result_n441 = hxc_l_tmp_record_assignment_replacement_owner_n205;
        hxc_record_87f21908_destroy(&hxc_l_inventory);
        hxc_l_inventory = hxc_l_tmp_record_assignment_replacement_owned_load_result_n441;
        hxc_l_conversation = hxc_l_saved.hxc_conversation;
        hxc_string hxc_l_tmp_string_assignment_replacement_owner_n206 = hxc_l_saved.hxc_activeDialogue;
        if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n206) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n444 = hxc_l_tmp_string_assignment_replacement_owner_n206;
        if (hxc_string_release(&hxc_l_activeDialogue) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_activeDialogue = hxc_l_tmp_string_assignment_replacement_owned_load_result_n444;
        hxc_string hxc_l_tmp_string_assignment_replacement_owner_n207 = hxc_l_saved.hxc_latestJournalId;
        if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n207) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n446 = hxc_l_tmp_string_assignment_replacement_owner_n207;
        if (hxc_string_release(&hxc_l_latestJournalId) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_latestJournalId = hxc_l_tmp_string_assignment_replacement_owned_load_result_n446;
        hxc_string hxc_l_tmp_string_assignment_replacement_owner_n208 = hxc_l_saved.hxc_currentObjectiveId;
        if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n208) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n448 = hxc_l_tmp_string_assignment_replacement_owner_n208;
        if (hxc_string_release(&hxc_l_currentObjectiveId) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_currentObjectiveId = hxc_l_tmp_string_assignment_replacement_owned_load_result_n448;
        hxc_l_availableInteractionPrompt = hxc_l_saved.hxc_availableInteractionPrompt;
        struct hxc_array_ref *hxc_l_tmp_array_local_assignment_replacement_owner_n209 = hxc_l_saved.hxc_enemies;
        if (hxc_array_ref_retain(hxc_l_tmp_array_local_assignment_replacement_owner_n209) != HXC_STATUS_OK)
        {
          abort();
        }
        struct hxc_array_ref *hxc_l_tmp_array_local_assignment_replacement_owned_load_result_n451 = hxc_l_tmp_array_local_assignment_replacement_owner_n209;
        if (hxc_array_ref_release(hxc_l_enemies) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_enemies = hxc_l_tmp_array_local_assignment_replacement_owned_load_result_n451;
        hxc_l_swordCombat = hxc_l_saved.hxc_swordCombat;
        struct hxc_array_ref *hxc_l_tmp_array_local_assignment_replacement_owner_n210 = hxc_l_saved.hxc_itemDrops;
        if (hxc_array_ref_retain(hxc_l_tmp_array_local_assignment_replacement_owner_n210) != HXC_STATUS_OK)
        {
          abort();
        }
        struct hxc_array_ref *hxc_l_tmp_array_local_assignment_replacement_owned_load_result_n454 = hxc_l_tmp_array_local_assignment_replacement_owner_n210;
        if (hxc_array_ref_release(hxc_l_itemDrops) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_itemDrops = hxc_l_tmp_array_local_assignment_replacement_owned_load_result_n454;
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
        hxc_l_enemyAttackFrames = hxc_l_saved.hxc_enemyAttackFrames;
        hxc_l_pickupFrames = hxc_l_saved.hxc_pickupFrames;
        hxc_l_pickupAmount = hxc_l_saved.hxc_pickupAmount;
        hxc_l_inventoryFullFrames = hxc_l_saved.hxc_inventoryFullFrames;
        hxc_l_inventoryFullReason = hxc_l_saved.hxc_inventoryFullReason;
        hxc_l_recoveryFeedback = hxc_l_saved.hxc_recoveryFeedback;
        hxc_l_recoveryFeedbackFrames = hxc_l_saved.hxc_recoveryFeedbackFrames;
        hxc_l_aquaticEquipmentFrames = hxc_l_saved.hxc_aquaticEquipmentFrames;
        hxc_l_gc_roots[279] = (const void *)hxc_l_saved.hxc_campaignLevel;
        hxc_l_campaignLevel = hxc_l_saved.hxc_campaignLevel;
        hxc_l_gc_roots[280] = (const void *)hxc_l_saved.hxc_pendingCampaignLevel;
        hxc_l_pendingCampaignLevel = hxc_l_saved.hxc_pendingCampaignLevel;
        hxc_l_gc_roots[281] = (const void *)hxc_l_saved.hxc_pendingCampaignPortal;
        hxc_l_pendingCampaignPortal = hxc_l_saved.hxc_pendingCampaignPortal;
        hxc_string hxc_l_tmp_string_assignment_replacement_owner_n211 = hxc_l_saved.hxc_pendingCampaignLabel;
        if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n211) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n479 = hxc_l_tmp_string_assignment_replacement_owner_n211;
        if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_pendingCampaignLabel = hxc_l_tmp_string_assignment_replacement_owned_load_result_n479;
        hxc_l_loadingFramePresented = hxc_l_saved.hxc_loadingFramePresented;
        hxc_string hxc_l_tmp_string_assignment_replacement_owner_n212 = hxc_l_saved.hxc_levelLabel;
        if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n212) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n482 = hxc_l_tmp_string_assignment_replacement_owner_n212;
        if (hxc_string_release(&hxc_l_levelLabel) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_levelLabel = hxc_l_tmp_string_assignment_replacement_owned_load_result_n482;
        hxc_l_selectedCampaignLevelIndex = hxc_l_saved.hxc_selectedCampaignLevelIndex;
        hxc_l_gc_roots[282] = (const void *)hxc_l_saved.hxc_preparedPortal;
        hxc_l_preparedPortal = hxc_l_saved.hxc_preparedPortal;
        if (hxc_l_self == NULL)
        {
          abort();
        }
        struct hxc_caxecraft_app_TerrainRenderer *hxc_l_tmp_owned_class_field_address_n485 = &(*hxc_l_self).hxc_terrainRenderer;
        struct hxc_caxecraft_app_TerrainChunkCache *hxc_l_tmp_owned_class_field_address_n486 = &(*hxc_l_tmp_owned_class_field_address_n485).hxc_cache;
        hxc_caxecraft_app_TerrainChunkCache_invalidateAll(hxc_l_tmp_owned_class_field_address_n486);
        if (hxc_l_self == NULL)
        {
          abort();
        }
        struct hxc_caxecraft_input_NavigationRepeater *hxc_l_tmp_owned_class_field_address_n487 = &(*hxc_l_self).hxc_editorNavigation;
        hxc_caxecraft_input_NavigationRepeater_release(hxc_l_tmp_owned_class_field_address_n487);
        EnableCursor();
        hxc_record_fc6cf068_destroy(&hxc_l_saved);
        hxc_optional_6514a383_destroy(&hxc_l_ruleFailure);
      }
      hxc_l_levelFault = false;
      BeginDrawing();
      ClearBackground((struct Color){ .r = 126, .g = 190, .b = 201, .a = 255 });
      EndDrawing();
      hxc_l_frameCount = hxc_i32_add_wrapping(hxc_l_frameCount, 1);
      hxc_optional_0b09f110_destroy(&hxc_l_run_h52a7e80890f3);
      hxc_record_afcab840_destroy(&hxc_l_initialView);
    }
    hxc_l_gc_roots[138] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_runtime : NULL;
    hxc_l_gc_roots[139] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
    hxc_l_gc_roots[140] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
    hxc_l_gc_roots[141] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
    hxc_l_gc_roots[142] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
    hxc_l_unfinishedEditorTestPlay = hxc_l_activeEditorTestPlay;
    if (hxc_optional_0b09f110_retain(&hxc_l_unfinishedEditorTestPlay) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[143] = hxc_l_unfinishedEditorTestPlay.hxc_has_value ? (const void *)hxc_l_unfinishedEditorTestPlay.hxc_value.hxc_runtime : NULL;
    hxc_l_gc_roots[144] = hxc_l_unfinishedEditorTestPlay.hxc_has_value ? (const void *)hxc_l_unfinishedEditorTestPlay.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
    hxc_l_gc_roots[145] = hxc_l_unfinishedEditorTestPlay.hxc_has_value ? (const void *)hxc_l_unfinishedEditorTestPlay.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
    hxc_l_gc_roots[146] = hxc_l_unfinishedEditorTestPlay.hxc_has_value ? (const void *)hxc_l_unfinishedEditorTestPlay.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
    hxc_l_gc_roots[147] = hxc_l_unfinishedEditorTestPlay.hxc_has_value ? (const void *)hxc_l_unfinishedEditorTestPlay.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
    if (hxc_l_unfinishedEditorTestPlay.hxc_has_value)
    {
      struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_tmp_load_result_n2759 = hxc_l_unfinishedEditorTestPlay;
      hxc_l_gc_roots[803] = hxc_l_tmp_load_result_n2759.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n2759.hxc_value.hxc_runtime : NULL;
      hxc_l_gc_roots[804] = hxc_l_tmp_load_result_n2759.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n2759.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
      hxc_l_gc_roots[805] = hxc_l_tmp_load_result_n2759.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n2759.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
      hxc_l_gc_roots[806] = hxc_l_tmp_load_result_n2759.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n2759.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
      hxc_l_gc_roots[807] = hxc_l_tmp_load_result_n2759.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n2759.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
      if (!hxc_l_tmp_load_result_n2759.hxc_has_value)
      {
        abort();
      }
      hxc_l_gc_roots[808] = (const void *)hxc_l_tmp_load_result_n2759.hxc_value.hxc_runtime;
      hxc_l_gc_roots[809] = (const void *)hxc_l_tmp_load_result_n2759.hxc_value.hxc_snapshot.hxc_campaignLevel;
      hxc_l_gc_roots[810] = (const void *)hxc_l_tmp_load_result_n2759.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel;
      hxc_l_gc_roots[811] = (const void *)hxc_l_tmp_load_result_n2759.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal;
      hxc_l_gc_roots[812] = (const void *)hxc_l_tmp_load_result_n2759.hxc_value.hxc_snapshot.hxc_preparedPortal;
      struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_optional_record_field_project_n2761 = hxc_l_tmp_load_result_n2759.hxc_value.hxc_runtime;
      hxc_l_gc_roots[813] = (const void *)hxc_l_tmp_optional_record_field_project_n2761;
      if (hxc_l_tmp_optional_record_field_project_n2761 == NULL)
      {
        abort();
      }
      hxc_caxecraft_app_EditorTestPlayRuntime_stop(hxc_l_tmp_optional_record_field_project_n2761);
      hxc_l_gc_roots[814] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_runtime : NULL;
      hxc_l_gc_roots[815] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
      hxc_l_gc_roots[816] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
      hxc_l_gc_roots[817] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
      hxc_l_gc_roots[818] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
      hxc_optional_0b09f110_destroy(&hxc_l_activeEditorTestPlay);
      hxc_l_activeEditorTestPlay = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false };
      struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n2762 = hxc_l_editorScreen;
      hxc_l_gc_roots[819] = (const void *)hxc_l_tmp_load_result_n2762;
      hxc_l_tmp_static_call_argument_2_owner_n778 = (struct hxc_optional_caxecraft_scenario_FlowFailure){ .hxc_has_value = false };
      hxc_caxecraft_app_CaxecraftApp_finishEditorScreenTest(hxc_l_tmp_load_result_n2762, false, hxc_l_tmp_static_call_argument_2_owner_n778, false);
      hxc_optional_6514a383_destroy(&hxc_l_tmp_static_call_argument_2_owner_n778);
    }
    EnableCursor();
    struct hxc_caxecraft_audio_GameAudio *hxc_l_tmp_load_result_n2764 = hxc_l_audio;
    hxc_l_gc_roots[820] = (const void *)hxc_l_tmp_load_result_n2764;
    if (hxc_l_tmp_load_result_n2764 == NULL)
    {
      abort();
    }
    hxc_caxecraft_audio_GameAudio_close(hxc_l_tmp_load_result_n2764);
    struct hxc_caxecraft_app_RuntimeVoxelModelCatalog *hxc_l_tmp_load_result_n2765 = hxc_l_runtimeModels;
    hxc_l_gc_roots[821] = (const void *)hxc_l_tmp_load_result_n2765;
    if (hxc_l_tmp_load_result_n2765 == NULL)
    {
      abort();
    }
    hxc_caxecraft_app_RuntimeVoxelModelCatalog_unload(hxc_l_tmp_load_result_n2765);
    struct hxc_caxecraft_app_RuntimeTextureAtlasCatalog *hxc_l_tmp_load_result_n2766 = hxc_l_runtimeTextures;
    hxc_l_gc_roots[822] = (const void *)hxc_l_tmp_load_result_n2766;
    if (hxc_l_tmp_load_result_n2766 == NULL)
    {
      abort();
    }
    hxc_caxecraft_app_RuntimeTextureAtlasCatalog_unload(hxc_l_tmp_load_result_n2766);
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
    CloseWindow();
    hxc_optional_0b09f110_destroy(&hxc_l_unfinishedEditorTestPlay);
    hxc_optional_ec65b701_destroy(&hxc_l_tmp_object_storage_n140.hxc_shown);
    hxc_record_afcab840_destroy(&hxc_l_initialPresentation);
    hxc_record_c4001759_destroy(&hxc_l_adventureStart);
    hxc_record_c4001759_destroy(&hxc_l_presentStart);
    hxc_record_afcab840_destroy(&hxc_l_tmp_static_call_argument_0_owner_n99);
    if (hxc_array_ref_release(hxc_l_itemDrops) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_ref_release(hxc_l_enemies) != HXC_STATUS_OK)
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
    hxc_enum_2c0e695d_destroy(&hxc_l_tmp_static_call_argument_0_owner_n90);
    if (hxc_string_release(&hxc_l_currentObjectiveId) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_latestJournalId) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_activeDialogue) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_record_87f21908_destroy(&hxc_l_inventory);
    if (hxc_array_ref_release(hxc_l_tmp_object_storage_n80.hxc_stateStartTicks) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_ref_release(hxc_l_tmp_object_storage_n80.hxc_stateIds) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_ref_release(hxc_l_tmp_object_storage_n80.hxc_objectIds) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_record_f6127605_destroy(&hxc_l_receipt);
    if (hxc_string_release(&hxc_l_levelLabel) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_enum_4b68fff2_destroy(&hxc_l_g_hd92ee3760305);
    if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_optional_0b09f110_destroy(&hxc_l_activeEditorTestPlay);
    hxc_record_f6127605_destroy(&hxc_l_tmp_record_field_logicalPath_receiver_owner_n15);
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
  CloseWindow();
  hxc_record_f6127605_destroy(&hxc_l_receipt);
  if (hxc_string_release(&hxc_l_levelLabel) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_enum_4b68fff2_destroy(&hxc_l_g_hd92ee3760305);
  if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_optional_0b09f110_destroy(&hxc_l_activeEditorTestPlay);
  hxc_record_f6127605_destroy(&hxc_l_tmp_record_field_logicalPath_receiver_owner_n15);
  hxc_enum_fcb4401b_destroy(&hxc_l_g_h14daa0fd57c5);
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return;
}
