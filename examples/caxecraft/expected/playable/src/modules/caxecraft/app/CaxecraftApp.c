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

void hxc_caxecraft_app_CaxecraftApp_drawActionNotice(struct hxc_caxecraft_app_HudView hxc_l_view_had7c983801a7, struct hxc_caxecraft_app_HudLayout hxc_l_layout, struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_uiCatalog, int32_t hxc_l_locale, struct Color hxc_l_color)
{
  const void *volatile hxc_l_gc_roots[22] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_view_had7c983801a7.hxc_presentation;
  hxc_l_gc_roots[1] = (const void *)hxc_l_uiCatalog;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 22, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_value1_h9735781e261a = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n12 = { 0 };
  hxc_string hxc_l_value1_h2caf046e933d = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n16 = { 0 };
  hxc_string hxc_l_value1_hc5dea429de92 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n20 = { 0 };
  hxc_string hxc_l_value1_hda9be92ba015 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n24 = { 0 };
  hxc_string hxc_l_value1_h3adcca712f73 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n28 = { 0 };
  hxc_string hxc_l_value1_h8083f5bebc62 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n32 = { 0 };
  hxc_string hxc_l_value1_h97387eb0ca59 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n37 = { 0 };
  hxc_string hxc_l_value1_he19b33258afe = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n41 = { 0 };
  hxc_string hxc_l_value1_hdc78f28de0b7 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n45 = { 0 };
  hxc_string hxc_l_value1_he084ec361f45 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n51 = { 0 };
  hxc_string hxc_l_tmp_static_call_argument_1_owner_n52 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n8 = { 0 };
  hxc_string hxc_l_value = (hxc_string){ (const uint8_t *)"", 0, true, NULL };
  if (hxc_string_retain(hxc_l_value) != HXC_STATUS_OK)
  {
    abort();
  }
  struct Color hxc_l_noticeColor = hxc_l_color;
  struct hxc_caxecraft_app_HudFeedbackView hxc_l_feedback = hxc_l_view_had7c983801a7.hxc_feedback;
  if (hxc_record_2726d081_retain(&hxc_l_feedback) != HXC_STATUS_OK)
  {
    abort();
  }
  if (!hxc_l_view_had7c983801a7.hxc_pointerCaptured)
  {
    if (hxc_l_uiCatalog == NULL)
    {
      abort();
    }
    hxc_string hxc_l_tmp_call_result_n3 = hxc_caxecraft_input_ControlPrompts_capturePromptMessage(hxc_l_view_had7c983801a7.hxc_promptDevice);
    hxc_l_tmp_instance_call_argument_1_owner_n8 = hxc_l_tmp_call_result_n3;
    hxc_string hxc_l_tmp_instance_call_result_n5 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_locale, hxc_l_tmp_instance_call_argument_1_owner_n8);
    if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_value = hxc_l_tmp_instance_call_result_n5;
    if (hxc_string_release(&hxc_l_tmp_instance_call_argument_1_owner_n8) != HXC_STATUS_OK)
    {
      abort();
    }
  }
  else
  {
    if (hxc_l_feedback.hxc_enemyAttacked)
    {
      hxc_l_gc_roots[2] = (const void *)hxc_l_view_had7c983801a7.hxc_presentation;
      struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_view_hf058c29437f0 = hxc_l_view_had7c983801a7.hxc_presentation;
      hxc_string hxc_l_tmp_call_result_n8 = hxc_caxecraft_app_GameplayMessage_gameplayMessageId(15);
      hxc_l_value1_h9735781e261a = hxc_l_tmp_call_result_n8;
      hxc_string hxc_l_value2_h57690974daaa = { 0 };
      switch (hxc_l_locale) {
        case 0:
          {
            hxc_l_value2_h57690974daaa = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
            if (hxc_string_retain(hxc_l_value2_h57690974daaa) != HXC_STATUS_OK)
            {
              abort();
            }
            break;
          }
        case 1:
          {
            hxc_l_value2_h57690974daaa = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
            if (hxc_string_retain(hxc_l_value2_h57690974daaa) != HXC_STATUS_OK)
            {
              abort();
            }
            break;
          }
        default:
          {
            hxc_l_value2_h57690974daaa = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
            if (hxc_string_retain(hxc_l_value2_h57690974daaa) != HXC_STATUS_OK)
            {
              abort();
            }
            break;
          }
      }
      hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n9 = hxc_l_value2_h57690974daaa;
      hxc_l_tmp_managed_flow_owner_n12 = hxc_l_tmp_managed_flow_carrier_move_result_n9;
      struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n10 = hxc_l_view_hf058c29437f0;
      hxc_l_gc_roots[3] = (const void *)hxc_l_tmp_load_result_n10;
      if (hxc_l_tmp_load_result_n10 == NULL)
      {
        abort();
      }
      hxc_string hxc_l_tmp_load_result_n11 = hxc_l_value1_h9735781e261a;
      hxc_string hxc_l_tmp_instance_call_result_n13 = hxc_caxecraft_content_RuntimeLevelPresentation_message(hxc_l_tmp_load_result_n10, hxc_l_tmp_load_result_n11, hxc_l_tmp_managed_flow_owner_n12);
      if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_l_value = hxc_l_tmp_instance_call_result_n13;
      hxc_l_noticeColor = (struct Color){ .r = 218, .g = 65, .b = 72, .a = 255 };
      if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n12) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_string_release(&hxc_l_value1_h9735781e261a) != HXC_STATUS_OK)
      {
        abort();
      }
    }
    else
    {
      if (hxc_l_feedback.hxc_inventoryFullReason == 1)
      {
        hxc_l_gc_roots[4] = (const void *)hxc_l_view_had7c983801a7.hxc_presentation;
        struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_view_h2d651d94384f = hxc_l_view_had7c983801a7.hxc_presentation;
        hxc_string hxc_l_tmp_call_result_n17 = hxc_caxecraft_app_GameplayMessage_gameplayMessageId(3);
        hxc_l_value1_h2caf046e933d = hxc_l_tmp_call_result_n17;
        hxc_string hxc_l_value2_hf8c7b6cc30aa = { 0 };
        switch (hxc_l_locale) {
          case 0:
            {
              hxc_l_value2_hf8c7b6cc30aa = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
              if (hxc_string_retain(hxc_l_value2_hf8c7b6cc30aa) != HXC_STATUS_OK)
              {
                abort();
              }
              break;
            }
          case 1:
            {
              hxc_l_value2_hf8c7b6cc30aa = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
              if (hxc_string_retain(hxc_l_value2_hf8c7b6cc30aa) != HXC_STATUS_OK)
              {
                abort();
              }
              break;
            }
          default:
            {
              hxc_l_value2_hf8c7b6cc30aa = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
              if (hxc_string_retain(hxc_l_value2_hf8c7b6cc30aa) != HXC_STATUS_OK)
              {
                abort();
              }
              break;
            }
        }
        hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n18 = hxc_l_value2_hf8c7b6cc30aa;
        hxc_l_tmp_managed_flow_owner_n16 = hxc_l_tmp_managed_flow_carrier_move_result_n18;
        struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n19 = hxc_l_view_h2d651d94384f;
        hxc_l_gc_roots[5] = (const void *)hxc_l_tmp_load_result_n19;
        if (hxc_l_tmp_load_result_n19 == NULL)
        {
          abort();
        }
        hxc_string hxc_l_tmp_load_result_n20 = hxc_l_value1_h2caf046e933d;
        hxc_string hxc_l_tmp_instance_call_result_n22 = hxc_caxecraft_content_RuntimeLevelPresentation_message(hxc_l_tmp_load_result_n19, hxc_l_tmp_load_result_n20, hxc_l_tmp_managed_flow_owner_n16);
        if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_value = hxc_l_tmp_instance_call_result_n22;
        hxc_l_noticeColor = (struct Color){ .r = 238, .g = 113, .b = 78, .a = 255 };
        if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n16) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_value1_h2caf046e933d) != HXC_STATUS_OK)
        {
          abort();
        }
      }
      else
      {
        if (hxc_l_feedback.hxc_inventoryFullReason == 2)
        {
          hxc_l_gc_roots[6] = (const void *)hxc_l_view_had7c983801a7.hxc_presentation;
          struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_view_hf98ab85fb830 = hxc_l_view_had7c983801a7.hxc_presentation;
          hxc_string hxc_l_tmp_call_result_n26 = hxc_caxecraft_app_GameplayMessage_gameplayMessageId(4);
          hxc_l_value1_hc5dea429de92 = hxc_l_tmp_call_result_n26;
          hxc_string hxc_l_value2_hf0900418a1d4 = { 0 };
          switch (hxc_l_locale) {
            case 0:
              {
                hxc_l_value2_hf0900418a1d4 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                if (hxc_string_retain(hxc_l_value2_hf0900418a1d4) != HXC_STATUS_OK)
                {
                  abort();
                }
                break;
              }
            case 1:
              {
                hxc_l_value2_hf0900418a1d4 = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                if (hxc_string_retain(hxc_l_value2_hf0900418a1d4) != HXC_STATUS_OK)
                {
                  abort();
                }
                break;
              }
            default:
              {
                hxc_l_value2_hf0900418a1d4 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                if (hxc_string_retain(hxc_l_value2_hf0900418a1d4) != HXC_STATUS_OK)
                {
                  abort();
                }
                break;
              }
          }
          hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n27 = hxc_l_value2_hf0900418a1d4;
          hxc_l_tmp_managed_flow_owner_n20 = hxc_l_tmp_managed_flow_carrier_move_result_n27;
          struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n28 = hxc_l_view_hf98ab85fb830;
          hxc_l_gc_roots[7] = (const void *)hxc_l_tmp_load_result_n28;
          if (hxc_l_tmp_load_result_n28 == NULL)
          {
            abort();
          }
          hxc_string hxc_l_tmp_load_result_n29 = hxc_l_value1_hc5dea429de92;
          hxc_string hxc_l_tmp_instance_call_result_n31 = hxc_caxecraft_content_RuntimeLevelPresentation_message(hxc_l_tmp_load_result_n28, hxc_l_tmp_load_result_n29, hxc_l_tmp_managed_flow_owner_n20);
          if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_l_value = hxc_l_tmp_instance_call_result_n31;
          hxc_l_noticeColor = (struct Color){ .r = 238, .g = 113, .b = 78, .a = 255 };
          if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n20) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_value1_hc5dea429de92) != HXC_STATUS_OK)
          {
            abort();
          }
        }
        else
        {
          if (hxc_l_feedback.hxc_inventoryFullReason == 3)
          {
            hxc_l_gc_roots[8] = (const void *)hxc_l_view_had7c983801a7.hxc_presentation;
            struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_view_hb876388c8631 = hxc_l_view_had7c983801a7.hxc_presentation;
            hxc_string hxc_l_tmp_call_result_n35 = hxc_caxecraft_app_GameplayMessage_gameplayMessageId(17);
            hxc_l_value1_hda9be92ba015 = hxc_l_tmp_call_result_n35;
            hxc_string hxc_l_value2_hcc9bc31e4a5d = { 0 };
            switch (hxc_l_locale) {
              case 0:
                {
                  hxc_l_value2_hcc9bc31e4a5d = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                  if (hxc_string_retain(hxc_l_value2_hcc9bc31e4a5d) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  break;
                }
              case 1:
                {
                  hxc_l_value2_hcc9bc31e4a5d = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                  if (hxc_string_retain(hxc_l_value2_hcc9bc31e4a5d) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  break;
                }
              default:
                {
                  hxc_l_value2_hcc9bc31e4a5d = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                  if (hxc_string_retain(hxc_l_value2_hcc9bc31e4a5d) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  break;
                }
            }
            hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n36 = hxc_l_value2_hcc9bc31e4a5d;
            hxc_l_tmp_managed_flow_owner_n24 = hxc_l_tmp_managed_flow_carrier_move_result_n36;
            struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n37 = hxc_l_view_hb876388c8631;
            hxc_l_gc_roots[9] = (const void *)hxc_l_tmp_load_result_n37;
            if (hxc_l_tmp_load_result_n37 == NULL)
            {
              abort();
            }
            hxc_string hxc_l_tmp_load_result_n38 = hxc_l_value1_hda9be92ba015;
            hxc_string hxc_l_tmp_instance_call_result_n40 = hxc_caxecraft_content_RuntimeLevelPresentation_message(hxc_l_tmp_load_result_n37, hxc_l_tmp_load_result_n38, hxc_l_tmp_managed_flow_owner_n24);
            if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_value = hxc_l_tmp_instance_call_result_n40;
            hxc_l_noticeColor = (struct Color){ .r = 238, .g = 113, .b = 78, .a = 255 };
            if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n24) != HXC_STATUS_OK)
            {
              abort();
            }
            if (hxc_string_release(&hxc_l_value1_hda9be92ba015) != HXC_STATUS_OK)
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
              hxc_string hxc_l_tmp_instance_call_result_n43 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_locale, (hxc_string){ (const uint8_t *)"place_blocked", 13, true, NULL });
              if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_l_value = hxc_l_tmp_instance_call_result_n43;
            }
            else
            {
              if (hxc_l_feedback.hxc_enemyDefeated)
              {
                hxc_l_gc_roots[10] = (const void *)hxc_l_view_had7c983801a7.hxc_presentation;
                struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_view_h09f15c767a86 = hxc_l_view_had7c983801a7.hxc_presentation;
                hxc_string hxc_l_tmp_call_result_n46 = hxc_caxecraft_app_GameplayMessage_gameplayMessageId(8);
                hxc_l_value1_h3adcca712f73 = hxc_l_tmp_call_result_n46;
                hxc_string hxc_l_value2_hb1008b39dde4 = { 0 };
                switch (hxc_l_locale) {
                  case 0:
                    {
                      hxc_l_value2_hb1008b39dde4 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                      if (hxc_string_retain(hxc_l_value2_hb1008b39dde4) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      break;
                    }
                  case 1:
                    {
                      hxc_l_value2_hb1008b39dde4 = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                      if (hxc_string_retain(hxc_l_value2_hb1008b39dde4) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      break;
                    }
                  default:
                    {
                      hxc_l_value2_hb1008b39dde4 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                      if (hxc_string_retain(hxc_l_value2_hb1008b39dde4) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      break;
                    }
                }
                hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n47 = hxc_l_value2_hb1008b39dde4;
                hxc_l_tmp_managed_flow_owner_n28 = hxc_l_tmp_managed_flow_carrier_move_result_n47;
                struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n48 = hxc_l_view_h09f15c767a86;
                hxc_l_gc_roots[11] = (const void *)hxc_l_tmp_load_result_n48;
                if (hxc_l_tmp_load_result_n48 == NULL)
                {
                  abort();
                }
                hxc_string hxc_l_tmp_load_result_n49 = hxc_l_value1_h3adcca712f73;
                hxc_string hxc_l_tmp_instance_call_result_n51 = hxc_caxecraft_content_RuntimeLevelPresentation_message(hxc_l_tmp_load_result_n48, hxc_l_tmp_load_result_n49, hxc_l_tmp_managed_flow_owner_n28);
                if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_l_value = hxc_l_tmp_instance_call_result_n51;
                if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n28) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_string_release(&hxc_l_value1_h3adcca712f73) != HXC_STATUS_OK)
                {
                  abort();
                }
              }
              else
              {
                if (hxc_l_feedback.hxc_strikeHit)
                {
                  hxc_l_gc_roots[12] = (const void *)hxc_l_view_had7c983801a7.hxc_presentation;
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_view_h5134351c2e31 = hxc_l_view_had7c983801a7.hxc_presentation;
                  hxc_string hxc_l_tmp_call_result_n54 = hxc_caxecraft_app_GameplayMessage_gameplayMessageId(5);
                  hxc_l_value1_h8083f5bebc62 = hxc_l_tmp_call_result_n54;
                  hxc_string hxc_l_value2_h17bd24f1b41c = { 0 };
                  switch (hxc_l_locale) {
                    case 0:
                      {
                        hxc_l_value2_h17bd24f1b41c = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                        if (hxc_string_retain(hxc_l_value2_h17bd24f1b41c) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        break;
                      }
                    case 1:
                      {
                        hxc_l_value2_h17bd24f1b41c = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                        if (hxc_string_retain(hxc_l_value2_h17bd24f1b41c) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        break;
                      }
                    default:
                      {
                        hxc_l_value2_h17bd24f1b41c = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                        if (hxc_string_retain(hxc_l_value2_h17bd24f1b41c) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        break;
                      }
                  }
                  hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n55 = hxc_l_value2_h17bd24f1b41c;
                  hxc_l_tmp_managed_flow_owner_n32 = hxc_l_tmp_managed_flow_carrier_move_result_n55;
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n56 = hxc_l_view_h5134351c2e31;
                  hxc_l_gc_roots[13] = (const void *)hxc_l_tmp_load_result_n56;
                  if (hxc_l_tmp_load_result_n56 == NULL)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_load_result_n57 = hxc_l_value1_h8083f5bebc62;
                  hxc_string hxc_l_tmp_instance_call_result_n59 = hxc_caxecraft_content_RuntimeLevelPresentation_message(hxc_l_tmp_load_result_n56, hxc_l_tmp_load_result_n57, hxc_l_tmp_managed_flow_owner_n32);
                  if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_l_value = hxc_l_tmp_instance_call_result_n59;
                  if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n32) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  if (hxc_string_release(&hxc_l_value1_h8083f5bebc62) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                }
                else
                {
                  if (hxc_l_feedback.hxc_pickedUp)
                  {
                    hxc_l_gc_roots[14] = (const void *)hxc_l_view_had7c983801a7.hxc_presentation;
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_view_h75a3f7eb81a2 = hxc_l_view_had7c983801a7.hxc_presentation;
                    int32_t hxc_l_tmp_record_field_load_result_n62 = hxc_l_feedback.hxc_pickupAmount;
                    int32_t hxc_l_tmp_conditional_result_n35 = 0;
                    if (hxc_l_tmp_record_field_load_result_n62 == 1)
                    {
                      hxc_l_tmp_conditional_result_n35 = 0;
                    }
                    else
                    {
                      hxc_l_tmp_conditional_result_n35 = 1;
                    }
                    hxc_string hxc_l_tmp_call_result_n64 = hxc_caxecraft_app_GameplayMessage_gameplayMessageId(hxc_l_tmp_conditional_result_n35);
                    hxc_l_value1_h97387eb0ca59 = hxc_l_tmp_call_result_n64;
                    hxc_string hxc_l_value2_h241f53fe4947 = { 0 };
                    switch (hxc_l_locale) {
                      case 0:
                        {
                          hxc_l_value2_h241f53fe4947 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                          if (hxc_string_retain(hxc_l_value2_h241f53fe4947) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          break;
                        }
                      case 1:
                        {
                          hxc_l_value2_h241f53fe4947 = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                          if (hxc_string_retain(hxc_l_value2_h241f53fe4947) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          break;
                        }
                      default:
                        {
                          hxc_l_value2_h241f53fe4947 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                          if (hxc_string_retain(hxc_l_value2_h241f53fe4947) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          break;
                        }
                    }
                    hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n65 = hxc_l_value2_h241f53fe4947;
                    hxc_l_tmp_managed_flow_owner_n37 = hxc_l_tmp_managed_flow_carrier_move_result_n65;
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n66 = hxc_l_view_h75a3f7eb81a2;
                    hxc_l_gc_roots[15] = (const void *)hxc_l_tmp_load_result_n66;
                    if (hxc_l_tmp_load_result_n66 == NULL)
                    {
                      abort();
                    }
                    hxc_string hxc_l_tmp_load_result_n67 = hxc_l_value1_h97387eb0ca59;
                    hxc_string hxc_l_tmp_instance_call_result_n69 = hxc_caxecraft_content_RuntimeLevelPresentation_message(hxc_l_tmp_load_result_n66, hxc_l_tmp_load_result_n67, hxc_l_tmp_managed_flow_owner_n37);
                    if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_l_value = hxc_l_tmp_instance_call_result_n69;
                    if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n37) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    if (hxc_string_release(&hxc_l_value1_h97387eb0ca59) != HXC_STATUS_OK)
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
                        hxc_l_gc_roots[16] = (const void *)hxc_l_view_had7c983801a7.hxc_presentation;
                        struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_view_h7a6faa6acb58 = hxc_l_view_had7c983801a7.hxc_presentation;
                        hxc_string hxc_l_tmp_call_result_n73 = hxc_caxecraft_app_GameplayMessage_gameplayMessageId(2);
                        hxc_l_value1_he19b33258afe = hxc_l_tmp_call_result_n73;
                        hxc_string hxc_l_value2_h5088edb47829 = { 0 };
                        switch (hxc_l_locale) {
                          case 0:
                            {
                              hxc_l_value2_h5088edb47829 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                              if (hxc_string_retain(hxc_l_value2_h5088edb47829) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              break;
                            }
                          case 1:
                            {
                              hxc_l_value2_h5088edb47829 = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                              if (hxc_string_retain(hxc_l_value2_h5088edb47829) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              break;
                            }
                          default:
                            {
                              hxc_l_value2_h5088edb47829 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                              if (hxc_string_retain(hxc_l_value2_h5088edb47829) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              break;
                            }
                        }
                        hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n74 = hxc_l_value2_h5088edb47829;
                        hxc_l_tmp_managed_flow_owner_n41 = hxc_l_tmp_managed_flow_carrier_move_result_n74;
                        struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n75 = hxc_l_view_h7a6faa6acb58;
                        hxc_l_gc_roots[17] = (const void *)hxc_l_tmp_load_result_n75;
                        if (hxc_l_tmp_load_result_n75 == NULL)
                        {
                          abort();
                        }
                        hxc_string hxc_l_tmp_load_result_n76 = hxc_l_value1_he19b33258afe;
                        hxc_string hxc_l_tmp_instance_call_result_n78 = hxc_caxecraft_content_RuntimeLevelPresentation_message(hxc_l_tmp_load_result_n75, hxc_l_tmp_load_result_n76, hxc_l_tmp_managed_flow_owner_n41);
                        if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        hxc_l_value = hxc_l_tmp_instance_call_result_n78;
                        if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n41) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        if (hxc_string_release(&hxc_l_value1_he19b33258afe) != HXC_STATUS_OK)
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
                          hxc_string hxc_l_tmp_instance_call_result_n80 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_locale, (hxc_string){ (const uint8_t *)"health_full", 11, true, NULL });
                          if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_l_value = hxc_l_tmp_instance_call_result_n80;
                        }
                        else
                        {
                          if (hxc_l_feedback.hxc_recoveryDecision == 3)
                          {
                            hxc_l_gc_roots[18] = (const void *)hxc_l_view_had7c983801a7.hxc_presentation;
                            struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_view_hada098523db1 = hxc_l_view_had7c983801a7.hxc_presentation;
                            hxc_string hxc_l_tmp_call_result_n83 = hxc_caxecraft_app_GameplayMessage_gameplayMessageId(13);
                            hxc_l_value1_hdc78f28de0b7 = hxc_l_tmp_call_result_n83;
                            hxc_string hxc_l_value2_h7e2f6d601602 = { 0 };
                            switch (hxc_l_locale) {
                              case 0:
                                {
                                  hxc_l_value2_h7e2f6d601602 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                                  if (hxc_string_retain(hxc_l_value2_h7e2f6d601602) != HXC_STATUS_OK)
                                  {
                                    abort();
                                  }
                                  break;
                                }
                              case 1:
                                {
                                  hxc_l_value2_h7e2f6d601602 = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                                  if (hxc_string_retain(hxc_l_value2_h7e2f6d601602) != HXC_STATUS_OK)
                                  {
                                    abort();
                                  }
                                  break;
                                }
                              default:
                                {
                                  hxc_l_value2_h7e2f6d601602 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                                  if (hxc_string_retain(hxc_l_value2_h7e2f6d601602) != HXC_STATUS_OK)
                                  {
                                    abort();
                                  }
                                  break;
                                }
                            }
                            hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n84 = hxc_l_value2_h7e2f6d601602;
                            hxc_l_tmp_managed_flow_owner_n45 = hxc_l_tmp_managed_flow_carrier_move_result_n84;
                            struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n85 = hxc_l_view_hada098523db1;
                            hxc_l_gc_roots[19] = (const void *)hxc_l_tmp_load_result_n85;
                            if (hxc_l_tmp_load_result_n85 == NULL)
                            {
                              abort();
                            }
                            hxc_string hxc_l_tmp_load_result_n86 = hxc_l_value1_hdc78f28de0b7;
                            hxc_string hxc_l_tmp_instance_call_result_n88 = hxc_caxecraft_content_RuntimeLevelPresentation_message(hxc_l_tmp_load_result_n85, hxc_l_tmp_load_result_n86, hxc_l_tmp_managed_flow_owner_n45);
                            if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            hxc_l_value = hxc_l_tmp_instance_call_result_n88;
                            if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n45) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            if (hxc_string_release(&hxc_l_value1_hdc78f28de0b7) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                          }
                        }
                      }
                    }
                    else
                    {
                      if (hxc_l_view_had7c983801a7.hxc_character.hxc_aquaticEquipmentVisible)
                      {
                        if (hxc_l_uiCatalog == NULL)
                        {
                          abort();
                        }
                        hxc_string hxc_l_tmp_instance_call_result_n91 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_locale, (hxc_string){ (const uint8_t *)"aquatic_gear_equipped", 21, true, NULL });
                        if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        hxc_l_value = hxc_l_tmp_instance_call_result_n91;
                      }
                      else
                      {
                        if (hxc_l_view_had7c983801a7.hxc_interactionPrompt != hxc_caxecraft_app_InteractionPrompt_NoInteractionPrompt)
                        {
                          int32_t hxc_l_tmp_conditional_result_n47 = 0;
                          if (hxc_l_view_had7c983801a7.hxc_interactionPrompt == hxc_caxecraft_app_InteractionPrompt_TalkInteractionPrompt)
                          {
                            hxc_l_tmp_conditional_result_n47 = 11;
                          }
                          else
                          {
                            hxc_l_tmp_conditional_result_n47 = 12;
                          }
                          int32_t hxc_l_message = hxc_l_tmp_conditional_result_n47;
                          hxc_l_gc_roots[20] = (const void *)hxc_l_view_had7c983801a7.hxc_presentation;
                          struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_view1 = hxc_l_view_had7c983801a7.hxc_presentation;
                          hxc_string hxc_l_tmp_call_result_n99 = hxc_caxecraft_app_GameplayMessage_gameplayMessageId(hxc_l_message);
                          hxc_l_value1_he084ec361f45 = hxc_l_tmp_call_result_n99;
                          hxc_string hxc_l_value2_h21076d5a15c0 = { 0 };
                          switch (hxc_l_locale) {
                            case 0:
                              {
                                hxc_l_value2_h21076d5a15c0 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                                if (hxc_string_retain(hxc_l_value2_h21076d5a15c0) != HXC_STATUS_OK)
                                {
                                  abort();
                                }
                                break;
                              }
                            case 1:
                              {
                                hxc_l_value2_h21076d5a15c0 = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                                if (hxc_string_retain(hxc_l_value2_h21076d5a15c0) != HXC_STATUS_OK)
                                {
                                  abort();
                                }
                                break;
                              }
                            default:
                              {
                                hxc_l_value2_h21076d5a15c0 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                                if (hxc_string_retain(hxc_l_value2_h21076d5a15c0) != HXC_STATUS_OK)
                                {
                                  abort();
                                }
                                break;
                              }
                          }
                          hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n100 = hxc_l_value2_h21076d5a15c0;
                          hxc_l_tmp_managed_flow_owner_n51 = hxc_l_tmp_managed_flow_carrier_move_result_n100;
                          struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n101 = hxc_l_view1;
                          hxc_l_gc_roots[21] = (const void *)hxc_l_tmp_load_result_n101;
                          if (hxc_l_tmp_load_result_n101 == NULL)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_load_result_n102 = hxc_l_value1_he084ec361f45;
                          hxc_string hxc_l_tmp_instance_call_result_n104 = hxc_caxecraft_content_RuntimeLevelPresentation_message(hxc_l_tmp_load_result_n101, hxc_l_tmp_load_result_n102, hxc_l_tmp_managed_flow_owner_n51);
                          if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_l_value = hxc_l_tmp_instance_call_result_n104;
                          if (hxc_l_view_had7c983801a7.hxc_promptDevice == 1)
                          {
                            hxc_string hxc_l_tmp_load_result_n106 = hxc_l_value;
                            if (hxc_l_uiCatalog == NULL)
                            {
                              abort();
                            }
                            hxc_string hxc_l_tmp_instance_call_result_n107 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_locale, (hxc_string){ (const uint8_t *)"interaction_control_gamepad", 27, true, NULL });
                            hxc_l_tmp_static_call_argument_1_owner_n52 = hxc_l_tmp_instance_call_result_n107;
                            hxc_string hxc_l_tmp_call_result_n109 = hxc_caxecraft_input_ControlPrompts_gamepadInteractionPrompt(hxc_l_tmp_load_result_n106, hxc_l_tmp_static_call_argument_1_owner_n52);
                            if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            hxc_l_value = hxc_l_tmp_call_result_n109;
                            if (hxc_string_release(&hxc_l_tmp_static_call_argument_1_owner_n52) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                          }
                          if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n51) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          if (hxc_string_release(&hxc_l_value1_he084ec361f45) != HXC_STATUS_OK)
                          {
                            abort();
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
  hxc_string hxc_l_tmp_load_result_n110 = hxc_l_value;
  if (hxc_l_tmp_load_result_n110.data == NULL)
  {
    abort();
  }
  int32_t hxc_l_tmp_string_length_result_n111;
  if (hxc_string_haxe_length(hxc_l_tmp_load_result_n110, &hxc_l_tmp_string_length_result_n111) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_l_tmp_string_length_result_n111 > 0)
  {
    struct hxc_caxecraft_app_HudRectangle hxc_l_tmp_static_call_argument_0_n53 = hxc_l_layout.hxc_action;
    hxc_string hxc_l_tmp_static_call_argument_1_n54 = hxc_l_value;
    int32_t hxc_l_tmp_conditional_result_n55 = 0;
    if (hxc_l_layout.hxc_compact)
    {
      hxc_l_tmp_conditional_result_n55 = 13;
    }
    else
    {
      hxc_l_tmp_conditional_result_n55 = 15;
    }
    int32_t hxc_l_tmp_static_call_argument_2_n56 = hxc_l_tmp_conditional_result_n55;
    struct Color hxc_l_tmp_static_call_argument_3_n57 = hxc_l_noticeColor;
    struct Color hxc_l_tmp_static_call_argument_4_n58 = (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 };
    int32_t hxc_l_tmp_conditional_result_n59 = 0;
    if (hxc_l_layout.hxc_compact)
    {
      hxc_l_tmp_conditional_result_n59 = 31;
    }
    else
    {
      hxc_l_tmp_conditional_result_n59 = 38;
    }
    int32_t hxc_l_tmp_conditional_load_result_n119 = hxc_l_tmp_conditional_result_n59;
    struct hxc_caxecraft_app_HudRectangle hxc_l_tmp_static_call_argument_0_load_result_n120 = hxc_l_tmp_static_call_argument_0_n53;
    hxc_string hxc_l_tmp_static_call_argument_1_load_result_n121 = hxc_l_tmp_static_call_argument_1_n54;
    int32_t hxc_l_tmp_static_call_argument_2_load_result_n122 = hxc_l_tmp_static_call_argument_2_n56;
    struct Color hxc_l_tmp_static_call_argument_3_load_result_n123 = hxc_l_tmp_static_call_argument_3_n57;
    hxc_caxecraft_app_CaxecraftApp_drawNoticePanel(hxc_l_tmp_static_call_argument_0_load_result_n120, hxc_l_tmp_static_call_argument_1_load_result_n121, hxc_l_tmp_static_call_argument_2_load_result_n122, hxc_l_tmp_static_call_argument_3_load_result_n123, hxc_l_tmp_static_call_argument_4_n58, hxc_l_tmp_conditional_load_result_n119, 2);
  }
  hxc_record_2726d081_destroy(&hxc_l_feedback);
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
    bool hxc_l_tmp_instance_call_result_n3 = hxc_caxecraft_app_RuntimeTextureAtlasCatalog_drawSprite(hxc_l_runtimeTextures, hxc_l_camera, hxc_l_asset, hxc_l_cellIndex, hxc_l_position, hxc_l_width, hxc_l_height);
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

void hxc_caxecraft_app_CaxecraftApp_drawConversation(struct hxc_caxecraft_app_HudView hxc_l_view, struct hxc_caxecraft_app_HudResources hxc_l_resources, struct hxc_caxecraft_app_RuntimeTextureAtlasCatalog *hxc_l_runtimeTextures, struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_uiCatalog, int32_t hxc_l_locale, int32_t hxc_l_width_h49db43bb231e, int32_t hxc_l_height_heca7dba5cdb0, struct Color hxc_l_color)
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
  hxc_string hxc_l_source_h2f51cd8e0fe1 = { 0 };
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
  struct hxc_caxecraft_app_HudModalLayout hxc_l_tmp_call_result_n6 = hxc_caxecraft_app_HudLayout_hudModalLayout(hxc_l_width_h49db43bb231e, hxc_l_height_heca7dba5cdb0, false);
  struct hxc_caxecraft_app_HudModalLayout hxc_l_layout = hxc_l_tmp_call_result_n6;
  struct hxc_caxecraft_app_HudRectangle hxc_l_panel = hxc_l_layout.hxc_conversation;
  struct hxc_caxecraft_app_HudRectangle hxc_l_portrait = hxc_l_layout.hxc_conversationPortrait;
  struct hxc_caxecraft_app_HudRectangle hxc_l_textArea = hxc_l_layout.hxc_conversationText;
  struct hxc_caxecraft_app_HudRectangle hxc_l_help = hxc_l_layout.hxc_conversationHelp;
  int32_t hxc_l_x_h529783fbc328 = hxc_l_panel.hxc_x;
  int32_t hxc_l_y_h0d9990740306 = hxc_l_panel.hxc_y;
  int32_t hxc_l_width_hc0e9e7fff856 = hxc_l_panel.hxc_width;
  int32_t hxc_l_height_h282721d424e8 = hxc_l_panel.hxc_height;
  struct Color hxc_l_this1_h34b315165e01 = (struct Color){ .r = 15, .g = 27, .b = 39, .a = 220 };
  int32_t hxc_l_tmp_load_result_n16 = hxc_l_x_h529783fbc328;
  int32_t hxc_l_tmp_load_result_n17 = hxc_l_y_h0d9990740306;
  int32_t hxc_l_tmp_load_result_n18 = hxc_l_width_hc0e9e7fff856;
  int32_t hxc_l_tmp_load_result_n19 = hxc_l_height_h282721d424e8;
  DrawRectangle((int32_t)hxc_l_tmp_load_result_n16, (int32_t)hxc_l_tmp_load_result_n17, (int32_t)hxc_l_tmp_load_result_n18, (int32_t)hxc_l_tmp_load_result_n19, hxc_l_this1_h34b315165e01);
  int32_t hxc_l_x_he8e0f18b75b2 = hxc_l_panel.hxc_x;
  int32_t hxc_l_y_hbdaa955fdc44 = hxc_l_panel.hxc_y;
  int32_t hxc_l_width_h0ebc221dd350 = hxc_l_panel.hxc_width;
  int32_t hxc_l_height_hefff70c4dbc7 = hxc_l_panel.hxc_height;
  struct Color hxc_l_this1_h197cbd960f36 = (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 };
  int32_t hxc_l_tmp_load_result_n26 = hxc_l_x_he8e0f18b75b2;
  int32_t hxc_l_tmp_load_result_n27 = hxc_l_y_hbdaa955fdc44;
  int32_t hxc_l_tmp_load_result_n28 = hxc_l_width_h0ebc221dd350;
  int32_t hxc_l_tmp_load_result_n29 = hxc_l_height_hefff70c4dbc7;
  DrawRectangleLines((int32_t)hxc_l_tmp_load_result_n26, (int32_t)hxc_l_tmp_load_result_n27, (int32_t)hxc_l_tmp_load_result_n28, (int32_t)hxc_l_tmp_load_result_n29, hxc_l_this1_h197cbd960f36);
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
    int32_t hxc_l_x_he5656ee09e2c = hxc_l_portrait.hxc_x;
    int32_t hxc_l_y_h862022a869ab = hxc_l_portrait.hxc_y;
    int32_t hxc_l_width_h98a662ff5176 = hxc_l_portrait.hxc_width;
    int32_t hxc_l_height_h58ebf544dabb = hxc_l_portrait.hxc_height;
    struct Color hxc_l_this1_h3ab0f6fdc1bd = (struct Color){ .r = 126, .g = 190, .b = 201, .a = 255 };
    int32_t hxc_l_tmp_load_result_n56 = hxc_l_x_he5656ee09e2c;
    int32_t hxc_l_tmp_load_result_n57 = hxc_l_y_h862022a869ab;
    int32_t hxc_l_tmp_load_result_n58 = hxc_l_width_h98a662ff5176;
    int32_t hxc_l_tmp_load_result_n59 = hxc_l_height_h58ebf544dabb;
    DrawRectangle((int32_t)hxc_l_tmp_load_result_n56, (int32_t)hxc_l_tmp_load_result_n57, (int32_t)hxc_l_tmp_load_result_n58, (int32_t)hxc_l_tmp_load_result_n59, hxc_l_this1_h3ab0f6fdc1bd);
    int32_t hxc_l_x_hf2c5f4ad6727 = hxc_l_portrait.hxc_x;
    int32_t hxc_l_y_haa0e17dbcf7c = hxc_l_portrait.hxc_y;
    int32_t hxc_l_width_hb730f5925f3d = hxc_l_portrait.hxc_width;
    int32_t hxc_l_height_h44f5b0b97f92 = hxc_l_portrait.hxc_height;
    struct Color hxc_l_this1_h8d09a947b7f3 = (struct Color){ .r = 228, .g = 239, .b = 227, .a = 255 };
    int32_t hxc_l_tmp_load_result_n66 = hxc_l_x_hf2c5f4ad6727;
    int32_t hxc_l_tmp_load_result_n67 = hxc_l_y_haa0e17dbcf7c;
    int32_t hxc_l_tmp_load_result_n68 = hxc_l_width_hb730f5925f3d;
    int32_t hxc_l_tmp_load_result_n69 = hxc_l_height_h44f5b0b97f92;
    DrawRectangleLines((int32_t)hxc_l_tmp_load_result_n66, (int32_t)hxc_l_tmp_load_result_n67, (int32_t)hxc_l_tmp_load_result_n68, (int32_t)hxc_l_tmp_load_result_n69, hxc_l_this1_h8d09a947b7f3);
  }
  bool hxc_l_tmp_string_null_equality_result_n40 = hxc_l_view.hxc_conversationSpeaker.data == NULL;
  if (hxc_l_tmp_string_null_equality_result_n40)
  {
    int32_t hxc_l_x_he3bc6b7d5493 = hxc_l_textArea.hxc_x;
    int32_t hxc_l_y_h847752be6a38 = hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 18);
    struct Color hxc_l_this1_h22625ff20419 = (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 };
    if (hxc_l_uiCatalog == NULL)
    {
      abort();
    }
    hxc_string hxc_l_tmp_instance_call_result_n76 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_locale, (hxc_string){ (const uint8_t *)"conversation_narrator", 21, true, NULL });
    hxc_l_tmp_cstring_arg_owner_owner_n44 = hxc_l_tmp_instance_call_result_n76;
    hxc_string hxc_l_tmp_cstring_arg_owner_borrow_result_n77 = hxc_l_tmp_cstring_arg_owner_owner_n44;
    int32_t hxc_l_tmp_load_result_n78 = hxc_l_x_he3bc6b7d5493;
    int32_t hxc_l_tmp_load_result_n79 = hxc_l_y_h847752be6a38;
    struct Color hxc_l_tmp_load_result_n80 = hxc_l_this1_h22625ff20419;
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
    int32_t hxc_l_x_hcec7db9fd345 = hxc_l_textArea.hxc_x;
    int32_t hxc_l_y_had79758b0aad = hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 18);
    struct Color hxc_l_this1_hc7020ae89dc5 = (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 };
    hxc_string hxc_l_tmp_load_result_n91 = hxc_l_text;
    int32_t hxc_l_tmp_load_result_n92 = hxc_l_x_hcec7db9fd345;
    int32_t hxc_l_tmp_load_result_n93 = hxc_l_y_had79758b0aad;
    struct Color hxc_l_tmp_load_result_n94 = hxc_l_this1_hc7020ae89dc5;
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
  hxc_string hxc_l_source_h58ae44e0ff6d = { 0 };
  switch (hxc_l_locale) {
    case 0:
      {
        hxc_l_source_h58ae44e0ff6d = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
        if (hxc_string_retain(hxc_l_source_h58ae44e0ff6d) != HXC_STATUS_OK)
        {
          abort();
        }
        break;
      }
    case 1:
      {
        hxc_l_source_h58ae44e0ff6d = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
        if (hxc_string_retain(hxc_l_source_h58ae44e0ff6d) != HXC_STATUS_OK)
        {
          abort();
        }
        break;
      }
    default:
      {
        hxc_l_source_h58ae44e0ff6d = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
        if (hxc_string_retain(hxc_l_source_h58ae44e0ff6d) != HXC_STATUS_OK)
        {
          abort();
        }
        break;
      }
  }
  hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n100 = hxc_l_source_h58ae44e0ff6d;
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
  hxc_l_source_h2f51cd8e0fe1 = hxc_l_tmp_instance_call_result_n105;
  struct hxc_optional_caxecraft_app_ConversationState hxc_l_tmp_load_result_n106 = hxc_l_conversation;
  if (!hxc_l_tmp_load_result_n106.hxc_has_value)
  {
    abort();
  }
  hxc_string hxc_l_tmp_load_result_n109 = hxc_l_source_h2f51cd8e0fe1;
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
    hxc_string hxc_l_tmp_load_result_n114 = hxc_l_source_h2f51cd8e0fe1;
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
  hxc_string hxc_l_tmp_load_result_n117 = hxc_l_source_h2f51cd8e0fe1;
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
  hxc_string hxc_l_tmp_static_call_argument_0_n63 = hxc_l_source_h2f51cd8e0fe1;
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
  int32_t hxc_l_x_hc6037cb8127a = hxc_i32_subtract_wrapping(hxc_i32_add_wrapping(hxc_l_tmp_record_field_load_result_n162, hxc_l_panel.hxc_width), 52);
  int32_t hxc_l_y_h520dc3750dc2 = hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 18);
  int32_t hxc_l_tmp_load_result_n165 = hxc_l_x_hc6037cb8127a;
  int32_t hxc_l_tmp_load_result_n166 = hxc_l_y_h520dc3750dc2;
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
  int32_t hxc_l_x_h78548d8ec34b = hxc_l_help.hxc_x;
  int32_t hxc_l_y_h6be62deb16d3 = hxc_l_help.hxc_y;
  if (hxc_l_uiCatalog == NULL)
  {
    abort();
  }
  hxc_string hxc_l_tmp_instance_call_result_n178 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_locale, hxc_l_message);
  hxc_l_tmp_cstring_arg_owner_owner_n77 = hxc_l_tmp_instance_call_result_n178;
  hxc_string hxc_l_tmp_cstring_arg_owner_borrow_result_n179 = hxc_l_tmp_cstring_arg_owner_owner_n77;
  int32_t hxc_l_tmp_load_result_n180 = hxc_l_x_h78548d8ec34b;
  int32_t hxc_l_tmp_load_result_n181 = hxc_l_y_h6be62deb16d3;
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
  if (hxc_string_release(&hxc_l_source_h2f51cd8e0fe1) != HXC_STATUS_OK)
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

void hxc_caxecraft_app_CaxecraftApp_drawDefeat(struct hxc_caxecraft_app_HudView hxc_l_view, struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_uiCatalog, int32_t hxc_l_width_h60a1448994af, int32_t hxc_l_height_hb1e418ed762f, struct Color hxc_l_color)
{
  const void *volatile hxc_l_gc_roots[2] = { NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_view.hxc_presentation;
  hxc_l_gc_roots[1] = (const void *)hxc_l_uiCatalog;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 2, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  struct hxc_caxecraft_app_HudModalLayout hxc_l_tmp_call_result_n0 = hxc_caxecraft_app_HudLayout_hudModalLayout(hxc_l_width_h60a1448994af, hxc_l_height_hb1e418ed762f, false);
  struct hxc_caxecraft_app_HudRectangle hxc_l_panel = hxc_l_tmp_call_result_n0.hxc_defeat;
  int32_t hxc_l_x_h89aeb95d01ea = hxc_l_panel.hxc_x;
  int32_t hxc_l_y_hef8d50e917bd = hxc_l_panel.hxc_y;
  int32_t hxc_l_width_hf7d718eaa9bd = hxc_l_panel.hxc_width;
  int32_t hxc_l_height_h1a7c8be69b54 = hxc_l_panel.hxc_height;
  struct Color hxc_l_this1_h23e62268ab74 = (struct Color){ .r = 15, .g = 27, .b = 39, .a = 220 };
  int32_t hxc_l_tmp_load_result_n7 = hxc_l_x_h89aeb95d01ea;
  int32_t hxc_l_tmp_load_result_n8 = hxc_l_y_hef8d50e917bd;
  int32_t hxc_l_tmp_load_result_n9 = hxc_l_width_hf7d718eaa9bd;
  int32_t hxc_l_tmp_load_result_n10 = hxc_l_height_h1a7c8be69b54;
  DrawRectangle((int32_t)hxc_l_tmp_load_result_n7, (int32_t)hxc_l_tmp_load_result_n8, (int32_t)hxc_l_tmp_load_result_n9, (int32_t)hxc_l_tmp_load_result_n10, hxc_l_this1_h23e62268ab74);
  int32_t hxc_l_x_hcb27508f1e17 = hxc_l_panel.hxc_x;
  int32_t hxc_l_y_h4c13ea19c595 = hxc_l_panel.hxc_y;
  int32_t hxc_l_width_he03f8eb69dd4 = hxc_l_panel.hxc_width;
  int32_t hxc_l_height_hbac466b76f33 = hxc_l_panel.hxc_height;
  struct Color hxc_l_this1_h1dc217cbb523 = (struct Color){ .r = 218, .g = 65, .b = 72, .a = 255 };
  int32_t hxc_l_tmp_load_result_n17 = hxc_l_x_hcb27508f1e17;
  int32_t hxc_l_tmp_load_result_n18 = hxc_l_y_h4c13ea19c595;
  int32_t hxc_l_tmp_load_result_n19 = hxc_l_width_he03f8eb69dd4;
  int32_t hxc_l_tmp_load_result_n20 = hxc_l_height_hbac466b76f33;
  DrawRectangleLines((int32_t)hxc_l_tmp_load_result_n17, (int32_t)hxc_l_tmp_load_result_n18, (int32_t)hxc_l_tmp_load_result_n19, (int32_t)hxc_l_tmp_load_result_n20, hxc_l_this1_h1dc217cbb523);
  int32_t hxc_l_x_h8ce8426d1020 = hxc_i32_add_wrapping(hxc_l_panel.hxc_x, 28);
  int32_t hxc_l_y_h2b11938a7ce6 = hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 32);
  if (hxc_l_uiCatalog == NULL)
  {
    abort();
  }
  hxc_string hxc_l_tmp_instance_call_result_n25 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_view.hxc_locale, (hxc_string){ (const uint8_t *)"player_fallen", 13, true, NULL });
  hxc_string hxc_l_tmp_cstring_arg_owner_owner_n18 = hxc_l_tmp_instance_call_result_n25;
  hxc_string hxc_l_tmp_cstring_arg_owner_borrow_result_n26 = hxc_l_tmp_cstring_arg_owner_owner_n18;
  int32_t hxc_l_tmp_load_result_n27 = hxc_l_x_h8ce8426d1020;
  int32_t hxc_l_tmp_load_result_n28 = hxc_l_y_h2b11938a7ce6;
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
  int32_t hxc_l_x_ha9e5272bae74 = hxc_i32_add_wrapping(hxc_l_panel.hxc_x, 28);
  int32_t hxc_l_y_h16249d193f29 = hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 84);
  struct Color hxc_l_this1_hb0974f94662a = (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 };
  int32_t hxc_l_tmp_load_result_n36 = hxc_l_locale;
  hxc_string hxc_l_tmp_instance_call_result_n38 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_tmp_load_result_n36, hxc_l_message);
  hxc_string hxc_l_tmp_cstring_arg_owner_owner_n24 = hxc_l_tmp_instance_call_result_n38;
  hxc_string hxc_l_tmp_cstring_arg_owner_borrow_result_n39 = hxc_l_tmp_cstring_arg_owner_owner_n24;
  int32_t hxc_l_tmp_load_result_n40 = hxc_l_x_ha9e5272bae74;
  int32_t hxc_l_tmp_load_result_n41 = hxc_l_y_h16249d193f29;
  struct Color hxc_l_tmp_load_result_n42 = hxc_l_this1_hb0974f94662a;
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
  int32_t hxc_l_x_h530c5340dc34 = hxc_l_panel.hxc_x;
  int32_t hxc_l_y_h7e731b331d6a = hxc_l_panel.hxc_y;
  int32_t hxc_l_width_he345911ddd1e = hxc_l_panel.hxc_width;
  int32_t hxc_l_height_h4fcc5905e824 = hxc_l_panel.hxc_height;
  struct Color hxc_l_this1_h74e09a6d8f15 = (struct Color){ .r = 15, .g = 27, .b = 39, .a = 220 };
  int32_t hxc_l_tmp_load_result_n7 = hxc_l_x_h530c5340dc34;
  int32_t hxc_l_tmp_load_result_n8 = hxc_l_y_h7e731b331d6a;
  int32_t hxc_l_tmp_load_result_n9 = hxc_l_width_he345911ddd1e;
  int32_t hxc_l_tmp_load_result_n10 = hxc_l_height_h4fcc5905e824;
  DrawRectangle((int32_t)hxc_l_tmp_load_result_n7, (int32_t)hxc_l_tmp_load_result_n8, (int32_t)hxc_l_tmp_load_result_n9, (int32_t)hxc_l_tmp_load_result_n10, hxc_l_this1_h74e09a6d8f15);
  int32_t hxc_l_x_h21c4b21eb1c3 = hxc_l_panel.hxc_x;
  int32_t hxc_l_y_hb7e4b38d3622 = hxc_l_panel.hxc_y;
  int32_t hxc_l_width_h56895f49c9aa = hxc_l_panel.hxc_width;
  int32_t hxc_l_height_hee04e86beb60 = hxc_l_panel.hxc_height;
  struct Color hxc_l_this1_he811b2ee9a35 = (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 };
  int32_t hxc_l_tmp_load_result_n17 = hxc_l_x_h21c4b21eb1c3;
  int32_t hxc_l_tmp_load_result_n18 = hxc_l_y_hb7e4b38d3622;
  int32_t hxc_l_tmp_load_result_n19 = hxc_l_width_h56895f49c9aa;
  int32_t hxc_l_tmp_load_result_n20 = hxc_l_height_hee04e86beb60;
  DrawRectangleLines((int32_t)hxc_l_tmp_load_result_n17, (int32_t)hxc_l_tmp_load_result_n18, (int32_t)hxc_l_tmp_load_result_n19, (int32_t)hxc_l_tmp_load_result_n20, hxc_l_this1_he811b2ee9a35);
  int32_t hxc_l_x_hbbc4a6bdb51f = hxc_i32_add_wrapping(hxc_l_panel.hxc_x, 10);
  int32_t hxc_l_y_h4450daedcc81 = hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 8);
  if (hxc_l_uiCatalog == NULL)
  {
    abort();
  }
  hxc_string hxc_l_tmp_instance_call_result_n24 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_locale, (hxc_string){ (const uint8_t *)"debug_visible", 13, true, NULL });
  hxc_string hxc_l_tmp_cstring_arg_owner_owner_n19 = hxc_l_tmp_instance_call_result_n24;
  hxc_string hxc_l_tmp_cstring_arg_owner_borrow_result_n25 = hxc_l_tmp_cstring_arg_owner_owner_n19;
  int32_t hxc_l_tmp_load_result_n26 = hxc_l_x_hbbc4a6bdb51f;
  int32_t hxc_l_tmp_load_result_n27 = hxc_l_y_h4450daedcc81;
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
  int32_t hxc_l_x_h5cd8a069acea = hxc_i32_add_wrapping(hxc_l_panel.hxc_x, 162);
  int32_t hxc_l_y_hf63faf0c478a = hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 8);
  hxc_string hxc_l_tmp_instance_call_result_n35 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_locale, (hxc_string){ (const uint8_t *)"debug_draws", 11, true, NULL });
  hxc_string hxc_l_tmp_cstring_arg_owner_owner_n22 = hxc_l_tmp_instance_call_result_n35;
  hxc_string hxc_l_tmp_cstring_arg_owner_borrow_result_n36 = hxc_l_tmp_cstring_arg_owner_owner_n22;
  int32_t hxc_l_tmp_load_result_n37 = hxc_l_x_h5cd8a069acea;
  int32_t hxc_l_tmp_load_result_n38 = hxc_l_y_hf63faf0c478a;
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
  int32_t hxc_l_x_h9fb0cc525eda = hxc_i32_add_wrapping(hxc_l_panel.hxc_x, 10);
  int32_t hxc_l_y_h34798bc25896 = hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 32);
  hxc_string hxc_l_tmp_instance_call_result_n46 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_locale, (hxc_string){ (const uint8_t *)"debug_frame", 11, true, NULL });
  hxc_string hxc_l_tmp_cstring_arg_owner_owner_n25 = hxc_l_tmp_instance_call_result_n46;
  hxc_string hxc_l_tmp_cstring_arg_owner_borrow_result_n47 = hxc_l_tmp_cstring_arg_owner_owner_n25;
  int32_t hxc_l_tmp_load_result_n48 = hxc_l_x_h9fb0cc525eda;
  int32_t hxc_l_tmp_load_result_n49 = hxc_l_y_h34798bc25896;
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
  int32_t hxc_l_x_h23bfa12afc7e = hxc_i32_add_wrapping(hxc_l_panel.hxc_x, 164);
  int32_t hxc_l_y_hf6e414a24ebc = hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 32);
  hxc_string hxc_l_tmp_instance_call_result_n56 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_locale, (hxc_string){ (const uint8_t *)"debug_tick", 10, true, NULL });
  hxc_string hxc_l_tmp_cstring_arg_owner_owner_n28 = hxc_l_tmp_instance_call_result_n56;
  hxc_string hxc_l_tmp_cstring_arg_owner_borrow_result_n57 = hxc_l_tmp_cstring_arg_owner_owner_n28;
  int32_t hxc_l_tmp_load_result_n58 = hxc_l_x_h23bfa12afc7e;
  int32_t hxc_l_tmp_load_result_n59 = hxc_l_y_hf6e414a24ebc;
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

void hxc_caxecraft_app_CaxecraftApp_drawEnemyAlert(struct hxc_caxecraft_app_HudView hxc_l_view_h271620f5f9f4, struct hxc_caxecraft_app_HudLayout hxc_l_layout, int32_t hxc_l_locale, struct Color hxc_l_color)
{
  const void *volatile hxc_l_gc_roots[3] = { NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_view_h271620f5f9f4.hxc_presentation;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 3, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_value_h8c382c754137 = { 0 };
  hxc_string hxc_l_value_h0e26bbc2e720 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n9 = { 0 };
  int32_t hxc_l_message = 7;
  struct Color hxc_l_border = (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 };
  switch (hxc_l_view_h271620f5f9f4.hxc_enemyAlert) {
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
  hxc_l_gc_roots[1] = (const void *)hxc_l_view_h271620f5f9f4.hxc_presentation;
  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_view_h21c38da7d400 = hxc_l_view_h271620f5f9f4.hxc_presentation;
  hxc_string hxc_l_tmp_call_result_n6 = hxc_caxecraft_app_GameplayMessage_gameplayMessageId(hxc_l_message);
  hxc_l_value_h0e26bbc2e720 = hxc_l_tmp_call_result_n6;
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
  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n8 = hxc_l_view_h21c38da7d400;
  hxc_l_gc_roots[2] = (const void *)hxc_l_tmp_load_result_n8;
  if (hxc_l_tmp_load_result_n8 == NULL)
  {
    abort();
  }
  hxc_string hxc_l_tmp_load_result_n9 = hxc_l_value_h0e26bbc2e720;
  hxc_string hxc_l_tmp_instance_call_result_n11 = hxc_caxecraft_content_RuntimeLevelPresentation_message(hxc_l_tmp_load_result_n8, hxc_l_tmp_load_result_n9, hxc_l_tmp_managed_flow_owner_n9);
  hxc_l_value_h8c382c754137 = hxc_l_tmp_instance_call_result_n11;
  hxc_string hxc_l_tmp_load_result_n12 = hxc_l_value_h8c382c754137;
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
    if (hxc_string_release(&hxc_l_value_h8c382c754137) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n9) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_value_h0e26bbc2e720) != HXC_STATUS_OK)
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
  hxc_string hxc_l_tmp_static_call_argument_1_n12 = hxc_l_value_h8c382c754137;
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
  if (hxc_string_release(&hxc_l_value_h8c382c754137) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n9) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_string_release(&hxc_l_value_h0e26bbc2e720) != HXC_STATUS_OK)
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
  hxc_string hxc_l_text = { 0 };
  hxc_string hxc_l_message = { 0 };
  hxc_string hxc_l_tmp_cstring_arg_owner_owner_n29 = { 0 };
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
  int32_t hxc_l_x_h27f645b2ba29 = hxc_l_panel.hxc_x;
  int32_t hxc_l_y_h9a00f26d5d65 = hxc_l_panel.hxc_y;
  int32_t hxc_l_width1_hfa276ec07900 = hxc_l_panel.hxc_width;
  int32_t hxc_l_height1_h3588d0b94df9 = hxc_l_panel.hxc_height;
  struct Color hxc_l_this1_he6c124d97f60 = (struct Color){ .r = 15, .g = 27, .b = 39, .a = 220 };
  int32_t hxc_l_tmp_load_result_n13 = hxc_l_x_h27f645b2ba29;
  int32_t hxc_l_tmp_load_result_n14 = hxc_l_y_h9a00f26d5d65;
  int32_t hxc_l_tmp_load_result_n15 = hxc_l_width1_hfa276ec07900;
  int32_t hxc_l_tmp_load_result_n16 = hxc_l_height1_h3588d0b94df9;
  DrawRectangle((int32_t)hxc_l_tmp_load_result_n13, (int32_t)hxc_l_tmp_load_result_n14, (int32_t)hxc_l_tmp_load_result_n15, (int32_t)hxc_l_tmp_load_result_n16, hxc_l_this1_he6c124d97f60);
  int32_t hxc_l_x_hcf96cfa1c441 = hxc_l_panel.hxc_x;
  int32_t hxc_l_y_h4ba32edc647f = hxc_l_panel.hxc_y;
  int32_t hxc_l_width1_hd3db1c7e1863 = hxc_l_panel.hxc_width;
  int32_t hxc_l_height1_hea7f93cd3858 = hxc_l_panel.hxc_height;
  struct Color hxc_l_this1_hec38102ff10f = (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 };
  int32_t hxc_l_tmp_load_result_n23 = hxc_l_x_hcf96cfa1c441;
  int32_t hxc_l_tmp_load_result_n24 = hxc_l_y_h4ba32edc647f;
  int32_t hxc_l_tmp_load_result_n25 = hxc_l_width1_hd3db1c7e1863;
  int32_t hxc_l_tmp_load_result_n26 = hxc_l_height1_hea7f93cd3858;
  DrawRectangleLines((int32_t)hxc_l_tmp_load_result_n23, (int32_t)hxc_l_tmp_load_result_n24, (int32_t)hxc_l_tmp_load_result_n25, (int32_t)hxc_l_tmp_load_result_n26, hxc_l_this1_hec38102ff10f);
  int32_t hxc_l_x_h99774477fa7e = hxc_i32_add_wrapping(hxc_l_panel.hxc_x, 30);
  int32_t hxc_l_y_h77f6341e8e7a = hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 18);
  if (hxc_l_uiCatalog == NULL)
  {
    abort();
  }
  hxc_string hxc_l_tmp_instance_call_result_n31 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_view.hxc_locale, (hxc_string){ (const uint8_t *)"pause_title", 11, true, NULL });
  hxc_l_tmp_cstring_arg_owner_owner_n20 = hxc_l_tmp_instance_call_result_n31;
  hxc_string hxc_l_tmp_cstring_arg_owner_borrow_result_n32 = hxc_l_tmp_cstring_arg_owner_owner_n20;
  int32_t hxc_l_tmp_load_result_n33 = hxc_l_x_h99774477fa7e;
  int32_t hxc_l_tmp_load_result_n34 = hxc_l_y_h77f6341e8e7a;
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
  if (hxc_l_hasJournal)
  {
    hxc_l_text = hxc_l_view.hxc_journalTitle;
    if (hxc_string_retain(hxc_l_text) != HXC_STATUS_OK)
    {
      abort();
    }
    int32_t hxc_l_x_h129c38266fa8 = hxc_i32_add_wrapping(hxc_l_panel.hxc_x, 30);
    int32_t hxc_l_y_h25b569dde1a4 = hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 68);
    struct Color hxc_l_this1_h02655afae42f = (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 };
    hxc_string hxc_l_tmp_load_result_n41 = hxc_l_text;
    int32_t hxc_l_tmp_load_result_n42 = hxc_l_x_h129c38266fa8;
    int32_t hxc_l_tmp_load_result_n43 = hxc_l_y_h25b569dde1a4;
    struct Color hxc_l_tmp_load_result_n44 = hxc_l_this1_h02655afae42f;
    hxc_call_cstring hxc_l_tmp_string_prepare_cstring_result_n45 = HXC_CALL_CSTRING_INITIALIZER;
    if (hxc_string_prepare_call_cstring(&hxc_l_tmp_load_result_n41, hxc_default_allocator(), &hxc_l_tmp_string_prepare_cstring_result_n45) != HXC_STATUS_OK)
    {
      abort();
    }
    DrawText(hxc_l_tmp_string_prepare_cstring_result_n45.data, (int32_t)hxc_l_tmp_load_result_n42, (int32_t)hxc_l_tmp_load_result_n43, (int32_t)18, hxc_l_tmp_load_result_n44);
    if (hxc_call_cstring_dispose(&hxc_l_tmp_string_prepare_cstring_result_n45) != HXC_STATUS_OK)
    {
      abort();
    }
    int32_t hxc_l_tmp_record_field_load_result_n47 = hxc_l_panel.hxc_x;
    int32_t hxc_l_tmp_record_field_load_result_n48 = hxc_l_panel.hxc_y;
    hxc_caxecraft_app_CaxecraftApp_drawWrappedText(hxc_l_view.hxc_journalBody, hxc_i32_add_wrapping(hxc_l_tmp_record_field_load_result_n47, 30), hxc_i32_add_wrapping(hxc_l_tmp_record_field_load_result_n48, 104), 16, hxc_i32_subtract_wrapping(hxc_l_panel.hxc_width, 60) / 8, 22, 3, hxc_l_color);
    if (hxc_string_release(&hxc_l_text) != HXC_STATUS_OK)
    {
      abort();
    }
  }
  int32_t hxc_l_locale = hxc_l_view.hxc_locale;
  hxc_string hxc_l_tmp_call_result_n52 = hxc_caxecraft_input_ControlPrompts_pauseHelpMessage(hxc_l_view.hxc_promptDevice);
  hxc_l_message = hxc_l_tmp_call_result_n52;
  int32_t hxc_l_x_h16df33b1d29e = hxc_i32_add_wrapping(hxc_l_panel.hxc_x, 30);
  int32_t hxc_l_tmp_record_field_load_result_n54 = hxc_l_panel.hxc_y;
  int32_t hxc_l_y_h87506740df88 = hxc_i32_subtract_wrapping(hxc_i32_add_wrapping(hxc_l_tmp_record_field_load_result_n54, hxc_l_panel.hxc_height), 34);
  int32_t hxc_l_tmp_load_result_n56 = hxc_l_locale;
  hxc_string hxc_l_tmp_instance_call_result_n58 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_tmp_load_result_n56, hxc_l_message);
  hxc_l_tmp_cstring_arg_owner_owner_n29 = hxc_l_tmp_instance_call_result_n58;
  hxc_string hxc_l_tmp_cstring_arg_owner_borrow_result_n59 = hxc_l_tmp_cstring_arg_owner_owner_n29;
  int32_t hxc_l_tmp_load_result_n60 = hxc_l_x_h16df33b1d29e;
  int32_t hxc_l_tmp_load_result_n61 = hxc_l_y_h87506740df88;
  hxc_call_cstring hxc_l_tmp_string_prepare_cstring_result_n62 = HXC_CALL_CSTRING_INITIALIZER;
  if (hxc_string_prepare_call_cstring(&hxc_l_tmp_cstring_arg_owner_borrow_result_n59, hxc_default_allocator(), &hxc_l_tmp_string_prepare_cstring_result_n62) != HXC_STATUS_OK)
  {
    abort();
  }
  DrawText(hxc_l_tmp_string_prepare_cstring_result_n62.data, (int32_t)hxc_l_tmp_load_result_n60, (int32_t)hxc_l_tmp_load_result_n61, (int32_t)16, hxc_l_color);
  if (hxc_call_cstring_dispose(&hxc_l_tmp_string_prepare_cstring_result_n62) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_record_field_project_n64 = hxc_l_view.hxc_feedback.hxc_leaveLevelHelp;
  if (hxc_l_tmp_record_field_project_n64.data == NULL)
  {
    abort();
  }
  int32_t hxc_l_tmp_string_length_result_n65;
  if (hxc_string_haxe_length(hxc_l_tmp_record_field_project_n64, &hxc_l_tmp_string_length_result_n65) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_l_tmp_string_length_result_n65 > 0)
  {
    struct hxc_caxecraft_app_HudModalLayout hxc_l_tmp_call_result_n67 = hxc_caxecraft_app_HudLayout_hudModalLayout(hxc_l_width, hxc_l_height, hxc_l_hasJournal);
    hxc_caxecraft_app_CaxecraftApp_drawNoticePanel(hxc_l_tmp_call_result_n67.hxc_leaveLevel, hxc_l_view.hxc_feedback.hxc_leaveLevelHelp, 16, hxc_l_color, (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 }, 70, 2);
  }
  if (hxc_string_release(&hxc_l_tmp_cstring_arg_owner_owner_n29) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_string_release(&hxc_l_message) != HXC_STATUS_OK)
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
  bool hxc_l_tmp_instance_call_result_n1 = hxc_caxecraft_app_RuntimeTextureAtlasCatalog_drawSprite(hxc_l_runtimeTextures, hxc_l_camera, (hxc_string){ (const uint8_t *)"adventure-characters", 20, true, NULL }, 3, (struct Vector3){ .x = (float)hxc_l_x, .y = (float)(hxc_l_y + 0.71), .z = (float)hxc_l_z }, 0.78, 1.42);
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
    hxc_record_42998d73_destroy(&hxc_l_view);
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
  hxc_record_42998d73_destroy(&hxc_l_view);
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
  const void *volatile hxc_l_gc_roots[818] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 818, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_currentObjectiveId = { 0 };
  struct hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget hxc_l_tmp_static_call_argument_0_owner_n102 = { 0 };
  struct hxc_array_ref *hxc_l_initialActorPhases = { 0 };
  struct hxc_array_ref *hxc_l_initialEnemies = { 0 };
  struct hxc_array_ref *hxc_l_enemies = { 0 };
  struct hxc_array_ref *hxc_l_itemDrops = { 0 };
  struct hxc_caxecraft_domain_LevelStart hxc_l_presentStart = { 0 };
  struct hxc_caxecraft_domain_GameView hxc_l_tmp_static_call_argument_0_owner_n111 = { 0 };
  struct hxc_caxecraft_domain_GameView hxc_l_initialPresentation = { 0 };
  struct hxc_caxecraft_app_CampaignPortalPreloadResult hxc_l_g_h4369491f9fab = { 0 };
  hxc_string hxc_l_tmp_sys_println_string_argument_owner_n126 = { 0 };
  struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_run_h8e73484376f7 = { 0 };
  struct hxc_caxecraft_content_RuntimeLevelEditableSourceClaim hxc_l_g_h1d9290112915 = { 0 };
  struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_tmp_instance_call_argument_1_owner_n151 = { 0 };
  struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_tmp_instance_call_argument_1_owner_n152 = { 0 };
  struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_run_h3d2d0d748426 = { 0 };
  struct hxc_caxecraft_domain_GameView hxc_l_initialView = { 0 };
  struct hxc_caxecraft_content_RuntimeLevelEditableSource hxc_l_source_hf8825c3e7561 = { 0 };
  struct hxc_caxecraft_content_RuntimeLevelEditableSource hxc_l_tmp_managed_flow_owner_n17 = { 0 };
  struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_run_h1a2f211c8355 = { 0 };
  struct hxc_caxecraft_editor_EditorOpenResult hxc_l_g_h6904c3060e30 = { 0 };
  struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_ruleFailure = { 0 };
  struct hxc_caxecraft_app_CaxecraftApp_EditorTestPlayShellSnapshot hxc_l_saved = { 0 };
  hxc_string hxc_l_tmp_sys_println_string_argument_owner_n214 = { 0 };
  struct hxc_caxecraft_editor_EditorPackageOpenResult hxc_l_g_h1d08383de4f8 = { 0 };
  struct hxc_caxecraft_content_RuntimeLevelReceipt hxc_l_tmp_record_field_logicalPath_receiver_owner_n23 = { 0 };
  hxc_string hxc_l_loadProblem = { 0 };
  struct hxc_caxecraft_content_CampaignLevelLoadResult hxc_l_g_hfb41cbd25c86 = { 0 };
  struct hxc_caxecraft_content_CampaignLevelLoadError hxc_l_error_h58119750920f = { 0 };
  struct hxc_caxecraft_editor_EditorPackageError hxc_l_error_hc49dda9de41e = { 0 };
  struct hxc_caxecraft_domain_LevelStart hxc_l_nextStart = { 0 };
  hxc_string hxc_l_tmp_string_concat_right_owner_n26 = { 0 };
  struct hxc_caxecraft_domain_PlayerArrival hxc_l_arrival = { 0 };
  struct hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget hxc_l_tmp_static_call_argument_0_owner_n267 = { 0 };
  struct hxc_array_ref *hxc_l_phases = { 0 };
  struct hxc_array_ref *hxc_l_publishedEnemies = { 0 };
  hxc_string hxc_l_tmp_sys_println_string_argument_owner_n27 = { 0 };
  struct hxc_caxecraft_app_CampaignPortalPreloadResult hxc_l_g_hfe58a787968e = { 0 };
  hxc_string hxc_l_tmp_sys_println_string_argument_owner_n282 = { 0 };
  hxc_string hxc_l_tmp_string_concat_left_owner_n283 = { 0 };
  hxc_string hxc_l_tmp_string_concat_left_owner_n284 = { 0 };
  hxc_string hxc_l_tmp_string_concat_right_owner_n285 = { 0 };
  hxc_string hxc_l_tmp_sys_println_string_argument_owner_n286 = { 0 };
  struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_owner_n293 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n304 = { 0 };
  hxc_string hxc_l_line_h2e5dc75afe28 = { 0 };
  struct hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget hxc_l_g_hfae37e878409 = { 0 };
  struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_owner_n315 = { 0 };
  hxc_string hxc_l_id_hed419a9b818a = { 0 };
  struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_owner_n317 = { 0 };
  struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_stopped = { 0 };
  struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_activeEditorTestPlay = { 0 };
  struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_instance_call_argument_0_owner_n321 = { 0 };
  struct hxc_caxecraft_app_EditorScreenAction hxc_l_editorActionForFrame = { 0 };
  struct hxc_caxecraft_domain_GameTickResult hxc_l_gameTick = { 0 };
  struct hxc_caxecraft_domain_GameTickInput hxc_l_tmp_instance_call_argument_0_owner_n352 = { 0 };
  struct hxc_array_ref *hxc_l_g1_h325bd676139f = { 0 };
  struct hxc_caxecraft_gameplay_ItemDropState hxc_l_drop_h84e0311481aa = { 0 };
  struct hxc_caxecraft_gameplay_ItemDropState hxc_l_tmp_array_element_owner_n357 = { 0 };
  struct hxc_optional_caxecraft_scenario_FlowTickResult hxc_l_flow = { 0 };
  struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_failure = { 0 };
  struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_owner_n362 = { 0 };
  hxc_string hxc_l_tmp_static_call_argument_2_owner_n365 = { 0 };
  struct hxc_array_ref *hxc_l_g1_h4c32a7670dd0 = { 0 };
  struct hxc_caxecraft_scenario_FlowPresentationEvent hxc_l_event_h68176c1a61b1 = { 0 };
  struct hxc_caxecraft_scenario_FlowPresentationEvent hxc_l_tmp_array_element_owner_n369 = { 0 };
  hxc_string hxc_l_pendingCampaignLabel = { 0 };
  hxc_string hxc_l_id_h49a9ae1e9150 = { 0 };
  hxc_string hxc_l_id_h30721dedc37f = { 0 };
  hxc_string hxc_l_exit = { 0 };
  struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_owner_n378 = { 0 };
  hxc_string hxc_l_tmp_sys_println_string_argument_owner_n380 = { 0 };
  struct hxc_caxecraft_app_CampaignExitResolution hxc_l_g_he2a5f54a9ef2 = { 0 };
  struct hxc_caxecraft_content_CampaignPackageLoadResult hxc_l_g_hccea2de18028 = { 0 };
  hxc_string hxc_l_detail = { 0 };
  struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_owner_n394 = { 0 };
  struct hxc_optional_caxecraft_domain_AquaticEquipment hxc_l_equipment = { 0 };
  struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_owner_n402 = { 0 };
  struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_pickedItem = { 0 };
  struct hxc_caxecraft_domain_AuthoredInventoryItemResult hxc_l_pickup_hd4afb886232f = { 0 };
  struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_owner_n406 = { 0 };
  struct hxc_array_ref *hxc_l_g1_h4a23c27948de = { 0 };
  struct hxc_caxecraft_domain_ActorControllerEvent hxc_l_event_hb06f00cb6ca7 = { 0 };
  struct hxc_caxecraft_domain_ActorControllerEvent hxc_l_tmp_array_element_owner_n411 = { 0 };
  hxc_string hxc_l_drop_hafad042ae986 = { 0 };
  struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_dropItem = { 0 };
  struct hxc_caxecraft_content_RuntimeLevelReceipt hxc_l_tmp_record_field_logicalPath_receiver_owner_n42 = { 0 };
  struct hxc_caxecraft_gameplay_ItemDropState hxc_l_tmp_static_call_argument_1_owner_n421 = { 0 };
  struct hxc_array_ref *hxc_l_actorPhases = { 0 };
  struct hxc_array_ref *hxc_l_tickEnemies = { 0 };
  struct hxc_array_ref *hxc_l_tmp_static_call_argument_3_owner_n430 = { 0 };
  struct hxc_caxecraft_app_EnemyObservation hxc_l_tmp_array_element_owner_n433 = { 0 };
  struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_swordItem = { 0 };
  struct hxc_caxecraft_domain_CharacterDamageCommand hxc_l_tmp_instance_call_argument_0_owner_n438 = { 0 };
  struct hxc_caxecraft_content_CampaignPackageLoadError hxc_l_gerror = { 0 };
  struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_owner_n440 = { 0 };
  hxc_string hxc_l_levelLabel = { 0 };
  struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_minedItem = { 0 };
  struct hxc_caxecraft_gameplay_MiningResult hxc_l_mining = { 0 };
  struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_owner_n453 = { 0 };
  struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_owner_n456 = { 0 };
  struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_selectedItem = { 0 };
  hxc_string hxc_l_selectedItemType = { 0 };
  struct hxc_caxecraft_domain_LocalRecoveryResult hxc_l_recovery = { 0 };
  struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_owner_n464 = { 0 };
  hxc_string hxc_l_placementItemType = { 0 };
  struct hxc_caxecraft_content_RuntimeLevelReceipt hxc_l_tmp_record_field_logicalPath_receiver_owner_n47 = { 0 };
  struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_owner_n478 = { 0 };
  struct hxc_caxecraft_gameplay_DropCollection hxc_l_collection = { 0 };
  struct hxc_caxecraft_domain_GameView hxc_l_committedView = { 0 };
  struct hxc_optional_caxecraft_domain_AquaticEquipment hxc_l_wornEquipment = { 0 };
  struct hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget hxc_l_tmp_static_call_argument_0_owner_n484 = { 0 };
  struct hxc_array_ref *hxc_l_presentationActorPhases = { 0 };
  struct hxc_array_ref *hxc_l_presentationEnemies = { 0 };
  struct hxc_array_ref *hxc_l_dialogueActors = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n504 = { 0 };
  hxc_string hxc_l_adventureTagline = { 0 };
  hxc_string hxc_l_tmp_cstring_arg_owner_owner_n526 = { 0 };
  hxc_string hxc_l_tmp_cstring_arg_owner_owner_n534 = { 0 };
  hxc_string hxc_l_tmp_cstring_arg_owner_owner_n542 = { 0 };
  hxc_string hxc_l_tmp_cstring_arg_owner_owner_n548 = { 0 };
  hxc_string hxc_l_message_h3cd9bace8849 = { 0 };
  hxc_string hxc_l_tmp_cstring_arg_owner_owner_n552 = { 0 };
  hxc_string hxc_l_message_hb2a329fddf3c = { 0 };
  hxc_string hxc_l_tmp_cstring_arg_owner_owner_n555 = { 0 };
  struct hxc_caxecraft_content_RuntimeLevelReceipt hxc_l_receipt = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n561 = { 0 };
  hxc_string hxc_l_tmp = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n565 = { 0 };
  hxc_string hxc_l_tmp_static_call_argument_9_owner_n566 = { 0 };
  hxc_string hxc_l_tmp_sys_println_string_argument_owner_n57 = { 0 };
  hxc_string hxc_l_tmp_static_call_argument_2_owner_n570 = { 0 };
  hxc_string hxc_l_tmp_string_concat_right_owner_n58 = { 0 };
  hxc_string hxc_l_tmp_sys_println_string_argument_owner_n59 = { 0 };
  hxc_string hxc_l_tmp_string_concat_right_owner_n60 = { 0 };
  hxc_string hxc_l_tmp_sys_println_string_argument_owner_n61 = { 0 };
  hxc_string hxc_l_conversationSpeaker = { 0 };
  struct hxc_caxecraft_app_HudFeedbackView hxc_l_hudView1 = { 0 };
  struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_tmp_optional_null_equality_owner_n634 = { 0 };
  struct hxc_optional_caxecraft_app_LevelProblem hxc_l_tmp_optional_null_equality_owner_n636 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n643 = { 0 };
  hxc_string hxc_l_hudView2_hf1a26e0f28fa = { 0 };
  hxc_string hxc_l_hudView3 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n649 = { 0 };
  hxc_string hxc_l_hudView6 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n653 = { 0 };
  hxc_string hxc_l_hudView7 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n659 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n660 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n665 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n666 = { 0 };
  struct hxc_caxecraft_app_HudView hxc_l_hudView_ha6ce9271a6eb = { 0 };
  struct hxc_bytes_ref *hxc_l_canonical = { 0 };
  struct hxc_caxecraft_domain_GameView hxc_l_tmp_record_field_localPlayer_receiver_owner_n680 = { 0 };
  struct hxc_caxecraft_app_EditorTestPlayRequest hxc_l_tmp_instance_call_argument_0_owner_n683 = { 0 };
  struct hxc_caxecraft_app_EditorTestPlayStartResult hxc_l_tmp_enum_switch_subject_owner_n684 = { 0 };
  struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_tmp_instance_call_argument_1_owner_n686 = { 0 };
  struct hxc_caxecraft_domain_GameView hxc_l_testView = { 0 };
  struct hxc_array_ref *hxc_l_testPhases = { 0 };
  struct hxc_array_ref *hxc_l_testEnemies = { 0 };
  struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_tmp_instance_call_argument_1_owner_n695 = { 0 };
  struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_tmp_instance_call_argument_1_owner_n696 = { 0 };
  struct hxc_caxecraft_app_CaxecraftApp_EditorTestPlayShellSnapshot hxc_l_snapshot = { 0 };
  struct hxc_caxecraft_content_RuntimeContentLoadResult hxc_l_g_h14daa0fd57c5 = { 0 };
  struct hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget hxc_l_tmp_static_call_argument_0_owner_n710 = { 0 };
  struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_tmp_instance_call_argument_1_owner_n713 = { 0 };
  struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_unfinishedEditorTestPlay = { 0 };
  struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_tmp_instance_call_argument_1_owner_n715 = { 0 };
  struct hxc_caxecraft_gameplay_InventoryState hxc_l_inventory = { 0 };
  hxc_string hxc_l_activeDialogue = { 0 };
  hxc_string hxc_l_latestJournalId = { 0 };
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
  struct hxc_caxecraft_content_RuntimeLevelEditableSource hxc_l_editorSource = { 0 };
  struct hxc_caxecraft_content_RuntimeLevelCandidate *hxc_l_tmp_load_result_n26 = hxc_l_loadedCandidate;
  hxc_l_gc_roots[27] = (const void *)hxc_l_tmp_load_result_n26;
  if (hxc_l_tmp_load_result_n26 == NULL)
  {
    abort();
  }
  struct hxc_caxecraft_content_RuntimeLevelEditableSourceClaim hxc_l_tmp_instance_call_result_n27 = hxc_caxecraft_content_RuntimeLevelCandidate_claimEditableSource(hxc_l_tmp_load_result_n26);
  hxc_l_gc_roots[28] = hxc_l_tmp_instance_call_result_n27.hxc_tag == hxc_caxecraft_content_RuntimeLevelEditableSourceClaim_EditableSourceClaimed ? (const void *)hxc_l_tmp_instance_call_result_n27.hxc_payload.hxc_EditableSourceClaimed.hxc_source.hxc_parsed.hxc_candidate.hxc_flow.hxc_rules : NULL;
  hxc_l_gc_roots[29] = hxc_l_tmp_instance_call_result_n27.hxc_tag == hxc_caxecraft_content_RuntimeLevelEditableSourceClaim_EditableSourceClaimed ? (const void *)hxc_l_tmp_instance_call_result_n27.hxc_payload.hxc_EditableSourceClaimed.hxc_source.hxc_parsed.hxc_candidate.hxc_flow.hxc_sequences : NULL;
  hxc_l_g_h1d9290112915 = hxc_l_tmp_instance_call_result_n27;
  hxc_l_gc_roots[30] = hxc_l_g_h1d9290112915.hxc_tag == hxc_caxecraft_content_RuntimeLevelEditableSourceClaim_EditableSourceClaimed ? (const void *)hxc_l_g_h1d9290112915.hxc_payload.hxc_EditableSourceClaimed.hxc_source.hxc_parsed.hxc_candidate.hxc_flow.hxc_rules : NULL;
  hxc_l_gc_roots[31] = hxc_l_g_h1d9290112915.hxc_tag == hxc_caxecraft_content_RuntimeLevelEditableSourceClaim_EditableSourceClaimed ? (const void *)hxc_l_g_h1d9290112915.hxc_payload.hxc_EditableSourceClaimed.hxc_source.hxc_parsed.hxc_candidate.hxc_flow.hxc_sequences : NULL;
  switch (hxc_l_g_h1d9290112915.hxc_tag) {
    case hxc_caxecraft_content_RuntimeLevelEditableSourceClaim_EditableSourceClaimed:
      {
        break;
      }
    case hxc_caxecraft_content_RuntimeLevelEditableSourceClaim_EditableSourceAlreadyClaimed:
      {
        if (hxc_io_println((hxc_string){ (const uint8_t *)"caxecraft: active level editor source was already claimed", 57, true, NULL }) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_enum_d4806d01_destroy(&hxc_l_g_h1d9290112915);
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
  hxc_l_gc_roots[32] = hxc_l_g_h1d9290112915.hxc_tag == hxc_caxecraft_content_RuntimeLevelEditableSourceClaim_EditableSourceClaimed ? (const void *)hxc_l_g_h1d9290112915.hxc_payload.hxc_EditableSourceClaimed.hxc_source.hxc_parsed.hxc_candidate.hxc_flow.hxc_rules : NULL;
  hxc_l_gc_roots[33] = hxc_l_g_h1d9290112915.hxc_tag == hxc_caxecraft_content_RuntimeLevelEditableSourceClaim_EditableSourceClaimed ? (const void *)hxc_l_g_h1d9290112915.hxc_payload.hxc_EditableSourceClaimed.hxc_source.hxc_parsed.hxc_candidate.hxc_flow.hxc_sequences : NULL;
  if (hxc_l_g_h1d9290112915.hxc_tag != hxc_caxecraft_content_RuntimeLevelEditableSourceClaim_EditableSourceClaimed)
  {
    abort();
  }
  struct hxc_caxecraft_content_RuntimeLevelEditableSource hxc_l_tmp_enum_payload_project_n30 = hxc_l_g_h1d9290112915.hxc_payload.hxc_EditableSourceClaimed.hxc_source;
  hxc_l_gc_roots[34] = (const void *)hxc_l_tmp_enum_payload_project_n30.hxc_parsed.hxc_candidate.hxc_flow.hxc_rules;
  hxc_l_gc_roots[35] = (const void *)hxc_l_tmp_enum_payload_project_n30.hxc_parsed.hxc_candidate.hxc_flow.hxc_sequences;
  hxc_l_source_hf8825c3e7561 = hxc_l_tmp_enum_payload_project_n30;
  if (hxc_record_8aab5967_retain(&hxc_l_source_hf8825c3e7561) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_gc_roots[36] = (const void *)hxc_l_source_hf8825c3e7561.hxc_parsed.hxc_candidate.hxc_flow.hxc_rules;
  hxc_l_gc_roots[37] = (const void *)hxc_l_source_hf8825c3e7561.hxc_parsed.hxc_candidate.hxc_flow.hxc_sequences;
  hxc_l_editorSource = hxc_l_source_hf8825c3e7561;
  if (hxc_record_8aab5967_retain(&hxc_l_editorSource) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_record_8aab5967_destroy(&hxc_l_source_hf8825c3e7561);
  struct hxc_caxecraft_content_RuntimeLevelEditableSource hxc_l_tmp_managed_flow_carrier_move_result_n32 = hxc_l_editorSource;
  hxc_l_gc_roots[38] = (const void *)hxc_l_tmp_managed_flow_carrier_move_result_n32.hxc_parsed.hxc_candidate.hxc_flow.hxc_rules;
  hxc_l_gc_roots[39] = (const void *)hxc_l_tmp_managed_flow_carrier_move_result_n32.hxc_parsed.hxc_candidate.hxc_flow.hxc_sequences;
  hxc_l_tmp_managed_flow_owner_n17 = hxc_l_tmp_managed_flow_carrier_move_result_n32;
  hxc_l_gc_roots[40] = (const void *)NULL;
  struct hxc_caxecraft_editor_EditorSession *hxc_l_editorSession = NULL;
  struct hxc_bytes_ref *hxc_l_tmp_record_field_load_result_n33 = hxc_l_tmp_managed_flow_owner_n17.hxc_bytes;
  struct hxc_caxecraft_scenario_ParsedScenario hxc_l_tmp_record_field_load_result_n34 = hxc_l_tmp_managed_flow_owner_n17.hxc_parsed;
  hxc_l_gc_roots[41] = (const void *)hxc_l_tmp_record_field_load_result_n34.hxc_candidate.hxc_flow.hxc_rules;
  hxc_l_gc_roots[42] = (const void *)hxc_l_tmp_record_field_load_result_n34.hxc_candidate.hxc_flow.hxc_sequences;
  struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n35 = hxc_l_contentRegistry;
  hxc_l_gc_roots[43] = (const void *)hxc_l_tmp_load_result_n35;
  if (hxc_l_tmp_load_result_n35 == NULL)
  {
    abort();
  }
  struct hxc_compiler_interface_dispatch_caxecraft_scenario_ScenarioContentRegistry_value hxc_l_tmp_interface_value_n36 = (struct hxc_compiler_interface_dispatch_caxecraft_scenario_ScenarioContentRegistry_value){ .object = hxc_l_tmp_load_result_n35, .table = &hxc_itable_compiler_interface_dispatch_caxecraft_content_RuntimeContentRegistry_itable_layout_caxecraf_hb3f384641e1a61bf };
  hxc_l_gc_roots[44] = (const void *)hxc_l_tmp_interface_value_n36.object;
  struct hxc_caxecraft_editor_EditorOpenResult hxc_l_tmp_call_result_n37 = hxc_caxecraft_editor_EditorSession_openParsed(hxc_l_tmp_record_field_load_result_n33, hxc_l_tmp_record_field_load_result_n34, hxc_l_tmp_interface_value_n36, (struct hxc_optional_caxecraft_editor_EditorSettings){ .hxc_has_value = false });
  hxc_l_gc_roots[45] = hxc_l_tmp_call_result_n37.hxc_tag == hxc_caxecraft_editor_EditorOpenResult_EditorOpened ? (const void *)hxc_l_tmp_call_result_n37.hxc_payload.hxc_EditorOpened.hxc_session : NULL;
  hxc_l_g_h6904c3060e30 = hxc_l_tmp_call_result_n37;
  hxc_l_gc_roots[46] = hxc_l_g_h6904c3060e30.hxc_tag == hxc_caxecraft_editor_EditorOpenResult_EditorOpened ? (const void *)hxc_l_g_h6904c3060e30.hxc_payload.hxc_EditorOpened.hxc_session : NULL;
  switch (hxc_l_g_h6904c3060e30.hxc_tag) {
    case hxc_caxecraft_editor_EditorOpenResult_EditorOpened:
      {
        break;
      }
    case hxc_caxecraft_editor_EditorOpenResult_EditorOpenRejected:
      {
        if (hxc_io_println((hxc_string){ (const uint8_t *)"caxecraft: active level rejected by editor", 42, true, NULL }) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_enum_777c0102_destroy(&hxc_l_g_h6904c3060e30);
        hxc_record_8aab5967_destroy(&hxc_l_tmp_managed_flow_owner_n17);
        hxc_enum_d4806d01_destroy(&hxc_l_g_h1d9290112915);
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
  hxc_l_gc_roots[47] = hxc_l_g_h6904c3060e30.hxc_tag == hxc_caxecraft_editor_EditorOpenResult_EditorOpened ? (const void *)hxc_l_g_h6904c3060e30.hxc_payload.hxc_EditorOpened.hxc_session : NULL;
  if (hxc_l_g_h6904c3060e30.hxc_tag != hxc_caxecraft_editor_EditorOpenResult_EditorOpened)
  {
    abort();
  }
  struct hxc_caxecraft_editor_EditorSession *hxc_l_tmp_enum_payload_project_n40 = hxc_l_g_h6904c3060e30.hxc_payload.hxc_EditorOpened.hxc_session;
  hxc_l_gc_roots[48] = (const void *)hxc_l_tmp_enum_payload_project_n40;
  struct hxc_caxecraft_editor_EditorSession *hxc_l_value_hf3a8ec549210 = hxc_l_tmp_enum_payload_project_n40;
  hxc_l_gc_roots[49] = (const void *)hxc_l_value_hf3a8ec549210;
  hxc_l_editorSession = hxc_l_value_hf3a8ec549210;
  hxc_l_gc_roots[50] = (const void *)NULL;
  struct hxc_caxecraft_editor_EditorPackageSession *hxc_l_editorPackage = NULL;
  struct hxc_caxecraft_content_RuntimeLevelCandidate *hxc_l_tmp_load_result_n42 = hxc_l_loadedCandidate;
  hxc_l_gc_roots[51] = (const void *)hxc_l_tmp_load_result_n42;
  if (hxc_l_tmp_load_result_n42 == NULL)
  {
    abort();
  }
  struct hxc_caxecraft_content_RuntimeLevelReceipt hxc_l_tmp_instance_call_result_n43 = hxc_caxecraft_content_RuntimeLevelCandidate_receipt(hxc_l_tmp_load_result_n42);
  hxc_l_tmp_record_field_logicalPath_receiver_owner_n23 = hxc_l_tmp_instance_call_result_n43;
  struct hxc_caxecraft_content_RuntimeLevelReceipt hxc_l_tmp_record_field_logicalPath_receiver_borrow_result_n44 = hxc_l_tmp_record_field_logicalPath_receiver_owner_n23;
  hxc_l_gc_roots[52] = (const void *)hxc_l_editorSession;
  struct hxc_caxecraft_editor_EditorPackageOpenResult hxc_l_tmp_call_result_n47 = hxc_caxecraft_editor_EditorPackageSession_attach((hxc_string){ (const uint8_t *)"content", 7, true, NULL }, (hxc_string){ (const uint8_t *)".", 1, true, NULL }, (hxc_string){ (const uint8_t *)"caxecraft.package.json", 22, true, NULL }, hxc_l_tmp_record_field_logicalPath_receiver_borrow_result_n44.hxc_logicalPath, hxc_l_editorSession);
  hxc_l_gc_roots[53] = hxc_l_tmp_call_result_n47.hxc_tag == hxc_caxecraft_editor_EditorPackageOpenResult_EditorPackageOpened ? (const void *)hxc_l_tmp_call_result_n47.hxc_payload.hxc_EditorPackageOpened.hxc_value : NULL;
  hxc_l_g_h1d08383de4f8 = hxc_l_tmp_call_result_n47;
  hxc_l_gc_roots[54] = hxc_l_g_h1d08383de4f8.hxc_tag == hxc_caxecraft_editor_EditorPackageOpenResult_EditorPackageOpened ? (const void *)hxc_l_g_h1d08383de4f8.hxc_payload.hxc_EditorPackageOpened.hxc_value : NULL;
  switch (hxc_l_g_h1d08383de4f8.hxc_tag) {
    case hxc_caxecraft_editor_EditorPackageOpenResult_EditorPackageOpened:
      {
        break;
      }
    case hxc_caxecraft_editor_EditorPackageOpenResult_EditorPackageOpenRejected:
      {
        if (hxc_l_g_h1d08383de4f8.hxc_tag != hxc_caxecraft_editor_EditorPackageOpenResult_EditorPackageOpenRejected)
        {
          abort();
        }
        struct hxc_caxecraft_editor_EditorPackageError hxc_l_tmp_enum_payload_project_n53 = hxc_l_g_h1d08383de4f8.hxc_payload.hxc_EditorPackageOpenRejected.hxc_error;
        hxc_l_error_hc49dda9de41e = hxc_l_tmp_enum_payload_project_n53;
        if (hxc_enum_0c746018_retain(&hxc_l_error_hc49dda9de41e) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_string hxc_l_tmp_call_result_n55 = hxc_caxecraft_editor_EditorPackageSession_editorPackageErrorMessage(hxc_l_error_hc49dda9de41e);
        hxc_l_tmp_string_concat_right_owner_n26 = hxc_l_tmp_call_result_n55;
        hxc_string hxc_l_tmp_string_concat_result_n57 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
        if (hxc_string_concat_ref((hxc_string){ (const uint8_t *)"caxecraft: editor package rejected: ", 36, true, NULL }, hxc_l_tmp_string_concat_right_owner_n26, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n57) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_tmp_sys_println_string_argument_owner_n27 = hxc_l_tmp_string_concat_result_n57;
        if (hxc_io_println(hxc_l_tmp_sys_println_string_argument_owner_n27) != HXC_STATUS_OK)
        {
          if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n27) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n26) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_enum_0c746018_destroy(&hxc_l_error_hc49dda9de41e);
          hxc_enum_11853fd1_destroy(&hxc_l_g_h1d08383de4f8);
          hxc_record_f6127605_destroy(&hxc_l_tmp_record_field_logicalPath_receiver_owner_n23);
          hxc_enum_777c0102_destroy(&hxc_l_g_h6904c3060e30);
          hxc_record_8aab5967_destroy(&hxc_l_tmp_managed_flow_owner_n17);
          hxc_enum_d4806d01_destroy(&hxc_l_g_h1d9290112915);
          hxc_enum_fcb4401b_destroy(&hxc_l_g_h14daa0fd57c5);
          if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
          {
            abort();
          }
          abort();
        }
        if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n27) != HXC_STATUS_OK)
        {
          abort();
        }
        if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n26) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_enum_0c746018_destroy(&hxc_l_error_hc49dda9de41e);
        hxc_enum_11853fd1_destroy(&hxc_l_g_h1d08383de4f8);
        hxc_record_f6127605_destroy(&hxc_l_tmp_record_field_logicalPath_receiver_owner_n23);
        hxc_enum_777c0102_destroy(&hxc_l_g_h6904c3060e30);
        hxc_record_8aab5967_destroy(&hxc_l_tmp_managed_flow_owner_n17);
        hxc_enum_d4806d01_destroy(&hxc_l_g_h1d9290112915);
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
  hxc_l_gc_roots[55] = hxc_l_g_h1d08383de4f8.hxc_tag == hxc_caxecraft_editor_EditorPackageOpenResult_EditorPackageOpened ? (const void *)hxc_l_g_h1d08383de4f8.hxc_payload.hxc_EditorPackageOpened.hxc_value : NULL;
  if (hxc_l_g_h1d08383de4f8.hxc_tag != hxc_caxecraft_editor_EditorPackageOpenResult_EditorPackageOpened)
  {
    abort();
  }
  struct hxc_caxecraft_editor_EditorPackageSession *hxc_l_tmp_enum_payload_project_n50 = hxc_l_g_h1d08383de4f8.hxc_payload.hxc_EditorPackageOpened.hxc_value;
  hxc_l_gc_roots[56] = (const void *)hxc_l_tmp_enum_payload_project_n50;
  struct hxc_caxecraft_editor_EditorPackageSession *hxc_l_value_h6771cfe5e0ae = hxc_l_tmp_enum_payload_project_n50;
  hxc_l_gc_roots[57] = (const void *)hxc_l_value_h6771cfe5e0ae;
  hxc_l_editorPackage = hxc_l_value_h6771cfe5e0ae;
  struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n59 = hxc_l_contentRegistry;
  hxc_l_gc_roots[58] = (const void *)hxc_l_tmp_load_result_n59;
  struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n60 = hxc_l_uiCatalog;
  hxc_l_gc_roots[59] = (const void *)hxc_l_tmp_load_result_n60;
  struct hxc_caxecraft_editor_EditorPackageSession *hxc_l_tmp_load_result_n61 = hxc_l_editorPackage;
  hxc_l_gc_roots[60] = (const void *)hxc_l_tmp_load_result_n61;
  struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_managed_class_result_n62 = NULL;
  if (hxc_gc_allocate(&hxc_program_gc, &hxc_caxecraft_app_CaxecraftEditorScreen_descriptor, (void **)&hxc_l_tmp_managed_class_result_n62) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_gc_roots[61] = (const void *)hxc_l_tmp_managed_class_result_n62;
  hxc_compiler_constructor_caxecraft_app_CaxecraftEditorScreen(hxc_l_tmp_managed_class_result_n62, hxc_l_tmp_load_result_n59, hxc_l_tmp_load_result_n60, hxc_l_tmp_load_result_n61);
  hxc_l_gc_roots[62] = (const void *)hxc_l_tmp_managed_class_result_n62;
  struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_editorScreen = hxc_l_tmp_managed_class_result_n62;
  hxc_l_gc_roots[63] = (const void *)NULL;
  struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_activeLevel = NULL;
  hxc_l_gc_roots[64] = (const void *)hxc_l_loadedCandidate;
  struct hxc_caxecraft_app_PlayableLevelCreationResult hxc_l_tmp_call_result_n64 = hxc_caxecraft_app_ActivePlayableLevel_create(hxc_l_loadedCandidate);
  hxc_l_gc_roots[65] = hxc_l_tmp_call_result_n64.hxc_tag == hxc_caxecraft_app_PlayableLevelCreationResult_PlayableLevelCreated ? (const void *)hxc_l_tmp_call_result_n64.hxc_payload.hxc_PlayableLevelCreated.hxc_owner : NULL;
  struct hxc_caxecraft_app_PlayableLevelCreationResult hxc_l_g_hb9b52a9fca9f = hxc_l_tmp_call_result_n64;
  hxc_l_gc_roots[66] = hxc_l_g_hb9b52a9fca9f.hxc_tag == hxc_caxecraft_app_PlayableLevelCreationResult_PlayableLevelCreated ? (const void *)hxc_l_g_hb9b52a9fca9f.hxc_payload.hxc_PlayableLevelCreated.hxc_owner : NULL;
  switch (hxc_l_g_hb9b52a9fca9f.hxc_tag) {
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
        hxc_enum_11853fd1_destroy(&hxc_l_g_h1d08383de4f8);
        hxc_record_f6127605_destroy(&hxc_l_tmp_record_field_logicalPath_receiver_owner_n23);
        hxc_enum_777c0102_destroy(&hxc_l_g_h6904c3060e30);
        hxc_record_8aab5967_destroy(&hxc_l_tmp_managed_flow_owner_n17);
        hxc_enum_d4806d01_destroy(&hxc_l_g_h1d9290112915);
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
  hxc_l_gc_roots[67] = hxc_l_g_hb9b52a9fca9f.hxc_tag == hxc_caxecraft_app_PlayableLevelCreationResult_PlayableLevelCreated ? (const void *)hxc_l_g_hb9b52a9fca9f.hxc_payload.hxc_PlayableLevelCreated.hxc_owner : NULL;
  if (hxc_l_g_hb9b52a9fca9f.hxc_tag != hxc_caxecraft_app_PlayableLevelCreationResult_PlayableLevelCreated)
  {
    abort();
  }
  struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_enum_payload_project_n67 = hxc_l_g_hb9b52a9fca9f.hxc_payload.hxc_PlayableLevelCreated.hxc_owner;
  hxc_l_gc_roots[68] = (const void *)hxc_l_tmp_enum_payload_project_n67;
  struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_value_hcd690b943e15 = hxc_l_tmp_enum_payload_project_n67;
  hxc_l_gc_roots[69] = (const void *)hxc_l_value_hcd690b943e15;
  hxc_l_activeLevel = hxc_l_value_hcd690b943e15;
  hxc_l_gc_roots[70] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_runtime : NULL;
  hxc_l_gc_roots[71] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
  hxc_l_gc_roots[72] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
  hxc_l_gc_roots[73] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
  hxc_l_gc_roots[74] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
  hxc_l_activeEditorTestPlay = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false };
  hxc_l_gc_roots[75] = (const void *)NULL;
  struct hxc_caxecraft_content_CampaignManifest *hxc_l_campaign = NULL;
  hxc_l_gc_roots[76] = (const void *)NULL;
  struct hxc_caxecraft_content_CampaignLevel *hxc_l_campaignLevel = NULL;
  hxc_l_gc_roots[77] = (const void *)NULL;
  struct hxc_caxecraft_content_CampaignLevel *hxc_l_pendingCampaignLevel = NULL;
  hxc_l_gc_roots[78] = (const void *)NULL;
  struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_pendingCampaignPortal = NULL;
  hxc_l_pendingCampaignLabel = (hxc_string){ (const uint8_t *)"", 0, true, NULL };
  if (hxc_string_retain(hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
  {
    abort();
  }
  bool hxc_l_loadingFramePresented = false;
  hxc_l_gc_roots[79] = (const void *)hxc_l_contentStore;
  struct hxc_caxecraft_content_CampaignPackageLoadResult hxc_l_tmp_call_result_n70 = hxc_caxecraft_content_CampaignRuntime_loadCampaignManifest(hxc_l_contentStore, (hxc_string){ (const uint8_t *)"campaigns/first-adventure/campaign.json", 39, true, NULL });
  hxc_l_gc_roots[80] = hxc_l_tmp_call_result_n70.hxc_tag == hxc_caxecraft_content_CampaignPackageLoadResult_CampaignPackageReady ? (const void *)hxc_l_tmp_call_result_n70.hxc_payload.hxc_CampaignPackageReady.hxc_manifest : NULL;
  hxc_l_g_hccea2de18028 = hxc_l_tmp_call_result_n70;
  hxc_l_gc_roots[81] = hxc_l_g_hccea2de18028.hxc_tag == hxc_caxecraft_content_CampaignPackageLoadResult_CampaignPackageReady ? (const void *)hxc_l_g_hccea2de18028.hxc_payload.hxc_CampaignPackageReady.hxc_manifest : NULL;
  switch (hxc_l_g_hccea2de18028.hxc_tag) {
    case hxc_caxecraft_content_CampaignPackageLoadResult_CampaignPackageReady:
      {
        hxc_l_gc_roots[82] = hxc_l_g_hccea2de18028.hxc_tag == hxc_caxecraft_content_CampaignPackageLoadResult_CampaignPackageReady ? (const void *)hxc_l_g_hccea2de18028.hxc_payload.hxc_CampaignPackageReady.hxc_manifest : NULL;
        if (hxc_l_g_hccea2de18028.hxc_tag != hxc_caxecraft_content_CampaignPackageLoadResult_CampaignPackageReady)
        {
          abort();
        }
        struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_enum_payload_project_n73 = hxc_l_g_hccea2de18028.hxc_payload.hxc_CampaignPackageReady.hxc_manifest;
        hxc_l_gc_roots[83] = (const void *)hxc_l_tmp_enum_payload_project_n73;
        struct hxc_caxecraft_content_CampaignManifest *hxc_l_manifest = hxc_l_tmp_enum_payload_project_n73;
        struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n74 = hxc_l_manifest;
        hxc_l_gc_roots[84] = (const void *)hxc_l_tmp_load_result_n74;
        if (hxc_l_tmp_load_result_n74 == NULL)
        {
          abort();
        }
        struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n75 = (*hxc_l_tmp_load_result_n74).hxc_admittedLevels;
        hxc_l_gc_roots[85] = (const void *)hxc_l_tmp_class_field_load_result_n75;
        hxc_l_gc_roots[86] = (const void *)hxc_l_manifest;
        int32_t hxc_l_tmp_class_field_load_result_n77 = (*hxc_l_manifest).hxc_entryIndexValue;
        struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_array_get_result_n78;
        if (hxc_array_ref_get_copy(hxc_l_tmp_class_field_load_result_n75, (size_t)hxc_l_tmp_class_field_load_result_n77, &hxc_l_tmp_array_get_result_n78) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_gc_roots[87] = (const void *)hxc_l_tmp_array_get_result_n78;
        struct hxc_caxecraft_content_CampaignLevel *hxc_l_entry = hxc_l_tmp_array_get_result_n78;
        struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n79 = hxc_l_entry;
        hxc_l_gc_roots[88] = (const void *)hxc_l_tmp_load_result_n79;
        if (hxc_l_tmp_load_result_n79 == NULL)
        {
          abort();
        }
        hxc_string hxc_l_tmp_class_field_load_result_n80 = (*hxc_l_tmp_load_result_n79).hxc_logicalPath;
        struct hxc_caxecraft_content_RuntimeLevelCandidate *hxc_l_tmp_load_result_n81 = hxc_l_loadedCandidate;
        hxc_l_gc_roots[89] = (const void *)hxc_l_tmp_load_result_n81;
        if (hxc_l_tmp_load_result_n81 == NULL)
        {
          abort();
        }
        struct hxc_caxecraft_content_RuntimeLevelReceipt hxc_l_tmp_instance_call_result_n82 = hxc_caxecraft_content_RuntimeLevelCandidate_receipt(hxc_l_tmp_load_result_n81);
        hxc_l_tmp_record_field_logicalPath_receiver_owner_n42 = hxc_l_tmp_instance_call_result_n82;
        bool hxc_l_tmp_string_equality_result_n43 = !(hxc_l_tmp_class_field_load_result_n80.data == NULL || hxc_l_tmp_record_field_logicalPath_receiver_owner_n42.hxc_logicalPath.data == NULL ? hxc_l_tmp_class_field_load_result_n80.data == hxc_l_tmp_record_field_logicalPath_receiver_owner_n42.hxc_logicalPath.data : hxc_l_tmp_class_field_load_result_n80.byte_length == hxc_l_tmp_record_field_logicalPath_receiver_owner_n42.hxc_logicalPath.byte_length && (hxc_l_tmp_class_field_load_result_n80.byte_length == 0 || memcmp(hxc_l_tmp_class_field_load_result_n80.data, hxc_l_tmp_record_field_logicalPath_receiver_owner_n42.hxc_logicalPath.data, hxc_l_tmp_class_field_load_result_n80.byte_length) == 0));
        bool hxc_l_tmp_string_equality_result_result_n86 = hxc_l_tmp_string_equality_result_n43;
        hxc_record_f6127605_destroy(&hxc_l_tmp_record_field_logicalPath_receiver_owner_n42);
        if (hxc_l_tmp_string_equality_result_result_n86)
        {
          if (hxc_io_println((hxc_string){ (const uint8_t *)"caxecraft: campaign entry does not match the active map", 55, true, NULL }) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_enum_4b68fff2_destroy(&hxc_l_g_hccea2de18028);
          if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_optional_0b09f110_destroy(&hxc_l_activeEditorTestPlay);
          hxc_enum_11853fd1_destroy(&hxc_l_g_h1d08383de4f8);
          hxc_record_f6127605_destroy(&hxc_l_tmp_record_field_logicalPath_receiver_owner_n23);
          hxc_enum_777c0102_destroy(&hxc_l_g_h6904c3060e30);
          hxc_record_8aab5967_destroy(&hxc_l_tmp_managed_flow_owner_n17);
          hxc_enum_d4806d01_destroy(&hxc_l_g_h1d9290112915);
          hxc_enum_fcb4401b_destroy(&hxc_l_g_h14daa0fd57c5);
          if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
          {
            abort();
          }
          return;
        }
        else
        {
          hxc_l_gc_roots[91] = (const void *)hxc_l_manifest;
          hxc_l_campaign = hxc_l_manifest;
          hxc_l_gc_roots[92] = (const void *)hxc_l_entry;
          hxc_l_campaignLevel = hxc_l_entry;
        }
        break;
      }
    case hxc_caxecraft_content_CampaignPackageLoadResult_CampaignPackageRejected:
      {
        hxc_l_gc_roots[90] = hxc_l_g_hccea2de18028.hxc_tag == hxc_caxecraft_content_CampaignPackageLoadResult_CampaignPackageReady ? (const void *)hxc_l_g_hccea2de18028.hxc_payload.hxc_CampaignPackageReady.hxc_manifest : NULL;
        if (hxc_l_g_hccea2de18028.hxc_tag != hxc_caxecraft_content_CampaignPackageLoadResult_CampaignPackageRejected)
        {
          abort();
        }
        struct hxc_caxecraft_content_CampaignPackageLoadError hxc_l_tmp_enum_payload_project_n90 = hxc_l_g_hccea2de18028.hxc_payload.hxc_CampaignPackageRejected.hxc_error;
        hxc_l_gerror = hxc_l_tmp_enum_payload_project_n90;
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
          struct hxc_caxecraft_content_ContentPackageError hxc_l_tmp_enum_payload_project_n93 = hxc_l_gerror.hxc_payload.hxc_CampaignManifestSourceRejected.hxc_error;
          if (hxc_l_tmp_enum_payload_project_n93.hxc_tag == hxc_caxecraft_content_ContentPackageError_EntryMissing)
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
            hxc_enum_4b68fff2_destroy(&hxc_l_g_hccea2de18028);
            if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_optional_0b09f110_destroy(&hxc_l_activeEditorTestPlay);
            hxc_enum_11853fd1_destroy(&hxc_l_g_h1d08383de4f8);
            hxc_record_f6127605_destroy(&hxc_l_tmp_record_field_logicalPath_receiver_owner_n23);
            hxc_enum_777c0102_destroy(&hxc_l_g_h6904c3060e30);
            hxc_record_8aab5967_destroy(&hxc_l_tmp_managed_flow_owner_n17);
            hxc_enum_d4806d01_destroy(&hxc_l_g_h1d9290112915);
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
          hxc_enum_4b68fff2_destroy(&hxc_l_g_hccea2de18028);
          if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_optional_0b09f110_destroy(&hxc_l_activeEditorTestPlay);
          hxc_enum_11853fd1_destroy(&hxc_l_g_h1d08383de4f8);
          hxc_record_f6127605_destroy(&hxc_l_tmp_record_field_logicalPath_receiver_owner_n23);
          hxc_enum_777c0102_destroy(&hxc_l_g_h6904c3060e30);
          hxc_record_8aab5967_destroy(&hxc_l_tmp_managed_flow_owner_n17);
          hxc_enum_d4806d01_destroy(&hxc_l_g_h1d9290112915);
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
  struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n94 = hxc_l_campaignLevel;
  hxc_l_gc_roots[93] = (const void *)hxc_l_tmp_load_result_n94;
  hxc_l_gc_roots[94] = (const void *)NULL;
  hxc_string hxc_l_tmp_conditional_managed_result_n46 = { 0 };
  if (hxc_l_tmp_load_result_n94 == NULL)
  {
    struct hxc_caxecraft_content_RuntimeLevelCandidate *hxc_l_tmp_load_result_n95 = hxc_l_loadedCandidate;
    hxc_l_gc_roots[95] = (const void *)hxc_l_tmp_load_result_n95;
    if (hxc_l_tmp_load_result_n95 == NULL)
    {
      abort();
    }
    struct hxc_caxecraft_content_RuntimeLevelReceipt hxc_l_tmp_instance_call_result_n96 = hxc_caxecraft_content_RuntimeLevelCandidate_receipt(hxc_l_tmp_load_result_n95);
    hxc_l_tmp_record_field_logicalPath_receiver_owner_n47 = hxc_l_tmp_instance_call_result_n96;
    hxc_l_tmp_conditional_managed_result_n46 = hxc_l_tmp_record_field_logicalPath_receiver_owner_n47.hxc_logicalPath;
    if (hxc_string_retain(hxc_l_tmp_conditional_managed_result_n46) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_record_f6127605_destroy(&hxc_l_tmp_record_field_logicalPath_receiver_owner_n47);
  }
  else
  {
    struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n99 = hxc_l_campaignLevel;
    hxc_l_gc_roots[96] = (const void *)hxc_l_tmp_load_result_n99;
    if (hxc_l_tmp_load_result_n99 == NULL)
    {
      abort();
    }
    hxc_string hxc_l_tmp_class_field_load_result_n100 = (*hxc_l_tmp_load_result_n99).hxc_id;
    hxc_l_tmp_conditional_managed_result_n46 = hxc_l_tmp_class_field_load_result_n100;
    if (hxc_string_retain(hxc_l_tmp_conditional_managed_result_n46) != HXC_STATUS_OK)
    {
      abort();
    }
  }
  hxc_string hxc_l_tmp_conditional_managed_move_result_n101 = hxc_l_tmp_conditional_managed_result_n46;
  hxc_l_levelLabel = hxc_l_tmp_conditional_managed_move_result_n101;
  int32_t hxc_l_selectedCampaignLevelIndex = 0;
  struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n102 = hxc_l_campaign;
  hxc_l_gc_roots[97] = (const void *)hxc_l_tmp_load_result_n102;
  hxc_l_gc_roots[98] = (const void *)NULL;
  bool hxc_l_tmp_short_circuit_result_n49 = hxc_l_tmp_load_result_n102 != NULL;
  if (hxc_l_tmp_load_result_n102 != NULL)
  {
    hxc_l_gc_roots[99] = (const void *)hxc_l_campaignLevel;
    hxc_l_gc_roots[100] = (const void *)NULL;
    hxc_l_tmp_short_circuit_result_n49 = hxc_l_campaignLevel != NULL;
  }
  if (hxc_l_tmp_short_circuit_result_n49)
  {
    int32_t hxc_l_g_h28d8b51e2b9a = 0;
    struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n105 = hxc_l_campaign;
    hxc_l_gc_roots[101] = (const void *)hxc_l_tmp_load_result_n105;
    if (hxc_l_tmp_load_result_n105 == NULL)
    {
      abort();
    }
    struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n106 = (*hxc_l_tmp_load_result_n105).hxc_admittedLevels;
    hxc_l_gc_roots[102] = (const void *)hxc_l_tmp_class_field_load_result_n106;
    int32_t hxc_l_tmp_array_length_result_n107;
    if (hxc_array_ref_length(hxc_l_tmp_class_field_load_result_n106, &hxc_l_tmp_array_length_result_n107) != HXC_STATUS_OK)
    {
      abort();
    }
    int32_t hxc_l_g1_h0aca575657dc = hxc_l_tmp_array_length_result_n107;
    while (1)
    {
      int32_t hxc_l_tmp_load_result_n108 = hxc_l_g_h28d8b51e2b9a;
      if (!(hxc_l_tmp_load_result_n108 < hxc_l_g1_h0aca575657dc))
      {
        break;
      }
      int32_t hxc_l_tmp_increment_load_result_n110 = hxc_l_g_h28d8b51e2b9a;
      hxc_l_g_h28d8b51e2b9a = hxc_i32_add_wrapping(hxc_l_tmp_increment_load_result_n110, 1);
      int32_t hxc_l_index_hd1c05fdef16d = hxc_l_tmp_increment_load_result_n110;
      struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n111 = hxc_l_campaign;
      hxc_l_gc_roots[113] = (const void *)hxc_l_tmp_load_result_n111;
      if (hxc_l_tmp_load_result_n111 == NULL)
      {
        abort();
      }
      struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n112 = (*hxc_l_tmp_load_result_n111).hxc_admittedLevels;
      hxc_l_gc_roots[114] = (const void *)hxc_l_tmp_class_field_load_result_n112;
      struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_array_get_result_n114;
      if (hxc_array_ref_get_copy(hxc_l_tmp_class_field_load_result_n112, (size_t)hxc_l_index_hd1c05fdef16d, &hxc_l_tmp_array_get_result_n114) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_l_gc_roots[115] = (const void *)hxc_l_tmp_array_get_result_n114;
      if (hxc_l_tmp_array_get_result_n114 == NULL)
      {
        abort();
      }
      hxc_string hxc_l_tmp_class_field_load_result_n115 = (*hxc_l_tmp_array_get_result_n114).hxc_id;
      struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n116 = hxc_l_campaignLevel;
      hxc_l_gc_roots[116] = (const void *)hxc_l_tmp_load_result_n116;
      if (hxc_l_tmp_load_result_n116 == NULL)
      {
        abort();
      }
      hxc_string hxc_l_tmp_class_field_load_result_n117 = (*hxc_l_tmp_load_result_n116).hxc_id;
      bool hxc_l_tmp_string_equality_result_n53 = hxc_l_tmp_class_field_load_result_n115.data == NULL || hxc_l_tmp_class_field_load_result_n117.data == NULL ? hxc_l_tmp_class_field_load_result_n115.data == hxc_l_tmp_class_field_load_result_n117.data : hxc_l_tmp_class_field_load_result_n115.byte_length == hxc_l_tmp_class_field_load_result_n117.byte_length && (hxc_l_tmp_class_field_load_result_n115.byte_length == 0 || memcmp(hxc_l_tmp_class_field_load_result_n115.data, hxc_l_tmp_class_field_load_result_n117.data, hxc_l_tmp_class_field_load_result_n115.byte_length) == 0);
      if (hxc_l_tmp_string_equality_result_n53)
      {
        hxc_l_selectedCampaignLevelIndex = hxc_l_index_hd1c05fdef16d;
      }
    }
  }
  struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_load_result_n121 = hxc_l_activeLevel;
  hxc_l_gc_roots[103] = (const void *)hxc_l_tmp_load_result_n121;
  if (hxc_l_tmp_load_result_n121 == NULL)
  {
    abort();
  }
  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_class_field_load_result_n122 = (*hxc_l_tmp_load_result_n121).hxc_activeView;
  hxc_l_gc_roots[104] = (const void *)hxc_l_tmp_class_field_load_result_n122;
  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_initialLevel = hxc_l_tmp_class_field_load_result_n122;
  hxc_l_gc_roots[105] = (const void *)hxc_l_activeLevel;
  struct hxc_caxecraft_content_ActiveContent *hxc_l_tmp_class_field_load_result_n124 = (*hxc_l_activeLevel).hxc_content;
  hxc_l_gc_roots[106] = (const void *)hxc_l_tmp_class_field_load_result_n124;
  if (hxc_l_tmp_class_field_load_result_n124 == NULL)
  {
    abort();
  }
  struct hxc_caxecraft_content_LoadedContentGeneration *hxc_l_tmp_class_field_load_result_n125 = (*hxc_l_tmp_class_field_load_result_n124).hxc_active;
  hxc_l_gc_roots[107] = (const void *)hxc_l_tmp_class_field_load_result_n125;
  if (hxc_l_tmp_class_field_load_result_n125 == NULL)
  {
    abort();
  }
  struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_class_field_load_result_n126 = (*hxc_l_tmp_class_field_load_result_n125).hxc_ownedSession;
  hxc_l_gc_roots[108] = (const void *)hxc_l_tmp_class_field_load_result_n126;
  struct hxc_caxecraft_domain_GameSession *hxc_l_initialSession = hxc_l_tmp_class_field_load_result_n126;
  struct hxc_caxecraft_content_RuntimeLevelCandidate *hxc_l_tmp_load_result_n127 = hxc_l_loadedCandidate;
  hxc_l_gc_roots[109] = (const void *)hxc_l_tmp_load_result_n127;
  if (hxc_l_tmp_load_result_n127 == NULL)
  {
    abort();
  }
  struct hxc_caxecraft_content_RuntimeLevelReceipt hxc_l_tmp_instance_call_result_n128 = hxc_caxecraft_content_RuntimeLevelCandidate_receipt(hxc_l_tmp_load_result_n127);
  hxc_l_receipt = hxc_l_tmp_instance_call_result_n128;
  if (hxc_io_println((hxc_string){ (const uint8_t *)"caxecraft: content-source=runtime-package", 41, true, NULL }) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_string_concat_result_n130 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
  if (hxc_string_concat_ref((hxc_string){ (const uint8_t *)"caxecraft: content-path=", 24, true, NULL }, hxc_l_receipt.hxc_logicalPath, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n130) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_tmp_sys_println_string_argument_owner_n57 = hxc_l_tmp_string_concat_result_n130;
  if (hxc_io_println(hxc_l_tmp_sys_println_string_argument_owner_n57) != HXC_STATUS_OK)
  {
    if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n57) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_record_f6127605_destroy(&hxc_l_receipt);
    if (hxc_string_release(&hxc_l_levelLabel) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_enum_4b68fff2_destroy(&hxc_l_g_hccea2de18028);
    if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_optional_0b09f110_destroy(&hxc_l_activeEditorTestPlay);
    hxc_enum_11853fd1_destroy(&hxc_l_g_h1d08383de4f8);
    hxc_record_f6127605_destroy(&hxc_l_tmp_record_field_logicalPath_receiver_owner_n23);
    hxc_enum_777c0102_destroy(&hxc_l_g_h6904c3060e30);
    hxc_record_8aab5967_destroy(&hxc_l_tmp_managed_flow_owner_n17);
    hxc_enum_d4806d01_destroy(&hxc_l_g_h1d9290112915);
    hxc_enum_fcb4401b_destroy(&hxc_l_g_h14daa0fd57c5);
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    abort();
  }
  if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n57) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_tmp_std_string_int_result_n133 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
  if (hxc_string_from_int32(hxc_l_receipt.hxc_inputHash, hxc_default_allocator(), &hxc_l_tmp_std_string_int_result_n133) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_tmp_string_concat_right_owner_n58 = hxc_l_tmp_std_string_int_result_n133;
  hxc_string hxc_l_tmp_string_concat_result_n135 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
  if (hxc_string_concat_ref((hxc_string){ (const uint8_t *)"caxecraft: content-input-hash=", 30, true, NULL }, hxc_l_tmp_string_concat_right_owner_n58, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n135) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_tmp_sys_println_string_argument_owner_n59 = hxc_l_tmp_string_concat_result_n135;
  if (hxc_io_println(hxc_l_tmp_sys_println_string_argument_owner_n59) != HXC_STATUS_OK)
  {
    if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n59) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n58) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_record_f6127605_destroy(&hxc_l_receipt);
    if (hxc_string_release(&hxc_l_levelLabel) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_enum_4b68fff2_destroy(&hxc_l_g_hccea2de18028);
    if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_optional_0b09f110_destroy(&hxc_l_activeEditorTestPlay);
    hxc_enum_11853fd1_destroy(&hxc_l_g_h1d08383de4f8);
    hxc_record_f6127605_destroy(&hxc_l_tmp_record_field_logicalPath_receiver_owner_n23);
    hxc_enum_777c0102_destroy(&hxc_l_g_h6904c3060e30);
    hxc_record_8aab5967_destroy(&hxc_l_tmp_managed_flow_owner_n17);
    hxc_enum_d4806d01_destroy(&hxc_l_g_h1d9290112915);
    hxc_enum_fcb4401b_destroy(&hxc_l_g_h14daa0fd57c5);
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    abort();
  }
  if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n59) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n58) != HXC_STATUS_OK)
  {
    abort();
  }
  struct hxc_caxecraft_content_RuntimeContentGeneration *hxc_l_tmp_load_result_n137 = hxc_l_runtimeContent;
  hxc_l_gc_roots[110] = (const void *)hxc_l_tmp_load_result_n137;
  if (hxc_l_tmp_load_result_n137 == NULL)
  {
    abort();
  }
  struct hxc_caxecraft_content_RuntimeLevelCandidate *hxc_l_tmp_class_field_load_result_n138 = (*hxc_l_tmp_load_result_n137).hxc_loadedLevel;
  hxc_l_gc_roots[111] = (const void *)hxc_l_tmp_class_field_load_result_n138;
  if (hxc_l_tmp_class_field_load_result_n138 == NULL)
  {
    abort();
  }
  struct hxc_caxecraft_content_LoadedContentGeneration *hxc_l_tmp_class_field_load_result_n139 = (*hxc_l_tmp_class_field_load_result_n138).hxc_loadedGeneration;
  hxc_l_gc_roots[112] = (const void *)hxc_l_tmp_class_field_load_result_n139;
  if (hxc_l_tmp_class_field_load_result_n139 == NULL)
  {
    abort();
  }
  int32_t hxc_l_tmp_class_field_load_result_n140 = (*hxc_l_tmp_class_field_load_result_n139).hxc_generationIdValue;
  hxc_string hxc_l_tmp_std_string_int_result_n141 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
  if (hxc_string_from_int32(hxc_l_tmp_class_field_load_result_n140, hxc_default_allocator(), &hxc_l_tmp_std_string_int_result_n141) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_tmp_string_concat_right_owner_n60 = hxc_l_tmp_std_string_int_result_n141;
  hxc_string hxc_l_tmp_string_concat_result_n143 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
  if (hxc_string_concat_ref((hxc_string){ (const uint8_t *)"caxecraft: content-generation=", 30, true, NULL }, hxc_l_tmp_string_concat_right_owner_n60, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n143) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_tmp_sys_println_string_argument_owner_n61 = hxc_l_tmp_string_concat_result_n143;
  if (hxc_io_println(hxc_l_tmp_sys_println_string_argument_owner_n61) != HXC_STATUS_OK)
  {
    if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n61) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n60) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_record_f6127605_destroy(&hxc_l_receipt);
    if (hxc_string_release(&hxc_l_levelLabel) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_enum_4b68fff2_destroy(&hxc_l_g_hccea2de18028);
    if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_optional_0b09f110_destroy(&hxc_l_activeEditorTestPlay);
    hxc_enum_11853fd1_destroy(&hxc_l_g_h1d08383de4f8);
    hxc_record_f6127605_destroy(&hxc_l_tmp_record_field_logicalPath_receiver_owner_n23);
    hxc_enum_777c0102_destroy(&hxc_l_g_h6904c3060e30);
    hxc_record_8aab5967_destroy(&hxc_l_tmp_managed_flow_owner_n17);
    hxc_enum_d4806d01_destroy(&hxc_l_g_h1d9290112915);
    hxc_enum_fcb4401b_destroy(&hxc_l_g_h14daa0fd57c5);
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    abort();
  }
  if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n61) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n60) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_windowFlags = hxc_i32_bit_or(64, 4);
  hxc_l_windowFlags = hxc_i32_bit_or(hxc_l_windowFlags, 8192);
  SetConfigFlags((uint32_t)hxc_l_windowFlags);
  InitWindow((int32_t)1280, (int32_t)720, "Caxecraft \342\200\224 Haxe shaped into careful C");
  bool hxc_l_tmp_native_call_result_n147 = IsWindowReady();
  if (!hxc_l_tmp_native_call_result_n147)
  {
    hxc_record_f6127605_destroy(&hxc_l_receipt);
    if (hxc_string_release(&hxc_l_levelLabel) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_enum_4b68fff2_destroy(&hxc_l_g_hccea2de18028);
    if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_optional_0b09f110_destroy(&hxc_l_activeEditorTestPlay);
    hxc_enum_11853fd1_destroy(&hxc_l_g_h1d08383de4f8);
    hxc_record_f6127605_destroy(&hxc_l_tmp_record_field_logicalPath_receiver_owner_n23);
    hxc_enum_777c0102_destroy(&hxc_l_g_h6904c3060e30);
    hxc_record_8aab5967_destroy(&hxc_l_tmp_managed_flow_owner_n17);
    hxc_enum_d4806d01_destroy(&hxc_l_g_h1d9290112915);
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
  hxc_string hxc_l_tmp_cstring_ref_constant_owner_n64 = (hxc_string){ (const uint8_t *)"assets/showcase/title-panorama.png", 34, true, NULL };
  hxc_borrowed_cstring hxc_l_tmp_string_borrow_cstring_result_n149 = HXC_BORROWED_CSTRING_INITIALIZER;
  if (hxc_string_borrow_cstring(&hxc_l_tmp_cstring_ref_constant_owner_n64, &hxc_l_tmp_string_borrow_cstring_result_n149) != HXC_STATUS_OK)
  {
    abort();
  }
  struct Texture hxc_l_tmp_native_call_result_n150 = LoadTexture(hxc_l_tmp_string_borrow_cstring_result_n149.data);
  struct Texture hxc_l_titleTexture = hxc_l_tmp_native_call_result_n150;
  bool hxc_l_tmp_native_call_result_n152 = IsTextureValid(hxc_l_titleTexture);
  bool hxc_l_titleTextureReady = hxc_l_tmp_native_call_result_n152;
  hxc_string hxc_l_tmp_cstring_ref_constant_owner_n67 = (hxc_string){ (const uint8_t *)"assets/branding/caxecraft-wordmark.png", 38, true, NULL };
  hxc_borrowed_cstring hxc_l_tmp_string_borrow_cstring_result_n154 = HXC_BORROWED_CSTRING_INITIALIZER;
  if (hxc_string_borrow_cstring(&hxc_l_tmp_cstring_ref_constant_owner_n67, &hxc_l_tmp_string_borrow_cstring_result_n154) != HXC_STATUS_OK)
  {
    abort();
  }
  struct Texture hxc_l_tmp_native_call_result_n155 = LoadTexture(hxc_l_tmp_string_borrow_cstring_result_n154.data);
  struct Texture hxc_l_wordmarkTexture = hxc_l_tmp_native_call_result_n155;
  bool hxc_l_tmp_native_call_result_n157 = IsTextureValid(hxc_l_wordmarkTexture);
  bool hxc_l_wordmarkTextureReady = hxc_l_tmp_native_call_result_n157;
  hxc_string hxc_l_tmp_cstring_ref_constant_owner_n70 = (hxc_string){ (const uint8_t *)"assets/atlases/hud.png", 22, true, NULL };
  hxc_borrowed_cstring hxc_l_tmp_string_borrow_cstring_result_n159 = HXC_BORROWED_CSTRING_INITIALIZER;
  if (hxc_string_borrow_cstring(&hxc_l_tmp_cstring_ref_constant_owner_n70, &hxc_l_tmp_string_borrow_cstring_result_n159) != HXC_STATUS_OK)
  {
    abort();
  }
  struct Texture hxc_l_tmp_native_call_result_n160 = LoadTexture(hxc_l_tmp_string_borrow_cstring_result_n159.data);
  struct Texture hxc_l_hudTexture = hxc_l_tmp_native_call_result_n160;
  bool hxc_l_tmp_native_call_result_n162 = IsTextureValid(hxc_l_hudTexture);
  bool hxc_l_hudTextureReady = hxc_l_tmp_native_call_result_n162;
  hxc_string hxc_l_tmp_cstring_ref_constant_owner_n73 = (hxc_string){ (const uint8_t *)"assets/atlases/items.png", 24, true, NULL };
  hxc_borrowed_cstring hxc_l_tmp_string_borrow_cstring_result_n164 = HXC_BORROWED_CSTRING_INITIALIZER;
  if (hxc_string_borrow_cstring(&hxc_l_tmp_cstring_ref_constant_owner_n73, &hxc_l_tmp_string_borrow_cstring_result_n164) != HXC_STATUS_OK)
  {
    abort();
  }
  struct Texture hxc_l_tmp_native_call_result_n165 = LoadTexture(hxc_l_tmp_string_borrow_cstring_result_n164.data);
  struct Texture hxc_l_itemTexture = hxc_l_tmp_native_call_result_n165;
  bool hxc_l_tmp_native_call_result_n167 = IsTextureValid(hxc_l_itemTexture);
  bool hxc_l_itemTextureReady = hxc_l_tmp_native_call_result_n167;
  hxc_string hxc_l_tmp_cstring_ref_constant_owner_n76 = (hxc_string){ (const uint8_t *)"assets/atlases/adventure-items.png", 34, true, NULL };
  hxc_borrowed_cstring hxc_l_tmp_string_borrow_cstring_result_n169 = HXC_BORROWED_CSTRING_INITIALIZER;
  if (hxc_string_borrow_cstring(&hxc_l_tmp_cstring_ref_constant_owner_n76, &hxc_l_tmp_string_borrow_cstring_result_n169) != HXC_STATUS_OK)
  {
    abort();
  }
  struct Texture hxc_l_tmp_native_call_result_n170 = LoadTexture(hxc_l_tmp_string_borrow_cstring_result_n169.data);
  struct Texture hxc_l_adventureItemTexture = hxc_l_tmp_native_call_result_n170;
  bool hxc_l_tmp_native_call_result_n172 = IsTextureValid(hxc_l_adventureItemTexture);
  bool hxc_l_adventureItemTextureReady = hxc_l_tmp_native_call_result_n172;
  hxc_string hxc_l_tmp_cstring_ref_constant_owner_n79 = (hxc_string){ (const uint8_t *)"assets/atlases/entities.png", 27, true, NULL };
  hxc_borrowed_cstring hxc_l_tmp_string_borrow_cstring_result_n174 = HXC_BORROWED_CSTRING_INITIALIZER;
  if (hxc_string_borrow_cstring(&hxc_l_tmp_cstring_ref_constant_owner_n79, &hxc_l_tmp_string_borrow_cstring_result_n174) != HXC_STATUS_OK)
  {
    abort();
  }
  struct Texture hxc_l_tmp_native_call_result_n175 = LoadTexture(hxc_l_tmp_string_borrow_cstring_result_n174.data);
  struct Texture hxc_l_entityTexture = hxc_l_tmp_native_call_result_n175;
  bool hxc_l_tmp_native_call_result_n177 = IsTextureValid(hxc_l_entityTexture);
  bool hxc_l_entityTextureReady = hxc_l_tmp_native_call_result_n177;
  struct Texture hxc_l_tmp_load_result_n178 = hxc_l_hudTexture;
  bool hxc_l_tmp_load_result_n179 = hxc_l_hudTextureReady;
  struct Texture hxc_l_tmp_load_result_n180 = hxc_l_itemTexture;
  bool hxc_l_tmp_load_result_n181 = hxc_l_itemTextureReady;
  struct Texture hxc_l_tmp_load_result_n182 = hxc_l_adventureItemTexture;
  bool hxc_l_tmp_load_result_n183 = hxc_l_adventureItemTextureReady;
  struct Texture hxc_l_tmp_load_result_n184 = hxc_l_entityTexture;
  struct hxc_caxecraft_app_HudResources hxc_l_hudResources = (struct hxc_caxecraft_app_HudResources){ .hxc_adventureItemTexture = hxc_l_tmp_load_result_n182, .hxc_adventureItemTextureReady = hxc_l_tmp_load_result_n183, .hxc_entityTexture = hxc_l_tmp_load_result_n184, .hxc_entityTextureReady = hxc_l_entityTextureReady, .hxc_hudTexture = hxc_l_tmp_load_result_n178, .hxc_hudTextureReady = hxc_l_tmp_load_result_n179, .hxc_itemTexture = hxc_l_tmp_load_result_n180, .hxc_itemTextureReady = hxc_l_tmp_load_result_n181 };
  hxc_string hxc_l_tmp_cstring_ref_constant_owner_n83 = (hxc_string){ (const uint8_t *)"assets/atlases/terrain.png", 26, true, NULL };
  hxc_borrowed_cstring hxc_l_tmp_string_borrow_cstring_result_n188 = HXC_BORROWED_CSTRING_INITIALIZER;
  if (hxc_string_borrow_cstring(&hxc_l_tmp_cstring_ref_constant_owner_n83, &hxc_l_tmp_string_borrow_cstring_result_n188) != HXC_STATUS_OK)
  {
    abort();
  }
  struct Texture hxc_l_tmp_native_call_result_n189 = LoadTexture(hxc_l_tmp_string_borrow_cstring_result_n188.data);
  struct Texture hxc_l_terrainTexture = hxc_l_tmp_native_call_result_n189;
  bool hxc_l_tmp_native_call_result_n191 = IsTextureValid(hxc_l_terrainTexture);
  bool hxc_l_terrainTextureReady = hxc_l_tmp_native_call_result_n191;
  hxc_string hxc_l_tmp_cstring_ref_constant_owner_n86 = (hxc_string){ (const uint8_t *)"assets/atlases/adventure-terrain.png", 36, true, NULL };
  hxc_borrowed_cstring hxc_l_tmp_string_borrow_cstring_result_n193 = HXC_BORROWED_CSTRING_INITIALIZER;
  if (hxc_string_borrow_cstring(&hxc_l_tmp_cstring_ref_constant_owner_n86, &hxc_l_tmp_string_borrow_cstring_result_n193) != HXC_STATUS_OK)
  {
    abort();
  }
  struct Texture hxc_l_tmp_native_call_result_n194 = LoadTexture(hxc_l_tmp_string_borrow_cstring_result_n193.data);
  struct Texture hxc_l_adventureTerrainTexture = hxc_l_tmp_native_call_result_n194;
  bool hxc_l_tmp_native_call_result_n196 = IsTextureValid(hxc_l_adventureTerrainTexture);
  bool hxc_l_adventureTerrainTextureReady = hxc_l_tmp_native_call_result_n196;
  struct hxc_caxecraft_app_RuntimeTextureAtlasCatalog *hxc_l_tmp_call_result_n197 = hxc_caxecraft_app_RuntimeTextureAtlasCatalog_load((hxc_string){ (const uint8_t *)"assets/caxecraft-runtime-assets.json", 36, true, NULL });
  hxc_l_gc_roots[117] = (const void *)hxc_l_tmp_call_result_n197;
  struct hxc_caxecraft_app_RuntimeTextureAtlasCatalog *hxc_l_loadedRuntimeTextures = hxc_l_tmp_call_result_n197;
  hxc_l_gc_roots[118] = (const void *)hxc_l_loadedRuntimeTextures;
  hxc_l_gc_roots[119] = (const void *)NULL;
  if (!(hxc_l_loadedRuntimeTextures == NULL))
  {
    hxc_l_gc_roots[120] = (const void *)hxc_l_loadedRuntimeTextures;
    struct hxc_caxecraft_app_RuntimeTextureAtlasCatalog *hxc_l_runtimeTextures = hxc_l_loadedRuntimeTextures;
    struct hxc_caxecraft_app_RuntimeVoxelModelCatalog *hxc_l_tmp_managed_class_result_n216 = NULL;
    if (hxc_gc_allocate(&hxc_program_gc, &hxc_caxecraft_app_RuntimeVoxelModelCatalog_descriptor, (void **)&hxc_l_tmp_managed_class_result_n216) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[121] = (const void *)hxc_l_tmp_managed_class_result_n216;
    hxc_compiler_constructor_caxecraft_app_RuntimeVoxelModelCatalog(hxc_l_tmp_managed_class_result_n216);
    hxc_l_gc_roots[122] = (const void *)hxc_l_tmp_managed_class_result_n216;
    struct hxc_caxecraft_app_RuntimeVoxelModelCatalog *hxc_l_runtimeModels = hxc_l_tmp_managed_class_result_n216;
    struct hxc_caxecraft_app_VoxelFrameAnimationPlayer hxc_l_tmp_object_storage_n92 = { 0 };
    struct hxc_caxecraft_app_VoxelFrameAnimationPlayer *hxc_l_tmp_class_object_address_n217 = &hxc_l_tmp_object_storage_n92;
    hxc_compiler_constructor_caxecraft_app_VoxelFrameAnimationPlayer(hxc_l_tmp_class_object_address_n217);
    struct hxc_caxecraft_app_VoxelFrameAnimationPlayer *hxc_l_modelAnimations = hxc_l_tmp_class_object_address_n217;
    double hxc_l_cameraWaterBlend = 0.0;
    enum hxc_caxecraft_domain_PlayerCameraMode hxc_l_cameraMode = hxc_caxecraft_domain_PlayerCameraMode_FirstPerson;
    bool hxc_l_debugHudVisible = false;
    struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n219 = hxc_l_contentRegistry;
    hxc_l_gc_roots[123] = (const void *)hxc_l_tmp_load_result_n219;
    if (hxc_l_tmp_load_result_n219 == NULL)
    {
      abort();
    }
    struct hxc_compiler_interface_dispatch_caxecraft_scenario_ScenarioContentRegistry_value hxc_l_tmp_interface_value_n220 = (struct hxc_compiler_interface_dispatch_caxecraft_scenario_ScenarioContentRegistry_value){ .object = hxc_l_tmp_load_result_n219, .table = &hxc_itable_compiler_interface_dispatch_caxecraft_content_RuntimeContentRegistry_itable_layout_caxecraf_hb3f384641e1a61bf };
    hxc_l_gc_roots[124] = (const void *)hxc_l_tmp_interface_value_n220.object;
    struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_call_result_n221 = hxc_caxecraft_gameplay_StarterKit_starterInventory(hxc_l_tmp_interface_value_n220);
    hxc_l_inventory = hxc_l_tmp_call_result_n221;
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
    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n222 = hxc_l_initialLevel;
    hxc_l_gc_roots[125] = (const void *)hxc_l_tmp_load_result_n222;
    if (hxc_l_tmp_load_result_n222 == NULL)
    {
      abort();
    }
    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n223 = (*hxc_l_tmp_load_result_n222).hxc_levelPresentation;
    hxc_l_gc_roots[126] = (const void *)hxc_l_tmp_class_field_load_result_n223;
    if (hxc_l_tmp_class_field_load_result_n223 == NULL)
    {
      abort();
    }
    hxc_string hxc_l_tmp_class_field_load_result_n224 = (*hxc_l_tmp_class_field_load_result_n223).hxc_startingObjective;
    hxc_l_currentObjectiveId = hxc_l_tmp_class_field_load_result_n224;
    if (hxc_string_retain(hxc_l_currentObjectiveId) != HXC_STATUS_OK)
    {
      abort();
    }
    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n225 = hxc_l_initialSession;
    hxc_l_gc_roots[127] = (const void *)hxc_l_tmp_load_result_n225;
    hxc_l_gc_roots[128] = (const void *)hxc_l_initialLevel;
    struct hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget hxc_l_tmp_call_result_n227 = hxc_caxecraft_app_CaxecraftApp_nearestAvailableInteraction(hxc_l_tmp_load_result_n225, hxc_l_initialLevel);
    hxc_l_tmp_static_call_argument_0_owner_n102 = hxc_l_tmp_call_result_n227;
    enum hxc_caxecraft_app_InteractionPrompt hxc_l_tmp_call_result_n229 = hxc_caxecraft_app_CaxecraftApp_promptForAvailableInteraction(hxc_l_tmp_static_call_argument_0_owner_n102);
    enum hxc_caxecraft_app_InteractionPrompt hxc_l_availableInteractionPrompt = hxc_l_tmp_call_result_n229;
    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n230 = hxc_l_initialSession;
    hxc_l_gc_roots[129] = (const void *)hxc_l_tmp_load_result_n230;
    if (hxc_l_tmp_load_result_n230 == NULL)
    {
      abort();
    }
    struct hxc_array_ref *hxc_l_tmp_instance_call_result_n231 = hxc_caxecraft_domain_GameSession_actorControllerStateSnapshots(hxc_l_tmp_load_result_n230);
    hxc_l_initialActorPhases = hxc_l_tmp_instance_call_result_n231;
    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n232 = hxc_l_initialSession;
    hxc_l_gc_roots[130] = (const void *)hxc_l_tmp_load_result_n232;
    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n233 = hxc_l_initialLevel;
    hxc_l_gc_roots[131] = (const void *)hxc_l_tmp_load_result_n233;
    struct hxc_array_ref *hxc_l_tmp_call_result_n235 = hxc_caxecraft_app_EnemyRoster_observeEnemies(hxc_l_tmp_load_result_n232, hxc_l_tmp_load_result_n233, hxc_l_initialActorPhases);
    hxc_l_initialEnemies = hxc_l_tmp_call_result_n235;
    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n236 = hxc_l_initialSession;
    hxc_l_gc_roots[132] = (const void *)hxc_l_tmp_load_result_n236;
    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n237 = hxc_l_initialLevel;
    hxc_l_gc_roots[133] = (const void *)hxc_l_tmp_load_result_n237;
    bool hxc_l_tmp_call_result_n239 = hxc_caxecraft_app_CaxecraftApp_dialogueActorsAreValid(hxc_l_tmp_load_result_n236, hxc_l_tmp_load_result_n237, hxc_l_initialActorPhases);
    bool hxc_l_tmp_short_circuit_result_n105 = !hxc_l_tmp_call_result_n239;
    if (!!hxc_l_tmp_call_result_n239)
    {
      bool hxc_l_tmp_array_reference_equality_result_n106 = hxc_l_initialEnemies == NULL;
      hxc_l_tmp_short_circuit_result_n105 = hxc_l_tmp_array_reference_equality_result_n106;
    }
    if (hxc_l_tmp_short_circuit_result_n105)
    {
      if (hxc_array_ref_release(hxc_l_initialEnemies) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_ref_release(hxc_l_initialActorPhases) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_enum_2c0e695d_destroy(&hxc_l_tmp_static_call_argument_0_owner_n102);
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
      if (hxc_array_ref_release(hxc_l_tmp_object_storage_n92.hxc_stateStartTicks) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_ref_release(hxc_l_tmp_object_storage_n92.hxc_stateIds) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_ref_release(hxc_l_tmp_object_storage_n92.hxc_objectIds) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_record_f6127605_destroy(&hxc_l_receipt);
      if (hxc_string_release(&hxc_l_levelLabel) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_enum_4b68fff2_destroy(&hxc_l_g_hccea2de18028);
      if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_optional_0b09f110_destroy(&hxc_l_activeEditorTestPlay);
      hxc_enum_11853fd1_destroy(&hxc_l_g_h1d08383de4f8);
      hxc_record_f6127605_destroy(&hxc_l_tmp_record_field_logicalPath_receiver_owner_n23);
      hxc_enum_777c0102_destroy(&hxc_l_g_h6904c3060e30);
      hxc_record_8aab5967_destroy(&hxc_l_tmp_managed_flow_owner_n17);
      hxc_enum_d4806d01_destroy(&hxc_l_g_h1d9290112915);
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
    struct hxc_array_ref *hxc_l_tmp_array_create_result_n245 = NULL;
    if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(struct hxc_caxecraft_gameplay_ItemDropState), _Alignof(struct hxc_caxecraft_gameplay_ItemDropState), NULL, hxc_array_7ef113d8_element_copy, hxc_array_7ef113d8_element_assign, hxc_array_7ef113d8_element_destroy }, &hxc_l_tmp_array_create_result_n245) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_itemDrops = hxc_l_tmp_array_create_result_n245;
    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n246 = hxc_l_initialSession;
    hxc_l_gc_roots[134] = (const void *)hxc_l_tmp_load_result_n246;
    if (hxc_l_tmp_load_result_n246 == NULL)
    {
      abort();
    }
    struct hxc_caxecraft_domain_GameView hxc_l_tmp_instance_call_result_n247 = hxc_caxecraft_domain_GameSession_view(hxc_l_tmp_load_result_n246);
    hxc_l_tmp_static_call_argument_0_owner_n111 = hxc_l_tmp_instance_call_result_n247;
    struct hxc_caxecraft_domain_GameView hxc_l_tmp_static_call_argument_0_borrow_result_n248 = hxc_l_tmp_static_call_argument_0_owner_n111;
    struct hxc_array_ref *hxc_l_tmp_load_result_n249 = hxc_l_itemDrops;
    struct hxc_caxecraft_domain_LevelStart hxc_l_tmp_call_result_n251 = hxc_caxecraft_domain_PlayerBelongings_levelStart(hxc_l_tmp_static_call_argument_0_borrow_result_n248, hxc_l_tmp_load_result_n249, hxc_l_inventory);
    hxc_l_presentStart = hxc_l_tmp_call_result_n251;
    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n252 = hxc_l_initialLevel;
    hxc_l_gc_roots[135] = (const void *)hxc_l_tmp_load_result_n252;
    if (hxc_l_tmp_load_result_n252 == NULL)
    {
      abort();
    }
    struct hxc_caxecraft_scenario_ScenarioTransform hxc_l_tmp_class_field_load_result_n253 = (*hxc_l_tmp_load_result_n252).hxc_playerSpawn;
    struct hxc_caxecraft_app_RenderPosition hxc_l_tmp_call_result_n254 = hxc_caxecraft_app_SpawnCameraHeading_headingForSpawn(hxc_l_tmp_class_field_load_result_n253);
    struct hxc_caxecraft_app_RenderPosition hxc_l_initialHeading = hxc_l_tmp_call_result_n254;
    double hxc_l_lookX = hxc_l_initialHeading.hxc_x;
    double hxc_l_lookY = hxc_l_initialHeading.hxc_y;
    double hxc_l_lookZ = hxc_l_initialHeading.hxc_z;
    double hxc_l_accumulator = 0.0;
    hxc_l_gc_roots[136] = (const void *)hxc_l_initialSession;
    struct hxc_caxecraft_domain_GameView hxc_l_tmp_instance_call_result_n259 = hxc_caxecraft_domain_GameSession_view(hxc_l_initialSession);
    hxc_l_initialPresentation = hxc_l_tmp_instance_call_result_n259;
    if (!hxc_l_initialPresentation.hxc_valid)
    {
      hxc_record_42998d73_destroy(&hxc_l_initialPresentation);
      hxc_record_5a608f2c_destroy(&hxc_l_presentStart);
      hxc_record_42998d73_destroy(&hxc_l_tmp_static_call_argument_0_owner_n111);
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
      hxc_enum_2c0e695d_destroy(&hxc_l_tmp_static_call_argument_0_owner_n102);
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
      if (hxc_array_ref_release(hxc_l_tmp_object_storage_n92.hxc_stateStartTicks) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_ref_release(hxc_l_tmp_object_storage_n92.hxc_stateIds) != HXC_STATUS_OK)
      {
        abort();
      }
      if (hxc_array_ref_release(hxc_l_tmp_object_storage_n92.hxc_objectIds) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_record_f6127605_destroy(&hxc_l_receipt);
      if (hxc_string_release(&hxc_l_levelLabel) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_enum_4b68fff2_destroy(&hxc_l_g_hccea2de18028);
      if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_optional_0b09f110_destroy(&hxc_l_activeEditorTestPlay);
      hxc_enum_11853fd1_destroy(&hxc_l_g_h1d08383de4f8);
      hxc_record_f6127605_destroy(&hxc_l_tmp_record_field_logicalPath_receiver_owner_n23);
      hxc_enum_777c0102_destroy(&hxc_l_g_h6904c3060e30);
      hxc_record_8aab5967_destroy(&hxc_l_tmp_managed_flow_owner_n17);
      hxc_enum_d4806d01_destroy(&hxc_l_g_h1d9290112915);
      hxc_enum_fcb4401b_destroy(&hxc_l_g_h14daa0fd57c5);
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return;
    }
    struct hxc_caxecraft_app_MotionHistory hxc_l_tmp_call_result_n262 = hxc_caxecraft_app_MotionInterpolation_start(hxc_l_initialPresentation.hxc_localPlayer.hxc_body);
    struct hxc_caxecraft_app_MotionHistory hxc_l_motionHistory = hxc_l_tmp_call_result_n262;
    hxc_l_gc_roots[137] = (const void *)NULL;
    struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_preparedPortal = NULL;
    hxc_l_gc_roots[138] = (const void *)hxc_l_campaign;
    struct hxc_caxecraft_content_CampaignManifest *hxc_l_initialCampaign = hxc_l_campaign;
    hxc_l_gc_roots[139] = (const void *)hxc_l_campaignLevel;
    struct hxc_caxecraft_content_CampaignLevel *hxc_l_initialCampaignLevel = hxc_l_campaignLevel;
    struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n265 = hxc_l_initialCampaign;
    hxc_l_gc_roots[140] = (const void *)hxc_l_tmp_load_result_n265;
    hxc_l_gc_roots[141] = (const void *)NULL;
    bool hxc_l_tmp_short_circuit_result_n122 = hxc_l_tmp_load_result_n265 != NULL;
    if (hxc_l_tmp_load_result_n265 != NULL)
    {
      hxc_l_gc_roots[142] = (const void *)hxc_l_initialCampaignLevel;
      hxc_l_gc_roots[143] = (const void *)NULL;
      hxc_l_tmp_short_circuit_result_n122 = hxc_l_initialCampaignLevel != NULL;
    }
    if (hxc_l_tmp_short_circuit_result_n122)
    {
      int32_t hxc_l_tmp_record_field_load_result_n268 = hxc_l_initialPresentation.hxc_localPlayer.hxc_id;
      int32_t hxc_l_tmp_record_field_load_result_n269 = hxc_l_initialPresentation.hxc_localPlayer.hxc_vitals.hxc_health;
      struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n270 = hxc_l_contentRegistry;
      hxc_l_gc_roots[144] = (const void *)hxc_l_tmp_load_result_n270;
      if (hxc_l_tmp_load_result_n270 == NULL)
      {
        abort();
      }
      struct hxc_caxecraft_domain_AquaticProfile hxc_l_tmp_instance_call_result_n271 = hxc_caxecraft_content_RuntimeContentRegistry_defaultAquaticProfile(hxc_l_tmp_load_result_n270);
      struct hxc_caxecraft_content_LevelPlayerOptions hxc_l_portalPlayer = (struct hxc_caxecraft_content_LevelPlayerOptions){ .hxc_aquaticProfile = hxc_l_tmp_instance_call_result_n271, .hxc_entityId = hxc_l_tmp_record_field_load_result_n268, .hxc_initialHealth = hxc_l_tmp_record_field_load_result_n269 };
      struct hxc_caxecraft_content_ContentPackageStore *hxc_l_tmp_load_result_n273 = hxc_l_contentStore;
      hxc_l_gc_roots[145] = (const void *)hxc_l_tmp_load_result_n273;
      struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n274 = hxc_l_initialCampaign;
      hxc_l_gc_roots[146] = (const void *)hxc_l_tmp_load_result_n274;
      struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n275 = hxc_l_initialCampaignLevel;
      hxc_l_gc_roots[147] = (const void *)hxc_l_tmp_load_result_n275;
      struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n276 = hxc_l_initialLevel;
      hxc_l_gc_roots[148] = (const void *)hxc_l_tmp_load_result_n276;
      struct hxc_caxecraft_content_ContentGenerationSequence *hxc_l_tmp_load_result_n277 = hxc_l_generationSequence;
      hxc_l_gc_roots[149] = (const void *)hxc_l_tmp_load_result_n277;
      if (hxc_l_tmp_load_result_n277 == NULL)
      {
        abort();
      }
      int32_t hxc_l_tmp_instance_call_result_n278 = hxc_caxecraft_content_ContentGenerationSequence_allocate(hxc_l_tmp_load_result_n277);
      struct hxc_caxecraft_content_LevelPlayerOptions hxc_l_tmp_load_result_n279 = hxc_l_portalPlayer;
      hxc_l_gc_roots[150] = (const void *)(struct hxc_caxecraft_app_CampaignPortalPreloadRequest){ .hxc_campaign = hxc_l_tmp_load_result_n274, .hxc_nextGeneration = hxc_l_tmp_instance_call_result_n278, .hxc_playerOptions = hxc_l_tmp_load_result_n279, .hxc_sourceLevel = hxc_l_tmp_load_result_n275, .hxc_sourceView = hxc_l_tmp_load_result_n276, .hxc_store = hxc_l_tmp_load_result_n273 }.hxc_campaign;
      hxc_l_gc_roots[151] = (const void *)(struct hxc_caxecraft_app_CampaignPortalPreloadRequest){ .hxc_campaign = hxc_l_tmp_load_result_n274, .hxc_nextGeneration = hxc_l_tmp_instance_call_result_n278, .hxc_playerOptions = hxc_l_tmp_load_result_n279, .hxc_sourceLevel = hxc_l_tmp_load_result_n275, .hxc_sourceView = hxc_l_tmp_load_result_n276, .hxc_store = hxc_l_tmp_load_result_n273 }.hxc_sourceLevel;
      hxc_l_gc_roots[152] = (const void *)(struct hxc_caxecraft_app_CampaignPortalPreloadRequest){ .hxc_campaign = hxc_l_tmp_load_result_n274, .hxc_nextGeneration = hxc_l_tmp_instance_call_result_n278, .hxc_playerOptions = hxc_l_tmp_load_result_n279, .hxc_sourceLevel = hxc_l_tmp_load_result_n275, .hxc_sourceView = hxc_l_tmp_load_result_n276, .hxc_store = hxc_l_tmp_load_result_n273 }.hxc_sourceView;
      hxc_l_gc_roots[153] = (const void *)(struct hxc_caxecraft_app_CampaignPortalPreloadRequest){ .hxc_campaign = hxc_l_tmp_load_result_n274, .hxc_nextGeneration = hxc_l_tmp_instance_call_result_n278, .hxc_playerOptions = hxc_l_tmp_load_result_n279, .hxc_sourceLevel = hxc_l_tmp_load_result_n275, .hxc_sourceView = hxc_l_tmp_load_result_n276, .hxc_store = hxc_l_tmp_load_result_n273 }.hxc_store;
      hxc_l_gc_roots[154] = (const void *)hxc_l_contentRegistry;
      struct hxc_compiler_interface_dispatch_caxecraft_scenario_ScenarioContentRegistry_value hxc_l_tmp_interface_value_n282 = (struct hxc_compiler_interface_dispatch_caxecraft_scenario_ScenarioContentRegistry_value){ .object = hxc_l_contentRegistry, .table = &hxc_itable_compiler_interface_dispatch_caxecraft_content_RuntimeContentRegistry_itable_layout_caxecraf_hb3f384641e1a61bf };
      hxc_l_gc_roots[155] = (const void *)hxc_l_tmp_interface_value_n282.object;
      hxc_l_gc_roots[156] = (const void *)hxc_l_contentRegistry;
      struct hxc_compiler_interface_dispatch_caxecraft_content_LevelContentResolver_value hxc_l_tmp_interface_value_n284 = (struct hxc_compiler_interface_dispatch_caxecraft_content_LevelContentResolver_value){ .object = hxc_l_contentRegistry, .table = &hxc_itable_compiler_interface_dispatch_caxecraft_content_RuntimeContentRegistry_itable_layout_caxecraf_h82ca4f24ca7a7b5a };
      hxc_l_gc_roots[157] = (const void *)hxc_l_tmp_interface_value_n284.object;
      struct hxc_caxecraft_app_CampaignPortalPreloadResult hxc_l_tmp_call_result_n285 = hxc_caxecraft_app_CampaignPortal_preloadCampaignPortal((struct hxc_caxecraft_app_CampaignPortalPreloadRequest){ .hxc_campaign = hxc_l_tmp_load_result_n274, .hxc_nextGeneration = hxc_l_tmp_instance_call_result_n278, .hxc_playerOptions = hxc_l_tmp_load_result_n279, .hxc_sourceLevel = hxc_l_tmp_load_result_n275, .hxc_sourceView = hxc_l_tmp_load_result_n276, .hxc_store = hxc_l_tmp_load_result_n273 }, hxc_l_tmp_interface_value_n282, hxc_l_tmp_interface_value_n284);
      hxc_l_gc_roots[158] = hxc_l_tmp_call_result_n285.hxc_tag == hxc_caxecraft_app_CampaignPortalPreloadResult_CampaignPortalReady ? (const void *)hxc_l_tmp_call_result_n285.hxc_payload.hxc_CampaignPortalReady.hxc_portal : NULL;
      hxc_l_g_h4369491f9fab = hxc_l_tmp_call_result_n285;
      hxc_l_gc_roots[159] = hxc_l_g_h4369491f9fab.hxc_tag == hxc_caxecraft_app_CampaignPortalPreloadResult_CampaignPortalReady ? (const void *)hxc_l_g_h4369491f9fab.hxc_payload.hxc_CampaignPortalReady.hxc_portal : NULL;
      switch (hxc_l_g_h4369491f9fab.hxc_tag) {
        case hxc_caxecraft_app_CampaignPortalPreloadResult_CampaignPortalNotDeclared:
          {
            break;
          }
        case hxc_caxecraft_app_CampaignPortalPreloadResult_CampaignPortalReady:
          {
            hxc_l_gc_roots[160] = hxc_l_g_h4369491f9fab.hxc_tag == hxc_caxecraft_app_CampaignPortalPreloadResult_CampaignPortalReady ? (const void *)hxc_l_g_h4369491f9fab.hxc_payload.hxc_CampaignPortalReady.hxc_portal : NULL;
            if (hxc_l_g_h4369491f9fab.hxc_tag != hxc_caxecraft_app_CampaignPortalPreloadResult_CampaignPortalReady)
            {
              abort();
            }
            struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_tmp_enum_payload_project_n288 = hxc_l_g_h4369491f9fab.hxc_payload.hxc_CampaignPortalReady.hxc_portal;
            hxc_l_gc_roots[161] = (const void *)hxc_l_tmp_enum_payload_project_n288;
            struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_portal_h8a5c0fd3e7c7 = hxc_l_tmp_enum_payload_project_n288;
            hxc_l_gc_roots[162] = (const void *)hxc_l_portal_h8a5c0fd3e7c7;
            hxc_l_preparedPortal = hxc_l_portal_h8a5c0fd3e7c7;
            struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_tmp_load_result_n290 = hxc_l_portal_h8a5c0fd3e7c7;
            hxc_l_gc_roots[163] = (const void *)hxc_l_tmp_load_result_n290;
            if (hxc_l_tmp_load_result_n290 == NULL)
            {
              abort();
            }
            struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_class_field_load_result_n291 = (*hxc_l_tmp_load_result_n290).hxc_destinationValue;
            hxc_l_gc_roots[164] = (const void *)hxc_l_tmp_class_field_load_result_n291;
            if (hxc_l_tmp_class_field_load_result_n291 == NULL)
            {
              abort();
            }
            hxc_string hxc_l_tmp_class_field_load_result_n292 = (*hxc_l_tmp_class_field_load_result_n291).hxc_id;
            hxc_string hxc_l_tmp_string_concat_result_n293 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
            if (hxc_string_concat_ref((hxc_string){ (const uint8_t *)"caxecraft: campaign-portal=", 27, true, NULL }, hxc_l_tmp_class_field_load_result_n292, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n293) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_tmp_sys_println_string_argument_owner_n126 = hxc_l_tmp_string_concat_result_n293;
            if (hxc_io_println(hxc_l_tmp_sys_println_string_argument_owner_n126) != HXC_STATUS_OK)
            {
              if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n126) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_enum_9b450cfc_destroy(&hxc_l_g_h4369491f9fab);
              hxc_record_42998d73_destroy(&hxc_l_initialPresentation);
              hxc_record_5a608f2c_destroy(&hxc_l_presentStart);
              hxc_record_42998d73_destroy(&hxc_l_tmp_static_call_argument_0_owner_n111);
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
              hxc_enum_2c0e695d_destroy(&hxc_l_tmp_static_call_argument_0_owner_n102);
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
              if (hxc_array_ref_release(hxc_l_tmp_object_storage_n92.hxc_stateStartTicks) != HXC_STATUS_OK)
              {
                abort();
              }
              if (hxc_array_ref_release(hxc_l_tmp_object_storage_n92.hxc_stateIds) != HXC_STATUS_OK)
              {
                abort();
              }
              if (hxc_array_ref_release(hxc_l_tmp_object_storage_n92.hxc_objectIds) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_record_f6127605_destroy(&hxc_l_receipt);
              if (hxc_string_release(&hxc_l_levelLabel) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_enum_4b68fff2_destroy(&hxc_l_g_hccea2de18028);
              if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_optional_0b09f110_destroy(&hxc_l_activeEditorTestPlay);
              hxc_enum_11853fd1_destroy(&hxc_l_g_h1d08383de4f8);
              hxc_record_f6127605_destroy(&hxc_l_tmp_record_field_logicalPath_receiver_owner_n23);
              hxc_enum_777c0102_destroy(&hxc_l_g_h6904c3060e30);
              hxc_record_8aab5967_destroy(&hxc_l_tmp_managed_flow_owner_n17);
              hxc_enum_d4806d01_destroy(&hxc_l_g_h1d9290112915);
              hxc_enum_fcb4401b_destroy(&hxc_l_g_h14daa0fd57c5);
              if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
              {
                abort();
              }
              abort();
            }
            if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n126) != HXC_STATUS_OK)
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
      hxc_enum_9b450cfc_destroy(&hxc_l_g_h4369491f9fab);
    }
    bool hxc_l_jumpQueued = false;
    bool hxc_l_swordQueued = false;
    int32_t hxc_l_selectedMode = 0;
    int32_t hxc_l_locale = 0;
    bool hxc_l_showInitialTitle = true;
    enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n296 = hxc_caxecraft_app_AppScreen_initialScreen(hxc_l_showInitialTitle);
    enum hxc_caxecraft_app_AppScreen hxc_l_screen = hxc_l_tmp_call_result_n296;
    bool hxc_l_tmp_call_result_n298 = hxc_caxecraft_app_AppScreen_capturesPointer(hxc_l_screen);
    if (hxc_l_tmp_call_result_n298)
    {
      DisableCursor();
    }
    bool hxc_l_quit = false;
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
    struct hxc_caxecraft_app_LevelProblemBoard hxc_l_tmp_object_storage_n147 = { 0 };
    struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_class_object_address_n299 = &hxc_l_tmp_object_storage_n147;
    hxc_compiler_constructor_caxecraft_app_LevelProblemBoard(hxc_l_tmp_class_object_address_n299);
    struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_levelProblems = hxc_l_tmp_class_object_address_n299;
    while (1)
    {
      bool hxc_l_tmp_load_result_n300 = hxc_l_quit;
      bool hxc_l_tmp_short_circuit_result_n148 = !hxc_l_tmp_load_result_n300;
      if (!hxc_l_tmp_load_result_n300)
      {
        bool hxc_l_tmp_native_call_result_n301 = WindowShouldClose();
        hxc_l_tmp_short_circuit_result_n148 = !hxc_l_tmp_native_call_result_n301;
      }
      if (!hxc_l_tmp_short_circuit_result_n148)
      {
        break;
      }
      if (hxc_l_screen == hxc_caxecraft_app_AppScreen_EditorTestPlay)
      {
        hxc_l_gc_roots[175] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_runtime : NULL;
        hxc_l_gc_roots[176] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
        hxc_l_gc_roots[177] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
        hxc_l_gc_roots[178] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
        hxc_l_gc_roots[179] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
        hxc_l_run_h8e73484376f7 = hxc_l_activeEditorTestPlay;
        if (hxc_optional_0b09f110_retain(&hxc_l_run_h8e73484376f7) != HXC_STATUS_OK)
        {
          abort();
        }
        struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_tmp_load_result_n306 = hxc_l_run_h8e73484376f7;
        hxc_l_gc_roots[180] = hxc_l_tmp_load_result_n306.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n306.hxc_value.hxc_runtime : NULL;
        hxc_l_gc_roots[181] = hxc_l_tmp_load_result_n306.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n306.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
        hxc_l_gc_roots[182] = hxc_l_tmp_load_result_n306.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n306.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
        hxc_l_gc_roots[183] = hxc_l_tmp_load_result_n306.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n306.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
        hxc_l_gc_roots[184] = hxc_l_tmp_load_result_n306.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n306.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
        bool hxc_l_tmp_short_circuit_result_n150 = !hxc_l_tmp_load_result_n306.hxc_has_value;
        if (!!hxc_l_tmp_load_result_n306.hxc_has_value)
        {
          struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_tmp_load_result_n307 = hxc_l_run_h8e73484376f7;
          hxc_l_gc_roots[190] = hxc_l_tmp_load_result_n307.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n307.hxc_value.hxc_runtime : NULL;
          hxc_l_gc_roots[191] = hxc_l_tmp_load_result_n307.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n307.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
          hxc_l_gc_roots[192] = hxc_l_tmp_load_result_n307.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n307.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
          hxc_l_gc_roots[193] = hxc_l_tmp_load_result_n307.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n307.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
          hxc_l_gc_roots[194] = hxc_l_tmp_load_result_n307.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n307.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
          if (!hxc_l_tmp_load_result_n307.hxc_has_value)
          {
            abort();
          }
          hxc_l_gc_roots[195] = (const void *)hxc_l_tmp_load_result_n307.hxc_value.hxc_runtime;
          hxc_l_gc_roots[196] = (const void *)hxc_l_tmp_load_result_n307.hxc_value.hxc_snapshot.hxc_campaignLevel;
          hxc_l_gc_roots[197] = (const void *)hxc_l_tmp_load_result_n307.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel;
          hxc_l_gc_roots[198] = (const void *)hxc_l_tmp_load_result_n307.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal;
          hxc_l_gc_roots[199] = (const void *)hxc_l_tmp_load_result_n307.hxc_value.hxc_snapshot.hxc_preparedPortal;
          struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_optional_record_field_project_n309 = hxc_l_tmp_load_result_n307.hxc_value.hxc_runtime;
          hxc_l_gc_roots[200] = (const void *)hxc_l_tmp_optional_record_field_project_n309;
          if (hxc_l_tmp_optional_record_field_project_n309 == NULL)
          {
            abort();
          }
          struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_class_field_load_result_n310 = (*hxc_l_tmp_optional_record_field_project_n309).hxc_active;
          hxc_l_gc_roots[201] = (const void *)hxc_l_tmp_class_field_load_result_n310;
          hxc_l_gc_roots[202] = (const void *)NULL;
          hxc_l_tmp_short_circuit_result_n150 = hxc_l_tmp_class_field_load_result_n310 == NULL;
        }
        if (hxc_l_tmp_short_circuit_result_n150)
        {
          if (hxc_io_println((hxc_string){ (const uint8_t *)"caxecraft: editor Test Play lost its disposable runtime", 55, true, NULL }) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_l_gc_roots[203] = hxc_l_run_h8e73484376f7.hxc_has_value ? (const void *)hxc_l_run_h8e73484376f7.hxc_value.hxc_runtime : NULL;
          hxc_l_gc_roots[204] = hxc_l_run_h8e73484376f7.hxc_has_value ? (const void *)hxc_l_run_h8e73484376f7.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
          hxc_l_gc_roots[205] = hxc_l_run_h8e73484376f7.hxc_has_value ? (const void *)hxc_l_run_h8e73484376f7.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
          hxc_l_gc_roots[206] = hxc_l_run_h8e73484376f7.hxc_has_value ? (const void *)hxc_l_run_h8e73484376f7.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
          hxc_l_gc_roots[207] = hxc_l_run_h8e73484376f7.hxc_has_value ? (const void *)hxc_l_run_h8e73484376f7.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
          if (hxc_l_run_h8e73484376f7.hxc_has_value)
          {
            struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_tmp_load_result_n313 = hxc_l_run_h8e73484376f7;
            hxc_l_gc_roots[208] = hxc_l_tmp_load_result_n313.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n313.hxc_value.hxc_runtime : NULL;
            hxc_l_gc_roots[209] = hxc_l_tmp_load_result_n313.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n313.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
            hxc_l_gc_roots[210] = hxc_l_tmp_load_result_n313.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n313.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
            hxc_l_gc_roots[211] = hxc_l_tmp_load_result_n313.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n313.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
            hxc_l_gc_roots[212] = hxc_l_tmp_load_result_n313.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n313.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
            if (!hxc_l_tmp_load_result_n313.hxc_has_value)
            {
              abort();
            }
            hxc_l_gc_roots[213] = (const void *)hxc_l_tmp_load_result_n313.hxc_value.hxc_runtime;
            hxc_l_gc_roots[214] = (const void *)hxc_l_tmp_load_result_n313.hxc_value.hxc_snapshot.hxc_campaignLevel;
            hxc_l_gc_roots[215] = (const void *)hxc_l_tmp_load_result_n313.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel;
            hxc_l_gc_roots[216] = (const void *)hxc_l_tmp_load_result_n313.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal;
            hxc_l_gc_roots[217] = (const void *)hxc_l_tmp_load_result_n313.hxc_value.hxc_snapshot.hxc_preparedPortal;
            struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_optional_record_field_project_n315 = hxc_l_tmp_load_result_n313.hxc_value.hxc_runtime;
            hxc_l_gc_roots[218] = (const void *)hxc_l_tmp_optional_record_field_project_n315;
            if (hxc_l_tmp_optional_record_field_project_n315 == NULL)
            {
              abort();
            }
            hxc_caxecraft_app_EditorTestPlayRuntime_stop(hxc_l_tmp_optional_record_field_project_n315);
          }
          hxc_l_gc_roots[219] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_runtime : NULL;
          hxc_l_gc_roots[220] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
          hxc_l_gc_roots[221] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
          hxc_l_gc_roots[222] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
          hxc_l_gc_roots[223] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
          hxc_optional_0b09f110_destroy(&hxc_l_activeEditorTestPlay);
          hxc_l_activeEditorTestPlay = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false };
          struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n316 = hxc_l_editorScreen;
          hxc_l_gc_roots[224] = (const void *)hxc_l_tmp_load_result_n316;
          if (hxc_l_tmp_load_result_n316 == NULL)
          {
            abort();
          }
          hxc_l_tmp_instance_call_argument_1_owner_n151 = (struct hxc_optional_caxecraft_scenario_FlowFailure){ .hxc_has_value = false };
          hxc_caxecraft_app_CaxecraftEditorScreen_finishTestPlay(hxc_l_tmp_load_result_n316, false, hxc_l_tmp_instance_call_argument_1_owner_n151);
          hxc_l_quit = true;
          hxc_optional_6514a383_destroy(&hxc_l_tmp_instance_call_argument_1_owner_n151);
          hxc_optional_0b09f110_destroy(&hxc_l_run_h8e73484376f7);
          break;
        }
        else
        {
          hxc_optional_0b09f110_destroy(&hxc_l_run_h8e73484376f7);
        }
      }
      else
      {
        hxc_l_gc_roots[185] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_runtime : NULL;
        hxc_l_gc_roots[186] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
        hxc_l_gc_roots[187] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
        hxc_l_gc_roots[188] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
        hxc_l_gc_roots[189] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
        if (hxc_l_activeEditorTestPlay.hxc_has_value)
        {
          if (hxc_io_println((hxc_string){ (const uint8_t *)"caxecraft: editor Test Play runtime escaped its screen", 54, true, NULL }) != HXC_STATUS_OK)
          {
            abort();
          }
          struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_tmp_load_result_n319 = hxc_l_activeEditorTestPlay;
          hxc_l_gc_roots[225] = hxc_l_tmp_load_result_n319.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n319.hxc_value.hxc_runtime : NULL;
          hxc_l_gc_roots[226] = hxc_l_tmp_load_result_n319.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n319.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
          hxc_l_gc_roots[227] = hxc_l_tmp_load_result_n319.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n319.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
          hxc_l_gc_roots[228] = hxc_l_tmp_load_result_n319.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n319.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
          hxc_l_gc_roots[229] = hxc_l_tmp_load_result_n319.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n319.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
          if (!hxc_l_tmp_load_result_n319.hxc_has_value)
          {
            abort();
          }
          hxc_l_gc_roots[230] = (const void *)hxc_l_tmp_load_result_n319.hxc_value.hxc_runtime;
          hxc_l_gc_roots[231] = (const void *)hxc_l_tmp_load_result_n319.hxc_value.hxc_snapshot.hxc_campaignLevel;
          hxc_l_gc_roots[232] = (const void *)hxc_l_tmp_load_result_n319.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel;
          hxc_l_gc_roots[233] = (const void *)hxc_l_tmp_load_result_n319.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal;
          hxc_l_gc_roots[234] = (const void *)hxc_l_tmp_load_result_n319.hxc_value.hxc_snapshot.hxc_preparedPortal;
          struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_optional_record_field_project_n321 = hxc_l_tmp_load_result_n319.hxc_value.hxc_runtime;
          hxc_l_gc_roots[235] = (const void *)hxc_l_tmp_optional_record_field_project_n321;
          if (hxc_l_tmp_optional_record_field_project_n321 == NULL)
          {
            abort();
          }
          hxc_caxecraft_app_EditorTestPlayRuntime_stop(hxc_l_tmp_optional_record_field_project_n321);
          hxc_l_gc_roots[236] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_runtime : NULL;
          hxc_l_gc_roots[237] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
          hxc_l_gc_roots[238] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
          hxc_l_gc_roots[239] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
          hxc_l_gc_roots[240] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
          hxc_optional_0b09f110_destroy(&hxc_l_activeEditorTestPlay);
          hxc_l_activeEditorTestPlay = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false };
          struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n322 = hxc_l_editorScreen;
          hxc_l_gc_roots[241] = (const void *)hxc_l_tmp_load_result_n322;
          if (hxc_l_tmp_load_result_n322 == NULL)
          {
            abort();
          }
          hxc_l_tmp_instance_call_argument_1_owner_n152 = (struct hxc_optional_caxecraft_scenario_FlowFailure){ .hxc_has_value = false };
          hxc_caxecraft_app_CaxecraftEditorScreen_finishTestPlay(hxc_l_tmp_load_result_n322, false, hxc_l_tmp_instance_call_argument_1_owner_n152);
          hxc_l_quit = true;
          hxc_optional_6514a383_destroy(&hxc_l_tmp_instance_call_argument_1_owner_n152);
          break;
        }
      }
      bool hxc_l_tmp_call_result_n325 = hxc_caxecraft_app_AppScreen_showsLoading(hxc_l_screen);
      bool hxc_l_loadingAtFrameStart = hxc_l_tmp_call_result_n325;
      hxc_l_gc_roots[242] = (const void *)hxc_l_activeLevel;
      struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_frameLevelOwner = hxc_l_activeLevel;
      if (hxc_l_screen == hxc_caxecraft_app_AppScreen_EditorTestPlay)
      {
        hxc_l_gc_roots[243] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_runtime : NULL;
        hxc_l_gc_roots[244] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
        hxc_l_gc_roots[245] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
        hxc_l_gc_roots[246] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
        hxc_l_gc_roots[247] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
        hxc_l_run_h3d2d0d748426 = hxc_l_activeEditorTestPlay;
        if (hxc_optional_0b09f110_retain(&hxc_l_run_h3d2d0d748426) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_gc_roots[248] = hxc_l_run_h3d2d0d748426.hxc_has_value ? (const void *)hxc_l_run_h3d2d0d748426.hxc_value.hxc_runtime : NULL;
        hxc_l_gc_roots[249] = hxc_l_run_h3d2d0d748426.hxc_has_value ? (const void *)hxc_l_run_h3d2d0d748426.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
        hxc_l_gc_roots[250] = hxc_l_run_h3d2d0d748426.hxc_has_value ? (const void *)hxc_l_run_h3d2d0d748426.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
        hxc_l_gc_roots[251] = hxc_l_run_h3d2d0d748426.hxc_has_value ? (const void *)hxc_l_run_h3d2d0d748426.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
        hxc_l_gc_roots[252] = hxc_l_run_h3d2d0d748426.hxc_has_value ? (const void *)hxc_l_run_h3d2d0d748426.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
        if (hxc_l_run_h3d2d0d748426.hxc_has_value)
        {
          struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_tmp_load_result_n331 = hxc_l_run_h3d2d0d748426;
          hxc_l_gc_roots[260] = hxc_l_tmp_load_result_n331.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n331.hxc_value.hxc_runtime : NULL;
          hxc_l_gc_roots[261] = hxc_l_tmp_load_result_n331.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n331.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
          hxc_l_gc_roots[262] = hxc_l_tmp_load_result_n331.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n331.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
          hxc_l_gc_roots[263] = hxc_l_tmp_load_result_n331.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n331.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
          hxc_l_gc_roots[264] = hxc_l_tmp_load_result_n331.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n331.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
          if (!hxc_l_tmp_load_result_n331.hxc_has_value)
          {
            abort();
          }
          hxc_l_gc_roots[265] = (const void *)hxc_l_tmp_load_result_n331.hxc_value.hxc_runtime;
          hxc_l_gc_roots[266] = (const void *)hxc_l_tmp_load_result_n331.hxc_value.hxc_snapshot.hxc_campaignLevel;
          hxc_l_gc_roots[267] = (const void *)hxc_l_tmp_load_result_n331.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel;
          hxc_l_gc_roots[268] = (const void *)hxc_l_tmp_load_result_n331.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal;
          hxc_l_gc_roots[269] = (const void *)hxc_l_tmp_load_result_n331.hxc_value.hxc_snapshot.hxc_preparedPortal;
          struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_optional_record_field_project_n333 = hxc_l_tmp_load_result_n331.hxc_value.hxc_runtime;
          hxc_l_gc_roots[270] = (const void *)hxc_l_tmp_optional_record_field_project_n333;
          if (hxc_l_tmp_optional_record_field_project_n333 == NULL)
          {
            abort();
          }
          struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_class_field_load_result_n334 = (*hxc_l_tmp_optional_record_field_project_n333).hxc_active;
          hxc_l_gc_roots[271] = (const void *)hxc_l_tmp_class_field_load_result_n334;
          struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_testLevel_h7a46bec91c3e = hxc_l_tmp_class_field_load_result_n334;
          hxc_l_gc_roots[272] = (const void *)hxc_l_testLevel_h7a46bec91c3e;
          hxc_l_gc_roots[273] = (const void *)NULL;
          if (hxc_l_testLevel_h7a46bec91c3e != NULL)
          {
            hxc_l_gc_roots[274] = (const void *)hxc_l_testLevel_h7a46bec91c3e;
            hxc_l_frameLevelOwner = hxc_l_testLevel_h7a46bec91c3e;
          }
        }
        hxc_optional_0b09f110_destroy(&hxc_l_run_h3d2d0d748426);
      }
      struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_load_result_n337 = hxc_l_frameLevelOwner;
      hxc_l_gc_roots[253] = (const void *)hxc_l_tmp_load_result_n337;
      if (hxc_l_tmp_load_result_n337 == NULL)
      {
        abort();
      }
      struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_class_field_load_result_n338 = (*hxc_l_tmp_load_result_n337).hxc_activeView;
      hxc_l_gc_roots[254] = (const void *)hxc_l_tmp_class_field_load_result_n338;
      struct hxc_caxecraft_app_PlayableLevelView *hxc_l_levelView_h16c29e5b8478 = hxc_l_tmp_class_field_load_result_n338;
      hxc_l_gc_roots[255] = (const void *)hxc_l_frameLevelOwner;
      struct hxc_caxecraft_content_ActiveContent *hxc_l_tmp_class_field_load_result_n340 = (*hxc_l_frameLevelOwner).hxc_content;
      hxc_l_gc_roots[256] = (const void *)hxc_l_tmp_class_field_load_result_n340;
      if (hxc_l_tmp_class_field_load_result_n340 == NULL)
      {
        abort();
      }
      struct hxc_caxecraft_content_LoadedContentGeneration *hxc_l_tmp_class_field_load_result_n341 = (*hxc_l_tmp_class_field_load_result_n340).hxc_active;
      hxc_l_gc_roots[257] = (const void *)hxc_l_tmp_class_field_load_result_n341;
      if (hxc_l_tmp_class_field_load_result_n341 == NULL)
      {
        abort();
      }
      struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_class_field_load_result_n342 = (*hxc_l_tmp_class_field_load_result_n341).hxc_ownedSession;
      hxc_l_gc_roots[258] = (const void *)hxc_l_tmp_class_field_load_result_n342;
      struct hxc_caxecraft_domain_GameSession *hxc_l_session = hxc_l_tmp_class_field_load_result_n342;
      struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n343 = hxc_l_session;
      hxc_l_gc_roots[259] = (const void *)hxc_l_tmp_load_result_n343;
      if (hxc_l_tmp_load_result_n343 == NULL)
      {
        abort();
      }
      struct hxc_caxecraft_domain_GameView hxc_l_tmp_instance_call_result_n344 = hxc_caxecraft_domain_GameSession_view(hxc_l_tmp_load_result_n343);
      hxc_l_initialView = hxc_l_tmp_instance_call_result_n344;
      if (!hxc_l_initialView.hxc_valid)
      {
        hxc_l_quit = true;
      }
      struct hxc_caxecraft_domain_Character hxc_l_character = hxc_l_initialView.hxc_localPlayer;
      bool hxc_l_recapturedThisFrame = false;
      bool hxc_l_resetMotionThisFrame = false;
      float hxc_l_tmp_native_call_result_n347 = GetFrameTime();
      double hxc_l_frameSeconds = (double)hxc_l_tmp_native_call_result_n347;
      if (hxc_l_frameSeconds > 0.25)
      {
        hxc_l_frameSeconds = 0.25;
      }
      bool hxc_l_tmp_native_call_result_n349 = IsWindowFocused();
      bool hxc_l_focused = hxc_l_tmp_native_call_result_n349;
      bool hxc_l_tmp_call_result_n351 = hxc_caxecraft_app_AppScreen_capturesPointer(hxc_l_screen);
      bool hxc_l_tmp_call_result_n353 = hxc_caxecraft_app_AppScreen_pausesSimulation(hxc_l_screen);
      bool hxc_l_tmp_load_result_n354 = hxc_l_focused;
      struct hxc_caxecraft_app_RaylibGameInputSample hxc_l_tmp_call_result_n356 = hxc_caxecraft_app_RaylibGameInput_sampleGameInput(hxc_l_tmp_call_result_n351, hxc_l_tmp_call_result_n353, hxc_l_tmp_load_result_n354, hxc_l_frameSeconds);
      struct hxc_caxecraft_app_RaylibGameInputSample hxc_l_realInput = hxc_l_tmp_call_result_n356;
      struct hxc_caxecraft_pilot_GameInputFrame hxc_l_frameInput = hxc_l_realInput.hxc_frame;
      int32_t hxc_l_promptDevice = hxc_l_realInput.hxc_promptDevice;
      bool hxc_l_tmp_call_result_n359 = hxc_caxecraft_app_RaylibGameInput_debugHudTogglePressed();
      if (hxc_l_tmp_call_result_n359)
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
      bool hxc_l_quitPressed = hxc_l_frameInput.hxc_quitPressed;
      int32_t hxc_l_hotbarSelection = hxc_l_frameInput.hxc_hotbarSelection;
      int32_t hxc_l_hotbarCycle = hxc_l_frameInput.hxc_hotbarCycle;
      bool hxc_l_menuNextPressed = hxc_l_frameInput.hxc_menuNextPressed;
      bool hxc_l_menuConfirmPressed = hxc_l_frameInput.hxc_menuConfirmPressed;
      bool hxc_l_descendHeld = hxc_l_frameInput.hxc_descendHeld;
      bool hxc_l_tmp_call_result_n380 = hxc_caxecraft_app_AppScreen_capturesPointer(hxc_l_screen);
      bool hxc_l_tmp_call_result_n381 = hxc_caxecraft_app_RaylibGameInput_cameraTogglePressed(hxc_l_tmp_call_result_n380);
      bool hxc_l_cameraTogglePressed = hxc_l_tmp_call_result_n381;
      bool hxc_l_tmp_load_result_n382 = hxc_l_focused;
      bool hxc_l_tmp_short_circuit_result_n188 = hxc_l_tmp_load_result_n382;
      if (hxc_l_tmp_load_result_n382)
      {
        bool hxc_l_tmp_call_result_n383 = hxc_caxecraft_app_RaylibGameInput_leaveLevelPressed();
        hxc_l_tmp_short_circuit_result_n188 = hxc_l_tmp_call_result_n383;
      }
      bool hxc_l_leaveLevelPressed = hxc_l_tmp_short_circuit_result_n188;
      struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n385 = hxc_l_levelProblems;
      if (hxc_l_tmp_load_result_n385 == NULL)
      {
        abort();
      }
      double hxc_l_tmp_load_result_n386 = hxc_l_frameSeconds;
      enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n387 = hxc_l_screen;
      int32_t hxc_l_tmp_record_field_load_result_n388 = hxc_l_character.hxc_vitals.hxc_health;
      bool hxc_l_tmp_call_result_n390 = hxc_caxecraft_app_LevelProblem_levelProblemIsVisible(hxc_l_tmp_load_result_n387, hxc_l_tmp_record_field_load_result_n388 <= 0, hxc_l_conversation.hxc_has_value);
      hxc_caxecraft_app_LevelProblemBoard_advance(hxc_l_tmp_load_result_n385, hxc_l_tmp_load_result_n386, hxc_l_tmp_call_result_n390);
      enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n391 = hxc_l_screen;
      bool hxc_l_tmp_load_result_n392 = hxc_l_focused;
      bool hxc_l_tmp_call_result_n394 = hxc_caxecraft_app_AppScreen_stopsEditorTestPlay(hxc_l_tmp_load_result_n391, hxc_l_tmp_load_result_n392, hxc_l_pausePressed);
      if (!hxc_l_tmp_call_result_n394)
      {
        hxc_l_gc_roots[285] = (const void *)NULL;
        struct hxc_caxecraft_content_CampaignLevel *hxc_l_requestedCampaignLevel = NULL;
        hxc_l_gc_roots[286] = (const void *)NULL;
        struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_requestedCampaignPortal = NULL;
        if (hxc_l_screen == hxc_caxecraft_app_AppScreen_Playing)
        {
          hxc_l_gc_roots[340] = (const void *)hxc_l_pendingCampaignPortal;
          hxc_l_requestedCampaignPortal = hxc_l_pendingCampaignPortal;
          hxc_l_gc_roots[341] = (const void *)NULL;
          hxc_l_pendingCampaignPortal = NULL;
        }
        bool hxc_l_tmp_load_result_n471 = hxc_l_loadingAtFrameStart;
        bool hxc_l_tmp_short_circuit_result_n204 = hxc_l_tmp_load_result_n471;
        if (hxc_l_tmp_load_result_n471)
        {
          hxc_l_tmp_short_circuit_result_n204 = hxc_l_loadingFramePresented;
        }
        if (hxc_l_tmp_short_circuit_result_n204)
        {
          hxc_l_gc_roots[342] = (const void *)hxc_l_pendingCampaignLevel;
          hxc_l_requestedCampaignLevel = hxc_l_pendingCampaignLevel;
        }
        bool hxc_l_requestedFromCampaignMenu = false;
        struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n475 = hxc_l_requestedCampaignLevel;
        hxc_l_gc_roots[343] = (const void *)hxc_l_tmp_load_result_n475;
        hxc_l_gc_roots[344] = (const void *)NULL;
        bool hxc_l_tmp_short_circuit_result_n207 = hxc_l_tmp_load_result_n475 != NULL;
        if (hxc_l_tmp_load_result_n475 != NULL)
        {
          hxc_l_tmp_short_circuit_result_n207 = hxc_l_loadingAtFrameStart;
        }
        bool hxc_l_requestedFromAuthoredExit = hxc_l_tmp_short_circuit_result_n207;
        bool hxc_l_tmp_load_result_n478 = hxc_l_quit;
        bool hxc_l_tmp_short_circuit_result_n208 = !hxc_l_tmp_load_result_n478;
        if (!hxc_l_tmp_load_result_n478)
        {
          enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n479 = hxc_l_screen;
          bool hxc_l_tmp_call_result_n481 = hxc_caxecraft_app_TitleMenuFlow_allowsCampaignTravel(hxc_l_tmp_load_result_n479, hxc_l_selectedMode);
          hxc_l_tmp_short_circuit_result_n208 = hxc_l_tmp_call_result_n481;
        }
        bool hxc_l_tmp_short_circuit_load_result_n482 = hxc_l_tmp_short_circuit_result_n208;
        bool hxc_l_tmp_short_circuit_result_n209 = hxc_l_tmp_short_circuit_load_result_n482;
        if (hxc_l_tmp_short_circuit_load_result_n482)
        {
          hxc_l_tmp_short_circuit_result_n209 = hxc_l_travelPressed;
        }
        if (hxc_l_tmp_short_circuit_result_n209)
        {
          hxc_l_gc_roots[345] = (const void *)hxc_l_campaign;
          struct hxc_caxecraft_content_CampaignManifest *hxc_l_selectedCampaign_h55c87f2b4807 = hxc_l_campaign;
          hxc_l_gc_roots[346] = (const void *)hxc_l_campaignLevel;
          struct hxc_caxecraft_content_CampaignLevel *hxc_l_sourceLevel = hxc_l_campaignLevel;
          struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n487 = hxc_l_selectedCampaign_h55c87f2b4807;
          hxc_l_gc_roots[347] = (const void *)hxc_l_tmp_load_result_n487;
          hxc_l_gc_roots[348] = (const void *)NULL;
          bool hxc_l_tmp_short_circuit_result_n212 = hxc_l_tmp_load_result_n487 != NULL;
          if (hxc_l_tmp_load_result_n487 != NULL)
          {
            hxc_l_gc_roots[349] = (const void *)hxc_l_sourceLevel;
            hxc_l_gc_roots[350] = (const void *)NULL;
            hxc_l_tmp_short_circuit_result_n212 = hxc_l_sourceLevel != NULL;
          }
          if (hxc_l_tmp_short_circuit_result_n212)
          {
            struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n490 = hxc_l_selectedCampaign_h55c87f2b4807;
            hxc_l_gc_roots[351] = (const void *)hxc_l_tmp_load_result_n490;
            if (hxc_l_tmp_load_result_n490 == NULL)
            {
              abort();
            }
            struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n491 = hxc_l_sourceLevel;
            hxc_l_gc_roots[352] = (const void *)hxc_l_tmp_load_result_n491;
            if (hxc_l_tmp_load_result_n491 == NULL)
            {
              abort();
            }
            hxc_string hxc_l_tmp_class_field_load_result_n492 = (*hxc_l_tmp_load_result_n491).hxc_id;
            struct hxc_caxecraft_content_CampaignTransition *hxc_l_tmp_instance_call_result_n493 = hxc_caxecraft_content_CampaignManifest_unambiguousTransitionFrom(hxc_l_tmp_load_result_n490, hxc_l_tmp_class_field_load_result_n492);
            hxc_l_gc_roots[353] = (const void *)hxc_l_tmp_instance_call_result_n493;
            struct hxc_caxecraft_content_CampaignTransition *hxc_l_transition_h599466b0fce2 = hxc_l_tmp_instance_call_result_n493;
            hxc_l_gc_roots[354] = (const void *)hxc_l_transition_h599466b0fce2;
            hxc_l_gc_roots[355] = (const void *)NULL;
            if (hxc_l_transition_h599466b0fce2 == NULL)
            {
              struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n495 = hxc_l_sourceLevel;
              hxc_l_gc_roots[356] = (const void *)hxc_l_tmp_load_result_n495;
              if (hxc_l_tmp_load_result_n495 == NULL)
              {
                abort();
              }
              hxc_string hxc_l_tmp_class_field_load_result_n496 = (*hxc_l_tmp_load_result_n495).hxc_id;
              hxc_string hxc_l_tmp_string_concat_result_n497 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
              if (hxc_string_concat_ref((hxc_string){ (const uint8_t *)"caxecraft: campaign travel requires exactly one outgoing transition from ", 73, true, NULL }, hxc_l_tmp_class_field_load_result_n496, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n497) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_l_tmp_sys_println_string_argument_owner_n214 = hxc_l_tmp_string_concat_result_n497;
              if (hxc_io_println(hxc_l_tmp_sys_println_string_argument_owner_n214) != HXC_STATUS_OK)
              {
                if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n214) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_record_42998d73_destroy(&hxc_l_initialView);
                hxc_optional_ec65b701_destroy(&hxc_l_tmp_object_storage_n147.hxc_shown);
                hxc_record_42998d73_destroy(&hxc_l_initialPresentation);
                hxc_record_5a608f2c_destroy(&hxc_l_presentStart);
                hxc_record_42998d73_destroy(&hxc_l_tmp_static_call_argument_0_owner_n111);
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
                hxc_enum_2c0e695d_destroy(&hxc_l_tmp_static_call_argument_0_owner_n102);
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
                if (hxc_array_ref_release(hxc_l_tmp_object_storage_n92.hxc_stateStartTicks) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_array_ref_release(hxc_l_tmp_object_storage_n92.hxc_stateIds) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_array_ref_release(hxc_l_tmp_object_storage_n92.hxc_objectIds) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_record_f6127605_destroy(&hxc_l_receipt);
                if (hxc_string_release(&hxc_l_levelLabel) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_enum_4b68fff2_destroy(&hxc_l_g_hccea2de18028);
                if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_optional_0b09f110_destroy(&hxc_l_activeEditorTestPlay);
                hxc_enum_11853fd1_destroy(&hxc_l_g_h1d08383de4f8);
                hxc_record_f6127605_destroy(&hxc_l_tmp_record_field_logicalPath_receiver_owner_n23);
                hxc_enum_777c0102_destroy(&hxc_l_g_h6904c3060e30);
                hxc_record_8aab5967_destroy(&hxc_l_tmp_managed_flow_owner_n17);
                hxc_enum_d4806d01_destroy(&hxc_l_g_h1d9290112915);
                hxc_enum_fcb4401b_destroy(&hxc_l_g_h14daa0fd57c5);
                if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
                {
                  abort();
                }
                abort();
              }
              if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n214) != HXC_STATUS_OK)
              {
                abort();
              }
            }
            else
            {
              struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n499 = hxc_l_selectedCampaign_h55c87f2b4807;
              hxc_l_gc_roots[357] = (const void *)hxc_l_tmp_load_result_n499;
              if (hxc_l_tmp_load_result_n499 == NULL)
              {
                abort();
              }
              struct hxc_caxecraft_content_CampaignTransition *hxc_l_tmp_load_result_n500 = hxc_l_transition_h599466b0fce2;
              hxc_l_gc_roots[358] = (const void *)hxc_l_tmp_load_result_n500;
              if (hxc_l_tmp_load_result_n500 == NULL)
              {
                abort();
              }
              hxc_string hxc_l_tmp_class_field_load_result_n501 = (*hxc_l_tmp_load_result_n500).hxc_destinationLevel;
              struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_instance_call_result_n502 = hxc_caxecraft_content_CampaignManifest_level(hxc_l_tmp_load_result_n499, hxc_l_tmp_class_field_load_result_n501);
              hxc_l_gc_roots[359] = (const void *)hxc_l_tmp_instance_call_result_n502;
              struct hxc_caxecraft_content_CampaignLevel *hxc_l_destination_h0d98e4fa631d = hxc_l_tmp_instance_call_result_n502;
              hxc_l_gc_roots[360] = (const void *)hxc_l_destination_h0d98e4fa631d;
              hxc_l_gc_roots[361] = (const void *)NULL;
              if (hxc_l_destination_h0d98e4fa631d == NULL)
              {
                if (hxc_io_println((hxc_string){ (const uint8_t *)"caxecraft: campaign destination disappeared after manifest validation", 69, true, NULL }) != HXC_STATUS_OK)
                {
                  abort();
                }
              }
              else
              {
                hxc_l_gc_roots[362] = (const void *)hxc_l_destination_h0d98e4fa631d;
                hxc_l_requestedCampaignLevel = hxc_l_destination_h0d98e4fa631d;
              }
            }
          }
        }
        bool hxc_l_tmp_call_result_n506 = hxc_caxecraft_app_AppScreen_showsCampaignSelection(hxc_l_screen);
        bool hxc_l_tmp_short_circuit_result_n216 = hxc_l_tmp_call_result_n506;
        if (hxc_l_tmp_call_result_n506)
        {
          hxc_l_tmp_short_circuit_result_n216 = hxc_l_focused;
        }
        if (hxc_l_tmp_short_circuit_result_n216)
        {
          bool hxc_l_tmp_native_call_result_n509 = IsKeyPressed((int32_t)76);
          if (hxc_l_tmp_native_call_result_n509)
          {
            struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n510 = hxc_l_uiCatalog;
            hxc_l_gc_roots[363] = (const void *)hxc_l_tmp_load_result_n510;
            if (hxc_l_tmp_load_result_n510 == NULL)
            {
              abort();
            }
            int32_t hxc_l_tmp_instance_call_result_n512 = hxc_caxecraft_localization_RuntimeUiCatalog_nextLocale(hxc_l_tmp_load_result_n510, hxc_l_locale);
            hxc_l_locale = hxc_l_tmp_instance_call_result_n512;
          }
          struct Vector2 hxc_l_tmp_native_call_result_n513 = GetMousePosition();
          struct Vector2 hxc_l_campaignMouse = hxc_l_tmp_native_call_result_n513;
          double hxc_l_tmp_static_call_argument_0_n219 = (double)hxc_l_campaignMouse.x;
          double hxc_l_tmp_static_call_argument_1_n220 = (double)hxc_l_campaignMouse.y;
          int32_t hxc_l_tmp_native_call_result_n518 = GetScreenWidth();
          int32_t hxc_l_tmp_static_call_argument_2_n221 = (int32_t)hxc_l_tmp_native_call_result_n518;
          int32_t hxc_l_tmp_native_call_result_n519 = GetScreenHeight();
          int32_t hxc_l_tmp_static_call_argument_3_n222 = (int32_t)hxc_l_tmp_native_call_result_n519;
          struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n520 = hxc_l_campaign;
          hxc_l_gc_roots[364] = (const void *)hxc_l_tmp_load_result_n520;
          hxc_l_gc_roots[365] = (const void *)NULL;
          int32_t hxc_l_tmp_conditional_result_n223 = 0;
          if (hxc_l_tmp_load_result_n520 == NULL)
          {
            hxc_l_tmp_conditional_result_n223 = 0;
          }
          else
          {
            struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n521 = hxc_l_campaign;
            hxc_l_gc_roots[366] = (const void *)hxc_l_tmp_load_result_n521;
            if (hxc_l_tmp_load_result_n521 == NULL)
            {
              abort();
            }
            struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n522 = (*hxc_l_tmp_load_result_n521).hxc_admittedLevels;
            hxc_l_gc_roots[367] = (const void *)hxc_l_tmp_class_field_load_result_n522;
            int32_t hxc_l_tmp_array_length_result_n523;
            if (hxc_array_ref_length(hxc_l_tmp_class_field_load_result_n522, &hxc_l_tmp_array_length_result_n523) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_tmp_conditional_result_n223 = hxc_l_tmp_array_length_result_n523;
          }
          int32_t hxc_l_tmp_conditional_load_result_n524 = hxc_l_tmp_conditional_result_n223;
          int32_t hxc_l_tmp_load_result_n525 = hxc_l_selectedCampaignLevelIndex;
          double hxc_l_tmp_static_call_argument_0_load_result_n526 = hxc_l_tmp_static_call_argument_0_n219;
          double hxc_l_tmp_static_call_argument_1_load_result_n527 = hxc_l_tmp_static_call_argument_1_n220;
          int32_t hxc_l_tmp_static_call_argument_2_load_result_n528 = hxc_l_tmp_static_call_argument_2_n221;
          struct hxc_caxecraft_app_CampaignMenuHit hxc_l_tmp_call_result_n530 = hxc_caxecraft_app_CampaignMenu_selectionAt(hxc_l_tmp_static_call_argument_0_load_result_n526, hxc_l_tmp_static_call_argument_1_load_result_n527, hxc_l_tmp_static_call_argument_2_load_result_n528, hxc_l_tmp_static_call_argument_3_n222, hxc_l_tmp_conditional_load_result_n524, hxc_l_tmp_load_result_n525);
          struct hxc_caxecraft_app_CampaignMenuHit hxc_l_campaignChoice = hxc_l_tmp_call_result_n530;
          bool hxc_l_tmp_native_call_result_n531 = IsMouseButtonPressed((int32_t)0);
          bool hxc_l_campaignPointerPressed = hxc_l_tmp_native_call_result_n531;
          int32_t hxc_l_tmp_record_field_selectedLevelIndex_n226 = hxc_l_selectedCampaignLevelIndex;
          struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n533 = hxc_l_campaign;
          hxc_l_gc_roots[368] = (const void *)hxc_l_tmp_load_result_n533;
          hxc_l_gc_roots[369] = (const void *)NULL;
          int32_t hxc_l_tmp_conditional_result_n227 = 0;
          if (hxc_l_tmp_load_result_n533 == NULL)
          {
            hxc_l_tmp_conditional_result_n227 = 0;
          }
          else
          {
            struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n534 = hxc_l_campaign;
            hxc_l_gc_roots[370] = (const void *)hxc_l_tmp_load_result_n534;
            if (hxc_l_tmp_load_result_n534 == NULL)
            {
              abort();
            }
            struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n535 = (*hxc_l_tmp_load_result_n534).hxc_admittedLevels;
            hxc_l_gc_roots[371] = (const void *)hxc_l_tmp_class_field_load_result_n535;
            int32_t hxc_l_tmp_array_length_result_n536;
            if (hxc_array_ref_length(hxc_l_tmp_class_field_load_result_n535, &hxc_l_tmp_array_length_result_n536) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_tmp_conditional_result_n227 = hxc_l_tmp_array_length_result_n536;
          }
          int32_t hxc_l_tmp_conditional_load_result_n537 = hxc_l_tmp_conditional_result_n227;
          bool hxc_l_tmp_load_result_n538 = hxc_l_menuNextPressed;
          bool hxc_l_tmp_load_result_n539 = hxc_l_menuConfirmPressed;
          bool hxc_l_tmp_load_result_n540 = hxc_l_pausePressed;
          struct hxc_caxecraft_app_CampaignMenuHit hxc_l_tmp_load_result_n541 = hxc_l_campaignChoice;
          bool hxc_l_tmp_load_result_n542 = hxc_l_campaignPointerPressed;
          struct hxc_caxecraft_app_CampaignMenuFrameOutcome hxc_l_tmp_call_result_n545 = hxc_caxecraft_app_CampaignMenuFlow_advanceCampaignMenuFrame((struct hxc_caxecraft_app_CampaignMenuFrameInput){ .hxc_cancelSelection = hxc_l_tmp_load_result_n540, .hxc_confirmSelection = hxc_l_tmp_load_result_n539, .hxc_cycleSelection = hxc_l_tmp_load_result_n538, .hxc_levelCount = hxc_l_tmp_conditional_load_result_n537, .hxc_pointerHit = hxc_l_tmp_load_result_n541, .hxc_pointerPressed = hxc_l_tmp_load_result_n542, .hxc_selectedLevelIndex = hxc_l_tmp_record_field_selectedLevelIndex_n226, .hxc_selectionEnabled = true });
          struct hxc_caxecraft_app_CampaignMenuFrameOutcome hxc_l_campaignFrame = hxc_l_tmp_call_result_n545;
          hxc_l_selectedCampaignLevelIndex = hxc_l_campaignFrame.hxc_selectedLevelIndex;
          if (hxc_l_campaignFrame.hxc_backRequested)
          {
            enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n549 = hxc_caxecraft_app_AppScreen_closeCampaignSelection(hxc_l_screen);
            hxc_l_screen = hxc_l_tmp_call_result_n549;
            hxc_l_accumulator = 0.0;
            hxc_l_resetMotionThisFrame = true;
          }
          else
          {
            struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n550 = hxc_l_campaign;
            hxc_l_gc_roots[372] = (const void *)hxc_l_tmp_load_result_n550;
            hxc_l_gc_roots[373] = (const void *)NULL;
            bool hxc_l_tmp_short_circuit_result_n228 = hxc_l_tmp_load_result_n550 != NULL;
            if (hxc_l_tmp_load_result_n550 != NULL)
            {
              hxc_l_tmp_short_circuit_result_n228 = hxc_l_campaignFrame.hxc_launchRequested;
            }
            if (hxc_l_tmp_short_circuit_result_n228)
            {
              struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n553 = hxc_l_campaign;
              hxc_l_gc_roots[374] = (const void *)hxc_l_tmp_load_result_n553;
              if (hxc_l_tmp_load_result_n553 == NULL)
              {
                abort();
              }
              struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n554 = (*hxc_l_tmp_load_result_n553).hxc_admittedLevels;
              hxc_l_gc_roots[375] = (const void *)hxc_l_tmp_class_field_load_result_n554;
              struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_array_get_result_n556;
              if (hxc_array_ref_get_copy(hxc_l_tmp_class_field_load_result_n554, (size_t)hxc_l_selectedCampaignLevelIndex, &hxc_l_tmp_array_get_result_n556) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_l_gc_roots[376] = (const void *)hxc_l_tmp_array_get_result_n556;
              hxc_l_requestedCampaignLevel = hxc_l_tmp_array_get_result_n556;
              hxc_l_requestedFromCampaignMenu = true;
            }
          }
        }
        bool hxc_l_tmp_call_result_n558 = hxc_caxecraft_app_AppScreen_showsTitle(hxc_l_screen);
        bool hxc_l_tmp_short_circuit_result_n229 = hxc_l_tmp_call_result_n558;
        if (hxc_l_tmp_call_result_n558)
        {
          hxc_l_tmp_short_circuit_result_n229 = hxc_l_focused;
        }
        if (hxc_l_tmp_short_circuit_result_n229)
        {
          enum hxc_caxecraft_app_AppScreen hxc_l_screenBeforeMenu = hxc_l_screen;
          int32_t hxc_l_modeBeforeMenu = hxc_l_selectedMode;
          bool hxc_l_tmp_native_call_result_n563 = IsKeyPressed((int32_t)76);
          if (hxc_l_tmp_native_call_result_n563)
          {
            struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n564 = hxc_l_uiCatalog;
            hxc_l_gc_roots[380] = (const void *)hxc_l_tmp_load_result_n564;
            if (hxc_l_tmp_load_result_n564 == NULL)
            {
              abort();
            }
            int32_t hxc_l_tmp_instance_call_result_n566 = hxc_caxecraft_localization_RuntimeUiCatalog_nextLocale(hxc_l_tmp_load_result_n564, hxc_l_locale);
            hxc_l_locale = hxc_l_tmp_instance_call_result_n566;
          }
          struct Vector2 hxc_l_tmp_native_call_result_n567 = GetMousePosition();
          struct Vector2 hxc_l_menuMouse = hxc_l_tmp_native_call_result_n567;
          struct Vector2 hxc_l_tmp_load_result_n568 = hxc_l_menuMouse;
          struct Vector2 hxc_l_tmp_load_result_n570 = hxc_l_menuMouse;
          int32_t hxc_l_tmp_native_call_result_n572 = GetScreenWidth();
          int32_t hxc_l_tmp_native_call_result_n573 = GetScreenHeight();
          int32_t hxc_l_tmp_call_result_n574 = hxc_caxecraft_app_TitleMenu_selectionAt((double)hxc_l_tmp_load_result_n568.x, (double)hxc_l_tmp_load_result_n570.y, (int32_t)hxc_l_tmp_native_call_result_n572, (int32_t)hxc_l_tmp_native_call_result_n573);
          int32_t hxc_l_hovered = hxc_l_tmp_call_result_n574;
          int32_t hxc_l_tmp_load_result_n575 = hxc_l_hovered;
          bool hxc_l_tmp_short_circuit_result_n235 = hxc_l_tmp_load_result_n575 >= 0;
          if (hxc_l_tmp_load_result_n575 >= 0)
          {
            bool hxc_l_tmp_native_call_result_n576 = IsMouseButtonPressed((int32_t)0);
            hxc_l_tmp_short_circuit_result_n235 = hxc_l_tmp_native_call_result_n576;
          }
          bool hxc_l_pointerPressed = hxc_l_tmp_short_circuit_result_n235;
          enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n578 = hxc_l_screen;
          struct hxc_caxecraft_app_TitleMenuState hxc_l_tmp_call_result_n580 = hxc_caxecraft_app_TitleMenuFlow_titleMenuState(hxc_l_tmp_load_result_n578, hxc_l_selectedMode);
          struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n581 = hxc_l_campaign;
          hxc_l_gc_roots[381] = (const void *)hxc_l_tmp_load_result_n581;
          hxc_l_gc_roots[382] = (const void *)NULL;
          bool hxc_l_tmp_load_result_n582 = hxc_l_menuNextPressed;
          bool hxc_l_tmp_load_result_n583 = hxc_l_menuConfirmPressed;
          int32_t hxc_l_tmp_load_result_n584 = hxc_l_hovered;
          struct hxc_caxecraft_app_TitleMenuState hxc_l_tmp_call_result_n587 = hxc_caxecraft_app_TitleMenuFlow_advanceTitleMenuFrame((struct hxc_caxecraft_app_TitleMenuFrameInput){ .hxc_campaignAvailable = hxc_l_tmp_load_result_n581 != NULL, .hxc_confirmMode = hxc_l_tmp_load_result_n583, .hxc_cycleMode = hxc_l_tmp_load_result_n582, .hxc_pointerChoice = hxc_l_tmp_load_result_n584, .hxc_pointerPressed = hxc_l_pointerPressed, .hxc_state = hxc_l_tmp_call_result_n580 });
          struct hxc_caxecraft_app_TitleMenuState hxc_l_menuState = hxc_l_tmp_call_result_n587;
          hxc_l_screen = hxc_l_menuState.hxc_screen;
          hxc_l_selectedMode = hxc_l_menuState.hxc_mode;
          enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n590 = hxc_l_screen;
          enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n591 = hxc_l_screenBeforeMenu;
          bool hxc_l_tmp_short_circuit_result_n237 = hxc_l_tmp_load_result_n590 != hxc_l_tmp_load_result_n591;
          if (!(hxc_l_tmp_load_result_n590 != hxc_l_tmp_load_result_n591))
          {
            int32_t hxc_l_tmp_load_result_n592 = hxc_l_selectedMode;
            hxc_l_tmp_short_circuit_result_n237 = hxc_l_tmp_load_result_n592 != hxc_l_modeBeforeMenu;
          }
          if (hxc_l_tmp_short_circuit_result_n237)
          {
            hxc_l_accumulator = 0.0;
            hxc_l_resetMotionThisFrame = true;
          }
          enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n595 = hxc_l_screenBeforeMenu;
          bool hxc_l_tmp_short_circuit_result_n238 = hxc_l_tmp_load_result_n595 == hxc_caxecraft_app_AppScreen_Title;
          if (hxc_l_tmp_load_result_n595 == hxc_caxecraft_app_AppScreen_Title)
          {
            bool hxc_l_tmp_call_result_n598 = hxc_caxecraft_app_AppScreen_isPlaying(hxc_l_screen);
            hxc_l_tmp_short_circuit_result_n238 = hxc_l_tmp_call_result_n598;
          }
          if (hxc_l_tmp_short_circuit_result_n238)
          {
            hxc_l_recapturedThisFrame = true;
            DisableCursor();
          }
          else
          {
            bool hxc_l_tmp_call_result_n601 = hxc_caxecraft_app_AppScreen_showsEditor(hxc_l_screen);
            if (hxc_l_tmp_call_result_n601)
            {
              EnableCursor();
            }
          }
        }
        hxc_l_gc_roots[377] = (const void *)hxc_l_requestedCampaignLevel;
        struct hxc_caxecraft_content_CampaignLevel *hxc_l_destination_h851b1f002c0a = hxc_l_requestedCampaignLevel;
        hxc_l_gc_roots[378] = (const void *)hxc_l_requestedCampaignPortal;
        hxc_l_gc_roots[379] = (const void *)NULL;
        if (hxc_l_requestedCampaignPortal != NULL)
        {
          hxc_l_gc_roots[383] = (const void *)hxc_l_requestedCampaignPortal;
          struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_class_field_load_result_n605 = (*hxc_l_requestedCampaignPortal).hxc_destinationValue;
          hxc_l_gc_roots[384] = (const void *)hxc_l_tmp_class_field_load_result_n605;
          hxc_l_destination_h851b1f002c0a = hxc_l_tmp_class_field_load_result_n605;
        }
        hxc_l_gc_roots[385] = (const void *)hxc_l_destination_h851b1f002c0a;
        hxc_l_gc_roots[386] = (const void *)NULL;
        if (hxc_l_destination_h851b1f002c0a != NULL)
        {
          int32_t hxc_l_tmp_record_field_load_result_n607 = hxc_l_character.hxc_id;
          int32_t hxc_l_tmp_record_field_load_result_n608 = hxc_l_character.hxc_vitals.hxc_health;
          struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n609 = hxc_l_contentRegistry;
          hxc_l_gc_roots[387] = (const void *)hxc_l_tmp_load_result_n609;
          if (hxc_l_tmp_load_result_n609 == NULL)
          {
            abort();
          }
          struct hxc_caxecraft_domain_AquaticProfile hxc_l_tmp_instance_call_result_n610 = hxc_caxecraft_content_RuntimeContentRegistry_defaultAquaticProfile(hxc_l_tmp_load_result_n609);
          struct hxc_caxecraft_content_LevelPlayerOptions hxc_l_playerOptions = (struct hxc_caxecraft_content_LevelPlayerOptions){ .hxc_aquaticProfile = hxc_l_tmp_instance_call_result_n610, .hxc_entityId = hxc_l_tmp_record_field_load_result_n607, .hxc_initialHealth = hxc_l_tmp_record_field_load_result_n608 };
          struct hxc_caxecraft_content_ContentGenerationSequence *hxc_l_tmp_load_result_n612 = hxc_l_generationSequence;
          hxc_l_gc_roots[388] = (const void *)hxc_l_tmp_load_result_n612;
          if (hxc_l_tmp_load_result_n612 == NULL)
          {
            abort();
          }
          int32_t hxc_l_tmp_instance_call_result_n613 = hxc_caxecraft_content_ContentGenerationSequence_allocate(hxc_l_tmp_load_result_n612);
          int32_t hxc_l_nextGeneration = hxc_l_tmp_instance_call_result_n613;
          hxc_l_gc_roots[389] = (const void *)NULL;
          struct hxc_caxecraft_app_StagedPlayableLevel *hxc_l_stagedDestination = NULL;
          hxc_l_loadProblem = (hxc_string){ (const uint8_t *)"the prepared level could not replace the active level", 53, true, NULL };
          if (hxc_string_retain(hxc_l_loadProblem) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_l_gc_roots[390] = (const void *)hxc_l_requestedCampaignPortal;
          hxc_l_gc_roots[391] = (const void *)NULL;
          if (hxc_l_requestedCampaignPortal != NULL)
          {
            hxc_l_gc_roots[393] = (const void *)hxc_l_requestedCampaignPortal;
            struct hxc_caxecraft_app_StagedPlayableLevel *hxc_l_tmp_class_field_load_result_n616 = (*hxc_l_requestedCampaignPortal).hxc_stagedValue;
            hxc_l_gc_roots[394] = (const void *)hxc_l_tmp_class_field_load_result_n616;
            hxc_l_stagedDestination = hxc_l_tmp_class_field_load_result_n616;
          }
          hxc_l_gc_roots[395] = (const void *)hxc_l_stagedDestination;
          hxc_l_gc_roots[396] = (const void *)NULL;
          if (hxc_l_stagedDestination == NULL)
          {
            struct hxc_caxecraft_content_ContentPackageStore *hxc_l_tmp_load_result_n618 = hxc_l_contentStore;
            hxc_l_gc_roots[397] = (const void *)hxc_l_tmp_load_result_n618;
            struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n619 = hxc_l_destination_h851b1f002c0a;
            hxc_l_gc_roots[398] = (const void *)hxc_l_tmp_load_result_n619;
            int32_t hxc_l_tmp_load_result_n620 = hxc_l_nextGeneration;
            struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n621 = hxc_l_contentRegistry;
            hxc_l_gc_roots[399] = (const void *)hxc_l_tmp_load_result_n621;
            if (hxc_l_tmp_load_result_n621 == NULL)
            {
              abort();
            }
            struct hxc_compiler_interface_dispatch_caxecraft_scenario_ScenarioContentRegistry_value hxc_l_tmp_interface_value_n622 = (struct hxc_compiler_interface_dispatch_caxecraft_scenario_ScenarioContentRegistry_value){ .object = hxc_l_tmp_load_result_n621, .table = &hxc_itable_compiler_interface_dispatch_caxecraft_content_RuntimeContentRegistry_itable_layout_caxecraf_hb3f384641e1a61bf };
            hxc_l_gc_roots[400] = (const void *)hxc_l_tmp_interface_value_n622.object;
            hxc_l_gc_roots[401] = (const void *)hxc_l_contentRegistry;
            struct hxc_compiler_interface_dispatch_caxecraft_content_LevelContentResolver_value hxc_l_tmp_interface_value_n624 = (struct hxc_compiler_interface_dispatch_caxecraft_content_LevelContentResolver_value){ .object = hxc_l_contentRegistry, .table = &hxc_itable_compiler_interface_dispatch_caxecraft_content_RuntimeContentRegistry_itable_layout_caxecraf_h82ca4f24ca7a7b5a };
            hxc_l_gc_roots[402] = (const void *)hxc_l_tmp_interface_value_n624.object;
            struct hxc_caxecraft_content_CampaignLevelLoadResult hxc_l_tmp_call_result_n626 = hxc_caxecraft_content_CampaignRuntime_loadCampaignLevel(hxc_l_tmp_load_result_n618, hxc_l_tmp_load_result_n619, hxc_l_tmp_load_result_n620, hxc_l_tmp_interface_value_n622, hxc_l_tmp_interface_value_n624, hxc_l_playerOptions);
            hxc_l_gc_roots[403] = hxc_l_tmp_call_result_n626.hxc_tag == hxc_caxecraft_content_CampaignLevelLoadResult_CampaignLevelReady ? (const void *)hxc_l_tmp_call_result_n626.hxc_payload.hxc_CampaignLevelReady.hxc_candidate : NULL;
            hxc_l_g_hfb41cbd25c86 = hxc_l_tmp_call_result_n626;
            hxc_l_gc_roots[404] = hxc_l_g_hfb41cbd25c86.hxc_tag == hxc_caxecraft_content_CampaignLevelLoadResult_CampaignLevelReady ? (const void *)hxc_l_g_hfb41cbd25c86.hxc_payload.hxc_CampaignLevelReady.hxc_candidate : NULL;
            switch (hxc_l_g_hfb41cbd25c86.hxc_tag) {
              case hxc_caxecraft_content_CampaignLevelLoadResult_CampaignLevelReady:
                {
                  hxc_l_gc_roots[406] = hxc_l_g_hfb41cbd25c86.hxc_tag == hxc_caxecraft_content_CampaignLevelLoadResult_CampaignLevelReady ? (const void *)hxc_l_g_hfb41cbd25c86.hxc_payload.hxc_CampaignLevelReady.hxc_candidate : NULL;
                  if (hxc_l_g_hfb41cbd25c86.hxc_tag != hxc_caxecraft_content_CampaignLevelLoadResult_CampaignLevelReady)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_RuntimeLevelCandidate *hxc_l_tmp_enum_payload_project_n629 = hxc_l_g_hfb41cbd25c86.hxc_payload.hxc_CampaignLevelReady.hxc_candidate;
                  hxc_l_gc_roots[407] = (const void *)hxc_l_tmp_enum_payload_project_n629;
                  struct hxc_caxecraft_content_RuntimeLevelCandidate *hxc_l_candidate_he179920a340a = hxc_l_tmp_enum_payload_project_n629;
                  hxc_l_gc_roots[408] = (const void *)hxc_l_candidate_he179920a340a;
                  struct hxc_caxecraft_app_PlayableLevelStageResult hxc_l_tmp_call_result_n631 = hxc_caxecraft_app_ActivePlayableLevel_stage(hxc_l_candidate_he179920a340a);
                  hxc_l_gc_roots[409] = hxc_l_tmp_call_result_n631.hxc_tag == hxc_caxecraft_app_PlayableLevelStageResult_PlayableLevelStaged ? (const void *)hxc_l_tmp_call_result_n631.hxc_payload.hxc_PlayableLevelStaged.hxc_stage : NULL;
                  struct hxc_caxecraft_app_PlayableLevelStageResult hxc_l_g_h06fc501ab3af = hxc_l_tmp_call_result_n631;
                  hxc_l_gc_roots[410] = hxc_l_g_h06fc501ab3af.hxc_tag == hxc_caxecraft_app_PlayableLevelStageResult_PlayableLevelStaged ? (const void *)hxc_l_g_h06fc501ab3af.hxc_payload.hxc_PlayableLevelStaged.hxc_stage : NULL;
                  switch (hxc_l_g_h06fc501ab3af.hxc_tag) {
                    case hxc_caxecraft_app_PlayableLevelStageResult_PlayableLevelStaged:
                      {
                        hxc_l_gc_roots[412] = hxc_l_g_h06fc501ab3af.hxc_tag == hxc_caxecraft_app_PlayableLevelStageResult_PlayableLevelStaged ? (const void *)hxc_l_g_h06fc501ab3af.hxc_payload.hxc_PlayableLevelStaged.hxc_stage : NULL;
                        if (hxc_l_g_h06fc501ab3af.hxc_tag != hxc_caxecraft_app_PlayableLevelStageResult_PlayableLevelStaged)
                        {
                          abort();
                        }
                        struct hxc_caxecraft_app_StagedPlayableLevel *hxc_l_tmp_enum_payload_project_n634 = hxc_l_g_h06fc501ab3af.hxc_payload.hxc_PlayableLevelStaged.hxc_stage;
                        hxc_l_gc_roots[413] = (const void *)hxc_l_tmp_enum_payload_project_n634;
                        struct hxc_caxecraft_app_StagedPlayableLevel *hxc_l_staged = hxc_l_tmp_enum_payload_project_n634;
                        hxc_l_gc_roots[414] = (const void *)hxc_l_staged;
                        hxc_l_stagedDestination = hxc_l_staged;
                        break;
                      }
                    case hxc_caxecraft_app_PlayableLevelStageResult_PlayableLevelStageRejected:
                      {
                        struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n636 = hxc_l_destination_h851b1f002c0a;
                        hxc_l_gc_roots[415] = (const void *)hxc_l_tmp_load_result_n636;
                        if (hxc_l_tmp_load_result_n636 == NULL)
                        {
                          abort();
                        }
                        hxc_string hxc_l_tmp_class_field_load_result_n637 = (*hxc_l_tmp_load_result_n636).hxc_id;
                        hxc_string hxc_l_tmp_string_concat_result_n638 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                        if (hxc_string_concat_ref(hxc_l_tmp_class_field_load_result_n637, (hxc_string){ (const uint8_t *)" lacks required playable bindings", 33, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n638) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        if (hxc_string_release(&hxc_l_loadProblem) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        hxc_l_loadProblem = hxc_l_tmp_string_concat_result_n638;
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
                  hxc_l_gc_roots[411] = hxc_l_g_hfb41cbd25c86.hxc_tag == hxc_caxecraft_content_CampaignLevelLoadResult_CampaignLevelReady ? (const void *)hxc_l_g_hfb41cbd25c86.hxc_payload.hxc_CampaignLevelReady.hxc_candidate : NULL;
                  if (hxc_l_g_hfb41cbd25c86.hxc_tag != hxc_caxecraft_content_CampaignLevelLoadResult_CampaignLevelRejected)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_CampaignLevelLoadError hxc_l_tmp_enum_payload_project_n640 = hxc_l_g_hfb41cbd25c86.hxc_payload.hxc_CampaignLevelRejected.hxc_error;
                  hxc_l_error_h58119750920f = hxc_l_tmp_enum_payload_project_n640;
                  if (hxc_enum_40863044_retain(&hxc_l_error_h58119750920f) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_call_result_n642 = hxc_caxecraft_app_CaxecraftApp_campaignLevelLoadFailure(hxc_l_error_h58119750920f);
                  if (hxc_string_release(&hxc_l_loadProblem) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_l_loadProblem = hxc_l_tmp_call_result_n642;
                  hxc_enum_40863044_destroy(&hxc_l_error_h58119750920f);
                  break;
                }
              default:
                {
                  abort();
                }
            }
            hxc_enum_5543d34a_destroy(&hxc_l_g_hfb41cbd25c86);
          }
          hxc_l_gc_roots[405] = (const void *)hxc_l_stagedDestination;
          struct hxc_caxecraft_app_StagedPlayableLevel *hxc_l_readyDestination = hxc_l_stagedDestination;
          bool hxc_l_tmp_load_result_n644 = hxc_l_requestedFromCampaignMenu;
          struct hxc_caxecraft_domain_LevelStart hxc_l_tmp_conditional_managed_result_n251 = { 0 };
          if (hxc_l_tmp_load_result_n644)
          {
            hxc_l_tmp_conditional_managed_result_n251 = hxc_l_presentStart;
            if (hxc_record_5a608f2c_retain(&hxc_l_tmp_conditional_managed_result_n251) != HXC_STATUS_OK)
            {
              abort();
            }
          }
          else
          {
            struct hxc_caxecraft_domain_GameView hxc_l_tmp_load_result_n646 = hxc_l_initialView;
            struct hxc_array_ref *hxc_l_tmp_load_result_n647 = hxc_l_itemDrops;
            struct hxc_caxecraft_domain_LevelStart hxc_l_tmp_call_result_n649 = hxc_caxecraft_domain_PlayerBelongings_levelStart(hxc_l_tmp_load_result_n646, hxc_l_tmp_load_result_n647, hxc_l_inventory);
            hxc_l_tmp_conditional_managed_result_n251 = hxc_l_tmp_call_result_n649;
          }
          struct hxc_caxecraft_domain_LevelStart hxc_l_tmp_conditional_managed_move_result_n650 = hxc_l_tmp_conditional_managed_result_n251;
          hxc_l_nextStart = hxc_l_tmp_conditional_managed_move_result_n650;
          bool hxc_l_destinationPublished = false;
          hxc_l_gc_roots[416] = (const void *)hxc_l_readyDestination;
          hxc_l_gc_roots[417] = (const void *)NULL;
          if (hxc_l_readyDestination != NULL)
          {
            struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_load_result_n652 = hxc_l_activeLevel;
            hxc_l_gc_roots[418] = (const void *)hxc_l_tmp_load_result_n652;
            if (hxc_l_tmp_load_result_n652 == NULL)
            {
              abort();
            }
            hxc_l_gc_roots[419] = (const void *)hxc_l_readyDestination;
            struct hxc_caxecraft_app_PlayableLevelPublicationResult hxc_l_tmp_instance_call_result_n654 = hxc_caxecraft_app_ActivePlayableLevel_publishStaged(hxc_l_tmp_load_result_n652, hxc_l_readyDestination);
            struct hxc_caxecraft_app_PlayableLevelPublicationResult hxc_l_g_h67786e736899 = hxc_l_tmp_instance_call_result_n654;
            switch (hxc_l_g_h67786e736899.hxc_tag) {
              case hxc_caxecraft_app_PlayableLevelPublicationResult_PlayableLevelPublished:
                {
                  if (hxc_l_g_h67786e736899.hxc_tag != hxc_caxecraft_app_PlayableLevelPublicationResult_PlayableLevelPublished)
                  {
                    abort();
                  }
                  int32_t hxc_l_tmp_enum_payload_project_n657 = hxc_l_g_h67786e736899.hxc_payload.hxc_PlayableLevelPublished.hxc_active;
                  int32_t hxc_l_selected = hxc_l_tmp_enum_payload_project_n657;
                  hxc_l_destinationPublished = true;
                  struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n658 = hxc_l_levelProblems;
                  if (hxc_l_tmp_load_result_n658 == NULL)
                  {
                    abort();
                  }
                  hxc_caxecraft_app_LevelProblemBoard_clear(hxc_l_tmp_load_result_n658);
                  hxc_l_gc_roots[422] = (const void *)hxc_l_destination_h851b1f002c0a;
                  hxc_l_campaignLevel = hxc_l_destination_h851b1f002c0a;
                  struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n660 = hxc_l_destination_h851b1f002c0a;
                  hxc_l_gc_roots[423] = (const void *)hxc_l_tmp_load_result_n660;
                  if (hxc_l_tmp_load_result_n660 == NULL)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_class_field_load_result_n661 = (*hxc_l_tmp_load_result_n660).hxc_id;
                  hxc_string hxc_l_tmp_string_assignment_replacement_owner_n255 = hxc_l_tmp_class_field_load_result_n661;
                  if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n255) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n662 = hxc_l_tmp_string_assignment_replacement_owner_n255;
                  if (hxc_string_release(&hxc_l_levelLabel) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_l_levelLabel = hxc_l_tmp_string_assignment_replacement_owned_load_result_n662;
                  hxc_l_gc_roots[424] = (const void *)hxc_l_campaign;
                  struct hxc_caxecraft_content_CampaignManifest *hxc_l_selectedCampaign_h645d267f7cf3 = hxc_l_campaign;
                  hxc_l_gc_roots[425] = (const void *)hxc_l_selectedCampaign_h645d267f7cf3;
                  hxc_l_gc_roots[426] = (const void *)NULL;
                  if (hxc_l_selectedCampaign_h645d267f7cf3 != NULL)
                  {
                    int32_t hxc_l_g_h1f08ec7468cf = 0;
                    struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n665 = hxc_l_selectedCampaign_h645d267f7cf3;
                    hxc_l_gc_roots[427] = (const void *)hxc_l_tmp_load_result_n665;
                    if (hxc_l_tmp_load_result_n665 == NULL)
                    {
                      abort();
                    }
                    struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n666 = (*hxc_l_tmp_load_result_n665).hxc_admittedLevels;
                    hxc_l_gc_roots[428] = (const void *)hxc_l_tmp_class_field_load_result_n666;
                    int32_t hxc_l_tmp_array_length_result_n667;
                    if (hxc_array_ref_length(hxc_l_tmp_class_field_load_result_n666, &hxc_l_tmp_array_length_result_n667) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    int32_t hxc_l_g1_h7437b76f47da = hxc_l_tmp_array_length_result_n667;
                    while (1)
                    {
                      int32_t hxc_l_tmp_load_result_n668 = hxc_l_g_h1f08ec7468cf;
                      if (!(hxc_l_tmp_load_result_n668 < hxc_l_g1_h7437b76f47da))
                      {
                        break;
                      }
                      int32_t hxc_l_tmp_increment_load_result_n670 = hxc_l_g_h1f08ec7468cf;
                      hxc_l_g_h1f08ec7468cf = hxc_i32_add_wrapping(hxc_l_tmp_increment_load_result_n670, 1);
                      int32_t hxc_l_index_h19b71af64e51 = hxc_l_tmp_increment_load_result_n670;
                      struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n671 = hxc_l_selectedCampaign_h645d267f7cf3;
                      hxc_l_gc_roots[436] = (const void *)hxc_l_tmp_load_result_n671;
                      if (hxc_l_tmp_load_result_n671 == NULL)
                      {
                        abort();
                      }
                      struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n672 = (*hxc_l_tmp_load_result_n671).hxc_admittedLevels;
                      hxc_l_gc_roots[437] = (const void *)hxc_l_tmp_class_field_load_result_n672;
                      struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_array_get_result_n674;
                      if (hxc_array_ref_get_copy(hxc_l_tmp_class_field_load_result_n672, (size_t)hxc_l_index_h19b71af64e51, &hxc_l_tmp_array_get_result_n674) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_l_gc_roots[438] = (const void *)hxc_l_tmp_array_get_result_n674;
                      if (hxc_l_tmp_array_get_result_n674 == NULL)
                      {
                        abort();
                      }
                      hxc_string hxc_l_tmp_class_field_load_result_n675 = (*hxc_l_tmp_array_get_result_n674).hxc_id;
                      struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n676 = hxc_l_destination_h851b1f002c0a;
                      hxc_l_gc_roots[439] = (const void *)hxc_l_tmp_load_result_n676;
                      if (hxc_l_tmp_load_result_n676 == NULL)
                      {
                        abort();
                      }
                      hxc_string hxc_l_tmp_class_field_load_result_n677 = (*hxc_l_tmp_load_result_n676).hxc_id;
                      bool hxc_l_tmp_string_equality_result_n260 = hxc_l_tmp_class_field_load_result_n675.data == NULL || hxc_l_tmp_class_field_load_result_n677.data == NULL ? hxc_l_tmp_class_field_load_result_n675.data == hxc_l_tmp_class_field_load_result_n677.data : hxc_l_tmp_class_field_load_result_n675.byte_length == hxc_l_tmp_class_field_load_result_n677.byte_length && (hxc_l_tmp_class_field_load_result_n675.byte_length == 0 || memcmp(hxc_l_tmp_class_field_load_result_n675.data, hxc_l_tmp_class_field_load_result_n677.data, hxc_l_tmp_class_field_load_result_n675.byte_length) == 0);
                      if (hxc_l_tmp_string_equality_result_n260)
                      {
                        hxc_l_selectedCampaignLevelIndex = hxc_l_index_h19b71af64e51;
                      }
                    }
                  }
                  struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_load_result_n681 = hxc_l_activeLevel;
                  hxc_l_gc_roots[429] = (const void *)hxc_l_tmp_load_result_n681;
                  if (hxc_l_tmp_load_result_n681 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_class_field_load_result_n682 = (*hxc_l_tmp_load_result_n681).hxc_activeView;
                  hxc_l_gc_roots[430] = (const void *)hxc_l_tmp_class_field_load_result_n682;
                  hxc_l_levelView_h16c29e5b8478 = hxc_l_tmp_class_field_load_result_n682;
                  hxc_l_gc_roots[431] = (const void *)hxc_l_activeLevel;
                  struct hxc_caxecraft_content_ActiveContent *hxc_l_tmp_class_field_load_result_n684 = (*hxc_l_activeLevel).hxc_content;
                  hxc_l_gc_roots[432] = (const void *)hxc_l_tmp_class_field_load_result_n684;
                  if (hxc_l_tmp_class_field_load_result_n684 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_LoadedContentGeneration *hxc_l_tmp_class_field_load_result_n685 = (*hxc_l_tmp_class_field_load_result_n684).hxc_active;
                  hxc_l_gc_roots[433] = (const void *)hxc_l_tmp_class_field_load_result_n685;
                  if (hxc_l_tmp_class_field_load_result_n685 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_class_field_load_result_n686 = (*hxc_l_tmp_class_field_load_result_n685).hxc_ownedSession;
                  hxc_l_gc_roots[434] = (const void *)hxc_l_tmp_class_field_load_result_n686;
                  hxc_l_session = hxc_l_tmp_class_field_load_result_n686;
                  struct hxc_caxecraft_domain_LevelStart hxc_l_tmp_record_assignment_replacement_owner_n261 = hxc_l_nextStart;
                  if (hxc_record_5a608f2c_retain(&hxc_l_tmp_record_assignment_replacement_owner_n261) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_domain_LevelStart hxc_l_tmp_record_assignment_replacement_owned_load_result_n688 = hxc_l_tmp_record_assignment_replacement_owner_n261;
                  hxc_record_5a608f2c_destroy(&hxc_l_presentStart);
                  hxc_l_presentStart = hxc_l_tmp_record_assignment_replacement_owned_load_result_n688;
                  struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owner_n262 = hxc_l_nextStart.hxc_hotbar;
                  if (hxc_record_87f21908_retain(&hxc_l_tmp_record_assignment_replacement_owner_n262) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owned_load_result_n690 = hxc_l_tmp_record_assignment_replacement_owner_n262;
                  hxc_record_87f21908_destroy(&hxc_l_inventory);
                  hxc_l_inventory = hxc_l_tmp_record_assignment_replacement_owned_load_result_n690;
                  struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n691 = hxc_l_session;
                  hxc_l_gc_roots[435] = (const void *)hxc_l_tmp_load_result_n691;
                  struct hxc_caxecraft_domain_PlayerArrival hxc_l_tmp_call_result_n693 = hxc_caxecraft_domain_PlayerBelongings_unpackBelongings(hxc_l_tmp_load_result_n691, hxc_l_nextStart.hxc_belongings);
                  hxc_l_arrival = hxc_l_tmp_call_result_n693;
                  if (!hxc_l_arrival.hxc_resolved)
                  {
                    hxc_l_quit = true;
                  }
                  struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n695 = hxc_l_session;
                  hxc_l_gc_roots[440] = (const void *)hxc_l_tmp_load_result_n695;
                  if (hxc_l_tmp_load_result_n695 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_domain_GameView hxc_l_tmp_instance_call_result_n696 = hxc_caxecraft_domain_GameSession_view(hxc_l_tmp_load_result_n695);
                  hxc_record_42998d73_destroy(&hxc_l_initialView);
                  hxc_l_initialView = hxc_l_tmp_instance_call_result_n696;
                  if (!hxc_l_initialView.hxc_valid)
                  {
                    hxc_l_quit = true;
                  }
                  else
                  {
                    hxc_l_character = hxc_l_initialView.hxc_localPlayer;
                    hxc_l_conversation = (struct hxc_optional_caxecraft_app_ConversationState){ .hxc_has_value = false };
                    hxc_string hxc_l_tmp_string_assignment_replacement_owner_n264 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                    if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n264) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n699 = hxc_l_tmp_string_assignment_replacement_owner_n264;
                    if (hxc_string_release(&hxc_l_activeDialogue) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_l_activeDialogue = hxc_l_tmp_string_assignment_replacement_owned_load_result_n699;
                    hxc_string hxc_l_tmp_string_assignment_replacement_owner_n265 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                    if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n265) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n700 = hxc_l_tmp_string_assignment_replacement_owner_n265;
                    if (hxc_string_release(&hxc_l_latestJournalId) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_l_latestJournalId = hxc_l_tmp_string_assignment_replacement_owned_load_result_n700;
                    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n701 = hxc_l_levelView_h16c29e5b8478;
                    hxc_l_gc_roots[441] = (const void *)hxc_l_tmp_load_result_n701;
                    if (hxc_l_tmp_load_result_n701 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n702 = (*hxc_l_tmp_load_result_n701).hxc_levelPresentation;
                    hxc_l_gc_roots[442] = (const void *)hxc_l_tmp_class_field_load_result_n702;
                    if (hxc_l_tmp_class_field_load_result_n702 == NULL)
                    {
                      abort();
                    }
                    hxc_string hxc_l_tmp_class_field_load_result_n703 = (*hxc_l_tmp_class_field_load_result_n702).hxc_startingObjective;
                    hxc_string hxc_l_tmp_string_assignment_replacement_owner_n266 = hxc_l_tmp_class_field_load_result_n703;
                    if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n266) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n704 = hxc_l_tmp_string_assignment_replacement_owner_n266;
                    if (hxc_string_release(&hxc_l_currentObjectiveId) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_l_currentObjectiveId = hxc_l_tmp_string_assignment_replacement_owned_load_result_n704;
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n705 = hxc_l_session;
                    hxc_l_gc_roots[443] = (const void *)hxc_l_tmp_load_result_n705;
                    hxc_l_gc_roots[444] = (const void *)hxc_l_levelView_h16c29e5b8478;
                    struct hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget hxc_l_tmp_call_result_n707 = hxc_caxecraft_app_CaxecraftApp_nearestAvailableInteraction(hxc_l_tmp_load_result_n705, hxc_l_levelView_h16c29e5b8478);
                    hxc_l_tmp_static_call_argument_0_owner_n267 = hxc_l_tmp_call_result_n707;
                    enum hxc_caxecraft_app_InteractionPrompt hxc_l_tmp_call_result_n709 = hxc_caxecraft_app_CaxecraftApp_promptForAvailableInteraction(hxc_l_tmp_static_call_argument_0_owner_n267);
                    hxc_l_availableInteractionPrompt = hxc_l_tmp_call_result_n709;
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n710 = hxc_l_session;
                    hxc_l_gc_roots[445] = (const void *)hxc_l_tmp_load_result_n710;
                    if (hxc_l_tmp_load_result_n710 == NULL)
                    {
                      abort();
                    }
                    struct hxc_array_ref *hxc_l_tmp_instance_call_result_n711 = hxc_caxecraft_domain_GameSession_actorControllerStateSnapshots(hxc_l_tmp_load_result_n710);
                    hxc_l_phases = hxc_l_tmp_instance_call_result_n711;
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n712 = hxc_l_session;
                    hxc_l_gc_roots[446] = (const void *)hxc_l_tmp_load_result_n712;
                    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n713 = hxc_l_levelView_h16c29e5b8478;
                    hxc_l_gc_roots[447] = (const void *)hxc_l_tmp_load_result_n713;
                    struct hxc_array_ref *hxc_l_tmp_call_result_n715 = hxc_caxecraft_app_EnemyRoster_observeEnemies(hxc_l_tmp_load_result_n712, hxc_l_tmp_load_result_n713, hxc_l_phases);
                    hxc_l_publishedEnemies = hxc_l_tmp_call_result_n715;
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n716 = hxc_l_session;
                    hxc_l_gc_roots[448] = (const void *)hxc_l_tmp_load_result_n716;
                    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n717 = hxc_l_levelView_h16c29e5b8478;
                    hxc_l_gc_roots[449] = (const void *)hxc_l_tmp_load_result_n717;
                    bool hxc_l_tmp_call_result_n719 = hxc_caxecraft_app_CaxecraftApp_dialogueActorsAreValid(hxc_l_tmp_load_result_n716, hxc_l_tmp_load_result_n717, hxc_l_phases);
                    bool hxc_l_tmp_short_circuit_result_n270 = !hxc_l_tmp_call_result_n719;
                    if (!!hxc_l_tmp_call_result_n719)
                    {
                      bool hxc_l_tmp_array_reference_equality_result_n271 = hxc_l_publishedEnemies == NULL;
                      hxc_l_tmp_short_circuit_result_n270 = hxc_l_tmp_array_reference_equality_result_n271;
                    }
                    if (hxc_l_tmp_short_circuit_result_n270)
                    {
                      hxc_l_quit = true;
                    }
                    bool hxc_l_tmp_array_reference_equality_result_n272 = hxc_l_publishedEnemies == NULL;
                    bool hxc_l_tmp_array_reference_equality_result_result_n724 = hxc_l_tmp_array_reference_equality_result_n272;
                    struct hxc_array_ref *hxc_l_tmp_conditional_managed_result_n273 = { 0 };
                    if (hxc_l_tmp_array_reference_equality_result_result_n724)
                    {
                      struct hxc_array_ref *hxc_l_tmp_array_create_result_n725 = NULL;
                      if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(struct hxc_caxecraft_app_EnemyObservation), _Alignof(struct hxc_caxecraft_app_EnemyObservation), NULL, hxc_array_d2712f07_element_copy, hxc_array_d2712f07_element_assign, hxc_array_d2712f07_element_destroy }, &hxc_l_tmp_array_create_result_n725) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_l_tmp_conditional_managed_result_n273 = hxc_l_tmp_array_create_result_n725;
                    }
                    else
                    {
                      hxc_l_tmp_conditional_managed_result_n273 = hxc_l_publishedEnemies;
                      if (hxc_array_ref_retain(hxc_l_tmp_conditional_managed_result_n273) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                    }
                    struct hxc_array_ref *hxc_l_tmp_conditional_managed_move_result_n727 = hxc_l_tmp_conditional_managed_result_n273;
                    if (hxc_array_ref_release(hxc_l_enemies) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_l_enemies = hxc_l_tmp_conditional_managed_move_result_n727;
                    hxc_l_swordCombat = (struct hxc_caxecraft_gameplay_SwordCombatState){ .hxc_cooldownTicks = 0 };
                    struct hxc_array_ref *hxc_l_tmp_array_local_assignment_replacement_owner_n274 = hxc_l_arrival.hxc_itemDrops;
                    if (hxc_array_ref_retain(hxc_l_tmp_array_local_assignment_replacement_owner_n274) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    struct hxc_array_ref *hxc_l_tmp_array_local_assignment_replacement_owned_load_result_n730 = hxc_l_tmp_array_local_assignment_replacement_owner_n274;
                    if (hxc_array_ref_release(hxc_l_itemDrops) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_l_itemDrops = hxc_l_tmp_array_local_assignment_replacement_owned_load_result_n730;
                    hxc_l_cameraWaterBlend = 0.0;
                    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n731 = hxc_l_levelView_h16c29e5b8478;
                    hxc_l_gc_roots[450] = (const void *)hxc_l_tmp_load_result_n731;
                    if (hxc_l_tmp_load_result_n731 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_scenario_ScenarioTransform hxc_l_tmp_class_field_load_result_n732 = (*hxc_l_tmp_load_result_n731).hxc_playerSpawn;
                    struct hxc_caxecraft_app_RenderPosition hxc_l_tmp_call_result_n733 = hxc_caxecraft_app_SpawnCameraHeading_headingForSpawn(hxc_l_tmp_class_field_load_result_n732);
                    struct hxc_caxecraft_app_RenderPosition hxc_l_publishedHeading = hxc_l_tmp_call_result_n733;
                    hxc_l_lookX = hxc_l_publishedHeading.hxc_x;
                    hxc_l_lookY = hxc_l_publishedHeading.hxc_y;
                    hxc_l_lookZ = hxc_l_publishedHeading.hxc_z;
                    hxc_l_accumulator = 0.0;
                    struct hxc_caxecraft_app_MotionHistory hxc_l_tmp_call_result_n738 = hxc_caxecraft_app_MotionInterpolation_start(hxc_l_character.hxc_body);
                    hxc_l_motionHistory = hxc_l_tmp_call_result_n738;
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
                    struct hxc_caxecraft_app_TerrainRenderer *hxc_l_tmp_owned_class_field_address_n739 = &(*hxc_l_self).hxc_terrainRenderer;
                    struct hxc_caxecraft_app_TerrainChunkCache *hxc_l_tmp_owned_class_field_address_n740 = &(*hxc_l_tmp_owned_class_field_address_n739).hxc_cache;
                    hxc_caxecraft_app_TerrainChunkCache_invalidateAll(hxc_l_tmp_owned_class_field_address_n740);
                    hxc_l_gc_roots[451] = (const void *)NULL;
                    hxc_l_preparedPortal = NULL;
                    if (hxc_l_self == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_app_TerrainRenderer *hxc_l_tmp_owned_class_field_address_n741 = &(*hxc_l_self).hxc_portalTerrainRenderer;
                    struct hxc_caxecraft_app_TerrainChunkCache *hxc_l_tmp_owned_class_field_address_n742 = &(*hxc_l_tmp_owned_class_field_address_n741).hxc_cache;
                    hxc_caxecraft_app_TerrainChunkCache_invalidateAll(hxc_l_tmp_owned_class_field_address_n742);
                    hxc_l_gc_roots[452] = (const void *)hxc_l_campaign;
                    struct hxc_caxecraft_content_CampaignManifest *hxc_l_nextCampaign = hxc_l_campaign;
                    hxc_l_gc_roots[453] = (const void *)hxc_l_campaignLevel;
                    struct hxc_caxecraft_content_CampaignLevel *hxc_l_nextCampaignLevel = hxc_l_campaignLevel;
                    struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n745 = hxc_l_nextCampaign;
                    hxc_l_gc_roots[454] = (const void *)hxc_l_tmp_load_result_n745;
                    hxc_l_gc_roots[455] = (const void *)NULL;
                    bool hxc_l_tmp_short_circuit_result_n278 = hxc_l_tmp_load_result_n745 != NULL;
                    if (hxc_l_tmp_load_result_n745 != NULL)
                    {
                      hxc_l_gc_roots[456] = (const void *)hxc_l_nextCampaignLevel;
                      hxc_l_gc_roots[457] = (const void *)NULL;
                      hxc_l_tmp_short_circuit_result_n278 = hxc_l_nextCampaignLevel != NULL;
                    }
                    if (hxc_l_tmp_short_circuit_result_n278)
                    {
                      int32_t hxc_l_tmp_record_field_load_result_n748 = hxc_l_character.hxc_id;
                      int32_t hxc_l_tmp_record_field_load_result_n749 = hxc_l_character.hxc_vitals.hxc_health;
                      struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n750 = hxc_l_contentRegistry;
                      hxc_l_gc_roots[458] = (const void *)hxc_l_tmp_load_result_n750;
                      if (hxc_l_tmp_load_result_n750 == NULL)
                      {
                        abort();
                      }
                      struct hxc_caxecraft_domain_AquaticProfile hxc_l_tmp_instance_call_result_n751 = hxc_caxecraft_content_RuntimeContentRegistry_defaultAquaticProfile(hxc_l_tmp_load_result_n750);
                      struct hxc_caxecraft_content_LevelPlayerOptions hxc_l_nextPortalPlayer = (struct hxc_caxecraft_content_LevelPlayerOptions){ .hxc_aquaticProfile = hxc_l_tmp_instance_call_result_n751, .hxc_entityId = hxc_l_tmp_record_field_load_result_n748, .hxc_initialHealth = hxc_l_tmp_record_field_load_result_n749 };
                      struct hxc_caxecraft_content_ContentPackageStore *hxc_l_tmp_load_result_n753 = hxc_l_contentStore;
                      hxc_l_gc_roots[459] = (const void *)hxc_l_tmp_load_result_n753;
                      struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n754 = hxc_l_nextCampaign;
                      hxc_l_gc_roots[460] = (const void *)hxc_l_tmp_load_result_n754;
                      struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n755 = hxc_l_nextCampaignLevel;
                      hxc_l_gc_roots[461] = (const void *)hxc_l_tmp_load_result_n755;
                      struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n756 = hxc_l_levelView_h16c29e5b8478;
                      hxc_l_gc_roots[462] = (const void *)hxc_l_tmp_load_result_n756;
                      struct hxc_caxecraft_content_ContentGenerationSequence *hxc_l_tmp_load_result_n757 = hxc_l_generationSequence;
                      hxc_l_gc_roots[463] = (const void *)hxc_l_tmp_load_result_n757;
                      if (hxc_l_tmp_load_result_n757 == NULL)
                      {
                        abort();
                      }
                      int32_t hxc_l_tmp_instance_call_result_n758 = hxc_caxecraft_content_ContentGenerationSequence_allocate(hxc_l_tmp_load_result_n757);
                      struct hxc_caxecraft_content_LevelPlayerOptions hxc_l_tmp_load_result_n759 = hxc_l_nextPortalPlayer;
                      hxc_l_gc_roots[464] = (const void *)(struct hxc_caxecraft_app_CampaignPortalPreloadRequest){ .hxc_campaign = hxc_l_tmp_load_result_n754, .hxc_nextGeneration = hxc_l_tmp_instance_call_result_n758, .hxc_playerOptions = hxc_l_tmp_load_result_n759, .hxc_sourceLevel = hxc_l_tmp_load_result_n755, .hxc_sourceView = hxc_l_tmp_load_result_n756, .hxc_store = hxc_l_tmp_load_result_n753 }.hxc_campaign;
                      hxc_l_gc_roots[465] = (const void *)(struct hxc_caxecraft_app_CampaignPortalPreloadRequest){ .hxc_campaign = hxc_l_tmp_load_result_n754, .hxc_nextGeneration = hxc_l_tmp_instance_call_result_n758, .hxc_playerOptions = hxc_l_tmp_load_result_n759, .hxc_sourceLevel = hxc_l_tmp_load_result_n755, .hxc_sourceView = hxc_l_tmp_load_result_n756, .hxc_store = hxc_l_tmp_load_result_n753 }.hxc_sourceLevel;
                      hxc_l_gc_roots[466] = (const void *)(struct hxc_caxecraft_app_CampaignPortalPreloadRequest){ .hxc_campaign = hxc_l_tmp_load_result_n754, .hxc_nextGeneration = hxc_l_tmp_instance_call_result_n758, .hxc_playerOptions = hxc_l_tmp_load_result_n759, .hxc_sourceLevel = hxc_l_tmp_load_result_n755, .hxc_sourceView = hxc_l_tmp_load_result_n756, .hxc_store = hxc_l_tmp_load_result_n753 }.hxc_sourceView;
                      hxc_l_gc_roots[467] = (const void *)(struct hxc_caxecraft_app_CampaignPortalPreloadRequest){ .hxc_campaign = hxc_l_tmp_load_result_n754, .hxc_nextGeneration = hxc_l_tmp_instance_call_result_n758, .hxc_playerOptions = hxc_l_tmp_load_result_n759, .hxc_sourceLevel = hxc_l_tmp_load_result_n755, .hxc_sourceView = hxc_l_tmp_load_result_n756, .hxc_store = hxc_l_tmp_load_result_n753 }.hxc_store;
                      hxc_l_gc_roots[468] = (const void *)hxc_l_contentRegistry;
                      struct hxc_compiler_interface_dispatch_caxecraft_scenario_ScenarioContentRegistry_value hxc_l_tmp_interface_value_n762 = (struct hxc_compiler_interface_dispatch_caxecraft_scenario_ScenarioContentRegistry_value){ .object = hxc_l_contentRegistry, .table = &hxc_itable_compiler_interface_dispatch_caxecraft_content_RuntimeContentRegistry_itable_layout_caxecraf_hb3f384641e1a61bf };
                      hxc_l_gc_roots[469] = (const void *)hxc_l_tmp_interface_value_n762.object;
                      hxc_l_gc_roots[470] = (const void *)hxc_l_contentRegistry;
                      struct hxc_compiler_interface_dispatch_caxecraft_content_LevelContentResolver_value hxc_l_tmp_interface_value_n764 = (struct hxc_compiler_interface_dispatch_caxecraft_content_LevelContentResolver_value){ .object = hxc_l_contentRegistry, .table = &hxc_itable_compiler_interface_dispatch_caxecraft_content_RuntimeContentRegistry_itable_layout_caxecraf_h82ca4f24ca7a7b5a };
                      hxc_l_gc_roots[471] = (const void *)hxc_l_tmp_interface_value_n764.object;
                      struct hxc_caxecraft_app_CampaignPortalPreloadResult hxc_l_tmp_call_result_n765 = hxc_caxecraft_app_CampaignPortal_preloadCampaignPortal((struct hxc_caxecraft_app_CampaignPortalPreloadRequest){ .hxc_campaign = hxc_l_tmp_load_result_n754, .hxc_nextGeneration = hxc_l_tmp_instance_call_result_n758, .hxc_playerOptions = hxc_l_tmp_load_result_n759, .hxc_sourceLevel = hxc_l_tmp_load_result_n755, .hxc_sourceView = hxc_l_tmp_load_result_n756, .hxc_store = hxc_l_tmp_load_result_n753 }, hxc_l_tmp_interface_value_n762, hxc_l_tmp_interface_value_n764);
                      hxc_l_gc_roots[472] = hxc_l_tmp_call_result_n765.hxc_tag == hxc_caxecraft_app_CampaignPortalPreloadResult_CampaignPortalReady ? (const void *)hxc_l_tmp_call_result_n765.hxc_payload.hxc_CampaignPortalReady.hxc_portal : NULL;
                      hxc_l_g_hfe58a787968e = hxc_l_tmp_call_result_n765;
                      hxc_l_gc_roots[473] = hxc_l_g_hfe58a787968e.hxc_tag == hxc_caxecraft_app_CampaignPortalPreloadResult_CampaignPortalReady ? (const void *)hxc_l_g_hfe58a787968e.hxc_payload.hxc_CampaignPortalReady.hxc_portal : NULL;
                      switch (hxc_l_g_hfe58a787968e.hxc_tag) {
                        case hxc_caxecraft_app_CampaignPortalPreloadResult_CampaignPortalNotDeclared:
                          {
                            break;
                          }
                        case hxc_caxecraft_app_CampaignPortalPreloadResult_CampaignPortalReady:
                          {
                            hxc_l_gc_roots[474] = hxc_l_g_hfe58a787968e.hxc_tag == hxc_caxecraft_app_CampaignPortalPreloadResult_CampaignPortalReady ? (const void *)hxc_l_g_hfe58a787968e.hxc_payload.hxc_CampaignPortalReady.hxc_portal : NULL;
                            if (hxc_l_g_hfe58a787968e.hxc_tag != hxc_caxecraft_app_CampaignPortalPreloadResult_CampaignPortalReady)
                            {
                              abort();
                            }
                            struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_tmp_enum_payload_project_n768 = hxc_l_g_hfe58a787968e.hxc_payload.hxc_CampaignPortalReady.hxc_portal;
                            hxc_l_gc_roots[475] = (const void *)hxc_l_tmp_enum_payload_project_n768;
                            struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_portal_hb92ad29c7507 = hxc_l_tmp_enum_payload_project_n768;
                            hxc_l_gc_roots[476] = (const void *)hxc_l_portal_hb92ad29c7507;
                            hxc_l_preparedPortal = hxc_l_portal_hb92ad29c7507;
                            struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_tmp_load_result_n770 = hxc_l_portal_hb92ad29c7507;
                            hxc_l_gc_roots[477] = (const void *)hxc_l_tmp_load_result_n770;
                            if (hxc_l_tmp_load_result_n770 == NULL)
                            {
                              abort();
                            }
                            struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_class_field_load_result_n771 = (*hxc_l_tmp_load_result_n770).hxc_destinationValue;
                            hxc_l_gc_roots[478] = (const void *)hxc_l_tmp_class_field_load_result_n771;
                            if (hxc_l_tmp_class_field_load_result_n771 == NULL)
                            {
                              abort();
                            }
                            hxc_string hxc_l_tmp_class_field_load_result_n772 = (*hxc_l_tmp_class_field_load_result_n771).hxc_id;
                            hxc_string hxc_l_tmp_string_concat_result_n773 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                            if (hxc_string_concat_ref((hxc_string){ (const uint8_t *)"caxecraft: campaign-portal=", 27, true, NULL }, hxc_l_tmp_class_field_load_result_n772, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n773) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            hxc_l_tmp_sys_println_string_argument_owner_n282 = hxc_l_tmp_string_concat_result_n773;
                            if (hxc_io_println(hxc_l_tmp_sys_println_string_argument_owner_n282) != HXC_STATUS_OK)
                            {
                              if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n282) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              hxc_enum_9b450cfc_destroy(&hxc_l_g_hfe58a787968e);
                              if (hxc_array_ref_release(hxc_l_publishedEnemies) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              if (hxc_array_ref_release(hxc_l_phases) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              hxc_enum_2c0e695d_destroy(&hxc_l_tmp_static_call_argument_0_owner_n267);
                              hxc_record_b103f3ac_destroy(&hxc_l_arrival);
                              hxc_record_5a608f2c_destroy(&hxc_l_nextStart);
                              if (hxc_string_release(&hxc_l_loadProblem) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              hxc_record_42998d73_destroy(&hxc_l_initialView);
                              hxc_optional_ec65b701_destroy(&hxc_l_tmp_object_storage_n147.hxc_shown);
                              hxc_record_42998d73_destroy(&hxc_l_initialPresentation);
                              hxc_record_5a608f2c_destroy(&hxc_l_presentStart);
                              hxc_record_42998d73_destroy(&hxc_l_tmp_static_call_argument_0_owner_n111);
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
                              hxc_enum_2c0e695d_destroy(&hxc_l_tmp_static_call_argument_0_owner_n102);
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
                              if (hxc_array_ref_release(hxc_l_tmp_object_storage_n92.hxc_stateStartTicks) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              if (hxc_array_ref_release(hxc_l_tmp_object_storage_n92.hxc_stateIds) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              if (hxc_array_ref_release(hxc_l_tmp_object_storage_n92.hxc_objectIds) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              hxc_record_f6127605_destroy(&hxc_l_receipt);
                              if (hxc_string_release(&hxc_l_levelLabel) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              hxc_enum_4b68fff2_destroy(&hxc_l_g_hccea2de18028);
                              if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              hxc_optional_0b09f110_destroy(&hxc_l_activeEditorTestPlay);
                              hxc_enum_11853fd1_destroy(&hxc_l_g_h1d08383de4f8);
                              hxc_record_f6127605_destroy(&hxc_l_tmp_record_field_logicalPath_receiver_owner_n23);
                              hxc_enum_777c0102_destroy(&hxc_l_g_h6904c3060e30);
                              hxc_record_8aab5967_destroy(&hxc_l_tmp_managed_flow_owner_n17);
                              hxc_enum_d4806d01_destroy(&hxc_l_g_h1d9290112915);
                              hxc_enum_fcb4401b_destroy(&hxc_l_g_h14daa0fd57c5);
                              if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              abort();
                            }
                            if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n282) != HXC_STATUS_OK)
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
                      hxc_enum_9b450cfc_destroy(&hxc_l_g_hfe58a787968e);
                    }
                    hxc_l_resetMotionThisFrame = true;
                    if (hxc_l_requestedFromCampaignMenu)
                    {
                      enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n777 = hxc_caxecraft_app_AppScreen_startSelectedCampaign(hxc_l_screen);
                      hxc_l_screen = hxc_l_tmp_call_result_n777;
                      hxc_l_recapturedThisFrame = true;
                      DisableCursor();
                    }
                    hxc_string hxc_l_tmp_string_concat_result_n779 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                    if (hxc_string_concat_ref((hxc_string){ (const uint8_t *)"caxecraft: campaign-level=", 26, true, NULL }, hxc_l_levelLabel, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n779) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_l_tmp_string_concat_left_owner_n283 = hxc_l_tmp_string_concat_result_n779;
                    hxc_string hxc_l_tmp_string_concat_result_n781 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                    if (hxc_string_concat_ref(hxc_l_tmp_string_concat_left_owner_n283, (hxc_string){ (const uint8_t *)" generation=", 12, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n781) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_l_tmp_string_concat_left_owner_n284 = hxc_l_tmp_string_concat_result_n781;
                    hxc_string hxc_l_tmp_string_concat_left_borrow_result_n782 = hxc_l_tmp_string_concat_left_owner_n284;
                    hxc_string hxc_l_tmp_std_string_int_result_n784 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                    if (hxc_string_from_int32(hxc_l_selected, hxc_default_allocator(), &hxc_l_tmp_std_string_int_result_n784) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_l_tmp_string_concat_right_owner_n285 = hxc_l_tmp_std_string_int_result_n784;
                    hxc_string hxc_l_tmp_string_concat_result_n786 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                    if (hxc_string_concat_ref(hxc_l_tmp_string_concat_left_borrow_result_n782, hxc_l_tmp_string_concat_right_owner_n285, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n786) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_l_tmp_sys_println_string_argument_owner_n286 = hxc_l_tmp_string_concat_result_n786;
                    if (hxc_io_println(hxc_l_tmp_sys_println_string_argument_owner_n286) != HXC_STATUS_OK)
                    {
                      if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n286) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n285) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n284) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n283) != HXC_STATUS_OK)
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
                      hxc_enum_2c0e695d_destroy(&hxc_l_tmp_static_call_argument_0_owner_n267);
                      hxc_record_b103f3ac_destroy(&hxc_l_arrival);
                      hxc_record_5a608f2c_destroy(&hxc_l_nextStart);
                      if (hxc_string_release(&hxc_l_loadProblem) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_record_42998d73_destroy(&hxc_l_initialView);
                      hxc_optional_ec65b701_destroy(&hxc_l_tmp_object_storage_n147.hxc_shown);
                      hxc_record_42998d73_destroy(&hxc_l_initialPresentation);
                      hxc_record_5a608f2c_destroy(&hxc_l_presentStart);
                      hxc_record_42998d73_destroy(&hxc_l_tmp_static_call_argument_0_owner_n111);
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
                      hxc_enum_2c0e695d_destroy(&hxc_l_tmp_static_call_argument_0_owner_n102);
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
                      if (hxc_array_ref_release(hxc_l_tmp_object_storage_n92.hxc_stateStartTicks) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      if (hxc_array_ref_release(hxc_l_tmp_object_storage_n92.hxc_stateIds) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      if (hxc_array_ref_release(hxc_l_tmp_object_storage_n92.hxc_objectIds) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_record_f6127605_destroy(&hxc_l_receipt);
                      if (hxc_string_release(&hxc_l_levelLabel) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_enum_4b68fff2_destroy(&hxc_l_g_hccea2de18028);
                      if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_optional_0b09f110_destroy(&hxc_l_activeEditorTestPlay);
                      hxc_enum_11853fd1_destroy(&hxc_l_g_h1d08383de4f8);
                      hxc_record_f6127605_destroy(&hxc_l_tmp_record_field_logicalPath_receiver_owner_n23);
                      hxc_enum_777c0102_destroy(&hxc_l_g_h6904c3060e30);
                      hxc_record_8aab5967_destroy(&hxc_l_tmp_managed_flow_owner_n17);
                      hxc_enum_d4806d01_destroy(&hxc_l_g_h1d9290112915);
                      hxc_enum_fcb4401b_destroy(&hxc_l_g_h14daa0fd57c5);
                      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      abort();
                    }
                    if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n286) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n285) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n284) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n283) != HXC_STATUS_OK)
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
                    hxc_enum_2c0e695d_destroy(&hxc_l_tmp_static_call_argument_0_owner_n267);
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
          struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_tmp_load_result_n788 = hxc_l_requestedCampaignPortal;
          hxc_l_gc_roots[420] = (const void *)hxc_l_tmp_load_result_n788;
          hxc_l_gc_roots[421] = (const void *)NULL;
          bool hxc_l_tmp_short_circuit_result_n287 = hxc_l_tmp_load_result_n788 != NULL;
          if (hxc_l_tmp_load_result_n788 != NULL)
          {
            hxc_l_tmp_short_circuit_result_n287 = !hxc_l_destinationPublished;
          }
          if (hxc_l_tmp_short_circuit_result_n287)
          {
            hxc_l_gc_roots[479] = (const void *)hxc_l_destination_h851b1f002c0a;
            hxc_l_pendingCampaignLevel = hxc_l_destination_h851b1f002c0a;
            struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n792 = hxc_l_destination_h851b1f002c0a;
            hxc_l_gc_roots[480] = (const void *)hxc_l_tmp_load_result_n792;
            if (hxc_l_tmp_load_result_n792 == NULL)
            {
              abort();
            }
            hxc_string hxc_l_tmp_class_field_load_result_n793 = (*hxc_l_tmp_load_result_n792).hxc_id;
            hxc_string hxc_l_tmp_string_assignment_replacement_owner_n288 = hxc_l_tmp_class_field_load_result_n793;
            if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n288) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n794 = hxc_l_tmp_string_assignment_replacement_owner_n288;
            if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_pendingCampaignLabel = hxc_l_tmp_string_assignment_replacement_owned_load_result_n794;
            hxc_l_loadingFramePresented = false;
            enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n796 = hxc_caxecraft_app_AppScreen_beginLoading(hxc_l_screen);
            hxc_l_screen = hxc_l_tmp_call_result_n796;
            EnableCursor();
          }
          else
          {
            if (!hxc_l_destinationPublished)
            {
              if (hxc_l_requestedFromAuthoredExit)
              {
                struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n799 = hxc_l_session;
                hxc_l_gc_roots[481] = (const void *)hxc_l_tmp_load_result_n799;
                if (hxc_l_tmp_load_result_n799 == NULL)
                {
                  abort();
                }
                hxc_caxecraft_domain_GameSession_keepExitOpen(hxc_l_tmp_load_result_n799);
              }
              struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_static_call_argument_0_n289 = hxc_l_levelProblems;
              bool hxc_l_tmp_load_result_n801 = hxc_l_requestedFromAuthoredExit;
              struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_conditional_managed_result_n290 = { 0 };
              if (hxc_l_tmp_load_result_n801)
              {
                hxc_string hxc_l_tmp_enum_payload_0_owner_n291 = hxc_l_loadProblem;
                if (hxc_string_retain(hxc_l_tmp_enum_payload_0_owner_n291) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_l_tmp_conditional_managed_result_n290 = (struct hxc_caxecraft_app_LevelProblem){ .hxc_tag = hxc_caxecraft_app_LevelProblem_NextLevelUnavailable, .hxc_payload.hxc_NextLevelUnavailable.hxc_detail = hxc_l_tmp_enum_payload_0_owner_n291 };
              }
              else
              {
                hxc_string hxc_l_tmp_enum_payload_0_owner_n292 = hxc_l_loadProblem;
                if (hxc_string_retain(hxc_l_tmp_enum_payload_0_owner_n292) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_l_tmp_conditional_managed_result_n290 = (struct hxc_caxecraft_app_LevelProblem){ .hxc_tag = hxc_caxecraft_app_LevelProblem_ChosenLevelUnavailable, .hxc_payload.hxc_ChosenLevelUnavailable.hxc_detail = hxc_l_tmp_enum_payload_0_owner_n292 };
              }
              struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_conditional_managed_move_result_n808 = hxc_l_tmp_conditional_managed_result_n290;
              hxc_l_tmp_static_call_argument_1_owner_n293 = hxc_l_tmp_conditional_managed_move_result_n808;
              struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_borrow_result_n809 = hxc_l_tmp_static_call_argument_1_owner_n293;
              hxc_string hxc_l_tmp_load_result_n810 = hxc_l_levelLabel;
              struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n811 = hxc_l_uiCatalog;
              hxc_l_gc_roots[482] = (const void *)hxc_l_tmp_load_result_n811;
              hxc_caxecraft_app_CaxecraftApp_showLevelProblem(hxc_l_tmp_static_call_argument_0_n289, hxc_l_tmp_static_call_argument_1_borrow_result_n809, hxc_l_tmp_load_result_n810, hxc_l_tmp_load_result_n811);
              hxc_enum_d1b7194a_destroy(&hxc_l_tmp_static_call_argument_1_owner_n293);
            }
          }
          if (hxc_l_requestedFromAuthoredExit)
          {
            hxc_l_gc_roots[483] = (const void *)NULL;
            hxc_l_pendingCampaignLevel = NULL;
            hxc_string hxc_l_tmp_string_assignment_replacement_owner_n294 = (hxc_string){ (const uint8_t *)"", 0, true, NULL };
            if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n294) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n814 = hxc_l_tmp_string_assignment_replacement_owner_n294;
            if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_pendingCampaignLabel = hxc_l_tmp_string_assignment_replacement_owned_load_result_n814;
            hxc_l_loadingFramePresented = false;
            enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n816 = hxc_caxecraft_app_AppScreen_finishLoading(hxc_l_screen);
            hxc_l_screen = hxc_l_tmp_call_result_n816;
            hxc_l_recapturedThisFrame = true;
            DisableCursor();
          }
          hxc_record_5a608f2c_destroy(&hxc_l_nextStart);
          if (hxc_string_release(&hxc_l_loadProblem) != HXC_STATUS_OK)
          {
            abort();
          }
        }
        struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n817 = hxc_l_levelView_h16c29e5b8478;
        hxc_l_gc_roots[392] = (const void *)hxc_l_tmp_load_result_n817;
        if (hxc_l_tmp_load_result_n817 == NULL)
        {
          abort();
        }
        struct hxc_caxecraft_scenario_ScenarioTransform hxc_l_tmp_class_field_load_result_n818 = (*hxc_l_tmp_load_result_n817).hxc_playerSpawn;
        struct hxc_caxecraft_scenario_ScenarioTransform hxc_l_spawnTransform = hxc_l_tmp_class_field_load_result_n818;
        if (hxc_l_quitPressed)
        {
          hxc_l_quit = true;
        }
        if (hxc_l_hotbarSelection >= 0)
        {
          struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_load_result_n821 = hxc_l_inventory;
          struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_call_result_n823 = hxc_caxecraft_gameplay_Inventory_select(hxc_l_tmp_load_result_n821, hxc_l_hotbarSelection);
          hxc_record_87f21908_destroy(&hxc_l_inventory);
          hxc_l_inventory = hxc_l_tmp_call_result_n823;
        }
        if (hxc_l_hotbarCycle != 0)
        {
          struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_load_result_n825 = hxc_l_inventory;
          struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_call_result_n827 = hxc_caxecraft_gameplay_Inventory_cycle(hxc_l_tmp_load_result_n825, hxc_l_hotbarCycle);
          hxc_record_87f21908_destroy(&hxc_l_inventory);
          hxc_l_inventory = hxc_l_tmp_call_result_n827;
        }
        bool hxc_l_conversationOwnedInput = false;
        struct hxc_optional_caxecraft_app_ConversationState hxc_l_openConversation = hxc_l_conversation;
        bool hxc_l_tmp_call_result_n830 = hxc_caxecraft_app_AppScreen_isPlaying(hxc_l_screen);
        bool hxc_l_tmp_short_circuit_result_n298 = hxc_l_tmp_call_result_n830;
        if (hxc_l_tmp_call_result_n830)
        {
          hxc_l_tmp_short_circuit_result_n298 = hxc_l_openConversation.hxc_has_value;
        }
        bool hxc_l_tmp_short_circuit_load_result_n832 = hxc_l_tmp_short_circuit_result_n298;
        bool hxc_l_tmp_short_circuit_result_n299 = hxc_l_tmp_short_circuit_load_result_n832;
        if (hxc_l_tmp_short_circuit_load_result_n832)
        {
          bool hxc_l_tmp_string_null_equality_result_n300 = hxc_l_activeDialogue.data != NULL;
          hxc_l_tmp_short_circuit_result_n299 = hxc_l_tmp_string_null_equality_result_n300;
        }
        if (hxc_l_tmp_short_circuit_result_n299)
        {
          hxc_l_conversationOwnedInput = true;
          struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n836 = hxc_l_levelView_h16c29e5b8478;
          hxc_l_gc_roots[484] = (const void *)hxc_l_tmp_load_result_n836;
          if (hxc_l_tmp_load_result_n836 == NULL)
          {
            abort();
          }
          struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n837 = (*hxc_l_tmp_load_result_n836).hxc_levelPresentation;
          hxc_l_gc_roots[485] = (const void *)hxc_l_tmp_class_field_load_result_n837;
          struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_levelView1_h82378b3d7ac5 = hxc_l_tmp_class_field_load_result_n837;
          struct hxc_optional_caxecraft_app_ConversationState hxc_l_tmp_load_result_n838 = hxc_l_openConversation;
          if (!hxc_l_tmp_load_result_n838.hxc_has_value)
          {
            abort();
          }
          int32_t hxc_l_openConversation1 = hxc_l_tmp_load_result_n838.hxc_value.hxc_lineIndex;
          hxc_string hxc_l_line_h1742889a7eaa = { 0 };
          switch (hxc_l_locale) {
            case 0:
              {
                hxc_l_line_h1742889a7eaa = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                if (hxc_string_retain(hxc_l_line_h1742889a7eaa) != HXC_STATUS_OK)
                {
                  abort();
                }
                break;
              }
            case 1:
              {
                hxc_l_line_h1742889a7eaa = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                if (hxc_string_retain(hxc_l_line_h1742889a7eaa) != HXC_STATUS_OK)
                {
                  abort();
                }
                break;
              }
            default:
              {
                hxc_l_line_h1742889a7eaa = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                if (hxc_string_retain(hxc_l_line_h1742889a7eaa) != HXC_STATUS_OK)
                {
                  abort();
                }
                break;
              }
          }
          hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n842 = hxc_l_line_h1742889a7eaa;
          hxc_l_tmp_managed_flow_owner_n304 = hxc_l_tmp_managed_flow_carrier_move_result_n842;
          struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n843 = hxc_l_levelView1_h82378b3d7ac5;
          hxc_l_gc_roots[486] = (const void *)hxc_l_tmp_load_result_n843;
          if (hxc_l_tmp_load_result_n843 == NULL)
          {
            abort();
          }
          hxc_string hxc_l_tmp_load_result_n844 = hxc_l_activeDialogue;
          int32_t hxc_l_tmp_load_result_n845 = hxc_l_openConversation1;
          hxc_string hxc_l_tmp_instance_call_result_n847 = hxc_caxecraft_content_RuntimeLevelPresentation_dialogueLine(hxc_l_tmp_load_result_n843, hxc_l_tmp_load_result_n844, hxc_l_tmp_load_result_n845, hxc_l_tmp_managed_flow_owner_n304);
          hxc_l_line_h2e5dc75afe28 = hxc_l_tmp_instance_call_result_n847;
          struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n848 = hxc_l_levelView_h16c29e5b8478;
          hxc_l_gc_roots[487] = (const void *)hxc_l_tmp_load_result_n848;
          if (hxc_l_tmp_load_result_n848 == NULL)
          {
            abort();
          }
          struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n849 = (*hxc_l_tmp_load_result_n848).hxc_levelPresentation;
          hxc_l_gc_roots[488] = (const void *)hxc_l_tmp_class_field_load_result_n849;
          if (hxc_l_tmp_class_field_load_result_n849 == NULL)
          {
            abort();
          }
          int32_t hxc_l_tmp_instance_call_result_n851 = hxc_caxecraft_content_RuntimeLevelPresentation_dialogueLineCount(hxc_l_tmp_class_field_load_result_n849, hxc_l_activeDialogue);
          int32_t hxc_l_lineCount = hxc_l_tmp_instance_call_result_n851;
          struct hxc_optional_caxecraft_app_ConversationState hxc_l_tmp_load_result_n852 = hxc_l_openConversation;
          if (!hxc_l_tmp_load_result_n852.hxc_has_value)
          {
            abort();
          }
          hxc_string hxc_l_tmp_load_result_n854 = hxc_l_line_h2e5dc75afe28;
          if (hxc_l_tmp_load_result_n854.data == NULL)
          {
            abort();
          }
          int32_t hxc_l_tmp_string_length_result_n855;
          if (hxc_string_haxe_length(hxc_l_tmp_load_result_n854, &hxc_l_tmp_string_length_result_n855) != HXC_STATUS_OK)
          {
            abort();
          }
          int32_t hxc_l_tmp_load_result_n856 = hxc_l_lineCount;
          double hxc_l_tmp_load_result_n857 = hxc_l_frameSeconds;
          bool hxc_l_tmp_load_result_n858 = hxc_l_interactPressed;
          struct hxc_caxecraft_app_ConversationAdvance hxc_l_tmp_call_result_n860 = hxc_caxecraft_app_ConversationFlow_advanceConversation(hxc_l_tmp_load_result_n852.hxc_value, hxc_l_tmp_string_length_result_n855, hxc_l_tmp_load_result_n856, hxc_f64_to_i32_saturating(hxc_l_tmp_load_result_n857 * 1000.0), hxc_l_tmp_load_result_n858, hxc_l_riseHeld);
          struct hxc_caxecraft_app_ConversationAdvance hxc_l_g_ha6ba807aaec9 = hxc_l_tmp_call_result_n860;
          switch (hxc_l_g_ha6ba807aaec9.hxc_tag) {
            case hxc_caxecraft_app_ConversationAdvance_ConversationContinues:
              {
                if (hxc_l_g_ha6ba807aaec9.hxc_tag != hxc_caxecraft_app_ConversationAdvance_ConversationContinues)
                {
                  abort();
                }
                struct hxc_caxecraft_app_ConversationState hxc_l_tmp_enum_payload_project_n863 = hxc_l_g_ha6ba807aaec9.hxc_payload.hxc_ConversationContinues.hxc_state;
                struct hxc_caxecraft_app_ConversationState hxc_l_next = hxc_l_tmp_enum_payload_project_n863;
                hxc_l_conversation = (struct hxc_optional_caxecraft_app_ConversationState){ .hxc_has_value = true, .hxc_value = hxc_l_next };
                break;
              }
            case hxc_caxecraft_app_ConversationAdvance_ConversationCloses:
              {
                hxc_l_conversation = (struct hxc_optional_caxecraft_app_ConversationState){ .hxc_has_value = false };
                hxc_string hxc_l_tmp_string_assignment_replacement_owner_n309 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n309) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n866 = hxc_l_tmp_string_assignment_replacement_owner_n309;
                if (hxc_string_release(&hxc_l_activeDialogue) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_l_activeDialogue = hxc_l_tmp_string_assignment_replacement_owned_load_result_n866;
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
          if (hxc_string_release(&hxc_l_line_h2e5dc75afe28) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n304) != HXC_STATUS_OK)
          {
            abort();
          }
        }
        else
        {
          bool hxc_l_tmp_call_result_n868 = hxc_caxecraft_app_AppScreen_isPlaying(hxc_l_screen);
          bool hxc_l_tmp_short_circuit_result_n310 = hxc_l_tmp_call_result_n868;
          if (hxc_l_tmp_call_result_n868)
          {
            hxc_l_tmp_short_circuit_result_n310 = hxc_l_interactPressed;
          }
          if (hxc_l_tmp_short_circuit_result_n310)
          {
            if (hxc_l_character.hxc_vitals.hxc_health <= 0)
            {
              struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n872 = hxc_l_session;
              hxc_l_gc_roots[489] = (const void *)hxc_l_tmp_load_result_n872;
              if (hxc_l_tmp_load_result_n872 == NULL)
              {
                abort();
              }
              hxc_l_gc_roots[490] = (const void *)hxc_l_session;
              size_t hxc_l_tmp_length_n875;
              const uint8_t *hxc_l_tmp_instance_call_result_n874 = hxc_caxecraft_domain_GameSession_worldView(hxc_l_session, &hxc_l_tmp_length_n875);
              struct hxc_caxecraft_domain_CharacterBody hxc_l_tmp_call_result_n877 = hxc_caxecraft_app_CaxecraftApp_spawnPlayer(hxc_l_tmp_instance_call_result_n874, hxc_l_tmp_length_n875, hxc_l_spawnTransform);
              struct hxc_caxecraft_domain_LocalCharacterCommandResult hxc_l_tmp_instance_call_result_n878 = hxc_caxecraft_domain_GameSession_reviveLocalPlayerAt(hxc_l_tmp_load_result_n872, hxc_l_tmp_call_result_n877);
              struct hxc_caxecraft_domain_LocalCharacterCommandResult hxc_l_revival = hxc_l_tmp_instance_call_result_n878;
              hxc_l_character = hxc_l_revival.hxc_character;
              if (!hxc_l_revival.hxc_resolved)
              {
                hxc_l_quit = true;
              }
              else
              {
                struct hxc_caxecraft_app_RenderPosition hxc_l_tmp_call_result_n882 = hxc_caxecraft_app_SpawnCameraHeading_headingForSpawn(hxc_l_spawnTransform);
                struct hxc_caxecraft_app_RenderPosition hxc_l_revivedHeading = hxc_l_tmp_call_result_n882;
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
              struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n886 = hxc_l_session;
              hxc_l_gc_roots[491] = (const void *)hxc_l_tmp_load_result_n886;
              hxc_l_gc_roots[492] = (const void *)hxc_l_levelView_h16c29e5b8478;
              struct hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget hxc_l_tmp_call_result_n888 = hxc_caxecraft_app_CaxecraftApp_nearestAvailableInteraction(hxc_l_tmp_load_result_n886, hxc_l_levelView_h16c29e5b8478);
              hxc_l_g_hfae37e878409 = hxc_l_tmp_call_result_n888;
              switch (hxc_l_g_hfae37e878409.hxc_tag) {
                case hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget_NoAvailableInteraction:
                  {
                    break;
                  }
                case hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget_DialogueInteraction:
                  {
                    if (hxc_l_g_hfae37e878409.hxc_tag != hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget_DialogueInteraction)
                    {
                      abort();
                    }
                    int32_t hxc_l_tmp_enum_payload_project_n891 = hxc_l_g_hfae37e878409.hxc_payload.hxc_DialogueInteraction.hxc_id;
                    int32_t hxc_l_id_h1ad1d8f86f3d = hxc_l_tmp_enum_payload_project_n891;
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n892 = hxc_l_session;
                    hxc_l_gc_roots[493] = (const void *)hxc_l_tmp_load_result_n892;
                    if (hxc_l_tmp_load_result_n892 == NULL)
                    {
                      abort();
                    }
                    bool hxc_l_tmp_instance_call_result_n894 = hxc_caxecraft_domain_GameSession_interactWithActor(hxc_l_tmp_load_result_n892, hxc_l_id_h1ad1d8f86f3d);
                    if (!hxc_l_tmp_instance_call_result_n894)
                    {
                      struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n895 = hxc_l_levelProblems;
                      hxc_l_tmp_static_call_argument_1_owner_n315 = (struct hxc_caxecraft_app_LevelProblem){ .hxc_tag = hxc_caxecraft_app_LevelProblem_RulesBusy };
                      struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_borrow_result_n897 = hxc_l_tmp_static_call_argument_1_owner_n315;
                      hxc_string hxc_l_tmp_load_result_n898 = hxc_l_levelLabel;
                      hxc_l_gc_roots[495] = (const void *)hxc_l_uiCatalog;
                      hxc_caxecraft_app_CaxecraftApp_showLevelProblem(hxc_l_tmp_load_result_n895, hxc_l_tmp_static_call_argument_1_borrow_result_n897, hxc_l_tmp_load_result_n898, hxc_l_uiCatalog);
                      hxc_enum_d1b7194a_destroy(&hxc_l_tmp_static_call_argument_1_owner_n315);
                    }
                    break;
                  }
                case hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget_StatefulObjectInteraction:
                  {
                    if (hxc_l_g_hfae37e878409.hxc_tag != hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget_StatefulObjectInteraction)
                    {
                      abort();
                    }
                    hxc_string hxc_l_tmp_enum_payload_project_n901 = hxc_l_g_hfae37e878409.hxc_payload.hxc_StatefulObjectInteraction.hxc_id;
                    hxc_l_id_hed419a9b818a = hxc_l_tmp_enum_payload_project_n901;
                    if (hxc_string_retain(hxc_l_id_hed419a9b818a) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n902 = hxc_l_session;
                    hxc_l_gc_roots[494] = (const void *)hxc_l_tmp_load_result_n902;
                    if (hxc_l_tmp_load_result_n902 == NULL)
                    {
                      abort();
                    }
                    bool hxc_l_tmp_instance_call_result_n904 = hxc_caxecraft_domain_GameSession_interactWithStatefulObject(hxc_l_tmp_load_result_n902, hxc_l_id_hed419a9b818a);
                    if (!hxc_l_tmp_instance_call_result_n904)
                    {
                      struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n905 = hxc_l_levelProblems;
                      hxc_l_tmp_static_call_argument_1_owner_n317 = (struct hxc_caxecraft_app_LevelProblem){ .hxc_tag = hxc_caxecraft_app_LevelProblem_RulesBusy };
                      struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_borrow_result_n907 = hxc_l_tmp_static_call_argument_1_owner_n317;
                      hxc_string hxc_l_tmp_load_result_n908 = hxc_l_levelLabel;
                      hxc_l_gc_roots[496] = (const void *)hxc_l_uiCatalog;
                      hxc_caxecraft_app_CaxecraftApp_showLevelProblem(hxc_l_tmp_load_result_n905, hxc_l_tmp_static_call_argument_1_borrow_result_n907, hxc_l_tmp_load_result_n908, hxc_l_uiCatalog);
                      hxc_enum_d1b7194a_destroy(&hxc_l_tmp_static_call_argument_1_owner_n317);
                    }
                    if (hxc_string_release(&hxc_l_id_hed419a9b818a) != HXC_STATUS_OK)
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
              struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n910 = hxc_l_session;
              hxc_l_gc_roots[497] = (const void *)hxc_l_tmp_load_result_n910;
              if (hxc_l_tmp_load_result_n910 == NULL)
              {
                abort();
              }
              struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_tmp_instance_call_result_n911 = hxc_caxecraft_domain_GameSession_ruleFailure(hxc_l_tmp_load_result_n910);
              hxc_l_stopped = hxc_l_tmp_instance_call_result_n911;
              struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_tmp_load_result_n912 = hxc_l_stopped;
              bool hxc_l_tmp_short_circuit_result_n319 = hxc_l_tmp_load_result_n912.hxc_has_value;
              if (hxc_l_tmp_load_result_n912.hxc_has_value)
              {
                hxc_l_tmp_short_circuit_result_n319 = hxc_l_availableInteractionPrompt != hxc_caxecraft_app_InteractionPrompt_NoInteractionPrompt;
              }
              if (hxc_l_tmp_short_circuit_result_n319)
              {
                struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n916 = hxc_l_levelProblems;
                if (hxc_l_tmp_load_result_n916 == NULL)
                {
                  abort();
                }
                struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_tmp_load_result_n917 = hxc_l_stopped;
                if (!hxc_l_tmp_load_result_n917.hxc_has_value)
                {
                  abort();
                }
                struct hxc_caxecraft_scenario_FlowFailure hxc_l_tmp_enum_payload_0_owner_n320 = hxc_l_tmp_load_result_n917.hxc_value;
                if (hxc_record_74cb1b98_retain(&hxc_l_tmp_enum_payload_0_owner_n320) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_l_tmp_instance_call_argument_0_owner_n321 = (struct hxc_caxecraft_app_LevelProblem){ .hxc_tag = hxc_caxecraft_app_LevelProblem_RulesStopped, .hxc_payload.hxc_RulesStopped.hxc_failure = hxc_l_tmp_enum_payload_0_owner_n320 };
                hxc_caxecraft_app_LevelProblemBoard_report(hxc_l_tmp_load_result_n916, hxc_l_tmp_instance_call_argument_0_owner_n321);
                hxc_enum_d1b7194a_destroy(&hxc_l_tmp_instance_call_argument_0_owner_n321);
              }
              hxc_optional_6514a383_destroy(&hxc_l_stopped);
              hxc_enum_2c0e695d_destroy(&hxc_l_g_hfae37e878409);
            }
          }
        }
        enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n922 = hxc_l_screen;
        bool hxc_l_tmp_load_result_n923 = hxc_l_focused;
        int32_t hxc_l_tmp_record_field_load_result_n924 = hxc_l_character.hxc_vitals.hxc_health;
        bool hxc_l_tmp_load_result_n925 = hxc_l_pausePressed;
        struct hxc_caxecraft_app_PlayScreenFrameOutcome hxc_l_tmp_call_result_n928 = hxc_caxecraft_app_AppScreen_advancePlayScreenFrame((struct hxc_caxecraft_app_PlayScreenFrameInput){ .hxc_capturePressed = hxc_l_capturePressed, .hxc_focused = hxc_l_tmp_load_result_n923, .hxc_pausePressed = hxc_l_tmp_load_result_n925, .hxc_playerDefeated = hxc_l_tmp_record_field_load_result_n924 <= 0, .hxc_screen = hxc_l_tmp_load_result_n922 });
        struct hxc_caxecraft_app_PlayScreenFrameOutcome hxc_l_playScreenFrame = hxc_l_tmp_call_result_n928;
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
        enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n935 = hxc_l_screen;
        bool hxc_l_tmp_short_circuit_result_n323 = hxc_l_tmp_load_result_n935 == hxc_caxecraft_app_AppScreen_Paused;
        if (hxc_l_tmp_load_result_n935 == hxc_caxecraft_app_AppScreen_Paused)
        {
          hxc_l_tmp_short_circuit_result_n323 = hxc_l_leaveLevelPressed;
        }
        bool hxc_l_tmp_short_circuit_load_result_n938 = hxc_l_tmp_short_circuit_result_n323;
        bool hxc_l_tmp_short_circuit_result_n324 = hxc_l_tmp_short_circuit_load_result_n938;
        if (hxc_l_tmp_short_circuit_load_result_n938)
        {
          struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n939 = hxc_l_session;
          hxc_l_gc_roots[498] = (const void *)hxc_l_tmp_load_result_n939;
          if (hxc_l_tmp_load_result_n939 == NULL)
          {
            abort();
          }
          bool hxc_l_tmp_instance_call_result_n940 = hxc_caxecraft_domain_GameSession_hasLevelProblem(hxc_l_tmp_load_result_n939);
          hxc_l_tmp_short_circuit_result_n324 = hxc_l_tmp_instance_call_result_n940;
        }
        if (hxc_l_tmp_short_circuit_result_n324)
        {
          enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n943 = hxc_caxecraft_app_AppScreen_leavePausedLevel(hxc_l_screen);
          hxc_l_screen = hxc_l_tmp_call_result_n943;
          struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n944 = hxc_l_levelProblems;
          if (hxc_l_tmp_load_result_n944 == NULL)
          {
            abort();
          }
          hxc_caxecraft_app_LevelProblemBoard_clear(hxc_l_tmp_load_result_n944);
        }
        bool hxc_l_tmp_call_result_n946 = hxc_caxecraft_app_AppScreen_showsTitle(hxc_l_screen);
        bool hxc_l_onTitle = hxc_l_tmp_call_result_n946;
        bool hxc_l_tmp_call_result_n948 = hxc_caxecraft_app_AppScreen_showsCampaignSelection(hxc_l_screen);
        bool hxc_l_onCampaignSelect = hxc_l_tmp_call_result_n948;
        bool hxc_l_tmp_call_result_n950 = hxc_caxecraft_app_AppScreen_showsLoading(hxc_l_screen);
        bool hxc_l_onLoading = hxc_l_tmp_call_result_n950;
        bool hxc_l_tmp_call_result_n952 = hxc_caxecraft_app_AppScreen_showsEditor(hxc_l_screen);
        bool hxc_l_onEditor = hxc_l_tmp_call_result_n952;
        bool hxc_l_tmp_call_result_n954 = hxc_caxecraft_app_AppScreen_pausesSimulation(hxc_l_screen);
        bool hxc_l_paused = hxc_l_tmp_call_result_n954;
        bool hxc_l_tmp_call_result_n956 = hxc_caxecraft_app_AppScreen_capturesPointer(hxc_l_screen);
        bool hxc_l_captured = hxc_l_tmp_call_result_n956;
        int32_t hxc_l_editorNavigationCommand = 0;
        hxc_l_editorActionForFrame = (struct hxc_caxecraft_app_EditorScreenAction){ .hxc_tag = hxc_caxecraft_app_EditorScreenAction_StayInEditor };
        if (hxc_l_onEditor)
        {
          if (hxc_l_self == NULL)
          {
            abort();
          }
          struct hxc_caxecraft_input_NavigationRepeater *hxc_l_tmp_owned_class_field_address_n959 = &(*hxc_l_self).hxc_editorNavigation;
          struct hxc_caxecraft_input_NavigationSample hxc_l_tmp_call_result_n960 = hxc_caxecraft_app_RaylibNavigationInput_samplePrimaryGamepad();
          int32_t hxc_l_tmp_instance_call_result_n962 = hxc_caxecraft_input_NavigationRepeater_advance(hxc_l_tmp_owned_class_field_address_n959, hxc_l_tmp_call_result_n960, hxc_l_frameSeconds);
          hxc_l_editorNavigationCommand = hxc_l_tmp_instance_call_result_n962;
        }
        else
        {
          if (hxc_l_self == NULL)
          {
            abort();
          }
          struct hxc_caxecraft_input_NavigationRepeater *hxc_l_tmp_owned_class_field_address_n963 = &(*hxc_l_self).hxc_editorNavigation;
          hxc_caxecraft_input_NavigationRepeater_release(hxc_l_tmp_owned_class_field_address_n963);
        }
        enum hxc_caxecraft_domain_PlayerCameraMode hxc_l_tmp_load_result_n964 = hxc_l_cameraMode;
        double hxc_l_tmp_load_result_n965 = hxc_l_lookX;
        double hxc_l_tmp_load_result_n966 = hxc_l_lookY;
        double hxc_l_tmp_load_result_n967 = hxc_l_lookZ;
        bool hxc_l_tmp_load_result_n968 = hxc_l_captured;
        bool hxc_l_tmp_load_result_n969 = hxc_l_conversationOwnedInput;
        bool hxc_l_tmp_load_result_n970 = hxc_l_cameraTogglePressed;
        double hxc_l_tmp_load_result_n971 = hxc_l_lookYaw;
        double hxc_l_tmp_load_result_n972 = hxc_l_lookPitch;
        bool hxc_l_tmp_load_result_n973 = hxc_l_jumpPressed;
        struct hxc_caxecraft_domain_PlayerLookFrameOutcome hxc_l_tmp_call_result_n976 = hxc_caxecraft_domain_PlayerCamera_advancePlayerLookFrame((struct hxc_caxecraft_domain_PlayerLookFrameInput){ .hxc_blockedByConversation = hxc_l_tmp_load_result_n969, .hxc_captured = hxc_l_tmp_load_result_n968, .hxc_jumpPressed = hxc_l_tmp_load_result_n973, .hxc_jumpQueued = hxc_l_jumpQueued, .hxc_lookX = hxc_l_tmp_load_result_n965, .hxc_lookY = hxc_l_tmp_load_result_n966, .hxc_lookZ = hxc_l_tmp_load_result_n967, .hxc_mode = hxc_l_tmp_load_result_n964, .hxc_pitchDelta = hxc_l_tmp_load_result_n972, .hxc_togglePressed = hxc_l_tmp_load_result_n970, .hxc_yawDelta = hxc_l_tmp_load_result_n971 });
        struct hxc_caxecraft_domain_PlayerLookFrameOutcome hxc_l_lookFrame = hxc_l_tmp_call_result_n976;
        hxc_l_cameraMode = hxc_l_lookFrame.hxc_mode;
        hxc_l_lookX = hxc_l_lookFrame.hxc_lookX;
        hxc_l_lookY = hxc_l_lookFrame.hxc_lookY;
        hxc_l_lookZ = hxc_l_lookFrame.hxc_lookZ;
        hxc_l_jumpQueued = hxc_l_lookFrame.hxc_jumpQueued;
        bool hxc_l_tmp_load_result_n982 = hxc_l_captured;
        bool hxc_l_tmp_short_circuit_result_n334 = hxc_l_tmp_load_result_n982;
        if (hxc_l_tmp_load_result_n982)
        {
          hxc_l_tmp_short_circuit_result_n334 = !hxc_l_conversationOwnedInput;
        }
        bool hxc_l_tmp_short_circuit_load_result_n984 = hxc_l_tmp_short_circuit_result_n334;
        bool hxc_l_tmp_short_circuit_result_n335 = hxc_l_tmp_short_circuit_load_result_n984;
        if (hxc_l_tmp_short_circuit_load_result_n984)
        {
          hxc_l_tmp_short_circuit_result_n335 = !hxc_l_recapturedThisFrame;
        }
        bool hxc_l_tmp_short_circuit_load_result_n986 = hxc_l_tmp_short_circuit_result_n335;
        bool hxc_l_tmp_short_circuit_result_n336 = hxc_l_tmp_short_circuit_load_result_n986;
        if (hxc_l_tmp_short_circuit_load_result_n986)
        {
          hxc_l_tmp_short_circuit_result_n336 = hxc_l_primaryPressed;
        }
        bool hxc_l_tmp_short_circuit_load_result_n988 = hxc_l_tmp_short_circuit_result_n336;
        bool hxc_l_tmp_short_circuit_result_n337 = hxc_l_tmp_short_circuit_load_result_n988;
        if (hxc_l_tmp_short_circuit_load_result_n988)
        {
          hxc_l_tmp_short_circuit_result_n337 = hxc_l_selectedMode == 1;
        }
        bool hxc_l_tmp_short_circuit_load_result_n990 = hxc_l_tmp_short_circuit_result_n337;
        bool hxc_l_tmp_short_circuit_result_n338 = hxc_l_tmp_short_circuit_load_result_n990;
        if (hxc_l_tmp_short_circuit_load_result_n990)
        {
          enum hxc_caxecraft_gameplay_ItemUse hxc_l_tmp_call_result_n992 = hxc_caxecraft_gameplay_Inventory_selectedUse(hxc_l_inventory);
          hxc_l_tmp_short_circuit_result_n338 = hxc_l_tmp_call_result_n992 == hxc_caxecraft_gameplay_ItemUse_MeleeSword;
        }
        if (hxc_l_tmp_short_circuit_result_n338)
        {
          hxc_l_swordQueued = true;
        }
        bool hxc_l_tmp_load_result_n995 = hxc_l_paused;
        bool hxc_l_tmp_short_circuit_result_n339 = !hxc_l_tmp_load_result_n995;
        if (!hxc_l_tmp_load_result_n995)
        {
          hxc_l_tmp_short_circuit_result_n339 = !hxc_l_conversationOwnedInput;
        }
        if (hxc_l_tmp_short_circuit_result_n339)
        {
          double hxc_l_tmp_compound_load_result_n998 = hxc_l_accumulator;
          hxc_l_accumulator = hxc_l_tmp_compound_load_result_n998 + hxc_l_frameSeconds;
        }
        while (1)
        {
          bool hxc_l_tmp_call_result_n1001 = hxc_caxecraft_app_AppScreen_pausesSimulation(hxc_l_screen);
          bool hxc_l_tmp_short_circuit_result_n340 = !hxc_l_tmp_call_result_n1001;
          if (!hxc_l_tmp_call_result_n1001)
          {
            hxc_l_tmp_short_circuit_result_n340 = !hxc_l_conversation.hxc_has_value;
          }
          bool hxc_l_tmp_short_circuit_load_result_n1003 = hxc_l_tmp_short_circuit_result_n340;
          bool hxc_l_tmp_short_circuit_result_n341 = hxc_l_tmp_short_circuit_load_result_n1003;
          if (hxc_l_tmp_short_circuit_load_result_n1003)
          {
            hxc_l_tmp_short_circuit_result_n341 = hxc_l_accumulator >= 0.05;
          }
          if (!hxc_l_tmp_short_circuit_result_n341)
          {
            break;
          }
          double hxc_l_tmp_load_result_n1006 = hxc_l_moveForward;
          double hxc_l_tmp_load_result_n1007 = hxc_l_lookX;
          double hxc_l_tmp_load_result_n1008 = hxc_l_moveRight;
          double hxc_l_moveX = hxc_l_tmp_load_result_n1006 * hxc_l_tmp_load_result_n1007 - hxc_l_tmp_load_result_n1008 * hxc_l_lookZ;
          double hxc_l_tmp_load_result_n1010 = hxc_l_moveForward;
          double hxc_l_tmp_load_result_n1011 = hxc_l_lookZ;
          double hxc_l_tmp_load_result_n1012 = hxc_l_moveRight;
          double hxc_l_moveZ = hxc_l_tmp_load_result_n1010 * hxc_l_tmp_load_result_n1011 + hxc_l_tmp_load_result_n1012 * hxc_l_lookX;
          double hxc_l_tmp_load_result_n1014 = hxc_l_moveForward;
          bool hxc_l_tmp_short_circuit_result_n344 = hxc_l_tmp_load_result_n1014 != 0.0;
          if (hxc_l_tmp_load_result_n1014 != 0.0)
          {
            hxc_l_tmp_short_circuit_result_n344 = hxc_l_moveRight != 0.0;
          }
          if (hxc_l_tmp_short_circuit_result_n344)
          {
            hxc_l_moveX = hxc_l_moveX * 0.7071067811865476;
            hxc_l_moveZ = hxc_l_moveZ * 0.7071067811865476;
          }
          int32_t hxc_l_tmp_load_result_n1019 = hxc_l_selectedMode;
          int32_t hxc_l_tmp_conditional_result_n346 = 0;
          if (hxc_l_tmp_load_result_n1019 == 1)
          {
            hxc_l_tmp_conditional_result_n346 = 1;
          }
          else
          {
            hxc_l_tmp_conditional_result_n346 = 0;
          }
          int32_t hxc_l_damagePolicy = hxc_l_tmp_conditional_result_n346;
          bool hxc_l_tmp_load_result_n1021 = hxc_l_jumpQueued;
          bool hxc_l_tmp_short_circuit_result_n348 = hxc_l_tmp_load_result_n1021;
          if (!hxc_l_tmp_load_result_n1021)
          {
            int32_t hxc_l_tmp_record_field_load_result_n1022 = hxc_l_character.hxc_aquatic.hxc_medium;
            bool hxc_l_tmp_short_circuit_result_n349 = hxc_l_tmp_record_field_load_result_n1022 != 0;
            if (hxc_l_tmp_record_field_load_result_n1022 != 0)
            {
              hxc_l_tmp_short_circuit_result_n349 = hxc_l_riseHeld;
            }
            hxc_l_tmp_short_circuit_result_n348 = hxc_l_tmp_short_circuit_result_n349;
          }
          bool hxc_l_rising = hxc_l_tmp_short_circuit_result_n348;
          struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1026 = hxc_l_session;
          hxc_l_gc_roots[501] = (const void *)hxc_l_tmp_load_result_n1026;
          if (hxc_l_tmp_load_result_n1026 == NULL)
          {
            abort();
          }
          double hxc_l_tmp_load_result_n1027 = hxc_l_moveX;
          double hxc_l_tmp_load_result_n1028 = hxc_l_moveZ;
          bool hxc_l_tmp_load_result_n1029 = hxc_l_rising;
          struct hxc_caxecraft_domain_CharacterIntent hxc_l_tmp_call_result_n1031 = hxc_caxecraft_domain_Aquatics_input(hxc_l_tmp_load_result_n1027, hxc_l_tmp_load_result_n1028, hxc_l_tmp_load_result_n1029, hxc_l_descendHeld);
          int32_t hxc_l_tmp_load_result_n1032 = hxc_l_damagePolicy;
          struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_field_inventory_owner_n351 = hxc_l_inventory;
          if (hxc_record_87f21908_retain(&hxc_l_tmp_record_field_inventory_owner_n351) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_l_tmp_instance_call_argument_0_owner_n352 = (struct hxc_caxecraft_domain_GameTickInput){ .hxc_damagePolicy = hxc_l_tmp_load_result_n1032, .hxc_intent = hxc_l_tmp_call_result_n1031, .hxc_inventory = hxc_l_tmp_record_field_inventory_owner_n351, .hxc_waterUpdateBudget = 64 };
          struct hxc_caxecraft_domain_GameTickResult hxc_l_tmp_instance_call_result_n1037 = hxc_caxecraft_domain_GameSession_tick(hxc_l_tmp_load_result_n1026, hxc_l_tmp_instance_call_argument_0_owner_n352);
          hxc_l_gameTick = hxc_l_tmp_instance_call_result_n1037;
          hxc_l_character = hxc_l_gameTick.hxc_character;
          struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owner_n353 = hxc_l_gameTick.hxc_inventory;
          if (hxc_record_87f21908_retain(&hxc_l_tmp_record_assignment_replacement_owner_n353) != HXC_STATUS_OK)
          {
            abort();
          }
          struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owned_load_result_n1040 = hxc_l_tmp_record_assignment_replacement_owner_n353;
          hxc_record_87f21908_destroy(&hxc_l_inventory);
          hxc_l_inventory = hxc_l_tmp_record_assignment_replacement_owned_load_result_n1040;
          int32_t hxc_l_g_h76912ee76e02 = 0;
          hxc_l_g1_h325bd676139f = hxc_l_gameTick.hxc_itemDrops;
          if (hxc_array_ref_retain(hxc_l_g1_h325bd676139f) != HXC_STATUS_OK)
          {
            abort();
          }
          while (1)
          {
            int32_t hxc_l_tmp_load_result_n1042 = hxc_l_g_h76912ee76e02;
            int32_t hxc_l_tmp_array_length_result_n1044;
            if (hxc_array_ref_length(hxc_l_g1_h325bd676139f, &hxc_l_tmp_array_length_result_n1044) != HXC_STATUS_OK)
            {
              abort();
            }
            if (!(hxc_l_tmp_load_result_n1042 < hxc_l_tmp_array_length_result_n1044))
            {
              break;
            }
            struct hxc_array_ref *hxc_l_tmp_load_result_n1045 = hxc_l_g1_h325bd676139f;
            struct hxc_caxecraft_gameplay_ItemDropState hxc_l_tmp_array_get_result_n1047;
            if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n1045, (size_t)hxc_l_g_h76912ee76e02, &hxc_l_tmp_array_get_result_n1047) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_tmp_array_element_owner_n357 = hxc_l_tmp_array_get_result_n1047;
            hxc_l_drop_h84e0311481aa = hxc_l_tmp_array_element_owner_n357;
            if (hxc_record_aadcc2cb_retain(&hxc_l_drop_h84e0311481aa) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_g_h76912ee76e02 = hxc_i32_add_wrapping(hxc_l_g_h76912ee76e02, 1);
            struct hxc_array_ref *hxc_l_tmp_load_result_n1050 = hxc_l_itemDrops;
            struct hxc_array_ref *hxc_l_tmp_call_result_n1052 = hxc_caxecraft_gameplay_ItemDrop_withDrop(hxc_l_tmp_load_result_n1050, hxc_l_drop_h84e0311481aa);
            if (hxc_array_ref_release(hxc_l_itemDrops) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_itemDrops = hxc_l_tmp_call_result_n1052;
            hxc_record_aadcc2cb_destroy(&hxc_l_drop_h84e0311481aa);
            hxc_array_7ef113d8_element_destroy(NULL, &hxc_l_tmp_array_element_owner_n357);
          }
          struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1053 = hxc_l_session;
          hxc_l_gc_roots[502] = (const void *)hxc_l_tmp_load_result_n1053;
          if (hxc_l_tmp_load_result_n1053 == NULL)
          {
            abort();
          }
          struct hxc_array_ref *hxc_l_tmp_instance_call_result_n1055 = hxc_caxecraft_domain_GameSession_settleGifts(hxc_l_tmp_load_result_n1053, hxc_l_itemDrops);
          if (hxc_array_ref_release(hxc_l_itemDrops) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_l_itemDrops = hxc_l_tmp_instance_call_result_n1055;
          hxc_l_flow = hxc_l_gameTick.hxc_flow;
          if (hxc_optional_34701df8_retain(&hxc_l_flow) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_l_flow.hxc_has_value)
          {
            if (hxc_l_screen == hxc_caxecraft_app_AppScreen_EditorTestPlay)
            {
              struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n1060 = hxc_l_editorScreen;
              hxc_l_gc_roots[503] = (const void *)hxc_l_tmp_load_result_n1060;
              if (hxc_l_tmp_load_result_n1060 == NULL)
              {
                abort();
              }
              struct hxc_optional_caxecraft_scenario_FlowTickResult hxc_l_tmp_load_result_n1061 = hxc_l_flow;
              if (!hxc_l_tmp_load_result_n1061.hxc_has_value)
              {
                abort();
              }
              hxc_caxecraft_app_CaxecraftEditorScreen_observeFlowTrace(hxc_l_tmp_load_result_n1060, hxc_l_tmp_load_result_n1061.hxc_value.hxc_trace);
            }
            struct hxc_optional_caxecraft_scenario_FlowTickResult hxc_l_tmp_load_result_n1064 = hxc_l_flow;
            if (!hxc_l_tmp_load_result_n1064.hxc_has_value)
            {
              abort();
            }
            hxc_l_failure = hxc_l_tmp_load_result_n1064.hxc_value.hxc_failure;
            if (hxc_optional_6514a383_retain(&hxc_l_failure) != HXC_STATUS_OK)
            {
              abort();
            }
            if (hxc_l_failure.hxc_has_value)
            {
              struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_static_call_argument_0_n360 = hxc_l_levelProblems;
              struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_tmp_load_result_n1069 = hxc_l_failure;
              if (!hxc_l_tmp_load_result_n1069.hxc_has_value)
              {
                abort();
              }
              struct hxc_caxecraft_scenario_FlowFailure hxc_l_tmp_enum_payload_0_owner_n361 = hxc_l_tmp_load_result_n1069.hxc_value;
              if (hxc_record_74cb1b98_retain(&hxc_l_tmp_enum_payload_0_owner_n361) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_l_tmp_static_call_argument_1_owner_n362 = (struct hxc_caxecraft_app_LevelProblem){ .hxc_tag = hxc_caxecraft_app_LevelProblem_RulesStopped, .hxc_payload.hxc_RulesStopped.hxc_failure = hxc_l_tmp_enum_payload_0_owner_n361 };
              struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_n363 = hxc_l_tmp_static_call_argument_1_owner_n362;
              enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n1074 = hxc_l_screen;
              hxc_string hxc_l_tmp_conditional_managed_result_n364 = { 0 };
              if (hxc_l_tmp_load_result_n1074 == hxc_caxecraft_app_AppScreen_EditorTestPlay)
              {
                hxc_l_tmp_conditional_managed_result_n364 = (hxc_string){ (const uint8_t *)"editor Test Play", 16, true, NULL };
                if (hxc_string_retain(hxc_l_tmp_conditional_managed_result_n364) != HXC_STATUS_OK)
                {
                  abort();
                }
              }
              else
              {
                hxc_l_tmp_conditional_managed_result_n364 = hxc_l_levelLabel;
                if (hxc_string_retain(hxc_l_tmp_conditional_managed_result_n364) != HXC_STATUS_OK)
                {
                  abort();
                }
              }
              hxc_string hxc_l_tmp_conditional_managed_move_result_n1077 = hxc_l_tmp_conditional_managed_result_n364;
              hxc_l_tmp_static_call_argument_2_owner_n365 = hxc_l_tmp_conditional_managed_move_result_n1077;
              hxc_string hxc_l_tmp_static_call_argument_2_borrow_result_n1078 = hxc_l_tmp_static_call_argument_2_owner_n365;
              struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n1079 = hxc_l_uiCatalog;
              hxc_l_gc_roots[504] = (const void *)hxc_l_tmp_load_result_n1079;
              struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_static_call_argument_0_load_result_n1080 = hxc_l_tmp_static_call_argument_0_n360;
              hxc_caxecraft_app_CaxecraftApp_showLevelProblem(hxc_l_tmp_static_call_argument_0_load_result_n1080, hxc_l_tmp_static_call_argument_1_n363, hxc_l_tmp_static_call_argument_2_borrow_result_n1078, hxc_l_tmp_load_result_n1079);
              if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n365) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_enum_d1b7194a_destroy(&hxc_l_tmp_static_call_argument_1_owner_n362);
            }
            struct hxc_optional_caxecraft_scenario_FlowTickResult hxc_l_tmp_load_result_n1082 = hxc_l_flow;
            if (!hxc_l_tmp_load_result_n1082.hxc_has_value)
            {
              abort();
            }
            int32_t hxc_l_tmp_array_length_result_n1085;
            if (hxc_array_ref_length(hxc_l_tmp_load_result_n1082.hxc_value.hxc_diagnostics, &hxc_l_tmp_array_length_result_n1085) != HXC_STATUS_OK)
            {
              abort();
            }
            if (hxc_l_tmp_array_length_result_n1085 == 0)
            {
              int32_t hxc_l_g_h64e164991265 = 0;
              struct hxc_optional_caxecraft_scenario_FlowTickResult hxc_l_tmp_load_result_n1086 = hxc_l_flow;
              if (!hxc_l_tmp_load_result_n1086.hxc_has_value)
              {
                abort();
              }
              hxc_l_g1_h4c32a7670dd0 = hxc_l_tmp_load_result_n1086.hxc_value.hxc_presentation;
              if (hxc_array_ref_retain(hxc_l_g1_h4c32a7670dd0) != HXC_STATUS_OK)
              {
                abort();
              }
              while (1)
              {
                int32_t hxc_l_tmp_load_result_n1089 = hxc_l_g_h64e164991265;
                int32_t hxc_l_tmp_array_length_result_n1091;
                if (hxc_array_ref_length(hxc_l_g1_h4c32a7670dd0, &hxc_l_tmp_array_length_result_n1091) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (!(hxc_l_tmp_load_result_n1089 < hxc_l_tmp_array_length_result_n1091))
                {
                  break;
                }
                struct hxc_array_ref *hxc_l_tmp_load_result_n1092 = hxc_l_g1_h4c32a7670dd0;
                struct hxc_caxecraft_scenario_FlowPresentationEvent hxc_l_tmp_array_get_result_n1094;
                if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n1092, (size_t)hxc_l_g_h64e164991265, &hxc_l_tmp_array_get_result_n1094) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_l_tmp_array_element_owner_n369 = hxc_l_tmp_array_get_result_n1094;
                hxc_l_event_h68176c1a61b1 = hxc_l_tmp_array_element_owner_n369;
                if (hxc_enum_147eda7c_retain(&hxc_l_event_h68176c1a61b1) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_l_g_h64e164991265 = hxc_i32_add_wrapping(hxc_l_g_h64e164991265, 1);
                switch (hxc_l_event_h68176c1a61b1.hxc_tag) {
                  case hxc_caxecraft_scenario_FlowPresentationEvent_DialogueRequested:
                    {
                      if (hxc_l_event_h68176c1a61b1.hxc_tag != hxc_caxecraft_scenario_FlowPresentationEvent_DialogueRequested)
                      {
                        abort();
                      }
                      hxc_string hxc_l_tmp_enum_payload_project_n1099 = hxc_l_event_h68176c1a61b1.hxc_payload.hxc_DialogueRequested.hxc_id;
                      hxc_l_id_h49a9ae1e9150 = hxc_l_tmp_enum_payload_project_n1099;
                      if (hxc_string_retain(hxc_l_id_h49a9ae1e9150) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_string hxc_l_tmp_string_assignment_replacement_owner_n371 = hxc_l_id_h49a9ae1e9150;
                      if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n371) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n1101 = hxc_l_tmp_string_assignment_replacement_owner_n371;
                      if (hxc_string_release(&hxc_l_activeDialogue) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_l_activeDialogue = hxc_l_tmp_string_assignment_replacement_owned_load_result_n1101;
                      struct hxc_caxecraft_app_ConversationState hxc_l_tmp_call_result_n1102 = hxc_caxecraft_app_ConversationFlow_beginConversation();
                      hxc_l_conversation = (struct hxc_optional_caxecraft_app_ConversationState){ .hxc_has_value = true, .hxc_value = hxc_l_tmp_call_result_n1102 };
                      if (hxc_string_release(&hxc_l_id_h49a9ae1e9150) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      break;
                    }
                  case hxc_caxecraft_scenario_FlowPresentationEvent_JournalAdded:
                    {
                      if (hxc_l_event_h68176c1a61b1.hxc_tag != hxc_caxecraft_scenario_FlowPresentationEvent_JournalAdded)
                      {
                        abort();
                      }
                      hxc_string hxc_l_tmp_enum_payload_project_n1105 = hxc_l_event_h68176c1a61b1.hxc_payload.hxc_JournalAdded.hxc_id;
                      hxc_l_id_h30721dedc37f = hxc_l_tmp_enum_payload_project_n1105;
                      if (hxc_string_retain(hxc_l_id_h30721dedc37f) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_string hxc_l_tmp_string_assignment_replacement_owner_n373 = hxc_l_id_h30721dedc37f;
                      if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n373) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n1107 = hxc_l_tmp_string_assignment_replacement_owner_n373;
                      if (hxc_string_release(&hxc_l_latestJournalId) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_l_latestJournalId = hxc_l_tmp_string_assignment_replacement_owned_load_result_n1107;
                      if (hxc_string_release(&hxc_l_id_h30721dedc37f) != HXC_STATUS_OK)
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
                hxc_enum_147eda7c_destroy(&hxc_l_event_h68176c1a61b1);
                hxc_array_ce94fc36_element_destroy(NULL, &hxc_l_tmp_array_element_owner_n369);
              }
              struct hxc_optional_caxecraft_scenario_FlowTickResult hxc_l_tmp_load_result_n1108 = hxc_l_flow;
              if (!hxc_l_tmp_load_result_n1108.hxc_has_value)
              {
                abort();
              }
              hxc_string hxc_l_tmp_string_assignment_replacement_owner_n374 = hxc_l_tmp_load_result_n1108.hxc_value.hxc_activeObjective;
              if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n374) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n1111 = hxc_l_tmp_string_assignment_replacement_owner_n374;
              if (hxc_string_release(&hxc_l_currentObjectiveId) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_l_currentObjectiveId = hxc_l_tmp_string_assignment_replacement_owned_load_result_n1111;
              if (hxc_array_ref_release(hxc_l_g1_h4c32a7670dd0) != HXC_STATUS_OK)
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
          bool hxc_l_tmp_string_null_equality_result_n376 = hxc_l_exit.data != NULL;
          if (hxc_l_tmp_string_null_equality_result_n376)
          {
            if (hxc_l_screen == hxc_caxecraft_app_AppScreen_EditorTestPlay)
            {
              struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n1117 = hxc_l_levelProblems;
              hxc_string hxc_l_tmp_enum_payload_0_owner_n377 = hxc_l_exit;
              if (hxc_string_retain(hxc_l_tmp_enum_payload_0_owner_n377) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_l_tmp_static_call_argument_1_owner_n378 = (struct hxc_caxecraft_app_LevelProblem){ .hxc_tag = hxc_caxecraft_app_LevelProblem_ExitInTestPlay, .hxc_payload.hxc_ExitInTestPlay.hxc_exit = hxc_l_tmp_enum_payload_0_owner_n377 };
              struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_borrow_result_n1121 = hxc_l_tmp_static_call_argument_1_owner_n378;
              hxc_l_gc_roots[505] = (const void *)hxc_l_uiCatalog;
              hxc_caxecraft_app_CaxecraftApp_showLevelProblem(hxc_l_tmp_load_result_n1117, hxc_l_tmp_static_call_argument_1_borrow_result_n1121, (hxc_string){ (const uint8_t *)"editor Test Play", 16, true, NULL }, hxc_l_uiCatalog);
              hxc_enum_d1b7194a_destroy(&hxc_l_tmp_static_call_argument_1_owner_n378);
            }
            else
            {
              int32_t hxc_l_tmp_load_result_n1123 = hxc_l_selectedMode;
              bool hxc_l_tmp_short_circuit_result_n379 = hxc_l_tmp_load_result_n1123 != 1;
              if (!(hxc_l_tmp_load_result_n1123 != 1))
              {
                bool hxc_l_tmp_call_result_n1125 = hxc_caxecraft_app_AppScreen_acceptsCampaignExit(hxc_l_screen);
                hxc_l_tmp_short_circuit_result_n379 = !hxc_l_tmp_call_result_n1125;
              }
              if (hxc_l_tmp_short_circuit_result_n379)
              {
                hxc_string hxc_l_tmp_string_concat_result_n1128 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                if (hxc_string_concat_ref((hxc_string){ (const uint8_t *)"caxecraft: ignored campaign exit outside active Adventure play: ", 64, true, NULL }, hxc_l_exit, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n1128) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_l_tmp_sys_println_string_argument_owner_n380 = hxc_l_tmp_string_concat_result_n1128;
                if (hxc_io_println(hxc_l_tmp_sys_println_string_argument_owner_n380) != HXC_STATUS_OK)
                {
                  if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n380) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  if (hxc_string_release(&hxc_l_exit) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_optional_34701df8_destroy(&hxc_l_flow);
                  if (hxc_array_ref_release(hxc_l_g1_h325bd676139f) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_record_e2727b0d_destroy(&hxc_l_gameTick);
                  hxc_record_07303bf4_destroy(&hxc_l_tmp_instance_call_argument_0_owner_n352);
                  hxc_enum_59188943_destroy(&hxc_l_editorActionForFrame);
                  hxc_record_42998d73_destroy(&hxc_l_initialView);
                  hxc_optional_ec65b701_destroy(&hxc_l_tmp_object_storage_n147.hxc_shown);
                  hxc_record_42998d73_destroy(&hxc_l_initialPresentation);
                  hxc_record_5a608f2c_destroy(&hxc_l_presentStart);
                  hxc_record_42998d73_destroy(&hxc_l_tmp_static_call_argument_0_owner_n111);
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
                  hxc_enum_2c0e695d_destroy(&hxc_l_tmp_static_call_argument_0_owner_n102);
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
                  if (hxc_array_ref_release(hxc_l_tmp_object_storage_n92.hxc_stateStartTicks) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  if (hxc_array_ref_release(hxc_l_tmp_object_storage_n92.hxc_stateIds) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  if (hxc_array_ref_release(hxc_l_tmp_object_storage_n92.hxc_objectIds) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_record_f6127605_destroy(&hxc_l_receipt);
                  if (hxc_string_release(&hxc_l_levelLabel) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_enum_4b68fff2_destroy(&hxc_l_g_hccea2de18028);
                  if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_optional_0b09f110_destroy(&hxc_l_activeEditorTestPlay);
                  hxc_enum_11853fd1_destroy(&hxc_l_g_h1d08383de4f8);
                  hxc_record_f6127605_destroy(&hxc_l_tmp_record_field_logicalPath_receiver_owner_n23);
                  hxc_enum_777c0102_destroy(&hxc_l_g_h6904c3060e30);
                  hxc_record_8aab5967_destroy(&hxc_l_tmp_managed_flow_owner_n17);
                  hxc_enum_d4806d01_destroy(&hxc_l_g_h1d9290112915);
                  hxc_enum_fcb4401b_destroy(&hxc_l_g_h14daa0fd57c5);
                  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  abort();
                }
                if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n380) != HXC_STATUS_OK)
                {
                  abort();
                }
              }
              else
              {
                struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n1130 = hxc_l_campaign;
                hxc_l_gc_roots[506] = (const void *)hxc_l_tmp_load_result_n1130;
                struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n1131 = hxc_l_campaignLevel;
                hxc_l_gc_roots[507] = (const void *)hxc_l_tmp_load_result_n1131;
                struct hxc_caxecraft_app_CampaignExitResolution hxc_l_tmp_call_result_n1133 = hxc_caxecraft_app_LevelProblem_resolveCampaignExit(hxc_l_tmp_load_result_n1130, hxc_l_tmp_load_result_n1131, hxc_l_exit);
                hxc_l_gc_roots[508] = hxc_l_tmp_call_result_n1133.hxc_tag == hxc_caxecraft_app_CampaignExitResolution_ExitLeadsTo ? (const void *)hxc_l_tmp_call_result_n1133.hxc_payload.hxc_ExitLeadsTo.hxc_transition : NULL;
                hxc_l_gc_roots[509] = hxc_l_tmp_call_result_n1133.hxc_tag == hxc_caxecraft_app_CampaignExitResolution_ExitLeadsTo ? (const void *)hxc_l_tmp_call_result_n1133.hxc_payload.hxc_ExitLeadsTo.hxc_level : NULL;
                hxc_l_g_he2a5f54a9ef2 = hxc_l_tmp_call_result_n1133;
                hxc_l_gc_roots[510] = hxc_l_g_he2a5f54a9ef2.hxc_tag == hxc_caxecraft_app_CampaignExitResolution_ExitLeadsTo ? (const void *)hxc_l_g_he2a5f54a9ef2.hxc_payload.hxc_ExitLeadsTo.hxc_transition : NULL;
                hxc_l_gc_roots[511] = hxc_l_g_he2a5f54a9ef2.hxc_tag == hxc_caxecraft_app_CampaignExitResolution_ExitLeadsTo ? (const void *)hxc_l_g_he2a5f54a9ef2.hxc_payload.hxc_ExitLeadsTo.hxc_level : NULL;
                switch (hxc_l_g_he2a5f54a9ef2.hxc_tag) {
                  case hxc_caxecraft_app_CampaignExitResolution_ExitLeadsTo:
                    {
                      hxc_l_gc_roots[512] = hxc_l_g_he2a5f54a9ef2.hxc_tag == hxc_caxecraft_app_CampaignExitResolution_ExitLeadsTo ? (const void *)hxc_l_g_he2a5f54a9ef2.hxc_payload.hxc_ExitLeadsTo.hxc_transition : NULL;
                      hxc_l_gc_roots[513] = hxc_l_g_he2a5f54a9ef2.hxc_tag == hxc_caxecraft_app_CampaignExitResolution_ExitLeadsTo ? (const void *)hxc_l_g_he2a5f54a9ef2.hxc_payload.hxc_ExitLeadsTo.hxc_level : NULL;
                      if (hxc_l_g_he2a5f54a9ef2.hxc_tag != hxc_caxecraft_app_CampaignExitResolution_ExitLeadsTo)
                      {
                        abort();
                      }
                      struct hxc_caxecraft_content_CampaignTransition *hxc_l_tmp_enum_payload_project_n1136 = hxc_l_g_he2a5f54a9ef2.hxc_payload.hxc_ExitLeadsTo.hxc_transition;
                      hxc_l_gc_roots[514] = (const void *)hxc_l_tmp_enum_payload_project_n1136;
                      struct hxc_caxecraft_content_CampaignTransition *hxc_l_transition_h156f74a292c5 = hxc_l_tmp_enum_payload_project_n1136;
                      hxc_l_gc_roots[515] = hxc_l_g_he2a5f54a9ef2.hxc_tag == hxc_caxecraft_app_CampaignExitResolution_ExitLeadsTo ? (const void *)hxc_l_g_he2a5f54a9ef2.hxc_payload.hxc_ExitLeadsTo.hxc_transition : NULL;
                      hxc_l_gc_roots[516] = hxc_l_g_he2a5f54a9ef2.hxc_tag == hxc_caxecraft_app_CampaignExitResolution_ExitLeadsTo ? (const void *)hxc_l_g_he2a5f54a9ef2.hxc_payload.hxc_ExitLeadsTo.hxc_level : NULL;
                      if (hxc_l_g_he2a5f54a9ef2.hxc_tag != hxc_caxecraft_app_CampaignExitResolution_ExitLeadsTo)
                      {
                        abort();
                      }
                      struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_enum_payload_project_n1138 = hxc_l_g_he2a5f54a9ef2.hxc_payload.hxc_ExitLeadsTo.hxc_level;
                      hxc_l_gc_roots[517] = (const void *)hxc_l_tmp_enum_payload_project_n1138;
                      struct hxc_caxecraft_content_CampaignLevel *hxc_l_nextLevel = hxc_l_tmp_enum_payload_project_n1138;
                      hxc_l_gc_roots[518] = (const void *)hxc_l_preparedPortal;
                      struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_portal_hcf82b786ff4c = hxc_l_preparedPortal;
                      struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_tmp_load_result_n1140 = hxc_l_portal_hcf82b786ff4c;
                      hxc_l_gc_roots[519] = (const void *)hxc_l_tmp_load_result_n1140;
                      hxc_l_gc_roots[520] = (const void *)NULL;
                      bool hxc_l_tmp_short_circuit_result_n385 = hxc_l_tmp_load_result_n1140 != NULL;
                      if (hxc_l_tmp_load_result_n1140 != NULL)
                      {
                        hxc_l_gc_roots[525] = (const void *)hxc_l_portal_hcf82b786ff4c;
                        struct hxc_caxecraft_content_CampaignTransition *hxc_l_tmp_class_field_load_result_n1142 = (*hxc_l_portal_hcf82b786ff4c).hxc_transitionValue;
                        hxc_l_gc_roots[526] = (const void *)hxc_l_tmp_class_field_load_result_n1142;
                        if (hxc_l_tmp_class_field_load_result_n1142 == NULL)
                        {
                          abort();
                        }
                        hxc_string hxc_l_tmp_class_field_load_result_n1143 = (*hxc_l_tmp_class_field_load_result_n1142).hxc_exit;
                        struct hxc_caxecraft_content_CampaignTransition *hxc_l_tmp_load_result_n1144 = hxc_l_transition_h156f74a292c5;
                        hxc_l_gc_roots[527] = (const void *)hxc_l_tmp_load_result_n1144;
                        if (hxc_l_tmp_load_result_n1144 == NULL)
                        {
                          abort();
                        }
                        hxc_string hxc_l_tmp_class_field_load_result_n1145 = (*hxc_l_tmp_load_result_n1144).hxc_exit;
                        bool hxc_l_tmp_string_equality_result_n386 = hxc_l_tmp_class_field_load_result_n1143.data == NULL || hxc_l_tmp_class_field_load_result_n1145.data == NULL ? hxc_l_tmp_class_field_load_result_n1143.data == hxc_l_tmp_class_field_load_result_n1145.data : hxc_l_tmp_class_field_load_result_n1143.byte_length == hxc_l_tmp_class_field_load_result_n1145.byte_length && (hxc_l_tmp_class_field_load_result_n1143.byte_length == 0 || memcmp(hxc_l_tmp_class_field_load_result_n1143.data, hxc_l_tmp_class_field_load_result_n1145.data, hxc_l_tmp_class_field_load_result_n1143.byte_length) == 0);
                        bool hxc_l_tmp_string_equality_result_result_n1147 = hxc_l_tmp_string_equality_result_n386;
                        bool hxc_l_tmp_short_circuit_result_n387 = hxc_l_tmp_string_equality_result_result_n1147;
                        if (hxc_l_tmp_string_equality_result_result_n1147)
                        {
                          hxc_l_gc_roots[528] = (const void *)hxc_l_portal_hcf82b786ff4c;
                          struct hxc_caxecraft_content_CampaignTransition *hxc_l_tmp_class_field_load_result_n1149 = (*hxc_l_portal_hcf82b786ff4c).hxc_transitionValue;
                          hxc_l_gc_roots[529] = (const void *)hxc_l_tmp_class_field_load_result_n1149;
                          if (hxc_l_tmp_class_field_load_result_n1149 == NULL)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_class_field_load_result_n1150 = (*hxc_l_tmp_class_field_load_result_n1149).hxc_sourceLevel;
                          struct hxc_caxecraft_content_CampaignTransition *hxc_l_tmp_load_result_n1151 = hxc_l_transition_h156f74a292c5;
                          hxc_l_gc_roots[530] = (const void *)hxc_l_tmp_load_result_n1151;
                          if (hxc_l_tmp_load_result_n1151 == NULL)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_class_field_load_result_n1152 = (*hxc_l_tmp_load_result_n1151).hxc_sourceLevel;
                          bool hxc_l_tmp_string_equality_result_n388 = hxc_l_tmp_class_field_load_result_n1150.data == NULL || hxc_l_tmp_class_field_load_result_n1152.data == NULL ? hxc_l_tmp_class_field_load_result_n1150.data == hxc_l_tmp_class_field_load_result_n1152.data : hxc_l_tmp_class_field_load_result_n1150.byte_length == hxc_l_tmp_class_field_load_result_n1152.byte_length && (hxc_l_tmp_class_field_load_result_n1150.byte_length == 0 || memcmp(hxc_l_tmp_class_field_load_result_n1150.data, hxc_l_tmp_class_field_load_result_n1152.data, hxc_l_tmp_class_field_load_result_n1150.byte_length) == 0);
                          hxc_l_tmp_short_circuit_result_n387 = hxc_l_tmp_string_equality_result_n388;
                        }
                        bool hxc_l_tmp_short_circuit_load_result_n1155 = hxc_l_tmp_short_circuit_result_n387;
                        bool hxc_l_tmp_short_circuit_result_n389 = hxc_l_tmp_short_circuit_load_result_n1155;
                        if (hxc_l_tmp_short_circuit_load_result_n1155)
                        {
                          hxc_l_gc_roots[531] = (const void *)hxc_l_portal_hcf82b786ff4c;
                          struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_class_field_load_result_n1157 = (*hxc_l_portal_hcf82b786ff4c).hxc_destinationValue;
                          hxc_l_gc_roots[532] = (const void *)hxc_l_tmp_class_field_load_result_n1157;
                          if (hxc_l_tmp_class_field_load_result_n1157 == NULL)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_class_field_load_result_n1158 = (*hxc_l_tmp_class_field_load_result_n1157).hxc_id;
                          struct hxc_caxecraft_content_CampaignTransition *hxc_l_tmp_load_result_n1159 = hxc_l_transition_h156f74a292c5;
                          hxc_l_gc_roots[533] = (const void *)hxc_l_tmp_load_result_n1159;
                          if (hxc_l_tmp_load_result_n1159 == NULL)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_class_field_load_result_n1160 = (*hxc_l_tmp_load_result_n1159).hxc_destinationLevel;
                          bool hxc_l_tmp_string_equality_result_n390 = hxc_l_tmp_class_field_load_result_n1158.data == NULL || hxc_l_tmp_class_field_load_result_n1160.data == NULL ? hxc_l_tmp_class_field_load_result_n1158.data == hxc_l_tmp_class_field_load_result_n1160.data : hxc_l_tmp_class_field_load_result_n1158.byte_length == hxc_l_tmp_class_field_load_result_n1160.byte_length && (hxc_l_tmp_class_field_load_result_n1158.byte_length == 0 || memcmp(hxc_l_tmp_class_field_load_result_n1158.data, hxc_l_tmp_class_field_load_result_n1160.data, hxc_l_tmp_class_field_load_result_n1158.byte_length) == 0);
                          hxc_l_tmp_short_circuit_result_n389 = hxc_l_tmp_string_equality_result_n390;
                        }
                        hxc_l_tmp_short_circuit_result_n385 = hxc_l_tmp_short_circuit_result_n389;
                      }
                      if (hxc_l_tmp_short_circuit_result_n385)
                      {
                        hxc_l_gc_roots[534] = (const void *)hxc_l_portal_hcf82b786ff4c;
                        hxc_l_pendingCampaignPortal = hxc_l_portal_hcf82b786ff4c;
                        hxc_l_gc_roots[535] = (const void *)NULL;
                        hxc_l_preparedPortal = NULL;
                      }
                      else
                      {
                        hxc_l_gc_roots[536] = (const void *)hxc_l_nextLevel;
                        hxc_l_pendingCampaignLevel = hxc_l_nextLevel;
                        struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n1167 = hxc_l_nextLevel;
                        hxc_l_gc_roots[537] = (const void *)hxc_l_tmp_load_result_n1167;
                        if (hxc_l_tmp_load_result_n1167 == NULL)
                        {
                          abort();
                        }
                        hxc_string hxc_l_tmp_class_field_load_result_n1168 = (*hxc_l_tmp_load_result_n1167).hxc_id;
                        hxc_string hxc_l_tmp_string_assignment_replacement_owner_n391 = hxc_l_tmp_class_field_load_result_n1168;
                        if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n391) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n1169 = hxc_l_tmp_string_assignment_replacement_owner_n391;
                        if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        hxc_l_pendingCampaignLabel = hxc_l_tmp_string_assignment_replacement_owned_load_result_n1169;
                        hxc_l_loadingFramePresented = false;
                        enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n1171 = hxc_caxecraft_app_AppScreen_beginLoading(hxc_l_screen);
                        hxc_l_screen = hxc_l_tmp_call_result_n1171;
                        EnableCursor();
                      }
                      hxc_l_accumulator = 0.0;
                      hxc_l_jumpQueued = false;
                      break;
                    }
                  case hxc_caxecraft_app_CampaignExitResolution_ExitUnavailable:
                    {
                      hxc_l_gc_roots[521] = hxc_l_g_he2a5f54a9ef2.hxc_tag == hxc_caxecraft_app_CampaignExitResolution_ExitLeadsTo ? (const void *)hxc_l_g_he2a5f54a9ef2.hxc_payload.hxc_ExitLeadsTo.hxc_transition : NULL;
                      hxc_l_gc_roots[522] = hxc_l_g_he2a5f54a9ef2.hxc_tag == hxc_caxecraft_app_CampaignExitResolution_ExitLeadsTo ? (const void *)hxc_l_g_he2a5f54a9ef2.hxc_payload.hxc_ExitLeadsTo.hxc_level : NULL;
                      if (hxc_l_g_he2a5f54a9ef2.hxc_tag != hxc_caxecraft_app_CampaignExitResolution_ExitUnavailable)
                      {
                        abort();
                      }
                      hxc_string hxc_l_tmp_enum_payload_project_n1173 = hxc_l_g_he2a5f54a9ef2.hxc_payload.hxc_ExitUnavailable.hxc_detail;
                      hxc_l_detail = hxc_l_tmp_enum_payload_project_n1173;
                      if (hxc_string_retain(hxc_l_detail) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1174 = hxc_l_session;
                      hxc_l_gc_roots[523] = (const void *)hxc_l_tmp_load_result_n1174;
                      if (hxc_l_tmp_load_result_n1174 == NULL)
                      {
                        abort();
                      }
                      hxc_caxecraft_domain_GameSession_keepExitOpen(hxc_l_tmp_load_result_n1174);
                      struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n1175 = hxc_l_levelProblems;
                      hxc_string hxc_l_tmp_enum_payload_0_owner_n393 = hxc_l_detail;
                      if (hxc_string_retain(hxc_l_tmp_enum_payload_0_owner_n393) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_l_tmp_static_call_argument_1_owner_n394 = (struct hxc_caxecraft_app_LevelProblem){ .hxc_tag = hxc_caxecraft_app_LevelProblem_NextLevelUnavailable, .hxc_payload.hxc_NextLevelUnavailable.hxc_detail = hxc_l_tmp_enum_payload_0_owner_n393 };
                      struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_borrow_result_n1179 = hxc_l_tmp_static_call_argument_1_owner_n394;
                      hxc_string hxc_l_tmp_load_result_n1180 = hxc_l_levelLabel;
                      hxc_l_gc_roots[524] = (const void *)hxc_l_uiCatalog;
                      hxc_caxecraft_app_CaxecraftApp_showLevelProblem(hxc_l_tmp_load_result_n1175, hxc_l_tmp_static_call_argument_1_borrow_result_n1179, hxc_l_tmp_load_result_n1180, hxc_l_uiCatalog);
                      hxc_enum_d1b7194a_destroy(&hxc_l_tmp_static_call_argument_1_owner_n394);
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
                hxc_enum_177414fb_destroy(&hxc_l_g_he2a5f54a9ef2);
              }
            }
          }
          if (hxc_l_gameTick.hxc_committed)
          {
            struct hxc_caxecraft_app_MotionHistory hxc_l_tmp_load_result_n1183 = hxc_l_motionHistory;
            struct hxc_caxecraft_app_MotionHistory hxc_l_tmp_call_result_n1185 = hxc_caxecraft_app_MotionInterpolation_advance(hxc_l_tmp_load_result_n1183, hxc_l_character.hxc_body);
            hxc_l_motionHistory = hxc_l_tmp_call_result_n1185;
          }
          hxc_l_cameraWaterBlend = hxc_l_gameTick.hxc_immersion.hxc_cameraBlend;
          if (!hxc_l_gameTick.hxc_committed)
          {
            hxc_l_quit = true;
          }
          if (hxc_l_character.hxc_vitals.hxc_health > 0)
          {
            int32_t hxc_l_pickupIndex = 0;
            while (1)
            {
              int32_t hxc_l_tmp_load_result_n1189 = hxc_l_pickupIndex;
              struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1190 = hxc_l_levelView_h16c29e5b8478;
              hxc_l_gc_roots[538] = (const void *)hxc_l_tmp_load_result_n1190;
              if (hxc_l_tmp_load_result_n1190 == NULL)
              {
                abort();
              }
              struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n1191 = (*hxc_l_tmp_load_result_n1190).hxc_items;
              int32_t hxc_l_tmp_array_length_result_n1192;
              if (hxc_array_ref_length(hxc_l_tmp_class_field_load_result_n1191, &hxc_l_tmp_array_length_result_n1192) != HXC_STATUS_OK)
              {
                abort();
              }
              if (!(hxc_l_tmp_load_result_n1189 < hxc_l_tmp_array_length_result_n1192))
              {
                break;
              }
              struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1193 = hxc_l_levelView_h16c29e5b8478;
              hxc_l_gc_roots[539] = (const void *)hxc_l_tmp_load_result_n1193;
              if (hxc_l_tmp_load_result_n1193 == NULL)
              {
                abort();
              }
              struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n1194 = (*hxc_l_tmp_load_result_n1193).hxc_items;
              struct hxc_caxecraft_app_LoadedWorldItem hxc_l_tmp_array_get_result_n1196;
              if (hxc_array_ref_get_copy(hxc_l_tmp_class_field_load_result_n1194, (size_t)hxc_l_pickupIndex, &hxc_l_tmp_array_get_result_n1196) != HXC_STATUS_OK)
              {
                abort();
              }
              struct hxc_caxecraft_app_LoadedWorldItem hxc_l_loadedItem = hxc_l_tmp_array_get_result_n1196;
              struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1197 = hxc_l_session;
              hxc_l_gc_roots[540] = (const void *)hxc_l_tmp_load_result_n1197;
              if (hxc_l_tmp_load_result_n1197 == NULL)
              {
                abort();
              }
              bool hxc_l_tmp_instance_call_result_n1199 = hxc_caxecraft_domain_GameSession_authoredItemIsActive(hxc_l_tmp_load_result_n1197, hxc_l_pickupIndex);
              bool hxc_l_tmp_short_circuit_result_n397 = hxc_l_tmp_instance_call_result_n1199;
              if (hxc_l_tmp_instance_call_result_n1199)
              {
                double hxc_l_tmp_record_field_load_result_n1200 = hxc_l_character.hxc_body.hxc_x;
                double hxc_l_tmp_record_field_load_result_n1201 = hxc_l_character.hxc_body.hxc_y;
                double hxc_l_tmp_record_field_load_result_n1202 = hxc_l_character.hxc_body.hxc_z;
                int32_t hxc_l_tmp_record_field_load_result_n1203 = hxc_l_loadedItem.hxc_xMilli;
                int32_t hxc_l_tmp_record_field_load_result_n1204 = hxc_l_loadedItem.hxc_yMilli;
                bool hxc_l_tmp_call_result_n1206 = hxc_caxecraft_gameplay_WorldItemPickup_isInRange(hxc_l_tmp_record_field_load_result_n1200, hxc_l_tmp_record_field_load_result_n1201, hxc_l_tmp_record_field_load_result_n1202, hxc_l_tmp_record_field_load_result_n1203, hxc_l_tmp_record_field_load_result_n1204, hxc_l_loadedItem.hxc_zMilli);
                hxc_l_tmp_short_circuit_result_n397 = hxc_l_tmp_call_result_n1206;
              }
              if (hxc_l_tmp_short_circuit_result_n397)
              {
                int32_t hxc_l_itemCode = hxc_l_loadedItem.hxc_storageCode;
                struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n1209 = hxc_l_contentRegistry;
                hxc_l_gc_roots[541] = (const void *)hxc_l_tmp_load_result_n1209;
                if (hxc_l_tmp_load_result_n1209 == NULL)
                {
                  abort();
                }
                struct hxc_optional_caxecraft_domain_AquaticEquipment hxc_l_tmp_instance_call_result_n1211 = hxc_caxecraft_content_RuntimeContentRegistry_itemAquaticEquipment(hxc_l_tmp_load_result_n1209, hxc_l_itemCode);
                hxc_l_equipment = hxc_l_tmp_instance_call_result_n1211;
                struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n1212 = hxc_l_contentRegistry;
                hxc_l_gc_roots[542] = (const void *)hxc_l_tmp_load_result_n1212;
                enum hxc_caxecraft_gameplay_ItemUse hxc_l_tmp_instance_call_result_n1214 = hxc_caxecraft_content_RuntimeContentRegistry_itemUseProfile(hxc_l_tmp_load_result_n1212, hxc_l_itemCode);
                bool hxc_l_tmp_short_circuit_result_n400 = hxc_l_tmp_instance_call_result_n1214 == hxc_caxecraft_gameplay_ItemUse_EquipAquatic;
                if (hxc_l_tmp_instance_call_result_n1214 == hxc_caxecraft_gameplay_ItemUse_EquipAquatic)
                {
                  hxc_l_tmp_short_circuit_result_n400 = hxc_l_equipment.hxc_has_value;
                }
                if (hxc_l_tmp_short_circuit_result_n400)
                {
                  struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1218 = hxc_l_session;
                  hxc_l_gc_roots[543] = (const void *)hxc_l_tmp_load_result_n1218;
                  if (hxc_l_tmp_load_result_n1218 == NULL)
                  {
                    abort();
                  }
                  int32_t hxc_l_tmp_load_result_n1219 = hxc_l_pickupIndex;
                  struct hxc_optional_caxecraft_domain_AquaticEquipment hxc_l_tmp_load_result_n1220 = hxc_l_equipment;
                  if (!hxc_l_tmp_load_result_n1220.hxc_has_value)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_domain_AuthoredAquaticEquipmentResult hxc_l_tmp_instance_call_result_n1222 = hxc_caxecraft_domain_GameSession_collectAuthoredAquaticEquipment(hxc_l_tmp_load_result_n1218, hxc_l_tmp_load_result_n1219, hxc_l_tmp_load_result_n1220.hxc_value);
                  struct hxc_caxecraft_domain_AuthoredAquaticEquipmentResult hxc_l_pickup_h5e53839216d2 = hxc_l_tmp_instance_call_result_n1222;
                  hxc_l_character = hxc_l_pickup_h5e53839216d2.hxc_character;
                  if (!hxc_l_pickup_h5e53839216d2.hxc_resolved)
                  {
                    struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n1225 = hxc_l_levelProblems;
                    hxc_l_tmp_static_call_argument_1_owner_n402 = (struct hxc_caxecraft_app_LevelProblem){ .hxc_tag = hxc_caxecraft_app_LevelProblem_RulesBusy };
                    struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_borrow_result_n1227 = hxc_l_tmp_static_call_argument_1_owner_n402;
                    hxc_string hxc_l_tmp_load_result_n1228 = hxc_l_levelLabel;
                    hxc_l_gc_roots[545] = (const void *)hxc_l_uiCatalog;
                    hxc_caxecraft_app_CaxecraftApp_showLevelProblem(hxc_l_tmp_load_result_n1225, hxc_l_tmp_static_call_argument_1_borrow_result_n1227, hxc_l_tmp_load_result_n1228, hxc_l_uiCatalog);
                    hxc_enum_d1b7194a_destroy(&hxc_l_tmp_static_call_argument_1_owner_n402);
                  }
                  else
                  {
                    if (hxc_l_pickup_h5e53839216d2.hxc_collected)
                    {
                      hxc_l_aquaticEquipmentFrames = 120;
                    }
                  }
                }
                else
                {
                  struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n1231 = hxc_l_contentRegistry;
                  hxc_l_gc_roots[544] = (const void *)hxc_l_tmp_load_result_n1231;
                  if (hxc_l_tmp_load_result_n1231 == NULL)
                  {
                    abort();
                  }
                  struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_tmp_instance_call_result_n1233 = hxc_caxecraft_content_RuntimeContentRegistry_itemDefinitionAt(hxc_l_tmp_load_result_n1231, hxc_l_itemCode);
                  hxc_l_pickedItem = hxc_l_tmp_instance_call_result_n1233;
                  if (hxc_l_pickedItem.hxc_has_value)
                  {
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1235 = hxc_l_session;
                    hxc_l_gc_roots[546] = (const void *)hxc_l_tmp_load_result_n1235;
                    if (hxc_l_tmp_load_result_n1235 == NULL)
                    {
                      abort();
                    }
                    int32_t hxc_l_tmp_load_result_n1236 = hxc_l_pickupIndex;
                    struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_load_result_n1237 = hxc_l_inventory;
                    struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_tmp_load_result_n1238 = hxc_l_pickedItem;
                    if (!hxc_l_tmp_load_result_n1238.hxc_has_value)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_domain_AuthoredInventoryItemResult hxc_l_tmp_instance_call_result_n1241 = hxc_caxecraft_domain_GameSession_collectAuthoredInventoryItem(hxc_l_tmp_load_result_n1235, hxc_l_tmp_load_result_n1236, hxc_l_tmp_load_result_n1237, hxc_l_tmp_load_result_n1238.hxc_value, hxc_l_loadedItem.hxc_quantity);
                    hxc_l_pickup_hd4afb886232f = hxc_l_tmp_instance_call_result_n1241;
                    struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owner_n405 = hxc_l_pickup_hd4afb886232f.hxc_inventory;
                    if (hxc_record_87f21908_retain(&hxc_l_tmp_record_assignment_replacement_owner_n405) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owned_load_result_n1243 = hxc_l_tmp_record_assignment_replacement_owner_n405;
                    hxc_record_87f21908_destroy(&hxc_l_inventory);
                    hxc_l_inventory = hxc_l_tmp_record_assignment_replacement_owned_load_result_n1243;
                    if (!hxc_l_pickup_hd4afb886232f.hxc_resolved)
                    {
                      struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n1245 = hxc_l_levelProblems;
                      hxc_l_tmp_static_call_argument_1_owner_n406 = (struct hxc_caxecraft_app_LevelProblem){ .hxc_tag = hxc_caxecraft_app_LevelProblem_RulesBusy };
                      struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_borrow_result_n1247 = hxc_l_tmp_static_call_argument_1_owner_n406;
                      hxc_string hxc_l_tmp_load_result_n1248 = hxc_l_levelLabel;
                      hxc_l_gc_roots[547] = (const void *)hxc_l_uiCatalog;
                      hxc_caxecraft_app_CaxecraftApp_showLevelProblem(hxc_l_tmp_load_result_n1245, hxc_l_tmp_static_call_argument_1_borrow_result_n1247, hxc_l_tmp_load_result_n1248, hxc_l_uiCatalog);
                      hxc_enum_d1b7194a_destroy(&hxc_l_tmp_static_call_argument_1_owner_n406);
                    }
                    hxc_record_e37a1cb5_destroy(&hxc_l_pickup_hd4afb886232f);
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
              struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1253 = hxc_l_session;
              hxc_l_gc_roots[548] = (const void *)hxc_l_tmp_load_result_n1253;
              if (hxc_l_tmp_load_result_n1253 == NULL)
              {
                abort();
              }
              int32_t hxc_l_tmp_record_field_load_result_n1254 = hxc_l_gameTick.hxc_tickIndex;
              struct hxc_caxecraft_domain_ActorControllerTickResult hxc_l_tmp_instance_call_result_n1256 = hxc_caxecraft_domain_GameSession_stepAuthoredActorControllers(hxc_l_tmp_load_result_n1253, hxc_l_tmp_record_field_load_result_n1254, hxc_l_damagePolicy);
              struct hxc_caxecraft_domain_ActorControllerTickResult hxc_l_actorTick = hxc_l_tmp_instance_call_result_n1256;
              switch (hxc_l_actorTick.hxc_status.hxc_tag) {
                case hxc_caxecraft_domain_ActorControllerTickStatus_ControllersAdvanced:
                  {
                    hxc_l_availableInteractionPrompt = hxc_caxecraft_app_InteractionPrompt_NoInteractionPrompt;
                    int32_t hxc_l_g_hd6c2999d911e = 0;
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1259 = hxc_l_session;
                    hxc_l_gc_roots[554] = (const void *)hxc_l_tmp_load_result_n1259;
                    if (hxc_l_tmp_load_result_n1259 == NULL)
                    {
                      abort();
                    }
                    struct hxc_array_ref *hxc_l_tmp_instance_call_result_n1260 = hxc_caxecraft_domain_GameSession_actorControllerEventSnapshots(hxc_l_tmp_load_result_n1259);
                    hxc_l_g1_h4a23c27948de = hxc_l_tmp_instance_call_result_n1260;
                    while (1)
                    {
                      int32_t hxc_l_tmp_load_result_n1261 = hxc_l_g_hd6c2999d911e;
                      int32_t hxc_l_tmp_array_length_result_n1263;
                      if (hxc_array_ref_length(hxc_l_g1_h4a23c27948de, &hxc_l_tmp_array_length_result_n1263) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      if (!(hxc_l_tmp_load_result_n1261 < hxc_l_tmp_array_length_result_n1263))
                      {
                        break;
                      }
                      struct hxc_array_ref *hxc_l_tmp_load_result_n1264 = hxc_l_g1_h4a23c27948de;
                      struct hxc_caxecraft_domain_ActorControllerEvent hxc_l_tmp_array_get_result_n1266;
                      if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n1264, (size_t)hxc_l_g_hd6c2999d911e, &hxc_l_tmp_array_get_result_n1266) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_l_tmp_array_element_owner_n411 = hxc_l_tmp_array_get_result_n1266;
                      hxc_l_event_hb06f00cb6ca7 = hxc_l_tmp_array_element_owner_n411;
                      if (hxc_enum_8b2a26b8_retain(&hxc_l_event_hb06f00cb6ca7) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_l_g_hd6c2999d911e = hxc_i32_add_wrapping(hxc_l_g_hd6c2999d911e, 1);
                      switch (hxc_l_event_hb06f00cb6ca7.hxc_tag) {
                        case hxc_caxecraft_domain_ActorControllerEvent_NoControllerEvent:
                          {
                            break;
                          }
                        case hxc_caxecraft_domain_ActorControllerEvent_InteractionAvailable:
                          {
                            if (hxc_l_event_hb06f00cb6ca7.hxc_tag != hxc_caxecraft_domain_ActorControllerEvent_InteractionAvailable)
                            {
                              abort();
                            }
                            int32_t hxc_l_tmp_enum_payload_project_n1271 = hxc_l_event_hb06f00cb6ca7.hxc_payload.hxc_InteractionAvailable.hxc_characterId;
                            int32_t hxc_l_source_h563f0d26473b = hxc_l_tmp_enum_payload_project_n1271;
                            struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1272 = hxc_l_levelView_h16c29e5b8478;
                            hxc_l_gc_roots[555] = (const void *)hxc_l_tmp_load_result_n1272;
                            if (hxc_l_tmp_load_result_n1272 == NULL)
                            {
                              abort();
                            }
                            bool hxc_l_tmp_instance_call_result_n1274 = hxc_caxecraft_app_PlayableLevelView_hasDialogueActor(hxc_l_tmp_load_result_n1272, hxc_l_source_h563f0d26473b);
                            if (hxc_l_tmp_instance_call_result_n1274)
                            {
                              hxc_l_availableInteractionPrompt = hxc_caxecraft_app_InteractionPrompt_TalkInteractionPrompt;
                            }
                            break;
                          }
                        case hxc_caxecraft_domain_ActorControllerEvent_LocalPlayerAttack:
                          {
                            if (hxc_l_event_hb06f00cb6ca7.hxc_tag != hxc_caxecraft_domain_ActorControllerEvent_LocalPlayerAttack)
                            {
                              abort();
                            }
                            int32_t hxc_l_tmp_enum_payload_project_n1277 = hxc_l_event_hb06f00cb6ca7.hxc_payload.hxc_LocalPlayerAttack.hxc_characterId;
                            int32_t hxc_l_source_hbf90cb0c9ac8 = hxc_l_tmp_enum_payload_project_n1277;
                            struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1278 = hxc_l_levelView_h16c29e5b8478;
                            hxc_l_gc_roots[556] = (const void *)hxc_l_tmp_load_result_n1278;
                            if (hxc_l_tmp_load_result_n1278 == NULL)
                            {
                              abort();
                            }
                            bool hxc_l_tmp_instance_call_result_n1280 = hxc_caxecraft_app_PlayableLevelView_hasEnemyActor(hxc_l_tmp_load_result_n1278, hxc_l_source_hbf90cb0c9ac8);
                            if (hxc_l_tmp_instance_call_result_n1280)
                            {
                              hxc_l_enemyAttackFrames = 120;
                            }
                            break;
                          }
                        case hxc_caxecraft_domain_ActorControllerEvent_DropRequested:
                          {
                            if (hxc_l_event_hb06f00cb6ca7.hxc_tag != hxc_caxecraft_domain_ActorControllerEvent_DropRequested)
                            {
                              abort();
                            }
                            int32_t hxc_l_tmp_enum_payload_project_n1282 = hxc_l_event_hb06f00cb6ca7.hxc_payload.hxc_DropRequested.hxc_characterId;
                            int32_t hxc_l_source_h13f8d11cf25a = hxc_l_tmp_enum_payload_project_n1282;
                            if (hxc_l_event_hb06f00cb6ca7.hxc_tag != hxc_caxecraft_domain_ActorControllerEvent_DropRequested)
                            {
                              abort();
                            }
                            hxc_string hxc_l_tmp_enum_payload_project_n1284 = hxc_l_event_hb06f00cb6ca7.hxc_payload.hxc_DropRequested.hxc_drop;
                            hxc_l_drop_hafad042ae986 = hxc_l_tmp_enum_payload_project_n1284;
                            if (hxc_string_retain(hxc_l_drop_hafad042ae986) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n1285 = hxc_l_contentRegistry;
                            hxc_l_gc_roots[557] = (const void *)hxc_l_tmp_load_result_n1285;
                            if (hxc_l_tmp_load_result_n1285 == NULL)
                            {
                              abort();
                            }
                            struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_tmp_instance_call_result_n1287 = hxc_caxecraft_content_RuntimeContentRegistry_dropItemById(hxc_l_tmp_load_result_n1285, hxc_l_drop_hafad042ae986);
                            hxc_l_dropItem = hxc_l_tmp_instance_call_result_n1287;
                            struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n1288 = hxc_l_contentRegistry;
                            hxc_l_gc_roots[558] = (const void *)hxc_l_tmp_load_result_n1288;
                            int32_t hxc_l_tmp_instance_call_result_n1290 = hxc_caxecraft_content_RuntimeContentRegistry_dropQuantityById(hxc_l_tmp_load_result_n1288, hxc_l_drop_hafad042ae986);
                            int32_t hxc_l_quantity = hxc_l_tmp_instance_call_result_n1290;
                            struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1291 = hxc_l_session;
                            hxc_l_gc_roots[559] = (const void *)hxc_l_tmp_load_result_n1291;
                            if (hxc_l_tmp_load_result_n1291 == NULL)
                            {
                              abort();
                            }
                            struct hxc_caxecraft_domain_Character hxc_l_tmp_instance_call_result_n1293 = hxc_caxecraft_domain_GameSession_readCharacter(hxc_l_tmp_load_result_n1291, hxc_l_source_h13f8d11cf25a);
                            struct hxc_caxecraft_domain_Character hxc_l_defeatedActor = hxc_l_tmp_instance_call_result_n1293;
                            struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_tmp_load_result_n1294 = hxc_l_dropItem;
                            bool hxc_l_tmp_short_circuit_result_n419 = !hxc_l_tmp_load_result_n1294.hxc_has_value;
                            if (!!hxc_l_tmp_load_result_n1294.hxc_has_value)
                            {
                              hxc_l_tmp_short_circuit_result_n419 = hxc_l_quantity <= 0;
                            }
                            bool hxc_l_tmp_short_circuit_load_result_n1296 = hxc_l_tmp_short_circuit_result_n419;
                            bool hxc_l_tmp_short_circuit_result_n420 = hxc_l_tmp_short_circuit_load_result_n1296;
                            if (!hxc_l_tmp_short_circuit_load_result_n1296)
                            {
                              hxc_l_tmp_short_circuit_result_n420 = hxc_l_defeatedActor.hxc_id <= 0;
                            }
                            if (hxc_l_tmp_short_circuit_result_n420)
                            {
                              hxc_l_quit = true;
                            }
                            else
                            {
                              struct hxc_array_ref *hxc_l_tmp_load_result_n1299 = hxc_l_itemDrops;
                              struct hxc_caxecraft_domain_Character hxc_l_tmp_load_result_n1300 = hxc_l_defeatedActor;
                              struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_tmp_load_result_n1301 = hxc_l_dropItem;
                              if (!hxc_l_tmp_load_result_n1301.hxc_has_value)
                              {
                                abort();
                              }
                              struct hxc_caxecraft_gameplay_ItemDropState hxc_l_tmp_call_result_n1304 = hxc_caxecraft_gameplay_ItemDrop_fromDefeatedCharacter(hxc_l_tmp_load_result_n1300, hxc_l_tmp_load_result_n1301.hxc_value, hxc_l_quantity);
                              hxc_l_tmp_static_call_argument_1_owner_n421 = hxc_l_tmp_call_result_n1304;
                              struct hxc_array_ref *hxc_l_tmp_call_result_n1306 = hxc_caxecraft_gameplay_ItemDrop_withDrop(hxc_l_tmp_load_result_n1299, hxc_l_tmp_static_call_argument_1_owner_n421);
                              if (hxc_array_ref_release(hxc_l_itemDrops) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              hxc_l_itemDrops = hxc_l_tmp_call_result_n1306;
                              hxc_l_enemyDefeatedFrames = 120;
                              hxc_record_aadcc2cb_destroy(&hxc_l_tmp_static_call_argument_1_owner_n421);
                            }
                            hxc_optional_455d283d_destroy(&hxc_l_dropItem);
                            if (hxc_string_release(&hxc_l_drop_hafad042ae986) != HXC_STATUS_OK)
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
                      hxc_enum_8b2a26b8_destroy(&hxc_l_event_hb06f00cb6ca7);
                      hxc_array_43e9f8ca_element_destroy(NULL, &hxc_l_tmp_array_element_owner_n411);
                    }
                    if (hxc_array_ref_release(hxc_l_g1_h4a23c27948de) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    break;
                  }
                case hxc_caxecraft_domain_ActorControllerTickStatus_ControllerModelRejected:
                  {
                    hxc_l_quit = true;
                    break;
                  }
                case hxc_caxecraft_domain_ActorControllerTickStatus_ControlledCharacterMissing:
                  {
                    hxc_l_quit = true;
                    break;
                  }
                case hxc_caxecraft_domain_ActorControllerTickStatus_CharacterCommandRejected:
                  {
                    hxc_l_quit = true;
                    break;
                  }
                case hxc_caxecraft_domain_ActorControllerTickStatus_LocalAttackCommandRejected:
                  {
                    hxc_l_quit = true;
                    break;
                  }
                default:
                  {
                    abort();
                  }
              }
            }
            struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1307 = hxc_l_session;
            hxc_l_gc_roots[549] = (const void *)hxc_l_tmp_load_result_n1307;
            if (hxc_l_tmp_load_result_n1307 == NULL)
            {
              abort();
            }
            struct hxc_array_ref *hxc_l_tmp_instance_call_result_n1308 = hxc_caxecraft_domain_GameSession_actorControllerStateSnapshots(hxc_l_tmp_load_result_n1307);
            hxc_l_actorPhases = hxc_l_tmp_instance_call_result_n1308;
            struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1309 = hxc_l_session;
            hxc_l_gc_roots[550] = (const void *)hxc_l_tmp_load_result_n1309;
            struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1310 = hxc_l_levelView_h16c29e5b8478;
            hxc_l_gc_roots[551] = (const void *)hxc_l_tmp_load_result_n1310;
            struct hxc_array_ref *hxc_l_tmp_call_result_n1312 = hxc_caxecraft_app_EnemyRoster_observeEnemies(hxc_l_tmp_load_result_n1309, hxc_l_tmp_load_result_n1310, hxc_l_actorPhases);
            hxc_l_tickEnemies = hxc_l_tmp_call_result_n1312;
            struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1313 = hxc_l_session;
            hxc_l_gc_roots[552] = (const void *)hxc_l_tmp_load_result_n1313;
            struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1314 = hxc_l_levelView_h16c29e5b8478;
            hxc_l_gc_roots[553] = (const void *)hxc_l_tmp_load_result_n1314;
            bool hxc_l_tmp_call_result_n1316 = hxc_caxecraft_app_CaxecraftApp_dialogueActorsAreValid(hxc_l_tmp_load_result_n1313, hxc_l_tmp_load_result_n1314, hxc_l_actorPhases);
            bool hxc_l_tmp_short_circuit_result_n424 = !hxc_l_tmp_call_result_n1316;
            if (!!hxc_l_tmp_call_result_n1316)
            {
              bool hxc_l_tmp_array_reference_equality_result_n425 = hxc_l_tickEnemies == NULL;
              hxc_l_tmp_short_circuit_result_n424 = hxc_l_tmp_array_reference_equality_result_n425;
            }
            if (hxc_l_tmp_short_circuit_result_n424)
            {
              hxc_l_quit = true;
            }
            bool hxc_l_tmp_array_reference_equality_result_n426 = hxc_l_tickEnemies == NULL;
            bool hxc_l_tmp_array_reference_equality_result_result_n1321 = hxc_l_tmp_array_reference_equality_result_n426;
            struct hxc_array_ref *hxc_l_tmp_conditional_managed_result_n427 = { 0 };
            if (hxc_l_tmp_array_reference_equality_result_result_n1321)
            {
              struct hxc_array_ref *hxc_l_tmp_array_create_result_n1322 = NULL;
              if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(struct hxc_caxecraft_app_EnemyObservation), _Alignof(struct hxc_caxecraft_app_EnemyObservation), NULL, hxc_array_d2712f07_element_copy, hxc_array_d2712f07_element_assign, hxc_array_d2712f07_element_destroy }, &hxc_l_tmp_array_create_result_n1322) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_l_tmp_conditional_managed_result_n427 = hxc_l_tmp_array_create_result_n1322;
            }
            else
            {
              hxc_l_tmp_conditional_managed_result_n427 = hxc_l_tickEnemies;
              if (hxc_array_ref_retain(hxc_l_tmp_conditional_managed_result_n427) != HXC_STATUS_OK)
              {
                abort();
              }
            }
            struct hxc_array_ref *hxc_l_tmp_conditional_managed_move_result_n1324 = hxc_l_tmp_conditional_managed_result_n427;
            if (hxc_array_ref_release(hxc_l_enemies) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_enemies = hxc_l_tmp_conditional_managed_move_result_n1324;
            struct hxc_caxecraft_gameplay_SwordCombatState hxc_l_tmp_call_result_n1326 = hxc_caxecraft_gameplay_SwordCombat_step(hxc_l_swordCombat);
            hxc_l_swordCombat = hxc_l_tmp_call_result_n1326;
            bool hxc_l_tmp_load_result_n1327 = hxc_l_swordQueued;
            bool hxc_l_tmp_short_circuit_result_n428 = hxc_l_tmp_load_result_n1327;
            if (hxc_l_tmp_load_result_n1327)
            {
              hxc_l_tmp_short_circuit_result_n428 = !hxc_l_conversation.hxc_has_value;
            }
            if (hxc_l_tmp_short_circuit_result_n428)
            {
              struct hxc_caxecraft_gameplay_SwordCombatState hxc_l_tmp_load_result_n1330 = hxc_l_swordCombat;
              struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_load_result_n1331 = hxc_l_inventory;
              struct hxc_caxecraft_domain_VitalsState hxc_l_tmp_record_field_load_result_n1332 = hxc_l_character.hxc_vitals;
              struct hxc_array_ref *hxc_l_tmp_call_result_n1334 = hxc_caxecraft_app_EnemyRoster_enemyCharacters(hxc_l_enemies);
              hxc_l_tmp_static_call_argument_3_owner_n430 = hxc_l_tmp_call_result_n1334;
              struct hxc_array_ref *hxc_l_tmp_static_call_argument_3_borrow_result_n1335 = hxc_l_tmp_static_call_argument_3_owner_n430;
              double hxc_l_tmp_record_field_load_result_n1336 = hxc_l_character.hxc_body.hxc_x;
              double hxc_l_tmp_record_field_load_result_n1337 = hxc_l_character.hxc_body.hxc_z;
              double hxc_l_tmp_load_result_n1338 = hxc_l_lookX;
              struct hxc_caxecraft_gameplay_SwordStrike hxc_l_tmp_call_result_n1340 = hxc_caxecraft_gameplay_SwordCombat_decideAmong(hxc_l_tmp_load_result_n1330, hxc_l_tmp_load_result_n1331, hxc_l_tmp_record_field_load_result_n1332, hxc_l_tmp_static_call_argument_3_borrow_result_n1335, hxc_l_tmp_record_field_load_result_n1336, hxc_l_tmp_record_field_load_result_n1337, hxc_l_tmp_load_result_n1338, hxc_l_lookZ);
              struct hxc_caxecraft_gameplay_SwordStrike hxc_l_swordStrike = hxc_l_tmp_call_result_n1340;
              switch (hxc_l_swordStrike.hxc_tag) {
                case hxc_caxecraft_gameplay_SwordStrike_Struck:
                  {
                    if (hxc_l_swordStrike.hxc_tag != hxc_caxecraft_gameplay_SwordStrike_Struck)
                    {
                      abort();
                    }
                    int32_t hxc_l_tmp_enum_payload_project_n1343 = hxc_l_swordStrike.hxc_payload.hxc_Struck.hxc_targetIndex;
                    int32_t hxc_l_targetIndex = hxc_l_tmp_enum_payload_project_n1343;
                    struct hxc_array_ref *hxc_l_tmp_load_result_n1344 = hxc_l_enemies;
                    struct hxc_caxecraft_app_EnemyObservation hxc_l_tmp_array_get_result_n1346;
                    if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n1344, (size_t)hxc_l_targetIndex, &hxc_l_tmp_array_get_result_n1346) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_l_tmp_array_element_owner_n433 = hxc_l_tmp_array_get_result_n1346;
                    int32_t hxc_l_struckEnemyId = hxc_l_tmp_array_element_owner_n433.hxc_entityId;
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1349 = hxc_l_session;
                    hxc_l_gc_roots[560] = (const void *)hxc_l_tmp_load_result_n1349;
                    if (hxc_l_tmp_load_result_n1349 == NULL)
                    {
                      abort();
                    }
                    bool hxc_l_tmp_instance_call_result_n1351 = hxc_caxecraft_domain_GameSession_characterAcceptsMeleeDamage(hxc_l_tmp_load_result_n1349, hxc_l_struckEnemyId);
                    if (hxc_l_tmp_instance_call_result_n1351)
                    {
                      struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_tmp_call_result_n1353 = hxc_caxecraft_gameplay_Inventory_selectedItem(hxc_l_inventory);
                      hxc_l_swordItem = hxc_l_tmp_call_result_n1353;
                      struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_tmp_load_result_n1354 = hxc_l_swordItem;
                      struct hxc_optional_caxecraft_domain_CharacterDamageResult hxc_l_tmp_conditional_result_n436 = (struct hxc_optional_caxecraft_domain_CharacterDamageResult){ .hxc_has_value = false };
                      if (!hxc_l_tmp_load_result_n1354.hxc_has_value)
                      {
                        hxc_l_tmp_conditional_result_n436 = (struct hxc_optional_caxecraft_domain_CharacterDamageResult){ .hxc_has_value = false };
                      }
                      else
                      {
                        struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1355 = hxc_l_session;
                        hxc_l_gc_roots[561] = (const void *)hxc_l_tmp_load_result_n1355;
                        if (hxc_l_tmp_load_result_n1355 == NULL)
                        {
                          abort();
                        }
                        int32_t hxc_l_tmp_load_result_n1356 = hxc_l_struckEnemyId;
                        struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_tmp_load_result_n1357 = hxc_l_swordItem;
                        if (!hxc_l_tmp_load_result_n1357.hxc_has_value)
                        {
                          abort();
                        }
                        hxc_string hxc_l_tmp_enum_payload_0_owner_n437 = hxc_l_tmp_load_result_n1357.hxc_value.hxc_id;
                        if (hxc_string_retain(hxc_l_tmp_enum_payload_0_owner_n437) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        hxc_l_tmp_instance_call_argument_0_owner_n438 = (struct hxc_caxecraft_domain_CharacterDamageCommand){ .hxc_amount = 1, .hxc_cause = (struct hxc_caxecraft_domain_CharacterDamageCause){ .hxc_tag = hxc_caxecraft_domain_CharacterDamageCause_LocalPlayerItem, .hxc_payload.hxc_LocalPlayerItem.hxc_itemType = hxc_l_tmp_enum_payload_0_owner_n437 }, .hxc_target = hxc_l_tmp_load_result_n1356 };
                        struct hxc_caxecraft_domain_CharacterDamageResult hxc_l_tmp_instance_call_result_n1364 = hxc_caxecraft_domain_GameSession_damageCharacter(hxc_l_tmp_load_result_n1355, hxc_l_tmp_instance_call_argument_0_owner_n438);
                        hxc_l_tmp_conditional_result_n436 = (struct hxc_optional_caxecraft_domain_CharacterDamageResult){ .hxc_has_value = true, .hxc_value = hxc_l_tmp_instance_call_result_n1364 };
                        hxc_record_d86f2bdc_destroy(&hxc_l_tmp_instance_call_argument_0_owner_n438);
                      }
                      struct hxc_optional_caxecraft_domain_CharacterDamageResult hxc_l_damage = hxc_l_tmp_conditional_result_n436;
                      struct hxc_optional_caxecraft_domain_CharacterDamageResult hxc_l_tmp_load_result_n1367 = hxc_l_damage;
                      bool hxc_l_tmp_short_circuit_result_n439 = !hxc_l_tmp_load_result_n1367.hxc_has_value;
                      if (!!hxc_l_tmp_load_result_n1367.hxc_has_value)
                      {
                        struct hxc_optional_caxecraft_domain_CharacterDamageResult hxc_l_tmp_load_result_n1368 = hxc_l_damage;
                        if (!hxc_l_tmp_load_result_n1368.hxc_has_value)
                        {
                          abort();
                        }
                        hxc_l_tmp_short_circuit_result_n439 = !hxc_l_tmp_load_result_n1368.hxc_value.hxc_resolved;
                      }
                      if (hxc_l_tmp_short_circuit_result_n439)
                      {
                        struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n1372 = hxc_l_levelProblems;
                        hxc_l_tmp_static_call_argument_1_owner_n440 = (struct hxc_caxecraft_app_LevelProblem){ .hxc_tag = hxc_caxecraft_app_LevelProblem_RulesBusy };
                        struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_borrow_result_n1374 = hxc_l_tmp_static_call_argument_1_owner_n440;
                        hxc_string hxc_l_tmp_load_result_n1375 = hxc_l_levelLabel;
                        hxc_l_gc_roots[562] = (const void *)hxc_l_uiCatalog;
                        hxc_caxecraft_app_CaxecraftApp_showLevelProblem(hxc_l_tmp_load_result_n1372, hxc_l_tmp_static_call_argument_1_borrow_result_n1374, hxc_l_tmp_load_result_n1375, hxc_l_uiCatalog);
                        hxc_enum_d1b7194a_destroy(&hxc_l_tmp_static_call_argument_1_owner_n440);
                      }
                      else
                      {
                        struct hxc_optional_caxecraft_domain_CharacterDamageResult hxc_l_tmp_load_result_n1377 = hxc_l_damage;
                        if (!hxc_l_tmp_load_result_n1377.hxc_has_value)
                        {
                          abort();
                        }
                        if (hxc_l_tmp_load_result_n1377.hxc_value.hxc_damageApplied > 0)
                        {
                          hxc_l_strikeHitFrames = 16;
                        }
                      }
                      hxc_optional_455d283d_destroy(&hxc_l_swordItem);
                    }
                    hxc_array_d2712f07_element_destroy(NULL, &hxc_l_tmp_array_element_owner_n433);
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
              int32_t hxc_l_tmp_call_result_n1381 = hxc_caxecraft_gameplay_SwordCombat_strikeDecision(hxc_l_swordStrike);
              struct hxc_caxecraft_gameplay_SwordCombatState hxc_l_tmp_call_result_n1383 = hxc_caxecraft_gameplay_SwordCombat_after(hxc_l_tmp_call_result_n1381, hxc_l_swordCombat);
              hxc_l_swordCombat = hxc_l_tmp_call_result_n1383;
              hxc_l_swordQueued = false;
              if (hxc_array_ref_release(hxc_l_tmp_static_call_argument_3_owner_n430) != HXC_STATUS_OK)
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
          if (hxc_array_ref_release(hxc_l_g1_h325bd676139f) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_record_e2727b0d_destroy(&hxc_l_gameTick);
          hxc_record_07303bf4_destroy(&hxc_l_tmp_instance_call_argument_0_owner_n352);
        }
        struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1385 = hxc_l_session;
        hxc_l_gc_roots[499] = (const void *)hxc_l_tmp_load_result_n1385;
        if (hxc_l_tmp_load_result_n1385 == NULL)
        {
          abort();
        }
        struct hxc_caxecraft_domain_CharacterBody hxc_l_tmp_record_field_load_result_n1387 = hxc_l_character.hxc_body;
        double hxc_l_tmp_load_result_n1388 = hxc_l_lookX;
        double hxc_l_tmp_load_result_n1389 = hxc_l_lookY;
        struct hxc_caxecraft_domain_PlayerCameraView hxc_l_tmp_instance_call_result_n1391 = hxc_caxecraft_domain_GameSession_playerCamera(hxc_l_tmp_load_result_n1385, hxc_caxecraft_domain_PlayerCameraMode_FirstPerson, hxc_l_tmp_record_field_load_result_n1387, hxc_l_tmp_load_result_n1388, hxc_l_tmp_load_result_n1389, hxc_l_lookZ);
        struct hxc_caxecraft_domain_PlayerCameraView hxc_l_interactionView = hxc_l_tmp_instance_call_result_n1391;
        hxc_l_gc_roots[500] = (const void *)hxc_l_session;
        size_t hxc_l_tmp_length_n1394;
        const uint8_t *hxc_l_tmp_instance_call_result_n1393 = hxc_caxecraft_domain_GameSession_worldView(hxc_l_session, &hxc_l_tmp_length_n1394);
        double hxc_l_tmp_record_field_load_result_n1395 = hxc_l_interactionView.hxc_interactionOriginX;
        double hxc_l_tmp_record_field_load_result_n1396 = hxc_l_interactionView.hxc_interactionOriginY;
        double hxc_l_tmp_record_field_load_result_n1397 = hxc_l_interactionView.hxc_interactionOriginZ;
        double hxc_l_tmp_record_field_load_result_n1398 = hxc_l_interactionView.hxc_interactionDirectionX;
        double hxc_l_tmp_record_field_load_result_n1399 = hxc_l_interactionView.hxc_interactionDirectionY;
        struct hxc_caxecraft_domain_RaycastHit hxc_l_tmp_call_result_n1401 = hxc_caxecraft_domain_VoxelRaycast_trace(hxc_l_tmp_instance_call_result_n1393, hxc_l_tmp_length_n1394, hxc_l_tmp_record_field_load_result_n1395, hxc_l_tmp_record_field_load_result_n1396, hxc_l_tmp_record_field_load_result_n1397, hxc_l_tmp_record_field_load_result_n1398, hxc_l_tmp_record_field_load_result_n1399, hxc_l_interactionView.hxc_interactionDirectionZ, 7.0);
        struct hxc_caxecraft_domain_RaycastHit hxc_l_hit = hxc_l_tmp_call_result_n1401;
        bool hxc_l_tmp_call_result_n1403 = hxc_caxecraft_app_AppScreen_capturesPointer(hxc_l_screen);
        bool hxc_l_tmp_short_circuit_result_n443 = hxc_l_tmp_call_result_n1403;
        if (hxc_l_tmp_call_result_n1403)
        {
          hxc_l_tmp_short_circuit_result_n443 = !hxc_l_conversation.hxc_has_value;
        }
        bool hxc_l_tmp_short_circuit_load_result_n1405 = hxc_l_tmp_short_circuit_result_n443;
        bool hxc_l_tmp_short_circuit_result_n444 = hxc_l_tmp_short_circuit_load_result_n1405;
        if (hxc_l_tmp_short_circuit_load_result_n1405)
        {
          hxc_l_tmp_short_circuit_result_n444 = !hxc_l_conversationOwnedInput;
        }
        bool hxc_l_tmp_short_circuit_load_result_n1407 = hxc_l_tmp_short_circuit_result_n444;
        bool hxc_l_tmp_short_circuit_result_n445 = hxc_l_tmp_short_circuit_load_result_n1407;
        if (hxc_l_tmp_short_circuit_load_result_n1407)
        {
          hxc_l_tmp_short_circuit_result_n445 = !hxc_l_recapturedThisFrame;
        }
        bool hxc_l_tmp_short_circuit_load_result_n1409 = hxc_l_tmp_short_circuit_result_n445;
        bool hxc_l_tmp_short_circuit_result_n446 = hxc_l_tmp_short_circuit_load_result_n1409;
        if (hxc_l_tmp_short_circuit_load_result_n1409)
        {
          hxc_l_tmp_short_circuit_result_n446 = hxc_l_primaryPressed;
        }
        if (hxc_l_tmp_short_circuit_result_n446)
        {
          if (hxc_l_character.hxc_vitals.hxc_health > 0)
          {
            if (hxc_l_selectedMode == 1)
            {
              enum hxc_caxecraft_gameplay_ItemUse hxc_l_tmp_call_result_n1415 = hxc_caxecraft_gameplay_Inventory_selectedUse(hxc_l_inventory);
              bool hxc_l_tmp_short_circuit_result_n447 = hxc_l_tmp_call_result_n1415 != hxc_caxecraft_gameplay_ItemUse_MeleeSword;
              if (hxc_l_tmp_call_result_n1415 != hxc_caxecraft_gameplay_ItemUse_MeleeSword)
              {
                hxc_l_tmp_short_circuit_result_n447 = hxc_l_hit.hxc_hit;
              }
              bool hxc_l_tmp_short_circuit_load_result_n1418 = hxc_l_tmp_short_circuit_result_n447;
              bool hxc_l_tmp_short_circuit_result_n448 = hxc_l_tmp_short_circuit_load_result_n1418;
              if (hxc_l_tmp_short_circuit_load_result_n1418)
              {
                struct hxc_caxecraft_domain_AquaticState hxc_l_tmp_record_field_load_result_n1419 = hxc_l_character.hxc_aquatic;
                bool hxc_l_tmp_call_result_n1421 = hxc_caxecraft_domain_Aquatics_canMine(hxc_l_tmp_record_field_load_result_n1419, hxc_l_character.hxc_aquaticProfile);
                hxc_l_tmp_short_circuit_result_n448 = hxc_l_tmp_call_result_n1421;
              }
              if (hxc_l_tmp_short_circuit_result_n448)
              {
                int32_t hxc_l_tmp_record_field_load_result_n1423 = hxc_l_hit.hxc_cellX;
                int32_t hxc_l_tmp_record_field_load_result_n1424 = hxc_l_hit.hxc_cellY;
                struct hxc_caxecraft_scenario_VoxelPoint hxc_l_tmp_call_result_n1426 = hxc_caxecraft_domain_World_coord(hxc_l_tmp_record_field_load_result_n1423, hxc_l_tmp_record_field_load_result_n1424, hxc_l_hit.hxc_cellZ);
                struct hxc_caxecraft_scenario_VoxelPoint hxc_l_minedCoordinate = hxc_l_tmp_call_result_n1426;
                struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n1427 = hxc_l_contentRegistry;
                hxc_l_gc_roots[563] = (const void *)hxc_l_tmp_load_result_n1427;
                if (hxc_l_tmp_load_result_n1427 == NULL)
                {
                  abort();
                }
                struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1428 = hxc_l_session;
                hxc_l_gc_roots[564] = (const void *)hxc_l_tmp_load_result_n1428;
                if (hxc_l_tmp_load_result_n1428 == NULL)
                {
                  abort();
                }
                size_t hxc_l_tmp_length_n1430;
                const uint8_t *hxc_l_tmp_instance_call_result_n1429 = hxc_caxecraft_domain_GameSession_worldView(hxc_l_tmp_load_result_n1428, &hxc_l_tmp_length_n1430);
                enum hxc_caxecraft_domain_BlockKind hxc_l_tmp_call_result_n1432 = hxc_caxecraft_domain_WorldRead_query(hxc_l_tmp_instance_call_result_n1429, hxc_l_tmp_length_n1430, hxc_l_minedCoordinate);
                struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_tmp_instance_call_result_n1433 = hxc_caxecraft_content_RuntimeContentRegistry_itemDroppedByBlock(hxc_l_tmp_load_result_n1427, hxc_l_tmp_call_result_n1432);
                hxc_l_minedItem = hxc_l_tmp_instance_call_result_n1433;
                struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1434 = hxc_l_session;
                hxc_l_gc_roots[565] = (const void *)hxc_l_tmp_load_result_n1434;
                struct hxc_caxecraft_scenario_VoxelPoint hxc_l_tmp_load_result_n1435 = hxc_l_minedCoordinate;
                struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_load_result_n1436 = hxc_l_inventory;
                struct hxc_caxecraft_gameplay_MiningResult hxc_l_tmp_instance_call_result_n1438 = hxc_caxecraft_domain_GameSession_mineTerrain(hxc_l_tmp_load_result_n1434, hxc_l_tmp_load_result_n1435, hxc_l_tmp_load_result_n1436, hxc_l_minedItem);
                hxc_l_mining = hxc_l_tmp_instance_call_result_n1438;
                struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owner_n452 = hxc_l_mining.hxc_inventory;
                if (hxc_record_87f21908_retain(&hxc_l_tmp_record_assignment_replacement_owner_n452) != HXC_STATUS_OK)
                {
                  abort();
                }
                struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owned_load_result_n1440 = hxc_l_tmp_record_assignment_replacement_owner_n452;
                hxc_record_87f21908_destroy(&hxc_l_inventory);
                hxc_l_inventory = hxc_l_tmp_record_assignment_replacement_owned_load_result_n1440;
                if (hxc_l_mining.hxc_outcome == 2)
                {
                  if (hxc_l_self == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_app_TerrainRenderer *hxc_l_tmp_owned_class_field_address_n1442 = &(*hxc_l_self).hxc_terrainRenderer;
                  struct hxc_caxecraft_app_TerrainChunkCache *hxc_l_tmp_owned_class_field_address_n1443 = &(*hxc_l_tmp_owned_class_field_address_n1442).hxc_cache;
                  hxc_caxecraft_app_TerrainChunkCache_invalidate(hxc_l_tmp_owned_class_field_address_n1443, hxc_l_minedCoordinate);
                }
                if (hxc_l_mining.hxc_outcome == 1)
                {
                  hxc_l_inventoryFullReason = 2;
                  hxc_l_inventoryFullFrames = 90;
                }
                if (hxc_l_mining.hxc_outcome == 3)
                {
                  struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n1447 = hxc_l_levelProblems;
                  hxc_l_tmp_static_call_argument_1_owner_n453 = (struct hxc_caxecraft_app_LevelProblem){ .hxc_tag = hxc_caxecraft_app_LevelProblem_RulesBusy };
                  struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_borrow_result_n1449 = hxc_l_tmp_static_call_argument_1_owner_n453;
                  hxc_string hxc_l_tmp_load_result_n1450 = hxc_l_levelLabel;
                  hxc_l_gc_roots[566] = (const void *)hxc_l_uiCatalog;
                  hxc_caxecraft_app_CaxecraftApp_showLevelProblem(hxc_l_tmp_load_result_n1447, hxc_l_tmp_static_call_argument_1_borrow_result_n1449, hxc_l_tmp_load_result_n1450, hxc_l_uiCatalog);
                  hxc_enum_d1b7194a_destroy(&hxc_l_tmp_static_call_argument_1_owner_n453);
                }
                hxc_record_7e1579c7_destroy(&hxc_l_mining);
                hxc_optional_455d283d_destroy(&hxc_l_minedItem);
              }
            }
            else
            {
              if (hxc_l_hit.hxc_hit)
              {
                int32_t hxc_l_tmp_record_field_load_result_n1453 = hxc_l_hit.hxc_cellX;
                int32_t hxc_l_tmp_record_field_load_result_n1454 = hxc_l_hit.hxc_cellY;
                struct hxc_caxecraft_scenario_VoxelPoint hxc_l_tmp_call_result_n1456 = hxc_caxecraft_domain_World_coord(hxc_l_tmp_record_field_load_result_n1453, hxc_l_tmp_record_field_load_result_n1454, hxc_l_hit.hxc_cellZ);
                struct hxc_caxecraft_scenario_VoxelPoint hxc_l_removedCoordinate = hxc_l_tmp_call_result_n1456;
                struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1457 = hxc_l_session;
                hxc_l_gc_roots[567] = (const void *)hxc_l_tmp_load_result_n1457;
                if (hxc_l_tmp_load_result_n1457 == NULL)
                {
                  abort();
                }
                bool hxc_l_tmp_instance_call_result_n1459 = hxc_caxecraft_domain_GameSession_removeTerrain(hxc_l_tmp_load_result_n1457, hxc_l_removedCoordinate);
                bool hxc_l_removed = hxc_l_tmp_instance_call_result_n1459;
                if (hxc_l_removed)
                {
                  if (hxc_l_self == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_app_TerrainRenderer *hxc_l_tmp_owned_class_field_address_n1461 = &(*hxc_l_self).hxc_terrainRenderer;
                  struct hxc_caxecraft_app_TerrainChunkCache *hxc_l_tmp_owned_class_field_address_n1462 = &(*hxc_l_tmp_owned_class_field_address_n1461).hxc_cache;
                  hxc_caxecraft_app_TerrainChunkCache_invalidate(hxc_l_tmp_owned_class_field_address_n1462, hxc_l_removedCoordinate);
                }
                else
                {
                  struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1464 = hxc_l_session;
                  hxc_l_gc_roots[568] = (const void *)hxc_l_tmp_load_result_n1464;
                  if (hxc_l_tmp_load_result_n1464 == NULL)
                  {
                    abort();
                  }
                  bool hxc_l_tmp_instance_call_result_n1467 = hxc_caxecraft_domain_GameSession_rulesHaveRoomForBlockChange(hxc_l_tmp_load_result_n1464, hxc_l_removedCoordinate, hxc_caxecraft_domain_BlockKind_Air, (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL });
                  if (!hxc_l_tmp_instance_call_result_n1467)
                  {
                    struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n1468 = hxc_l_levelProblems;
                    hxc_l_tmp_static_call_argument_1_owner_n456 = (struct hxc_caxecraft_app_LevelProblem){ .hxc_tag = hxc_caxecraft_app_LevelProblem_RulesBusy };
                    struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_borrow_result_n1470 = hxc_l_tmp_static_call_argument_1_owner_n456;
                    hxc_string hxc_l_tmp_load_result_n1471 = hxc_l_levelLabel;
                    hxc_l_gc_roots[569] = (const void *)hxc_l_uiCatalog;
                    hxc_caxecraft_app_CaxecraftApp_showLevelProblem(hxc_l_tmp_load_result_n1468, hxc_l_tmp_static_call_argument_1_borrow_result_n1470, hxc_l_tmp_load_result_n1471, hxc_l_uiCatalog);
                    hxc_enum_d1b7194a_destroy(&hxc_l_tmp_static_call_argument_1_owner_n456);
                  }
                }
              }
            }
          }
        }
        bool hxc_l_tmp_call_result_n1474 = hxc_caxecraft_app_AppScreen_capturesPointer(hxc_l_screen);
        bool hxc_l_tmp_short_circuit_result_n457 = hxc_l_tmp_call_result_n1474;
        if (hxc_l_tmp_call_result_n1474)
        {
          hxc_l_tmp_short_circuit_result_n457 = !hxc_l_conversation.hxc_has_value;
        }
        bool hxc_l_tmp_short_circuit_load_result_n1476 = hxc_l_tmp_short_circuit_result_n457;
        bool hxc_l_tmp_short_circuit_result_n458 = hxc_l_tmp_short_circuit_load_result_n1476;
        if (hxc_l_tmp_short_circuit_load_result_n1476)
        {
          hxc_l_tmp_short_circuit_result_n458 = !hxc_l_conversationOwnedInput;
        }
        bool hxc_l_tmp_short_circuit_load_result_n1478 = hxc_l_tmp_short_circuit_result_n458;
        bool hxc_l_tmp_short_circuit_result_n459 = hxc_l_tmp_short_circuit_load_result_n1478;
        if (hxc_l_tmp_short_circuit_load_result_n1478)
        {
          hxc_l_tmp_short_circuit_result_n459 = hxc_l_secondaryPressed;
        }
        if (hxc_l_tmp_short_circuit_result_n459)
        {
          if (hxc_l_character.hxc_vitals.hxc_health > 0)
          {
            struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_tmp_call_result_n1483 = hxc_caxecraft_gameplay_Inventory_selectedItem(hxc_l_inventory);
            hxc_l_selectedItem = hxc_l_tmp_call_result_n1483;
            struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_tmp_load_result_n1484 = hxc_l_selectedItem;
            hxc_string hxc_l_tmp_conditional_managed_result_n462 = { 0 };
            if (!hxc_l_tmp_load_result_n1484.hxc_has_value)
            {
              hxc_l_tmp_conditional_managed_result_n462 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
              if (hxc_string_retain(hxc_l_tmp_conditional_managed_result_n462) != HXC_STATUS_OK)
              {
                abort();
              }
            }
            else
            {
              struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_tmp_load_result_n1485 = hxc_l_selectedItem;
              if (!hxc_l_tmp_load_result_n1485.hxc_has_value)
              {
                abort();
              }
              hxc_l_tmp_conditional_managed_result_n462 = hxc_l_tmp_load_result_n1485.hxc_value.hxc_id;
              if (hxc_string_retain(hxc_l_tmp_conditional_managed_result_n462) != HXC_STATUS_OK)
              {
                abort();
              }
            }
            hxc_string hxc_l_tmp_conditional_managed_move_result_n1488 = hxc_l_tmp_conditional_managed_result_n462;
            hxc_l_selectedItemType = hxc_l_tmp_conditional_managed_move_result_n1488;
            struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1489 = hxc_l_session;
            hxc_l_gc_roots[570] = (const void *)hxc_l_tmp_load_result_n1489;
            if (hxc_l_tmp_load_result_n1489 == NULL)
            {
              abort();
            }
            struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_load_result_n1490 = hxc_l_inventory;
            struct hxc_caxecraft_domain_LocalRecoveryResult hxc_l_tmp_instance_call_result_n1492 = hxc_caxecraft_domain_GameSession_useSelectedRecovery(hxc_l_tmp_load_result_n1489, hxc_l_tmp_load_result_n1490, hxc_l_selectedItemType);
            hxc_l_recovery = hxc_l_tmp_instance_call_result_n1492;
            hxc_l_character = hxc_l_recovery.hxc_character;
            if (!hxc_l_recovery.hxc_resolved)
            {
              struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n1495 = hxc_l_levelProblems;
              hxc_l_tmp_static_call_argument_1_owner_n464 = (struct hxc_caxecraft_app_LevelProblem){ .hxc_tag = hxc_caxecraft_app_LevelProblem_RulesBusy };
              struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_borrow_result_n1497 = hxc_l_tmp_static_call_argument_1_owner_n464;
              hxc_string hxc_l_tmp_load_result_n1498 = hxc_l_levelLabel;
              hxc_l_gc_roots[571] = (const void *)hxc_l_uiCatalog;
              hxc_caxecraft_app_CaxecraftApp_showLevelProblem(hxc_l_tmp_load_result_n1495, hxc_l_tmp_static_call_argument_1_borrow_result_n1497, hxc_l_tmp_load_result_n1498, hxc_l_uiCatalog);
              hxc_enum_d1b7194a_destroy(&hxc_l_tmp_static_call_argument_1_owner_n464);
            }
            else
            {
              if (hxc_l_recovery.hxc_decision != 0)
              {
                hxc_l_recoveryFeedback = hxc_l_recovery.hxc_decision;
                hxc_l_recoveryFeedbackFrames = 90;
                struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owner_n465 = hxc_l_recovery.hxc_inventory;
                if (hxc_record_87f21908_retain(&hxc_l_tmp_record_assignment_replacement_owner_n465) != HXC_STATUS_OK)
                {
                  abort();
                }
                struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owned_load_result_n1503 = hxc_l_tmp_record_assignment_replacement_owner_n465;
                hxc_record_87f21908_destroy(&hxc_l_inventory);
                hxc_l_inventory = hxc_l_tmp_record_assignment_replacement_owned_load_result_n1503;
              }
              else
              {
                if (hxc_l_hit.hxc_hit)
                {
                  int32_t hxc_l_tmp_record_field_load_result_n1505 = hxc_l_hit.hxc_previousX;
                  int32_t hxc_l_tmp_record_field_load_result_n1506 = hxc_l_hit.hxc_previousY;
                  struct hxc_caxecraft_scenario_VoxelPoint hxc_l_tmp_call_result_n1508 = hxc_caxecraft_domain_World_coord(hxc_l_tmp_record_field_load_result_n1505, hxc_l_tmp_record_field_load_result_n1506, hxc_l_hit.hxc_previousZ);
                  struct hxc_caxecraft_scenario_VoxelPoint hxc_l_placement = hxc_l_tmp_call_result_n1508;
                  enum hxc_caxecraft_domain_BlockKind hxc_l_tmp_call_result_n1510 = hxc_caxecraft_gameplay_Inventory_selectedBlock(hxc_l_inventory);
                  enum hxc_caxecraft_domain_BlockKind hxc_l_selectedBlock = hxc_l_tmp_call_result_n1510;
                  struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_load_result_n1511 = hxc_l_inventory;
                  int32_t hxc_l_tmp_call_result_n1513 = hxc_caxecraft_gameplay_Inventory_countAt(hxc_l_tmp_load_result_n1511, hxc_l_inventory.hxc_selected);
                  bool hxc_l_hasItem = hxc_l_tmp_call_result_n1513 > 0;
                  int32_t hxc_l_tmp_load_result_n1514 = hxc_l_selectedMode;
                  hxc_string hxc_l_tmp_conditional_managed_result_n470 = { 0 };
                  if (hxc_l_tmp_load_result_n1514 == 1)
                  {
                    hxc_l_tmp_conditional_managed_result_n470 = hxc_l_selectedItemType;
                    if (hxc_string_retain(hxc_l_tmp_conditional_managed_result_n470) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                  }
                  else
                  {
                    hxc_l_tmp_conditional_managed_result_n470 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                    if (hxc_string_retain(hxc_l_tmp_conditional_managed_result_n470) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                  }
                  hxc_string hxc_l_tmp_conditional_managed_move_result_n1516 = hxc_l_tmp_conditional_managed_result_n470;
                  hxc_l_placementItemType = hxc_l_tmp_conditional_managed_move_result_n1516;
                  bool hxc_l_tmp_load_result_n1517 = hxc_l_hasItem;
                  bool hxc_l_tmp_short_circuit_result_n471 = !hxc_l_tmp_load_result_n1517;
                  if (!!hxc_l_tmp_load_result_n1517)
                  {
                    bool hxc_l_tmp_call_result_n1519 = hxc_caxecraft_domain_World_isPlaceable(hxc_l_selectedBlock);
                    hxc_l_tmp_short_circuit_result_n471 = !hxc_l_tmp_call_result_n1519;
                  }
                  bool hxc_l_tmp_short_circuit_load_result_n1520 = hxc_l_tmp_short_circuit_result_n471;
                  bool hxc_l_tmp_short_circuit_result_n472 = hxc_l_tmp_short_circuit_load_result_n1520;
                  if (!hxc_l_tmp_short_circuit_load_result_n1520)
                  {
                    struct hxc_caxecraft_domain_CharacterBody hxc_l_tmp_record_field_load_result_n1521 = hxc_l_character.hxc_body;
                    bool hxc_l_tmp_call_result_n1523 = hxc_caxecraft_domain_CharacterPhysics_canPlaceAt(hxc_l_tmp_record_field_load_result_n1521, hxc_l_placement);
                    hxc_l_tmp_short_circuit_result_n472 = !hxc_l_tmp_call_result_n1523;
                  }
                  bool hxc_l_tmp_short_circuit_load_result_n1524 = hxc_l_tmp_short_circuit_result_n472;
                  bool hxc_l_tmp_short_circuit_result_n473 = hxc_l_tmp_short_circuit_load_result_n1524;
                  if (!hxc_l_tmp_short_circuit_load_result_n1524)
                  {
                    int32_t hxc_l_tmp_load_result_n1525 = hxc_l_selectedMode;
                    bool hxc_l_tmp_short_circuit_result_n474 = hxc_l_tmp_load_result_n1525 == 1;
                    if (hxc_l_tmp_load_result_n1525 == 1)
                    {
                      bool hxc_l_tmp_string_null_equality_result_n475 = hxc_l_placementItemType.data == NULL;
                      hxc_l_tmp_short_circuit_result_n474 = hxc_l_tmp_string_null_equality_result_n475;
                    }
                    hxc_l_tmp_short_circuit_result_n473 = hxc_l_tmp_short_circuit_result_n474;
                  }
                  bool hxc_l_tmp_short_circuit_load_result_n1529 = hxc_l_tmp_short_circuit_result_n473;
                  bool hxc_l_tmp_short_circuit_result_n476 = hxc_l_tmp_short_circuit_load_result_n1529;
                  if (!hxc_l_tmp_short_circuit_load_result_n1529)
                  {
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1530 = hxc_l_session;
                    hxc_l_gc_roots[572] = (const void *)hxc_l_tmp_load_result_n1530;
                    if (hxc_l_tmp_load_result_n1530 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_scenario_VoxelPoint hxc_l_tmp_load_result_n1531 = hxc_l_placement;
                    enum hxc_caxecraft_domain_BlockKind hxc_l_tmp_load_result_n1532 = hxc_l_selectedBlock;
                    bool hxc_l_tmp_instance_call_result_n1534 = hxc_caxecraft_domain_GameSession_placeTerrain(hxc_l_tmp_load_result_n1530, hxc_l_tmp_load_result_n1531, hxc_l_tmp_load_result_n1532, hxc_l_placementItemType);
                    hxc_l_tmp_short_circuit_result_n476 = !hxc_l_tmp_instance_call_result_n1534;
                  }
                  if (hxc_l_tmp_short_circuit_result_n476)
                  {
                    bool hxc_l_tmp_load_result_n1536 = hxc_l_hasItem;
                    bool hxc_l_tmp_short_circuit_result_n477 = hxc_l_tmp_load_result_n1536;
                    if (hxc_l_tmp_load_result_n1536)
                    {
                      struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1537 = hxc_l_session;
                      hxc_l_gc_roots[573] = (const void *)hxc_l_tmp_load_result_n1537;
                      if (hxc_l_tmp_load_result_n1537 == NULL)
                      {
                        abort();
                      }
                      struct hxc_caxecraft_scenario_VoxelPoint hxc_l_tmp_load_result_n1538 = hxc_l_placement;
                      enum hxc_caxecraft_domain_BlockKind hxc_l_tmp_load_result_n1539 = hxc_l_selectedBlock;
                      bool hxc_l_tmp_instance_call_result_n1541 = hxc_caxecraft_domain_GameSession_rulesHaveRoomForBlockChange(hxc_l_tmp_load_result_n1537, hxc_l_tmp_load_result_n1538, hxc_l_tmp_load_result_n1539, hxc_l_placementItemType);
                      hxc_l_tmp_short_circuit_result_n477 = !hxc_l_tmp_instance_call_result_n1541;
                    }
                    if (hxc_l_tmp_short_circuit_result_n477)
                    {
                      struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n1543 = hxc_l_levelProblems;
                      hxc_l_tmp_static_call_argument_1_owner_n478 = (struct hxc_caxecraft_app_LevelProblem){ .hxc_tag = hxc_caxecraft_app_LevelProblem_RulesBusy };
                      struct hxc_caxecraft_app_LevelProblem hxc_l_tmp_static_call_argument_1_borrow_result_n1545 = hxc_l_tmp_static_call_argument_1_owner_n478;
                      hxc_string hxc_l_tmp_load_result_n1546 = hxc_l_levelLabel;
                      hxc_l_gc_roots[574] = (const void *)hxc_l_uiCatalog;
                      hxc_caxecraft_app_CaxecraftApp_showLevelProblem(hxc_l_tmp_load_result_n1543, hxc_l_tmp_static_call_argument_1_borrow_result_n1545, hxc_l_tmp_load_result_n1546, hxc_l_uiCatalog);
                      hxc_enum_d1b7194a_destroy(&hxc_l_tmp_static_call_argument_1_owner_n478);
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
                    struct hxc_caxecraft_app_TerrainRenderer *hxc_l_tmp_owned_class_field_address_n1548 = &(*hxc_l_self).hxc_terrainRenderer;
                    struct hxc_caxecraft_app_TerrainChunkCache *hxc_l_tmp_owned_class_field_address_n1549 = &(*hxc_l_tmp_owned_class_field_address_n1548).hxc_cache;
                    hxc_caxecraft_app_TerrainChunkCache_invalidate(hxc_l_tmp_owned_class_field_address_n1549, hxc_l_placement);
                    if (hxc_l_selectedMode == 1)
                    {
                      struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_call_result_n1553 = hxc_caxecraft_gameplay_Inventory_consumeSelected(hxc_l_inventory);
                      hxc_record_87f21908_destroy(&hxc_l_inventory);
                      hxc_l_inventory = hxc_l_tmp_call_result_n1553;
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
        bool hxc_l_tmp_call_result_n1557 = hxc_caxecraft_app_AppScreen_pausesSimulation(hxc_l_screen);
        if (!hxc_l_tmp_call_result_n1557)
        {
          struct hxc_array_ref *hxc_l_tmp_load_result_n1558 = hxc_l_itemDrops;
          double hxc_l_tmp_record_field_load_result_n1559 = hxc_l_character.hxc_body.hxc_x;
          double hxc_l_tmp_record_field_load_result_n1560 = hxc_l_character.hxc_body.hxc_y;
          bool hxc_l_tmp_call_result_n1562 = hxc_caxecraft_gameplay_ItemDrop_anyInRange(hxc_l_tmp_load_result_n1558, hxc_l_tmp_record_field_load_result_n1559, hxc_l_tmp_record_field_load_result_n1560, hxc_l_character.hxc_body.hxc_z);
          if (hxc_l_tmp_call_result_n1562)
          {
            struct hxc_array_ref *hxc_l_tmp_load_result_n1563 = hxc_l_itemDrops;
            struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_load_result_n1564 = hxc_l_inventory;
            double hxc_l_tmp_record_field_load_result_n1565 = hxc_l_character.hxc_body.hxc_x;
            double hxc_l_tmp_record_field_load_result_n1566 = hxc_l_character.hxc_body.hxc_y;
            struct hxc_caxecraft_gameplay_DropCollection hxc_l_tmp_call_result_n1568 = hxc_caxecraft_gameplay_ItemDrop_collectInRange(hxc_l_tmp_load_result_n1563, hxc_l_tmp_load_result_n1564, hxc_l_tmp_record_field_load_result_n1565, hxc_l_tmp_record_field_load_result_n1566, hxc_l_character.hxc_body.hxc_z);
            hxc_l_collection = hxc_l_tmp_call_result_n1568;
            struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owner_n480 = hxc_l_collection.hxc_inventory;
            if (hxc_record_87f21908_retain(&hxc_l_tmp_record_assignment_replacement_owner_n480) != HXC_STATUS_OK)
            {
              abort();
            }
            struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owned_load_result_n1570 = hxc_l_tmp_record_assignment_replacement_owner_n480;
            hxc_record_87f21908_destroy(&hxc_l_inventory);
            hxc_l_inventory = hxc_l_tmp_record_assignment_replacement_owned_load_result_n1570;
            struct hxc_array_ref *hxc_l_tmp_array_local_assignment_replacement_owner_n481 = hxc_l_collection.hxc_remaining;
            if (hxc_array_ref_retain(hxc_l_tmp_array_local_assignment_replacement_owner_n481) != HXC_STATUS_OK)
            {
              abort();
            }
            struct hxc_array_ref *hxc_l_tmp_array_local_assignment_replacement_owned_load_result_n1572 = hxc_l_tmp_array_local_assignment_replacement_owner_n481;
            if (hxc_array_ref_release(hxc_l_itemDrops) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_itemDrops = hxc_l_tmp_array_local_assignment_replacement_owned_load_result_n1572;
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
            hxc_record_4b0b3860_destroy(&hxc_l_collection);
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
        struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1592 = hxc_l_session;
        hxc_l_gc_roots[575] = (const void *)hxc_l_tmp_load_result_n1592;
        if (hxc_l_tmp_load_result_n1592 == NULL)
        {
          abort();
        }
        struct hxc_caxecraft_domain_GameView hxc_l_tmp_instance_call_result_n1593 = hxc_caxecraft_domain_GameSession_view(hxc_l_tmp_load_result_n1592);
        hxc_l_committedView = hxc_l_tmp_instance_call_result_n1593;
        if (!hxc_l_committedView.hxc_valid)
        {
          hxc_l_quit = true;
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
        struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1597 = hxc_l_session;
        hxc_l_gc_roots[576] = (const void *)hxc_l_tmp_load_result_n1597;
        hxc_l_gc_roots[577] = (const void *)hxc_l_levelView_h16c29e5b8478;
        struct hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget hxc_l_tmp_call_result_n1599 = hxc_caxecraft_app_CaxecraftApp_nearestAvailableInteraction(hxc_l_tmp_load_result_n1597, hxc_l_levelView_h16c29e5b8478);
        hxc_l_tmp_static_call_argument_0_owner_n484 = hxc_l_tmp_call_result_n1599;
        enum hxc_caxecraft_app_InteractionPrompt hxc_l_tmp_call_result_n1601 = hxc_caxecraft_app_CaxecraftApp_promptForAvailableInteraction(hxc_l_tmp_static_call_argument_0_owner_n484);
        hxc_l_availableInteractionPrompt = hxc_l_tmp_call_result_n1601;
        struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1602 = hxc_l_session;
        hxc_l_gc_roots[578] = (const void *)hxc_l_tmp_load_result_n1602;
        if (hxc_l_tmp_load_result_n1602 == NULL)
        {
          abort();
        }
        struct hxc_array_ref *hxc_l_tmp_instance_call_result_n1603 = hxc_caxecraft_domain_GameSession_actorControllerStateSnapshots(hxc_l_tmp_load_result_n1602);
        hxc_l_presentationActorPhases = hxc_l_tmp_instance_call_result_n1603;
        struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1604 = hxc_l_session;
        hxc_l_gc_roots[579] = (const void *)hxc_l_tmp_load_result_n1604;
        struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1605 = hxc_l_levelView_h16c29e5b8478;
        hxc_l_gc_roots[580] = (const void *)hxc_l_tmp_load_result_n1605;
        struct hxc_array_ref *hxc_l_tmp_call_result_n1607 = hxc_caxecraft_app_EnemyRoster_observeEnemies(hxc_l_tmp_load_result_n1604, hxc_l_tmp_load_result_n1605, hxc_l_presentationActorPhases);
        hxc_l_presentationEnemies = hxc_l_tmp_call_result_n1607;
        struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1608 = hxc_l_session;
        hxc_l_gc_roots[581] = (const void *)hxc_l_tmp_load_result_n1608;
        struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1609 = hxc_l_levelView_h16c29e5b8478;
        hxc_l_gc_roots[582] = (const void *)hxc_l_tmp_load_result_n1609;
        bool hxc_l_tmp_call_result_n1611 = hxc_caxecraft_app_CaxecraftApp_dialogueActorsAreValid(hxc_l_tmp_load_result_n1608, hxc_l_tmp_load_result_n1609, hxc_l_presentationActorPhases);
        bool hxc_l_tmp_short_circuit_result_n487 = !hxc_l_tmp_call_result_n1611;
        if (!!hxc_l_tmp_call_result_n1611)
        {
          bool hxc_l_tmp_array_reference_equality_result_n488 = hxc_l_presentationEnemies == NULL;
          hxc_l_tmp_short_circuit_result_n487 = hxc_l_tmp_array_reference_equality_result_n488;
        }
        if (hxc_l_tmp_short_circuit_result_n487)
        {
          hxc_l_quit = true;
        }
        bool hxc_l_tmp_array_reference_equality_result_n489 = hxc_l_presentationEnemies == NULL;
        bool hxc_l_tmp_array_reference_equality_result_result_n1616 = hxc_l_tmp_array_reference_equality_result_n489;
        struct hxc_array_ref *hxc_l_tmp_conditional_managed_result_n490 = { 0 };
        if (hxc_l_tmp_array_reference_equality_result_result_n1616)
        {
          struct hxc_array_ref *hxc_l_tmp_array_create_result_n1617 = NULL;
          if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(struct hxc_caxecraft_app_EnemyObservation), _Alignof(struct hxc_caxecraft_app_EnemyObservation), NULL, hxc_array_d2712f07_element_copy, hxc_array_d2712f07_element_assign, hxc_array_d2712f07_element_destroy }, &hxc_l_tmp_array_create_result_n1617) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_l_tmp_conditional_managed_result_n490 = hxc_l_tmp_array_create_result_n1617;
        }
        else
        {
          hxc_l_tmp_conditional_managed_result_n490 = hxc_l_presentationEnemies;
          if (hxc_array_ref_retain(hxc_l_tmp_conditional_managed_result_n490) != HXC_STATUS_OK)
          {
            abort();
          }
        }
        struct hxc_array_ref *hxc_l_tmp_conditional_managed_move_result_n1619 = hxc_l_tmp_conditional_managed_result_n490;
        if (hxc_array_ref_release(hxc_l_enemies) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_enemies = hxc_l_tmp_conditional_managed_move_result_n1619;
        struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1620 = hxc_l_session;
        hxc_l_gc_roots[583] = (const void *)hxc_l_tmp_load_result_n1620;
        hxc_l_gc_roots[584] = (const void *)hxc_l_levelView_h16c29e5b8478;
        struct hxc_array_ref *hxc_l_tmp_call_result_n1622 = hxc_caxecraft_app_CaxecraftApp_dialogueActorSnapshots(hxc_l_tmp_load_result_n1620, hxc_l_levelView_h16c29e5b8478);
        hxc_l_dialogueActors = hxc_l_tmp_call_result_n1622;
        int32_t hxc_l_completedTicks = hxc_l_committedView.hxc_completedTicks;
        if (hxc_l_resetMotionThisFrame)
        {
          struct hxc_caxecraft_app_MotionHistory hxc_l_tmp_call_result_n1626 = hxc_caxecraft_app_MotionInterpolation_start(hxc_l_character.hxc_body);
          hxc_l_motionHistory = hxc_l_tmp_call_result_n1626;
        }
        struct hxc_caxecraft_app_MotionHistory hxc_l_tmp_load_result_n1627 = hxc_l_motionHistory;
        struct hxc_caxecraft_app_RenderPosition hxc_l_tmp_call_result_n1629 = hxc_caxecraft_app_MotionInterpolation_sample(hxc_l_tmp_load_result_n1627, hxc_l_accumulator, 0.05);
        struct hxc_caxecraft_app_RenderPosition hxc_l_renderPosition = hxc_l_tmp_call_result_n1629;
        double hxc_l_tmp_record_field_load_result_n1630 = hxc_l_renderPosition.hxc_x;
        double hxc_l_tmp_record_field_load_result_n1631 = hxc_l_renderPosition.hxc_y;
        struct hxc_caxecraft_domain_CharacterBody hxc_l_tmp_call_result_n1633 = hxc_caxecraft_domain_CharacterPhysics_body(hxc_l_tmp_record_field_load_result_n1630, hxc_l_tmp_record_field_load_result_n1631, hxc_l_renderPosition.hxc_z);
        struct hxc_caxecraft_domain_CharacterBody hxc_l_presentationBody = hxc_l_tmp_call_result_n1633;
        struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1634 = hxc_l_session;
        hxc_l_gc_roots[585] = (const void *)hxc_l_tmp_load_result_n1634;
        if (hxc_l_tmp_load_result_n1634 == NULL)
        {
          abort();
        }
        enum hxc_caxecraft_domain_PlayerCameraMode hxc_l_tmp_load_result_n1635 = hxc_l_cameraMode;
        struct hxc_caxecraft_domain_CharacterBody hxc_l_tmp_load_result_n1636 = hxc_l_presentationBody;
        double hxc_l_tmp_load_result_n1637 = hxc_l_lookX;
        double hxc_l_tmp_load_result_n1638 = hxc_l_lookY;
        struct hxc_caxecraft_domain_PlayerCameraView hxc_l_tmp_instance_call_result_n1640 = hxc_caxecraft_domain_GameSession_playerCamera(hxc_l_tmp_load_result_n1634, hxc_l_tmp_load_result_n1635, hxc_l_tmp_load_result_n1636, hxc_l_tmp_load_result_n1637, hxc_l_tmp_load_result_n1638, hxc_l_lookZ);
        struct hxc_caxecraft_domain_PlayerCameraView hxc_l_cameraView = hxc_l_tmp_instance_call_result_n1640;
        double hxc_l_eyeX = hxc_l_cameraView.hxc_positionX;
        double hxc_l_eyeY = hxc_l_cameraView.hxc_positionY;
        double hxc_l_eyeZ = hxc_l_cameraView.hxc_positionZ;
        double hxc_l_tmp_load_result_n1644 = hxc_l_eyeX;
        double hxc_l_tmp_load_result_n1645 = hxc_l_eyeY;
        struct Vector3 hxc_l_this1_h3d529d3bfad9 = (struct Vector3){ .x = (float)hxc_l_tmp_load_result_n1644, .y = (float)hxc_l_tmp_load_result_n1645, .z = (float)hxc_l_eyeZ };
        double hxc_l_y_h6e5997bac780 = hxc_l_cameraView.hxc_targetY;
        double hxc_l_z_he9156bd2a418 = hxc_l_cameraView.hxc_targetZ;
        struct Vector3 hxc_l_tmp_load_result_n1650 = hxc_l_this1_h3d529d3bfad9;
        double hxc_l_tmp_record_field_load_result_n1651 = hxc_l_cameraView.hxc_targetX;
        double hxc_l_tmp_load_result_n1652 = hxc_l_y_h6e5997bac780;
        struct Camera3D hxc_l_camera = (struct Camera3D){ .position = hxc_l_tmp_load_result_n1650, .target = (struct Vector3){ .x = (float)hxc_l_tmp_record_field_load_result_n1651, .y = (float)hxc_l_tmp_load_result_n1652, .z = (float)hxc_l_z_he9156bd2a418 }, .up = (struct Vector3){ .x = (float)0.0, .y = (float)1.0, .z = (float)0.0 }, .fovy = (float)70.0, .projection = 0 };
        BeginDrawing();
        if (hxc_l_onTitle)
        {
          hxc_string hxc_l_locale1_h7ca317282df3 = { 0 };
          switch (hxc_l_locale) {
            case 0:
              {
                hxc_l_locale1_h7ca317282df3 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                if (hxc_string_retain(hxc_l_locale1_h7ca317282df3) != HXC_STATUS_OK)
                {
                  abort();
                }
                break;
              }
            case 1:
              {
                hxc_l_locale1_h7ca317282df3 = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                if (hxc_string_retain(hxc_l_locale1_h7ca317282df3) != HXC_STATUS_OK)
                {
                  abort();
                }
                break;
              }
            default:
              {
                hxc_l_locale1_h7ca317282df3 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                if (hxc_string_retain(hxc_l_locale1_h7ca317282df3) != HXC_STATUS_OK)
                {
                  abort();
                }
                break;
              }
          }
          hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n1659 = hxc_l_locale1_h7ca317282df3;
          hxc_l_tmp_managed_flow_owner_n504 = hxc_l_tmp_managed_flow_carrier_move_result_n1659;
          struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1660 = hxc_l_levelView_h16c29e5b8478;
          hxc_l_gc_roots[586] = (const void *)hxc_l_tmp_load_result_n1660;
          if (hxc_l_tmp_load_result_n1660 == NULL)
          {
            abort();
          }
          struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n1661 = (*hxc_l_tmp_load_result_n1660).hxc_levelPresentation;
          hxc_l_gc_roots[587] = (const void *)hxc_l_tmp_class_field_load_result_n1661;
          if (hxc_l_tmp_class_field_load_result_n1661 == NULL)
          {
            abort();
          }
          hxc_string hxc_l_tmp_instance_call_result_n1663 = hxc_caxecraft_content_RuntimeLevelPresentation_message(hxc_l_tmp_class_field_load_result_n1661, (hxc_string){ (const uint8_t *)"adventure_tagline", 17, true, NULL }, hxc_l_tmp_managed_flow_owner_n504);
          hxc_l_adventureTagline = hxc_l_tmp_instance_call_result_n1663;
          int32_t hxc_l_tmp_native_call_result_n1664 = GetScreenWidth();
          int32_t hxc_l_width_h7a28a4375ef5 = (int32_t)hxc_l_tmp_native_call_result_n1664;
          int32_t hxc_l_tmp_native_call_result_n1665 = GetScreenHeight();
          int32_t hxc_l_height_hf4baca4445ef = (int32_t)hxc_l_tmp_native_call_result_n1665;
          if (hxc_l_titleTextureReady)
          {
            struct Color hxc_l_this1_h6e81aafd04de = (struct Color){ .r = 255, .g = 255, .b = 255, .a = 255 };
            struct Texture hxc_l_tmp_load_result_n1668 = hxc_l_titleTexture;
            double hxc_l_imageAspect = hxc_f64_divide_zero_safe((double)(int32_t)hxc_l_tmp_load_result_n1668.width, (double)(int32_t)hxc_l_titleTexture.height);
            int32_t hxc_l_tmp_load_result_n1672 = hxc_l_width_h7a28a4375ef5;
            double hxc_l_screenAspect = hxc_f64_divide_zero_safe((double)hxc_l_tmp_load_result_n1672, (double)hxc_l_height_hf4baca4445ef);
            double hxc_l_sourceX = 0.0;
            double hxc_l_sourceY = 0.0;
            double hxc_l_sourceWidth = (double)(int32_t)hxc_l_titleTexture.width;
            double hxc_l_sourceHeight = (double)(int32_t)hxc_l_titleTexture.height;
            double hxc_l_tmp_load_result_n1678 = hxc_l_screenAspect;
            if (hxc_l_tmp_load_result_n1678 > hxc_l_imageAspect)
            {
              struct Texture hxc_l_tmp_load_result_n1680 = hxc_l_titleTexture;
              hxc_l_sourceHeight = hxc_f64_divide_zero_safe((double)(int32_t)hxc_l_tmp_load_result_n1680.width, hxc_l_screenAspect);
              struct Texture hxc_l_tmp_load_result_n1683 = hxc_l_titleTexture;
              hxc_l_sourceY = ((double)(int32_t)hxc_l_tmp_load_result_n1683.height - hxc_l_sourceHeight) * 0.5;
            }
            else
            {
              struct Texture hxc_l_tmp_load_result_n1686 = hxc_l_titleTexture;
              hxc_l_sourceWidth = (double)(int32_t)hxc_l_tmp_load_result_n1686.height * hxc_l_screenAspect;
              struct Texture hxc_l_tmp_load_result_n1689 = hxc_l_titleTexture;
              hxc_l_sourceX = ((double)(int32_t)hxc_l_tmp_load_result_n1689.width - hxc_l_sourceWidth) * 0.5;
            }
            struct Texture hxc_l_tmp_load_result_n1692 = hxc_l_titleTexture;
            double hxc_l_tmp_load_result_n1693 = hxc_l_sourceX;
            double hxc_l_tmp_load_result_n1694 = hxc_l_sourceY;
            double hxc_l_tmp_load_result_n1695 = hxc_l_sourceWidth;
            double hxc_l_tmp_load_result_n1696 = hxc_l_sourceHeight;
            int32_t hxc_l_tmp_load_result_n1698 = hxc_l_width_h7a28a4375ef5;
            int32_t hxc_l_tmp_load_result_n1699 = hxc_l_height_hf4baca4445ef;
            DrawTexturePro(hxc_l_tmp_load_result_n1692, (struct Rectangle){ .x = (float)hxc_l_tmp_load_result_n1693, .y = (float)hxc_l_tmp_load_result_n1694, .width = (float)hxc_l_tmp_load_result_n1695, .height = (float)hxc_l_tmp_load_result_n1696 }, (struct Rectangle){ .x = (float)0.0, .y = (float)0.0, .width = (float)((double)hxc_l_tmp_load_result_n1698 + 0.0), .height = (float)((double)hxc_l_tmp_load_result_n1699 + 0.0) }, (struct Vector2){ .x = (float)0.0, .y = (float)0.0 }, (float)0.0, hxc_l_this1_h6e81aafd04de);
          }
          else
          {
            ClearBackground((struct Color){ .r = 126, .g = 190, .b = 201, .a = 255 });
          }
          struct Color hxc_l_this1_hd778135aada2 = (struct Color){ .r = 4, .g = 14, .b = 23, .a = 132 };
          int32_t hxc_l_tmp_load_result_n1705 = hxc_l_width_h7a28a4375ef5;
          int32_t hxc_l_tmp_load_result_n1706 = hxc_l_height_hf4baca4445ef;
          DrawRectangle((int32_t)0, (int32_t)0, (int32_t)hxc_l_tmp_load_result_n1705, (int32_t)hxc_l_tmp_load_result_n1706, hxc_l_this1_hd778135aada2);
          if (hxc_l_wordmarkTextureReady)
          {
            int32_t hxc_l_centerX = hxc_l_width_h7a28a4375ef5 / 2;
            struct Color hxc_l_this1_hcaada3c33f11 = (struct Color){ .r = 255, .g = 255, .b = 255, .a = 255 };
            double hxc_l_scale = hxc_f64_divide_zero_safe((double)560, (double)(int32_t)hxc_l_wordmarkTexture.width);
            double hxc_l_heightScale = hxc_f64_divide_zero_safe((double)132, (double)(int32_t)hxc_l_wordmarkTexture.height);
            double hxc_l_tmp_load_result_n1715 = hxc_l_heightScale;
            if (hxc_l_tmp_load_result_n1715 < hxc_l_scale)
            {
              hxc_l_scale = hxc_l_heightScale;
            }
            struct Texture hxc_l_tmp_load_result_n1718 = hxc_l_wordmarkTexture;
            double hxc_l_width_h78d8c12c5708 = (double)(int32_t)hxc_l_tmp_load_result_n1718.width * hxc_l_scale;
            struct Texture hxc_l_tmp_load_result_n1721 = hxc_l_wordmarkTexture;
            double hxc_l_height_h2a5a60ea2caf = (double)(int32_t)hxc_l_tmp_load_result_n1721.height * hxc_l_scale;
            double hxc_l_width1 = (double)(int32_t)hxc_l_wordmarkTexture.width + 0.0;
            double hxc_l_height1 = (double)(int32_t)hxc_l_wordmarkTexture.height + 0.0;
            struct Texture hxc_l_tmp_load_result_n1728 = hxc_l_wordmarkTexture;
            double hxc_l_tmp_load_result_n1729 = hxc_l_width1;
            double hxc_l_tmp_load_result_n1730 = hxc_l_height1;
            int32_t hxc_l_tmp_load_result_n1732 = hxc_l_centerX;
            double hxc_l_tmp_load_result_n1733 = hxc_l_width_h78d8c12c5708;
            double hxc_l_tmp_load_result_n1734 = hxc_l_width_h78d8c12c5708;
            double hxc_l_tmp_load_result_n1735 = hxc_l_height_h2a5a60ea2caf;
            DrawTexturePro(hxc_l_tmp_load_result_n1728, (struct Rectangle){ .x = (float)0.0, .y = (float)0.0, .width = (float)hxc_l_tmp_load_result_n1729, .height = (float)hxc_l_tmp_load_result_n1730 }, (struct Rectangle){ .x = (float)((double)hxc_l_tmp_load_result_n1732 - hxc_l_tmp_load_result_n1733 * 0.5), .y = (float)28.0, .width = (float)hxc_l_tmp_load_result_n1734, .height = (float)hxc_l_tmp_load_result_n1735 }, (struct Vector2){ .x = (float)0.0, .y = (float)0.0 }, (float)0.0, hxc_l_this1_hcaada3c33f11);
          }
          else
          {
            int32_t hxc_l_x_h9368da1e5381 = hxc_i32_subtract_wrapping(hxc_l_width_h7a28a4375ef5 / 2, 92);
            struct Color hxc_l_this1_h2783486c4889 = (struct Color){ .r = 242, .g = 249, .b = 245, .a = 255 };
            struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n1741 = hxc_l_uiCatalog;
            hxc_l_gc_roots[588] = (const void *)hxc_l_tmp_load_result_n1741;
            if (hxc_l_tmp_load_result_n1741 == NULL)
            {
              abort();
            }
            hxc_string hxc_l_tmp_instance_call_result_n1743 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_tmp_load_result_n1741, hxc_l_locale, (hxc_string){ (const uint8_t *)"title_fallback", 14, true, NULL });
            hxc_l_tmp_cstring_arg_owner_owner_n526 = hxc_l_tmp_instance_call_result_n1743;
            hxc_string hxc_l_tmp_cstring_arg_owner_borrow_result_n1744 = hxc_l_tmp_cstring_arg_owner_owner_n526;
            int32_t hxc_l_tmp_load_result_n1745 = hxc_l_x_h9368da1e5381;
            struct Color hxc_l_tmp_load_result_n1746 = hxc_l_this1_h2783486c4889;
            hxc_call_cstring hxc_l_tmp_string_prepare_cstring_result_n1747 = HXC_CALL_CSTRING_INITIALIZER;
            if (hxc_string_prepare_call_cstring(&hxc_l_tmp_cstring_arg_owner_borrow_result_n1744, hxc_default_allocator(), &hxc_l_tmp_string_prepare_cstring_result_n1747) != HXC_STATUS_OK)
            {
              abort();
            }
            DrawText(hxc_l_tmp_string_prepare_cstring_result_n1747.data, (int32_t)hxc_l_tmp_load_result_n1745, (int32_t)52, (int32_t)34, hxc_l_tmp_load_result_n1746);
            if (hxc_call_cstring_dispose(&hxc_l_tmp_string_prepare_cstring_result_n1747) != HXC_STATUS_OK)
            {
              abort();
            }
            if (hxc_string_release(&hxc_l_tmp_cstring_arg_owner_owner_n526) != HXC_STATUS_OK)
            {
              abort();
            }
          }
          int32_t hxc_l_firstTop = hxc_i32_subtract_wrapping(hxc_l_height_hf4baca4445ef, 293);
          int32_t hxc_l_left_h14df5071081c = hxc_i32_subtract_wrapping(hxc_l_width_h7a28a4375ef5 / 2, 180);
          if (hxc_l_selectedMode == 0)
          {
            struct Color hxc_l_this1_h1cf4c2c7e743 = (struct Color){ .r = 16, .g = 88, .b = 102, .a = 232 };
            int32_t hxc_l_tmp_load_result_n1752 = hxc_l_left_h14df5071081c;
            int32_t hxc_l_tmp_load_result_n1753 = hxc_l_firstTop;
            DrawRectangle((int32_t)hxc_l_tmp_load_result_n1752, (int32_t)hxc_l_tmp_load_result_n1753, (int32_t)360, (int32_t)54, hxc_l_this1_h1cf4c2c7e743);
            struct Color hxc_l_this1_h3d7544384335 = (struct Color){ .r = 255, .g = 190, .b = 55, .a = 255 };
            int32_t hxc_l_tmp_load_result_n1756 = hxc_l_left_h14df5071081c;
            int32_t hxc_l_tmp_load_result_n1757 = hxc_l_firstTop;
            DrawRectangleLines((int32_t)hxc_l_tmp_load_result_n1756, (int32_t)hxc_l_tmp_load_result_n1757, (int32_t)360, (int32_t)54, hxc_l_this1_h3d7544384335);
          }
          else
          {
            struct Color hxc_l_this1_ha766a8539814 = (struct Color){ .r = 6, .g = 26, .b = 36, .a = 218 };
            int32_t hxc_l_tmp_load_result_n1760 = hxc_l_left_h14df5071081c;
            int32_t hxc_l_tmp_load_result_n1761 = hxc_l_firstTop;
            DrawRectangle((int32_t)hxc_l_tmp_load_result_n1760, (int32_t)hxc_l_tmp_load_result_n1761, (int32_t)360, (int32_t)54, hxc_l_this1_ha766a8539814);
            struct Color hxc_l_this1_h48d60493afa1 = (struct Color){ .r = 92, .g = 194, .b = 188, .a = 255 };
            int32_t hxc_l_tmp_load_result_n1764 = hxc_l_left_h14df5071081c;
            int32_t hxc_l_tmp_load_result_n1765 = hxc_l_firstTop;
            DrawRectangleLines((int32_t)hxc_l_tmp_load_result_n1764, (int32_t)hxc_l_tmp_load_result_n1765, (int32_t)360, (int32_t)54, hxc_l_this1_h48d60493afa1);
          }
          struct Color hxc_l_this1_h35e8c82fbc4f = (struct Color){ .r = 242, .g = 249, .b = 245, .a = 255 };
          struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n1768 = hxc_l_uiCatalog;
          hxc_l_gc_roots[589] = (const void *)hxc_l_tmp_load_result_n1768;
          if (hxc_l_tmp_load_result_n1768 == NULL)
          {
            abort();
          }
          hxc_string hxc_l_tmp_instance_call_result_n1770 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_tmp_load_result_n1768, hxc_l_locale, (hxc_string){ (const uint8_t *)"menu_creative", 13, true, NULL });
          hxc_l_tmp_cstring_arg_owner_owner_n534 = hxc_l_tmp_instance_call_result_n1770;
          hxc_string hxc_l_tmp_cstring_arg_owner_borrow_result_n1771 = hxc_l_tmp_cstring_arg_owner_owner_n534;
          int32_t hxc_l_tmp_load_result_n1772 = hxc_l_left_h14df5071081c;
          int32_t hxc_l_tmp_load_result_n1773 = hxc_l_firstTop;
          struct Color hxc_l_tmp_load_result_n1774 = hxc_l_this1_h35e8c82fbc4f;
          hxc_call_cstring hxc_l_tmp_string_prepare_cstring_result_n1775 = HXC_CALL_CSTRING_INITIALIZER;
          if (hxc_string_prepare_call_cstring(&hxc_l_tmp_cstring_arg_owner_borrow_result_n1771, hxc_default_allocator(), &hxc_l_tmp_string_prepare_cstring_result_n1775) != HXC_STATUS_OK)
          {
            abort();
          }
          DrawText(hxc_l_tmp_string_prepare_cstring_result_n1775.data, (int32_t)hxc_i32_add_wrapping(hxc_l_tmp_load_result_n1772, 28), (int32_t)hxc_i32_add_wrapping(hxc_l_tmp_load_result_n1773, 16), (int32_t)21, hxc_l_tmp_load_result_n1774);
          if (hxc_call_cstring_dispose(&hxc_l_tmp_string_prepare_cstring_result_n1775) != HXC_STATUS_OK)
          {
            abort();
          }
          int32_t hxc_l_top_hb489dac358f1 = hxc_i32_add_wrapping(hxc_i32_add_wrapping(hxc_l_firstTop, 54), 14);
          int32_t hxc_l_left_h60f23787e725 = hxc_i32_subtract_wrapping(hxc_l_width_h7a28a4375ef5 / 2, 180);
          if (hxc_l_selectedMode == 1)
          {
            struct Color hxc_l_this1_h73d81c9640cd = (struct Color){ .r = 16, .g = 88, .b = 102, .a = 232 };
            int32_t hxc_l_tmp_load_result_n1780 = hxc_l_left_h60f23787e725;
            int32_t hxc_l_tmp_load_result_n1781 = hxc_l_top_hb489dac358f1;
            DrawRectangle((int32_t)hxc_l_tmp_load_result_n1780, (int32_t)hxc_l_tmp_load_result_n1781, (int32_t)360, (int32_t)54, hxc_l_this1_h73d81c9640cd);
            struct Color hxc_l_this1_hdf0e15a01715 = (struct Color){ .r = 255, .g = 190, .b = 55, .a = 255 };
            int32_t hxc_l_tmp_load_result_n1784 = hxc_l_left_h60f23787e725;
            int32_t hxc_l_tmp_load_result_n1785 = hxc_l_top_hb489dac358f1;
            DrawRectangleLines((int32_t)hxc_l_tmp_load_result_n1784, (int32_t)hxc_l_tmp_load_result_n1785, (int32_t)360, (int32_t)54, hxc_l_this1_hdf0e15a01715);
          }
          else
          {
            struct Color hxc_l_this1_h132082b063c2 = (struct Color){ .r = 6, .g = 26, .b = 36, .a = 218 };
            int32_t hxc_l_tmp_load_result_n1788 = hxc_l_left_h60f23787e725;
            int32_t hxc_l_tmp_load_result_n1789 = hxc_l_top_hb489dac358f1;
            DrawRectangle((int32_t)hxc_l_tmp_load_result_n1788, (int32_t)hxc_l_tmp_load_result_n1789, (int32_t)360, (int32_t)54, hxc_l_this1_h132082b063c2);
            struct Color hxc_l_this1_h7fd0dc6966e0 = (struct Color){ .r = 92, .g = 194, .b = 188, .a = 255 };
            int32_t hxc_l_tmp_load_result_n1792 = hxc_l_left_h60f23787e725;
            int32_t hxc_l_tmp_load_result_n1793 = hxc_l_top_hb489dac358f1;
            DrawRectangleLines((int32_t)hxc_l_tmp_load_result_n1792, (int32_t)hxc_l_tmp_load_result_n1793, (int32_t)360, (int32_t)54, hxc_l_this1_h7fd0dc6966e0);
          }
          struct Color hxc_l_this1_hd6b515c1c7ae = (struct Color){ .r = 242, .g = 249, .b = 245, .a = 255 };
          struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n1796 = hxc_l_uiCatalog;
          hxc_l_gc_roots[590] = (const void *)hxc_l_tmp_load_result_n1796;
          if (hxc_l_tmp_load_result_n1796 == NULL)
          {
            abort();
          }
          hxc_string hxc_l_tmp_instance_call_result_n1798 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_tmp_load_result_n1796, hxc_l_locale, (hxc_string){ (const uint8_t *)"menu_adventure", 14, true, NULL });
          hxc_l_tmp_cstring_arg_owner_owner_n542 = hxc_l_tmp_instance_call_result_n1798;
          hxc_string hxc_l_tmp_cstring_arg_owner_borrow_result_n1799 = hxc_l_tmp_cstring_arg_owner_owner_n542;
          int32_t hxc_l_tmp_load_result_n1800 = hxc_l_left_h60f23787e725;
          int32_t hxc_l_tmp_load_result_n1801 = hxc_l_top_hb489dac358f1;
          struct Color hxc_l_tmp_load_result_n1802 = hxc_l_this1_hd6b515c1c7ae;
          hxc_call_cstring hxc_l_tmp_string_prepare_cstring_result_n1803 = HXC_CALL_CSTRING_INITIALIZER;
          if (hxc_string_prepare_call_cstring(&hxc_l_tmp_cstring_arg_owner_borrow_result_n1799, hxc_default_allocator(), &hxc_l_tmp_string_prepare_cstring_result_n1803) != HXC_STATUS_OK)
          {
            abort();
          }
          DrawText(hxc_l_tmp_string_prepare_cstring_result_n1803.data, (int32_t)hxc_i32_add_wrapping(hxc_l_tmp_load_result_n1800, 28), (int32_t)hxc_i32_add_wrapping(hxc_l_tmp_load_result_n1801, 16), (int32_t)21, hxc_l_tmp_load_result_n1802);
          if (hxc_call_cstring_dispose(&hxc_l_tmp_string_prepare_cstring_result_n1803) != HXC_STATUS_OK)
          {
            abort();
          }
          int32_t hxc_l_top_h0e11bf72e5dc = hxc_i32_add_wrapping(hxc_l_firstTop, 136);
          int32_t hxc_l_left_h6b9d2a04ea2c = hxc_i32_subtract_wrapping(hxc_l_width_h7a28a4375ef5 / 2, 180);
          struct Color hxc_l_this1_h14ae9059ece7 = (struct Color){ .r = 6, .g = 26, .b = 36, .a = 218 };
          int32_t hxc_l_tmp_load_result_n1807 = hxc_l_left_h6b9d2a04ea2c;
          int32_t hxc_l_tmp_load_result_n1808 = hxc_l_top_h0e11bf72e5dc;
          DrawRectangle((int32_t)hxc_l_tmp_load_result_n1807, (int32_t)hxc_l_tmp_load_result_n1808, (int32_t)360, (int32_t)54, hxc_l_this1_h14ae9059ece7);
          struct Color hxc_l_this1_h91f3cef5fae4 = (struct Color){ .r = 92, .g = 194, .b = 188, .a = 255 };
          int32_t hxc_l_tmp_load_result_n1811 = hxc_l_left_h6b9d2a04ea2c;
          int32_t hxc_l_tmp_load_result_n1812 = hxc_l_top_h0e11bf72e5dc;
          DrawRectangleLines((int32_t)hxc_l_tmp_load_result_n1811, (int32_t)hxc_l_tmp_load_result_n1812, (int32_t)360, (int32_t)54, hxc_l_this1_h91f3cef5fae4);
          struct Color hxc_l_this1_h223cf3014303 = (struct Color){ .r = 242, .g = 249, .b = 245, .a = 255 };
          struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n1815 = hxc_l_uiCatalog;
          hxc_l_gc_roots[591] = (const void *)hxc_l_tmp_load_result_n1815;
          if (hxc_l_tmp_load_result_n1815 == NULL)
          {
            abort();
          }
          hxc_string hxc_l_tmp_instance_call_result_n1817 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_tmp_load_result_n1815, hxc_l_locale, (hxc_string){ (const uint8_t *)"menu_editor", 11, true, NULL });
          hxc_l_tmp_cstring_arg_owner_owner_n548 = hxc_l_tmp_instance_call_result_n1817;
          hxc_string hxc_l_tmp_cstring_arg_owner_borrow_result_n1818 = hxc_l_tmp_cstring_arg_owner_owner_n548;
          int32_t hxc_l_tmp_load_result_n1819 = hxc_l_left_h6b9d2a04ea2c;
          int32_t hxc_l_tmp_load_result_n1820 = hxc_l_top_h0e11bf72e5dc;
          struct Color hxc_l_tmp_load_result_n1821 = hxc_l_this1_h223cf3014303;
          hxc_call_cstring hxc_l_tmp_string_prepare_cstring_result_n1822 = HXC_CALL_CSTRING_INITIALIZER;
          if (hxc_string_prepare_call_cstring(&hxc_l_tmp_cstring_arg_owner_borrow_result_n1818, hxc_default_allocator(), &hxc_l_tmp_string_prepare_cstring_result_n1822) != HXC_STATUS_OK)
          {
            abort();
          }
          DrawText(hxc_l_tmp_string_prepare_cstring_result_n1822.data, (int32_t)hxc_i32_add_wrapping(hxc_l_tmp_load_result_n1819, 28), (int32_t)hxc_i32_add_wrapping(hxc_l_tmp_load_result_n1820, 16), (int32_t)21, hxc_l_tmp_load_result_n1821);
          if (hxc_call_cstring_dispose(&hxc_l_tmp_string_prepare_cstring_result_n1822) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_string hxc_l_tmp_call_result_n1824 = hxc_caxecraft_input_ControlPrompts_menuInstructionsMessage(hxc_l_promptDevice);
          hxc_l_message_h3cd9bace8849 = hxc_l_tmp_call_result_n1824;
          int32_t hxc_l_x_hfd3da5d0c2c7 = hxc_i32_subtract_wrapping(hxc_l_width_h7a28a4375ef5 / 2, 330);
          struct Color hxc_l_this1_hd9ff2abb5528 = (struct Color){ .r = 229, .g = 241, .b = 235, .a = 255 };
          struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n1827 = hxc_l_uiCatalog;
          hxc_l_gc_roots[592] = (const void *)hxc_l_tmp_load_result_n1827;
          if (hxc_l_tmp_load_result_n1827 == NULL)
          {
            abort();
          }
          int32_t hxc_l_tmp_load_result_n1828 = hxc_l_locale;
          hxc_string hxc_l_tmp_instance_call_result_n1830 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_tmp_load_result_n1827, hxc_l_tmp_load_result_n1828, hxc_l_message_h3cd9bace8849);
          hxc_l_tmp_cstring_arg_owner_owner_n552 = hxc_l_tmp_instance_call_result_n1830;
          hxc_string hxc_l_tmp_cstring_arg_owner_borrow_result_n1831 = hxc_l_tmp_cstring_arg_owner_owner_n552;
          int32_t hxc_l_tmp_load_result_n1832 = hxc_l_x_hfd3da5d0c2c7;
          int32_t hxc_l_tmp_load_result_n1833 = hxc_l_height_hf4baca4445ef;
          struct Color hxc_l_tmp_load_result_n1834 = hxc_l_this1_hd9ff2abb5528;
          hxc_call_cstring hxc_l_tmp_string_prepare_cstring_result_n1835 = HXC_CALL_CSTRING_INITIALIZER;
          if (hxc_string_prepare_call_cstring(&hxc_l_tmp_cstring_arg_owner_borrow_result_n1831, hxc_default_allocator(), &hxc_l_tmp_string_prepare_cstring_result_n1835) != HXC_STATUS_OK)
          {
            abort();
          }
          DrawText(hxc_l_tmp_string_prepare_cstring_result_n1835.data, (int32_t)hxc_l_tmp_load_result_n1832, (int32_t)hxc_i32_subtract_wrapping(hxc_l_tmp_load_result_n1833, 58), (int32_t)16, hxc_l_tmp_load_result_n1834);
          if (hxc_call_cstring_dispose(&hxc_l_tmp_string_prepare_cstring_result_n1835) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_string hxc_l_tmp_call_result_n1837 = hxc_caxecraft_input_ControlPrompts_controlsMessage(hxc_l_promptDevice);
          hxc_l_message_hb2a329fddf3c = hxc_l_tmp_call_result_n1837;
          struct Color hxc_l_this1_h213b061adc25 = (struct Color){ .r = 142, .g = 210, .b = 205, .a = 255 };
          struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n1839 = hxc_l_uiCatalog;
          hxc_l_gc_roots[593] = (const void *)hxc_l_tmp_load_result_n1839;
          if (hxc_l_tmp_load_result_n1839 == NULL)
          {
            abort();
          }
          int32_t hxc_l_tmp_load_result_n1840 = hxc_l_locale;
          hxc_string hxc_l_tmp_instance_call_result_n1842 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_tmp_load_result_n1839, hxc_l_tmp_load_result_n1840, hxc_l_message_hb2a329fddf3c);
          hxc_l_tmp_cstring_arg_owner_owner_n555 = hxc_l_tmp_instance_call_result_n1842;
          hxc_string hxc_l_tmp_cstring_arg_owner_borrow_result_n1843 = hxc_l_tmp_cstring_arg_owner_owner_n555;
          int32_t hxc_l_tmp_load_result_n1844 = hxc_l_height_hf4baca4445ef;
          struct Color hxc_l_tmp_load_result_n1845 = hxc_l_this1_h213b061adc25;
          hxc_call_cstring hxc_l_tmp_string_prepare_cstring_result_n1846 = HXC_CALL_CSTRING_INITIALIZER;
          if (hxc_string_prepare_call_cstring(&hxc_l_tmp_cstring_arg_owner_borrow_result_n1843, hxc_default_allocator(), &hxc_l_tmp_string_prepare_cstring_result_n1846) != HXC_STATUS_OK)
          {
            abort();
          }
          DrawText(hxc_l_tmp_string_prepare_cstring_result_n1846.data, (int32_t)18, (int32_t)hxc_i32_subtract_wrapping(hxc_l_tmp_load_result_n1844, 30), (int32_t)13, hxc_l_tmp_load_result_n1845);
          if (hxc_call_cstring_dispose(&hxc_l_tmp_string_prepare_cstring_result_n1846) != HXC_STATUS_OK)
          {
            abort();
          }
          int32_t hxc_l_tmp_load_result_n1847 = hxc_l_selectedMode;
          bool hxc_l_tmp_short_circuit_result_n556 = hxc_l_tmp_load_result_n1847 == 1;
          if (hxc_l_tmp_load_result_n1847 == 1)
          {
            hxc_string hxc_l_tmp_load_result_n1848 = hxc_l_adventureTagline;
            if (hxc_l_tmp_load_result_n1848.data == NULL)
            {
              abort();
            }
            int32_t hxc_l_tmp_string_length_result_n1849;
            if (hxc_string_haxe_length(hxc_l_tmp_load_result_n1848, &hxc_l_tmp_string_length_result_n1849) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_tmp_short_circuit_result_n556 = hxc_l_tmp_string_length_result_n1849 > 0;
          }
          if (hxc_l_tmp_short_circuit_result_n556)
          {
            int32_t hxc_l_x_h093dcce640b3 = hxc_i32_subtract_wrapping(hxc_l_width_h7a28a4375ef5 / 2, 230);
            struct Color hxc_l_this1_ha6b81761b87e = (struct Color){ .r = 255, .g = 205, .b = 91, .a = 255 };
            hxc_string hxc_l_tmp_load_result_n1853 = hxc_l_adventureTagline;
            int32_t hxc_l_tmp_load_result_n1854 = hxc_l_x_h093dcce640b3;
            int32_t hxc_l_tmp_load_result_n1855 = hxc_l_firstTop;
            struct Color hxc_l_tmp_load_result_n1856 = hxc_l_this1_ha6b81761b87e;
            hxc_call_cstring hxc_l_tmp_string_prepare_cstring_result_n1857 = HXC_CALL_CSTRING_INITIALIZER;
            if (hxc_string_prepare_call_cstring(&hxc_l_tmp_load_result_n1853, hxc_default_allocator(), &hxc_l_tmp_string_prepare_cstring_result_n1857) != HXC_STATUS_OK)
            {
              abort();
            }
            DrawText(hxc_l_tmp_string_prepare_cstring_result_n1857.data, (int32_t)hxc_l_tmp_load_result_n1854, (int32_t)hxc_i32_subtract_wrapping(hxc_l_tmp_load_result_n1855, 36), (int32_t)17, hxc_l_tmp_load_result_n1856);
            if (hxc_call_cstring_dispose(&hxc_l_tmp_string_prepare_cstring_result_n1857) != HXC_STATUS_OK)
            {
              abort();
            }
          }
          if (hxc_string_release(&hxc_l_tmp_cstring_arg_owner_owner_n555) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_message_hb2a329fddf3c) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_cstring_arg_owner_owner_n552) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_message_h3cd9bace8849) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_cstring_arg_owner_owner_n548) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_cstring_arg_owner_owner_n542) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_cstring_arg_owner_owner_n534) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_adventureTagline) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n504) != HXC_STATUS_OK)
          {
            abort();
          }
        }
        else
        {
          if (hxc_l_onCampaignSelect)
          {
            hxc_l_gc_roots[594] = (const void *)hxc_l_campaign;
            struct hxc_caxecraft_content_CampaignManifest *hxc_l_selectedCampaign_ha54d2645ff47 = hxc_l_campaign;
            hxc_l_gc_roots[595] = (const void *)hxc_l_selectedCampaign_ha54d2645ff47;
            hxc_l_gc_roots[596] = (const void *)NULL;
            if (hxc_l_selectedCampaign_ha54d2645ff47 == NULL)
            {
              enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n1862 = hxc_caxecraft_app_AppScreen_closeCampaignSelection(hxc_l_screen);
              hxc_l_screen = hxc_l_tmp_call_result_n1862;
            }
            else
            {
              hxc_string hxc_l_locale1_h65199d9e31a3 = { 0 };
              switch (hxc_l_locale) {
                case 0:
                  {
                    hxc_l_locale1_h65199d9e31a3 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                    if (hxc_string_retain(hxc_l_locale1_h65199d9e31a3) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    break;
                  }
                case 1:
                  {
                    hxc_l_locale1_h65199d9e31a3 = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                    if (hxc_string_retain(hxc_l_locale1_h65199d9e31a3) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    break;
                  }
                default:
                  {
                    hxc_l_locale1_h65199d9e31a3 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                    if (hxc_string_retain(hxc_l_locale1_h65199d9e31a3) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    break;
                  }
              }
              hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n1864 = hxc_l_locale1_h65199d9e31a3;
              hxc_l_tmp_managed_flow_owner_n561 = hxc_l_tmp_managed_flow_carrier_move_result_n1864;
              struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1865 = hxc_l_levelView_h16c29e5b8478;
              hxc_l_gc_roots[597] = (const void *)hxc_l_tmp_load_result_n1865;
              if (hxc_l_tmp_load_result_n1865 == NULL)
              {
                abort();
              }
              struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n1866 = (*hxc_l_tmp_load_result_n1865).hxc_levelPresentation;
              hxc_l_gc_roots[598] = (const void *)hxc_l_tmp_class_field_load_result_n1866;
              struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_this_h10cc299238f9 = hxc_l_tmp_class_field_load_result_n1866;
              struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n1867 = hxc_l_this_h10cc299238f9;
              hxc_l_gc_roots[599] = (const void *)hxc_l_tmp_load_result_n1867;
              if (hxc_l_tmp_load_result_n1867 == NULL)
              {
                abort();
              }
              hxc_l_gc_roots[600] = (const void *)hxc_l_this_h10cc299238f9;
              struct hxc_caxecraft_scenario_ScenarioText hxc_l_tmp_class_field_load_result_n1869 = (*hxc_l_this_h10cc299238f9).hxc_title;
              hxc_string hxc_l_tmp_instance_call_result_n1871 = hxc_caxecraft_content_RuntimeLevelPresentation_resolve(hxc_l_tmp_load_result_n1867, hxc_l_tmp_class_field_load_result_n1869, hxc_l_tmp_managed_flow_owner_n561);
              hxc_l_tmp = hxc_l_tmp_instance_call_result_n1871;
              hxc_string hxc_l_locale1_ha9e51d492041 = { 0 };
              switch (hxc_l_locale) {
                case 0:
                  {
                    hxc_l_locale1_ha9e51d492041 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                    if (hxc_string_retain(hxc_l_locale1_ha9e51d492041) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    break;
                  }
                case 1:
                  {
                    hxc_l_locale1_ha9e51d492041 = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                    if (hxc_string_retain(hxc_l_locale1_ha9e51d492041) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    break;
                  }
                default:
                  {
                    hxc_l_locale1_ha9e51d492041 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                    if (hxc_string_retain(hxc_l_locale1_ha9e51d492041) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    break;
                  }
              }
              hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n1873 = hxc_l_locale1_ha9e51d492041;
              hxc_l_tmp_managed_flow_owner_n565 = hxc_l_tmp_managed_flow_carrier_move_result_n1873;
              struct Texture hxc_l_tmp_load_result_n1874 = hxc_l_titleTexture;
              bool hxc_l_tmp_load_result_n1875 = hxc_l_titleTextureReady;
              struct Texture hxc_l_tmp_load_result_n1876 = hxc_l_wordmarkTexture;
              bool hxc_l_tmp_load_result_n1877 = hxc_l_wordmarkTextureReady;
              struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n1878 = hxc_l_selectedCampaign_ha54d2645ff47;
              hxc_l_gc_roots[601] = (const void *)hxc_l_tmp_load_result_n1878;
              int32_t hxc_l_tmp_load_result_n1879 = hxc_l_locale;
              struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n1880 = hxc_l_uiCatalog;
              hxc_l_gc_roots[602] = (const void *)hxc_l_tmp_load_result_n1880;
              int32_t hxc_l_tmp_load_result_n1881 = hxc_l_selectedCampaignLevelIndex;
              hxc_string hxc_l_tmp_load_result_n1882 = hxc_l_tmp;
              struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1883 = hxc_l_levelView_h16c29e5b8478;
              hxc_l_gc_roots[603] = (const void *)hxc_l_tmp_load_result_n1883;
              if (hxc_l_tmp_load_result_n1883 == NULL)
              {
                abort();
              }
              struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n1884 = (*hxc_l_tmp_load_result_n1883).hxc_levelPresentation;
              hxc_l_gc_roots[604] = (const void *)hxc_l_tmp_class_field_load_result_n1884;
              if (hxc_l_tmp_class_field_load_result_n1884 == NULL)
              {
                abort();
              }
              hxc_string hxc_l_tmp_instance_call_result_n1886 = hxc_caxecraft_content_RuntimeLevelPresentation_message(hxc_l_tmp_class_field_load_result_n1884, (hxc_string){ (const uint8_t *)"adventure_tagline", 17, true, NULL }, hxc_l_tmp_managed_flow_owner_n565);
              hxc_l_tmp_static_call_argument_9_owner_n566 = hxc_l_tmp_instance_call_result_n1886;
              hxc_string hxc_l_tmp_static_call_argument_9_borrow_result_n1887 = hxc_l_tmp_static_call_argument_9_owner_n566;
              hxc_caxecraft_app_CampaignMenu_draw(hxc_l_tmp_load_result_n1874, hxc_l_tmp_load_result_n1875, hxc_l_tmp_load_result_n1876, hxc_l_tmp_load_result_n1877, hxc_l_tmp_load_result_n1878, hxc_l_tmp_load_result_n1879, hxc_l_tmp_load_result_n1880, hxc_l_tmp_load_result_n1881, hxc_l_tmp_load_result_n1882, hxc_l_tmp_static_call_argument_9_borrow_result_n1887, hxc_l_promptDevice);
              if (hxc_string_release(&hxc_l_tmp_static_call_argument_9_owner_n566) != HXC_STATUS_OK)
              {
                abort();
              }
              if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n565) != HXC_STATUS_OK)
              {
                abort();
              }
              if (hxc_string_release(&hxc_l_tmp) != HXC_STATUS_OK)
              {
                abort();
              }
              if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n561) != HXC_STATUS_OK)
              {
                abort();
              }
            }
            int32_t hxc_l_tmp_native_call_result_n1889 = GetScreenWidth();
            int32_t hxc_l_tmp_static_call_argument_0_n567 = (int32_t)hxc_l_tmp_native_call_result_n1889;
            int32_t hxc_l_tmp_native_call_result_n1890 = GetScreenHeight();
            int32_t hxc_l_tmp_static_call_argument_1_n568 = (int32_t)hxc_l_tmp_native_call_result_n1890;
            struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n1891 = hxc_l_selectedCampaign_ha54d2645ff47;
            hxc_l_gc_roots[605] = (const void *)hxc_l_tmp_load_result_n1891;
            hxc_l_gc_roots[606] = (const void *)NULL;
            int32_t hxc_l_tmp_conditional_result_n569 = 0;
            if (hxc_l_tmp_load_result_n1891 == NULL)
            {
              hxc_l_tmp_conditional_result_n569 = 0;
            }
            else
            {
              struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n1892 = hxc_l_selectedCampaign_ha54d2645ff47;
              hxc_l_gc_roots[607] = (const void *)hxc_l_tmp_load_result_n1892;
              if (hxc_l_tmp_load_result_n1892 == NULL)
              {
                abort();
              }
              struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n1893 = (*hxc_l_tmp_load_result_n1892).hxc_admittedLevels;
              hxc_l_gc_roots[608] = (const void *)hxc_l_tmp_class_field_load_result_n1893;
              int32_t hxc_l_tmp_array_length_result_n1894;
              if (hxc_array_ref_length(hxc_l_tmp_class_field_load_result_n1893, &hxc_l_tmp_array_length_result_n1894) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_l_tmp_conditional_result_n569 = hxc_l_tmp_array_length_result_n1894;
            }
            int32_t hxc_l_tmp_conditional_load_result_n1895 = hxc_l_tmp_conditional_result_n569;
            int32_t hxc_l_tmp_static_call_argument_0_load_result_n1896 = hxc_l_tmp_static_call_argument_0_n567;
            struct hxc_caxecraft_app_CampaignMenuLayout hxc_l_tmp_call_result_n1898 = hxc_caxecraft_app_CampaignMenu_campaignMenuLayout(hxc_l_tmp_static_call_argument_0_load_result_n1896, hxc_l_tmp_static_call_argument_1_n568, hxc_l_tmp_conditional_load_result_n1895, 0);
            struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n1900 = hxc_l_levelProblems;
            if (hxc_l_tmp_load_result_n1900 == NULL)
            {
              abort();
            }
            struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n1901 = hxc_l_uiCatalog;
            hxc_l_gc_roots[609] = (const void *)hxc_l_tmp_load_result_n1901;
            hxc_string hxc_l_tmp_instance_call_result_n1904 = hxc_caxecraft_app_LevelProblemBoard_text(hxc_l_tmp_load_result_n1900, hxc_l_tmp_load_result_n1901, hxc_l_locale, hxc_caxecraft_app_LevelProblemReader_AdventurePlayer);
            hxc_l_tmp_static_call_argument_2_owner_n570 = hxc_l_tmp_instance_call_result_n1904;
            hxc_caxecraft_app_CaxecraftApp_drawLevelProblem(hxc_l_tmp_call_result_n1898.hxc_problem, 18, hxc_l_tmp_static_call_argument_2_owner_n570);
            if (hxc_string_release(&hxc_l_tmp_static_call_argument_2_owner_n570) != HXC_STATUS_OK)
            {
              abort();
            }
          }
          else
          {
            if (hxc_l_onLoading)
            {
              hxc_string hxc_l_tmp_load_result_n1907 = hxc_l_pendingCampaignLabel;
              int32_t hxc_l_tmp_load_result_n1908 = hxc_l_locale;
              hxc_l_gc_roots[610] = (const void *)hxc_l_uiCatalog;
              hxc_caxecraft_app_CaxecraftApp_drawCampaignLoading(hxc_l_tmp_load_result_n1907, hxc_l_tmp_load_result_n1908, hxc_l_uiCatalog);
            }
            else
            {
              if (hxc_l_onEditor)
              {
                struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n1911 = hxc_l_editorScreen;
                hxc_l_gc_roots[611] = (const void *)hxc_l_tmp_load_result_n1911;
                if (hxc_l_tmp_load_result_n1911 == NULL)
                {
                  abort();
                }
                int32_t hxc_l_tmp_load_result_n1912 = hxc_l_locale;
                int32_t hxc_l_tmp_load_result_n1913 = hxc_l_editorNavigationCommand;
                struct hxc_caxecraft_app_HudResources hxc_l_tmp_load_result_n1914 = hxc_l_hudResources;
                struct Texture hxc_l_tmp_load_result_n1915 = hxc_l_terrainTexture;
                bool hxc_l_tmp_load_result_n1916 = hxc_l_terrainTextureReady;
                struct Texture hxc_l_tmp_load_result_n1917 = hxc_l_adventureTerrainTexture;
                bool hxc_l_tmp_load_result_n1918 = hxc_l_adventureTerrainTextureReady;
                hxc_l_gc_roots[612] = (const void *)hxc_l_runtimeTextures;
                hxc_l_gc_roots[613] = (const void *)(struct hxc_caxecraft_app_EditorRenderResources){ .hxc_adventureTerrainTexture = hxc_l_tmp_load_result_n1917, .hxc_adventureTerrainTextureReady = hxc_l_tmp_load_result_n1918, .hxc_runtimeTextures = hxc_l_runtimeTextures, .hxc_shared = hxc_l_tmp_load_result_n1914, .hxc_terrainTexture = hxc_l_tmp_load_result_n1915, .hxc_terrainTextureReady = hxc_l_tmp_load_result_n1916 }.hxc_runtimeTextures;
                struct hxc_caxecraft_app_EditorScreenAction hxc_l_tmp_instance_call_result_n1921 = hxc_caxecraft_app_CaxecraftEditorScreen_draw(hxc_l_tmp_load_result_n1911, hxc_l_tmp_load_result_n1912, hxc_l_tmp_load_result_n1913, (struct hxc_caxecraft_app_EditorRenderResources){ .hxc_adventureTerrainTexture = hxc_l_tmp_load_result_n1917, .hxc_adventureTerrainTextureReady = hxc_l_tmp_load_result_n1918, .hxc_runtimeTextures = hxc_l_runtimeTextures, .hxc_shared = hxc_l_tmp_load_result_n1914, .hxc_terrainTexture = hxc_l_tmp_load_result_n1915, .hxc_terrainTextureReady = hxc_l_tmp_load_result_n1916 });
                hxc_enum_59188943_destroy(&hxc_l_editorActionForFrame);
                hxc_l_editorActionForFrame = hxc_l_tmp_instance_call_result_n1921;
              }
              else
              {
                struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1922 = hxc_l_levelView_h16c29e5b8478;
                hxc_l_gc_roots[614] = (const void *)hxc_l_tmp_load_result_n1922;
                if (hxc_l_tmp_load_result_n1922 == NULL)
                {
                  abort();
                }
                struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n1923 = (*hxc_l_tmp_load_result_n1922).hxc_levelPresentation;
                hxc_l_gc_roots[615] = (const void *)hxc_l_tmp_class_field_load_result_n1923;
                if (hxc_l_tmp_class_field_load_result_n1923 == NULL)
                {
                  abort();
                }
                bool hxc_l_tmp_class_field_load_result_n1924 = (*hxc_l_tmp_class_field_load_result_n1923).hxc_environmentAuthored;
                bool hxc_l_hasEnvironment = hxc_l_tmp_class_field_load_result_n1924;
                struct Color hxc_l_color = { 0 };
                if (hxc_l_hasEnvironment)
                {
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1926 = hxc_l_levelView_h16c29e5b8478;
                  hxc_l_gc_roots[616] = (const void *)hxc_l_tmp_load_result_n1926;
                  if (hxc_l_tmp_load_result_n1926 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n1927 = (*hxc_l_tmp_load_result_n1926).hxc_levelPresentation;
                  hxc_l_gc_roots[617] = (const void *)hxc_l_tmp_class_field_load_result_n1927;
                  if (hxc_l_tmp_class_field_load_result_n1927 == NULL)
                  {
                    abort();
                  }
                  int32_t hxc_l_tmp_class_field_load_result_n1928 = (*hxc_l_tmp_class_field_load_result_n1927).hxc_environmentSkyRedValue;
                  int32_t hxc_l_r = hxc_l_tmp_class_field_load_result_n1928;
                  hxc_l_gc_roots[618] = (const void *)hxc_l_levelView_h16c29e5b8478;
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n1930 = (*hxc_l_levelView_h16c29e5b8478).hxc_levelPresentation;
                  hxc_l_gc_roots[619] = (const void *)hxc_l_tmp_class_field_load_result_n1930;
                  if (hxc_l_tmp_class_field_load_result_n1930 == NULL)
                  {
                    abort();
                  }
                  int32_t hxc_l_tmp_class_field_load_result_n1931 = (*hxc_l_tmp_class_field_load_result_n1930).hxc_environmentSkyGreenValue;
                  int32_t hxc_l_g_ha1e3440ff4cc = hxc_l_tmp_class_field_load_result_n1931;
                  hxc_l_gc_roots[620] = (const void *)hxc_l_levelView_h16c29e5b8478;
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n1933 = (*hxc_l_levelView_h16c29e5b8478).hxc_levelPresentation;
                  hxc_l_gc_roots[621] = (const void *)hxc_l_tmp_class_field_load_result_n1933;
                  if (hxc_l_tmp_class_field_load_result_n1933 == NULL)
                  {
                    abort();
                  }
                  int32_t hxc_l_tmp_class_field_load_result_n1934 = (*hxc_l_tmp_class_field_load_result_n1933).hxc_environmentSkyBlueValue;
                  int32_t hxc_l_b = hxc_l_tmp_class_field_load_result_n1934;
                  int32_t hxc_l_a = 255;
                  int32_t hxc_l_tmp_load_result_n1935 = hxc_l_r;
                  int32_t hxc_l_tmp_conditional_result_n578 = 0;
                  if (hxc_l_tmp_load_result_n1935 < 0)
                  {
                    hxc_l_tmp_conditional_result_n578 = 0;
                  }
                  else
                  {
                    int32_t hxc_l_tmp_load_result_n1936 = hxc_l_r;
                    int32_t hxc_l_tmp_conditional_result_n579 = 0;
                    if (hxc_l_tmp_load_result_n1936 > 255)
                    {
                      hxc_l_tmp_conditional_result_n579 = 255;
                    }
                    else
                    {
                      hxc_l_tmp_conditional_result_n579 = hxc_l_r;
                    }
                    hxc_l_tmp_conditional_result_n578 = hxc_l_tmp_conditional_result_n579;
                  }
                  uint8_t hxc_l_red_h6dea8c25c303 = (uint8_t)hxc_l_tmp_conditional_result_n578;
                  int32_t hxc_l_tmp_load_result_n1940 = hxc_l_g_ha1e3440ff4cc;
                  int32_t hxc_l_tmp_conditional_result_n581 = 0;
                  if (hxc_l_tmp_load_result_n1940 < 0)
                  {
                    hxc_l_tmp_conditional_result_n581 = 0;
                  }
                  else
                  {
                    int32_t hxc_l_tmp_load_result_n1941 = hxc_l_g_ha1e3440ff4cc;
                    int32_t hxc_l_tmp_conditional_result_n582 = 0;
                    if (hxc_l_tmp_load_result_n1941 > 255)
                    {
                      hxc_l_tmp_conditional_result_n582 = 255;
                    }
                    else
                    {
                      hxc_l_tmp_conditional_result_n582 = hxc_l_g_ha1e3440ff4cc;
                    }
                    hxc_l_tmp_conditional_result_n581 = hxc_l_tmp_conditional_result_n582;
                  }
                  uint8_t hxc_l_green_h7c963b9c8900 = (uint8_t)hxc_l_tmp_conditional_result_n581;
                  int32_t hxc_l_tmp_load_result_n1945 = hxc_l_b;
                  int32_t hxc_l_tmp_conditional_result_n584 = 0;
                  if (hxc_l_tmp_load_result_n1945 < 0)
                  {
                    hxc_l_tmp_conditional_result_n584 = 0;
                  }
                  else
                  {
                    int32_t hxc_l_tmp_load_result_n1946 = hxc_l_b;
                    int32_t hxc_l_tmp_conditional_result_n585 = 0;
                    if (hxc_l_tmp_load_result_n1946 > 255)
                    {
                      hxc_l_tmp_conditional_result_n585 = 255;
                    }
                    else
                    {
                      hxc_l_tmp_conditional_result_n585 = hxc_l_b;
                    }
                    hxc_l_tmp_conditional_result_n584 = hxc_l_tmp_conditional_result_n585;
                  }
                  uint8_t hxc_l_blue_hd42736d83fc5 = (uint8_t)hxc_l_tmp_conditional_result_n584;
                  int32_t hxc_l_tmp_load_result_n1950 = hxc_l_a;
                  int32_t hxc_l_tmp_conditional_result_n587 = 0;
                  if (hxc_l_tmp_load_result_n1950 < 0)
                  {
                    hxc_l_tmp_conditional_result_n587 = 0;
                  }
                  else
                  {
                    int32_t hxc_l_tmp_load_result_n1951 = hxc_l_a;
                    int32_t hxc_l_tmp_conditional_result_n588 = 0;
                    if (hxc_l_tmp_load_result_n1951 > 255)
                    {
                      hxc_l_tmp_conditional_result_n588 = 255;
                    }
                    else
                    {
                      hxc_l_tmp_conditional_result_n588 = hxc_l_a;
                    }
                    hxc_l_tmp_conditional_result_n587 = hxc_l_tmp_conditional_result_n588;
                  }
                  uint8_t hxc_l_alpha_h695892e17066 = (uint8_t)hxc_l_tmp_conditional_result_n587;
                  uint8_t hxc_l_tmp_load_result_n1955 = hxc_l_red_h6dea8c25c303;
                  uint8_t hxc_l_tmp_load_result_n1956 = hxc_l_green_h7c963b9c8900;
                  uint8_t hxc_l_tmp_load_result_n1957 = hxc_l_blue_hd42736d83fc5;
                  hxc_l_color = (struct Color){ .r = hxc_l_tmp_load_result_n1955, .g = hxc_l_tmp_load_result_n1956, .b = hxc_l_tmp_load_result_n1957, .a = hxc_l_alpha_h695892e17066 };
                }
                else
                {
                  hxc_l_color = (struct Color){ .r = 126, .g = 190, .b = 201, .a = 255 };
                }
                ClearBackground(hxc_l_color);
                BeginMode3D(hxc_l_camera);
                hxc_l_gc_roots[622] = (const void *)hxc_l_preparedPortal;
                struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_portal_h232808d81e9b = hxc_l_preparedPortal;
                if (hxc_l_screen == hxc_caxecraft_app_AppScreen_EditorTestPlay)
                {
                  hxc_l_gc_roots[623] = (const void *)NULL;
                  hxc_l_portal_h232808d81e9b = NULL;
                }
                bool hxc_l_portalVisible = { 0 };
                hxc_l_gc_roots[624] = (const void *)hxc_l_portal_h232808d81e9b;
                hxc_l_gc_roots[625] = (const void *)NULL;
                if (hxc_l_portal_h232808d81e9b != NULL)
                {
                  double hxc_l_tmp_record_field_load_result_n1967 = hxc_l_renderPosition.hxc_x;
                  hxc_l_gc_roots[626] = (const void *)hxc_l_portal_h232808d81e9b;
                  double hxc_l_tmp_class_field_load_result_n1969 = (*hxc_l_portal_h232808d81e9b).hxc_sourceCenterXValue;
                  double hxc_l_dx = hxc_l_tmp_record_field_load_result_n1967 - hxc_l_tmp_class_field_load_result_n1969;
                  double hxc_l_tmp_record_field_load_result_n1970 = hxc_l_renderPosition.hxc_z;
                  hxc_l_gc_roots[627] = (const void *)hxc_l_portal_h232808d81e9b;
                  double hxc_l_tmp_class_field_load_result_n1972 = (*hxc_l_portal_h232808d81e9b).hxc_sourceCenterZValue;
                  double hxc_l_dz = hxc_l_tmp_record_field_load_result_n1970 - hxc_l_tmp_class_field_load_result_n1972;
                  double hxc_l_tmp_load_result_n1973 = hxc_l_dx;
                  double hxc_l_tmp_load_result_n1974 = hxc_l_dx;
                  double hxc_l_tmp_load_result_n1975 = hxc_l_dz;
                  hxc_l_portalVisible = hxc_l_tmp_load_result_n1973 * hxc_l_tmp_load_result_n1974 + hxc_l_tmp_load_result_n1975 * hxc_l_dz <= 100.0;
                }
                else
                {
                  hxc_l_portalVisible = false;
                }
                if (hxc_l_hasEnvironment)
                {
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1978 = hxc_l_levelView_h16c29e5b8478;
                  hxc_l_gc_roots[628] = (const void *)hxc_l_tmp_load_result_n1978;
                  if (hxc_l_tmp_load_result_n1978 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n1979 = (*hxc_l_tmp_load_result_n1978).hxc_levelPresentation;
                  hxc_l_gc_roots[629] = (const void *)hxc_l_tmp_class_field_load_result_n1979;
                  if (hxc_l_tmp_class_field_load_result_n1979 == NULL)
                  {
                    abort();
                  }
                  bool hxc_l_tmp_class_field_load_result_n1980 = (*hxc_l_tmp_class_field_load_result_n1979).hxc_environmentHasSunValue;
                  hxc_l_gc_roots[630] = (const void *)hxc_l_levelView_h16c29e5b8478;
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n1982 = (*hxc_l_levelView_h16c29e5b8478).hxc_levelPresentation;
                  hxc_l_gc_roots[631] = (const void *)hxc_l_tmp_class_field_load_result_n1982;
                  if (hxc_l_tmp_class_field_load_result_n1982 == NULL)
                  {
                    abort();
                  }
                  int32_t hxc_l_tmp_class_field_load_result_n1983 = (*hxc_l_tmp_class_field_load_result_n1982).hxc_environmentSunXValue;
                  hxc_l_gc_roots[632] = (const void *)hxc_l_levelView_h16c29e5b8478;
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n1985 = (*hxc_l_levelView_h16c29e5b8478).hxc_levelPresentation;
                  hxc_l_gc_roots[633] = (const void *)hxc_l_tmp_class_field_load_result_n1985;
                  if (hxc_l_tmp_class_field_load_result_n1985 == NULL)
                  {
                    abort();
                  }
                  int32_t hxc_l_tmp_class_field_load_result_n1986 = (*hxc_l_tmp_class_field_load_result_n1985).hxc_environmentSunYValue;
                  hxc_l_gc_roots[634] = (const void *)hxc_l_levelView_h16c29e5b8478;
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n1988 = (*hxc_l_levelView_h16c29e5b8478).hxc_levelPresentation;
                  hxc_l_gc_roots[635] = (const void *)hxc_l_tmp_class_field_load_result_n1988;
                  if (hxc_l_tmp_class_field_load_result_n1988 == NULL)
                  {
                    abort();
                  }
                  int32_t hxc_l_tmp_class_field_load_result_n1989 = (*hxc_l_tmp_class_field_load_result_n1988).hxc_environmentSunZValue;
                  hxc_l_gc_roots[636] = (const void *)hxc_l_levelView_h16c29e5b8478;
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n1991 = (*hxc_l_levelView_h16c29e5b8478).hxc_levelPresentation;
                  hxc_l_gc_roots[637] = (const void *)hxc_l_tmp_class_field_load_result_n1991;
                  if (hxc_l_tmp_class_field_load_result_n1991 == NULL)
                  {
                    abort();
                  }
                  int32_t hxc_l_tmp_class_field_load_result_n1992 = (*hxc_l_tmp_class_field_load_result_n1991).hxc_environmentSunRadiusMilliValue;
                  hxc_l_gc_roots[638] = (const void *)hxc_l_levelView_h16c29e5b8478;
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n1994 = (*hxc_l_levelView_h16c29e5b8478).hxc_levelPresentation;
                  hxc_l_gc_roots[639] = (const void *)hxc_l_tmp_class_field_load_result_n1994;
                  if (hxc_l_tmp_class_field_load_result_n1994 == NULL)
                  {
                    abort();
                  }
                  int32_t hxc_l_tmp_class_field_load_result_n1995 = (*hxc_l_tmp_class_field_load_result_n1994).hxc_environmentCloudCountValue;
                  hxc_l_gc_roots[640] = (const void *)hxc_l_levelView_h16c29e5b8478;
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n1997 = (*hxc_l_levelView_h16c29e5b8478).hxc_levelPresentation;
                  hxc_l_gc_roots[641] = (const void *)hxc_l_tmp_class_field_load_result_n1997;
                  if (hxc_l_tmp_class_field_load_result_n1997 == NULL)
                  {
                    abort();
                  }
                  int32_t hxc_l_tmp_class_field_load_result_n1998 = (*hxc_l_tmp_class_field_load_result_n1997).hxc_environmentCloudSpeedMilliValue;
                  hxc_l_gc_roots[642] = (const void *)hxc_l_levelView_h16c29e5b8478;
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2000 = (*hxc_l_levelView_h16c29e5b8478).hxc_levelPresentation;
                  hxc_l_gc_roots[643] = (const void *)hxc_l_tmp_class_field_load_result_n2000;
                  if (hxc_l_tmp_class_field_load_result_n2000 == NULL)
                  {
                    abort();
                  }
                  int32_t hxc_l_tmp_class_field_load_result_n2001 = (*hxc_l_tmp_class_field_load_result_n2000).hxc_environmentCloudSeedValue;
                  double hxc_l_tmp_load_result_n2002 = hxc_l_eyeX;
                  double hxc_l_tmp_load_result_n2003 = hxc_l_eyeY;
                  double hxc_l_tmp_load_result_n2004 = hxc_l_eyeZ;
                  hxc_caxecraft_app_CaxecraftApp_drawWorldSunAndClouds(hxc_l_tmp_class_field_load_result_n1980, hxc_l_tmp_class_field_load_result_n1983, hxc_l_tmp_class_field_load_result_n1986, hxc_l_tmp_class_field_load_result_n1989, hxc_l_tmp_class_field_load_result_n1992, hxc_l_tmp_class_field_load_result_n1995, hxc_l_tmp_class_field_load_result_n1998, hxc_l_tmp_class_field_load_result_n2001, hxc_l_tmp_load_result_n2002, hxc_l_tmp_load_result_n2003, hxc_l_tmp_load_result_n2004, (double)hxc_l_completedTicks * 0.05);
                  bool hxc_l_tmp_load_result_n2006 = hxc_l_portalVisible;
                  int32_t hxc_l_tmp_conditional_result_n594 = 0;
                  if (!hxc_l_tmp_load_result_n2006)
                  {
                    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2007 = hxc_l_levelView_h16c29e5b8478;
                    hxc_l_gc_roots[644] = (const void *)hxc_l_tmp_load_result_n2007;
                    if (hxc_l_tmp_load_result_n2007 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2008 = (*hxc_l_tmp_load_result_n2007).hxc_levelPresentation;
                    hxc_l_gc_roots[645] = (const void *)hxc_l_tmp_class_field_load_result_n2008;
                    if (hxc_l_tmp_class_field_load_result_n2008 == NULL)
                    {
                      abort();
                    }
                    int32_t hxc_l_tmp_class_field_load_result_n2009 = (*hxc_l_tmp_class_field_load_result_n2008).hxc_environmentHorizonMaskValue;
                    hxc_l_tmp_conditional_result_n594 = hxc_l_tmp_class_field_load_result_n2009;
                  }
                  else
                  {
                    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2010 = hxc_l_levelView_h16c29e5b8478;
                    hxc_l_gc_roots[646] = (const void *)hxc_l_tmp_load_result_n2010;
                    if (hxc_l_tmp_load_result_n2010 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2011 = (*hxc_l_tmp_load_result_n2010).hxc_levelPresentation;
                    hxc_l_gc_roots[647] = (const void *)hxc_l_tmp_class_field_load_result_n2011;
                    if (hxc_l_tmp_class_field_load_result_n2011 == NULL)
                    {
                      abort();
                    }
                    int32_t hxc_l_tmp_class_field_load_result_n2012 = (*hxc_l_tmp_class_field_load_result_n2011).hxc_environmentHorizonMaskValue;
                    struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_tmp_load_result_n2013 = hxc_l_portal_h232808d81e9b;
                    hxc_l_gc_roots[648] = (const void *)hxc_l_tmp_load_result_n2013;
                    if (hxc_l_tmp_load_result_n2013 == NULL)
                    {
                      abort();
                    }
                    int32_t hxc_l_tmp_class_field_load_result_n2014 = (*hxc_l_tmp_load_result_n2013).hxc_sourceEdgeMaskValue;
                    hxc_l_tmp_conditional_result_n594 = hxc_i32_bit_and(hxc_l_tmp_class_field_load_result_n2012, hxc_i32_bit_not(hxc_l_tmp_class_field_load_result_n2014));
                  }
                  int32_t hxc_l_horizonMask = hxc_l_tmp_conditional_result_n594;
                  if (hxc_l_self == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_app_DistantHorizonRenderer *hxc_l_tmp_owned_class_field_address_n2016 = &(*hxc_l_self).hxc_distantHorizonRenderer;
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2017 = hxc_l_levelView_h16c29e5b8478;
                  hxc_l_gc_roots[649] = (const void *)hxc_l_tmp_load_result_n2017;
                  if (hxc_l_tmp_load_result_n2017 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2018 = (*hxc_l_tmp_load_result_n2017).hxc_levelPresentation;
                  hxc_l_gc_roots[650] = (const void *)hxc_l_tmp_class_field_load_result_n2018;
                  if (hxc_l_tmp_class_field_load_result_n2018 == NULL)
                  {
                    abort();
                  }
                  int32_t hxc_l_tmp_class_field_load_result_n2019 = (*hxc_l_tmp_class_field_load_result_n2018).hxc_worldWidth;
                  (*hxc_l_tmp_owned_class_field_address_n2016).hxc_descriptorValue = hxc_i32_bit_or(hxc_l_tmp_class_field_load_result_n2019, hxc_i32_shift_left_masked(hxc_l_horizonMask, 8));
                  if (hxc_l_self == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_app_DistantHorizonRenderer *hxc_l_tmp_owned_class_field_address_n2021 = &(*hxc_l_self).hxc_distantHorizonRenderer;
                  struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n2022 = hxc_l_session;
                  hxc_l_gc_roots[651] = (const void *)hxc_l_tmp_load_result_n2022;
                  if (hxc_l_tmp_load_result_n2022 == NULL)
                  {
                    abort();
                  }
                  size_t hxc_l_tmp_length_n2024;
                  const uint8_t *hxc_l_tmp_instance_call_result_n2023 = hxc_caxecraft_domain_GameSession_worldView(hxc_l_tmp_load_result_n2022, &hxc_l_tmp_length_n2024);
                  struct Texture hxc_l_tmp_load_result_n2025 = hxc_l_terrainTexture;
                  bool hxc_l_tmp_load_result_n2026 = hxc_l_terrainTextureReady;
                  struct Texture hxc_l_tmp_load_result_n2027 = hxc_l_adventureTerrainTexture;
                  bool hxc_l_tmp_load_result_n2028 = hxc_l_adventureTerrainTextureReady;
                  hxc_l_gc_roots[652] = (const void *)hxc_l_levelView_h16c29e5b8478;
                  int32_t hxc_l_tmp_class_field_load_result_n2030 = (*hxc_l_levelView_h16c29e5b8478).hxc_waterCell;
                  hxc_caxecraft_app_DistantHorizonRenderer_draw(hxc_l_tmp_owned_class_field_address_n2021, hxc_l_tmp_instance_call_result_n2023, hxc_l_tmp_length_n2024, hxc_l_tmp_load_result_n2025, hxc_l_tmp_load_result_n2026, hxc_l_tmp_load_result_n2027, hxc_l_tmp_load_result_n2028, hxc_l_tmp_class_field_load_result_n2030);
                }
                if (hxc_l_portalVisible)
                {
                  hxc_l_gc_roots[653] = (const void *)hxc_l_portal_h232808d81e9b;
                  struct hxc_caxecraft_app_StagedPlayableLevel *hxc_l_tmp_class_field_load_result_n2033 = (*hxc_l_portal_h232808d81e9b).hxc_stagedValue;
                  hxc_l_gc_roots[654] = (const void *)hxc_l_tmp_class_field_load_result_n2033;
                  struct hxc_caxecraft_app_StagedPlayableLevel *hxc_l_preview_hce5d8e1400a1 = hxc_l_tmp_class_field_load_result_n2033;
                  if (hxc_l_self == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_app_TerrainRenderer *hxc_l_tmp_owned_class_field_address_n2034 = &(*hxc_l_self).hxc_portalTerrainRenderer;
                  struct hxc_caxecraft_app_StagedPlayableLevel *hxc_l_tmp_load_result_n2035 = hxc_l_preview_hce5d8e1400a1;
                  hxc_l_gc_roots[655] = (const void *)hxc_l_tmp_load_result_n2035;
                  if (hxc_l_tmp_load_result_n2035 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_class_field_load_result_n2036 = (*hxc_l_tmp_load_result_n2035).hxc_stagedView;
                  hxc_l_gc_roots[656] = (const void *)hxc_l_tmp_class_field_load_result_n2036;
                  if (hxc_l_tmp_class_field_load_result_n2036 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_LoadedContentGeneration *hxc_l_tmp_class_field_load_result_n2037 = (*hxc_l_tmp_class_field_load_result_n2036).hxc_loadedGeneration;
                  hxc_l_gc_roots[657] = (const void *)hxc_l_tmp_class_field_load_result_n2037;
                  if (hxc_l_tmp_class_field_load_result_n2037 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_class_field_load_result_n2038 = (*hxc_l_tmp_class_field_load_result_n2037).hxc_ownedSession;
                  hxc_l_gc_roots[658] = (const void *)hxc_l_tmp_class_field_load_result_n2038;
                  if (hxc_l_tmp_class_field_load_result_n2038 == NULL)
                  {
                    abort();
                  }
                  size_t hxc_l_tmp_length_n2040;
                  const uint8_t *hxc_l_tmp_instance_call_result_n2039 = hxc_caxecraft_domain_GameSession_worldView(hxc_l_tmp_class_field_load_result_n2038, &hxc_l_tmp_length_n2040);
                  struct Texture hxc_l_tmp_load_result_n2041 = hxc_l_terrainTexture;
                  bool hxc_l_tmp_load_result_n2042 = hxc_l_terrainTextureReady;
                  struct Texture hxc_l_tmp_load_result_n2043 = hxc_l_adventureTerrainTexture;
                  bool hxc_l_tmp_load_result_n2044 = hxc_l_adventureTerrainTextureReady;
                  double hxc_l_tmp_record_field_load_result_n2045 = hxc_l_renderPosition.hxc_x;
                  double hxc_l_tmp_record_field_load_result_n2046 = hxc_l_renderPosition.hxc_z;
                  hxc_l_gc_roots[659] = (const void *)hxc_l_portal_h232808d81e9b;
                  double hxc_l_tmp_class_field_load_result_n2048 = (*hxc_l_portal_h232808d81e9b).hxc_offsetXValue;
                  hxc_l_gc_roots[660] = (const void *)hxc_l_portal_h232808d81e9b;
                  double hxc_l_tmp_class_field_load_result_n2050 = (*hxc_l_portal_h232808d81e9b).hxc_offsetYValue;
                  hxc_l_gc_roots[661] = (const void *)hxc_l_portal_h232808d81e9b;
                  double hxc_l_tmp_class_field_load_result_n2052 = (*hxc_l_portal_h232808d81e9b).hxc_offsetZValue;
                  hxc_caxecraft_app_TerrainRenderer_drawTranslated(hxc_l_tmp_owned_class_field_address_n2034, hxc_l_tmp_instance_call_result_n2039, hxc_l_tmp_length_n2040, hxc_l_tmp_load_result_n2041, hxc_l_tmp_load_result_n2042, hxc_l_tmp_load_result_n2043, hxc_l_tmp_load_result_n2044, hxc_l_tmp_record_field_load_result_n2045, hxc_l_tmp_record_field_load_result_n2046, hxc_l_tmp_class_field_load_result_n2048, hxc_l_tmp_class_field_load_result_n2050, hxc_l_tmp_class_field_load_result_n2052);
                }
                if (hxc_l_self == NULL)
                {
                  abort();
                }
                struct hxc_caxecraft_app_TerrainRenderer *hxc_l_tmp_owned_class_field_address_n2053 = &(*hxc_l_self).hxc_terrainRenderer;
                struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n2054 = hxc_l_session;
                hxc_l_gc_roots[662] = (const void *)hxc_l_tmp_load_result_n2054;
                if (hxc_l_tmp_load_result_n2054 == NULL)
                {
                  abort();
                }
                size_t hxc_l_tmp_length_n2056;
                const uint8_t *hxc_l_tmp_instance_call_result_n2055 = hxc_caxecraft_domain_GameSession_worldView(hxc_l_tmp_load_result_n2054, &hxc_l_tmp_length_n2056);
                struct Texture hxc_l_tmp_load_result_n2057 = hxc_l_terrainTexture;
                bool hxc_l_tmp_load_result_n2058 = hxc_l_terrainTextureReady;
                struct Texture hxc_l_tmp_load_result_n2059 = hxc_l_adventureTerrainTexture;
                bool hxc_l_tmp_load_result_n2060 = hxc_l_adventureTerrainTextureReady;
                double hxc_l_tmp_record_field_load_result_n2061 = hxc_l_renderPosition.hxc_x;
                struct hxc_caxecraft_app_TerrainRenderCounters hxc_l_tmp_instance_call_result_n2063 = hxc_caxecraft_app_TerrainRenderer_draw(hxc_l_tmp_owned_class_field_address_n2053, hxc_l_tmp_instance_call_result_n2055, hxc_l_tmp_length_n2056, hxc_l_tmp_load_result_n2057, hxc_l_tmp_load_result_n2058, hxc_l_tmp_load_result_n2059, hxc_l_tmp_load_result_n2060, hxc_l_tmp_record_field_load_result_n2061, hxc_l_renderPosition.hxc_z);
                struct hxc_caxecraft_app_TerrainRenderCounters hxc_l_renderCounters = hxc_l_tmp_instance_call_result_n2063;
                if (hxc_l_portalVisible)
                {
                  hxc_l_gc_roots[663] = (const void *)hxc_l_portal_h232808d81e9b;
                  struct hxc_caxecraft_app_StagedPlayableLevel *hxc_l_tmp_class_field_load_result_n2066 = (*hxc_l_portal_h232808d81e9b).hxc_stagedValue;
                  hxc_l_gc_roots[664] = (const void *)hxc_l_tmp_class_field_load_result_n2066;
                  struct hxc_caxecraft_app_StagedPlayableLevel *hxc_l_preview_h115c0495eae6 = hxc_l_tmp_class_field_load_result_n2066;
                  if (hxc_l_self == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_app_WaterRenderer *hxc_l_tmp_owned_class_field_address_n2067 = &(*hxc_l_self).hxc_portalWaterRenderer;
                  struct hxc_caxecraft_app_StagedPlayableLevel *hxc_l_tmp_load_result_n2068 = hxc_l_preview_h115c0495eae6;
                  hxc_l_gc_roots[665] = (const void *)hxc_l_tmp_load_result_n2068;
                  if (hxc_l_tmp_load_result_n2068 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_class_field_load_result_n2069 = (*hxc_l_tmp_load_result_n2068).hxc_stagedView;
                  hxc_l_gc_roots[666] = (const void *)hxc_l_tmp_class_field_load_result_n2069;
                  if (hxc_l_tmp_class_field_load_result_n2069 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_LoadedContentGeneration *hxc_l_tmp_class_field_load_result_n2070 = (*hxc_l_tmp_class_field_load_result_n2069).hxc_loadedGeneration;
                  hxc_l_gc_roots[667] = (const void *)hxc_l_tmp_class_field_load_result_n2070;
                  if (hxc_l_tmp_class_field_load_result_n2070 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_class_field_load_result_n2071 = (*hxc_l_tmp_class_field_load_result_n2070).hxc_ownedSession;
                  hxc_l_gc_roots[668] = (const void *)hxc_l_tmp_class_field_load_result_n2071;
                  if (hxc_l_tmp_class_field_load_result_n2071 == NULL)
                  {
                    abort();
                  }
                  size_t hxc_l_tmp_length_n2073;
                  const uint8_t *hxc_l_tmp_instance_call_result_n2072 = hxc_caxecraft_domain_GameSession_worldView(hxc_l_tmp_class_field_load_result_n2071, &hxc_l_tmp_length_n2073);
                  struct Texture hxc_l_tmp_load_result_n2074 = hxc_l_terrainTexture;
                  bool hxc_l_tmp_load_result_n2075 = hxc_l_terrainTextureReady;
                  hxc_l_gc_roots[669] = (const void *)hxc_l_preview_h115c0495eae6;
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_class_field_load_result_n2077 = (*hxc_l_preview_h115c0495eae6).hxc_stagedView;
                  hxc_l_gc_roots[670] = (const void *)hxc_l_tmp_class_field_load_result_n2077;
                  if (hxc_l_tmp_class_field_load_result_n2077 == NULL)
                  {
                    abort();
                  }
                  int32_t hxc_l_tmp_class_field_load_result_n2078 = (*hxc_l_tmp_class_field_load_result_n2077).hxc_waterCell;
                  double hxc_l_tmp_load_result_n2079 = hxc_l_eyeX;
                  double hxc_l_tmp_load_result_n2080 = hxc_l_eyeY;
                  double hxc_l_tmp_load_result_n2081 = hxc_l_eyeZ;
                  hxc_l_gc_roots[671] = (const void *)hxc_l_portal_h232808d81e9b;
                  double hxc_l_tmp_class_field_load_result_n2083 = (*hxc_l_portal_h232808d81e9b).hxc_offsetXValue;
                  hxc_l_gc_roots[672] = (const void *)hxc_l_portal_h232808d81e9b;
                  double hxc_l_tmp_class_field_load_result_n2085 = (*hxc_l_portal_h232808d81e9b).hxc_offsetYValue;
                  hxc_l_gc_roots[673] = (const void *)hxc_l_portal_h232808d81e9b;
                  double hxc_l_tmp_class_field_load_result_n2087 = (*hxc_l_portal_h232808d81e9b).hxc_offsetZValue;
                  hxc_caxecraft_app_WaterRenderer_drawTranslated(hxc_l_tmp_owned_class_field_address_n2067, hxc_l_tmp_instance_call_result_n2072, hxc_l_tmp_length_n2073, hxc_l_tmp_load_result_n2074, hxc_l_tmp_load_result_n2075, hxc_l_tmp_class_field_load_result_n2078, hxc_l_tmp_load_result_n2079, hxc_l_tmp_load_result_n2080, hxc_l_tmp_load_result_n2081, hxc_l_tmp_class_field_load_result_n2083, hxc_l_tmp_class_field_load_result_n2085, hxc_l_tmp_class_field_load_result_n2087);
                }
                if (hxc_l_self == NULL)
                {
                  abort();
                }
                struct hxc_caxecraft_app_WaterRenderer *hxc_l_tmp_owned_class_field_address_n2088 = &(*hxc_l_self).hxc_waterRenderer;
                struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n2089 = hxc_l_session;
                hxc_l_gc_roots[674] = (const void *)hxc_l_tmp_load_result_n2089;
                if (hxc_l_tmp_load_result_n2089 == NULL)
                {
                  abort();
                }
                size_t hxc_l_tmp_length_n2091;
                const uint8_t *hxc_l_tmp_instance_call_result_n2090 = hxc_caxecraft_domain_GameSession_worldView(hxc_l_tmp_load_result_n2089, &hxc_l_tmp_length_n2091);
                struct Texture hxc_l_tmp_load_result_n2092 = hxc_l_terrainTexture;
                bool hxc_l_tmp_load_result_n2093 = hxc_l_terrainTextureReady;
                struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2094 = hxc_l_levelView_h16c29e5b8478;
                hxc_l_gc_roots[675] = (const void *)hxc_l_tmp_load_result_n2094;
                if (hxc_l_tmp_load_result_n2094 == NULL)
                {
                  abort();
                }
                int32_t hxc_l_tmp_class_field_load_result_n2095 = (*hxc_l_tmp_load_result_n2094).hxc_waterCell;
                double hxc_l_tmp_load_result_n2096 = hxc_l_eyeX;
                double hxc_l_tmp_load_result_n2097 = hxc_l_eyeY;
                struct hxc_caxecraft_app_WaterRenderCounters hxc_l_tmp_instance_call_result_n2099 = hxc_caxecraft_app_WaterRenderer_draw(hxc_l_tmp_owned_class_field_address_n2088, hxc_l_tmp_instance_call_result_n2090, hxc_l_tmp_length_n2091, hxc_l_tmp_load_result_n2092, hxc_l_tmp_load_result_n2093, hxc_l_tmp_class_field_load_result_n2095, hxc_l_tmp_load_result_n2096, hxc_l_tmp_load_result_n2097, hxc_l_eyeZ);
                struct hxc_caxecraft_app_WaterRenderCounters hxc_l_waterCounters = hxc_l_tmp_instance_call_result_n2099;
                int32_t hxc_l_tmp_record_field_load_result_n2100 = hxc_l_renderCounters.hxc_visible;
                int32_t hxc_l_totalVisible = hxc_i32_add_wrapping(hxc_l_tmp_record_field_load_result_n2100, hxc_l_waterCounters.hxc_visible);
                int32_t hxc_l_tmp_record_field_load_result_n2102 = hxc_l_renderCounters.hxc_drawCalls;
                int32_t hxc_l_totalDrawCalls = hxc_i32_add_wrapping(hxc_l_tmp_record_field_load_result_n2102, hxc_l_waterCounters.hxc_drawCalls);
                struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n2104 = hxc_l_contentRegistry;
                hxc_l_gc_roots[676] = (const void *)hxc_l_tmp_load_result_n2104;
                struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n2105 = hxc_l_session;
                hxc_l_gc_roots[677] = (const void *)hxc_l_tmp_load_result_n2105;
                struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2106 = hxc_l_levelView_h16c29e5b8478;
                hxc_l_gc_roots[678] = (const void *)hxc_l_tmp_load_result_n2106;
                struct Texture hxc_l_tmp_load_result_n2107 = hxc_l_entityTexture;
                bool hxc_l_tmp_load_result_n2108 = hxc_l_entityTextureReady;
                struct Texture hxc_l_tmp_load_result_n2109 = hxc_l_itemTexture;
                bool hxc_l_tmp_load_result_n2110 = hxc_l_itemTextureReady;
                struct Texture hxc_l_tmp_load_result_n2111 = hxc_l_adventureItemTexture;
                bool hxc_l_tmp_load_result_n2112 = hxc_l_adventureItemTextureReady;
                struct Texture hxc_l_tmp_load_result_n2113 = hxc_l_terrainTexture;
                bool hxc_l_tmp_load_result_n2114 = hxc_l_terrainTextureReady;
                struct hxc_caxecraft_app_RuntimeTextureAtlasCatalog *hxc_l_tmp_load_result_n2115 = hxc_l_runtimeTextures;
                hxc_l_gc_roots[679] = (const void *)hxc_l_tmp_load_result_n2115;
                struct hxc_caxecraft_app_RuntimeVoxelModelCatalog *hxc_l_tmp_load_result_n2116 = hxc_l_runtimeModels;
                hxc_l_gc_roots[680] = (const void *)hxc_l_tmp_load_result_n2116;
                struct hxc_caxecraft_app_VoxelFrameAnimationPlayer *hxc_l_tmp_load_result_n2117 = hxc_l_modelAnimations;
                struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_load_result_n2118 = hxc_l_frameLevelOwner;
                hxc_l_gc_roots[681] = (const void *)hxc_l_tmp_load_result_n2118;
                if (hxc_l_tmp_load_result_n2118 == NULL)
                {
                  abort();
                }
                struct hxc_caxecraft_content_ActiveContent *hxc_l_tmp_class_field_load_result_n2119 = (*hxc_l_tmp_load_result_n2118).hxc_content;
                hxc_l_gc_roots[682] = (const void *)hxc_l_tmp_class_field_load_result_n2119;
                if (hxc_l_tmp_class_field_load_result_n2119 == NULL)
                {
                  abort();
                }
                struct hxc_caxecraft_content_LoadedContentGeneration *hxc_l_tmp_class_field_load_result_n2120 = (*hxc_l_tmp_class_field_load_result_n2119).hxc_active;
                hxc_l_gc_roots[683] = (const void *)hxc_l_tmp_class_field_load_result_n2120;
                if (hxc_l_tmp_class_field_load_result_n2120 == NULL)
                {
                  abort();
                }
                int32_t hxc_l_tmp_class_field_load_result_n2121 = (*hxc_l_tmp_class_field_load_result_n2120).hxc_generationIdValue;
                hxc_caxecraft_app_StatefulObjectRenderer_drawStatefulObjects(hxc_l_tmp_load_result_n2104, hxc_l_tmp_load_result_n2105, hxc_l_tmp_load_result_n2106, hxc_l_tmp_load_result_n2107, hxc_l_tmp_load_result_n2108, hxc_l_tmp_load_result_n2109, hxc_l_tmp_load_result_n2110, hxc_l_tmp_load_result_n2111, hxc_l_tmp_load_result_n2112, hxc_l_tmp_load_result_n2113, hxc_l_tmp_load_result_n2114, hxc_l_tmp_load_result_n2115, hxc_l_tmp_load_result_n2116, hxc_l_tmp_load_result_n2117, hxc_l_tmp_class_field_load_result_n2121, hxc_l_completedTicks);
                if (hxc_l_cameraView.hxc_avatarVisible)
                {
                  struct Camera3D hxc_l_tmp_load_result_n2124 = hxc_l_camera;
                  struct hxc_caxecraft_app_RuntimeTextureAtlasCatalog *hxc_l_tmp_load_result_n2125 = hxc_l_runtimeTextures;
                  hxc_l_gc_roots[684] = (const void *)hxc_l_tmp_load_result_n2125;
                  double hxc_l_tmp_record_field_load_result_n2126 = hxc_l_renderPosition.hxc_x;
                  double hxc_l_tmp_record_field_load_result_n2127 = hxc_l_renderPosition.hxc_y;
                  hxc_caxecraft_app_CaxecraftApp_drawPlayerAvatar(hxc_l_tmp_load_result_n2124, hxc_l_tmp_load_result_n2125, hxc_l_tmp_record_field_load_result_n2126, hxc_l_tmp_record_field_load_result_n2127, hxc_l_renderPosition.hxc_z);
                }
                struct Camera3D hxc_l_tmp_load_result_n2129 = hxc_l_camera;
                struct Texture hxc_l_tmp_load_result_n2130 = hxc_l_entityTexture;
                bool hxc_l_tmp_load_result_n2131 = hxc_l_entityTextureReady;
                struct hxc_caxecraft_app_RuntimeTextureAtlasCatalog *hxc_l_tmp_load_result_n2132 = hxc_l_runtimeTextures;
                hxc_l_gc_roots[685] = (const void *)hxc_l_tmp_load_result_n2132;
                struct hxc_array_ref *hxc_l_tmp_load_result_n2133 = hxc_l_dialogueActors;
                struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2134 = hxc_l_levelView_h16c29e5b8478;
                hxc_l_gc_roots[686] = (const void *)hxc_l_tmp_load_result_n2134;
                struct hxc_array_ref *hxc_l_tmp_load_result_n2135 = hxc_l_enemies;
                hxc_caxecraft_app_CaxecraftApp_drawActors(hxc_l_tmp_load_result_n2129, hxc_l_tmp_load_result_n2130, hxc_l_tmp_load_result_n2131, hxc_l_tmp_load_result_n2132, hxc_l_tmp_load_result_n2133, hxc_l_tmp_load_result_n2134, hxc_l_tmp_load_result_n2135, hxc_l_itemDrops);
                struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n2137 = hxc_l_contentRegistry;
                hxc_l_gc_roots[687] = (const void *)hxc_l_tmp_load_result_n2137;
                struct Camera3D hxc_l_tmp_load_result_n2138 = hxc_l_camera;
                struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n2139 = hxc_l_session;
                hxc_l_gc_roots[688] = (const void *)hxc_l_tmp_load_result_n2139;
                if (hxc_l_tmp_load_result_n2139 == NULL)
                {
                  abort();
                }
                size_t hxc_l_tmp_length_n2141;
                const int32_t *hxc_l_tmp_instance_call_result_n2140 = hxc_caxecraft_domain_GameSession_authoredItemsView(hxc_l_tmp_load_result_n2139, &hxc_l_tmp_length_n2141);
                struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2142 = hxc_l_levelView_h16c29e5b8478;
                hxc_l_gc_roots[689] = (const void *)hxc_l_tmp_load_result_n2142;
                struct Texture hxc_l_tmp_load_result_n2143 = hxc_l_itemTexture;
                bool hxc_l_tmp_load_result_n2144 = hxc_l_itemTextureReady;
                struct Texture hxc_l_tmp_load_result_n2145 = hxc_l_adventureItemTexture;
                bool hxc_l_tmp_load_result_n2146 = hxc_l_adventureItemTextureReady;
                hxc_l_gc_roots[690] = (const void *)hxc_l_runtimeTextures;
                hxc_caxecraft_app_AuthoredItemRenderer_drawWorldItems(hxc_l_tmp_load_result_n2137, hxc_l_tmp_load_result_n2138, hxc_l_tmp_instance_call_result_n2140, hxc_l_tmp_length_n2141, hxc_l_tmp_load_result_n2142, hxc_l_tmp_load_result_n2143, hxc_l_tmp_load_result_n2144, hxc_l_tmp_load_result_n2145, hxc_l_tmp_load_result_n2146, hxc_l_runtimeTextures);
                struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n2148 = hxc_l_contentRegistry;
                hxc_l_gc_roots[691] = (const void *)hxc_l_tmp_load_result_n2148;
                struct Camera3D hxc_l_tmp_load_result_n2149 = hxc_l_camera;
                struct hxc_array_ref *hxc_l_tmp_load_result_n2150 = hxc_l_itemDrops;
                struct Texture hxc_l_tmp_load_result_n2151 = hxc_l_itemTexture;
                bool hxc_l_tmp_load_result_n2152 = hxc_l_itemTextureReady;
                struct Texture hxc_l_tmp_load_result_n2153 = hxc_l_adventureItemTexture;
                bool hxc_l_tmp_load_result_n2154 = hxc_l_adventureItemTextureReady;
                hxc_l_gc_roots[692] = (const void *)hxc_l_runtimeTextures;
                hxc_caxecraft_app_AuthoredItemRenderer_drawItemDrops(hxc_l_tmp_load_result_n2148, hxc_l_tmp_load_result_n2149, hxc_l_tmp_load_result_n2150, hxc_l_tmp_load_result_n2151, hxc_l_tmp_load_result_n2152, hxc_l_tmp_load_result_n2153, hxc_l_tmp_load_result_n2154, hxc_l_runtimeTextures);
                if (hxc_l_hit.hxc_hit)
                {
                  double hxc_l_y_h946a4eb58227 = (double)hxc_l_hit.hxc_cellY + 0.5;
                  double hxc_l_z_hbec85417b033 = (double)hxc_l_hit.hxc_cellZ + 0.5;
                  int32_t hxc_l_tmp_record_field_load_result_n2159 = hxc_l_hit.hxc_cellX;
                  double hxc_l_tmp_load_result_n2160 = hxc_l_y_h946a4eb58227;
                  DrawCubeWires((struct Vector3){ .x = (float)((double)hxc_l_tmp_record_field_load_result_n2159 + 0.5), .y = (float)hxc_l_tmp_load_result_n2160, .z = (float)hxc_l_z_hbec85417b033 }, (float)1.04, (float)1.04, (float)1.04, (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 });
                }
                EndMode3D();
                if (hxc_l_cameraWaterBlend > 0.0)
                {
                  int32_t hxc_l_overlayAlpha = hxc_f64_to_i32_saturating(105.0 * hxc_l_cameraWaterBlend);
                  int32_t hxc_l_tmp_native_call_result_n2166 = GetScreenWidth();
                  int32_t hxc_l_width_h1c91bab7184a = (int32_t)hxc_l_tmp_native_call_result_n2166;
                  int32_t hxc_l_tmp_native_call_result_n2167 = GetScreenHeight();
                  int32_t hxc_l_height_he386a92544d6 = (int32_t)hxc_l_tmp_native_call_result_n2167;
                  uint8_t hxc_l_red_hbf8bcb4249d0 = (uint8_t)31;
                  uint8_t hxc_l_green_he28151af493b = (uint8_t)115;
                  uint8_t hxc_l_blue_h9d6f494f4e0e = (uint8_t)154;
                  int32_t hxc_l_tmp_load_result_n2168 = hxc_l_overlayAlpha;
                  int32_t hxc_l_tmp_conditional_result_n610 = 0;
                  if (hxc_l_tmp_load_result_n2168 < 0)
                  {
                    hxc_l_tmp_conditional_result_n610 = 0;
                  }
                  else
                  {
                    int32_t hxc_l_tmp_load_result_n2169 = hxc_l_overlayAlpha;
                    int32_t hxc_l_tmp_conditional_result_n611 = 0;
                    if (hxc_l_tmp_load_result_n2169 > 255)
                    {
                      hxc_l_tmp_conditional_result_n611 = 255;
                    }
                    else
                    {
                      hxc_l_tmp_conditional_result_n611 = hxc_l_overlayAlpha;
                    }
                    hxc_l_tmp_conditional_result_n610 = hxc_l_tmp_conditional_result_n611;
                  }
                  uint8_t hxc_l_alpha_h309c1254701e = (uint8_t)hxc_l_tmp_conditional_result_n610;
                  uint8_t hxc_l_tmp_load_result_n2173 = hxc_l_red_hbf8bcb4249d0;
                  uint8_t hxc_l_tmp_load_result_n2174 = hxc_l_green_he28151af493b;
                  uint8_t hxc_l_tmp_load_result_n2175 = hxc_l_blue_h9d6f494f4e0e;
                  struct Color hxc_l_this1_hee3f0818b7ba = (struct Color){ .r = hxc_l_tmp_load_result_n2173, .g = hxc_l_tmp_load_result_n2174, .b = hxc_l_tmp_load_result_n2175, .a = hxc_l_alpha_h309c1254701e };
                  int32_t hxc_l_tmp_load_result_n2178 = hxc_l_width_h1c91bab7184a;
                  int32_t hxc_l_tmp_load_result_n2179 = hxc_l_height_he386a92544d6;
                  DrawRectangle((int32_t)0, (int32_t)0, (int32_t)hxc_l_tmp_load_result_n2178, (int32_t)hxc_l_tmp_load_result_n2179, hxc_l_this1_hee3f0818b7ba);
                }
                struct hxc_optional_caxecraft_app_ConversationState hxc_l_tmp_load_result_n2181 = hxc_l_conversation;
                bool hxc_l_tmp_short_circuit_result_n614 = !hxc_l_tmp_load_result_n2181.hxc_has_value;
                if (!!hxc_l_tmp_load_result_n2181.hxc_has_value)
                {
                  bool hxc_l_tmp_string_null_equality_result_n615 = hxc_l_activeDialogue.data == NULL;
                  hxc_l_tmp_short_circuit_result_n614 = hxc_l_tmp_string_null_equality_result_n615;
                }
                bool hxc_l_tmp_short_circuit_load_result_n2184 = hxc_l_tmp_short_circuit_result_n614;
                hxc_string hxc_l_tmp_conditional_managed_result_n616 = { 0 };
                if (hxc_l_tmp_short_circuit_load_result_n2184)
                {
                  hxc_l_tmp_conditional_managed_result_n616 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                  if (hxc_string_retain(hxc_l_tmp_conditional_managed_result_n616) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                }
                else
                {
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2185 = hxc_l_levelView_h16c29e5b8478;
                  hxc_l_gc_roots[693] = (const void *)hxc_l_tmp_load_result_n2185;
                  if (hxc_l_tmp_load_result_n2185 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2186 = (*hxc_l_tmp_load_result_n2185).hxc_levelPresentation;
                  hxc_l_gc_roots[694] = (const void *)hxc_l_tmp_class_field_load_result_n2186;
                  if (hxc_l_tmp_class_field_load_result_n2186 == NULL)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_load_result_n2187 = hxc_l_activeDialogue;
                  struct hxc_optional_caxecraft_app_ConversationState hxc_l_tmp_load_result_n2188 = hxc_l_conversation;
                  if (!hxc_l_tmp_load_result_n2188.hxc_has_value)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_instance_call_result_n2191 = hxc_caxecraft_content_RuntimeLevelPresentation_dialogueSpeaker(hxc_l_tmp_class_field_load_result_n2186, hxc_l_tmp_load_result_n2187, hxc_l_tmp_load_result_n2188.hxc_value.hxc_lineIndex);
                  hxc_l_tmp_conditional_managed_result_n616 = hxc_l_tmp_instance_call_result_n2191;
                }
                hxc_string hxc_l_tmp_conditional_managed_move_result_n2192 = hxc_l_tmp_conditional_managed_result_n616;
                hxc_l_conversationSpeaker = hxc_l_tmp_conditional_managed_move_result_n2192;
                enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n2193 = hxc_l_screen;
                enum hxc_caxecraft_app_LevelProblemReader hxc_l_tmp_call_result_n2195 = hxc_caxecraft_app_LevelProblem_levelProblemReader(hxc_l_tmp_load_result_n2193, hxc_l_selectedMode);
                enum hxc_caxecraft_app_LevelProblemReader hxc_l_problemReader = hxc_l_tmp_call_result_n2195;
                double hxc_l_tmp_record_field_x_n619 = hxc_l_character.hxc_body.hxc_x;
                double hxc_l_tmp_record_field_z_n620 = hxc_l_character.hxc_body.hxc_z;
                struct hxc_caxecraft_domain_VitalsState hxc_l_tmp_record_field_vitals_n621 = hxc_l_character.hxc_vitals;
                struct hxc_optional_caxecraft_domain_AquaticEquipment hxc_l_tmp_load_result_n2199 = hxc_l_wornEquipment;
                int32_t hxc_l_tmp_conditional_result_n622 = 0;
                if (!hxc_l_tmp_load_result_n2199.hxc_has_value)
                {
                  hxc_l_tmp_conditional_result_n622 = -1;
                }
                else
                {
                  struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n2200 = hxc_l_contentRegistry;
                  hxc_l_gc_roots[695] = (const void *)hxc_l_tmp_load_result_n2200;
                  if (hxc_l_tmp_load_result_n2200 == NULL)
                  {
                    abort();
                  }
                  struct hxc_optional_caxecraft_domain_AquaticEquipment hxc_l_tmp_load_result_n2201 = hxc_l_wornEquipment;
                  if (!hxc_l_tmp_load_result_n2201.hxc_has_value)
                  {
                    abort();
                  }
                  int32_t hxc_l_tmp_instance_call_result_n2204 = hxc_caxecraft_content_RuntimeContentRegistry_itemStorageCode(hxc_l_tmp_load_result_n2200, hxc_l_tmp_load_result_n2201.hxc_value.hxc_item);
                  hxc_l_tmp_conditional_result_n622 = hxc_l_tmp_instance_call_result_n2204;
                }
                int32_t hxc_l_tmp_conditional_load_result_n2205 = hxc_l_tmp_conditional_result_n622;
                int32_t hxc_l_tmp_load_result_n2206 = hxc_l_aquaticEquipmentFrames;
                bool hxc_l_tmp_record_field_load_result_n2207 = hxc_l_character.hxc_aquatic.hxc_headSubmerged;
                int32_t hxc_l_tmp_record_field_load_result_n2208 = hxc_l_character.hxc_aquatic.hxc_breathTicks;
                int32_t hxc_l_tmp_record_field_load_result_n2209 = hxc_l_character.hxc_aquaticProfile.hxc_maximumBreathTicks;
                struct hxc_caxecraft_domain_VitalsState hxc_l_tmp_record_field_vitals_load_result_n2210 = hxc_l_tmp_record_field_vitals_n621;
                double hxc_l_tmp_record_field_x_load_result_n2211 = hxc_l_tmp_record_field_x_n619;
                struct hxc_caxecraft_app_HudCharacterView hxc_l_hudView_h33a2747dce6f = (struct hxc_caxecraft_app_HudCharacterView){ .hxc_aquaticEquipmentCode = hxc_l_tmp_conditional_load_result_n2205, .hxc_aquaticEquipmentVisible = hxc_l_tmp_load_result_n2206 > 0, .hxc_breathTicks = hxc_l_tmp_record_field_load_result_n2208, .hxc_headSubmerged = hxc_l_tmp_record_field_load_result_n2207, .hxc_maximumBreathTicks = hxc_l_tmp_record_field_load_result_n2209, .hxc_vitals = hxc_l_tmp_record_field_vitals_load_result_n2210, .hxc_x = hxc_l_tmp_record_field_x_load_result_n2211, .hxc_z = hxc_l_tmp_record_field_z_n620 };
                bool hxc_l_tmp_record_field_placementBlocked_n624 = hxc_l_placementBlockedFrames > 0;
                bool hxc_l_tmp_record_field_strikeHit_n625 = hxc_l_strikeHitFrames > 0;
                bool hxc_l_tmp_record_field_enemyDefeated_n626 = hxc_l_enemyDefeatedFrames > 0;
                bool hxc_l_tmp_record_field_enemyAttacked_n627 = hxc_l_enemyAttackFrames > 0;
                bool hxc_l_tmp_record_field_pickedUp_n628 = hxc_l_pickupFrames > 0;
                int32_t hxc_l_tmp_record_field_pickupAmount_n629 = hxc_l_pickupAmount;
                int32_t hxc_l_tmp_record_field_inventoryFullReason_n630 = hxc_l_inventoryFullReason;
                int32_t hxc_l_tmp_record_field_recoveryDecision_n631 = hxc_l_recoveryFeedback;
                bool hxc_l_tmp_record_field_recoveryVisible_n632 = hxc_l_recoveryFeedbackFrames > 0;
                struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n2223 = hxc_l_levelProblems;
                if (hxc_l_tmp_load_result_n2223 == NULL)
                {
                  abort();
                }
                struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n2224 = hxc_l_uiCatalog;
                hxc_l_gc_roots[696] = (const void *)hxc_l_tmp_load_result_n2224;
                int32_t hxc_l_tmp_load_result_n2225 = hxc_l_locale;
                hxc_string hxc_l_tmp_instance_call_result_n2227 = hxc_caxecraft_app_LevelProblemBoard_text(hxc_l_tmp_load_result_n2223, hxc_l_tmp_load_result_n2224, hxc_l_tmp_load_result_n2225, hxc_l_problemReader);
                hxc_string hxc_l_tmp_record_field_levelProblem_n633 = hxc_l_tmp_instance_call_result_n2227;
                struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n2228 = hxc_l_session;
                hxc_l_gc_roots[697] = (const void *)hxc_l_tmp_load_result_n2228;
                if (hxc_l_tmp_load_result_n2228 == NULL)
                {
                  abort();
                }
                struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_tmp_instance_call_result_n2229 = hxc_caxecraft_domain_GameSession_ruleFailure(hxc_l_tmp_load_result_n2228);
                hxc_l_tmp_optional_null_equality_owner_n634 = hxc_l_tmp_instance_call_result_n2229;
                struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_tmp_optional_null_equality_borrow_result_n2230 = hxc_l_tmp_optional_null_equality_owner_n634;
                bool hxc_l_tmp_short_circuit_result_n635 = hxc_l_tmp_optional_null_equality_borrow_result_n2230.hxc_has_value;
                if (hxc_l_tmp_optional_null_equality_borrow_result_n2230.hxc_has_value)
                {
                  struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n2231 = hxc_l_levelProblems;
                  if (hxc_l_tmp_load_result_n2231 == NULL)
                  {
                    abort();
                  }
                  struct hxc_optional_caxecraft_app_LevelProblem hxc_l_tmp_instance_call_result_n2232 = hxc_caxecraft_app_LevelProblemBoard_current(hxc_l_tmp_load_result_n2231);
                  hxc_l_tmp_optional_null_equality_owner_n636 = hxc_l_tmp_instance_call_result_n2232;
                  hxc_l_tmp_short_circuit_result_n635 = !hxc_l_tmp_optional_null_equality_owner_n636.hxc_has_value;
                  hxc_optional_ec65b701_destroy(&hxc_l_tmp_optional_null_equality_owner_n636);
                }
                bool hxc_l_tmp_short_circuit_load_result_n2234 = hxc_l_tmp_short_circuit_result_n635;
                hxc_string hxc_l_tmp_conditional_managed_result_n637 = { 0 };
                if (hxc_l_tmp_short_circuit_load_result_n2234)
                {
                  struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n2235 = hxc_l_uiCatalog;
                  hxc_l_gc_roots[698] = (const void *)hxc_l_tmp_load_result_n2235;
                  int32_t hxc_l_tmp_load_result_n2236 = hxc_l_locale;
                  hxc_string hxc_l_tmp_call_result_n2238 = hxc_caxecraft_app_LevelProblem_stoppedLevelSign(hxc_l_tmp_load_result_n2235, hxc_l_tmp_load_result_n2236, hxc_l_problemReader);
                  hxc_l_tmp_conditional_managed_result_n637 = hxc_l_tmp_call_result_n2238;
                }
                else
                {
                  hxc_l_tmp_conditional_managed_result_n637 = (hxc_string){ (const uint8_t *)"", 0, true, NULL };
                  if (hxc_string_retain(hxc_l_tmp_conditional_managed_result_n637) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                }
                hxc_string hxc_l_tmp_conditional_managed_move_result_n2239 = hxc_l_tmp_conditional_managed_result_n637;
                hxc_string hxc_l_tmp_record_field_stoppedLevelSign_n638 = hxc_l_tmp_conditional_managed_move_result_n2239;
                bool hxc_l_tmp_load_result_n2240 = hxc_l_paused;
                bool hxc_l_tmp_short_circuit_result_n639 = hxc_l_tmp_load_result_n2240;
                if (hxc_l_tmp_load_result_n2240)
                {
                  struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n2241 = hxc_l_session;
                  hxc_l_gc_roots[699] = (const void *)hxc_l_tmp_load_result_n2241;
                  if (hxc_l_tmp_load_result_n2241 == NULL)
                  {
                    abort();
                  }
                  bool hxc_l_tmp_instance_call_result_n2242 = hxc_caxecraft_domain_GameSession_hasLevelProblem(hxc_l_tmp_load_result_n2241);
                  hxc_l_tmp_short_circuit_result_n639 = hxc_l_tmp_instance_call_result_n2242;
                }
                bool hxc_l_tmp_short_circuit_load_result_n2243 = hxc_l_tmp_short_circuit_result_n639;
                hxc_string hxc_l_tmp_conditional_managed_result_n640 = { 0 };
                if (hxc_l_tmp_short_circuit_load_result_n2243)
                {
                  struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n2244 = hxc_l_uiCatalog;
                  hxc_l_gc_roots[700] = (const void *)hxc_l_tmp_load_result_n2244;
                  int32_t hxc_l_tmp_load_result_n2245 = hxc_l_locale;
                  int32_t hxc_l_tmp_load_result_n2246 = hxc_l_promptDevice;
                  hxc_string hxc_l_tmp_call_result_n2248 = hxc_caxecraft_app_LevelProblem_leaveLevelText(hxc_l_tmp_load_result_n2244, hxc_l_tmp_load_result_n2245, hxc_l_tmp_load_result_n2246 == 1, hxc_l_problemReader);
                  hxc_l_tmp_conditional_managed_result_n640 = hxc_l_tmp_call_result_n2248;
                }
                else
                {
                  hxc_l_tmp_conditional_managed_result_n640 = (hxc_string){ (const uint8_t *)"", 0, true, NULL };
                  if (hxc_string_retain(hxc_l_tmp_conditional_managed_result_n640) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                }
                hxc_string hxc_l_tmp_conditional_managed_move_result_n2249 = hxc_l_tmp_conditional_managed_result_n640;
                bool hxc_l_tmp_record_field_enemyAttacked_load_result_n2250 = hxc_l_tmp_record_field_enemyAttacked_n627;
                bool hxc_l_tmp_record_field_enemyDefeated_load_result_n2251 = hxc_l_tmp_record_field_enemyDefeated_n626;
                int32_t hxc_l_tmp_record_field_inventoryFullReason_load_result_n2252 = hxc_l_tmp_record_field_inventoryFullReason_n630;
                hxc_string hxc_l_tmp_record_field_levelProblem_load_result_n2253 = hxc_l_tmp_record_field_levelProblem_n633;
                bool hxc_l_tmp_record_field_pickedUp_load_result_n2254 = hxc_l_tmp_record_field_pickedUp_n628;
                int32_t hxc_l_tmp_record_field_pickupAmount_load_result_n2255 = hxc_l_tmp_record_field_pickupAmount_n629;
                bool hxc_l_tmp_record_field_placementBlocked_load_result_n2256 = hxc_l_tmp_record_field_placementBlocked_n624;
                int32_t hxc_l_tmp_record_field_recoveryDecision_load_result_n2257 = hxc_l_tmp_record_field_recoveryDecision_n631;
                bool hxc_l_tmp_record_field_recoveryVisible_load_result_n2258 = hxc_l_tmp_record_field_recoveryVisible_n632;
                hxc_string hxc_l_tmp_record_field_stoppedLevelSign_load_result_n2259 = hxc_l_tmp_record_field_stoppedLevelSign_n638;
                hxc_l_hudView1 = (struct hxc_caxecraft_app_HudFeedbackView){ .hxc_enemyAttacked = hxc_l_tmp_record_field_enemyAttacked_load_result_n2250, .hxc_enemyDefeated = hxc_l_tmp_record_field_enemyDefeated_load_result_n2251, .hxc_inventoryFullReason = hxc_l_tmp_record_field_inventoryFullReason_load_result_n2252, .hxc_leaveLevelHelp = hxc_l_tmp_conditional_managed_move_result_n2249, .hxc_levelProblem = hxc_l_tmp_record_field_levelProblem_load_result_n2253, .hxc_pickedUp = hxc_l_tmp_record_field_pickedUp_load_result_n2254, .hxc_pickupAmount = hxc_l_tmp_record_field_pickupAmount_load_result_n2255, .hxc_placementBlocked = hxc_l_tmp_record_field_placementBlocked_load_result_n2256, .hxc_recoveryDecision = hxc_l_tmp_record_field_recoveryDecision_load_result_n2257, .hxc_recoveryVisible = hxc_l_tmp_record_field_recoveryVisible_load_result_n2258, .hxc_stoppedLevelSign = hxc_l_tmp_record_field_stoppedLevelSign_load_result_n2259, .hxc_strikeHit = hxc_l_tmp_record_field_strikeHit_n625 };
                struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2262 = hxc_l_levelView_h16c29e5b8478;
                hxc_l_gc_roots[701] = (const void *)hxc_l_tmp_load_result_n2262;
                if (hxc_l_tmp_load_result_n2262 == NULL)
                {
                  abort();
                }
                struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2263 = (*hxc_l_tmp_load_result_n2262).hxc_levelPresentation;
                hxc_l_gc_roots[702] = (const void *)hxc_l_tmp_class_field_load_result_n2263;
                struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_levelView1_he66921d96c81 = hxc_l_tmp_class_field_load_result_n2263;
                hxc_string hxc_l_hudView2_h0883d80b7b02 = { 0 };
                switch (hxc_l_locale) {
                  case 0:
                    {
                      hxc_l_hudView2_h0883d80b7b02 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                      if (hxc_string_retain(hxc_l_hudView2_h0883d80b7b02) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      break;
                    }
                  case 1:
                    {
                      hxc_l_hudView2_h0883d80b7b02 = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                      if (hxc_string_retain(hxc_l_hudView2_h0883d80b7b02) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      break;
                    }
                  default:
                    {
                      hxc_l_hudView2_h0883d80b7b02 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                      if (hxc_string_retain(hxc_l_hudView2_h0883d80b7b02) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      break;
                    }
                }
                hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n2265 = hxc_l_hudView2_h0883d80b7b02;
                hxc_l_tmp_managed_flow_owner_n643 = hxc_l_tmp_managed_flow_carrier_move_result_n2265;
                struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n2266 = hxc_l_levelView1_he66921d96c81;
                hxc_l_gc_roots[703] = (const void *)hxc_l_tmp_load_result_n2266;
                if (hxc_l_tmp_load_result_n2266 == NULL)
                {
                  abort();
                }
                hxc_string hxc_l_tmp_load_result_n2267 = hxc_l_conversationSpeaker;
                hxc_string hxc_l_tmp_instance_call_result_n2269 = hxc_caxecraft_content_RuntimeLevelPresentation_speakerName(hxc_l_tmp_load_result_n2266, hxc_l_tmp_load_result_n2267, hxc_l_tmp_managed_flow_owner_n643);
                hxc_l_hudView2_hf1a26e0f28fa = hxc_l_tmp_instance_call_result_n2269;
                struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2270 = hxc_l_levelView_h16c29e5b8478;
                hxc_l_gc_roots[704] = (const void *)hxc_l_tmp_load_result_n2270;
                if (hxc_l_tmp_load_result_n2270 == NULL)
                {
                  abort();
                }
                hxc_string hxc_l_tmp_instance_call_result_n2272 = hxc_caxecraft_app_PlayableLevelView_dialogueActorPresentationAsset(hxc_l_tmp_load_result_n2270, hxc_l_conversationSpeaker);
                hxc_l_hudView3 = hxc_l_tmp_instance_call_result_n2272;
                struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2273 = hxc_l_levelView_h16c29e5b8478;
                hxc_l_gc_roots[705] = (const void *)hxc_l_tmp_load_result_n2273;
                int32_t hxc_l_tmp_instance_call_result_n2275 = hxc_caxecraft_app_PlayableLevelView_dialogueActorPresentationCell(hxc_l_tmp_load_result_n2273, hxc_l_conversationSpeaker);
                int32_t hxc_l_hudView4 = hxc_l_tmp_instance_call_result_n2275;
                struct hxc_array_ref *hxc_l_tmp_load_result_n2276 = hxc_l_enemies;
                double hxc_l_tmp_record_field_load_result_n2277 = hxc_l_character.hxc_body.hxc_x;
                enum hxc_caxecraft_app_EnemyAlert hxc_l_tmp_call_result_n2279 = hxc_caxecraft_app_EnemyRoster_alertEnemy(hxc_l_tmp_load_result_n2276, hxc_l_tmp_record_field_load_result_n2277, hxc_l_character.hxc_body.hxc_z);
                enum hxc_caxecraft_app_EnemyAlert hxc_l_hudView5 = hxc_l_tmp_call_result_n2279;
                hxc_string hxc_l_locale1_h81977509ee76 = { 0 };
                switch (hxc_l_locale) {
                  case 0:
                    {
                      hxc_l_locale1_h81977509ee76 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                      if (hxc_string_retain(hxc_l_locale1_h81977509ee76) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      break;
                    }
                  case 1:
                    {
                      hxc_l_locale1_h81977509ee76 = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                      if (hxc_string_retain(hxc_l_locale1_h81977509ee76) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      break;
                    }
                  default:
                    {
                      hxc_l_locale1_h81977509ee76 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                      if (hxc_string_retain(hxc_l_locale1_h81977509ee76) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      break;
                    }
                }
                hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n2281 = hxc_l_locale1_h81977509ee76;
                hxc_l_tmp_managed_flow_owner_n649 = hxc_l_tmp_managed_flow_carrier_move_result_n2281;
                struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2282 = hxc_l_levelView_h16c29e5b8478;
                hxc_l_gc_roots[706] = (const void *)hxc_l_tmp_load_result_n2282;
                if (hxc_l_tmp_load_result_n2282 == NULL)
                {
                  abort();
                }
                struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2283 = (*hxc_l_tmp_load_result_n2282).hxc_levelPresentation;
                hxc_l_gc_roots[707] = (const void *)hxc_l_tmp_class_field_load_result_n2283;
                struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_this_h3f7c889c6e3a = hxc_l_tmp_class_field_load_result_n2283;
                struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n2284 = hxc_l_this_h3f7c889c6e3a;
                hxc_l_gc_roots[708] = (const void *)hxc_l_tmp_load_result_n2284;
                if (hxc_l_tmp_load_result_n2284 == NULL)
                {
                  abort();
                }
                hxc_l_gc_roots[709] = (const void *)hxc_l_this_h3f7c889c6e3a;
                struct hxc_caxecraft_scenario_ScenarioText hxc_l_tmp_class_field_load_result_n2286 = (*hxc_l_this_h3f7c889c6e3a).hxc_title;
                hxc_string hxc_l_tmp_instance_call_result_n2288 = hxc_caxecraft_content_RuntimeLevelPresentation_resolve(hxc_l_tmp_load_result_n2284, hxc_l_tmp_class_field_load_result_n2286, hxc_l_tmp_managed_flow_owner_n649);
                hxc_l_hudView6 = hxc_l_tmp_instance_call_result_n2288;
                hxc_string hxc_l_locale1_hfb7f17aa0b0d = { 0 };
                switch (hxc_l_locale) {
                  case 0:
                    {
                      hxc_l_locale1_hfb7f17aa0b0d = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                      if (hxc_string_retain(hxc_l_locale1_hfb7f17aa0b0d) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      break;
                    }
                  case 1:
                    {
                      hxc_l_locale1_hfb7f17aa0b0d = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                      if (hxc_string_retain(hxc_l_locale1_hfb7f17aa0b0d) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      break;
                    }
                  default:
                    {
                      hxc_l_locale1_hfb7f17aa0b0d = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                      if (hxc_string_retain(hxc_l_locale1_hfb7f17aa0b0d) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      break;
                    }
                }
                hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n2290 = hxc_l_locale1_hfb7f17aa0b0d;
                hxc_l_tmp_managed_flow_owner_n653 = hxc_l_tmp_managed_flow_carrier_move_result_n2290;
                struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2291 = hxc_l_levelView_h16c29e5b8478;
                hxc_l_gc_roots[710] = (const void *)hxc_l_tmp_load_result_n2291;
                if (hxc_l_tmp_load_result_n2291 == NULL)
                {
                  abort();
                }
                struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2292 = (*hxc_l_tmp_load_result_n2291).hxc_levelPresentation;
                hxc_l_gc_roots[711] = (const void *)hxc_l_tmp_class_field_load_result_n2292;
                if (hxc_l_tmp_class_field_load_result_n2292 == NULL)
                {
                  abort();
                }
                hxc_string hxc_l_tmp_load_result_n2293 = hxc_l_currentObjectiveId;
                hxc_string hxc_l_tmp_instance_call_result_n2295 = hxc_caxecraft_content_RuntimeLevelPresentation_objectiveTitle(hxc_l_tmp_class_field_load_result_n2292, hxc_l_tmp_load_result_n2293, hxc_l_tmp_managed_flow_owner_n653);
                hxc_l_hudView7 = hxc_l_tmp_instance_call_result_n2295;
                hxc_string hxc_l_hudView8 = { 0 };
                bool hxc_l_tmp_string_null_equality_result_n656 = hxc_l_latestJournalId.data == NULL;
                if (hxc_l_tmp_string_null_equality_result_n656)
                {
                  hxc_l_hudView8 = (hxc_string){ (const uint8_t *)"", 0, true, NULL };
                  if (hxc_string_retain(hxc_l_hudView8) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                }
                else
                {
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2298 = hxc_l_levelView_h16c29e5b8478;
                  hxc_l_gc_roots[712] = (const void *)hxc_l_tmp_load_result_n2298;
                  if (hxc_l_tmp_load_result_n2298 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2299 = (*hxc_l_tmp_load_result_n2298).hxc_levelPresentation;
                  hxc_l_gc_roots[713] = (const void *)hxc_l_tmp_class_field_load_result_n2299;
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_levelView_h89dbe679e1d1 = hxc_l_tmp_class_field_load_result_n2299;
                  hxc_string hxc_l_hudView_heb6c99196faa = { 0 };
                  switch (hxc_l_locale) {
                    case 0:
                      {
                        hxc_l_hudView_heb6c99196faa = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                        if (hxc_string_retain(hxc_l_hudView_heb6c99196faa) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        break;
                      }
                    case 1:
                      {
                        hxc_l_hudView_heb6c99196faa = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                        if (hxc_string_retain(hxc_l_hudView_heb6c99196faa) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        break;
                      }
                    default:
                      {
                        hxc_l_hudView_heb6c99196faa = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                        if (hxc_string_retain(hxc_l_hudView_heb6c99196faa) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        break;
                      }
                  }
                  hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n2301 = hxc_l_hudView_heb6c99196faa;
                  hxc_l_tmp_managed_flow_owner_n659 = hxc_l_tmp_managed_flow_carrier_move_result_n2301;
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n2302 = hxc_l_levelView_h89dbe679e1d1;
                  hxc_l_gc_roots[714] = (const void *)hxc_l_tmp_load_result_n2302;
                  if (hxc_l_tmp_load_result_n2302 == NULL)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_load_result_n2303 = hxc_l_latestJournalId;
                  hxc_string hxc_l_tmp_instance_call_result_n2305 = hxc_caxecraft_content_RuntimeLevelPresentation_journalTitle(hxc_l_tmp_load_result_n2302, hxc_l_tmp_load_result_n2303, hxc_l_tmp_managed_flow_owner_n659);
                  hxc_l_hudView8 = hxc_l_tmp_instance_call_result_n2305;
                  if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n659) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                }
                hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n2306 = hxc_l_hudView8;
                hxc_l_tmp_managed_flow_owner_n660 = hxc_l_tmp_managed_flow_carrier_move_result_n2306;
                hxc_string hxc_l_hudView9 = { 0 };
                bool hxc_l_tmp_string_null_equality_result_n662 = hxc_l_latestJournalId.data == NULL;
                if (hxc_l_tmp_string_null_equality_result_n662)
                {
                  hxc_l_hudView9 = (hxc_string){ (const uint8_t *)"", 0, true, NULL };
                  if (hxc_string_retain(hxc_l_hudView9) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                }
                else
                {
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2309 = hxc_l_levelView_h16c29e5b8478;
                  hxc_l_gc_roots[715] = (const void *)hxc_l_tmp_load_result_n2309;
                  if (hxc_l_tmp_load_result_n2309 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2310 = (*hxc_l_tmp_load_result_n2309).hxc_levelPresentation;
                  hxc_l_gc_roots[716] = (const void *)hxc_l_tmp_class_field_load_result_n2310;
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_levelView_ha22c316d2828 = hxc_l_tmp_class_field_load_result_n2310;
                  hxc_string hxc_l_hudView_h8adad2154fce = { 0 };
                  switch (hxc_l_locale) {
                    case 0:
                      {
                        hxc_l_hudView_h8adad2154fce = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                        if (hxc_string_retain(hxc_l_hudView_h8adad2154fce) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        break;
                      }
                    case 1:
                      {
                        hxc_l_hudView_h8adad2154fce = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                        if (hxc_string_retain(hxc_l_hudView_h8adad2154fce) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        break;
                      }
                    default:
                      {
                        hxc_l_hudView_h8adad2154fce = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                        if (hxc_string_retain(hxc_l_hudView_h8adad2154fce) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        break;
                      }
                  }
                  hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n2312 = hxc_l_hudView_h8adad2154fce;
                  hxc_l_tmp_managed_flow_owner_n665 = hxc_l_tmp_managed_flow_carrier_move_result_n2312;
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n2313 = hxc_l_levelView_ha22c316d2828;
                  hxc_l_gc_roots[717] = (const void *)hxc_l_tmp_load_result_n2313;
                  if (hxc_l_tmp_load_result_n2313 == NULL)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_load_result_n2314 = hxc_l_latestJournalId;
                  hxc_string hxc_l_tmp_instance_call_result_n2316 = hxc_caxecraft_content_RuntimeLevelPresentation_journalBody(hxc_l_tmp_load_result_n2313, hxc_l_tmp_load_result_n2314, hxc_l_tmp_managed_flow_owner_n665);
                  hxc_l_hudView9 = hxc_l_tmp_instance_call_result_n2316;
                  if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n665) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                }
                hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n2317 = hxc_l_hudView9;
                hxc_l_tmp_managed_flow_owner_n666 = hxc_l_tmp_managed_flow_carrier_move_result_n2317;
                bool hxc_l_tmp_load_result_n2318 = hxc_l_debugHudVisible;
                int32_t hxc_l_tmp_load_result_n2319 = hxc_l_totalVisible;
                int32_t hxc_l_tmp_load_result_n2320 = hxc_l_totalDrawCalls;
                int32_t hxc_l_tmp_load_result_n2321 = hxc_l_frameCount;
                int32_t hxc_l_tmp_load_result_n2322 = hxc_l_completedTicks;
                struct hxc_caxecraft_app_HudCharacterView hxc_l_tmp_load_result_n2324 = hxc_l_hudView_h33a2747dce6f;
                struct hxc_caxecraft_app_HudFeedbackView hxc_l_tmp_record_field_feedback_owner_n668 = hxc_l_hudView1;
                if (hxc_record_2726d081_retain(&hxc_l_tmp_record_field_feedback_owner_n668) != HXC_STATUS_OK)
                {
                  abort();
                }
                struct hxc_caxecraft_app_HudFeedbackView hxc_l_tmp_record_field_feedback_owned_load_result_n2326 = hxc_l_tmp_record_field_feedback_owner_n668;
                bool hxc_l_tmp_load_result_n2327 = hxc_l_paused;
                bool hxc_l_tmp_load_result_n2328 = hxc_l_captured;
                int32_t hxc_l_tmp_load_result_n2329 = hxc_l_promptDevice;
                struct hxc_caxecraft_domain_RaycastHit hxc_l_tmp_load_result_n2330 = hxc_l_hit;
                int32_t hxc_l_tmp_load_result_n2331 = hxc_l_selectedMode;
                int32_t hxc_l_tmp_load_result_n2332 = hxc_l_locale;
                struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_field_inventory_owner_n669 = hxc_l_inventory;
                if (hxc_record_87f21908_retain(&hxc_l_tmp_record_field_inventory_owner_n669) != HXC_STATUS_OK)
                {
                  abort();
                }
                struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_field_inventory_owned_load_result_n2334 = hxc_l_tmp_record_field_inventory_owner_n669;
                struct hxc_optional_caxecraft_app_ConversationState hxc_l_tmp_load_result_n2335 = hxc_l_conversation;
                hxc_string hxc_l_tmp_record_field_activeDialogue_owner_n670 = hxc_l_activeDialogue;
                if (hxc_string_retain(hxc_l_tmp_record_field_activeDialogue_owner_n670) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_string hxc_l_tmp_record_field_activeDialogue_owned_load_result_n2337 = hxc_l_tmp_record_field_activeDialogue_owner_n670;
                hxc_string hxc_l_tmp_record_field_conversationSpeaker_owner_n671 = hxc_l_conversationSpeaker;
                if (hxc_string_retain(hxc_l_tmp_record_field_conversationSpeaker_owner_n671) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_string hxc_l_tmp_record_field_conversationSpeaker_owned_load_result_n2339 = hxc_l_tmp_record_field_conversationSpeaker_owner_n671;
                hxc_string hxc_l_tmp_record_field_conversationSpeakerName_owner_n672 = hxc_l_hudView2_hf1a26e0f28fa;
                if (hxc_string_retain(hxc_l_tmp_record_field_conversationSpeakerName_owner_n672) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_string hxc_l_tmp_record_field_conversationSpeakerName_owned_load_result_n2341 = hxc_l_tmp_record_field_conversationSpeakerName_owner_n672;
                hxc_string hxc_l_tmp_record_field_conversationPortraitAsset_owner_n673 = hxc_l_hudView3;
                if (hxc_string_retain(hxc_l_tmp_record_field_conversationPortraitAsset_owner_n673) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_string hxc_l_tmp_record_field_conversationPortraitAsset_owned_load_result_n2343 = hxc_l_tmp_record_field_conversationPortraitAsset_owner_n673;
                int32_t hxc_l_tmp_load_result_n2344 = hxc_l_hudView4;
                enum hxc_caxecraft_app_InteractionPrompt hxc_l_tmp_load_result_n2345 = hxc_l_availableInteractionPrompt;
                enum hxc_caxecraft_app_EnemyAlert hxc_l_tmp_load_result_n2346 = hxc_l_hudView5;
                hxc_string hxc_l_tmp_record_field_levelTitle_owner_n674 = hxc_l_hudView6;
                if (hxc_string_retain(hxc_l_tmp_record_field_levelTitle_owner_n674) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_string hxc_l_tmp_record_field_levelTitle_owned_load_result_n2348 = hxc_l_tmp_record_field_levelTitle_owner_n674;
                hxc_string hxc_l_tmp_record_field_objectiveTitle_owner_n675 = hxc_l_hudView7;
                if (hxc_string_retain(hxc_l_tmp_record_field_objectiveTitle_owner_n675) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_string hxc_l_tmp_record_field_objectiveTitle_owned_load_result_n2350 = hxc_l_tmp_record_field_objectiveTitle_owner_n675;
                hxc_string hxc_l_tmp_record_field_journalTitle_owner_n676 = hxc_l_tmp_managed_flow_owner_n660;
                if (hxc_string_retain(hxc_l_tmp_record_field_journalTitle_owner_n676) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_string hxc_l_tmp_record_field_journalTitle_owned_load_result_n2352 = hxc_l_tmp_record_field_journalTitle_owner_n676;
                hxc_string hxc_l_tmp_record_field_journalBody_owner_n677 = hxc_l_tmp_managed_flow_owner_n666;
                if (hxc_string_retain(hxc_l_tmp_record_field_journalBody_owner_n677) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_string hxc_l_tmp_record_field_journalBody_owned_load_result_n2354 = hxc_l_tmp_record_field_journalBody_owner_n677;
                struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2355 = hxc_l_levelView_h16c29e5b8478;
                hxc_l_gc_roots[718] = (const void *)hxc_l_tmp_load_result_n2355;
                if (hxc_l_tmp_load_result_n2355 == NULL)
                {
                  abort();
                }
                struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2356 = (*hxc_l_tmp_load_result_n2355).hxc_levelPresentation;
                hxc_l_gc_roots[719] = (const void *)hxc_l_tmp_class_field_load_result_n2356;
                hxc_l_gc_roots[720] = (const void *)(struct hxc_caxecraft_app_HudView){ .hxc_activeDialogue = hxc_l_tmp_record_field_activeDialogue_owned_load_result_n2337, .hxc_character = hxc_l_tmp_load_result_n2324, .hxc_conversation = hxc_l_tmp_load_result_n2335, .hxc_conversationPortraitAsset = hxc_l_tmp_record_field_conversationPortraitAsset_owned_load_result_n2343, .hxc_conversationPortraitCell = hxc_l_tmp_load_result_n2344, .hxc_conversationSpeaker = hxc_l_tmp_record_field_conversationSpeaker_owned_load_result_n2339, .hxc_conversationSpeakerName = hxc_l_tmp_record_field_conversationSpeakerName_owned_load_result_n2341, .hxc_debugMetricsVisible = hxc_l_tmp_load_result_n2318, .hxc_enemyAlert = hxc_l_tmp_load_result_n2346, .hxc_feedback = hxc_l_tmp_record_field_feedback_owned_load_result_n2326, .hxc_hit = hxc_l_tmp_load_result_n2330, .hxc_interactionPrompt = hxc_l_tmp_load_result_n2345, .hxc_inventory = hxc_l_tmp_record_field_inventory_owned_load_result_n2334, .hxc_journalBody = hxc_l_tmp_record_field_journalBody_owned_load_result_n2354, .hxc_journalTitle = hxc_l_tmp_record_field_journalTitle_owned_load_result_n2352, .hxc_levelTitle = hxc_l_tmp_record_field_levelTitle_owned_load_result_n2348, .hxc_locale = hxc_l_tmp_load_result_n2332, .hxc_metrics = (struct hxc_caxecraft_app_HudMetricsView){ .hxc_completedTicks = hxc_l_tmp_load_result_n2322, .hxc_drawCalls = hxc_l_tmp_load_result_n2320, .hxc_renderedFrames = hxc_l_tmp_load_result_n2321, .hxc_visibleBlocks = hxc_l_tmp_load_result_n2319 }, .hxc_mode = hxc_l_tmp_load_result_n2331, .hxc_objectiveTitle = hxc_l_tmp_record_field_objectiveTitle_owned_load_result_n2350, .hxc_paused = hxc_l_tmp_load_result_n2327, .hxc_pointerCaptured = hxc_l_tmp_load_result_n2328, .hxc_presentation = hxc_l_tmp_class_field_load_result_n2356, .hxc_promptDevice = hxc_l_tmp_load_result_n2329 }.hxc_presentation;
                hxc_l_hudView_ha6ce9271a6eb = (struct hxc_caxecraft_app_HudView){ .hxc_activeDialogue = hxc_l_tmp_record_field_activeDialogue_owned_load_result_n2337, .hxc_character = hxc_l_tmp_load_result_n2324, .hxc_conversation = hxc_l_tmp_load_result_n2335, .hxc_conversationPortraitAsset = hxc_l_tmp_record_field_conversationPortraitAsset_owned_load_result_n2343, .hxc_conversationPortraitCell = hxc_l_tmp_load_result_n2344, .hxc_conversationSpeaker = hxc_l_tmp_record_field_conversationSpeaker_owned_load_result_n2339, .hxc_conversationSpeakerName = hxc_l_tmp_record_field_conversationSpeakerName_owned_load_result_n2341, .hxc_debugMetricsVisible = hxc_l_tmp_load_result_n2318, .hxc_enemyAlert = hxc_l_tmp_load_result_n2346, .hxc_feedback = hxc_l_tmp_record_field_feedback_owned_load_result_n2326, .hxc_hit = hxc_l_tmp_load_result_n2330, .hxc_interactionPrompt = hxc_l_tmp_load_result_n2345, .hxc_inventory = hxc_l_tmp_record_field_inventory_owned_load_result_n2334, .hxc_journalBody = hxc_l_tmp_record_field_journalBody_owned_load_result_n2354, .hxc_journalTitle = hxc_l_tmp_record_field_journalTitle_owned_load_result_n2352, .hxc_levelTitle = hxc_l_tmp_record_field_levelTitle_owned_load_result_n2348, .hxc_locale = hxc_l_tmp_load_result_n2332, .hxc_metrics = (struct hxc_caxecraft_app_HudMetricsView){ .hxc_completedTicks = hxc_l_tmp_load_result_n2322, .hxc_drawCalls = hxc_l_tmp_load_result_n2320, .hxc_renderedFrames = hxc_l_tmp_load_result_n2321, .hxc_visibleBlocks = hxc_l_tmp_load_result_n2319 }, .hxc_mode = hxc_l_tmp_load_result_n2331, .hxc_objectiveTitle = hxc_l_tmp_record_field_objectiveTitle_owned_load_result_n2350, .hxc_paused = hxc_l_tmp_load_result_n2327, .hxc_pointerCaptured = hxc_l_tmp_load_result_n2328, .hxc_presentation = hxc_l_tmp_class_field_load_result_n2356, .hxc_promptDevice = hxc_l_tmp_load_result_n2329 };
                struct hxc_caxecraft_app_HudView hxc_l_tmp_load_result_n2358 = hxc_l_hudView_ha6ce9271a6eb;
                hxc_l_gc_roots[721] = (const void *)hxc_l_tmp_load_result_n2358.hxc_presentation;
                struct hxc_caxecraft_app_HudResources hxc_l_tmp_load_result_n2359 = hxc_l_hudResources;
                struct hxc_caxecraft_app_RuntimeTextureAtlasCatalog *hxc_l_tmp_load_result_n2360 = hxc_l_runtimeTextures;
                hxc_l_gc_roots[722] = (const void *)hxc_l_tmp_load_result_n2360;
                struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n2361 = hxc_l_contentRegistry;
                hxc_l_gc_roots[723] = (const void *)hxc_l_tmp_load_result_n2361;
                hxc_l_gc_roots[724] = (const void *)hxc_l_uiCatalog;
                hxc_caxecraft_app_CaxecraftApp_drawHud(hxc_l_tmp_load_result_n2358, hxc_l_tmp_load_result_n2359, hxc_l_tmp_load_result_n2360, hxc_l_tmp_load_result_n2361, hxc_l_uiCatalog);
                hxc_record_cc8feae4_destroy(&hxc_l_hudView_ha6ce9271a6eb);
                if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n666) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n660) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_string_release(&hxc_l_hudView7) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n653) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_string_release(&hxc_l_hudView6) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n649) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_string_release(&hxc_l_hudView3) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_string_release(&hxc_l_hudView2_hf1a26e0f28fa) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n643) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_record_2726d081_destroy(&hxc_l_hudView1);
                hxc_optional_6514a383_destroy(&hxc_l_tmp_optional_null_equality_owner_n634);
                if (hxc_string_release(&hxc_l_conversationSpeaker) != HXC_STATUS_OK)
                {
                  abort();
                }
              }
            }
          }
        }
        EndDrawing();
        switch (hxc_l_editorActionForFrame.hxc_tag) {
          case hxc_caxecraft_app_EditorScreenAction_StayInEditor:
            {
              break;
            }
          case hxc_caxecraft_app_EditorScreenAction_ReturnToTitle:
            {
              enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n2365 = hxc_caxecraft_app_AppScreen_closeEditor(hxc_l_screen);
              hxc_l_screen = hxc_l_tmp_call_result_n2365;
              break;
            }
          case hxc_caxecraft_app_EditorScreenAction_StartTestPlay:
            {
              if (hxc_l_editorActionForFrame.hxc_tag != hxc_caxecraft_app_EditorScreenAction_StartTestPlay)
              {
                abort();
              }
              struct hxc_bytes_ref *hxc_l_tmp_enum_payload_project_n2367 = hxc_l_editorActionForFrame.hxc_payload.hxc_StartTestPlay.hxc_canonical;
              hxc_l_canonical = hxc_l_tmp_enum_payload_project_n2367;
              if (hxc_bytes_ref_retain(hxc_l_canonical) != HXC_STATUS_OK)
              {
                abort();
              }
              struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_load_result_n2368 = hxc_l_activeLevel;
              hxc_l_gc_roots[725] = (const void *)hxc_l_tmp_load_result_n2368;
              if (hxc_l_tmp_load_result_n2368 == NULL)
              {
                abort();
              }
              struct hxc_caxecraft_content_ActiveContent *hxc_l_tmp_class_field_load_result_n2369 = (*hxc_l_tmp_load_result_n2368).hxc_content;
              hxc_l_gc_roots[726] = (const void *)hxc_l_tmp_class_field_load_result_n2369;
              if (hxc_l_tmp_class_field_load_result_n2369 == NULL)
              {
                abort();
              }
              struct hxc_caxecraft_content_LoadedContentGeneration *hxc_l_tmp_class_field_load_result_n2370 = (*hxc_l_tmp_class_field_load_result_n2369).hxc_active;
              hxc_l_gc_roots[727] = (const void *)hxc_l_tmp_class_field_load_result_n2370;
              if (hxc_l_tmp_class_field_load_result_n2370 == NULL)
              {
                abort();
              }
              struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_class_field_load_result_n2371 = (*hxc_l_tmp_class_field_load_result_n2370).hxc_ownedSession;
              hxc_l_gc_roots[728] = (const void *)hxc_l_tmp_class_field_load_result_n2371;
              if (hxc_l_tmp_class_field_load_result_n2371 == NULL)
              {
                abort();
              }
              struct hxc_caxecraft_domain_GameView hxc_l_tmp_instance_call_result_n2372 = hxc_caxecraft_domain_GameSession_view(hxc_l_tmp_class_field_load_result_n2371);
              hxc_l_tmp_record_field_localPlayer_receiver_owner_n680 = hxc_l_tmp_instance_call_result_n2372;
              struct hxc_caxecraft_domain_Character hxc_l_ordinaryPlayer = hxc_l_tmp_record_field_localPlayer_receiver_owner_n680.hxc_localPlayer;
              struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n2375 = hxc_l_contentRegistry;
              hxc_l_gc_roots[729] = (const void *)hxc_l_tmp_load_result_n2375;
              if (hxc_l_tmp_load_result_n2375 == NULL)
              {
                abort();
              }
              struct hxc_compiler_interface_dispatch_caxecraft_scenario_ScenarioContentRegistry_value hxc_l_tmp_interface_value_n2376 = (struct hxc_compiler_interface_dispatch_caxecraft_scenario_ScenarioContentRegistry_value){ .object = hxc_l_tmp_load_result_n2375, .table = &hxc_itable_compiler_interface_dispatch_caxecraft_content_RuntimeContentRegistry_itable_layout_caxecraf_hb3f384641e1a61bf };
              hxc_l_gc_roots[730] = (const void *)hxc_l_tmp_interface_value_n2376.object;
              hxc_l_gc_roots[731] = (const void *)hxc_l_contentRegistry;
              struct hxc_compiler_interface_dispatch_caxecraft_content_LevelContentResolver_value hxc_l_tmp_interface_value_n2378 = (struct hxc_compiler_interface_dispatch_caxecraft_content_LevelContentResolver_value){ .object = hxc_l_contentRegistry, .table = &hxc_itable_compiler_interface_dispatch_caxecraft_content_RuntimeContentRegistry_itable_layout_caxecraf_h82ca4f24ca7a7b5a };
              hxc_l_gc_roots[732] = (const void *)hxc_l_tmp_interface_value_n2378.object;
              struct hxc_caxecraft_content_ContentGenerationSequence *hxc_l_tmp_load_result_n2379 = hxc_l_generationSequence;
              hxc_l_gc_roots[733] = (const void *)hxc_l_tmp_load_result_n2379;
              struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_managed_class_result_n2380 = NULL;
              if (hxc_gc_allocate(&hxc_program_gc, &hxc_caxecraft_app_EditorTestPlayRuntime_descriptor, (void **)&hxc_l_tmp_managed_class_result_n2380) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_l_gc_roots[734] = (const void *)hxc_l_tmp_managed_class_result_n2380;
              hxc_compiler_constructor_caxecraft_app_EditorTestPlayRuntime(hxc_l_tmp_managed_class_result_n2380, hxc_l_tmp_interface_value_n2376, hxc_l_tmp_interface_value_n2378, hxc_l_tmp_load_result_n2379);
              hxc_l_gc_roots[735] = (const void *)hxc_l_tmp_managed_class_result_n2380;
              struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_proposedRuntime = hxc_l_tmp_managed_class_result_n2380;
              struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_load_result_n2381 = hxc_l_proposedRuntime;
              hxc_l_gc_roots[736] = (const void *)hxc_l_tmp_load_result_n2381;
              if (hxc_l_tmp_load_result_n2381 == NULL)
              {
                abort();
              }
              struct hxc_bytes_ref *hxc_l_tmp_record_field_canonical_owner_n682 = hxc_l_canonical;
              if (hxc_bytes_ref_retain(hxc_l_tmp_record_field_canonical_owner_n682) != HXC_STATUS_OK)
              {
                abort();
              }
              struct hxc_bytes_ref *hxc_l_tmp_record_field_canonical_owned_load_result_n2383 = hxc_l_tmp_record_field_canonical_owner_n682;
              int32_t hxc_l_tmp_record_field_load_result_n2384 = hxc_l_ordinaryPlayer.hxc_id;
              int32_t hxc_l_tmp_record_field_load_result_n2385 = hxc_l_ordinaryPlayer.hxc_vitals.hxc_health;
              struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n2386 = hxc_l_contentRegistry;
              hxc_l_gc_roots[737] = (const void *)hxc_l_tmp_load_result_n2386;
              if (hxc_l_tmp_load_result_n2386 == NULL)
              {
                abort();
              }
              struct hxc_caxecraft_domain_AquaticProfile hxc_l_tmp_instance_call_result_n2387 = hxc_caxecraft_content_RuntimeContentRegistry_defaultAquaticProfile(hxc_l_tmp_load_result_n2386);
              hxc_l_tmp_instance_call_argument_0_owner_n683 = (struct hxc_caxecraft_app_EditorTestPlayRequest){ .hxc_canonical = hxc_l_tmp_record_field_canonical_owned_load_result_n2383, .hxc_playerOptions = (struct hxc_caxecraft_content_LevelPlayerOptions){ .hxc_aquaticProfile = hxc_l_tmp_instance_call_result_n2387, .hxc_entityId = hxc_l_tmp_record_field_load_result_n2384, .hxc_initialHealth = hxc_l_tmp_record_field_load_result_n2385 } };
              struct hxc_caxecraft_app_EditorTestPlayStartResult hxc_l_tmp_instance_call_result_n2391 = hxc_caxecraft_app_EditorTestPlayRuntime_start(hxc_l_tmp_load_result_n2381, hxc_l_tmp_instance_call_argument_0_owner_n683);
              hxc_l_tmp_enum_switch_subject_owner_n684 = hxc_l_tmp_instance_call_result_n2391;
              switch (hxc_l_tmp_enum_switch_subject_owner_n684.hxc_tag) {
                case hxc_caxecraft_app_EditorTestPlayStartResult_EditorTestPlayStarted:
                  {
                    struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_load_result_n2393 = hxc_l_proposedRuntime;
                    hxc_l_gc_roots[738] = (const void *)hxc_l_tmp_load_result_n2393;
                    if (hxc_l_tmp_load_result_n2393 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_class_field_load_result_n2394 = (*hxc_l_tmp_load_result_n2393).hxc_active;
                    hxc_l_gc_roots[739] = (const void *)hxc_l_tmp_class_field_load_result_n2394;
                    struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_testOwner = hxc_l_tmp_class_field_load_result_n2394;
                    hxc_l_gc_roots[740] = (const void *)hxc_l_testOwner;
                    hxc_l_gc_roots[741] = (const void *)NULL;
                    if (hxc_l_testOwner == NULL)
                    {
                      struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n2396 = hxc_l_editorScreen;
                      hxc_l_gc_roots[744] = (const void *)hxc_l_tmp_load_result_n2396;
                      if (hxc_l_tmp_load_result_n2396 == NULL)
                      {
                        abort();
                      }
                      hxc_l_tmp_instance_call_argument_1_owner_n686 = (struct hxc_optional_caxecraft_scenario_FlowFailure){ .hxc_has_value = false };
                      hxc_caxecraft_app_CaxecraftEditorScreen_finishTestPlay(hxc_l_tmp_load_result_n2396, false, hxc_l_tmp_instance_call_argument_1_owner_n686);
                      hxc_optional_6514a383_destroy(&hxc_l_tmp_instance_call_argument_1_owner_n686);
                    }
                    else
                    {
                      struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_load_result_n2398 = hxc_l_testOwner;
                      hxc_l_gc_roots[745] = (const void *)hxc_l_tmp_load_result_n2398;
                      if (hxc_l_tmp_load_result_n2398 == NULL)
                      {
                        abort();
                      }
                      struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_class_field_load_result_n2399 = (*hxc_l_tmp_load_result_n2398).hxc_activeView;
                      hxc_l_gc_roots[746] = (const void *)hxc_l_tmp_class_field_load_result_n2399;
                      struct hxc_caxecraft_app_PlayableLevelView *hxc_l_testLevel_hb08948e2f7cb = hxc_l_tmp_class_field_load_result_n2399;
                      hxc_l_gc_roots[747] = (const void *)hxc_l_testOwner;
                      struct hxc_caxecraft_content_ActiveContent *hxc_l_tmp_class_field_load_result_n2401 = (*hxc_l_testOwner).hxc_content;
                      hxc_l_gc_roots[748] = (const void *)hxc_l_tmp_class_field_load_result_n2401;
                      if (hxc_l_tmp_class_field_load_result_n2401 == NULL)
                      {
                        abort();
                      }
                      struct hxc_caxecraft_content_LoadedContentGeneration *hxc_l_tmp_class_field_load_result_n2402 = (*hxc_l_tmp_class_field_load_result_n2401).hxc_active;
                      hxc_l_gc_roots[749] = (const void *)hxc_l_tmp_class_field_load_result_n2402;
                      if (hxc_l_tmp_class_field_load_result_n2402 == NULL)
                      {
                        abort();
                      }
                      struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_class_field_load_result_n2403 = (*hxc_l_tmp_class_field_load_result_n2402).hxc_ownedSession;
                      hxc_l_gc_roots[750] = (const void *)hxc_l_tmp_class_field_load_result_n2403;
                      struct hxc_caxecraft_domain_GameSession *hxc_l_testSession = hxc_l_tmp_class_field_load_result_n2403;
                      struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n2404 = hxc_l_testSession;
                      hxc_l_gc_roots[751] = (const void *)hxc_l_tmp_load_result_n2404;
                      if (hxc_l_tmp_load_result_n2404 == NULL)
                      {
                        abort();
                      }
                      struct hxc_caxecraft_domain_GameView hxc_l_tmp_instance_call_result_n2405 = hxc_caxecraft_domain_GameSession_view(hxc_l_tmp_load_result_n2404);
                      hxc_l_testView = hxc_l_tmp_instance_call_result_n2405;
                      hxc_l_gc_roots[752] = (const void *)hxc_l_testSession;
                      struct hxc_array_ref *hxc_l_tmp_instance_call_result_n2407 = hxc_caxecraft_domain_GameSession_actorControllerStateSnapshots(hxc_l_testSession);
                      hxc_l_testPhases = hxc_l_tmp_instance_call_result_n2407;
                      struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n2408 = hxc_l_testSession;
                      hxc_l_gc_roots[753] = (const void *)hxc_l_tmp_load_result_n2408;
                      struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2409 = hxc_l_testLevel_hb08948e2f7cb;
                      hxc_l_gc_roots[754] = (const void *)hxc_l_tmp_load_result_n2409;
                      struct hxc_array_ref *hxc_l_tmp_call_result_n2411 = hxc_caxecraft_app_EnemyRoster_observeEnemies(hxc_l_tmp_load_result_n2408, hxc_l_tmp_load_result_n2409, hxc_l_testPhases);
                      hxc_l_testEnemies = hxc_l_tmp_call_result_n2411;
                      bool hxc_l_tmp_record_field_load_result_n2412 = hxc_l_testView.hxc_valid;
                      bool hxc_l_tmp_short_circuit_result_n692 = !hxc_l_tmp_record_field_load_result_n2412;
                      if (!!hxc_l_tmp_record_field_load_result_n2412)
                      {
                        bool hxc_l_tmp_array_reference_equality_result_n693 = hxc_l_testEnemies == NULL;
                        hxc_l_tmp_short_circuit_result_n692 = hxc_l_tmp_array_reference_equality_result_n693;
                      }
                      bool hxc_l_tmp_short_circuit_load_result_n2415 = hxc_l_tmp_short_circuit_result_n692;
                      bool hxc_l_tmp_short_circuit_result_n694 = hxc_l_tmp_short_circuit_load_result_n2415;
                      if (!hxc_l_tmp_short_circuit_load_result_n2415)
                      {
                        struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n2416 = hxc_l_testSession;
                        hxc_l_gc_roots[755] = (const void *)hxc_l_tmp_load_result_n2416;
                        struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2417 = hxc_l_testLevel_hb08948e2f7cb;
                        hxc_l_gc_roots[756] = (const void *)hxc_l_tmp_load_result_n2417;
                        bool hxc_l_tmp_call_result_n2419 = hxc_caxecraft_app_CaxecraftApp_dialogueActorsAreValid(hxc_l_tmp_load_result_n2416, hxc_l_tmp_load_result_n2417, hxc_l_testPhases);
                        hxc_l_tmp_short_circuit_result_n694 = !hxc_l_tmp_call_result_n2419;
                      }
                      if (hxc_l_tmp_short_circuit_result_n694)
                      {
                        struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_load_result_n2421 = hxc_l_proposedRuntime;
                        hxc_l_gc_roots[757] = (const void *)hxc_l_tmp_load_result_n2421;
                        if (hxc_l_tmp_load_result_n2421 == NULL)
                        {
                          abort();
                        }
                        hxc_caxecraft_app_EditorTestPlayRuntime_stop(hxc_l_tmp_load_result_n2421);
                        struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n2422 = hxc_l_editorScreen;
                        hxc_l_gc_roots[758] = (const void *)hxc_l_tmp_load_result_n2422;
                        if (hxc_l_tmp_load_result_n2422 == NULL)
                        {
                          abort();
                        }
                        hxc_l_tmp_instance_call_argument_1_owner_n695 = (struct hxc_optional_caxecraft_scenario_FlowFailure){ .hxc_has_value = false };
                        hxc_caxecraft_app_CaxecraftEditorScreen_finishTestPlay(hxc_l_tmp_load_result_n2422, false, hxc_l_tmp_instance_call_argument_1_owner_n695);
                        hxc_optional_6514a383_destroy(&hxc_l_tmp_instance_call_argument_1_owner_n695);
                      }
                      else
                      {
                        struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n2424 = hxc_l_editorScreen;
                        hxc_l_gc_roots[759] = (const void *)hxc_l_tmp_load_result_n2424;
                        if (hxc_l_tmp_load_result_n2424 == NULL)
                        {
                          abort();
                        }
                        bool hxc_l_tmp_instance_call_result_n2425 = hxc_caxecraft_app_CaxecraftEditorScreen_beginTestPlay(hxc_l_tmp_load_result_n2424);
                        if (!hxc_l_tmp_instance_call_result_n2425)
                        {
                          struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_load_result_n2426 = hxc_l_proposedRuntime;
                          hxc_l_gc_roots[760] = (const void *)hxc_l_tmp_load_result_n2426;
                          if (hxc_l_tmp_load_result_n2426 == NULL)
                          {
                            abort();
                          }
                          hxc_caxecraft_app_EditorTestPlayRuntime_stop(hxc_l_tmp_load_result_n2426);
                          struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n2427 = hxc_l_editorScreen;
                          hxc_l_gc_roots[761] = (const void *)hxc_l_tmp_load_result_n2427;
                          if (hxc_l_tmp_load_result_n2427 == NULL)
                          {
                            abort();
                          }
                          hxc_l_tmp_instance_call_argument_1_owner_n696 = (struct hxc_optional_caxecraft_scenario_FlowFailure){ .hxc_has_value = false };
                          hxc_caxecraft_app_CaxecraftEditorScreen_finishTestPlay(hxc_l_tmp_load_result_n2427, false, hxc_l_tmp_instance_call_argument_1_owner_n696);
                          hxc_optional_6514a383_destroy(&hxc_l_tmp_instance_call_argument_1_owner_n696);
                        }
                        else
                        {
                          struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_field_inventory_owner_n698 = hxc_l_inventory;
                          if (hxc_record_87f21908_retain(&hxc_l_tmp_record_field_inventory_owner_n698) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_field_inventory_owned_load_result_n2430 = hxc_l_tmp_record_field_inventory_owner_n698;
                          struct hxc_optional_caxecraft_app_ConversationState hxc_l_tmp_load_result_n2431 = hxc_l_conversation;
                          hxc_string hxc_l_tmp_record_field_activeDialogue_owner_n699 = hxc_l_activeDialogue;
                          if (hxc_string_retain(hxc_l_tmp_record_field_activeDialogue_owner_n699) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_record_field_activeDialogue_owned_load_result_n2433 = hxc_l_tmp_record_field_activeDialogue_owner_n699;
                          hxc_string hxc_l_tmp_record_field_latestJournalId_owner_n700 = hxc_l_latestJournalId;
                          if (hxc_string_retain(hxc_l_tmp_record_field_latestJournalId_owner_n700) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_record_field_latestJournalId_owned_load_result_n2435 = hxc_l_tmp_record_field_latestJournalId_owner_n700;
                          hxc_string hxc_l_tmp_record_field_currentObjectiveId_owner_n701 = hxc_l_currentObjectiveId;
                          if (hxc_string_retain(hxc_l_tmp_record_field_currentObjectiveId_owner_n701) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_record_field_currentObjectiveId_owned_load_result_n2437 = hxc_l_tmp_record_field_currentObjectiveId_owner_n701;
                          enum hxc_caxecraft_app_InteractionPrompt hxc_l_tmp_load_result_n2438 = hxc_l_availableInteractionPrompt;
                          struct hxc_array_ref *hxc_l_tmp_record_field_enemies_owner_n702 = hxc_l_enemies;
                          if (hxc_array_ref_retain(hxc_l_tmp_record_field_enemies_owner_n702) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          struct hxc_array_ref *hxc_l_tmp_record_field_enemies_owned_load_result_n2440 = hxc_l_tmp_record_field_enemies_owner_n702;
                          struct hxc_caxecraft_gameplay_SwordCombatState hxc_l_tmp_load_result_n2441 = hxc_l_swordCombat;
                          struct hxc_array_ref *hxc_l_tmp_record_field_itemDrops_owner_n703 = hxc_l_itemDrops;
                          if (hxc_array_ref_retain(hxc_l_tmp_record_field_itemDrops_owner_n703) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          struct hxc_array_ref *hxc_l_tmp_record_field_itemDrops_owned_load_result_n2443 = hxc_l_tmp_record_field_itemDrops_owner_n703;
                          double hxc_l_tmp_load_result_n2444 = hxc_l_cameraWaterBlend;
                          enum hxc_caxecraft_domain_PlayerCameraMode hxc_l_tmp_load_result_n2445 = hxc_l_cameraMode;
                          double hxc_l_tmp_load_result_n2446 = hxc_l_lookX;
                          double hxc_l_tmp_load_result_n2447 = hxc_l_lookY;
                          double hxc_l_tmp_load_result_n2448 = hxc_l_lookZ;
                          double hxc_l_tmp_load_result_n2449 = hxc_l_accumulator;
                          struct hxc_caxecraft_app_MotionHistory hxc_l_tmp_load_result_n2450 = hxc_l_motionHistory;
                          bool hxc_l_tmp_load_result_n2451 = hxc_l_jumpQueued;
                          bool hxc_l_tmp_load_result_n2452 = hxc_l_swordQueued;
                          int32_t hxc_l_tmp_load_result_n2453 = hxc_l_placementBlockedFrames;
                          int32_t hxc_l_tmp_load_result_n2454 = hxc_l_strikeHitFrames;
                          int32_t hxc_l_tmp_load_result_n2455 = hxc_l_enemyDefeatedFrames;
                          int32_t hxc_l_tmp_load_result_n2456 = hxc_l_enemyAttackFrames;
                          int32_t hxc_l_tmp_load_result_n2457 = hxc_l_pickupFrames;
                          int32_t hxc_l_tmp_load_result_n2458 = hxc_l_pickupAmount;
                          int32_t hxc_l_tmp_load_result_n2459 = hxc_l_inventoryFullFrames;
                          int32_t hxc_l_tmp_load_result_n2460 = hxc_l_inventoryFullReason;
                          int32_t hxc_l_tmp_load_result_n2461 = hxc_l_recoveryFeedback;
                          int32_t hxc_l_tmp_load_result_n2462 = hxc_l_recoveryFeedbackFrames;
                          int32_t hxc_l_tmp_load_result_n2463 = hxc_l_aquaticEquipmentFrames;
                          struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n2464 = hxc_l_campaignLevel;
                          hxc_l_gc_roots[762] = (const void *)hxc_l_tmp_load_result_n2464;
                          struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n2465 = hxc_l_pendingCampaignLevel;
                          hxc_l_gc_roots[763] = (const void *)hxc_l_tmp_load_result_n2465;
                          struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_tmp_load_result_n2466 = hxc_l_pendingCampaignPortal;
                          hxc_l_gc_roots[764] = (const void *)hxc_l_tmp_load_result_n2466;
                          hxc_string hxc_l_tmp_record_field_pendingCampaignLabel_owner_n704 = hxc_l_pendingCampaignLabel;
                          if (hxc_string_retain(hxc_l_tmp_record_field_pendingCampaignLabel_owner_n704) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_record_field_pendingCampaignLabel_owned_load_result_n2468 = hxc_l_tmp_record_field_pendingCampaignLabel_owner_n704;
                          bool hxc_l_tmp_load_result_n2469 = hxc_l_loadingFramePresented;
                          hxc_string hxc_l_tmp_record_field_levelLabel_owner_n705 = hxc_l_levelLabel;
                          if (hxc_string_retain(hxc_l_tmp_record_field_levelLabel_owner_n705) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_record_field_levelLabel_owned_load_result_n2471 = hxc_l_tmp_record_field_levelLabel_owner_n705;
                          int32_t hxc_l_tmp_load_result_n2472 = hxc_l_selectedCampaignLevelIndex;
                          hxc_l_gc_roots[765] = (const void *)hxc_l_preparedPortal;
                          hxc_l_gc_roots[766] = (const void *)(struct hxc_caxecraft_app_CaxecraftApp_EditorTestPlayShellSnapshot){ .hxc_accumulator = hxc_l_tmp_load_result_n2449, .hxc_activeDialogue = hxc_l_tmp_record_field_activeDialogue_owned_load_result_n2433, .hxc_aquaticEquipmentFrames = hxc_l_tmp_load_result_n2463, .hxc_availableInteractionPrompt = hxc_l_tmp_load_result_n2438, .hxc_cameraMode = hxc_l_tmp_load_result_n2445, .hxc_cameraWaterBlend = hxc_l_tmp_load_result_n2444, .hxc_campaignLevel = hxc_l_tmp_load_result_n2464, .hxc_conversation = hxc_l_tmp_load_result_n2431, .hxc_currentObjectiveId = hxc_l_tmp_record_field_currentObjectiveId_owned_load_result_n2437, .hxc_enemies = hxc_l_tmp_record_field_enemies_owned_load_result_n2440, .hxc_enemyAttackFrames = hxc_l_tmp_load_result_n2456, .hxc_enemyDefeatedFrames = hxc_l_tmp_load_result_n2455, .hxc_inventory = hxc_l_tmp_record_field_inventory_owned_load_result_n2430, .hxc_inventoryFullFrames = hxc_l_tmp_load_result_n2459, .hxc_inventoryFullReason = hxc_l_tmp_load_result_n2460, .hxc_itemDrops = hxc_l_tmp_record_field_itemDrops_owned_load_result_n2443, .hxc_jumpQueued = hxc_l_tmp_load_result_n2451, .hxc_latestJournalId = hxc_l_tmp_record_field_latestJournalId_owned_load_result_n2435, .hxc_levelLabel = hxc_l_tmp_record_field_levelLabel_owned_load_result_n2471, .hxc_loadingFramePresented = hxc_l_tmp_load_result_n2469, .hxc_lookX = hxc_l_tmp_load_result_n2446, .hxc_lookY = hxc_l_tmp_load_result_n2447, .hxc_lookZ = hxc_l_tmp_load_result_n2448, .hxc_motionHistory = hxc_l_tmp_load_result_n2450, .hxc_pendingCampaignLabel = hxc_l_tmp_record_field_pendingCampaignLabel_owned_load_result_n2468, .hxc_pendingCampaignLevel = hxc_l_tmp_load_result_n2465, .hxc_pendingCampaignPortal = hxc_l_tmp_load_result_n2466, .hxc_pickupAmount = hxc_l_tmp_load_result_n2458, .hxc_pickupFrames = hxc_l_tmp_load_result_n2457, .hxc_placementBlockedFrames = hxc_l_tmp_load_result_n2453, .hxc_preparedPortal = hxc_l_preparedPortal, .hxc_recoveryFeedback = hxc_l_tmp_load_result_n2461, .hxc_recoveryFeedbackFrames = hxc_l_tmp_load_result_n2462, .hxc_selectedCampaignLevelIndex = hxc_l_tmp_load_result_n2472, .hxc_strikeHitFrames = hxc_l_tmp_load_result_n2454, .hxc_swordCombat = hxc_l_tmp_load_result_n2441, .hxc_swordQueued = hxc_l_tmp_load_result_n2452 }.hxc_campaignLevel;
                          hxc_l_gc_roots[767] = (const void *)(struct hxc_caxecraft_app_CaxecraftApp_EditorTestPlayShellSnapshot){ .hxc_accumulator = hxc_l_tmp_load_result_n2449, .hxc_activeDialogue = hxc_l_tmp_record_field_activeDialogue_owned_load_result_n2433, .hxc_aquaticEquipmentFrames = hxc_l_tmp_load_result_n2463, .hxc_availableInteractionPrompt = hxc_l_tmp_load_result_n2438, .hxc_cameraMode = hxc_l_tmp_load_result_n2445, .hxc_cameraWaterBlend = hxc_l_tmp_load_result_n2444, .hxc_campaignLevel = hxc_l_tmp_load_result_n2464, .hxc_conversation = hxc_l_tmp_load_result_n2431, .hxc_currentObjectiveId = hxc_l_tmp_record_field_currentObjectiveId_owned_load_result_n2437, .hxc_enemies = hxc_l_tmp_record_field_enemies_owned_load_result_n2440, .hxc_enemyAttackFrames = hxc_l_tmp_load_result_n2456, .hxc_enemyDefeatedFrames = hxc_l_tmp_load_result_n2455, .hxc_inventory = hxc_l_tmp_record_field_inventory_owned_load_result_n2430, .hxc_inventoryFullFrames = hxc_l_tmp_load_result_n2459, .hxc_inventoryFullReason = hxc_l_tmp_load_result_n2460, .hxc_itemDrops = hxc_l_tmp_record_field_itemDrops_owned_load_result_n2443, .hxc_jumpQueued = hxc_l_tmp_load_result_n2451, .hxc_latestJournalId = hxc_l_tmp_record_field_latestJournalId_owned_load_result_n2435, .hxc_levelLabel = hxc_l_tmp_record_field_levelLabel_owned_load_result_n2471, .hxc_loadingFramePresented = hxc_l_tmp_load_result_n2469, .hxc_lookX = hxc_l_tmp_load_result_n2446, .hxc_lookY = hxc_l_tmp_load_result_n2447, .hxc_lookZ = hxc_l_tmp_load_result_n2448, .hxc_motionHistory = hxc_l_tmp_load_result_n2450, .hxc_pendingCampaignLabel = hxc_l_tmp_record_field_pendingCampaignLabel_owned_load_result_n2468, .hxc_pendingCampaignLevel = hxc_l_tmp_load_result_n2465, .hxc_pendingCampaignPortal = hxc_l_tmp_load_result_n2466, .hxc_pickupAmount = hxc_l_tmp_load_result_n2458, .hxc_pickupFrames = hxc_l_tmp_load_result_n2457, .hxc_placementBlockedFrames = hxc_l_tmp_load_result_n2453, .hxc_preparedPortal = hxc_l_preparedPortal, .hxc_recoveryFeedback = hxc_l_tmp_load_result_n2461, .hxc_recoveryFeedbackFrames = hxc_l_tmp_load_result_n2462, .hxc_selectedCampaignLevelIndex = hxc_l_tmp_load_result_n2472, .hxc_strikeHitFrames = hxc_l_tmp_load_result_n2454, .hxc_swordCombat = hxc_l_tmp_load_result_n2441, .hxc_swordQueued = hxc_l_tmp_load_result_n2452 }.hxc_pendingCampaignLevel;
                          hxc_l_gc_roots[768] = (const void *)(struct hxc_caxecraft_app_CaxecraftApp_EditorTestPlayShellSnapshot){ .hxc_accumulator = hxc_l_tmp_load_result_n2449, .hxc_activeDialogue = hxc_l_tmp_record_field_activeDialogue_owned_load_result_n2433, .hxc_aquaticEquipmentFrames = hxc_l_tmp_load_result_n2463, .hxc_availableInteractionPrompt = hxc_l_tmp_load_result_n2438, .hxc_cameraMode = hxc_l_tmp_load_result_n2445, .hxc_cameraWaterBlend = hxc_l_tmp_load_result_n2444, .hxc_campaignLevel = hxc_l_tmp_load_result_n2464, .hxc_conversation = hxc_l_tmp_load_result_n2431, .hxc_currentObjectiveId = hxc_l_tmp_record_field_currentObjectiveId_owned_load_result_n2437, .hxc_enemies = hxc_l_tmp_record_field_enemies_owned_load_result_n2440, .hxc_enemyAttackFrames = hxc_l_tmp_load_result_n2456, .hxc_enemyDefeatedFrames = hxc_l_tmp_load_result_n2455, .hxc_inventory = hxc_l_tmp_record_field_inventory_owned_load_result_n2430, .hxc_inventoryFullFrames = hxc_l_tmp_load_result_n2459, .hxc_inventoryFullReason = hxc_l_tmp_load_result_n2460, .hxc_itemDrops = hxc_l_tmp_record_field_itemDrops_owned_load_result_n2443, .hxc_jumpQueued = hxc_l_tmp_load_result_n2451, .hxc_latestJournalId = hxc_l_tmp_record_field_latestJournalId_owned_load_result_n2435, .hxc_levelLabel = hxc_l_tmp_record_field_levelLabel_owned_load_result_n2471, .hxc_loadingFramePresented = hxc_l_tmp_load_result_n2469, .hxc_lookX = hxc_l_tmp_load_result_n2446, .hxc_lookY = hxc_l_tmp_load_result_n2447, .hxc_lookZ = hxc_l_tmp_load_result_n2448, .hxc_motionHistory = hxc_l_tmp_load_result_n2450, .hxc_pendingCampaignLabel = hxc_l_tmp_record_field_pendingCampaignLabel_owned_load_result_n2468, .hxc_pendingCampaignLevel = hxc_l_tmp_load_result_n2465, .hxc_pendingCampaignPortal = hxc_l_tmp_load_result_n2466, .hxc_pickupAmount = hxc_l_tmp_load_result_n2458, .hxc_pickupFrames = hxc_l_tmp_load_result_n2457, .hxc_placementBlockedFrames = hxc_l_tmp_load_result_n2453, .hxc_preparedPortal = hxc_l_preparedPortal, .hxc_recoveryFeedback = hxc_l_tmp_load_result_n2461, .hxc_recoveryFeedbackFrames = hxc_l_tmp_load_result_n2462, .hxc_selectedCampaignLevelIndex = hxc_l_tmp_load_result_n2472, .hxc_strikeHitFrames = hxc_l_tmp_load_result_n2454, .hxc_swordCombat = hxc_l_tmp_load_result_n2441, .hxc_swordQueued = hxc_l_tmp_load_result_n2452 }.hxc_pendingCampaignPortal;
                          hxc_l_gc_roots[769] = (const void *)(struct hxc_caxecraft_app_CaxecraftApp_EditorTestPlayShellSnapshot){ .hxc_accumulator = hxc_l_tmp_load_result_n2449, .hxc_activeDialogue = hxc_l_tmp_record_field_activeDialogue_owned_load_result_n2433, .hxc_aquaticEquipmentFrames = hxc_l_tmp_load_result_n2463, .hxc_availableInteractionPrompt = hxc_l_tmp_load_result_n2438, .hxc_cameraMode = hxc_l_tmp_load_result_n2445, .hxc_cameraWaterBlend = hxc_l_tmp_load_result_n2444, .hxc_campaignLevel = hxc_l_tmp_load_result_n2464, .hxc_conversation = hxc_l_tmp_load_result_n2431, .hxc_currentObjectiveId = hxc_l_tmp_record_field_currentObjectiveId_owned_load_result_n2437, .hxc_enemies = hxc_l_tmp_record_field_enemies_owned_load_result_n2440, .hxc_enemyAttackFrames = hxc_l_tmp_load_result_n2456, .hxc_enemyDefeatedFrames = hxc_l_tmp_load_result_n2455, .hxc_inventory = hxc_l_tmp_record_field_inventory_owned_load_result_n2430, .hxc_inventoryFullFrames = hxc_l_tmp_load_result_n2459, .hxc_inventoryFullReason = hxc_l_tmp_load_result_n2460, .hxc_itemDrops = hxc_l_tmp_record_field_itemDrops_owned_load_result_n2443, .hxc_jumpQueued = hxc_l_tmp_load_result_n2451, .hxc_latestJournalId = hxc_l_tmp_record_field_latestJournalId_owned_load_result_n2435, .hxc_levelLabel = hxc_l_tmp_record_field_levelLabel_owned_load_result_n2471, .hxc_loadingFramePresented = hxc_l_tmp_load_result_n2469, .hxc_lookX = hxc_l_tmp_load_result_n2446, .hxc_lookY = hxc_l_tmp_load_result_n2447, .hxc_lookZ = hxc_l_tmp_load_result_n2448, .hxc_motionHistory = hxc_l_tmp_load_result_n2450, .hxc_pendingCampaignLabel = hxc_l_tmp_record_field_pendingCampaignLabel_owned_load_result_n2468, .hxc_pendingCampaignLevel = hxc_l_tmp_load_result_n2465, .hxc_pendingCampaignPortal = hxc_l_tmp_load_result_n2466, .hxc_pickupAmount = hxc_l_tmp_load_result_n2458, .hxc_pickupFrames = hxc_l_tmp_load_result_n2457, .hxc_placementBlockedFrames = hxc_l_tmp_load_result_n2453, .hxc_preparedPortal = hxc_l_preparedPortal, .hxc_recoveryFeedback = hxc_l_tmp_load_result_n2461, .hxc_recoveryFeedbackFrames = hxc_l_tmp_load_result_n2462, .hxc_selectedCampaignLevelIndex = hxc_l_tmp_load_result_n2472, .hxc_strikeHitFrames = hxc_l_tmp_load_result_n2454, .hxc_swordCombat = hxc_l_tmp_load_result_n2441, .hxc_swordQueued = hxc_l_tmp_load_result_n2452 }.hxc_preparedPortal;
                          hxc_l_snapshot = (struct hxc_caxecraft_app_CaxecraftApp_EditorTestPlayShellSnapshot){ .hxc_accumulator = hxc_l_tmp_load_result_n2449, .hxc_activeDialogue = hxc_l_tmp_record_field_activeDialogue_owned_load_result_n2433, .hxc_aquaticEquipmentFrames = hxc_l_tmp_load_result_n2463, .hxc_availableInteractionPrompt = hxc_l_tmp_load_result_n2438, .hxc_cameraMode = hxc_l_tmp_load_result_n2445, .hxc_cameraWaterBlend = hxc_l_tmp_load_result_n2444, .hxc_campaignLevel = hxc_l_tmp_load_result_n2464, .hxc_conversation = hxc_l_tmp_load_result_n2431, .hxc_currentObjectiveId = hxc_l_tmp_record_field_currentObjectiveId_owned_load_result_n2437, .hxc_enemies = hxc_l_tmp_record_field_enemies_owned_load_result_n2440, .hxc_enemyAttackFrames = hxc_l_tmp_load_result_n2456, .hxc_enemyDefeatedFrames = hxc_l_tmp_load_result_n2455, .hxc_inventory = hxc_l_tmp_record_field_inventory_owned_load_result_n2430, .hxc_inventoryFullFrames = hxc_l_tmp_load_result_n2459, .hxc_inventoryFullReason = hxc_l_tmp_load_result_n2460, .hxc_itemDrops = hxc_l_tmp_record_field_itemDrops_owned_load_result_n2443, .hxc_jumpQueued = hxc_l_tmp_load_result_n2451, .hxc_latestJournalId = hxc_l_tmp_record_field_latestJournalId_owned_load_result_n2435, .hxc_levelLabel = hxc_l_tmp_record_field_levelLabel_owned_load_result_n2471, .hxc_loadingFramePresented = hxc_l_tmp_load_result_n2469, .hxc_lookX = hxc_l_tmp_load_result_n2446, .hxc_lookY = hxc_l_tmp_load_result_n2447, .hxc_lookZ = hxc_l_tmp_load_result_n2448, .hxc_motionHistory = hxc_l_tmp_load_result_n2450, .hxc_pendingCampaignLabel = hxc_l_tmp_record_field_pendingCampaignLabel_owned_load_result_n2468, .hxc_pendingCampaignLevel = hxc_l_tmp_load_result_n2465, .hxc_pendingCampaignPortal = hxc_l_tmp_load_result_n2466, .hxc_pickupAmount = hxc_l_tmp_load_result_n2458, .hxc_pickupFrames = hxc_l_tmp_load_result_n2457, .hxc_placementBlockedFrames = hxc_l_tmp_load_result_n2453, .hxc_preparedPortal = hxc_l_preparedPortal, .hxc_recoveryFeedback = hxc_l_tmp_load_result_n2461, .hxc_recoveryFeedbackFrames = hxc_l_tmp_load_result_n2462, .hxc_selectedCampaignLevelIndex = hxc_l_tmp_load_result_n2472, .hxc_strikeHitFrames = hxc_l_tmp_load_result_n2454, .hxc_swordCombat = hxc_l_tmp_load_result_n2441, .hxc_swordQueued = hxc_l_tmp_load_result_n2452 };
                          struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_load_result_n2475 = hxc_l_proposedRuntime;
                          hxc_l_gc_roots[770] = (const void *)hxc_l_tmp_load_result_n2475;
                          hxc_l_gc_roots[771] = (const void *)hxc_l_snapshot.hxc_campaignLevel;
                          hxc_l_gc_roots[772] = (const void *)hxc_l_snapshot.hxc_pendingCampaignLevel;
                          hxc_l_gc_roots[773] = (const void *)hxc_l_snapshot.hxc_pendingCampaignPortal;
                          hxc_l_gc_roots[774] = (const void *)hxc_l_snapshot.hxc_preparedPortal;
                          struct hxc_caxecraft_app_CaxecraftApp_EditorTestPlayShellSnapshot hxc_l_tmp_record_field_snapshot_owner_n706 = hxc_l_snapshot;
                          if (hxc_record_fc6cf068_retain(&hxc_l_tmp_record_field_snapshot_owner_n706) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          struct hxc_caxecraft_app_CaxecraftApp_EditorTestPlayShellSnapshot hxc_l_tmp_record_field_snapshot_owned_load_result_n2477 = hxc_l_tmp_record_field_snapshot_owner_n706;
                          hxc_l_gc_roots[775] = (const void *)hxc_l_tmp_record_field_snapshot_owned_load_result_n2477.hxc_campaignLevel;
                          hxc_l_gc_roots[776] = (const void *)hxc_l_tmp_record_field_snapshot_owned_load_result_n2477.hxc_pendingCampaignLevel;
                          hxc_l_gc_roots[777] = (const void *)hxc_l_tmp_record_field_snapshot_owned_load_result_n2477.hxc_pendingCampaignPortal;
                          hxc_l_gc_roots[778] = (const void *)hxc_l_tmp_record_field_snapshot_owned_load_result_n2477.hxc_preparedPortal;
                          struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_load_result_n2478 = hxc_l_testOwner;
                          hxc_l_gc_roots[779] = (const void *)hxc_l_tmp_load_result_n2478;
                          if (hxc_l_tmp_load_result_n2478 == NULL)
                          {
                            abort();
                          }
                          struct hxc_caxecraft_content_ActiveContent *hxc_l_tmp_class_field_load_result_n2479 = (*hxc_l_tmp_load_result_n2478).hxc_content;
                          hxc_l_gc_roots[780] = (const void *)hxc_l_tmp_class_field_load_result_n2479;
                          if (hxc_l_tmp_class_field_load_result_n2479 == NULL)
                          {
                            abort();
                          }
                          struct hxc_caxecraft_content_LoadedContentGeneration *hxc_l_tmp_class_field_load_result_n2480 = (*hxc_l_tmp_class_field_load_result_n2479).hxc_active;
                          hxc_l_gc_roots[781] = (const void *)hxc_l_tmp_class_field_load_result_n2480;
                          if (hxc_l_tmp_class_field_load_result_n2480 == NULL)
                          {
                            abort();
                          }
                          int32_t hxc_l_tmp_class_field_load_result_n2481 = (*hxc_l_tmp_class_field_load_result_n2480).hxc_generationIdValue;
                          hxc_l_gc_roots[782] = (const void *)(struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2481, .hxc_runtime = hxc_l_tmp_load_result_n2475, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2477 }.hxc_runtime;
                          hxc_l_gc_roots[783] = (const void *)(struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2481, .hxc_runtime = hxc_l_tmp_load_result_n2475, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2477 }.hxc_snapshot.hxc_campaignLevel;
                          hxc_l_gc_roots[784] = (const void *)(struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2481, .hxc_runtime = hxc_l_tmp_load_result_n2475, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2477 }.hxc_snapshot.hxc_pendingCampaignLevel;
                          hxc_l_gc_roots[785] = (const void *)(struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2481, .hxc_runtime = hxc_l_tmp_load_result_n2475, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2477 }.hxc_snapshot.hxc_pendingCampaignPortal;
                          hxc_l_gc_roots[786] = (const void *)(struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2481, .hxc_runtime = hxc_l_tmp_load_result_n2475, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2477 }.hxc_snapshot.hxc_preparedPortal;
                          hxc_l_gc_roots[787] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = true, .hxc_value = (struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2481, .hxc_runtime = hxc_l_tmp_load_result_n2475, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2477 } }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = true, .hxc_value = (struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2481, .hxc_runtime = hxc_l_tmp_load_result_n2475, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2477 } }.hxc_value.hxc_runtime : NULL;
                          hxc_l_gc_roots[788] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = true, .hxc_value = (struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2481, .hxc_runtime = hxc_l_tmp_load_result_n2475, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2477 } }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = true, .hxc_value = (struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2481, .hxc_runtime = hxc_l_tmp_load_result_n2475, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2477 } }.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
                          hxc_l_gc_roots[789] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = true, .hxc_value = (struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2481, .hxc_runtime = hxc_l_tmp_load_result_n2475, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2477 } }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = true, .hxc_value = (struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2481, .hxc_runtime = hxc_l_tmp_load_result_n2475, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2477 } }.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
                          hxc_l_gc_roots[790] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = true, .hxc_value = (struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2481, .hxc_runtime = hxc_l_tmp_load_result_n2475, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2477 } }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = true, .hxc_value = (struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2481, .hxc_runtime = hxc_l_tmp_load_result_n2475, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2477 } }.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
                          hxc_l_gc_roots[791] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = true, .hxc_value = (struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2481, .hxc_runtime = hxc_l_tmp_load_result_n2475, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2477 } }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = true, .hxc_value = (struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2481, .hxc_runtime = hxc_l_tmp_load_result_n2475, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2477 } }.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
                          hxc_optional_0b09f110_destroy(&hxc_l_activeEditorTestPlay);
                          hxc_l_activeEditorTestPlay = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = true, .hxc_value = (struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2481, .hxc_runtime = hxc_l_tmp_load_result_n2475, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2477 } };
                          struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n2484 = hxc_l_contentRegistry;
                          hxc_l_gc_roots[792] = (const void *)hxc_l_tmp_load_result_n2484;
                          if (hxc_l_tmp_load_result_n2484 == NULL)
                          {
                            abort();
                          }
                          struct hxc_compiler_interface_dispatch_caxecraft_scenario_ScenarioContentRegistry_value hxc_l_tmp_interface_value_n2485 = (struct hxc_compiler_interface_dispatch_caxecraft_scenario_ScenarioContentRegistry_value){ .object = hxc_l_tmp_load_result_n2484, .table = &hxc_itable_compiler_interface_dispatch_caxecraft_content_RuntimeContentRegistry_itable_layout_caxecraf_hb3f384641e1a61bf };
                          hxc_l_gc_roots[793] = (const void *)hxc_l_tmp_interface_value_n2485.object;
                          struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_call_result_n2486 = hxc_caxecraft_gameplay_StarterKit_starterInventory(hxc_l_tmp_interface_value_n2485);
                          hxc_record_87f21908_destroy(&hxc_l_inventory);
                          hxc_l_inventory = hxc_l_tmp_call_result_n2486;
                          hxc_l_conversation = (struct hxc_optional_caxecraft_app_ConversationState){ .hxc_has_value = false };
                          hxc_string hxc_l_tmp_string_assignment_replacement_owner_n707 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                          if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n707) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n2487 = hxc_l_tmp_string_assignment_replacement_owner_n707;
                          if (hxc_string_release(&hxc_l_activeDialogue) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_l_activeDialogue = hxc_l_tmp_string_assignment_replacement_owned_load_result_n2487;
                          hxc_string hxc_l_tmp_string_assignment_replacement_owner_n708 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                          if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n708) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n2488 = hxc_l_tmp_string_assignment_replacement_owner_n708;
                          if (hxc_string_release(&hxc_l_latestJournalId) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_l_latestJournalId = hxc_l_tmp_string_assignment_replacement_owned_load_result_n2488;
                          struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2489 = hxc_l_testLevel_hb08948e2f7cb;
                          hxc_l_gc_roots[794] = (const void *)hxc_l_tmp_load_result_n2489;
                          if (hxc_l_tmp_load_result_n2489 == NULL)
                          {
                            abort();
                          }
                          struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2490 = (*hxc_l_tmp_load_result_n2489).hxc_levelPresentation;
                          hxc_l_gc_roots[795] = (const void *)hxc_l_tmp_class_field_load_result_n2490;
                          if (hxc_l_tmp_class_field_load_result_n2490 == NULL)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_class_field_load_result_n2491 = (*hxc_l_tmp_class_field_load_result_n2490).hxc_startingObjective;
                          hxc_string hxc_l_tmp_string_assignment_replacement_owner_n709 = hxc_l_tmp_class_field_load_result_n2491;
                          if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n709) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n2492 = hxc_l_tmp_string_assignment_replacement_owner_n709;
                          if (hxc_string_release(&hxc_l_currentObjectiveId) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_l_currentObjectiveId = hxc_l_tmp_string_assignment_replacement_owned_load_result_n2492;
                          struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n2493 = hxc_l_testSession;
                          hxc_l_gc_roots[796] = (const void *)hxc_l_tmp_load_result_n2493;
                          hxc_l_gc_roots[797] = (const void *)hxc_l_testLevel_hb08948e2f7cb;
                          struct hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget hxc_l_tmp_call_result_n2495 = hxc_caxecraft_app_CaxecraftApp_nearestAvailableInteraction(hxc_l_tmp_load_result_n2493, hxc_l_testLevel_hb08948e2f7cb);
                          hxc_l_tmp_static_call_argument_0_owner_n710 = hxc_l_tmp_call_result_n2495;
                          enum hxc_caxecraft_app_InteractionPrompt hxc_l_tmp_call_result_n2497 = hxc_caxecraft_app_CaxecraftApp_promptForAvailableInteraction(hxc_l_tmp_static_call_argument_0_owner_n710);
                          hxc_l_availableInteractionPrompt = hxc_l_tmp_call_result_n2497;
                          struct hxc_array_ref *hxc_l_tmp_array_local_assignment_replacement_owner_n711 = hxc_l_testEnemies;
                          if (hxc_array_ref_retain(hxc_l_tmp_array_local_assignment_replacement_owner_n711) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          struct hxc_array_ref *hxc_l_tmp_array_local_assignment_replacement_owned_load_result_n2499 = hxc_l_tmp_array_local_assignment_replacement_owner_n711;
                          if (hxc_array_ref_release(hxc_l_enemies) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_l_enemies = hxc_l_tmp_array_local_assignment_replacement_owned_load_result_n2499;
                          hxc_l_swordCombat = (struct hxc_caxecraft_gameplay_SwordCombatState){ .hxc_cooldownTicks = 0 };
                          struct hxc_array_ref *hxc_l_tmp_array_create_result_n2501 = NULL;
                          if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(struct hxc_caxecraft_gameplay_ItemDropState), _Alignof(struct hxc_caxecraft_gameplay_ItemDropState), NULL, hxc_array_7ef113d8_element_copy, hxc_array_7ef113d8_element_assign, hxc_array_7ef113d8_element_destroy }, &hxc_l_tmp_array_create_result_n2501) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          if (hxc_array_ref_release(hxc_l_itemDrops) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_l_itemDrops = hxc_l_tmp_array_create_result_n2501;
                          hxc_l_cameraWaterBlend = 0.0;
                          hxc_l_cameraMode = hxc_caxecraft_domain_PlayerCameraMode_FirstPerson;
                          struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2503 = hxc_l_testLevel_hb08948e2f7cb;
                          hxc_l_gc_roots[798] = (const void *)hxc_l_tmp_load_result_n2503;
                          if (hxc_l_tmp_load_result_n2503 == NULL)
                          {
                            abort();
                          }
                          struct hxc_caxecraft_scenario_ScenarioTransform hxc_l_tmp_class_field_load_result_n2504 = (*hxc_l_tmp_load_result_n2503).hxc_playerSpawn;
                          struct hxc_caxecraft_app_RenderPosition hxc_l_tmp_call_result_n2505 = hxc_caxecraft_app_SpawnCameraHeading_headingForSpawn(hxc_l_tmp_class_field_load_result_n2504);
                          struct hxc_caxecraft_app_RenderPosition hxc_l_testHeading = hxc_l_tmp_call_result_n2505;
                          hxc_l_lookX = hxc_l_testHeading.hxc_x;
                          hxc_l_lookY = hxc_l_testHeading.hxc_y;
                          hxc_l_lookZ = hxc_l_testHeading.hxc_z;
                          hxc_l_accumulator = 0.0;
                          struct hxc_caxecraft_app_MotionHistory hxc_l_tmp_call_result_n2510 = hxc_caxecraft_app_MotionInterpolation_start(hxc_l_testView.hxc_localPlayer.hxc_body);
                          hxc_l_motionHistory = hxc_l_tmp_call_result_n2510;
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
                          struct hxc_caxecraft_app_TerrainRenderer *hxc_l_tmp_owned_class_field_address_n2511 = &(*hxc_l_self).hxc_terrainRenderer;
                          struct hxc_caxecraft_app_TerrainChunkCache *hxc_l_tmp_owned_class_field_address_n2512 = &(*hxc_l_tmp_owned_class_field_address_n2511).hxc_cache;
                          hxc_caxecraft_app_TerrainChunkCache_invalidateAll(hxc_l_tmp_owned_class_field_address_n2512);
                          if (hxc_l_self == NULL)
                          {
                            abort();
                          }
                          struct hxc_caxecraft_input_NavigationRepeater *hxc_l_tmp_owned_class_field_address_n2513 = &(*hxc_l_self).hxc_editorNavigation;
                          hxc_caxecraft_input_NavigationRepeater_release(hxc_l_tmp_owned_class_field_address_n2513);
                          enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n2515 = hxc_caxecraft_app_AppScreen_beginEditorTestPlay(hxc_l_screen);
                          hxc_l_screen = hxc_l_tmp_call_result_n2515;
                          DisableCursor();
                          hxc_enum_2c0e695d_destroy(&hxc_l_tmp_static_call_argument_0_owner_n710);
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
                      hxc_record_42998d73_destroy(&hxc_l_testView);
                    }
                    break;
                  }
                case hxc_caxecraft_app_EditorTestPlayStartResult_EditorTestPlayRejected:
                  {
                    struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_load_result_n2516 = hxc_l_proposedRuntime;
                    hxc_l_gc_roots[742] = (const void *)hxc_l_tmp_load_result_n2516;
                    if (hxc_l_tmp_load_result_n2516 == NULL)
                    {
                      abort();
                    }
                    hxc_caxecraft_app_EditorTestPlayRuntime_stop(hxc_l_tmp_load_result_n2516);
                    struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n2517 = hxc_l_editorScreen;
                    hxc_l_gc_roots[743] = (const void *)hxc_l_tmp_load_result_n2517;
                    if (hxc_l_tmp_load_result_n2517 == NULL)
                    {
                      abort();
                    }
                    hxc_l_tmp_instance_call_argument_1_owner_n713 = (struct hxc_optional_caxecraft_scenario_FlowFailure){ .hxc_has_value = false };
                    hxc_caxecraft_app_CaxecraftEditorScreen_finishTestPlay(hxc_l_tmp_load_result_n2517, false, hxc_l_tmp_instance_call_argument_1_owner_n713);
                    hxc_optional_6514a383_destroy(&hxc_l_tmp_instance_call_argument_1_owner_n713);
                    break;
                  }
                default:
                  {
                    abort();
                  }
              }
              hxc_enum_447e0e6e_destroy(&hxc_l_tmp_enum_switch_subject_owner_n684);
              hxc_record_79135587_destroy(&hxc_l_tmp_instance_call_argument_0_owner_n683);
              hxc_record_42998d73_destroy(&hxc_l_tmp_record_field_localPlayer_receiver_owner_n680);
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
        hxc_enum_2c0e695d_destroy(&hxc_l_tmp_static_call_argument_0_owner_n484);
        hxc_optional_9b155619_destroy(&hxc_l_wornEquipment);
        hxc_record_42998d73_destroy(&hxc_l_committedView);
        hxc_enum_59188943_destroy(&hxc_l_editorActionForFrame);
        hxc_record_42998d73_destroy(&hxc_l_initialView);
        continue;
      }
      hxc_l_gc_roots[275] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_runtime : NULL;
      hxc_l_gc_roots[276] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
      hxc_l_gc_roots[277] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
      hxc_l_gc_roots[278] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
      hxc_l_gc_roots[279] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
      hxc_l_run_h1a2f211c8355 = hxc_l_activeEditorTestPlay;
      if (hxc_optional_0b09f110_retain(&hxc_l_run_h1a2f211c8355) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_l_gc_roots[280] = hxc_l_run_h1a2f211c8355.hxc_has_value ? (const void *)hxc_l_run_h1a2f211c8355.hxc_value.hxc_runtime : NULL;
      hxc_l_gc_roots[281] = hxc_l_run_h1a2f211c8355.hxc_has_value ? (const void *)hxc_l_run_h1a2f211c8355.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
      hxc_l_gc_roots[282] = hxc_l_run_h1a2f211c8355.hxc_has_value ? (const void *)hxc_l_run_h1a2f211c8355.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
      hxc_l_gc_roots[283] = hxc_l_run_h1a2f211c8355.hxc_has_value ? (const void *)hxc_l_run_h1a2f211c8355.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
      hxc_l_gc_roots[284] = hxc_l_run_h1a2f211c8355.hxc_has_value ? (const void *)hxc_l_run_h1a2f211c8355.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
      if (!hxc_l_run_h1a2f211c8355.hxc_has_value)
      {
        if (hxc_io_println((hxc_string){ (const uint8_t *)"caxecraft: editor Test Play stop had no active run", 50, true, NULL }) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_quit = true;
      }
      else
      {
        struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_tmp_load_result_n397 = hxc_l_run_h1a2f211c8355;
        hxc_l_gc_roots[287] = hxc_l_tmp_load_result_n397.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n397.hxc_value.hxc_runtime : NULL;
        hxc_l_gc_roots[288] = hxc_l_tmp_load_result_n397.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n397.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
        hxc_l_gc_roots[289] = hxc_l_tmp_load_result_n397.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n397.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
        hxc_l_gc_roots[290] = hxc_l_tmp_load_result_n397.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n397.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
        hxc_l_gc_roots[291] = hxc_l_tmp_load_result_n397.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n397.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
        if (!hxc_l_tmp_load_result_n397.hxc_has_value)
        {
          abort();
        }
        hxc_l_gc_roots[292] = (const void *)hxc_l_tmp_load_result_n397.hxc_value.hxc_runtime;
        hxc_l_gc_roots[293] = (const void *)hxc_l_tmp_load_result_n397.hxc_value.hxc_snapshot.hxc_campaignLevel;
        hxc_l_gc_roots[294] = (const void *)hxc_l_tmp_load_result_n397.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel;
        hxc_l_gc_roots[295] = (const void *)hxc_l_tmp_load_result_n397.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal;
        hxc_l_gc_roots[296] = (const void *)hxc_l_tmp_load_result_n397.hxc_value.hxc_snapshot.hxc_preparedPortal;
        struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_optional_record_field_project_n399 = hxc_l_tmp_load_result_n397.hxc_value.hxc_runtime;
        hxc_l_gc_roots[297] = (const void *)hxc_l_tmp_optional_record_field_project_n399;
        if (hxc_l_tmp_optional_record_field_project_n399 == NULL)
        {
          abort();
        }
        struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_class_field_load_result_n400 = (*hxc_l_tmp_optional_record_field_project_n399).hxc_active;
        hxc_l_gc_roots[298] = (const void *)hxc_l_tmp_class_field_load_result_n400;
        struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_stoppedLevel = hxc_l_tmp_class_field_load_result_n400;
        struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_load_result_n401 = hxc_l_stoppedLevel;
        hxc_l_gc_roots[299] = (const void *)hxc_l_tmp_load_result_n401;
        hxc_l_gc_roots[300] = (const void *)NULL;
        struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_tmp_conditional_result_n192 = (struct hxc_optional_caxecraft_scenario_FlowFailure){ .hxc_has_value = false };
        if (hxc_l_tmp_load_result_n401 == NULL)
        {
          hxc_l_tmp_conditional_result_n192 = (struct hxc_optional_caxecraft_scenario_FlowFailure){ .hxc_has_value = false };
        }
        else
        {
          struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_load_result_n402 = hxc_l_stoppedLevel;
          hxc_l_gc_roots[301] = (const void *)hxc_l_tmp_load_result_n402;
          if (hxc_l_tmp_load_result_n402 == NULL)
          {
            abort();
          }
          struct hxc_caxecraft_content_ActiveContent *hxc_l_tmp_class_field_load_result_n403 = (*hxc_l_tmp_load_result_n402).hxc_content;
          hxc_l_gc_roots[302] = (const void *)hxc_l_tmp_class_field_load_result_n403;
          if (hxc_l_tmp_class_field_load_result_n403 == NULL)
          {
            abort();
          }
          struct hxc_caxecraft_content_LoadedContentGeneration *hxc_l_tmp_class_field_load_result_n404 = (*hxc_l_tmp_class_field_load_result_n403).hxc_active;
          hxc_l_gc_roots[303] = (const void *)hxc_l_tmp_class_field_load_result_n404;
          if (hxc_l_tmp_class_field_load_result_n404 == NULL)
          {
            abort();
          }
          struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_class_field_load_result_n405 = (*hxc_l_tmp_class_field_load_result_n404).hxc_ownedSession;
          hxc_l_gc_roots[304] = (const void *)hxc_l_tmp_class_field_load_result_n405;
          if (hxc_l_tmp_class_field_load_result_n405 == NULL)
          {
            abort();
          }
          struct hxc_optional_caxecraft_scenario_FlowFailure hxc_l_tmp_instance_call_result_n406 = hxc_caxecraft_domain_GameSession_ruleFailure(hxc_l_tmp_class_field_load_result_n405);
          hxc_l_tmp_conditional_result_n192 = hxc_l_tmp_instance_call_result_n406;
        }
        hxc_l_ruleFailure = hxc_l_tmp_conditional_result_n192;
        struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_tmp_load_result_n408 = hxc_l_run_h1a2f211c8355;
        hxc_l_gc_roots[305] = hxc_l_tmp_load_result_n408.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n408.hxc_value.hxc_runtime : NULL;
        hxc_l_gc_roots[306] = hxc_l_tmp_load_result_n408.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n408.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
        hxc_l_gc_roots[307] = hxc_l_tmp_load_result_n408.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n408.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
        hxc_l_gc_roots[308] = hxc_l_tmp_load_result_n408.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n408.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
        hxc_l_gc_roots[309] = hxc_l_tmp_load_result_n408.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n408.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
        if (!hxc_l_tmp_load_result_n408.hxc_has_value)
        {
          abort();
        }
        hxc_l_gc_roots[310] = (const void *)hxc_l_tmp_load_result_n408.hxc_value.hxc_runtime;
        hxc_l_gc_roots[311] = (const void *)hxc_l_tmp_load_result_n408.hxc_value.hxc_snapshot.hxc_campaignLevel;
        hxc_l_gc_roots[312] = (const void *)hxc_l_tmp_load_result_n408.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel;
        hxc_l_gc_roots[313] = (const void *)hxc_l_tmp_load_result_n408.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal;
        hxc_l_gc_roots[314] = (const void *)hxc_l_tmp_load_result_n408.hxc_value.hxc_snapshot.hxc_preparedPortal;
        struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_optional_record_field_project_n410 = hxc_l_tmp_load_result_n408.hxc_value.hxc_runtime;
        hxc_l_gc_roots[315] = (const void *)hxc_l_tmp_optional_record_field_project_n410;
        if (hxc_l_tmp_optional_record_field_project_n410 == NULL)
        {
          abort();
        }
        hxc_caxecraft_app_EditorTestPlayRuntime_stop(hxc_l_tmp_optional_record_field_project_n410);
        hxc_l_gc_roots[316] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_runtime : NULL;
        hxc_l_gc_roots[317] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
        hxc_l_gc_roots[318] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
        hxc_l_gc_roots[319] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
        hxc_l_gc_roots[320] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
        hxc_optional_0b09f110_destroy(&hxc_l_activeEditorTestPlay);
        hxc_l_activeEditorTestPlay = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false };
        struct hxc_caxecraft_app_LevelProblemBoard *hxc_l_tmp_load_result_n411 = hxc_l_levelProblems;
        if (hxc_l_tmp_load_result_n411 == NULL)
        {
          abort();
        }
        hxc_caxecraft_app_LevelProblemBoard_clear(hxc_l_tmp_load_result_n411);
        struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n412 = hxc_l_editorScreen;
        hxc_l_gc_roots[321] = (const void *)hxc_l_tmp_load_result_n412;
        if (hxc_l_tmp_load_result_n412 == NULL)
        {
          abort();
        }
        hxc_caxecraft_app_CaxecraftEditorScreen_finishTestPlay(hxc_l_tmp_load_result_n412, true, hxc_l_ruleFailure);
        enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n415 = hxc_caxecraft_app_AppScreen_finishEditorTestPlay(hxc_l_screen);
        hxc_l_screen = hxc_l_tmp_call_result_n415;
        struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_tmp_load_result_n416 = hxc_l_run_h1a2f211c8355;
        hxc_l_gc_roots[322] = hxc_l_tmp_load_result_n416.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n416.hxc_value.hxc_runtime : NULL;
        hxc_l_gc_roots[323] = hxc_l_tmp_load_result_n416.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n416.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
        hxc_l_gc_roots[324] = hxc_l_tmp_load_result_n416.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n416.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
        hxc_l_gc_roots[325] = hxc_l_tmp_load_result_n416.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n416.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
        hxc_l_gc_roots[326] = hxc_l_tmp_load_result_n416.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n416.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
        if (!hxc_l_tmp_load_result_n416.hxc_has_value)
        {
          abort();
        }
        hxc_l_gc_roots[327] = (const void *)hxc_l_tmp_load_result_n416.hxc_value.hxc_runtime;
        hxc_l_gc_roots[328] = (const void *)hxc_l_tmp_load_result_n416.hxc_value.hxc_snapshot.hxc_campaignLevel;
        hxc_l_gc_roots[329] = (const void *)hxc_l_tmp_load_result_n416.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel;
        hxc_l_gc_roots[330] = (const void *)hxc_l_tmp_load_result_n416.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal;
        hxc_l_gc_roots[331] = (const void *)hxc_l_tmp_load_result_n416.hxc_value.hxc_snapshot.hxc_preparedPortal;
        hxc_l_gc_roots[332] = (const void *)hxc_l_tmp_load_result_n416.hxc_value.hxc_snapshot.hxc_campaignLevel;
        hxc_l_gc_roots[333] = (const void *)hxc_l_tmp_load_result_n416.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel;
        hxc_l_gc_roots[334] = (const void *)hxc_l_tmp_load_result_n416.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal;
        hxc_l_gc_roots[335] = (const void *)hxc_l_tmp_load_result_n416.hxc_value.hxc_snapshot.hxc_preparedPortal;
        hxc_l_saved = hxc_l_tmp_load_result_n416.hxc_value.hxc_snapshot;
        if (hxc_record_fc6cf068_retain(&hxc_l_saved) != HXC_STATUS_OK)
        {
          abort();
        }
        struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owner_n194 = hxc_l_saved.hxc_inventory;
        if (hxc_record_87f21908_retain(&hxc_l_tmp_record_assignment_replacement_owner_n194) != HXC_STATUS_OK)
        {
          abort();
        }
        struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owned_load_result_n420 = hxc_l_tmp_record_assignment_replacement_owner_n194;
        hxc_record_87f21908_destroy(&hxc_l_inventory);
        hxc_l_inventory = hxc_l_tmp_record_assignment_replacement_owned_load_result_n420;
        hxc_l_conversation = hxc_l_saved.hxc_conversation;
        hxc_string hxc_l_tmp_string_assignment_replacement_owner_n195 = hxc_l_saved.hxc_activeDialogue;
        if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n195) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n423 = hxc_l_tmp_string_assignment_replacement_owner_n195;
        if (hxc_string_release(&hxc_l_activeDialogue) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_activeDialogue = hxc_l_tmp_string_assignment_replacement_owned_load_result_n423;
        hxc_string hxc_l_tmp_string_assignment_replacement_owner_n196 = hxc_l_saved.hxc_latestJournalId;
        if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n196) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n425 = hxc_l_tmp_string_assignment_replacement_owner_n196;
        if (hxc_string_release(&hxc_l_latestJournalId) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_latestJournalId = hxc_l_tmp_string_assignment_replacement_owned_load_result_n425;
        hxc_string hxc_l_tmp_string_assignment_replacement_owner_n197 = hxc_l_saved.hxc_currentObjectiveId;
        if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n197) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n427 = hxc_l_tmp_string_assignment_replacement_owner_n197;
        if (hxc_string_release(&hxc_l_currentObjectiveId) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_currentObjectiveId = hxc_l_tmp_string_assignment_replacement_owned_load_result_n427;
        hxc_l_availableInteractionPrompt = hxc_l_saved.hxc_availableInteractionPrompt;
        struct hxc_array_ref *hxc_l_tmp_array_local_assignment_replacement_owner_n198 = hxc_l_saved.hxc_enemies;
        if (hxc_array_ref_retain(hxc_l_tmp_array_local_assignment_replacement_owner_n198) != HXC_STATUS_OK)
        {
          abort();
        }
        struct hxc_array_ref *hxc_l_tmp_array_local_assignment_replacement_owned_load_result_n430 = hxc_l_tmp_array_local_assignment_replacement_owner_n198;
        if (hxc_array_ref_release(hxc_l_enemies) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_enemies = hxc_l_tmp_array_local_assignment_replacement_owned_load_result_n430;
        hxc_l_swordCombat = hxc_l_saved.hxc_swordCombat;
        struct hxc_array_ref *hxc_l_tmp_array_local_assignment_replacement_owner_n199 = hxc_l_saved.hxc_itemDrops;
        if (hxc_array_ref_retain(hxc_l_tmp_array_local_assignment_replacement_owner_n199) != HXC_STATUS_OK)
        {
          abort();
        }
        struct hxc_array_ref *hxc_l_tmp_array_local_assignment_replacement_owned_load_result_n433 = hxc_l_tmp_array_local_assignment_replacement_owner_n199;
        if (hxc_array_ref_release(hxc_l_itemDrops) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_itemDrops = hxc_l_tmp_array_local_assignment_replacement_owned_load_result_n433;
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
        hxc_l_gc_roots[336] = (const void *)hxc_l_saved.hxc_campaignLevel;
        hxc_l_campaignLevel = hxc_l_saved.hxc_campaignLevel;
        hxc_l_gc_roots[337] = (const void *)hxc_l_saved.hxc_pendingCampaignLevel;
        hxc_l_pendingCampaignLevel = hxc_l_saved.hxc_pendingCampaignLevel;
        hxc_l_gc_roots[338] = (const void *)hxc_l_saved.hxc_pendingCampaignPortal;
        hxc_l_pendingCampaignPortal = hxc_l_saved.hxc_pendingCampaignPortal;
        hxc_string hxc_l_tmp_string_assignment_replacement_owner_n200 = hxc_l_saved.hxc_pendingCampaignLabel;
        if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n200) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n458 = hxc_l_tmp_string_assignment_replacement_owner_n200;
        if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_pendingCampaignLabel = hxc_l_tmp_string_assignment_replacement_owned_load_result_n458;
        hxc_l_loadingFramePresented = hxc_l_saved.hxc_loadingFramePresented;
        hxc_string hxc_l_tmp_string_assignment_replacement_owner_n201 = hxc_l_saved.hxc_levelLabel;
        if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n201) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n461 = hxc_l_tmp_string_assignment_replacement_owner_n201;
        if (hxc_string_release(&hxc_l_levelLabel) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_levelLabel = hxc_l_tmp_string_assignment_replacement_owned_load_result_n461;
        hxc_l_selectedCampaignLevelIndex = hxc_l_saved.hxc_selectedCampaignLevelIndex;
        hxc_l_gc_roots[339] = (const void *)hxc_l_saved.hxc_preparedPortal;
        hxc_l_preparedPortal = hxc_l_saved.hxc_preparedPortal;
        if (hxc_l_self == NULL)
        {
          abort();
        }
        struct hxc_caxecraft_app_TerrainRenderer *hxc_l_tmp_owned_class_field_address_n464 = &(*hxc_l_self).hxc_terrainRenderer;
        struct hxc_caxecraft_app_TerrainChunkCache *hxc_l_tmp_owned_class_field_address_n465 = &(*hxc_l_tmp_owned_class_field_address_n464).hxc_cache;
        hxc_caxecraft_app_TerrainChunkCache_invalidateAll(hxc_l_tmp_owned_class_field_address_n465);
        if (hxc_l_self == NULL)
        {
          abort();
        }
        struct hxc_caxecraft_input_NavigationRepeater *hxc_l_tmp_owned_class_field_address_n466 = &(*hxc_l_self).hxc_editorNavigation;
        hxc_caxecraft_input_NavigationRepeater_release(hxc_l_tmp_owned_class_field_address_n466);
        EnableCursor();
        hxc_record_fc6cf068_destroy(&hxc_l_saved);
        hxc_optional_6514a383_destroy(&hxc_l_ruleFailure);
      }
      hxc_l_frameCount = hxc_i32_add_wrapping(hxc_l_frameCount, 1);
      hxc_optional_0b09f110_destroy(&hxc_l_run_h1a2f211c8355);
      hxc_record_42998d73_destroy(&hxc_l_initialView);
    }
    hxc_l_gc_roots[165] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_runtime : NULL;
    hxc_l_gc_roots[166] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
    hxc_l_gc_roots[167] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
    hxc_l_gc_roots[168] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
    hxc_l_gc_roots[169] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
    hxc_l_unfinishedEditorTestPlay = hxc_l_activeEditorTestPlay;
    if (hxc_optional_0b09f110_retain(&hxc_l_unfinishedEditorTestPlay) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[170] = hxc_l_unfinishedEditorTestPlay.hxc_has_value ? (const void *)hxc_l_unfinishedEditorTestPlay.hxc_value.hxc_runtime : NULL;
    hxc_l_gc_roots[171] = hxc_l_unfinishedEditorTestPlay.hxc_has_value ? (const void *)hxc_l_unfinishedEditorTestPlay.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
    hxc_l_gc_roots[172] = hxc_l_unfinishedEditorTestPlay.hxc_has_value ? (const void *)hxc_l_unfinishedEditorTestPlay.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
    hxc_l_gc_roots[173] = hxc_l_unfinishedEditorTestPlay.hxc_has_value ? (const void *)hxc_l_unfinishedEditorTestPlay.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
    hxc_l_gc_roots[174] = hxc_l_unfinishedEditorTestPlay.hxc_has_value ? (const void *)hxc_l_unfinishedEditorTestPlay.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
    if (hxc_l_unfinishedEditorTestPlay.hxc_has_value)
    {
      struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_tmp_load_result_n2523 = hxc_l_unfinishedEditorTestPlay;
      hxc_l_gc_roots[799] = hxc_l_tmp_load_result_n2523.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n2523.hxc_value.hxc_runtime : NULL;
      hxc_l_gc_roots[800] = hxc_l_tmp_load_result_n2523.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n2523.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
      hxc_l_gc_roots[801] = hxc_l_tmp_load_result_n2523.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n2523.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
      hxc_l_gc_roots[802] = hxc_l_tmp_load_result_n2523.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n2523.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
      hxc_l_gc_roots[803] = hxc_l_tmp_load_result_n2523.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n2523.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
      if (!hxc_l_tmp_load_result_n2523.hxc_has_value)
      {
        abort();
      }
      hxc_l_gc_roots[804] = (const void *)hxc_l_tmp_load_result_n2523.hxc_value.hxc_runtime;
      hxc_l_gc_roots[805] = (const void *)hxc_l_tmp_load_result_n2523.hxc_value.hxc_snapshot.hxc_campaignLevel;
      hxc_l_gc_roots[806] = (const void *)hxc_l_tmp_load_result_n2523.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel;
      hxc_l_gc_roots[807] = (const void *)hxc_l_tmp_load_result_n2523.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal;
      hxc_l_gc_roots[808] = (const void *)hxc_l_tmp_load_result_n2523.hxc_value.hxc_snapshot.hxc_preparedPortal;
      struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_optional_record_field_project_n2525 = hxc_l_tmp_load_result_n2523.hxc_value.hxc_runtime;
      hxc_l_gc_roots[809] = (const void *)hxc_l_tmp_optional_record_field_project_n2525;
      if (hxc_l_tmp_optional_record_field_project_n2525 == NULL)
      {
        abort();
      }
      hxc_caxecraft_app_EditorTestPlayRuntime_stop(hxc_l_tmp_optional_record_field_project_n2525);
      hxc_l_gc_roots[810] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_runtime : NULL;
      hxc_l_gc_roots[811] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
      hxc_l_gc_roots[812] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
      hxc_l_gc_roots[813] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
      hxc_l_gc_roots[814] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
      hxc_optional_0b09f110_destroy(&hxc_l_activeEditorTestPlay);
      hxc_l_activeEditorTestPlay = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false };
      struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n2526 = hxc_l_editorScreen;
      hxc_l_gc_roots[815] = (const void *)hxc_l_tmp_load_result_n2526;
      if (hxc_l_tmp_load_result_n2526 == NULL)
      {
        abort();
      }
      hxc_l_tmp_instance_call_argument_1_owner_n715 = (struct hxc_optional_caxecraft_scenario_FlowFailure){ .hxc_has_value = false };
      hxc_caxecraft_app_CaxecraftEditorScreen_finishTestPlay(hxc_l_tmp_load_result_n2526, false, hxc_l_tmp_instance_call_argument_1_owner_n715);
      hxc_optional_6514a383_destroy(&hxc_l_tmp_instance_call_argument_1_owner_n715);
    }
    EnableCursor();
    struct hxc_caxecraft_app_RuntimeVoxelModelCatalog *hxc_l_tmp_load_result_n2528 = hxc_l_runtimeModels;
    hxc_l_gc_roots[816] = (const void *)hxc_l_tmp_load_result_n2528;
    if (hxc_l_tmp_load_result_n2528 == NULL)
    {
      abort();
    }
    hxc_caxecraft_app_RuntimeVoxelModelCatalog_unload(hxc_l_tmp_load_result_n2528);
    struct hxc_caxecraft_app_RuntimeTextureAtlasCatalog *hxc_l_tmp_load_result_n2529 = hxc_l_runtimeTextures;
    hxc_l_gc_roots[817] = (const void *)hxc_l_tmp_load_result_n2529;
    if (hxc_l_tmp_load_result_n2529 == NULL)
    {
      abort();
    }
    hxc_caxecraft_app_RuntimeTextureAtlasCatalog_unload(hxc_l_tmp_load_result_n2529);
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
    hxc_optional_ec65b701_destroy(&hxc_l_tmp_object_storage_n147.hxc_shown);
    hxc_record_42998d73_destroy(&hxc_l_initialPresentation);
    hxc_record_5a608f2c_destroy(&hxc_l_presentStart);
    hxc_record_42998d73_destroy(&hxc_l_tmp_static_call_argument_0_owner_n111);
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
    hxc_enum_2c0e695d_destroy(&hxc_l_tmp_static_call_argument_0_owner_n102);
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
    if (hxc_array_ref_release(hxc_l_tmp_object_storage_n92.hxc_stateStartTicks) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_ref_release(hxc_l_tmp_object_storage_n92.hxc_stateIds) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_array_ref_release(hxc_l_tmp_object_storage_n92.hxc_objectIds) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_record_f6127605_destroy(&hxc_l_receipt);
    if (hxc_string_release(&hxc_l_levelLabel) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_enum_4b68fff2_destroy(&hxc_l_g_hccea2de18028);
    if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_optional_0b09f110_destroy(&hxc_l_activeEditorTestPlay);
    hxc_enum_11853fd1_destroy(&hxc_l_g_h1d08383de4f8);
    hxc_record_f6127605_destroy(&hxc_l_tmp_record_field_logicalPath_receiver_owner_n23);
    hxc_enum_777c0102_destroy(&hxc_l_g_h6904c3060e30);
    hxc_record_8aab5967_destroy(&hxc_l_tmp_managed_flow_owner_n17);
    hxc_enum_d4806d01_destroy(&hxc_l_g_h1d9290112915);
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
  hxc_enum_4b68fff2_destroy(&hxc_l_g_hccea2de18028);
  if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_optional_0b09f110_destroy(&hxc_l_activeEditorTestPlay);
  hxc_enum_11853fd1_destroy(&hxc_l_g_h1d08383de4f8);
  hxc_record_f6127605_destroy(&hxc_l_tmp_record_field_logicalPath_receiver_owner_n23);
  hxc_enum_777c0102_destroy(&hxc_l_g_h6904c3060e30);
  hxc_record_8aab5967_destroy(&hxc_l_tmp_managed_flow_owner_n17);
  hxc_enum_d4806d01_destroy(&hxc_l_g_h1d9290112915);
  hxc_enum_fcb4401b_destroy(&hxc_l_g_h14daa0fd57c5);
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return;
}
