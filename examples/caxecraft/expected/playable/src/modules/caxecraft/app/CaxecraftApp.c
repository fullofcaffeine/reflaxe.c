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

void hxc_caxecraft_app_CaxecraftApp_drawActionNotice(struct hxc_caxecraft_app_HudView hxc_l_view_hebe132f9b9be, struct hxc_caxecraft_app_HudLayout hxc_l_layout, struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_uiCatalog, int32_t hxc_l_locale, struct Color hxc_l_color)
{
  const void *volatile hxc_l_gc_roots[22] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_view_hebe132f9b9be.hxc_presentation;
  hxc_l_gc_roots[1] = (const void *)hxc_l_uiCatalog;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 22, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_value1_h1dfdca62700f = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n12 = { 0 };
  hxc_string hxc_l_value1_h093bd1a12655 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n16 = { 0 };
  hxc_string hxc_l_value1_h61342228bb3f = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n20 = { 0 };
  hxc_string hxc_l_value1_h0d62bcd008b6 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n24 = { 0 };
  hxc_string hxc_l_value1_heafac322c2ff = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n28 = { 0 };
  hxc_string hxc_l_value1_haea968528bd2 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n32 = { 0 };
  hxc_string hxc_l_value1_h63185d2ad108 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n37 = { 0 };
  hxc_string hxc_l_value1_ha6dad10c6275 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n41 = { 0 };
  hxc_string hxc_l_value1_h502c6d6d535c = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n45 = { 0 };
  hxc_string hxc_l_value1_he9261ba34151 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n51 = { 0 };
  hxc_string hxc_l_tmp_static_call_argument_1_owner_n52 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n8 = { 0 };
  hxc_string hxc_l_value = (hxc_string){ (const uint8_t *)"", 0, true, NULL };
  if (hxc_string_retain(hxc_l_value) != HXC_STATUS_OK)
  {
    abort();
  }
  struct Color hxc_l_noticeColor = hxc_l_color;
  struct hxc_caxecraft_app_HudFeedbackView hxc_l_feedback = hxc_l_view_hebe132f9b9be.hxc_feedback;
  if (!hxc_l_view_hebe132f9b9be.hxc_pointerCaptured)
  {
    if (hxc_l_uiCatalog == NULL)
    {
      abort();
    }
    hxc_string hxc_l_tmp_call_result_n3 = hxc_caxecraft_input_ControlPrompts_capturePromptMessage(hxc_l_view_hebe132f9b9be.hxc_promptDevice);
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
      hxc_l_gc_roots[2] = (const void *)hxc_l_view_hebe132f9b9be.hxc_presentation;
      struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_view_hfd49d73abaaa = hxc_l_view_hebe132f9b9be.hxc_presentation;
      hxc_string hxc_l_tmp_call_result_n8 = hxc_caxecraft_app_GameplayMessage_gameplayMessageId(15);
      hxc_l_value1_h1dfdca62700f = hxc_l_tmp_call_result_n8;
      hxc_string hxc_l_value2_had66de09b97b = { 0 };
      switch (hxc_l_locale) {
        case 0:
          {
            hxc_l_value2_had66de09b97b = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
            if (hxc_string_retain(hxc_l_value2_had66de09b97b) != HXC_STATUS_OK)
            {
              abort();
            }
            break;
          }
        case 1:
          {
            hxc_l_value2_had66de09b97b = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
            if (hxc_string_retain(hxc_l_value2_had66de09b97b) != HXC_STATUS_OK)
            {
              abort();
            }
            break;
          }
        default:
          {
            hxc_l_value2_had66de09b97b = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
            if (hxc_string_retain(hxc_l_value2_had66de09b97b) != HXC_STATUS_OK)
            {
              abort();
            }
            break;
          }
      }
      hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n9 = hxc_l_value2_had66de09b97b;
      hxc_l_tmp_managed_flow_owner_n12 = hxc_l_tmp_managed_flow_carrier_move_result_n9;
      struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n10 = hxc_l_view_hfd49d73abaaa;
      hxc_l_gc_roots[3] = (const void *)hxc_l_tmp_load_result_n10;
      if (hxc_l_tmp_load_result_n10 == NULL)
      {
        abort();
      }
      hxc_string hxc_l_tmp_load_result_n11 = hxc_l_value1_h1dfdca62700f;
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
      if (hxc_string_release(&hxc_l_value1_h1dfdca62700f) != HXC_STATUS_OK)
      {
        abort();
      }
    }
    else
    {
      if (hxc_l_feedback.hxc_inventoryFullReason == 1)
      {
        hxc_l_gc_roots[4] = (const void *)hxc_l_view_hebe132f9b9be.hxc_presentation;
        struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_view_h00bc4e87a0bd = hxc_l_view_hebe132f9b9be.hxc_presentation;
        hxc_string hxc_l_tmp_call_result_n17 = hxc_caxecraft_app_GameplayMessage_gameplayMessageId(3);
        hxc_l_value1_h093bd1a12655 = hxc_l_tmp_call_result_n17;
        hxc_string hxc_l_value2_hbd1611bc1b9a = { 0 };
        switch (hxc_l_locale) {
          case 0:
            {
              hxc_l_value2_hbd1611bc1b9a = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
              if (hxc_string_retain(hxc_l_value2_hbd1611bc1b9a) != HXC_STATUS_OK)
              {
                abort();
              }
              break;
            }
          case 1:
            {
              hxc_l_value2_hbd1611bc1b9a = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
              if (hxc_string_retain(hxc_l_value2_hbd1611bc1b9a) != HXC_STATUS_OK)
              {
                abort();
              }
              break;
            }
          default:
            {
              hxc_l_value2_hbd1611bc1b9a = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
              if (hxc_string_retain(hxc_l_value2_hbd1611bc1b9a) != HXC_STATUS_OK)
              {
                abort();
              }
              break;
            }
        }
        hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n18 = hxc_l_value2_hbd1611bc1b9a;
        hxc_l_tmp_managed_flow_owner_n16 = hxc_l_tmp_managed_flow_carrier_move_result_n18;
        struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n19 = hxc_l_view_h00bc4e87a0bd;
        hxc_l_gc_roots[5] = (const void *)hxc_l_tmp_load_result_n19;
        if (hxc_l_tmp_load_result_n19 == NULL)
        {
          abort();
        }
        hxc_string hxc_l_tmp_load_result_n20 = hxc_l_value1_h093bd1a12655;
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
        if (hxc_string_release(&hxc_l_value1_h093bd1a12655) != HXC_STATUS_OK)
        {
          abort();
        }
      }
      else
      {
        if (hxc_l_feedback.hxc_inventoryFullReason == 2)
        {
          hxc_l_gc_roots[6] = (const void *)hxc_l_view_hebe132f9b9be.hxc_presentation;
          struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_view_hcd8c71e642b0 = hxc_l_view_hebe132f9b9be.hxc_presentation;
          hxc_string hxc_l_tmp_call_result_n26 = hxc_caxecraft_app_GameplayMessage_gameplayMessageId(4);
          hxc_l_value1_h61342228bb3f = hxc_l_tmp_call_result_n26;
          hxc_string hxc_l_value2_h22642c4db4ba = { 0 };
          switch (hxc_l_locale) {
            case 0:
              {
                hxc_l_value2_h22642c4db4ba = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                if (hxc_string_retain(hxc_l_value2_h22642c4db4ba) != HXC_STATUS_OK)
                {
                  abort();
                }
                break;
              }
            case 1:
              {
                hxc_l_value2_h22642c4db4ba = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                if (hxc_string_retain(hxc_l_value2_h22642c4db4ba) != HXC_STATUS_OK)
                {
                  abort();
                }
                break;
              }
            default:
              {
                hxc_l_value2_h22642c4db4ba = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                if (hxc_string_retain(hxc_l_value2_h22642c4db4ba) != HXC_STATUS_OK)
                {
                  abort();
                }
                break;
              }
          }
          hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n27 = hxc_l_value2_h22642c4db4ba;
          hxc_l_tmp_managed_flow_owner_n20 = hxc_l_tmp_managed_flow_carrier_move_result_n27;
          struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n28 = hxc_l_view_hcd8c71e642b0;
          hxc_l_gc_roots[7] = (const void *)hxc_l_tmp_load_result_n28;
          if (hxc_l_tmp_load_result_n28 == NULL)
          {
            abort();
          }
          hxc_string hxc_l_tmp_load_result_n29 = hxc_l_value1_h61342228bb3f;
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
          if (hxc_string_release(&hxc_l_value1_h61342228bb3f) != HXC_STATUS_OK)
          {
            abort();
          }
        }
        else
        {
          if (hxc_l_feedback.hxc_inventoryFullReason == 3)
          {
            hxc_l_gc_roots[8] = (const void *)hxc_l_view_hebe132f9b9be.hxc_presentation;
            struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_view_h7d57b69f090c = hxc_l_view_hebe132f9b9be.hxc_presentation;
            hxc_string hxc_l_tmp_call_result_n35 = hxc_caxecraft_app_GameplayMessage_gameplayMessageId(17);
            hxc_l_value1_h0d62bcd008b6 = hxc_l_tmp_call_result_n35;
            hxc_string hxc_l_value2_h289b07409b26 = { 0 };
            switch (hxc_l_locale) {
              case 0:
                {
                  hxc_l_value2_h289b07409b26 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                  if (hxc_string_retain(hxc_l_value2_h289b07409b26) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  break;
                }
              case 1:
                {
                  hxc_l_value2_h289b07409b26 = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                  if (hxc_string_retain(hxc_l_value2_h289b07409b26) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  break;
                }
              default:
                {
                  hxc_l_value2_h289b07409b26 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                  if (hxc_string_retain(hxc_l_value2_h289b07409b26) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  break;
                }
            }
            hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n36 = hxc_l_value2_h289b07409b26;
            hxc_l_tmp_managed_flow_owner_n24 = hxc_l_tmp_managed_flow_carrier_move_result_n36;
            struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n37 = hxc_l_view_h7d57b69f090c;
            hxc_l_gc_roots[9] = (const void *)hxc_l_tmp_load_result_n37;
            if (hxc_l_tmp_load_result_n37 == NULL)
            {
              abort();
            }
            hxc_string hxc_l_tmp_load_result_n38 = hxc_l_value1_h0d62bcd008b6;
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
            if (hxc_string_release(&hxc_l_value1_h0d62bcd008b6) != HXC_STATUS_OK)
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
                hxc_l_gc_roots[10] = (const void *)hxc_l_view_hebe132f9b9be.hxc_presentation;
                struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_view_h207da185f87f = hxc_l_view_hebe132f9b9be.hxc_presentation;
                hxc_string hxc_l_tmp_call_result_n46 = hxc_caxecraft_app_GameplayMessage_gameplayMessageId(8);
                hxc_l_value1_heafac322c2ff = hxc_l_tmp_call_result_n46;
                hxc_string hxc_l_value2_h937ccac2103a = { 0 };
                switch (hxc_l_locale) {
                  case 0:
                    {
                      hxc_l_value2_h937ccac2103a = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                      if (hxc_string_retain(hxc_l_value2_h937ccac2103a) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      break;
                    }
                  case 1:
                    {
                      hxc_l_value2_h937ccac2103a = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                      if (hxc_string_retain(hxc_l_value2_h937ccac2103a) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      break;
                    }
                  default:
                    {
                      hxc_l_value2_h937ccac2103a = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                      if (hxc_string_retain(hxc_l_value2_h937ccac2103a) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      break;
                    }
                }
                hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n47 = hxc_l_value2_h937ccac2103a;
                hxc_l_tmp_managed_flow_owner_n28 = hxc_l_tmp_managed_flow_carrier_move_result_n47;
                struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n48 = hxc_l_view_h207da185f87f;
                hxc_l_gc_roots[11] = (const void *)hxc_l_tmp_load_result_n48;
                if (hxc_l_tmp_load_result_n48 == NULL)
                {
                  abort();
                }
                hxc_string hxc_l_tmp_load_result_n49 = hxc_l_value1_heafac322c2ff;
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
                if (hxc_string_release(&hxc_l_value1_heafac322c2ff) != HXC_STATUS_OK)
                {
                  abort();
                }
              }
              else
              {
                if (hxc_l_feedback.hxc_strikeHit)
                {
                  hxc_l_gc_roots[12] = (const void *)hxc_l_view_hebe132f9b9be.hxc_presentation;
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_view_h7541fceda422 = hxc_l_view_hebe132f9b9be.hxc_presentation;
                  hxc_string hxc_l_tmp_call_result_n54 = hxc_caxecraft_app_GameplayMessage_gameplayMessageId(5);
                  hxc_l_value1_haea968528bd2 = hxc_l_tmp_call_result_n54;
                  hxc_string hxc_l_value2_h42b78884d79b = { 0 };
                  switch (hxc_l_locale) {
                    case 0:
                      {
                        hxc_l_value2_h42b78884d79b = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                        if (hxc_string_retain(hxc_l_value2_h42b78884d79b) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        break;
                      }
                    case 1:
                      {
                        hxc_l_value2_h42b78884d79b = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                        if (hxc_string_retain(hxc_l_value2_h42b78884d79b) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        break;
                      }
                    default:
                      {
                        hxc_l_value2_h42b78884d79b = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                        if (hxc_string_retain(hxc_l_value2_h42b78884d79b) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        break;
                      }
                  }
                  hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n55 = hxc_l_value2_h42b78884d79b;
                  hxc_l_tmp_managed_flow_owner_n32 = hxc_l_tmp_managed_flow_carrier_move_result_n55;
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n56 = hxc_l_view_h7541fceda422;
                  hxc_l_gc_roots[13] = (const void *)hxc_l_tmp_load_result_n56;
                  if (hxc_l_tmp_load_result_n56 == NULL)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_load_result_n57 = hxc_l_value1_haea968528bd2;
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
                  if (hxc_string_release(&hxc_l_value1_haea968528bd2) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                }
                else
                {
                  if (hxc_l_feedback.hxc_pickedUp)
                  {
                    hxc_l_gc_roots[14] = (const void *)hxc_l_view_hebe132f9b9be.hxc_presentation;
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_view_hac427c25f11a = hxc_l_view_hebe132f9b9be.hxc_presentation;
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
                    hxc_l_value1_h63185d2ad108 = hxc_l_tmp_call_result_n64;
                    hxc_string hxc_l_value2_h49b1eea71155 = { 0 };
                    switch (hxc_l_locale) {
                      case 0:
                        {
                          hxc_l_value2_h49b1eea71155 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                          if (hxc_string_retain(hxc_l_value2_h49b1eea71155) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          break;
                        }
                      case 1:
                        {
                          hxc_l_value2_h49b1eea71155 = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                          if (hxc_string_retain(hxc_l_value2_h49b1eea71155) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          break;
                        }
                      default:
                        {
                          hxc_l_value2_h49b1eea71155 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                          if (hxc_string_retain(hxc_l_value2_h49b1eea71155) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          break;
                        }
                    }
                    hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n65 = hxc_l_value2_h49b1eea71155;
                    hxc_l_tmp_managed_flow_owner_n37 = hxc_l_tmp_managed_flow_carrier_move_result_n65;
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n66 = hxc_l_view_hac427c25f11a;
                    hxc_l_gc_roots[15] = (const void *)hxc_l_tmp_load_result_n66;
                    if (hxc_l_tmp_load_result_n66 == NULL)
                    {
                      abort();
                    }
                    hxc_string hxc_l_tmp_load_result_n67 = hxc_l_value1_h63185d2ad108;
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
                    if (hxc_string_release(&hxc_l_value1_h63185d2ad108) != HXC_STATUS_OK)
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
                        hxc_l_gc_roots[16] = (const void *)hxc_l_view_hebe132f9b9be.hxc_presentation;
                        struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_view_h03a1034db886 = hxc_l_view_hebe132f9b9be.hxc_presentation;
                        hxc_string hxc_l_tmp_call_result_n73 = hxc_caxecraft_app_GameplayMessage_gameplayMessageId(2);
                        hxc_l_value1_ha6dad10c6275 = hxc_l_tmp_call_result_n73;
                        hxc_string hxc_l_value2_h51f588e0e75e = { 0 };
                        switch (hxc_l_locale) {
                          case 0:
                            {
                              hxc_l_value2_h51f588e0e75e = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                              if (hxc_string_retain(hxc_l_value2_h51f588e0e75e) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              break;
                            }
                          case 1:
                            {
                              hxc_l_value2_h51f588e0e75e = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                              if (hxc_string_retain(hxc_l_value2_h51f588e0e75e) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              break;
                            }
                          default:
                            {
                              hxc_l_value2_h51f588e0e75e = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                              if (hxc_string_retain(hxc_l_value2_h51f588e0e75e) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              break;
                            }
                        }
                        hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n74 = hxc_l_value2_h51f588e0e75e;
                        hxc_l_tmp_managed_flow_owner_n41 = hxc_l_tmp_managed_flow_carrier_move_result_n74;
                        struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n75 = hxc_l_view_h03a1034db886;
                        hxc_l_gc_roots[17] = (const void *)hxc_l_tmp_load_result_n75;
                        if (hxc_l_tmp_load_result_n75 == NULL)
                        {
                          abort();
                        }
                        hxc_string hxc_l_tmp_load_result_n76 = hxc_l_value1_ha6dad10c6275;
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
                        if (hxc_string_release(&hxc_l_value1_ha6dad10c6275) != HXC_STATUS_OK)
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
                            hxc_l_gc_roots[18] = (const void *)hxc_l_view_hebe132f9b9be.hxc_presentation;
                            struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_view_hbd1d486ce055 = hxc_l_view_hebe132f9b9be.hxc_presentation;
                            hxc_string hxc_l_tmp_call_result_n83 = hxc_caxecraft_app_GameplayMessage_gameplayMessageId(13);
                            hxc_l_value1_h502c6d6d535c = hxc_l_tmp_call_result_n83;
                            hxc_string hxc_l_value2_h9228317dced5 = { 0 };
                            switch (hxc_l_locale) {
                              case 0:
                                {
                                  hxc_l_value2_h9228317dced5 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                                  if (hxc_string_retain(hxc_l_value2_h9228317dced5) != HXC_STATUS_OK)
                                  {
                                    abort();
                                  }
                                  break;
                                }
                              case 1:
                                {
                                  hxc_l_value2_h9228317dced5 = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                                  if (hxc_string_retain(hxc_l_value2_h9228317dced5) != HXC_STATUS_OK)
                                  {
                                    abort();
                                  }
                                  break;
                                }
                              default:
                                {
                                  hxc_l_value2_h9228317dced5 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                                  if (hxc_string_retain(hxc_l_value2_h9228317dced5) != HXC_STATUS_OK)
                                  {
                                    abort();
                                  }
                                  break;
                                }
                            }
                            hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n84 = hxc_l_value2_h9228317dced5;
                            hxc_l_tmp_managed_flow_owner_n45 = hxc_l_tmp_managed_flow_carrier_move_result_n84;
                            struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n85 = hxc_l_view_hbd1d486ce055;
                            hxc_l_gc_roots[19] = (const void *)hxc_l_tmp_load_result_n85;
                            if (hxc_l_tmp_load_result_n85 == NULL)
                            {
                              abort();
                            }
                            hxc_string hxc_l_tmp_load_result_n86 = hxc_l_value1_h502c6d6d535c;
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
                            if (hxc_string_release(&hxc_l_value1_h502c6d6d535c) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                          }
                        }
                      }
                    }
                    else
                    {
                      if (hxc_l_view_hebe132f9b9be.hxc_character.hxc_aquaticEquipmentVisible)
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
                        if (hxc_l_view_hebe132f9b9be.hxc_interactionPrompt != hxc_caxecraft_app_InteractionPrompt_NoInteractionPrompt)
                        {
                          int32_t hxc_l_tmp_conditional_result_n47 = 0;
                          if (hxc_l_view_hebe132f9b9be.hxc_interactionPrompt == hxc_caxecraft_app_InteractionPrompt_TalkInteractionPrompt)
                          {
                            hxc_l_tmp_conditional_result_n47 = 11;
                          }
                          else
                          {
                            hxc_l_tmp_conditional_result_n47 = 12;
                          }
                          int32_t hxc_l_message = hxc_l_tmp_conditional_result_n47;
                          hxc_l_gc_roots[20] = (const void *)hxc_l_view_hebe132f9b9be.hxc_presentation;
                          struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_view1 = hxc_l_view_hebe132f9b9be.hxc_presentation;
                          hxc_string hxc_l_tmp_call_result_n99 = hxc_caxecraft_app_GameplayMessage_gameplayMessageId(hxc_l_message);
                          hxc_l_value1_he9261ba34151 = hxc_l_tmp_call_result_n99;
                          hxc_string hxc_l_value2_h243bfecf93ad = { 0 };
                          switch (hxc_l_locale) {
                            case 0:
                              {
                                hxc_l_value2_h243bfecf93ad = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                                if (hxc_string_retain(hxc_l_value2_h243bfecf93ad) != HXC_STATUS_OK)
                                {
                                  abort();
                                }
                                break;
                              }
                            case 1:
                              {
                                hxc_l_value2_h243bfecf93ad = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                                if (hxc_string_retain(hxc_l_value2_h243bfecf93ad) != HXC_STATUS_OK)
                                {
                                  abort();
                                }
                                break;
                              }
                            default:
                              {
                                hxc_l_value2_h243bfecf93ad = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                                if (hxc_string_retain(hxc_l_value2_h243bfecf93ad) != HXC_STATUS_OK)
                                {
                                  abort();
                                }
                                break;
                              }
                          }
                          hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n100 = hxc_l_value2_h243bfecf93ad;
                          hxc_l_tmp_managed_flow_owner_n51 = hxc_l_tmp_managed_flow_carrier_move_result_n100;
                          struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n101 = hxc_l_view1;
                          hxc_l_gc_roots[21] = (const void *)hxc_l_tmp_load_result_n101;
                          if (hxc_l_tmp_load_result_n101 == NULL)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_load_result_n102 = hxc_l_value1_he9261ba34151;
                          hxc_string hxc_l_tmp_instance_call_result_n104 = hxc_caxecraft_content_RuntimeLevelPresentation_message(hxc_l_tmp_load_result_n101, hxc_l_tmp_load_result_n102, hxc_l_tmp_managed_flow_owner_n51);
                          if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_l_value = hxc_l_tmp_instance_call_result_n104;
                          if (hxc_l_view_hebe132f9b9be.hxc_promptDevice == 1)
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
                          if (hxc_string_release(&hxc_l_value1_he9261ba34151) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                        }
                        else
                        {
                          hxc_string hxc_l_tmp_string_assignment_replacement_owner_n53 = hxc_l_view_hebe132f9b9be.hxc_companionNotice;
                          if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n53) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n111 = hxc_l_tmp_string_assignment_replacement_owner_n53;
                          if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_l_value = hxc_l_tmp_string_assignment_replacement_owned_load_result_n111;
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
  hxc_string hxc_l_tmp_load_result_n112 = hxc_l_value;
  if (hxc_l_tmp_load_result_n112.data == NULL)
  {
    abort();
  }
  int32_t hxc_l_tmp_string_length_result_n113;
  if (hxc_string_haxe_length(hxc_l_tmp_load_result_n112, &hxc_l_tmp_string_length_result_n113) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_l_tmp_string_length_result_n113 > 0)
  {
    struct hxc_caxecraft_app_HudRectangle hxc_l_tmp_static_call_argument_0_n54 = hxc_l_layout.hxc_action;
    hxc_string hxc_l_tmp_static_call_argument_1_n55 = hxc_l_value;
    int32_t hxc_l_tmp_conditional_result_n56 = 0;
    if (hxc_l_layout.hxc_compact)
    {
      hxc_l_tmp_conditional_result_n56 = 13;
    }
    else
    {
      hxc_l_tmp_conditional_result_n56 = 15;
    }
    int32_t hxc_l_tmp_static_call_argument_2_n57 = hxc_l_tmp_conditional_result_n56;
    struct Color hxc_l_tmp_static_call_argument_3_n58 = hxc_l_noticeColor;
    struct Color hxc_l_tmp_static_call_argument_4_n59 = (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 };
    int32_t hxc_l_tmp_conditional_result_n60 = 0;
    if (hxc_l_layout.hxc_compact)
    {
      hxc_l_tmp_conditional_result_n60 = 31;
    }
    else
    {
      hxc_l_tmp_conditional_result_n60 = 38;
    }
    int32_t hxc_l_tmp_conditional_load_result_n121 = hxc_l_tmp_conditional_result_n60;
    struct hxc_caxecraft_app_HudRectangle hxc_l_tmp_static_call_argument_0_load_result_n122 = hxc_l_tmp_static_call_argument_0_n54;
    hxc_string hxc_l_tmp_static_call_argument_1_load_result_n123 = hxc_l_tmp_static_call_argument_1_n55;
    int32_t hxc_l_tmp_static_call_argument_2_load_result_n124 = hxc_l_tmp_static_call_argument_2_n57;
    struct Color hxc_l_tmp_static_call_argument_3_load_result_n125 = hxc_l_tmp_static_call_argument_3_n58;
    hxc_caxecraft_app_CaxecraftApp_drawNoticePanel(hxc_l_tmp_static_call_argument_0_load_result_n122, hxc_l_tmp_static_call_argument_1_load_result_n123, hxc_l_tmp_static_call_argument_2_load_result_n124, hxc_l_tmp_static_call_argument_3_load_result_n125, hxc_l_tmp_static_call_argument_4_n59, hxc_l_tmp_conditional_load_result_n121);
  }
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
          struct Color hxc_l_this1_hdf9a2b6ff5f4 = (struct Color){ .r = 164, .g = 235, .b = 246, .a = 255 };
          int32_t hxc_l_tmp_load_result_n14 = hxc_l_startX;
          int32_t hxc_l_tmp_load_result_n15 = hxc_l_bubble;
          int32_t hxc_l_tmp_load_result_n16 = hxc_l_y;
          float hxc_l_tmp_load_result_n17 = hxc_l_radius;
          DrawCircle((int32_t)hxc_i32_add_wrapping(hxc_l_tmp_load_result_n14, hxc_i32_multiply_wrapping(hxc_l_tmp_load_result_n15, 18)), (int32_t)hxc_l_tmp_load_result_n16, hxc_l_tmp_load_result_n17, hxc_l_this1_hdf9a2b6ff5f4);
          break;
        }
      case hxc_caxecraft_app_HudBreathGlyph_DepletedBreath:
        {
          struct Color hxc_l_this1_hf605df1773a0 = (struct Color){ .r = 49, .g = 82, .b = 103, .a = 210 };
          int32_t hxc_l_tmp_load_result_n20 = hxc_l_startX;
          int32_t hxc_l_tmp_load_result_n21 = hxc_l_bubble;
          int32_t hxc_l_tmp_load_result_n22 = hxc_l_y;
          DrawRectangleLines((int32_t)hxc_i32_subtract_wrapping(hxc_i32_add_wrapping(hxc_l_tmp_load_result_n20, hxc_i32_multiply_wrapping(hxc_l_tmp_load_result_n21, 18)), 6), (int32_t)hxc_i32_subtract_wrapping(hxc_l_tmp_load_result_n22, 6), (int32_t)12, (int32_t)12, hxc_l_this1_hf605df1773a0);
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

void hxc_caxecraft_app_CaxecraftApp_drawConversation(struct hxc_caxecraft_app_HudView hxc_l_view, struct hxc_caxecraft_app_HudResources hxc_l_resources, struct hxc_caxecraft_app_RuntimeTextureAtlasCatalog *hxc_l_runtimeTextures, struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_uiCatalog, int32_t hxc_l_locale, int32_t hxc_l_width_h00c17fc968c2, int32_t hxc_l_height_h7cb09c23839c, struct Color hxc_l_color)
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
  hxc_string hxc_l_source_hf60f35fe928c = { 0 };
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
  struct hxc_caxecraft_app_HudModalLayout hxc_l_tmp_call_result_n6 = hxc_caxecraft_app_HudLayout_hudModalLayout(hxc_l_width_h00c17fc968c2, hxc_l_height_h7cb09c23839c, false);
  struct hxc_caxecraft_app_HudModalLayout hxc_l_layout = hxc_l_tmp_call_result_n6;
  struct hxc_caxecraft_app_HudRectangle hxc_l_panel = hxc_l_layout.hxc_conversation;
  struct hxc_caxecraft_app_HudRectangle hxc_l_portrait = hxc_l_layout.hxc_conversationPortrait;
  struct hxc_caxecraft_app_HudRectangle hxc_l_textArea = hxc_l_layout.hxc_conversationText;
  struct hxc_caxecraft_app_HudRectangle hxc_l_help = hxc_l_layout.hxc_conversationHelp;
  int32_t hxc_l_x_hf675a4134a43 = hxc_l_panel.hxc_x;
  int32_t hxc_l_y_h8ef3ba8c779d = hxc_l_panel.hxc_y;
  int32_t hxc_l_width_h0c25c8fff34b = hxc_l_panel.hxc_width;
  int32_t hxc_l_height_h1b4e95284441 = hxc_l_panel.hxc_height;
  struct Color hxc_l_this1_hd24f66f75828 = (struct Color){ .r = 15, .g = 27, .b = 39, .a = 220 };
  int32_t hxc_l_tmp_load_result_n16 = hxc_l_x_hf675a4134a43;
  int32_t hxc_l_tmp_load_result_n17 = hxc_l_y_h8ef3ba8c779d;
  int32_t hxc_l_tmp_load_result_n18 = hxc_l_width_h0c25c8fff34b;
  int32_t hxc_l_tmp_load_result_n19 = hxc_l_height_h1b4e95284441;
  DrawRectangle((int32_t)hxc_l_tmp_load_result_n16, (int32_t)hxc_l_tmp_load_result_n17, (int32_t)hxc_l_tmp_load_result_n18, (int32_t)hxc_l_tmp_load_result_n19, hxc_l_this1_hd24f66f75828);
  int32_t hxc_l_x_ha55c099a1bbd = hxc_l_panel.hxc_x;
  int32_t hxc_l_y_hedd2458f81c8 = hxc_l_panel.hxc_y;
  int32_t hxc_l_width_h2f110cd1ca3c = hxc_l_panel.hxc_width;
  int32_t hxc_l_height_hf0fab637cd08 = hxc_l_panel.hxc_height;
  struct Color hxc_l_this1_h2f0954a6f80f = (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 };
  int32_t hxc_l_tmp_load_result_n26 = hxc_l_x_ha55c099a1bbd;
  int32_t hxc_l_tmp_load_result_n27 = hxc_l_y_hedd2458f81c8;
  int32_t hxc_l_tmp_load_result_n28 = hxc_l_width_h2f110cd1ca3c;
  int32_t hxc_l_tmp_load_result_n29 = hxc_l_height_hf0fab637cd08;
  DrawRectangleLines((int32_t)hxc_l_tmp_load_result_n26, (int32_t)hxc_l_tmp_load_result_n27, (int32_t)hxc_l_tmp_load_result_n28, (int32_t)hxc_l_tmp_load_result_n29, hxc_l_this1_h2f0954a6f80f);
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
    int32_t hxc_l_x_h2b00b62cc713 = hxc_l_portrait.hxc_x;
    int32_t hxc_l_y_hdd909190520c = hxc_l_portrait.hxc_y;
    int32_t hxc_l_width_hb5cbd0e1e034 = hxc_l_portrait.hxc_width;
    int32_t hxc_l_height_h27202c4a50a8 = hxc_l_portrait.hxc_height;
    struct Color hxc_l_this1_h1538b918e4c9 = (struct Color){ .r = 126, .g = 190, .b = 201, .a = 255 };
    int32_t hxc_l_tmp_load_result_n56 = hxc_l_x_h2b00b62cc713;
    int32_t hxc_l_tmp_load_result_n57 = hxc_l_y_hdd909190520c;
    int32_t hxc_l_tmp_load_result_n58 = hxc_l_width_hb5cbd0e1e034;
    int32_t hxc_l_tmp_load_result_n59 = hxc_l_height_h27202c4a50a8;
    DrawRectangle((int32_t)hxc_l_tmp_load_result_n56, (int32_t)hxc_l_tmp_load_result_n57, (int32_t)hxc_l_tmp_load_result_n58, (int32_t)hxc_l_tmp_load_result_n59, hxc_l_this1_h1538b918e4c9);
    int32_t hxc_l_x_hb75f88f92bc1 = hxc_l_portrait.hxc_x;
    int32_t hxc_l_y_h81a4f8b2b97d = hxc_l_portrait.hxc_y;
    int32_t hxc_l_width_h7fd5f9b0e10b = hxc_l_portrait.hxc_width;
    int32_t hxc_l_height_h0b622537eb5f = hxc_l_portrait.hxc_height;
    struct Color hxc_l_this1_h5a8ac192b6f5 = (struct Color){ .r = 228, .g = 239, .b = 227, .a = 255 };
    int32_t hxc_l_tmp_load_result_n66 = hxc_l_x_hb75f88f92bc1;
    int32_t hxc_l_tmp_load_result_n67 = hxc_l_y_h81a4f8b2b97d;
    int32_t hxc_l_tmp_load_result_n68 = hxc_l_width_h7fd5f9b0e10b;
    int32_t hxc_l_tmp_load_result_n69 = hxc_l_height_h0b622537eb5f;
    DrawRectangleLines((int32_t)hxc_l_tmp_load_result_n66, (int32_t)hxc_l_tmp_load_result_n67, (int32_t)hxc_l_tmp_load_result_n68, (int32_t)hxc_l_tmp_load_result_n69, hxc_l_this1_h5a8ac192b6f5);
  }
  bool hxc_l_tmp_string_null_equality_result_n40 = hxc_l_view.hxc_conversationSpeaker.data == NULL;
  if (hxc_l_tmp_string_null_equality_result_n40)
  {
    int32_t hxc_l_x_h0315e8b061b4 = hxc_l_textArea.hxc_x;
    int32_t hxc_l_y_hdc00329d22e5 = hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 18);
    struct Color hxc_l_this1_h01e4f3c2f583 = (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 };
    if (hxc_l_uiCatalog == NULL)
    {
      abort();
    }
    hxc_string hxc_l_tmp_instance_call_result_n76 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_locale, (hxc_string){ (const uint8_t *)"conversation_narrator", 21, true, NULL });
    hxc_l_tmp_cstring_arg_owner_owner_n44 = hxc_l_tmp_instance_call_result_n76;
    hxc_string hxc_l_tmp_cstring_arg_owner_borrow_result_n77 = hxc_l_tmp_cstring_arg_owner_owner_n44;
    int32_t hxc_l_tmp_load_result_n78 = hxc_l_x_h0315e8b061b4;
    int32_t hxc_l_tmp_load_result_n79 = hxc_l_y_hdc00329d22e5;
    struct Color hxc_l_tmp_load_result_n80 = hxc_l_this1_h01e4f3c2f583;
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
    int32_t hxc_l_x_h41ba94201230 = hxc_l_textArea.hxc_x;
    int32_t hxc_l_y_h49f2abfe2933 = hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 18);
    struct Color hxc_l_this1_hec9f18b23d9c = (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 };
    hxc_string hxc_l_tmp_load_result_n91 = hxc_l_text;
    int32_t hxc_l_tmp_load_result_n92 = hxc_l_x_h41ba94201230;
    int32_t hxc_l_tmp_load_result_n93 = hxc_l_y_h49f2abfe2933;
    struct Color hxc_l_tmp_load_result_n94 = hxc_l_this1_hec9f18b23d9c;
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
  hxc_string hxc_l_source_h23e1226b90a3 = { 0 };
  switch (hxc_l_locale) {
    case 0:
      {
        hxc_l_source_h23e1226b90a3 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
        if (hxc_string_retain(hxc_l_source_h23e1226b90a3) != HXC_STATUS_OK)
        {
          abort();
        }
        break;
      }
    case 1:
      {
        hxc_l_source_h23e1226b90a3 = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
        if (hxc_string_retain(hxc_l_source_h23e1226b90a3) != HXC_STATUS_OK)
        {
          abort();
        }
        break;
      }
    default:
      {
        hxc_l_source_h23e1226b90a3 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
        if (hxc_string_retain(hxc_l_source_h23e1226b90a3) != HXC_STATUS_OK)
        {
          abort();
        }
        break;
      }
  }
  hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n100 = hxc_l_source_h23e1226b90a3;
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
  hxc_l_source_hf60f35fe928c = hxc_l_tmp_instance_call_result_n105;
  struct hxc_optional_caxecraft_app_ConversationState hxc_l_tmp_load_result_n106 = hxc_l_conversation;
  if (!hxc_l_tmp_load_result_n106.hxc_has_value)
  {
    abort();
  }
  hxc_string hxc_l_tmp_load_result_n109 = hxc_l_source_hf60f35fe928c;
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
    hxc_string hxc_l_tmp_load_result_n114 = hxc_l_source_hf60f35fe928c;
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
  hxc_string hxc_l_tmp_load_result_n117 = hxc_l_source_hf60f35fe928c;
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
  hxc_string hxc_l_tmp_static_call_argument_0_n63 = hxc_l_source_hf60f35fe928c;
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
  int32_t hxc_l_x_h76be3e724410 = hxc_i32_subtract_wrapping(hxc_i32_add_wrapping(hxc_l_tmp_record_field_load_result_n162, hxc_l_panel.hxc_width), 52);
  int32_t hxc_l_y_h0db96dfac8e4 = hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 18);
  int32_t hxc_l_tmp_load_result_n165 = hxc_l_x_h76be3e724410;
  int32_t hxc_l_tmp_load_result_n166 = hxc_l_y_h0db96dfac8e4;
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
  int32_t hxc_l_x_h1af74573ceb1 = hxc_l_help.hxc_x;
  int32_t hxc_l_y_h52ba177457eb = hxc_l_help.hxc_y;
  if (hxc_l_uiCatalog == NULL)
  {
    abort();
  }
  hxc_string hxc_l_tmp_instance_call_result_n178 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_locale, hxc_l_message);
  hxc_l_tmp_cstring_arg_owner_owner_n77 = hxc_l_tmp_instance_call_result_n178;
  hxc_string hxc_l_tmp_cstring_arg_owner_borrow_result_n179 = hxc_l_tmp_cstring_arg_owner_owner_n77;
  int32_t hxc_l_tmp_load_result_n180 = hxc_l_x_h1af74573ceb1;
  int32_t hxc_l_tmp_load_result_n181 = hxc_l_y_h52ba177457eb;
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
  if (hxc_string_release(&hxc_l_source_hf60f35fe928c) != HXC_STATUS_OK)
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

void hxc_caxecraft_app_CaxecraftApp_drawDefeat(struct hxc_caxecraft_app_HudView hxc_l_view, struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_uiCatalog, int32_t hxc_l_width_hc537b088b375, int32_t hxc_l_height_h7b0268d9a8d3, struct Color hxc_l_color)
{
  const void *volatile hxc_l_gc_roots[2] = { NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_view.hxc_presentation;
  hxc_l_gc_roots[1] = (const void *)hxc_l_uiCatalog;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 2, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  struct hxc_caxecraft_app_HudModalLayout hxc_l_tmp_call_result_n0 = hxc_caxecraft_app_HudLayout_hudModalLayout(hxc_l_width_hc537b088b375, hxc_l_height_h7b0268d9a8d3, false);
  struct hxc_caxecraft_app_HudRectangle hxc_l_panel = hxc_l_tmp_call_result_n0.hxc_defeat;
  int32_t hxc_l_x_h4be98d707b9c = hxc_l_panel.hxc_x;
  int32_t hxc_l_y_h9c2a935b2fa9 = hxc_l_panel.hxc_y;
  int32_t hxc_l_width_h5049902da68f = hxc_l_panel.hxc_width;
  int32_t hxc_l_height_hee4d1acec9e4 = hxc_l_panel.hxc_height;
  struct Color hxc_l_this1_hffbe8ebbb74e = (struct Color){ .r = 15, .g = 27, .b = 39, .a = 220 };
  int32_t hxc_l_tmp_load_result_n7 = hxc_l_x_h4be98d707b9c;
  int32_t hxc_l_tmp_load_result_n8 = hxc_l_y_h9c2a935b2fa9;
  int32_t hxc_l_tmp_load_result_n9 = hxc_l_width_h5049902da68f;
  int32_t hxc_l_tmp_load_result_n10 = hxc_l_height_hee4d1acec9e4;
  DrawRectangle((int32_t)hxc_l_tmp_load_result_n7, (int32_t)hxc_l_tmp_load_result_n8, (int32_t)hxc_l_tmp_load_result_n9, (int32_t)hxc_l_tmp_load_result_n10, hxc_l_this1_hffbe8ebbb74e);
  int32_t hxc_l_x_h2c36bdb60c71 = hxc_l_panel.hxc_x;
  int32_t hxc_l_y_ha7ca0aec5a06 = hxc_l_panel.hxc_y;
  int32_t hxc_l_width_hc7215d2b766b = hxc_l_panel.hxc_width;
  int32_t hxc_l_height_h4b77f0eeee6a = hxc_l_panel.hxc_height;
  struct Color hxc_l_this1_heb7f23e1d294 = (struct Color){ .r = 218, .g = 65, .b = 72, .a = 255 };
  int32_t hxc_l_tmp_load_result_n17 = hxc_l_x_h2c36bdb60c71;
  int32_t hxc_l_tmp_load_result_n18 = hxc_l_y_ha7ca0aec5a06;
  int32_t hxc_l_tmp_load_result_n19 = hxc_l_width_hc7215d2b766b;
  int32_t hxc_l_tmp_load_result_n20 = hxc_l_height_h4b77f0eeee6a;
  DrawRectangleLines((int32_t)hxc_l_tmp_load_result_n17, (int32_t)hxc_l_tmp_load_result_n18, (int32_t)hxc_l_tmp_load_result_n19, (int32_t)hxc_l_tmp_load_result_n20, hxc_l_this1_heb7f23e1d294);
  int32_t hxc_l_x_hea365d116454 = hxc_i32_add_wrapping(hxc_l_panel.hxc_x, 28);
  int32_t hxc_l_y_h53870375f4c9 = hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 32);
  if (hxc_l_uiCatalog == NULL)
  {
    abort();
  }
  hxc_string hxc_l_tmp_instance_call_result_n25 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_view.hxc_locale, (hxc_string){ (const uint8_t *)"player_fallen", 13, true, NULL });
  hxc_string hxc_l_tmp_cstring_arg_owner_owner_n18 = hxc_l_tmp_instance_call_result_n25;
  hxc_string hxc_l_tmp_cstring_arg_owner_borrow_result_n26 = hxc_l_tmp_cstring_arg_owner_owner_n18;
  int32_t hxc_l_tmp_load_result_n27 = hxc_l_x_hea365d116454;
  int32_t hxc_l_tmp_load_result_n28 = hxc_l_y_h53870375f4c9;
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
  int32_t hxc_l_x_h7bb2d402f7b4 = hxc_i32_add_wrapping(hxc_l_panel.hxc_x, 28);
  int32_t hxc_l_y_he69d5235be8a = hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 84);
  struct Color hxc_l_this1_hf1543441b6a0 = (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 };
  int32_t hxc_l_tmp_load_result_n36 = hxc_l_locale;
  hxc_string hxc_l_tmp_instance_call_result_n38 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_tmp_load_result_n36, hxc_l_message);
  hxc_string hxc_l_tmp_cstring_arg_owner_owner_n24 = hxc_l_tmp_instance_call_result_n38;
  hxc_string hxc_l_tmp_cstring_arg_owner_borrow_result_n39 = hxc_l_tmp_cstring_arg_owner_owner_n24;
  int32_t hxc_l_tmp_load_result_n40 = hxc_l_x_h7bb2d402f7b4;
  int32_t hxc_l_tmp_load_result_n41 = hxc_l_y_he69d5235be8a;
  struct Color hxc_l_tmp_load_result_n42 = hxc_l_this1_hf1543441b6a0;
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
  int32_t hxc_l_x_h3155249b3614 = hxc_l_panel.hxc_x;
  int32_t hxc_l_y_h1861ffd7b09d = hxc_l_panel.hxc_y;
  int32_t hxc_l_width_ha9cee07d41bf = hxc_l_panel.hxc_width;
  int32_t hxc_l_height_h62ee1c1f82cd = hxc_l_panel.hxc_height;
  struct Color hxc_l_this1_hda51b0fae7d0 = (struct Color){ .r = 15, .g = 27, .b = 39, .a = 220 };
  int32_t hxc_l_tmp_load_result_n7 = hxc_l_x_h3155249b3614;
  int32_t hxc_l_tmp_load_result_n8 = hxc_l_y_h1861ffd7b09d;
  int32_t hxc_l_tmp_load_result_n9 = hxc_l_width_ha9cee07d41bf;
  int32_t hxc_l_tmp_load_result_n10 = hxc_l_height_h62ee1c1f82cd;
  DrawRectangle((int32_t)hxc_l_tmp_load_result_n7, (int32_t)hxc_l_tmp_load_result_n8, (int32_t)hxc_l_tmp_load_result_n9, (int32_t)hxc_l_tmp_load_result_n10, hxc_l_this1_hda51b0fae7d0);
  int32_t hxc_l_x_hb106240a533c = hxc_l_panel.hxc_x;
  int32_t hxc_l_y_h9e9adb0fbe25 = hxc_l_panel.hxc_y;
  int32_t hxc_l_width_h7cbc3b0818b6 = hxc_l_panel.hxc_width;
  int32_t hxc_l_height_hf8f1c9462ad6 = hxc_l_panel.hxc_height;
  struct Color hxc_l_this1_h987d07e7578c = (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 };
  int32_t hxc_l_tmp_load_result_n17 = hxc_l_x_hb106240a533c;
  int32_t hxc_l_tmp_load_result_n18 = hxc_l_y_h9e9adb0fbe25;
  int32_t hxc_l_tmp_load_result_n19 = hxc_l_width_h7cbc3b0818b6;
  int32_t hxc_l_tmp_load_result_n20 = hxc_l_height_hf8f1c9462ad6;
  DrawRectangleLines((int32_t)hxc_l_tmp_load_result_n17, (int32_t)hxc_l_tmp_load_result_n18, (int32_t)hxc_l_tmp_load_result_n19, (int32_t)hxc_l_tmp_load_result_n20, hxc_l_this1_h987d07e7578c);
  int32_t hxc_l_x_h5d644e677bbf = hxc_i32_add_wrapping(hxc_l_panel.hxc_x, 10);
  int32_t hxc_l_y_h9e4f8f4afdc7 = hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 8);
  if (hxc_l_uiCatalog == NULL)
  {
    abort();
  }
  hxc_string hxc_l_tmp_instance_call_result_n24 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_locale, (hxc_string){ (const uint8_t *)"debug_visible", 13, true, NULL });
  hxc_string hxc_l_tmp_cstring_arg_owner_owner_n19 = hxc_l_tmp_instance_call_result_n24;
  hxc_string hxc_l_tmp_cstring_arg_owner_borrow_result_n25 = hxc_l_tmp_cstring_arg_owner_owner_n19;
  int32_t hxc_l_tmp_load_result_n26 = hxc_l_x_h5d644e677bbf;
  int32_t hxc_l_tmp_load_result_n27 = hxc_l_y_h9e4f8f4afdc7;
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
  int32_t hxc_l_x_h8bc55626e2ed = hxc_i32_add_wrapping(hxc_l_panel.hxc_x, 162);
  int32_t hxc_l_y_h73a10a4e2fad = hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 8);
  hxc_string hxc_l_tmp_instance_call_result_n35 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_locale, (hxc_string){ (const uint8_t *)"debug_draws", 11, true, NULL });
  hxc_string hxc_l_tmp_cstring_arg_owner_owner_n22 = hxc_l_tmp_instance_call_result_n35;
  hxc_string hxc_l_tmp_cstring_arg_owner_borrow_result_n36 = hxc_l_tmp_cstring_arg_owner_owner_n22;
  int32_t hxc_l_tmp_load_result_n37 = hxc_l_x_h8bc55626e2ed;
  int32_t hxc_l_tmp_load_result_n38 = hxc_l_y_h73a10a4e2fad;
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
  int32_t hxc_l_x_h4ed3ee2717a7 = hxc_i32_add_wrapping(hxc_l_panel.hxc_x, 10);
  int32_t hxc_l_y_h3b904ad400cb = hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 32);
  hxc_string hxc_l_tmp_instance_call_result_n46 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_locale, (hxc_string){ (const uint8_t *)"debug_frame", 11, true, NULL });
  hxc_string hxc_l_tmp_cstring_arg_owner_owner_n25 = hxc_l_tmp_instance_call_result_n46;
  hxc_string hxc_l_tmp_cstring_arg_owner_borrow_result_n47 = hxc_l_tmp_cstring_arg_owner_owner_n25;
  int32_t hxc_l_tmp_load_result_n48 = hxc_l_x_h4ed3ee2717a7;
  int32_t hxc_l_tmp_load_result_n49 = hxc_l_y_h3b904ad400cb;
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
  int32_t hxc_l_x_h5c1a97575384 = hxc_i32_add_wrapping(hxc_l_panel.hxc_x, 164);
  int32_t hxc_l_y_hd13d8159c899 = hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 32);
  hxc_string hxc_l_tmp_instance_call_result_n56 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_locale, (hxc_string){ (const uint8_t *)"debug_tick", 10, true, NULL });
  hxc_string hxc_l_tmp_cstring_arg_owner_owner_n28 = hxc_l_tmp_instance_call_result_n56;
  hxc_string hxc_l_tmp_cstring_arg_owner_borrow_result_n57 = hxc_l_tmp_cstring_arg_owner_owner_n28;
  int32_t hxc_l_tmp_load_result_n58 = hxc_l_x_h5c1a97575384;
  int32_t hxc_l_tmp_load_result_n59 = hxc_l_y_hd13d8159c899;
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

void hxc_caxecraft_app_CaxecraftApp_drawEnemyAlert(struct hxc_caxecraft_app_HudView hxc_l_view_h3bfabb1cdddc, struct hxc_caxecraft_app_HudLayout hxc_l_layout, int32_t hxc_l_locale, struct Color hxc_l_color)
{
  const void *volatile hxc_l_gc_roots[3] = { NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_view_h3bfabb1cdddc.hxc_presentation;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 3, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_value_h3042dae325ca = { 0 };
  hxc_string hxc_l_value_h07694a444820 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n9 = { 0 };
  int32_t hxc_l_message = 7;
  struct Color hxc_l_border = (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 };
  switch (hxc_l_view_h3bfabb1cdddc.hxc_enemyAlert) {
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
  hxc_l_gc_roots[1] = (const void *)hxc_l_view_h3bfabb1cdddc.hxc_presentation;
  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_view_hc580409f3072 = hxc_l_view_h3bfabb1cdddc.hxc_presentation;
  hxc_string hxc_l_tmp_call_result_n6 = hxc_caxecraft_app_GameplayMessage_gameplayMessageId(hxc_l_message);
  hxc_l_value_h07694a444820 = hxc_l_tmp_call_result_n6;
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
  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n8 = hxc_l_view_hc580409f3072;
  hxc_l_gc_roots[2] = (const void *)hxc_l_tmp_load_result_n8;
  if (hxc_l_tmp_load_result_n8 == NULL)
  {
    abort();
  }
  hxc_string hxc_l_tmp_load_result_n9 = hxc_l_value_h07694a444820;
  hxc_string hxc_l_tmp_instance_call_result_n11 = hxc_caxecraft_content_RuntimeLevelPresentation_message(hxc_l_tmp_load_result_n8, hxc_l_tmp_load_result_n9, hxc_l_tmp_managed_flow_owner_n9);
  hxc_l_value_h3042dae325ca = hxc_l_tmp_instance_call_result_n11;
  hxc_string hxc_l_tmp_load_result_n12 = hxc_l_value_h3042dae325ca;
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
    if (hxc_string_release(&hxc_l_value_h3042dae325ca) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n9) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_value_h07694a444820) != HXC_STATUS_OK)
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
  hxc_string hxc_l_tmp_static_call_argument_1_n12 = hxc_l_value_h3042dae325ca;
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
  hxc_caxecraft_app_CaxecraftApp_drawNoticePanel(hxc_l_tmp_static_call_argument_0_load_result_n21, hxc_l_tmp_static_call_argument_1_load_result_n22, hxc_l_tmp_static_call_argument_2_load_result_n23, hxc_l_tmp_static_call_argument_3_load_result_n24, hxc_l_tmp_static_call_argument_4_n16, hxc_l_tmp_conditional_load_result_n20);
  if (hxc_string_release(&hxc_l_value_h3042dae325ca) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n9) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_string_release(&hxc_l_value_h07694a444820) != HXC_STATUS_OK)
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
        int32_t hxc_l_y_h1e28f0776181 = hxc_i32_add_wrapping(hxc_l_layout.hxc_health.hxc_y, 4);
        int32_t hxc_l_width_h852184939ce3 = hxc_i32_subtract_wrapping(hxc_l_layout.hxc_heartSize, 8);
        int32_t hxc_l_height_h147379500232 = hxc_i32_subtract_wrapping(hxc_l_layout.hxc_heartSize, 12);
        struct Color hxc_l_this1_h716355ff29b8 = (struct Color){ .r = 218, .g = 65, .b = 72, .a = 255 };
        int32_t hxc_l_tmp_load_result_n31 = hxc_l_x;
        int32_t hxc_l_tmp_load_result_n32 = hxc_l_y_h1e28f0776181;
        int32_t hxc_l_tmp_load_result_n33 = hxc_l_width_h852184939ce3;
        int32_t hxc_l_tmp_load_result_n34 = hxc_l_height_h147379500232;
        DrawRectangle((int32_t)hxc_l_tmp_load_result_n31, (int32_t)hxc_l_tmp_load_result_n32, (int32_t)hxc_l_tmp_load_result_n33, (int32_t)hxc_l_tmp_load_result_n34, hxc_l_this1_h716355ff29b8);
      }
      else
      {
        int32_t hxc_l_y_h16669888d9ab = hxc_i32_add_wrapping(hxc_l_layout.hxc_health.hxc_y, 4);
        int32_t hxc_l_width_h90196b2b3bdc = hxc_i32_subtract_wrapping(hxc_l_layout.hxc_heartSize, 8);
        int32_t hxc_l_height_hfaab7a6471e7 = hxc_i32_subtract_wrapping(hxc_l_layout.hxc_heartSize, 12);
        struct Color hxc_l_this1_he5d8be999c1a = (struct Color){ .r = 228, .g = 239, .b = 227, .a = 255 };
        int32_t hxc_l_tmp_load_result_n41 = hxc_l_x;
        int32_t hxc_l_tmp_load_result_n42 = hxc_l_y_h16669888d9ab;
        int32_t hxc_l_tmp_load_result_n43 = hxc_l_width_h90196b2b3bdc;
        int32_t hxc_l_tmp_load_result_n44 = hxc_l_height_hfaab7a6471e7;
        DrawRectangleLines((int32_t)hxc_l_tmp_load_result_n41, (int32_t)hxc_l_tmp_load_result_n42, (int32_t)hxc_l_tmp_load_result_n43, (int32_t)hxc_l_tmp_load_result_n44, hxc_l_this1_he5d8be999c1a);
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
        if (hxc_l_view.hxc_debugMetricsVisible)
        {
          struct hxc_caxecraft_app_HudLayout hxc_l_tmp_load_result_n89 = hxc_l_layout;
          int32_t hxc_l_tmp_load_result_n90 = hxc_l_locale;
          hxc_caxecraft_app_CaxecraftApp_drawDiagnostics(hxc_l_view, hxc_l_tmp_load_result_n89, hxc_l_uiCatalog, hxc_l_tmp_load_result_n90, hxc_l_text);
        }
        if (hxc_l_vitals.hxc_safeTicks > 15)
        {
          struct Color hxc_l_this1 = (struct Color){ .r = 218, .g = 65, .b = 72, .a = 255 };
          int32_t hxc_l_tmp_load_result_n94 = hxc_l_width;
          int32_t hxc_l_tmp_load_result_n95 = hxc_l_height;
          DrawRectangleLines((int32_t)4, (int32_t)4, (int32_t)hxc_i32_subtract_wrapping(hxc_l_tmp_load_result_n94, 8), (int32_t)hxc_i32_subtract_wrapping(hxc_l_tmp_load_result_n95, 8), hxc_l_this1);
        }
        break;
      }
    case hxc_caxecraft_app_HudReplacementState_ConversationHud:
      {
        int32_t hxc_l_tmp_load_result_n97 = hxc_l_locale;
        int32_t hxc_l_tmp_load_result_n98 = hxc_l_width;
        int32_t hxc_l_tmp_load_result_n99 = hxc_l_height;
        hxc_caxecraft_app_CaxecraftApp_drawConversation(hxc_l_view, hxc_l_resources, hxc_l_runtimeTextures, hxc_l_uiCatalog, hxc_l_tmp_load_result_n97, hxc_l_tmp_load_result_n98, hxc_l_tmp_load_result_n99, hxc_l_text);
        break;
      }
    case hxc_caxecraft_app_HudReplacementState_PausedHud:
      {
        int32_t hxc_l_tmp_load_result_n101 = hxc_l_width;
        int32_t hxc_l_tmp_load_result_n102 = hxc_l_height;
        hxc_caxecraft_app_CaxecraftApp_drawPause(hxc_l_view, hxc_l_uiCatalog, hxc_l_tmp_load_result_n101, hxc_l_tmp_load_result_n102, hxc_l_text);
        break;
      }
    case hxc_caxecraft_app_HudReplacementState_DefeatedHud:
      {
        int32_t hxc_l_tmp_load_result_n104 = hxc_l_width;
        int32_t hxc_l_tmp_load_result_n105 = hxc_l_height;
        hxc_caxecraft_app_CaxecraftApp_drawDefeat(hxc_l_view, hxc_l_uiCatalog, hxc_l_tmp_load_result_n104, hxc_l_tmp_load_result_n105, hxc_l_text);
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

void hxc_caxecraft_app_CaxecraftApp_drawNoticePanel(struct hxc_caxecraft_app_HudRectangle hxc_l_panel, hxc_string hxc_l_value, int32_t hxc_l_fontSize, struct Color hxc_l_color, struct Color hxc_l_border, int32_t hxc_l_maximumCharacters)
{
  int32_t hxc_l_x = hxc_l_panel.hxc_x;
  int32_t hxc_l_y_h04a85cdea06f = hxc_l_panel.hxc_y;
  int32_t hxc_l_width_hfc908bbea26f = hxc_l_panel.hxc_width;
  int32_t hxc_l_height_hbef6ddefef98 = hxc_l_panel.hxc_height;
  struct Color hxc_l_this1 = (struct Color){ .r = 15, .g = 27, .b = 39, .a = 220 };
  int32_t hxc_l_tmp_load_result_n5 = hxc_l_x;
  int32_t hxc_l_tmp_load_result_n6 = hxc_l_y_h04a85cdea06f;
  int32_t hxc_l_tmp_load_result_n7 = hxc_l_width_hfc908bbea26f;
  int32_t hxc_l_tmp_load_result_n8 = hxc_l_height_hbef6ddefef98;
  DrawRectangle((int32_t)hxc_l_tmp_load_result_n5, (int32_t)hxc_l_tmp_load_result_n6, (int32_t)hxc_l_tmp_load_result_n7, (int32_t)hxc_l_tmp_load_result_n8, hxc_l_this1);
  int32_t hxc_l_y_hbf0a02cc77fc = hxc_l_panel.hxc_y;
  int32_t hxc_l_width_h985d0dc76ddc = hxc_l_panel.hxc_width;
  int32_t hxc_l_height_he075e0b490e7 = hxc_l_panel.hxc_height;
  int32_t hxc_l_tmp_load_result_n14 = hxc_l_y_hbf0a02cc77fc;
  int32_t hxc_l_tmp_load_result_n15 = hxc_l_width_h985d0dc76ddc;
  DrawRectangleLines((int32_t)hxc_l_panel.hxc_x, (int32_t)hxc_l_tmp_load_result_n14, (int32_t)hxc_l_tmp_load_result_n15, (int32_t)hxc_l_height_he075e0b490e7, hxc_l_border);
  hxc_caxecraft_app_CaxecraftApp_drawWrappedText(hxc_l_value, hxc_i32_add_wrapping(hxc_l_panel.hxc_x, 12), hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 9), hxc_l_fontSize, hxc_l_maximumCharacters, hxc_i32_add_wrapping(hxc_l_fontSize, 2), 2, hxc_l_color);
  return;
}

void hxc_caxecraft_app_CaxecraftApp_drawObjective(struct hxc_caxecraft_app_HudLayout hxc_l_layout, hxc_string hxc_l_levelLabel, hxc_string hxc_l_objectiveTitle, struct Texture hxc_l_hudTexture, bool hxc_l_hudTextureReady, struct Color hxc_l_color)
{
  struct hxc_caxecraft_app_HudRectangle hxc_l_panel = hxc_l_layout.hxc_objective;
  int32_t hxc_l_x_h38efeffed649 = hxc_l_panel.hxc_x;
  int32_t hxc_l_y_h72f8519f9ffd = hxc_l_panel.hxc_y;
  int32_t hxc_l_width_hd8ddb9ef2819 = hxc_l_panel.hxc_width;
  int32_t hxc_l_height_h573578fadcd2 = hxc_l_panel.hxc_height;
  struct Color hxc_l_this1_ha1a2d97f58ee = (struct Color){ .r = 15, .g = 27, .b = 39, .a = 220 };
  int32_t hxc_l_tmp_load_result_n6 = hxc_l_x_h38efeffed649;
  int32_t hxc_l_tmp_load_result_n7 = hxc_l_y_h72f8519f9ffd;
  int32_t hxc_l_tmp_load_result_n8 = hxc_l_width_hd8ddb9ef2819;
  int32_t hxc_l_tmp_load_result_n9 = hxc_l_height_h573578fadcd2;
  DrawRectangle((int32_t)hxc_l_tmp_load_result_n6, (int32_t)hxc_l_tmp_load_result_n7, (int32_t)hxc_l_tmp_load_result_n8, (int32_t)hxc_l_tmp_load_result_n9, hxc_l_this1_ha1a2d97f58ee);
  int32_t hxc_l_x_h1bb803d532ef = hxc_l_panel.hxc_x;
  int32_t hxc_l_y_h2fd64b066d9c = hxc_l_panel.hxc_y;
  int32_t hxc_l_width_h0b9a7bbe06b2 = hxc_l_panel.hxc_width;
  int32_t hxc_l_height_hd264ad1ac386 = hxc_l_panel.hxc_height;
  struct Color hxc_l_this1_h6aa6c7ec0c83 = (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 };
  int32_t hxc_l_tmp_load_result_n16 = hxc_l_x_h1bb803d532ef;
  int32_t hxc_l_tmp_load_result_n17 = hxc_l_y_h2fd64b066d9c;
  int32_t hxc_l_tmp_load_result_n18 = hxc_l_width_h0b9a7bbe06b2;
  int32_t hxc_l_tmp_load_result_n19 = hxc_l_height_hd264ad1ac386;
  DrawRectangleLines((int32_t)hxc_l_tmp_load_result_n16, (int32_t)hxc_l_tmp_load_result_n17, (int32_t)hxc_l_tmp_load_result_n18, (int32_t)hxc_l_tmp_load_result_n19, hxc_l_this1_h6aa6c7ec0c83);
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
  int32_t hxc_l_x_h28861f75ebaa = hxc_i32_add_wrapping(hxc_l_panel.hxc_x, 56);
  int32_t hxc_l_y_h638f5fae23c4 = hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 8);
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
  struct Color hxc_l_this1_h279d0520bc65 = (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 };
  int32_t hxc_l_tmp_load_result_n35 = hxc_l_x_h28861f75ebaa;
  int32_t hxc_l_tmp_load_result_n36 = hxc_l_y_h638f5fae23c4;
  int32_t hxc_l_tmp_load_result_n37 = hxc_l_fontSize;
  struct Color hxc_l_tmp_load_result_n38 = hxc_l_this1_h279d0520bc65;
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

void hxc_caxecraft_app_CaxecraftApp_drawPause(struct hxc_caxecraft_app_HudView hxc_l_view, struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_uiCatalog, int32_t hxc_l_width_h446400b7136f, int32_t hxc_l_height_h2fe98d986120, struct Color hxc_l_color)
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
  struct hxc_caxecraft_app_HudModalLayout hxc_l_tmp_call_result_n6 = hxc_caxecraft_app_HudLayout_hudModalLayout(hxc_l_width_h446400b7136f, hxc_l_height_h2fe98d986120, hxc_l_hasJournal);
  struct hxc_caxecraft_app_HudRectangle hxc_l_panel = hxc_l_tmp_call_result_n6.hxc_pause;
  int32_t hxc_l_x_h3d732a26889d = hxc_l_panel.hxc_x;
  int32_t hxc_l_y_h3c67e091a61d = hxc_l_panel.hxc_y;
  int32_t hxc_l_width_h0285ff881d75 = hxc_l_panel.hxc_width;
  int32_t hxc_l_height_h9a13a5b4264e = hxc_l_panel.hxc_height;
  struct Color hxc_l_this1_hf15e526264f8 = (struct Color){ .r = 15, .g = 27, .b = 39, .a = 220 };
  int32_t hxc_l_tmp_load_result_n13 = hxc_l_x_h3d732a26889d;
  int32_t hxc_l_tmp_load_result_n14 = hxc_l_y_h3c67e091a61d;
  int32_t hxc_l_tmp_load_result_n15 = hxc_l_width_h0285ff881d75;
  int32_t hxc_l_tmp_load_result_n16 = hxc_l_height_h9a13a5b4264e;
  DrawRectangle((int32_t)hxc_l_tmp_load_result_n13, (int32_t)hxc_l_tmp_load_result_n14, (int32_t)hxc_l_tmp_load_result_n15, (int32_t)hxc_l_tmp_load_result_n16, hxc_l_this1_hf15e526264f8);
  int32_t hxc_l_x_h10132d8955a3 = hxc_l_panel.hxc_x;
  int32_t hxc_l_y_h4bb66ebf745b = hxc_l_panel.hxc_y;
  int32_t hxc_l_width_he770c7ced1ab = hxc_l_panel.hxc_width;
  int32_t hxc_l_height_hd56f64546418 = hxc_l_panel.hxc_height;
  struct Color hxc_l_this1_hc7d98088af72 = (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 };
  int32_t hxc_l_tmp_load_result_n23 = hxc_l_x_h10132d8955a3;
  int32_t hxc_l_tmp_load_result_n24 = hxc_l_y_h4bb66ebf745b;
  int32_t hxc_l_tmp_load_result_n25 = hxc_l_width_he770c7ced1ab;
  int32_t hxc_l_tmp_load_result_n26 = hxc_l_height_hd56f64546418;
  DrawRectangleLines((int32_t)hxc_l_tmp_load_result_n23, (int32_t)hxc_l_tmp_load_result_n24, (int32_t)hxc_l_tmp_load_result_n25, (int32_t)hxc_l_tmp_load_result_n26, hxc_l_this1_hc7d98088af72);
  int32_t hxc_l_x_h765319c76473 = hxc_i32_add_wrapping(hxc_l_panel.hxc_x, 30);
  int32_t hxc_l_y_h203c0dac7d76 = hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 18);
  if (hxc_l_uiCatalog == NULL)
  {
    abort();
  }
  hxc_string hxc_l_tmp_instance_call_result_n31 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_view.hxc_locale, (hxc_string){ (const uint8_t *)"pause_title", 11, true, NULL });
  hxc_l_tmp_cstring_arg_owner_owner_n20 = hxc_l_tmp_instance_call_result_n31;
  hxc_string hxc_l_tmp_cstring_arg_owner_borrow_result_n32 = hxc_l_tmp_cstring_arg_owner_owner_n20;
  int32_t hxc_l_tmp_load_result_n33 = hxc_l_x_h765319c76473;
  int32_t hxc_l_tmp_load_result_n34 = hxc_l_y_h203c0dac7d76;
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
    int32_t hxc_l_x_h9e47e8371587 = hxc_i32_add_wrapping(hxc_l_panel.hxc_x, 30);
    int32_t hxc_l_y_h9bcf2be0c8bc = hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 68);
    struct Color hxc_l_this1_he65dcb5a7f3e = (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 };
    hxc_string hxc_l_tmp_load_result_n41 = hxc_l_text;
    int32_t hxc_l_tmp_load_result_n42 = hxc_l_x_h9e47e8371587;
    int32_t hxc_l_tmp_load_result_n43 = hxc_l_y_h9bcf2be0c8bc;
    struct Color hxc_l_tmp_load_result_n44 = hxc_l_this1_he65dcb5a7f3e;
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
  int32_t hxc_l_x_h913c92b109c5 = hxc_i32_add_wrapping(hxc_l_panel.hxc_x, 30);
  int32_t hxc_l_tmp_record_field_load_result_n54 = hxc_l_panel.hxc_y;
  int32_t hxc_l_y_h3f6d89468e7f = hxc_i32_subtract_wrapping(hxc_i32_add_wrapping(hxc_l_tmp_record_field_load_result_n54, hxc_l_panel.hxc_height), 34);
  int32_t hxc_l_tmp_load_result_n56 = hxc_l_locale;
  hxc_string hxc_l_tmp_instance_call_result_n58 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_tmp_load_result_n56, hxc_l_message);
  hxc_l_tmp_cstring_arg_owner_owner_n29 = hxc_l_tmp_instance_call_result_n58;
  hxc_string hxc_l_tmp_cstring_arg_owner_borrow_result_n59 = hxc_l_tmp_cstring_arg_owner_owner_n29;
  int32_t hxc_l_tmp_load_result_n60 = hxc_l_x_h913c92b109c5;
  int32_t hxc_l_tmp_load_result_n61 = hxc_l_y_h3f6d89468e7f;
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
  const void *volatile hxc_l_gc_roots[778] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 778, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_currentObjectiveId = { 0 };
  struct hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget hxc_l_tmp_static_call_argument_0_owner_n102 = { 0 };
  struct hxc_array_ref *hxc_l_initialActorPhases = { 0 };
  struct hxc_array_ref *hxc_l_initialEnemies = { 0 };
  struct hxc_array_ref *hxc_l_enemies = { 0 };
  struct hxc_array_ref *hxc_l_itemDrops = { 0 };
  struct hxc_caxecraft_domain_GameView hxc_l_initialPresentation = { 0 };
  struct hxc_caxecraft_app_CampaignPortalPreloadResult hxc_l_g_h5245aa56229c = { 0 };
  hxc_string hxc_l_tmp_sys_println_string_argument_owner_n124 = { 0 };
  struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_run_hefd5b31713eb = { 0 };
  struct hxc_caxecraft_content_RuntimeLevelEditableSourceClaim hxc_l_g_h1d9290112915 = { 0 };
  struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_run_hfdde9b22adea = { 0 };
  struct hxc_caxecraft_domain_GameView hxc_l_initialView = { 0 };
  struct hxc_caxecraft_content_RuntimeLevelEditableSource hxc_l_source_hf8825c3e7561 = { 0 };
  struct hxc_caxecraft_content_RuntimeLevelEditableSource hxc_l_tmp_managed_flow_owner_n17 = { 0 };
  struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_run_hab9bcd6c1cb0 = { 0 };
  struct hxc_caxecraft_app_CaxecraftApp_EditorTestPlayShellSnapshot hxc_l_saved = { 0 };
  struct hxc_caxecraft_editor_EditorOpenResult hxc_l_g_h6904c3060e30 = { 0 };
  hxc_string hxc_l_tmp_sys_println_string_argument_owner_n204 = { 0 };
  struct hxc_caxecraft_editor_EditorPackageOpenResult hxc_l_g_h1d08383de4f8 = { 0 };
  struct hxc_caxecraft_content_RuntimeLevelReceipt hxc_l_tmp_record_field_logicalPath_receiver_owner_n23 = { 0 };
  struct hxc_caxecraft_content_CampaignLevelLoadResult hxc_l_g_h2849dd841bf5 = { 0 };
  struct hxc_caxecraft_content_CampaignLevelLoadError hxc_l_error_hbfbb08e024b4 = { 0 };
  hxc_string hxc_l_tmp_string_concat_right_owner_n238 = { 0 };
  hxc_string hxc_l_tmp_sys_println_string_argument_owner_n239 = { 0 };
  struct hxc_caxecraft_domain_PlayerBelongings hxc_l_belongings = { 0 };
  struct hxc_caxecraft_editor_EditorPackageError hxc_l_error_hc49dda9de41e = { 0 };
  struct hxc_caxecraft_domain_PlayerArrival hxc_l_arrival = { 0 };
  struct hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget hxc_l_tmp_static_call_argument_0_owner_n255 = { 0 };
  struct hxc_array_ref *hxc_l_phases = { 0 };
  struct hxc_array_ref *hxc_l_publishedEnemies = { 0 };
  hxc_string hxc_l_tmp_string_concat_right_owner_n26 = { 0 };
  struct hxc_caxecraft_app_CampaignPortalPreloadResult hxc_l_g_hbfe8ab706140 = { 0 };
  hxc_string hxc_l_tmp_sys_println_string_argument_owner_n27 = { 0 };
  hxc_string hxc_l_tmp_sys_println_string_argument_owner_n270 = { 0 };
  hxc_string hxc_l_tmp_string_concat_left_owner_n271 = { 0 };
  hxc_string hxc_l_tmp_string_concat_left_owner_n272 = { 0 };
  hxc_string hxc_l_tmp_string_concat_right_owner_n273 = { 0 };
  hxc_string hxc_l_tmp_sys_println_string_argument_owner_n274 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n287 = { 0 };
  hxc_string hxc_l_line_h11cb8f65cec2 = { 0 };
  struct hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget hxc_l_g_h6e7333cdfcce = { 0 };
  hxc_string hxc_l_id_h5a5dbf8581d5 = { 0 };
  struct hxc_caxecraft_app_EditorScreenAction hxc_l_editorActionForFrame = { 0 };
  struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_activeEditorTestPlay = { 0 };
  struct hxc_caxecraft_domain_GameTickResult hxc_l_gameTick = { 0 };
  struct hxc_caxecraft_domain_GameTickInput hxc_l_tmp_instance_call_argument_0_owner_n331 = { 0 };
  struct hxc_array_ref *hxc_l_g1_h8799bdbf8c4a = { 0 };
  struct hxc_caxecraft_gameplay_ItemDropState hxc_l_drop_h6ebaa4690254 = { 0 };
  struct hxc_caxecraft_gameplay_ItemDropState hxc_l_tmp_array_element_owner_n336 = { 0 };
  struct hxc_optional_caxecraft_scenario_FlowTickResult hxc_l_flow = { 0 };
  struct hxc_array_ref *hxc_l_g1_hefad70c46f55 = { 0 };
  struct hxc_caxecraft_scenario_FlowPresentationEvent hxc_l_event_hca54bd015c09 = { 0 };
  struct hxc_caxecraft_scenario_FlowPresentationEvent hxc_l_tmp_array_element_owner_n341 = { 0 };
  hxc_string hxc_l_id_hb31341502129 = { 0 };
  hxc_string hxc_l_id_h50388296effa = { 0 };
  hxc_string hxc_l_exit = { 0 };
  hxc_string hxc_l_tmp_sys_println_string_argument_owner_n348 = { 0 };
  hxc_string hxc_l_tmp_sys_println_string_argument_owner_n352 = { 0 };
  hxc_string hxc_l_tmp_string_concat_left_owner_n354 = { 0 };
  hxc_string hxc_l_tmp_string_concat_left_owner_n355 = { 0 };
  hxc_string hxc_l_tmp_sys_println_string_argument_owner_n356 = { 0 };
  hxc_string hxc_l_pendingCampaignLabel = { 0 };
  struct hxc_optional_caxecraft_domain_AquaticEquipment hxc_l_equipment = { 0 };
  struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_pickedItem = { 0 };
  struct hxc_caxecraft_domain_AuthoredInventoryItemResult hxc_l_pickup_he343a9ea9622 = { 0 };
  struct hxc_array_ref *hxc_l_g1_h3ac9f516ae1a = { 0 };
  struct hxc_caxecraft_domain_ActorControllerEvent hxc_l_event_h635382eab1aa = { 0 };
  struct hxc_caxecraft_domain_ActorControllerEvent hxc_l_tmp_array_element_owner_n381 = { 0 };
  hxc_string hxc_l_drop_hd29b45b6394a = { 0 };
  struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_dropItem = { 0 };
  struct hxc_caxecraft_content_CampaignPackageLoadResult hxc_l_g_hccea2de18028 = { 0 };
  struct hxc_caxecraft_gameplay_ItemDropState hxc_l_tmp_static_call_argument_1_owner_n391 = { 0 };
  struct hxc_array_ref *hxc_l_actorPhases = { 0 };
  struct hxc_array_ref *hxc_l_tickEnemies = { 0 };
  struct hxc_array_ref *hxc_l_tmp_static_call_argument_3_owner_n400 = { 0 };
  struct hxc_caxecraft_app_EnemyObservation hxc_l_tmp_array_element_owner_n403 = { 0 };
  struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_swordItem = { 0 };
  struct hxc_caxecraft_domain_CharacterDamageCommand hxc_l_tmp_instance_call_argument_0_owner_n408 = { 0 };
  struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_minedItem = { 0 };
  struct hxc_caxecraft_content_RuntimeLevelReceipt hxc_l_tmp_record_field_logicalPath_receiver_owner_n42 = { 0 };
  struct hxc_caxecraft_gameplay_MiningResult hxc_l_mining = { 0 };
  struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_selectedItem = { 0 };
  hxc_string hxc_l_selectedItemType = { 0 };
  struct hxc_caxecraft_domain_LocalRecoveryResult hxc_l_recovery = { 0 };
  hxc_string hxc_l_placementItemType = { 0 };
  struct hxc_caxecraft_content_CampaignPackageLoadError hxc_l_gerror = { 0 };
  struct hxc_caxecraft_gameplay_DropCollection hxc_l_collection = { 0 };
  struct hxc_caxecraft_domain_GameView hxc_l_committedView = { 0 };
  struct hxc_optional_caxecraft_domain_AquaticEquipment hxc_l_wornEquipment = { 0 };
  struct hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget hxc_l_tmp_static_call_argument_0_owner_n448 = { 0 };
  struct hxc_array_ref *hxc_l_presentationActorPhases = { 0 };
  hxc_string hxc_l_levelLabel = { 0 };
  struct hxc_array_ref *hxc_l_presentationEnemies = { 0 };
  struct hxc_array_ref *hxc_l_dialogueActors = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n468 = { 0 };
  hxc_string hxc_l_adventureTagline = { 0 };
  struct hxc_caxecraft_content_RuntimeLevelReceipt hxc_l_tmp_record_field_logicalPath_receiver_owner_n47 = { 0 };
  hxc_string hxc_l_tmp_cstring_arg_owner_owner_n490 = { 0 };
  hxc_string hxc_l_tmp_cstring_arg_owner_owner_n498 = { 0 };
  hxc_string hxc_l_tmp_cstring_arg_owner_owner_n506 = { 0 };
  hxc_string hxc_l_tmp_cstring_arg_owner_owner_n512 = { 0 };
  hxc_string hxc_l_message_ha0999d867dbb = { 0 };
  hxc_string hxc_l_tmp_cstring_arg_owner_owner_n516 = { 0 };
  hxc_string hxc_l_message_h79b9eab9e9a7 = { 0 };
  hxc_string hxc_l_tmp_cstring_arg_owner_owner_n519 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n525 = { 0 };
  hxc_string hxc_l_tmp = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n529 = { 0 };
  hxc_string hxc_l_tmp_static_call_argument_9_owner_n530 = { 0 };
  struct hxc_caxecraft_content_RuntimeLevelReceipt hxc_l_receipt = { 0 };
  hxc_string hxc_l_tmp_sys_println_string_argument_owner_n57 = { 0 };
  hxc_string hxc_l_conversationSpeaker = { 0 };
  hxc_string hxc_l_tmp_string_concat_right_owner_n58 = { 0 };
  hxc_string hxc_l_tmp_sys_println_string_argument_owner_n59 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n590 = { 0 };
  hxc_string hxc_l_hudView7_ha84f71d90214 = { 0 };
  hxc_string hxc_l_hudView8 = { 0 };
  hxc_string hxc_l_hudView10 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n597 = { 0 };
  hxc_string hxc_l_hudView12 = { 0 };
  hxc_string hxc_l_tmp_string_concat_right_owner_n60 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n601 = { 0 };
  hxc_string hxc_l_hudView13 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n607 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n608 = { 0 };
  hxc_string hxc_l_tmp_sys_println_string_argument_owner_n61 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n613 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n614 = { 0 };
  struct hxc_caxecraft_app_HudView hxc_l_hudView_haff80877b6a2 = { 0 };
  struct hxc_bytes_ref *hxc_l_canonical = { 0 };
  struct hxc_caxecraft_domain_GameView hxc_l_tmp_record_field_localPlayer_receiver_owner_n628 = { 0 };
  struct hxc_caxecraft_app_EditorTestPlayRequest hxc_l_tmp_instance_call_argument_0_owner_n631 = { 0 };
  struct hxc_caxecraft_app_EditorTestPlayStartResult hxc_l_tmp_enum_switch_subject_owner_n632 = { 0 };
  struct hxc_caxecraft_domain_GameView hxc_l_testView = { 0 };
  struct hxc_array_ref *hxc_l_testPhases = { 0 };
  struct hxc_array_ref *hxc_l_testEnemies = { 0 };
  struct hxc_caxecraft_app_CaxecraftApp_EditorTestPlayShellSnapshot hxc_l_snapshot = { 0 };
  struct hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget hxc_l_tmp_static_call_argument_0_owner_n655 = { 0 };
  struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_unfinishedEditorTestPlay = { 0 };
  struct hxc_caxecraft_content_RuntimeContentLoadResult hxc_l_g_h14daa0fd57c5 = { 0 };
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
    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n246 = hxc_l_initialLevel;
    hxc_l_gc_roots[134] = (const void *)hxc_l_tmp_load_result_n246;
    if (hxc_l_tmp_load_result_n246 == NULL)
    {
      abort();
    }
    struct hxc_caxecraft_scenario_ScenarioTransform hxc_l_tmp_class_field_load_result_n247 = (*hxc_l_tmp_load_result_n246).hxc_playerSpawn;
    struct hxc_caxecraft_domain_CompanionPoint hxc_l_tmp_call_result_n248 = hxc_caxecraft_app_SpawnCameraHeading_headingForSpawn(hxc_l_tmp_class_field_load_result_n247);
    struct hxc_caxecraft_domain_CompanionPoint hxc_l_initialHeading = hxc_l_tmp_call_result_n248;
    double hxc_l_lookX = hxc_l_initialHeading.hxc_x;
    double hxc_l_lookY = hxc_l_initialHeading.hxc_y;
    double hxc_l_lookZ = hxc_l_initialHeading.hxc_z;
    double hxc_l_accumulator = 0.0;
    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n252 = hxc_l_initialSession;
    hxc_l_gc_roots[135] = (const void *)hxc_l_tmp_load_result_n252;
    if (hxc_l_tmp_load_result_n252 == NULL)
    {
      abort();
    }
    struct hxc_caxecraft_domain_GameView hxc_l_tmp_instance_call_result_n253 = hxc_caxecraft_domain_GameSession_view(hxc_l_tmp_load_result_n252);
    hxc_l_initialPresentation = hxc_l_tmp_instance_call_result_n253;
    if (!hxc_l_initialPresentation.hxc_valid)
    {
      hxc_record_afcab840_destroy(&hxc_l_initialPresentation);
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
    struct hxc_caxecraft_app_MotionHistory hxc_l_tmp_call_result_n256 = hxc_caxecraft_app_MotionInterpolation_start(hxc_l_initialPresentation.hxc_localPlayer.hxc_body);
    struct hxc_caxecraft_app_MotionHistory hxc_l_motionHistory = hxc_l_tmp_call_result_n256;
    hxc_l_gc_roots[136] = (const void *)NULL;
    struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_preparedPortal = NULL;
    hxc_l_gc_roots[137] = (const void *)hxc_l_campaign;
    struct hxc_caxecraft_content_CampaignManifest *hxc_l_initialCampaign = hxc_l_campaign;
    hxc_l_gc_roots[138] = (const void *)hxc_l_campaignLevel;
    struct hxc_caxecraft_content_CampaignLevel *hxc_l_initialCampaignLevel = hxc_l_campaignLevel;
    struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n259 = hxc_l_initialCampaign;
    hxc_l_gc_roots[139] = (const void *)hxc_l_tmp_load_result_n259;
    hxc_l_gc_roots[140] = (const void *)NULL;
    bool hxc_l_tmp_short_circuit_result_n120 = hxc_l_tmp_load_result_n259 != NULL;
    if (hxc_l_tmp_load_result_n259 != NULL)
    {
      hxc_l_gc_roots[141] = (const void *)hxc_l_initialCampaignLevel;
      hxc_l_gc_roots[142] = (const void *)NULL;
      hxc_l_tmp_short_circuit_result_n120 = hxc_l_initialCampaignLevel != NULL;
    }
    if (hxc_l_tmp_short_circuit_result_n120)
    {
      int32_t hxc_l_tmp_record_field_load_result_n262 = hxc_l_initialPresentation.hxc_localPlayer.hxc_id;
      int32_t hxc_l_tmp_record_field_load_result_n263 = hxc_l_initialPresentation.hxc_localPlayer.hxc_vitals.hxc_health;
      struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n264 = hxc_l_contentRegistry;
      hxc_l_gc_roots[143] = (const void *)hxc_l_tmp_load_result_n264;
      if (hxc_l_tmp_load_result_n264 == NULL)
      {
        abort();
      }
      struct hxc_caxecraft_domain_AquaticProfile hxc_l_tmp_instance_call_result_n265 = hxc_caxecraft_content_RuntimeContentRegistry_defaultAquaticProfile(hxc_l_tmp_load_result_n264);
      struct hxc_caxecraft_content_LevelPlayerOptions hxc_l_portalPlayer = (struct hxc_caxecraft_content_LevelPlayerOptions){ .hxc_aquaticProfile = hxc_l_tmp_instance_call_result_n265, .hxc_entityId = hxc_l_tmp_record_field_load_result_n262, .hxc_initialHealth = hxc_l_tmp_record_field_load_result_n263 };
      struct hxc_caxecraft_content_ContentPackageStore *hxc_l_tmp_load_result_n267 = hxc_l_contentStore;
      hxc_l_gc_roots[144] = (const void *)hxc_l_tmp_load_result_n267;
      struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n268 = hxc_l_initialCampaign;
      hxc_l_gc_roots[145] = (const void *)hxc_l_tmp_load_result_n268;
      struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n269 = hxc_l_initialCampaignLevel;
      hxc_l_gc_roots[146] = (const void *)hxc_l_tmp_load_result_n269;
      struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n270 = hxc_l_initialLevel;
      hxc_l_gc_roots[147] = (const void *)hxc_l_tmp_load_result_n270;
      struct hxc_caxecraft_content_ContentGenerationSequence *hxc_l_tmp_load_result_n271 = hxc_l_generationSequence;
      hxc_l_gc_roots[148] = (const void *)hxc_l_tmp_load_result_n271;
      if (hxc_l_tmp_load_result_n271 == NULL)
      {
        abort();
      }
      int32_t hxc_l_tmp_instance_call_result_n272 = hxc_caxecraft_content_ContentGenerationSequence_allocate(hxc_l_tmp_load_result_n271);
      struct hxc_caxecraft_content_LevelPlayerOptions hxc_l_tmp_load_result_n273 = hxc_l_portalPlayer;
      hxc_l_gc_roots[149] = (const void *)(struct hxc_caxecraft_app_CampaignPortalPreloadRequest){ .hxc_campaign = hxc_l_tmp_load_result_n268, .hxc_nextGeneration = hxc_l_tmp_instance_call_result_n272, .hxc_playerOptions = hxc_l_tmp_load_result_n273, .hxc_sourceLevel = hxc_l_tmp_load_result_n269, .hxc_sourceView = hxc_l_tmp_load_result_n270, .hxc_store = hxc_l_tmp_load_result_n267 }.hxc_campaign;
      hxc_l_gc_roots[150] = (const void *)(struct hxc_caxecraft_app_CampaignPortalPreloadRequest){ .hxc_campaign = hxc_l_tmp_load_result_n268, .hxc_nextGeneration = hxc_l_tmp_instance_call_result_n272, .hxc_playerOptions = hxc_l_tmp_load_result_n273, .hxc_sourceLevel = hxc_l_tmp_load_result_n269, .hxc_sourceView = hxc_l_tmp_load_result_n270, .hxc_store = hxc_l_tmp_load_result_n267 }.hxc_sourceLevel;
      hxc_l_gc_roots[151] = (const void *)(struct hxc_caxecraft_app_CampaignPortalPreloadRequest){ .hxc_campaign = hxc_l_tmp_load_result_n268, .hxc_nextGeneration = hxc_l_tmp_instance_call_result_n272, .hxc_playerOptions = hxc_l_tmp_load_result_n273, .hxc_sourceLevel = hxc_l_tmp_load_result_n269, .hxc_sourceView = hxc_l_tmp_load_result_n270, .hxc_store = hxc_l_tmp_load_result_n267 }.hxc_sourceView;
      hxc_l_gc_roots[152] = (const void *)(struct hxc_caxecraft_app_CampaignPortalPreloadRequest){ .hxc_campaign = hxc_l_tmp_load_result_n268, .hxc_nextGeneration = hxc_l_tmp_instance_call_result_n272, .hxc_playerOptions = hxc_l_tmp_load_result_n273, .hxc_sourceLevel = hxc_l_tmp_load_result_n269, .hxc_sourceView = hxc_l_tmp_load_result_n270, .hxc_store = hxc_l_tmp_load_result_n267 }.hxc_store;
      hxc_l_gc_roots[153] = (const void *)hxc_l_contentRegistry;
      struct hxc_compiler_interface_dispatch_caxecraft_scenario_ScenarioContentRegistry_value hxc_l_tmp_interface_value_n276 = (struct hxc_compiler_interface_dispatch_caxecraft_scenario_ScenarioContentRegistry_value){ .object = hxc_l_contentRegistry, .table = &hxc_itable_compiler_interface_dispatch_caxecraft_content_RuntimeContentRegistry_itable_layout_caxecraf_hb3f384641e1a61bf };
      hxc_l_gc_roots[154] = (const void *)hxc_l_tmp_interface_value_n276.object;
      hxc_l_gc_roots[155] = (const void *)hxc_l_contentRegistry;
      struct hxc_compiler_interface_dispatch_caxecraft_content_LevelContentResolver_value hxc_l_tmp_interface_value_n278 = (struct hxc_compiler_interface_dispatch_caxecraft_content_LevelContentResolver_value){ .object = hxc_l_contentRegistry, .table = &hxc_itable_compiler_interface_dispatch_caxecraft_content_RuntimeContentRegistry_itable_layout_caxecraf_h82ca4f24ca7a7b5a };
      hxc_l_gc_roots[156] = (const void *)hxc_l_tmp_interface_value_n278.object;
      struct hxc_caxecraft_app_CampaignPortalPreloadResult hxc_l_tmp_call_result_n279 = hxc_caxecraft_app_CampaignPortal_preloadCampaignPortal((struct hxc_caxecraft_app_CampaignPortalPreloadRequest){ .hxc_campaign = hxc_l_tmp_load_result_n268, .hxc_nextGeneration = hxc_l_tmp_instance_call_result_n272, .hxc_playerOptions = hxc_l_tmp_load_result_n273, .hxc_sourceLevel = hxc_l_tmp_load_result_n269, .hxc_sourceView = hxc_l_tmp_load_result_n270, .hxc_store = hxc_l_tmp_load_result_n267 }, hxc_l_tmp_interface_value_n276, hxc_l_tmp_interface_value_n278);
      hxc_l_gc_roots[157] = hxc_l_tmp_call_result_n279.hxc_tag == hxc_caxecraft_app_CampaignPortalPreloadResult_CampaignPortalReady ? (const void *)hxc_l_tmp_call_result_n279.hxc_payload.hxc_CampaignPortalReady.hxc_portal : NULL;
      hxc_l_g_h5245aa56229c = hxc_l_tmp_call_result_n279;
      hxc_l_gc_roots[158] = hxc_l_g_h5245aa56229c.hxc_tag == hxc_caxecraft_app_CampaignPortalPreloadResult_CampaignPortalReady ? (const void *)hxc_l_g_h5245aa56229c.hxc_payload.hxc_CampaignPortalReady.hxc_portal : NULL;
      switch (hxc_l_g_h5245aa56229c.hxc_tag) {
        case hxc_caxecraft_app_CampaignPortalPreloadResult_CampaignPortalNotDeclared:
          {
            break;
          }
        case hxc_caxecraft_app_CampaignPortalPreloadResult_CampaignPortalReady:
          {
            hxc_l_gc_roots[159] = hxc_l_g_h5245aa56229c.hxc_tag == hxc_caxecraft_app_CampaignPortalPreloadResult_CampaignPortalReady ? (const void *)hxc_l_g_h5245aa56229c.hxc_payload.hxc_CampaignPortalReady.hxc_portal : NULL;
            if (hxc_l_g_h5245aa56229c.hxc_tag != hxc_caxecraft_app_CampaignPortalPreloadResult_CampaignPortalReady)
            {
              abort();
            }
            struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_tmp_enum_payload_project_n282 = hxc_l_g_h5245aa56229c.hxc_payload.hxc_CampaignPortalReady.hxc_portal;
            hxc_l_gc_roots[160] = (const void *)hxc_l_tmp_enum_payload_project_n282;
            struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_portal_h6534aab6a27c = hxc_l_tmp_enum_payload_project_n282;
            hxc_l_gc_roots[161] = (const void *)hxc_l_portal_h6534aab6a27c;
            hxc_l_preparedPortal = hxc_l_portal_h6534aab6a27c;
            struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_tmp_load_result_n284 = hxc_l_portal_h6534aab6a27c;
            hxc_l_gc_roots[162] = (const void *)hxc_l_tmp_load_result_n284;
            if (hxc_l_tmp_load_result_n284 == NULL)
            {
              abort();
            }
            struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_class_field_load_result_n285 = (*hxc_l_tmp_load_result_n284).hxc_destinationValue;
            hxc_l_gc_roots[163] = (const void *)hxc_l_tmp_class_field_load_result_n285;
            if (hxc_l_tmp_class_field_load_result_n285 == NULL)
            {
              abort();
            }
            hxc_string hxc_l_tmp_class_field_load_result_n286 = (*hxc_l_tmp_class_field_load_result_n285).hxc_id;
            hxc_string hxc_l_tmp_string_concat_result_n287 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
            if (hxc_string_concat_ref((hxc_string){ (const uint8_t *)"caxecraft: campaign-portal=", 27, true, NULL }, hxc_l_tmp_class_field_load_result_n286, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n287) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_tmp_sys_println_string_argument_owner_n124 = hxc_l_tmp_string_concat_result_n287;
            if (hxc_io_println(hxc_l_tmp_sys_println_string_argument_owner_n124) != HXC_STATUS_OK)
            {
              if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n124) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_enum_9b450cfc_destroy(&hxc_l_g_h5245aa56229c);
              hxc_record_afcab840_destroy(&hxc_l_initialPresentation);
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
            if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n124) != HXC_STATUS_OK)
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
      hxc_enum_9b450cfc_destroy(&hxc_l_g_h5245aa56229c);
    }
    bool hxc_l_jumpQueued = false;
    bool hxc_l_swordQueued = false;
    bool hxc_l_workQueued = false;
    int32_t hxc_l_selectedMode = 0;
    int32_t hxc_l_locale = 0;
    bool hxc_l_showInitialTitle = true;
    enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n290 = hxc_caxecraft_app_AppScreen_initialScreen(hxc_l_showInitialTitle);
    enum hxc_caxecraft_app_AppScreen hxc_l_screen = hxc_l_tmp_call_result_n290;
    bool hxc_l_tmp_call_result_n292 = hxc_caxecraft_app_AppScreen_capturesPointer(hxc_l_screen);
    if (hxc_l_tmp_call_result_n292)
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
    while (1)
    {
      bool hxc_l_tmp_load_result_n293 = hxc_l_quit;
      bool hxc_l_tmp_short_circuit_result_n145 = !hxc_l_tmp_load_result_n293;
      if (!hxc_l_tmp_load_result_n293)
      {
        bool hxc_l_tmp_native_call_result_n294 = WindowShouldClose();
        hxc_l_tmp_short_circuit_result_n145 = !hxc_l_tmp_native_call_result_n294;
      }
      if (!hxc_l_tmp_short_circuit_result_n145)
      {
        break;
      }
      if (hxc_l_screen == hxc_caxecraft_app_AppScreen_EditorTestPlay)
      {
        hxc_l_gc_roots[174] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_runtime : NULL;
        hxc_l_gc_roots[175] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
        hxc_l_gc_roots[176] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
        hxc_l_gc_roots[177] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
        hxc_l_gc_roots[178] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
        hxc_l_run_hefd5b31713eb = hxc_l_activeEditorTestPlay;
        if (hxc_optional_0b09f110_retain(&hxc_l_run_hefd5b31713eb) != HXC_STATUS_OK)
        {
          abort();
        }
        struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_tmp_load_result_n299 = hxc_l_run_hefd5b31713eb;
        hxc_l_gc_roots[179] = hxc_l_tmp_load_result_n299.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n299.hxc_value.hxc_runtime : NULL;
        hxc_l_gc_roots[180] = hxc_l_tmp_load_result_n299.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n299.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
        hxc_l_gc_roots[181] = hxc_l_tmp_load_result_n299.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n299.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
        hxc_l_gc_roots[182] = hxc_l_tmp_load_result_n299.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n299.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
        hxc_l_gc_roots[183] = hxc_l_tmp_load_result_n299.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n299.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
        bool hxc_l_tmp_short_circuit_result_n147 = !hxc_l_tmp_load_result_n299.hxc_has_value;
        if (!!hxc_l_tmp_load_result_n299.hxc_has_value)
        {
          struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_tmp_load_result_n300 = hxc_l_run_hefd5b31713eb;
          hxc_l_gc_roots[189] = hxc_l_tmp_load_result_n300.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n300.hxc_value.hxc_runtime : NULL;
          hxc_l_gc_roots[190] = hxc_l_tmp_load_result_n300.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n300.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
          hxc_l_gc_roots[191] = hxc_l_tmp_load_result_n300.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n300.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
          hxc_l_gc_roots[192] = hxc_l_tmp_load_result_n300.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n300.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
          hxc_l_gc_roots[193] = hxc_l_tmp_load_result_n300.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n300.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
          if (!hxc_l_tmp_load_result_n300.hxc_has_value)
          {
            abort();
          }
          hxc_l_gc_roots[194] = (const void *)hxc_l_tmp_load_result_n300.hxc_value.hxc_runtime;
          hxc_l_gc_roots[195] = (const void *)hxc_l_tmp_load_result_n300.hxc_value.hxc_snapshot.hxc_campaignLevel;
          hxc_l_gc_roots[196] = (const void *)hxc_l_tmp_load_result_n300.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel;
          hxc_l_gc_roots[197] = (const void *)hxc_l_tmp_load_result_n300.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal;
          hxc_l_gc_roots[198] = (const void *)hxc_l_tmp_load_result_n300.hxc_value.hxc_snapshot.hxc_preparedPortal;
          struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_optional_record_field_project_n302 = hxc_l_tmp_load_result_n300.hxc_value.hxc_runtime;
          hxc_l_gc_roots[199] = (const void *)hxc_l_tmp_optional_record_field_project_n302;
          if (hxc_l_tmp_optional_record_field_project_n302 == NULL)
          {
            abort();
          }
          struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_class_field_load_result_n303 = (*hxc_l_tmp_optional_record_field_project_n302).hxc_active;
          hxc_l_gc_roots[200] = (const void *)hxc_l_tmp_class_field_load_result_n303;
          hxc_l_gc_roots[201] = (const void *)NULL;
          hxc_l_tmp_short_circuit_result_n147 = hxc_l_tmp_class_field_load_result_n303 == NULL;
        }
        if (hxc_l_tmp_short_circuit_result_n147)
        {
          if (hxc_io_println((hxc_string){ (const uint8_t *)"caxecraft: editor Test Play lost its disposable runtime", 55, true, NULL }) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_l_gc_roots[202] = hxc_l_run_hefd5b31713eb.hxc_has_value ? (const void *)hxc_l_run_hefd5b31713eb.hxc_value.hxc_runtime : NULL;
          hxc_l_gc_roots[203] = hxc_l_run_hefd5b31713eb.hxc_has_value ? (const void *)hxc_l_run_hefd5b31713eb.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
          hxc_l_gc_roots[204] = hxc_l_run_hefd5b31713eb.hxc_has_value ? (const void *)hxc_l_run_hefd5b31713eb.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
          hxc_l_gc_roots[205] = hxc_l_run_hefd5b31713eb.hxc_has_value ? (const void *)hxc_l_run_hefd5b31713eb.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
          hxc_l_gc_roots[206] = hxc_l_run_hefd5b31713eb.hxc_has_value ? (const void *)hxc_l_run_hefd5b31713eb.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
          if (hxc_l_run_hefd5b31713eb.hxc_has_value)
          {
            struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_tmp_load_result_n306 = hxc_l_run_hefd5b31713eb;
            hxc_l_gc_roots[207] = hxc_l_tmp_load_result_n306.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n306.hxc_value.hxc_runtime : NULL;
            hxc_l_gc_roots[208] = hxc_l_tmp_load_result_n306.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n306.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
            hxc_l_gc_roots[209] = hxc_l_tmp_load_result_n306.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n306.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
            hxc_l_gc_roots[210] = hxc_l_tmp_load_result_n306.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n306.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
            hxc_l_gc_roots[211] = hxc_l_tmp_load_result_n306.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n306.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
            if (!hxc_l_tmp_load_result_n306.hxc_has_value)
            {
              abort();
            }
            hxc_l_gc_roots[212] = (const void *)hxc_l_tmp_load_result_n306.hxc_value.hxc_runtime;
            hxc_l_gc_roots[213] = (const void *)hxc_l_tmp_load_result_n306.hxc_value.hxc_snapshot.hxc_campaignLevel;
            hxc_l_gc_roots[214] = (const void *)hxc_l_tmp_load_result_n306.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel;
            hxc_l_gc_roots[215] = (const void *)hxc_l_tmp_load_result_n306.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal;
            hxc_l_gc_roots[216] = (const void *)hxc_l_tmp_load_result_n306.hxc_value.hxc_snapshot.hxc_preparedPortal;
            struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_optional_record_field_project_n308 = hxc_l_tmp_load_result_n306.hxc_value.hxc_runtime;
            hxc_l_gc_roots[217] = (const void *)hxc_l_tmp_optional_record_field_project_n308;
            if (hxc_l_tmp_optional_record_field_project_n308 == NULL)
            {
              abort();
            }
            hxc_caxecraft_app_EditorTestPlayRuntime_stop(hxc_l_tmp_optional_record_field_project_n308);
          }
          hxc_l_gc_roots[218] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_runtime : NULL;
          hxc_l_gc_roots[219] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
          hxc_l_gc_roots[220] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
          hxc_l_gc_roots[221] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
          hxc_l_gc_roots[222] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
          hxc_optional_0b09f110_destroy(&hxc_l_activeEditorTestPlay);
          hxc_l_activeEditorTestPlay = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false };
          struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n309 = hxc_l_editorScreen;
          hxc_l_gc_roots[223] = (const void *)hxc_l_tmp_load_result_n309;
          if (hxc_l_tmp_load_result_n309 == NULL)
          {
            abort();
          }
          hxc_caxecraft_app_CaxecraftEditorScreen_finishTestPlay(hxc_l_tmp_load_result_n309, false);
          hxc_l_quit = true;
          hxc_optional_0b09f110_destroy(&hxc_l_run_hefd5b31713eb);
          break;
        }
        else
        {
          hxc_optional_0b09f110_destroy(&hxc_l_run_hefd5b31713eb);
        }
      }
      else
      {
        hxc_l_gc_roots[184] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_runtime : NULL;
        hxc_l_gc_roots[185] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
        hxc_l_gc_roots[186] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
        hxc_l_gc_roots[187] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
        hxc_l_gc_roots[188] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
        if (hxc_l_activeEditorTestPlay.hxc_has_value)
        {
          if (hxc_io_println((hxc_string){ (const uint8_t *)"caxecraft: editor Test Play runtime escaped its screen", 54, true, NULL }) != HXC_STATUS_OK)
          {
            abort();
          }
          struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_tmp_load_result_n311 = hxc_l_activeEditorTestPlay;
          hxc_l_gc_roots[224] = hxc_l_tmp_load_result_n311.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n311.hxc_value.hxc_runtime : NULL;
          hxc_l_gc_roots[225] = hxc_l_tmp_load_result_n311.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n311.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
          hxc_l_gc_roots[226] = hxc_l_tmp_load_result_n311.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n311.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
          hxc_l_gc_roots[227] = hxc_l_tmp_load_result_n311.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n311.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
          hxc_l_gc_roots[228] = hxc_l_tmp_load_result_n311.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n311.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
          if (!hxc_l_tmp_load_result_n311.hxc_has_value)
          {
            abort();
          }
          hxc_l_gc_roots[229] = (const void *)hxc_l_tmp_load_result_n311.hxc_value.hxc_runtime;
          hxc_l_gc_roots[230] = (const void *)hxc_l_tmp_load_result_n311.hxc_value.hxc_snapshot.hxc_campaignLevel;
          hxc_l_gc_roots[231] = (const void *)hxc_l_tmp_load_result_n311.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel;
          hxc_l_gc_roots[232] = (const void *)hxc_l_tmp_load_result_n311.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal;
          hxc_l_gc_roots[233] = (const void *)hxc_l_tmp_load_result_n311.hxc_value.hxc_snapshot.hxc_preparedPortal;
          struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_optional_record_field_project_n313 = hxc_l_tmp_load_result_n311.hxc_value.hxc_runtime;
          hxc_l_gc_roots[234] = (const void *)hxc_l_tmp_optional_record_field_project_n313;
          if (hxc_l_tmp_optional_record_field_project_n313 == NULL)
          {
            abort();
          }
          hxc_caxecraft_app_EditorTestPlayRuntime_stop(hxc_l_tmp_optional_record_field_project_n313);
          hxc_l_gc_roots[235] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_runtime : NULL;
          hxc_l_gc_roots[236] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
          hxc_l_gc_roots[237] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
          hxc_l_gc_roots[238] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
          hxc_l_gc_roots[239] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
          hxc_optional_0b09f110_destroy(&hxc_l_activeEditorTestPlay);
          hxc_l_activeEditorTestPlay = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false };
          struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n314 = hxc_l_editorScreen;
          hxc_l_gc_roots[240] = (const void *)hxc_l_tmp_load_result_n314;
          if (hxc_l_tmp_load_result_n314 == NULL)
          {
            abort();
          }
          hxc_caxecraft_app_CaxecraftEditorScreen_finishTestPlay(hxc_l_tmp_load_result_n314, false);
          hxc_l_quit = true;
          break;
        }
      }
      bool hxc_l_tmp_call_result_n316 = hxc_caxecraft_app_AppScreen_showsLoading(hxc_l_screen);
      bool hxc_l_loadingAtFrameStart = hxc_l_tmp_call_result_n316;
      hxc_l_gc_roots[241] = (const void *)hxc_l_activeLevel;
      struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_frameLevelOwner = hxc_l_activeLevel;
      if (hxc_l_screen == hxc_caxecraft_app_AppScreen_EditorTestPlay)
      {
        hxc_l_gc_roots[242] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_runtime : NULL;
        hxc_l_gc_roots[243] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
        hxc_l_gc_roots[244] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
        hxc_l_gc_roots[245] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
        hxc_l_gc_roots[246] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
        hxc_l_run_hfdde9b22adea = hxc_l_activeEditorTestPlay;
        if (hxc_optional_0b09f110_retain(&hxc_l_run_hfdde9b22adea) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_gc_roots[247] = hxc_l_run_hfdde9b22adea.hxc_has_value ? (const void *)hxc_l_run_hfdde9b22adea.hxc_value.hxc_runtime : NULL;
        hxc_l_gc_roots[248] = hxc_l_run_hfdde9b22adea.hxc_has_value ? (const void *)hxc_l_run_hfdde9b22adea.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
        hxc_l_gc_roots[249] = hxc_l_run_hfdde9b22adea.hxc_has_value ? (const void *)hxc_l_run_hfdde9b22adea.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
        hxc_l_gc_roots[250] = hxc_l_run_hfdde9b22adea.hxc_has_value ? (const void *)hxc_l_run_hfdde9b22adea.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
        hxc_l_gc_roots[251] = hxc_l_run_hfdde9b22adea.hxc_has_value ? (const void *)hxc_l_run_hfdde9b22adea.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
        if (hxc_l_run_hfdde9b22adea.hxc_has_value)
        {
          struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_tmp_load_result_n322 = hxc_l_run_hfdde9b22adea;
          hxc_l_gc_roots[259] = hxc_l_tmp_load_result_n322.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n322.hxc_value.hxc_runtime : NULL;
          hxc_l_gc_roots[260] = hxc_l_tmp_load_result_n322.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n322.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
          hxc_l_gc_roots[261] = hxc_l_tmp_load_result_n322.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n322.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
          hxc_l_gc_roots[262] = hxc_l_tmp_load_result_n322.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n322.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
          hxc_l_gc_roots[263] = hxc_l_tmp_load_result_n322.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n322.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
          if (!hxc_l_tmp_load_result_n322.hxc_has_value)
          {
            abort();
          }
          hxc_l_gc_roots[264] = (const void *)hxc_l_tmp_load_result_n322.hxc_value.hxc_runtime;
          hxc_l_gc_roots[265] = (const void *)hxc_l_tmp_load_result_n322.hxc_value.hxc_snapshot.hxc_campaignLevel;
          hxc_l_gc_roots[266] = (const void *)hxc_l_tmp_load_result_n322.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel;
          hxc_l_gc_roots[267] = (const void *)hxc_l_tmp_load_result_n322.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal;
          hxc_l_gc_roots[268] = (const void *)hxc_l_tmp_load_result_n322.hxc_value.hxc_snapshot.hxc_preparedPortal;
          struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_optional_record_field_project_n324 = hxc_l_tmp_load_result_n322.hxc_value.hxc_runtime;
          hxc_l_gc_roots[269] = (const void *)hxc_l_tmp_optional_record_field_project_n324;
          if (hxc_l_tmp_optional_record_field_project_n324 == NULL)
          {
            abort();
          }
          struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_class_field_load_result_n325 = (*hxc_l_tmp_optional_record_field_project_n324).hxc_active;
          hxc_l_gc_roots[270] = (const void *)hxc_l_tmp_class_field_load_result_n325;
          struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_testLevel_hf602be188e18 = hxc_l_tmp_class_field_load_result_n325;
          hxc_l_gc_roots[271] = (const void *)hxc_l_testLevel_hf602be188e18;
          hxc_l_gc_roots[272] = (const void *)NULL;
          if (hxc_l_testLevel_hf602be188e18 != NULL)
          {
            hxc_l_gc_roots[273] = (const void *)hxc_l_testLevel_hf602be188e18;
            hxc_l_frameLevelOwner = hxc_l_testLevel_hf602be188e18;
          }
        }
        hxc_optional_0b09f110_destroy(&hxc_l_run_hfdde9b22adea);
      }
      struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_load_result_n328 = hxc_l_frameLevelOwner;
      hxc_l_gc_roots[252] = (const void *)hxc_l_tmp_load_result_n328;
      if (hxc_l_tmp_load_result_n328 == NULL)
      {
        abort();
      }
      struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_class_field_load_result_n329 = (*hxc_l_tmp_load_result_n328).hxc_activeView;
      hxc_l_gc_roots[253] = (const void *)hxc_l_tmp_class_field_load_result_n329;
      struct hxc_caxecraft_app_PlayableLevelView *hxc_l_levelView_h37960af8bef4 = hxc_l_tmp_class_field_load_result_n329;
      hxc_l_gc_roots[254] = (const void *)hxc_l_frameLevelOwner;
      struct hxc_caxecraft_content_ActiveContent *hxc_l_tmp_class_field_load_result_n331 = (*hxc_l_frameLevelOwner).hxc_content;
      hxc_l_gc_roots[255] = (const void *)hxc_l_tmp_class_field_load_result_n331;
      if (hxc_l_tmp_class_field_load_result_n331 == NULL)
      {
        abort();
      }
      struct hxc_caxecraft_content_LoadedContentGeneration *hxc_l_tmp_class_field_load_result_n332 = (*hxc_l_tmp_class_field_load_result_n331).hxc_active;
      hxc_l_gc_roots[256] = (const void *)hxc_l_tmp_class_field_load_result_n332;
      if (hxc_l_tmp_class_field_load_result_n332 == NULL)
      {
        abort();
      }
      struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_class_field_load_result_n333 = (*hxc_l_tmp_class_field_load_result_n332).hxc_ownedSession;
      hxc_l_gc_roots[257] = (const void *)hxc_l_tmp_class_field_load_result_n333;
      struct hxc_caxecraft_domain_GameSession *hxc_l_session = hxc_l_tmp_class_field_load_result_n333;
      struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n334 = hxc_l_session;
      hxc_l_gc_roots[258] = (const void *)hxc_l_tmp_load_result_n334;
      if (hxc_l_tmp_load_result_n334 == NULL)
      {
        abort();
      }
      struct hxc_caxecraft_domain_GameView hxc_l_tmp_instance_call_result_n335 = hxc_caxecraft_domain_GameSession_view(hxc_l_tmp_load_result_n334);
      hxc_l_initialView = hxc_l_tmp_instance_call_result_n335;
      if (!hxc_l_initialView.hxc_valid)
      {
        hxc_l_quit = true;
      }
      struct hxc_caxecraft_domain_Character hxc_l_character = hxc_l_initialView.hxc_localPlayer;
      bool hxc_l_recapturedThisFrame = false;
      bool hxc_l_resetMotionThisFrame = false;
      float hxc_l_tmp_native_call_result_n338 = GetFrameTime();
      double hxc_l_frameSeconds = (double)hxc_l_tmp_native_call_result_n338;
      if (hxc_l_frameSeconds > 0.25)
      {
        hxc_l_frameSeconds = 0.25;
      }
      bool hxc_l_tmp_native_call_result_n340 = IsWindowFocused();
      bool hxc_l_focused = hxc_l_tmp_native_call_result_n340;
      bool hxc_l_tmp_call_result_n342 = hxc_caxecraft_app_AppScreen_capturesPointer(hxc_l_screen);
      bool hxc_l_tmp_call_result_n344 = hxc_caxecraft_app_AppScreen_pausesSimulation(hxc_l_screen);
      bool hxc_l_tmp_load_result_n345 = hxc_l_focused;
      struct hxc_caxecraft_app_RaylibGameInputSample hxc_l_tmp_call_result_n347 = hxc_caxecraft_app_RaylibGameInput_sampleGameInput(hxc_l_tmp_call_result_n342, hxc_l_tmp_call_result_n344, hxc_l_tmp_load_result_n345, hxc_l_frameSeconds);
      struct hxc_caxecraft_app_RaylibGameInputSample hxc_l_realInput = hxc_l_tmp_call_result_n347;
      struct hxc_caxecraft_pilot_GameInputFrame hxc_l_frameInput = hxc_l_realInput.hxc_frame;
      int32_t hxc_l_promptDevice = hxc_l_realInput.hxc_promptDevice;
      bool hxc_l_tmp_call_result_n350 = hxc_caxecraft_app_RaylibGameInput_debugHudTogglePressed();
      if (hxc_l_tmp_call_result_n350)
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
      bool hxc_l_tmp_call_result_n371 = hxc_caxecraft_app_AppScreen_capturesPointer(hxc_l_screen);
      bool hxc_l_tmp_call_result_n372 = hxc_caxecraft_app_RaylibGameInput_cameraTogglePressed(hxc_l_tmp_call_result_n371);
      bool hxc_l_cameraTogglePressed = hxc_l_tmp_call_result_n372;
      enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n373 = hxc_l_screen;
      bool hxc_l_tmp_load_result_n374 = hxc_l_focused;
      bool hxc_l_tmp_call_result_n376 = hxc_caxecraft_app_AppScreen_stopsEditorTestPlay(hxc_l_tmp_load_result_n373, hxc_l_tmp_load_result_n374, hxc_l_pausePressed);
      if (!hxc_l_tmp_call_result_n376)
      {
        hxc_l_gc_roots[284] = (const void *)NULL;
        struct hxc_caxecraft_content_CampaignLevel *hxc_l_requestedCampaignLevel = NULL;
        hxc_l_gc_roots[285] = (const void *)NULL;
        struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_requestedCampaignPortal = NULL;
        if (hxc_l_screen == hxc_caxecraft_app_AppScreen_Playing)
        {
          hxc_l_gc_roots[321] = (const void *)hxc_l_pendingCampaignPortal;
          hxc_l_requestedCampaignPortal = hxc_l_pendingCampaignPortal;
          hxc_l_gc_roots[322] = (const void *)NULL;
          hxc_l_pendingCampaignPortal = NULL;
        }
        bool hxc_l_tmp_load_result_n440 = hxc_l_loadingAtFrameStart;
        bool hxc_l_tmp_short_circuit_result_n194 = hxc_l_tmp_load_result_n440;
        if (hxc_l_tmp_load_result_n440)
        {
          hxc_l_tmp_short_circuit_result_n194 = hxc_l_loadingFramePresented;
        }
        if (hxc_l_tmp_short_circuit_result_n194)
        {
          hxc_l_gc_roots[323] = (const void *)hxc_l_pendingCampaignLevel;
          hxc_l_requestedCampaignLevel = hxc_l_pendingCampaignLevel;
        }
        bool hxc_l_requestedFromCampaignMenu = false;
        struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n444 = hxc_l_requestedCampaignLevel;
        hxc_l_gc_roots[324] = (const void *)hxc_l_tmp_load_result_n444;
        hxc_l_gc_roots[325] = (const void *)NULL;
        bool hxc_l_tmp_short_circuit_result_n197 = hxc_l_tmp_load_result_n444 != NULL;
        if (hxc_l_tmp_load_result_n444 != NULL)
        {
          hxc_l_tmp_short_circuit_result_n197 = hxc_l_loadingAtFrameStart;
        }
        bool hxc_l_requestedFromAuthoredExit = hxc_l_tmp_short_circuit_result_n197;
        bool hxc_l_tmp_load_result_n447 = hxc_l_quit;
        bool hxc_l_tmp_short_circuit_result_n198 = !hxc_l_tmp_load_result_n447;
        if (!hxc_l_tmp_load_result_n447)
        {
          enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n448 = hxc_l_screen;
          bool hxc_l_tmp_call_result_n450 = hxc_caxecraft_app_TitleMenuFlow_allowsCampaignTravel(hxc_l_tmp_load_result_n448, hxc_l_selectedMode);
          hxc_l_tmp_short_circuit_result_n198 = hxc_l_tmp_call_result_n450;
        }
        bool hxc_l_tmp_short_circuit_load_result_n451 = hxc_l_tmp_short_circuit_result_n198;
        bool hxc_l_tmp_short_circuit_result_n199 = hxc_l_tmp_short_circuit_load_result_n451;
        if (hxc_l_tmp_short_circuit_load_result_n451)
        {
          hxc_l_tmp_short_circuit_result_n199 = hxc_l_travelPressed;
        }
        if (hxc_l_tmp_short_circuit_result_n199)
        {
          hxc_l_gc_roots[326] = (const void *)hxc_l_campaign;
          struct hxc_caxecraft_content_CampaignManifest *hxc_l_selectedCampaign_h83fbcd95d4c2 = hxc_l_campaign;
          hxc_l_gc_roots[327] = (const void *)hxc_l_campaignLevel;
          struct hxc_caxecraft_content_CampaignLevel *hxc_l_sourceLevel_h94d712a3e1e6 = hxc_l_campaignLevel;
          struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n456 = hxc_l_selectedCampaign_h83fbcd95d4c2;
          hxc_l_gc_roots[328] = (const void *)hxc_l_tmp_load_result_n456;
          hxc_l_gc_roots[329] = (const void *)NULL;
          bool hxc_l_tmp_short_circuit_result_n202 = hxc_l_tmp_load_result_n456 != NULL;
          if (hxc_l_tmp_load_result_n456 != NULL)
          {
            hxc_l_gc_roots[330] = (const void *)hxc_l_sourceLevel_h94d712a3e1e6;
            hxc_l_gc_roots[331] = (const void *)NULL;
            hxc_l_tmp_short_circuit_result_n202 = hxc_l_sourceLevel_h94d712a3e1e6 != NULL;
          }
          if (hxc_l_tmp_short_circuit_result_n202)
          {
            struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n459 = hxc_l_selectedCampaign_h83fbcd95d4c2;
            hxc_l_gc_roots[332] = (const void *)hxc_l_tmp_load_result_n459;
            if (hxc_l_tmp_load_result_n459 == NULL)
            {
              abort();
            }
            struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n460 = hxc_l_sourceLevel_h94d712a3e1e6;
            hxc_l_gc_roots[333] = (const void *)hxc_l_tmp_load_result_n460;
            if (hxc_l_tmp_load_result_n460 == NULL)
            {
              abort();
            }
            hxc_string hxc_l_tmp_class_field_load_result_n461 = (*hxc_l_tmp_load_result_n460).hxc_id;
            struct hxc_caxecraft_content_CampaignTransition *hxc_l_tmp_instance_call_result_n462 = hxc_caxecraft_content_CampaignManifest_unambiguousTransitionFrom(hxc_l_tmp_load_result_n459, hxc_l_tmp_class_field_load_result_n461);
            hxc_l_gc_roots[334] = (const void *)hxc_l_tmp_instance_call_result_n462;
            struct hxc_caxecraft_content_CampaignTransition *hxc_l_transition_h5a603976f3f7 = hxc_l_tmp_instance_call_result_n462;
            hxc_l_gc_roots[335] = (const void *)hxc_l_transition_h5a603976f3f7;
            hxc_l_gc_roots[336] = (const void *)NULL;
            if (hxc_l_transition_h5a603976f3f7 == NULL)
            {
              struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n464 = hxc_l_sourceLevel_h94d712a3e1e6;
              hxc_l_gc_roots[337] = (const void *)hxc_l_tmp_load_result_n464;
              if (hxc_l_tmp_load_result_n464 == NULL)
              {
                abort();
              }
              hxc_string hxc_l_tmp_class_field_load_result_n465 = (*hxc_l_tmp_load_result_n464).hxc_id;
              hxc_string hxc_l_tmp_string_concat_result_n466 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
              if (hxc_string_concat_ref((hxc_string){ (const uint8_t *)"caxecraft: campaign travel requires exactly one outgoing transition from ", 73, true, NULL }, hxc_l_tmp_class_field_load_result_n465, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n466) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_l_tmp_sys_println_string_argument_owner_n204 = hxc_l_tmp_string_concat_result_n466;
              if (hxc_io_println(hxc_l_tmp_sys_println_string_argument_owner_n204) != HXC_STATUS_OK)
              {
                if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n204) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_record_afcab840_destroy(&hxc_l_initialView);
                hxc_record_afcab840_destroy(&hxc_l_initialPresentation);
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
              if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n204) != HXC_STATUS_OK)
              {
                abort();
              }
            }
            else
            {
              struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n468 = hxc_l_selectedCampaign_h83fbcd95d4c2;
              hxc_l_gc_roots[338] = (const void *)hxc_l_tmp_load_result_n468;
              if (hxc_l_tmp_load_result_n468 == NULL)
              {
                abort();
              }
              struct hxc_caxecraft_content_CampaignTransition *hxc_l_tmp_load_result_n469 = hxc_l_transition_h5a603976f3f7;
              hxc_l_gc_roots[339] = (const void *)hxc_l_tmp_load_result_n469;
              if (hxc_l_tmp_load_result_n469 == NULL)
              {
                abort();
              }
              hxc_string hxc_l_tmp_class_field_load_result_n470 = (*hxc_l_tmp_load_result_n469).hxc_destinationLevel;
              struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_instance_call_result_n471 = hxc_caxecraft_content_CampaignManifest_level(hxc_l_tmp_load_result_n468, hxc_l_tmp_class_field_load_result_n470);
              hxc_l_gc_roots[340] = (const void *)hxc_l_tmp_instance_call_result_n471;
              struct hxc_caxecraft_content_CampaignLevel *hxc_l_destination_h34c76a912ac0 = hxc_l_tmp_instance_call_result_n471;
              hxc_l_gc_roots[341] = (const void *)hxc_l_destination_h34c76a912ac0;
              hxc_l_gc_roots[342] = (const void *)NULL;
              if (hxc_l_destination_h34c76a912ac0 == NULL)
              {
                if (hxc_io_println((hxc_string){ (const uint8_t *)"caxecraft: campaign destination disappeared after manifest validation", 69, true, NULL }) != HXC_STATUS_OK)
                {
                  abort();
                }
              }
              else
              {
                hxc_l_gc_roots[343] = (const void *)hxc_l_destination_h34c76a912ac0;
                hxc_l_requestedCampaignLevel = hxc_l_destination_h34c76a912ac0;
              }
            }
          }
        }
        bool hxc_l_tmp_call_result_n475 = hxc_caxecraft_app_AppScreen_showsCampaignSelection(hxc_l_screen);
        bool hxc_l_tmp_short_circuit_result_n206 = hxc_l_tmp_call_result_n475;
        if (hxc_l_tmp_call_result_n475)
        {
          hxc_l_tmp_short_circuit_result_n206 = hxc_l_focused;
        }
        if (hxc_l_tmp_short_circuit_result_n206)
        {
          bool hxc_l_tmp_native_call_result_n478 = IsKeyPressed((int32_t)76);
          if (hxc_l_tmp_native_call_result_n478)
          {
            struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n479 = hxc_l_uiCatalog;
            hxc_l_gc_roots[344] = (const void *)hxc_l_tmp_load_result_n479;
            if (hxc_l_tmp_load_result_n479 == NULL)
            {
              abort();
            }
            int32_t hxc_l_tmp_instance_call_result_n481 = hxc_caxecraft_localization_RuntimeUiCatalog_nextLocale(hxc_l_tmp_load_result_n479, hxc_l_locale);
            hxc_l_locale = hxc_l_tmp_instance_call_result_n481;
          }
          struct Vector2 hxc_l_tmp_native_call_result_n482 = GetMousePosition();
          struct Vector2 hxc_l_campaignMouse = hxc_l_tmp_native_call_result_n482;
          double hxc_l_tmp_static_call_argument_0_n209 = (double)hxc_l_campaignMouse.x;
          double hxc_l_tmp_static_call_argument_1_n210 = (double)hxc_l_campaignMouse.y;
          int32_t hxc_l_tmp_native_call_result_n487 = GetScreenWidth();
          int32_t hxc_l_tmp_static_call_argument_2_n211 = (int32_t)hxc_l_tmp_native_call_result_n487;
          int32_t hxc_l_tmp_native_call_result_n488 = GetScreenHeight();
          int32_t hxc_l_tmp_static_call_argument_3_n212 = (int32_t)hxc_l_tmp_native_call_result_n488;
          struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n489 = hxc_l_campaign;
          hxc_l_gc_roots[345] = (const void *)hxc_l_tmp_load_result_n489;
          hxc_l_gc_roots[346] = (const void *)NULL;
          int32_t hxc_l_tmp_conditional_result_n213 = 0;
          if (hxc_l_tmp_load_result_n489 == NULL)
          {
            hxc_l_tmp_conditional_result_n213 = 0;
          }
          else
          {
            struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n490 = hxc_l_campaign;
            hxc_l_gc_roots[347] = (const void *)hxc_l_tmp_load_result_n490;
            if (hxc_l_tmp_load_result_n490 == NULL)
            {
              abort();
            }
            struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n491 = (*hxc_l_tmp_load_result_n490).hxc_admittedLevels;
            hxc_l_gc_roots[348] = (const void *)hxc_l_tmp_class_field_load_result_n491;
            int32_t hxc_l_tmp_array_length_result_n492;
            if (hxc_array_ref_length(hxc_l_tmp_class_field_load_result_n491, &hxc_l_tmp_array_length_result_n492) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_tmp_conditional_result_n213 = hxc_l_tmp_array_length_result_n492;
          }
          int32_t hxc_l_tmp_conditional_load_result_n493 = hxc_l_tmp_conditional_result_n213;
          int32_t hxc_l_tmp_load_result_n494 = hxc_l_selectedCampaignLevelIndex;
          double hxc_l_tmp_static_call_argument_0_load_result_n495 = hxc_l_tmp_static_call_argument_0_n209;
          double hxc_l_tmp_static_call_argument_1_load_result_n496 = hxc_l_tmp_static_call_argument_1_n210;
          int32_t hxc_l_tmp_static_call_argument_2_load_result_n497 = hxc_l_tmp_static_call_argument_2_n211;
          struct hxc_caxecraft_app_CampaignMenuHit hxc_l_tmp_call_result_n499 = hxc_caxecraft_app_CampaignMenu_selectionAt(hxc_l_tmp_static_call_argument_0_load_result_n495, hxc_l_tmp_static_call_argument_1_load_result_n496, hxc_l_tmp_static_call_argument_2_load_result_n497, hxc_l_tmp_static_call_argument_3_n212, hxc_l_tmp_conditional_load_result_n493, hxc_l_tmp_load_result_n494);
          struct hxc_caxecraft_app_CampaignMenuHit hxc_l_campaignChoice = hxc_l_tmp_call_result_n499;
          bool hxc_l_tmp_native_call_result_n500 = IsMouseButtonPressed((int32_t)0);
          bool hxc_l_campaignPointerPressed = hxc_l_tmp_native_call_result_n500;
          int32_t hxc_l_tmp_record_field_selectedLevelIndex_n216 = hxc_l_selectedCampaignLevelIndex;
          struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n502 = hxc_l_campaign;
          hxc_l_gc_roots[349] = (const void *)hxc_l_tmp_load_result_n502;
          hxc_l_gc_roots[350] = (const void *)NULL;
          int32_t hxc_l_tmp_conditional_result_n217 = 0;
          if (hxc_l_tmp_load_result_n502 == NULL)
          {
            hxc_l_tmp_conditional_result_n217 = 0;
          }
          else
          {
            struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n503 = hxc_l_campaign;
            hxc_l_gc_roots[351] = (const void *)hxc_l_tmp_load_result_n503;
            if (hxc_l_tmp_load_result_n503 == NULL)
            {
              abort();
            }
            struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n504 = (*hxc_l_tmp_load_result_n503).hxc_admittedLevels;
            hxc_l_gc_roots[352] = (const void *)hxc_l_tmp_class_field_load_result_n504;
            int32_t hxc_l_tmp_array_length_result_n505;
            if (hxc_array_ref_length(hxc_l_tmp_class_field_load_result_n504, &hxc_l_tmp_array_length_result_n505) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_tmp_conditional_result_n217 = hxc_l_tmp_array_length_result_n505;
          }
          int32_t hxc_l_tmp_conditional_load_result_n506 = hxc_l_tmp_conditional_result_n217;
          bool hxc_l_tmp_load_result_n507 = hxc_l_menuNextPressed;
          bool hxc_l_tmp_load_result_n508 = hxc_l_menuConfirmPressed;
          bool hxc_l_tmp_load_result_n509 = hxc_l_pausePressed;
          struct hxc_caxecraft_app_CampaignMenuHit hxc_l_tmp_load_result_n510 = hxc_l_campaignChoice;
          bool hxc_l_tmp_load_result_n511 = hxc_l_campaignPointerPressed;
          struct hxc_caxecraft_app_CampaignMenuFrameOutcome hxc_l_tmp_call_result_n514 = hxc_caxecraft_app_CampaignMenuFlow_advanceCampaignMenuFrame((struct hxc_caxecraft_app_CampaignMenuFrameInput){ .hxc_cancelSelection = hxc_l_tmp_load_result_n509, .hxc_confirmSelection = hxc_l_tmp_load_result_n508, .hxc_cycleSelection = hxc_l_tmp_load_result_n507, .hxc_levelCount = hxc_l_tmp_conditional_load_result_n506, .hxc_pointerHit = hxc_l_tmp_load_result_n510, .hxc_pointerPressed = hxc_l_tmp_load_result_n511, .hxc_selectedLevelIndex = hxc_l_tmp_record_field_selectedLevelIndex_n216, .hxc_selectionEnabled = true });
          struct hxc_caxecraft_app_CampaignMenuFrameOutcome hxc_l_campaignFrame = hxc_l_tmp_call_result_n514;
          hxc_l_selectedCampaignLevelIndex = hxc_l_campaignFrame.hxc_selectedLevelIndex;
          if (hxc_l_campaignFrame.hxc_backRequested)
          {
            enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n518 = hxc_caxecraft_app_AppScreen_closeCampaignSelection(hxc_l_screen);
            hxc_l_screen = hxc_l_tmp_call_result_n518;
            hxc_l_accumulator = 0.0;
            hxc_l_resetMotionThisFrame = true;
          }
          else
          {
            struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n519 = hxc_l_campaign;
            hxc_l_gc_roots[353] = (const void *)hxc_l_tmp_load_result_n519;
            hxc_l_gc_roots[354] = (const void *)NULL;
            bool hxc_l_tmp_short_circuit_result_n218 = hxc_l_tmp_load_result_n519 != NULL;
            if (hxc_l_tmp_load_result_n519 != NULL)
            {
              hxc_l_tmp_short_circuit_result_n218 = hxc_l_campaignFrame.hxc_launchRequested;
            }
            if (hxc_l_tmp_short_circuit_result_n218)
            {
              struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n522 = hxc_l_campaign;
              hxc_l_gc_roots[355] = (const void *)hxc_l_tmp_load_result_n522;
              if (hxc_l_tmp_load_result_n522 == NULL)
              {
                abort();
              }
              struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n523 = (*hxc_l_tmp_load_result_n522).hxc_admittedLevels;
              hxc_l_gc_roots[356] = (const void *)hxc_l_tmp_class_field_load_result_n523;
              struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_array_get_result_n525;
              if (hxc_array_ref_get_copy(hxc_l_tmp_class_field_load_result_n523, (size_t)hxc_l_selectedCampaignLevelIndex, &hxc_l_tmp_array_get_result_n525) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_l_gc_roots[357] = (const void *)hxc_l_tmp_array_get_result_n525;
              hxc_l_requestedCampaignLevel = hxc_l_tmp_array_get_result_n525;
              hxc_l_requestedFromCampaignMenu = true;
            }
          }
        }
        bool hxc_l_tmp_call_result_n527 = hxc_caxecraft_app_AppScreen_showsTitle(hxc_l_screen);
        bool hxc_l_tmp_short_circuit_result_n219 = hxc_l_tmp_call_result_n527;
        if (hxc_l_tmp_call_result_n527)
        {
          hxc_l_tmp_short_circuit_result_n219 = hxc_l_focused;
        }
        if (hxc_l_tmp_short_circuit_result_n219)
        {
          enum hxc_caxecraft_app_AppScreen hxc_l_screenBeforeMenu = hxc_l_screen;
          int32_t hxc_l_modeBeforeMenu = hxc_l_selectedMode;
          bool hxc_l_tmp_native_call_result_n532 = IsKeyPressed((int32_t)76);
          if (hxc_l_tmp_native_call_result_n532)
          {
            struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n533 = hxc_l_uiCatalog;
            hxc_l_gc_roots[361] = (const void *)hxc_l_tmp_load_result_n533;
            if (hxc_l_tmp_load_result_n533 == NULL)
            {
              abort();
            }
            int32_t hxc_l_tmp_instance_call_result_n535 = hxc_caxecraft_localization_RuntimeUiCatalog_nextLocale(hxc_l_tmp_load_result_n533, hxc_l_locale);
            hxc_l_locale = hxc_l_tmp_instance_call_result_n535;
          }
          struct Vector2 hxc_l_tmp_native_call_result_n536 = GetMousePosition();
          struct Vector2 hxc_l_menuMouse = hxc_l_tmp_native_call_result_n536;
          struct Vector2 hxc_l_tmp_load_result_n537 = hxc_l_menuMouse;
          struct Vector2 hxc_l_tmp_load_result_n539 = hxc_l_menuMouse;
          int32_t hxc_l_tmp_native_call_result_n541 = GetScreenWidth();
          int32_t hxc_l_tmp_native_call_result_n542 = GetScreenHeight();
          int32_t hxc_l_tmp_call_result_n543 = hxc_caxecraft_app_TitleMenu_selectionAt((double)hxc_l_tmp_load_result_n537.x, (double)hxc_l_tmp_load_result_n539.y, (int32_t)hxc_l_tmp_native_call_result_n541, (int32_t)hxc_l_tmp_native_call_result_n542);
          int32_t hxc_l_hovered = hxc_l_tmp_call_result_n543;
          int32_t hxc_l_tmp_load_result_n544 = hxc_l_hovered;
          bool hxc_l_tmp_short_circuit_result_n225 = hxc_l_tmp_load_result_n544 >= 0;
          if (hxc_l_tmp_load_result_n544 >= 0)
          {
            bool hxc_l_tmp_native_call_result_n545 = IsMouseButtonPressed((int32_t)0);
            hxc_l_tmp_short_circuit_result_n225 = hxc_l_tmp_native_call_result_n545;
          }
          bool hxc_l_pointerPressed = hxc_l_tmp_short_circuit_result_n225;
          enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n547 = hxc_l_screen;
          struct hxc_caxecraft_app_TitleMenuState hxc_l_tmp_call_result_n549 = hxc_caxecraft_app_TitleMenuFlow_titleMenuState(hxc_l_tmp_load_result_n547, hxc_l_selectedMode);
          struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n550 = hxc_l_campaign;
          hxc_l_gc_roots[362] = (const void *)hxc_l_tmp_load_result_n550;
          hxc_l_gc_roots[363] = (const void *)NULL;
          bool hxc_l_tmp_load_result_n551 = hxc_l_menuNextPressed;
          bool hxc_l_tmp_load_result_n552 = hxc_l_menuConfirmPressed;
          int32_t hxc_l_tmp_load_result_n553 = hxc_l_hovered;
          struct hxc_caxecraft_app_TitleMenuState hxc_l_tmp_call_result_n556 = hxc_caxecraft_app_TitleMenuFlow_advanceTitleMenuFrame((struct hxc_caxecraft_app_TitleMenuFrameInput){ .hxc_campaignAvailable = hxc_l_tmp_load_result_n550 != NULL, .hxc_confirmMode = hxc_l_tmp_load_result_n552, .hxc_cycleMode = hxc_l_tmp_load_result_n551, .hxc_pointerChoice = hxc_l_tmp_load_result_n553, .hxc_pointerPressed = hxc_l_pointerPressed, .hxc_state = hxc_l_tmp_call_result_n549 });
          struct hxc_caxecraft_app_TitleMenuState hxc_l_menuState = hxc_l_tmp_call_result_n556;
          hxc_l_screen = hxc_l_menuState.hxc_screen;
          hxc_l_selectedMode = hxc_l_menuState.hxc_mode;
          enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n559 = hxc_l_screen;
          enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n560 = hxc_l_screenBeforeMenu;
          bool hxc_l_tmp_short_circuit_result_n227 = hxc_l_tmp_load_result_n559 != hxc_l_tmp_load_result_n560;
          if (!(hxc_l_tmp_load_result_n559 != hxc_l_tmp_load_result_n560))
          {
            int32_t hxc_l_tmp_load_result_n561 = hxc_l_selectedMode;
            hxc_l_tmp_short_circuit_result_n227 = hxc_l_tmp_load_result_n561 != hxc_l_modeBeforeMenu;
          }
          if (hxc_l_tmp_short_circuit_result_n227)
          {
            hxc_l_accumulator = 0.0;
            hxc_l_resetMotionThisFrame = true;
          }
          enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n564 = hxc_l_screenBeforeMenu;
          bool hxc_l_tmp_short_circuit_result_n228 = hxc_l_tmp_load_result_n564 == hxc_caxecraft_app_AppScreen_Title;
          if (hxc_l_tmp_load_result_n564 == hxc_caxecraft_app_AppScreen_Title)
          {
            bool hxc_l_tmp_call_result_n567 = hxc_caxecraft_app_AppScreen_isPlaying(hxc_l_screen);
            hxc_l_tmp_short_circuit_result_n228 = hxc_l_tmp_call_result_n567;
          }
          if (hxc_l_tmp_short_circuit_result_n228)
          {
            hxc_l_recapturedThisFrame = true;
            DisableCursor();
          }
          else
          {
            bool hxc_l_tmp_call_result_n570 = hxc_caxecraft_app_AppScreen_showsEditor(hxc_l_screen);
            if (hxc_l_tmp_call_result_n570)
            {
              EnableCursor();
            }
          }
        }
        hxc_l_gc_roots[358] = (const void *)hxc_l_requestedCampaignLevel;
        struct hxc_caxecraft_content_CampaignLevel *hxc_l_destination_hf0f36b9666ba = hxc_l_requestedCampaignLevel;
        hxc_l_gc_roots[359] = (const void *)hxc_l_requestedCampaignPortal;
        hxc_l_gc_roots[360] = (const void *)NULL;
        if (hxc_l_requestedCampaignPortal != NULL)
        {
          hxc_l_gc_roots[364] = (const void *)hxc_l_requestedCampaignPortal;
          struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_class_field_load_result_n574 = (*hxc_l_requestedCampaignPortal).hxc_destinationValue;
          hxc_l_gc_roots[365] = (const void *)hxc_l_tmp_class_field_load_result_n574;
          hxc_l_destination_hf0f36b9666ba = hxc_l_tmp_class_field_load_result_n574;
        }
        hxc_l_gc_roots[366] = (const void *)hxc_l_destination_hf0f36b9666ba;
        hxc_l_gc_roots[367] = (const void *)NULL;
        if (hxc_l_destination_hf0f36b9666ba != NULL)
        {
          int32_t hxc_l_tmp_record_field_load_result_n576 = hxc_l_character.hxc_id;
          int32_t hxc_l_tmp_record_field_load_result_n577 = hxc_l_character.hxc_vitals.hxc_health;
          struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n578 = hxc_l_contentRegistry;
          hxc_l_gc_roots[368] = (const void *)hxc_l_tmp_load_result_n578;
          if (hxc_l_tmp_load_result_n578 == NULL)
          {
            abort();
          }
          struct hxc_caxecraft_domain_AquaticProfile hxc_l_tmp_instance_call_result_n579 = hxc_caxecraft_content_RuntimeContentRegistry_defaultAquaticProfile(hxc_l_tmp_load_result_n578);
          struct hxc_caxecraft_content_LevelPlayerOptions hxc_l_playerOptions = (struct hxc_caxecraft_content_LevelPlayerOptions){ .hxc_aquaticProfile = hxc_l_tmp_instance_call_result_n579, .hxc_entityId = hxc_l_tmp_record_field_load_result_n576, .hxc_initialHealth = hxc_l_tmp_record_field_load_result_n577 };
          struct hxc_caxecraft_content_ContentGenerationSequence *hxc_l_tmp_load_result_n581 = hxc_l_generationSequence;
          hxc_l_gc_roots[369] = (const void *)hxc_l_tmp_load_result_n581;
          if (hxc_l_tmp_load_result_n581 == NULL)
          {
            abort();
          }
          int32_t hxc_l_tmp_instance_call_result_n582 = hxc_caxecraft_content_ContentGenerationSequence_allocate(hxc_l_tmp_load_result_n581);
          int32_t hxc_l_nextGeneration = hxc_l_tmp_instance_call_result_n582;
          hxc_l_gc_roots[370] = (const void *)NULL;
          struct hxc_caxecraft_app_StagedPlayableLevel *hxc_l_stagedDestination = NULL;
          hxc_l_gc_roots[371] = (const void *)hxc_l_requestedCampaignPortal;
          hxc_l_gc_roots[372] = (const void *)NULL;
          if (hxc_l_requestedCampaignPortal != NULL)
          {
            hxc_l_gc_roots[374] = (const void *)hxc_l_requestedCampaignPortal;
            struct hxc_caxecraft_app_StagedPlayableLevel *hxc_l_tmp_class_field_load_result_n585 = (*hxc_l_requestedCampaignPortal).hxc_stagedValue;
            hxc_l_gc_roots[375] = (const void *)hxc_l_tmp_class_field_load_result_n585;
            hxc_l_stagedDestination = hxc_l_tmp_class_field_load_result_n585;
          }
          hxc_l_gc_roots[376] = (const void *)hxc_l_stagedDestination;
          hxc_l_gc_roots[377] = (const void *)NULL;
          if (hxc_l_stagedDestination == NULL)
          {
            struct hxc_caxecraft_content_ContentPackageStore *hxc_l_tmp_load_result_n587 = hxc_l_contentStore;
            hxc_l_gc_roots[378] = (const void *)hxc_l_tmp_load_result_n587;
            struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n588 = hxc_l_destination_hf0f36b9666ba;
            hxc_l_gc_roots[379] = (const void *)hxc_l_tmp_load_result_n588;
            int32_t hxc_l_tmp_load_result_n589 = hxc_l_nextGeneration;
            struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n590 = hxc_l_contentRegistry;
            hxc_l_gc_roots[380] = (const void *)hxc_l_tmp_load_result_n590;
            if (hxc_l_tmp_load_result_n590 == NULL)
            {
              abort();
            }
            struct hxc_compiler_interface_dispatch_caxecraft_scenario_ScenarioContentRegistry_value hxc_l_tmp_interface_value_n591 = (struct hxc_compiler_interface_dispatch_caxecraft_scenario_ScenarioContentRegistry_value){ .object = hxc_l_tmp_load_result_n590, .table = &hxc_itable_compiler_interface_dispatch_caxecraft_content_RuntimeContentRegistry_itable_layout_caxecraf_hb3f384641e1a61bf };
            hxc_l_gc_roots[381] = (const void *)hxc_l_tmp_interface_value_n591.object;
            hxc_l_gc_roots[382] = (const void *)hxc_l_contentRegistry;
            struct hxc_compiler_interface_dispatch_caxecraft_content_LevelContentResolver_value hxc_l_tmp_interface_value_n593 = (struct hxc_compiler_interface_dispatch_caxecraft_content_LevelContentResolver_value){ .object = hxc_l_contentRegistry, .table = &hxc_itable_compiler_interface_dispatch_caxecraft_content_RuntimeContentRegistry_itable_layout_caxecraf_h82ca4f24ca7a7b5a };
            hxc_l_gc_roots[383] = (const void *)hxc_l_tmp_interface_value_n593.object;
            struct hxc_caxecraft_content_CampaignLevelLoadResult hxc_l_tmp_call_result_n595 = hxc_caxecraft_content_CampaignRuntime_loadCampaignLevel(hxc_l_tmp_load_result_n587, hxc_l_tmp_load_result_n588, hxc_l_tmp_load_result_n589, hxc_l_tmp_interface_value_n591, hxc_l_tmp_interface_value_n593, hxc_l_playerOptions);
            hxc_l_gc_roots[384] = hxc_l_tmp_call_result_n595.hxc_tag == hxc_caxecraft_content_CampaignLevelLoadResult_CampaignLevelReady ? (const void *)hxc_l_tmp_call_result_n595.hxc_payload.hxc_CampaignLevelReady.hxc_candidate : NULL;
            hxc_l_g_h2849dd841bf5 = hxc_l_tmp_call_result_n595;
            hxc_l_gc_roots[385] = hxc_l_g_h2849dd841bf5.hxc_tag == hxc_caxecraft_content_CampaignLevelLoadResult_CampaignLevelReady ? (const void *)hxc_l_g_h2849dd841bf5.hxc_payload.hxc_CampaignLevelReady.hxc_candidate : NULL;
            switch (hxc_l_g_h2849dd841bf5.hxc_tag) {
              case hxc_caxecraft_content_CampaignLevelLoadResult_CampaignLevelReady:
                {
                  hxc_l_gc_roots[389] = hxc_l_g_h2849dd841bf5.hxc_tag == hxc_caxecraft_content_CampaignLevelLoadResult_CampaignLevelReady ? (const void *)hxc_l_g_h2849dd841bf5.hxc_payload.hxc_CampaignLevelReady.hxc_candidate : NULL;
                  if (hxc_l_g_h2849dd841bf5.hxc_tag != hxc_caxecraft_content_CampaignLevelLoadResult_CampaignLevelReady)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_RuntimeLevelCandidate *hxc_l_tmp_enum_payload_project_n598 = hxc_l_g_h2849dd841bf5.hxc_payload.hxc_CampaignLevelReady.hxc_candidate;
                  hxc_l_gc_roots[390] = (const void *)hxc_l_tmp_enum_payload_project_n598;
                  struct hxc_caxecraft_content_RuntimeLevelCandidate *hxc_l_candidate_h213b02423f4d = hxc_l_tmp_enum_payload_project_n598;
                  hxc_l_gc_roots[391] = (const void *)hxc_l_candidate_h213b02423f4d;
                  struct hxc_caxecraft_app_PlayableLevelStageResult hxc_l_tmp_call_result_n600 = hxc_caxecraft_app_ActivePlayableLevel_stage(hxc_l_candidate_h213b02423f4d);
                  hxc_l_gc_roots[392] = hxc_l_tmp_call_result_n600.hxc_tag == hxc_caxecraft_app_PlayableLevelStageResult_PlayableLevelStaged ? (const void *)hxc_l_tmp_call_result_n600.hxc_payload.hxc_PlayableLevelStaged.hxc_stage : NULL;
                  struct hxc_caxecraft_app_PlayableLevelStageResult hxc_l_g_hfbab2e12a646 = hxc_l_tmp_call_result_n600;
                  hxc_l_gc_roots[393] = hxc_l_g_hfbab2e12a646.hxc_tag == hxc_caxecraft_app_PlayableLevelStageResult_PlayableLevelStaged ? (const void *)hxc_l_g_hfbab2e12a646.hxc_payload.hxc_PlayableLevelStaged.hxc_stage : NULL;
                  switch (hxc_l_g_hfbab2e12a646.hxc_tag) {
                    case hxc_caxecraft_app_PlayableLevelStageResult_PlayableLevelStaged:
                      {
                        hxc_l_gc_roots[395] = hxc_l_g_hfbab2e12a646.hxc_tag == hxc_caxecraft_app_PlayableLevelStageResult_PlayableLevelStaged ? (const void *)hxc_l_g_hfbab2e12a646.hxc_payload.hxc_PlayableLevelStaged.hxc_stage : NULL;
                        if (hxc_l_g_hfbab2e12a646.hxc_tag != hxc_caxecraft_app_PlayableLevelStageResult_PlayableLevelStaged)
                        {
                          abort();
                        }
                        struct hxc_caxecraft_app_StagedPlayableLevel *hxc_l_tmp_enum_payload_project_n603 = hxc_l_g_hfbab2e12a646.hxc_payload.hxc_PlayableLevelStaged.hxc_stage;
                        hxc_l_gc_roots[396] = (const void *)hxc_l_tmp_enum_payload_project_n603;
                        struct hxc_caxecraft_app_StagedPlayableLevel *hxc_l_staged = hxc_l_tmp_enum_payload_project_n603;
                        hxc_l_gc_roots[397] = (const void *)hxc_l_staged;
                        hxc_l_stagedDestination = hxc_l_staged;
                        break;
                      }
                    case hxc_caxecraft_app_PlayableLevelStageResult_PlayableLevelStageRejected:
                      {
                        if (hxc_io_println((hxc_string){ (const uint8_t *)"caxecraft: campaign level lacks required playable bindings", 58, true, NULL }) != HXC_STATUS_OK)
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
                  break;
                }
              case hxc_caxecraft_content_CampaignLevelLoadResult_CampaignLevelRejected:
                {
                  hxc_l_gc_roots[394] = hxc_l_g_h2849dd841bf5.hxc_tag == hxc_caxecraft_content_CampaignLevelLoadResult_CampaignLevelReady ? (const void *)hxc_l_g_h2849dd841bf5.hxc_payload.hxc_CampaignLevelReady.hxc_candidate : NULL;
                  if (hxc_l_g_h2849dd841bf5.hxc_tag != hxc_caxecraft_content_CampaignLevelLoadResult_CampaignLevelRejected)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_CampaignLevelLoadError hxc_l_tmp_enum_payload_project_n606 = hxc_l_g_h2849dd841bf5.hxc_payload.hxc_CampaignLevelRejected.hxc_error;
                  hxc_l_error_hbfbb08e024b4 = hxc_l_tmp_enum_payload_project_n606;
                  if (hxc_enum_40863044_retain(&hxc_l_error_hbfbb08e024b4) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_call_result_n608 = hxc_caxecraft_app_CaxecraftApp_campaignLevelLoadFailure(hxc_l_error_hbfbb08e024b4);
                  hxc_l_tmp_string_concat_right_owner_n238 = hxc_l_tmp_call_result_n608;
                  hxc_string hxc_l_tmp_string_concat_result_n610 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                  if (hxc_string_concat_ref((hxc_string){ (const uint8_t *)"caxecraft: campaign level rejected: ", 36, true, NULL }, hxc_l_tmp_string_concat_right_owner_n238, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n610) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_l_tmp_sys_println_string_argument_owner_n239 = hxc_l_tmp_string_concat_result_n610;
                  if (hxc_io_println(hxc_l_tmp_sys_println_string_argument_owner_n239) != HXC_STATUS_OK)
                  {
                    if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n239) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n238) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_enum_40863044_destroy(&hxc_l_error_hbfbb08e024b4);
                    hxc_enum_5543d34a_destroy(&hxc_l_g_h2849dd841bf5);
                    hxc_record_afcab840_destroy(&hxc_l_initialView);
                    hxc_record_afcab840_destroy(&hxc_l_initialPresentation);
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
                  if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n239) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n238) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_enum_40863044_destroy(&hxc_l_error_hbfbb08e024b4);
                  break;
                }
              default:
                {
                  abort();
                }
            }
            hxc_enum_5543d34a_destroy(&hxc_l_g_h2849dd841bf5);
          }
          hxc_l_gc_roots[386] = (const void *)hxc_l_stagedDestination;
          struct hxc_caxecraft_app_StagedPlayableLevel *hxc_l_readyDestination = hxc_l_stagedDestination;
          struct hxc_caxecraft_domain_GameView hxc_l_tmp_load_result_n613 = hxc_l_initialView;
          struct hxc_caxecraft_domain_PlayerBelongings hxc_l_tmp_call_result_n615 = hxc_caxecraft_domain_PlayerBelongings_packBelongings(hxc_l_tmp_load_result_n613, hxc_l_itemDrops);
          hxc_l_belongings = hxc_l_tmp_call_result_n615;
          bool hxc_l_destinationPublished = false;
          hxc_l_gc_roots[387] = (const void *)hxc_l_readyDestination;
          hxc_l_gc_roots[388] = (const void *)NULL;
          if (hxc_l_readyDestination != NULL)
          {
            struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_load_result_n617 = hxc_l_activeLevel;
            hxc_l_gc_roots[398] = (const void *)hxc_l_tmp_load_result_n617;
            if (hxc_l_tmp_load_result_n617 == NULL)
            {
              abort();
            }
            hxc_l_gc_roots[399] = (const void *)hxc_l_readyDestination;
            struct hxc_caxecraft_app_PlayableLevelPublicationResult hxc_l_tmp_instance_call_result_n619 = hxc_caxecraft_app_ActivePlayableLevel_publishStaged(hxc_l_tmp_load_result_n617, hxc_l_readyDestination);
            struct hxc_caxecraft_app_PlayableLevelPublicationResult hxc_l_g_h97e1dc294ecb = hxc_l_tmp_instance_call_result_n619;
            switch (hxc_l_g_h97e1dc294ecb.hxc_tag) {
              case hxc_caxecraft_app_PlayableLevelPublicationResult_PlayableLevelPublished:
                {
                  if (hxc_l_g_h97e1dc294ecb.hxc_tag != hxc_caxecraft_app_PlayableLevelPublicationResult_PlayableLevelPublished)
                  {
                    abort();
                  }
                  int32_t hxc_l_tmp_enum_payload_project_n622 = hxc_l_g_h97e1dc294ecb.hxc_payload.hxc_PlayableLevelPublished.hxc_active;
                  int32_t hxc_l_selected = hxc_l_tmp_enum_payload_project_n622;
                  hxc_l_destinationPublished = true;
                  hxc_l_gc_roots[402] = (const void *)hxc_l_destination_hf0f36b9666ba;
                  hxc_l_campaignLevel = hxc_l_destination_hf0f36b9666ba;
                  struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n624 = hxc_l_destination_hf0f36b9666ba;
                  hxc_l_gc_roots[403] = (const void *)hxc_l_tmp_load_result_n624;
                  if (hxc_l_tmp_load_result_n624 == NULL)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_class_field_load_result_n625 = (*hxc_l_tmp_load_result_n624).hxc_id;
                  hxc_string hxc_l_tmp_string_assignment_replacement_owner_n245 = hxc_l_tmp_class_field_load_result_n625;
                  if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n245) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n626 = hxc_l_tmp_string_assignment_replacement_owner_n245;
                  if (hxc_string_release(&hxc_l_levelLabel) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_l_levelLabel = hxc_l_tmp_string_assignment_replacement_owned_load_result_n626;
                  hxc_l_gc_roots[404] = (const void *)hxc_l_campaign;
                  struct hxc_caxecraft_content_CampaignManifest *hxc_l_selectedCampaign_h1cb40ab71a81 = hxc_l_campaign;
                  hxc_l_gc_roots[405] = (const void *)hxc_l_selectedCampaign_h1cb40ab71a81;
                  hxc_l_gc_roots[406] = (const void *)NULL;
                  if (hxc_l_selectedCampaign_h1cb40ab71a81 != NULL)
                  {
                    int32_t hxc_l_g_h60610a4512a1 = 0;
                    struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n629 = hxc_l_selectedCampaign_h1cb40ab71a81;
                    hxc_l_gc_roots[407] = (const void *)hxc_l_tmp_load_result_n629;
                    if (hxc_l_tmp_load_result_n629 == NULL)
                    {
                      abort();
                    }
                    struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n630 = (*hxc_l_tmp_load_result_n629).hxc_admittedLevels;
                    hxc_l_gc_roots[408] = (const void *)hxc_l_tmp_class_field_load_result_n630;
                    int32_t hxc_l_tmp_array_length_result_n631;
                    if (hxc_array_ref_length(hxc_l_tmp_class_field_load_result_n630, &hxc_l_tmp_array_length_result_n631) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    int32_t hxc_l_g1_hd48d497b1d41 = hxc_l_tmp_array_length_result_n631;
                    while (1)
                    {
                      int32_t hxc_l_tmp_load_result_n632 = hxc_l_g_h60610a4512a1;
                      if (!(hxc_l_tmp_load_result_n632 < hxc_l_g1_hd48d497b1d41))
                      {
                        break;
                      }
                      int32_t hxc_l_tmp_increment_load_result_n634 = hxc_l_g_h60610a4512a1;
                      hxc_l_g_h60610a4512a1 = hxc_i32_add_wrapping(hxc_l_tmp_increment_load_result_n634, 1);
                      int32_t hxc_l_index_h12faf03614bb = hxc_l_tmp_increment_load_result_n634;
                      struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n635 = hxc_l_selectedCampaign_h1cb40ab71a81;
                      hxc_l_gc_roots[416] = (const void *)hxc_l_tmp_load_result_n635;
                      if (hxc_l_tmp_load_result_n635 == NULL)
                      {
                        abort();
                      }
                      struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n636 = (*hxc_l_tmp_load_result_n635).hxc_admittedLevels;
                      hxc_l_gc_roots[417] = (const void *)hxc_l_tmp_class_field_load_result_n636;
                      struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_array_get_result_n638;
                      if (hxc_array_ref_get_copy(hxc_l_tmp_class_field_load_result_n636, (size_t)hxc_l_index_h12faf03614bb, &hxc_l_tmp_array_get_result_n638) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_l_gc_roots[418] = (const void *)hxc_l_tmp_array_get_result_n638;
                      if (hxc_l_tmp_array_get_result_n638 == NULL)
                      {
                        abort();
                      }
                      hxc_string hxc_l_tmp_class_field_load_result_n639 = (*hxc_l_tmp_array_get_result_n638).hxc_id;
                      struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n640 = hxc_l_destination_hf0f36b9666ba;
                      hxc_l_gc_roots[419] = (const void *)hxc_l_tmp_load_result_n640;
                      if (hxc_l_tmp_load_result_n640 == NULL)
                      {
                        abort();
                      }
                      hxc_string hxc_l_tmp_class_field_load_result_n641 = (*hxc_l_tmp_load_result_n640).hxc_id;
                      bool hxc_l_tmp_string_equality_result_n250 = hxc_l_tmp_class_field_load_result_n639.data == NULL || hxc_l_tmp_class_field_load_result_n641.data == NULL ? hxc_l_tmp_class_field_load_result_n639.data == hxc_l_tmp_class_field_load_result_n641.data : hxc_l_tmp_class_field_load_result_n639.byte_length == hxc_l_tmp_class_field_load_result_n641.byte_length && (hxc_l_tmp_class_field_load_result_n639.byte_length == 0 || memcmp(hxc_l_tmp_class_field_load_result_n639.data, hxc_l_tmp_class_field_load_result_n641.data, hxc_l_tmp_class_field_load_result_n639.byte_length) == 0);
                      if (hxc_l_tmp_string_equality_result_n250)
                      {
                        hxc_l_selectedCampaignLevelIndex = hxc_l_index_h12faf03614bb;
                      }
                    }
                  }
                  struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_load_result_n645 = hxc_l_activeLevel;
                  hxc_l_gc_roots[409] = (const void *)hxc_l_tmp_load_result_n645;
                  if (hxc_l_tmp_load_result_n645 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_class_field_load_result_n646 = (*hxc_l_tmp_load_result_n645).hxc_activeView;
                  hxc_l_gc_roots[410] = (const void *)hxc_l_tmp_class_field_load_result_n646;
                  hxc_l_levelView_h37960af8bef4 = hxc_l_tmp_class_field_load_result_n646;
                  hxc_l_gc_roots[411] = (const void *)hxc_l_activeLevel;
                  struct hxc_caxecraft_content_ActiveContent *hxc_l_tmp_class_field_load_result_n648 = (*hxc_l_activeLevel).hxc_content;
                  hxc_l_gc_roots[412] = (const void *)hxc_l_tmp_class_field_load_result_n648;
                  if (hxc_l_tmp_class_field_load_result_n648 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_LoadedContentGeneration *hxc_l_tmp_class_field_load_result_n649 = (*hxc_l_tmp_class_field_load_result_n648).hxc_active;
                  hxc_l_gc_roots[413] = (const void *)hxc_l_tmp_class_field_load_result_n649;
                  if (hxc_l_tmp_class_field_load_result_n649 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_class_field_load_result_n650 = (*hxc_l_tmp_class_field_load_result_n649).hxc_ownedSession;
                  hxc_l_gc_roots[414] = (const void *)hxc_l_tmp_class_field_load_result_n650;
                  hxc_l_session = hxc_l_tmp_class_field_load_result_n650;
                  struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n651 = hxc_l_session;
                  hxc_l_gc_roots[415] = (const void *)hxc_l_tmp_load_result_n651;
                  struct hxc_caxecraft_domain_PlayerArrival hxc_l_tmp_call_result_n653 = hxc_caxecraft_domain_PlayerBelongings_unpackBelongings(hxc_l_tmp_load_result_n651, hxc_l_belongings);
                  hxc_l_arrival = hxc_l_tmp_call_result_n653;
                  if (!hxc_l_arrival.hxc_resolved)
                  {
                    hxc_l_quit = true;
                  }
                  struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n655 = hxc_l_session;
                  hxc_l_gc_roots[420] = (const void *)hxc_l_tmp_load_result_n655;
                  if (hxc_l_tmp_load_result_n655 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_domain_GameView hxc_l_tmp_instance_call_result_n656 = hxc_caxecraft_domain_GameSession_view(hxc_l_tmp_load_result_n655);
                  hxc_record_afcab840_destroy(&hxc_l_initialView);
                  hxc_l_initialView = hxc_l_tmp_instance_call_result_n656;
                  if (!hxc_l_initialView.hxc_valid)
                  {
                    hxc_l_quit = true;
                  }
                  else
                  {
                    hxc_l_character = hxc_l_initialView.hxc_localPlayer;
                    hxc_l_conversation = (struct hxc_optional_caxecraft_app_ConversationState){ .hxc_has_value = false };
                    hxc_string hxc_l_tmp_string_assignment_replacement_owner_n252 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                    if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n252) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n659 = hxc_l_tmp_string_assignment_replacement_owner_n252;
                    if (hxc_string_release(&hxc_l_activeDialogue) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_l_activeDialogue = hxc_l_tmp_string_assignment_replacement_owned_load_result_n659;
                    hxc_string hxc_l_tmp_string_assignment_replacement_owner_n253 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                    if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n253) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n660 = hxc_l_tmp_string_assignment_replacement_owner_n253;
                    if (hxc_string_release(&hxc_l_latestJournalId) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_l_latestJournalId = hxc_l_tmp_string_assignment_replacement_owned_load_result_n660;
                    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n661 = hxc_l_levelView_h37960af8bef4;
                    hxc_l_gc_roots[421] = (const void *)hxc_l_tmp_load_result_n661;
                    if (hxc_l_tmp_load_result_n661 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n662 = (*hxc_l_tmp_load_result_n661).hxc_levelPresentation;
                    hxc_l_gc_roots[422] = (const void *)hxc_l_tmp_class_field_load_result_n662;
                    if (hxc_l_tmp_class_field_load_result_n662 == NULL)
                    {
                      abort();
                    }
                    hxc_string hxc_l_tmp_class_field_load_result_n663 = (*hxc_l_tmp_class_field_load_result_n662).hxc_startingObjective;
                    hxc_string hxc_l_tmp_string_assignment_replacement_owner_n254 = hxc_l_tmp_class_field_load_result_n663;
                    if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n254) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n664 = hxc_l_tmp_string_assignment_replacement_owner_n254;
                    if (hxc_string_release(&hxc_l_currentObjectiveId) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_l_currentObjectiveId = hxc_l_tmp_string_assignment_replacement_owned_load_result_n664;
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n665 = hxc_l_session;
                    hxc_l_gc_roots[423] = (const void *)hxc_l_tmp_load_result_n665;
                    hxc_l_gc_roots[424] = (const void *)hxc_l_levelView_h37960af8bef4;
                    struct hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget hxc_l_tmp_call_result_n667 = hxc_caxecraft_app_CaxecraftApp_nearestAvailableInteraction(hxc_l_tmp_load_result_n665, hxc_l_levelView_h37960af8bef4);
                    hxc_l_tmp_static_call_argument_0_owner_n255 = hxc_l_tmp_call_result_n667;
                    enum hxc_caxecraft_app_InteractionPrompt hxc_l_tmp_call_result_n669 = hxc_caxecraft_app_CaxecraftApp_promptForAvailableInteraction(hxc_l_tmp_static_call_argument_0_owner_n255);
                    hxc_l_availableInteractionPrompt = hxc_l_tmp_call_result_n669;
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n670 = hxc_l_session;
                    hxc_l_gc_roots[425] = (const void *)hxc_l_tmp_load_result_n670;
                    if (hxc_l_tmp_load_result_n670 == NULL)
                    {
                      abort();
                    }
                    struct hxc_array_ref *hxc_l_tmp_instance_call_result_n671 = hxc_caxecraft_domain_GameSession_actorControllerStateSnapshots(hxc_l_tmp_load_result_n670);
                    hxc_l_phases = hxc_l_tmp_instance_call_result_n671;
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n672 = hxc_l_session;
                    hxc_l_gc_roots[426] = (const void *)hxc_l_tmp_load_result_n672;
                    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n673 = hxc_l_levelView_h37960af8bef4;
                    hxc_l_gc_roots[427] = (const void *)hxc_l_tmp_load_result_n673;
                    struct hxc_array_ref *hxc_l_tmp_call_result_n675 = hxc_caxecraft_app_EnemyRoster_observeEnemies(hxc_l_tmp_load_result_n672, hxc_l_tmp_load_result_n673, hxc_l_phases);
                    hxc_l_publishedEnemies = hxc_l_tmp_call_result_n675;
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n676 = hxc_l_session;
                    hxc_l_gc_roots[428] = (const void *)hxc_l_tmp_load_result_n676;
                    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n677 = hxc_l_levelView_h37960af8bef4;
                    hxc_l_gc_roots[429] = (const void *)hxc_l_tmp_load_result_n677;
                    bool hxc_l_tmp_call_result_n679 = hxc_caxecraft_app_CaxecraftApp_dialogueActorsAreValid(hxc_l_tmp_load_result_n676, hxc_l_tmp_load_result_n677, hxc_l_phases);
                    bool hxc_l_tmp_short_circuit_result_n258 = !hxc_l_tmp_call_result_n679;
                    if (!!hxc_l_tmp_call_result_n679)
                    {
                      bool hxc_l_tmp_array_reference_equality_result_n259 = hxc_l_publishedEnemies == NULL;
                      hxc_l_tmp_short_circuit_result_n258 = hxc_l_tmp_array_reference_equality_result_n259;
                    }
                    if (hxc_l_tmp_short_circuit_result_n258)
                    {
                      hxc_l_quit = true;
                    }
                    bool hxc_l_tmp_array_reference_equality_result_n260 = hxc_l_publishedEnemies == NULL;
                    bool hxc_l_tmp_array_reference_equality_result_result_n684 = hxc_l_tmp_array_reference_equality_result_n260;
                    struct hxc_array_ref *hxc_l_tmp_conditional_managed_result_n261 = { 0 };
                    if (hxc_l_tmp_array_reference_equality_result_result_n684)
                    {
                      struct hxc_array_ref *hxc_l_tmp_array_create_result_n685 = NULL;
                      if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(struct hxc_caxecraft_app_EnemyObservation), _Alignof(struct hxc_caxecraft_app_EnemyObservation), NULL, hxc_array_d2712f07_element_copy, hxc_array_d2712f07_element_assign, hxc_array_d2712f07_element_destroy }, &hxc_l_tmp_array_create_result_n685) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_l_tmp_conditional_managed_result_n261 = hxc_l_tmp_array_create_result_n685;
                    }
                    else
                    {
                      hxc_l_tmp_conditional_managed_result_n261 = hxc_l_publishedEnemies;
                      if (hxc_array_ref_retain(hxc_l_tmp_conditional_managed_result_n261) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                    }
                    struct hxc_array_ref *hxc_l_tmp_conditional_managed_move_result_n687 = hxc_l_tmp_conditional_managed_result_n261;
                    if (hxc_array_ref_release(hxc_l_enemies) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_l_enemies = hxc_l_tmp_conditional_managed_move_result_n687;
                    hxc_l_swordCombat = (struct hxc_caxecraft_gameplay_SwordCombatState){ .hxc_cooldownTicks = 0 };
                    struct hxc_array_ref *hxc_l_tmp_array_local_assignment_replacement_owner_n262 = hxc_l_arrival.hxc_itemDrops;
                    if (hxc_array_ref_retain(hxc_l_tmp_array_local_assignment_replacement_owner_n262) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    struct hxc_array_ref *hxc_l_tmp_array_local_assignment_replacement_owned_load_result_n690 = hxc_l_tmp_array_local_assignment_replacement_owner_n262;
                    if (hxc_array_ref_release(hxc_l_itemDrops) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_l_itemDrops = hxc_l_tmp_array_local_assignment_replacement_owned_load_result_n690;
                    hxc_l_cameraWaterBlend = 0.0;
                    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n691 = hxc_l_levelView_h37960af8bef4;
                    hxc_l_gc_roots[430] = (const void *)hxc_l_tmp_load_result_n691;
                    if (hxc_l_tmp_load_result_n691 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_scenario_ScenarioTransform hxc_l_tmp_class_field_load_result_n692 = (*hxc_l_tmp_load_result_n691).hxc_playerSpawn;
                    struct hxc_caxecraft_domain_CompanionPoint hxc_l_tmp_call_result_n693 = hxc_caxecraft_app_SpawnCameraHeading_headingForSpawn(hxc_l_tmp_class_field_load_result_n692);
                    struct hxc_caxecraft_domain_CompanionPoint hxc_l_publishedHeading = hxc_l_tmp_call_result_n693;
                    hxc_l_lookX = hxc_l_publishedHeading.hxc_x;
                    hxc_l_lookY = hxc_l_publishedHeading.hxc_y;
                    hxc_l_lookZ = hxc_l_publishedHeading.hxc_z;
                    hxc_l_accumulator = 0.0;
                    struct hxc_caxecraft_app_MotionHistory hxc_l_tmp_call_result_n698 = hxc_caxecraft_app_MotionInterpolation_start(hxc_l_character.hxc_body);
                    hxc_l_motionHistory = hxc_l_tmp_call_result_n698;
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
                    struct hxc_caxecraft_app_TerrainRenderer *hxc_l_tmp_owned_class_field_address_n699 = &(*hxc_l_self).hxc_terrainRenderer;
                    struct hxc_caxecraft_app_TerrainChunkCache *hxc_l_tmp_owned_class_field_address_n700 = &(*hxc_l_tmp_owned_class_field_address_n699).hxc_cache;
                    hxc_caxecraft_app_TerrainChunkCache_invalidateAll(hxc_l_tmp_owned_class_field_address_n700);
                    hxc_l_gc_roots[431] = (const void *)NULL;
                    hxc_l_preparedPortal = NULL;
                    if (hxc_l_self == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_app_TerrainRenderer *hxc_l_tmp_owned_class_field_address_n701 = &(*hxc_l_self).hxc_portalTerrainRenderer;
                    struct hxc_caxecraft_app_TerrainChunkCache *hxc_l_tmp_owned_class_field_address_n702 = &(*hxc_l_tmp_owned_class_field_address_n701).hxc_cache;
                    hxc_caxecraft_app_TerrainChunkCache_invalidateAll(hxc_l_tmp_owned_class_field_address_n702);
                    hxc_l_gc_roots[432] = (const void *)hxc_l_campaign;
                    struct hxc_caxecraft_content_CampaignManifest *hxc_l_nextCampaign = hxc_l_campaign;
                    hxc_l_gc_roots[433] = (const void *)hxc_l_campaignLevel;
                    struct hxc_caxecraft_content_CampaignLevel *hxc_l_nextCampaignLevel = hxc_l_campaignLevel;
                    struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n705 = hxc_l_nextCampaign;
                    hxc_l_gc_roots[434] = (const void *)hxc_l_tmp_load_result_n705;
                    hxc_l_gc_roots[435] = (const void *)NULL;
                    bool hxc_l_tmp_short_circuit_result_n266 = hxc_l_tmp_load_result_n705 != NULL;
                    if (hxc_l_tmp_load_result_n705 != NULL)
                    {
                      hxc_l_gc_roots[436] = (const void *)hxc_l_nextCampaignLevel;
                      hxc_l_gc_roots[437] = (const void *)NULL;
                      hxc_l_tmp_short_circuit_result_n266 = hxc_l_nextCampaignLevel != NULL;
                    }
                    if (hxc_l_tmp_short_circuit_result_n266)
                    {
                      int32_t hxc_l_tmp_record_field_load_result_n708 = hxc_l_character.hxc_id;
                      int32_t hxc_l_tmp_record_field_load_result_n709 = hxc_l_character.hxc_vitals.hxc_health;
                      struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n710 = hxc_l_contentRegistry;
                      hxc_l_gc_roots[438] = (const void *)hxc_l_tmp_load_result_n710;
                      if (hxc_l_tmp_load_result_n710 == NULL)
                      {
                        abort();
                      }
                      struct hxc_caxecraft_domain_AquaticProfile hxc_l_tmp_instance_call_result_n711 = hxc_caxecraft_content_RuntimeContentRegistry_defaultAquaticProfile(hxc_l_tmp_load_result_n710);
                      struct hxc_caxecraft_content_LevelPlayerOptions hxc_l_nextPortalPlayer = (struct hxc_caxecraft_content_LevelPlayerOptions){ .hxc_aquaticProfile = hxc_l_tmp_instance_call_result_n711, .hxc_entityId = hxc_l_tmp_record_field_load_result_n708, .hxc_initialHealth = hxc_l_tmp_record_field_load_result_n709 };
                      struct hxc_caxecraft_content_ContentPackageStore *hxc_l_tmp_load_result_n713 = hxc_l_contentStore;
                      hxc_l_gc_roots[439] = (const void *)hxc_l_tmp_load_result_n713;
                      struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n714 = hxc_l_nextCampaign;
                      hxc_l_gc_roots[440] = (const void *)hxc_l_tmp_load_result_n714;
                      struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n715 = hxc_l_nextCampaignLevel;
                      hxc_l_gc_roots[441] = (const void *)hxc_l_tmp_load_result_n715;
                      struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n716 = hxc_l_levelView_h37960af8bef4;
                      hxc_l_gc_roots[442] = (const void *)hxc_l_tmp_load_result_n716;
                      struct hxc_caxecraft_content_ContentGenerationSequence *hxc_l_tmp_load_result_n717 = hxc_l_generationSequence;
                      hxc_l_gc_roots[443] = (const void *)hxc_l_tmp_load_result_n717;
                      if (hxc_l_tmp_load_result_n717 == NULL)
                      {
                        abort();
                      }
                      int32_t hxc_l_tmp_instance_call_result_n718 = hxc_caxecraft_content_ContentGenerationSequence_allocate(hxc_l_tmp_load_result_n717);
                      struct hxc_caxecraft_content_LevelPlayerOptions hxc_l_tmp_load_result_n719 = hxc_l_nextPortalPlayer;
                      hxc_l_gc_roots[444] = (const void *)(struct hxc_caxecraft_app_CampaignPortalPreloadRequest){ .hxc_campaign = hxc_l_tmp_load_result_n714, .hxc_nextGeneration = hxc_l_tmp_instance_call_result_n718, .hxc_playerOptions = hxc_l_tmp_load_result_n719, .hxc_sourceLevel = hxc_l_tmp_load_result_n715, .hxc_sourceView = hxc_l_tmp_load_result_n716, .hxc_store = hxc_l_tmp_load_result_n713 }.hxc_campaign;
                      hxc_l_gc_roots[445] = (const void *)(struct hxc_caxecraft_app_CampaignPortalPreloadRequest){ .hxc_campaign = hxc_l_tmp_load_result_n714, .hxc_nextGeneration = hxc_l_tmp_instance_call_result_n718, .hxc_playerOptions = hxc_l_tmp_load_result_n719, .hxc_sourceLevel = hxc_l_tmp_load_result_n715, .hxc_sourceView = hxc_l_tmp_load_result_n716, .hxc_store = hxc_l_tmp_load_result_n713 }.hxc_sourceLevel;
                      hxc_l_gc_roots[446] = (const void *)(struct hxc_caxecraft_app_CampaignPortalPreloadRequest){ .hxc_campaign = hxc_l_tmp_load_result_n714, .hxc_nextGeneration = hxc_l_tmp_instance_call_result_n718, .hxc_playerOptions = hxc_l_tmp_load_result_n719, .hxc_sourceLevel = hxc_l_tmp_load_result_n715, .hxc_sourceView = hxc_l_tmp_load_result_n716, .hxc_store = hxc_l_tmp_load_result_n713 }.hxc_sourceView;
                      hxc_l_gc_roots[447] = (const void *)(struct hxc_caxecraft_app_CampaignPortalPreloadRequest){ .hxc_campaign = hxc_l_tmp_load_result_n714, .hxc_nextGeneration = hxc_l_tmp_instance_call_result_n718, .hxc_playerOptions = hxc_l_tmp_load_result_n719, .hxc_sourceLevel = hxc_l_tmp_load_result_n715, .hxc_sourceView = hxc_l_tmp_load_result_n716, .hxc_store = hxc_l_tmp_load_result_n713 }.hxc_store;
                      hxc_l_gc_roots[448] = (const void *)hxc_l_contentRegistry;
                      struct hxc_compiler_interface_dispatch_caxecraft_scenario_ScenarioContentRegistry_value hxc_l_tmp_interface_value_n722 = (struct hxc_compiler_interface_dispatch_caxecraft_scenario_ScenarioContentRegistry_value){ .object = hxc_l_contentRegistry, .table = &hxc_itable_compiler_interface_dispatch_caxecraft_content_RuntimeContentRegistry_itable_layout_caxecraf_hb3f384641e1a61bf };
                      hxc_l_gc_roots[449] = (const void *)hxc_l_tmp_interface_value_n722.object;
                      hxc_l_gc_roots[450] = (const void *)hxc_l_contentRegistry;
                      struct hxc_compiler_interface_dispatch_caxecraft_content_LevelContentResolver_value hxc_l_tmp_interface_value_n724 = (struct hxc_compiler_interface_dispatch_caxecraft_content_LevelContentResolver_value){ .object = hxc_l_contentRegistry, .table = &hxc_itable_compiler_interface_dispatch_caxecraft_content_RuntimeContentRegistry_itable_layout_caxecraf_h82ca4f24ca7a7b5a };
                      hxc_l_gc_roots[451] = (const void *)hxc_l_tmp_interface_value_n724.object;
                      struct hxc_caxecraft_app_CampaignPortalPreloadResult hxc_l_tmp_call_result_n725 = hxc_caxecraft_app_CampaignPortal_preloadCampaignPortal((struct hxc_caxecraft_app_CampaignPortalPreloadRequest){ .hxc_campaign = hxc_l_tmp_load_result_n714, .hxc_nextGeneration = hxc_l_tmp_instance_call_result_n718, .hxc_playerOptions = hxc_l_tmp_load_result_n719, .hxc_sourceLevel = hxc_l_tmp_load_result_n715, .hxc_sourceView = hxc_l_tmp_load_result_n716, .hxc_store = hxc_l_tmp_load_result_n713 }, hxc_l_tmp_interface_value_n722, hxc_l_tmp_interface_value_n724);
                      hxc_l_gc_roots[452] = hxc_l_tmp_call_result_n725.hxc_tag == hxc_caxecraft_app_CampaignPortalPreloadResult_CampaignPortalReady ? (const void *)hxc_l_tmp_call_result_n725.hxc_payload.hxc_CampaignPortalReady.hxc_portal : NULL;
                      hxc_l_g_hbfe8ab706140 = hxc_l_tmp_call_result_n725;
                      hxc_l_gc_roots[453] = hxc_l_g_hbfe8ab706140.hxc_tag == hxc_caxecraft_app_CampaignPortalPreloadResult_CampaignPortalReady ? (const void *)hxc_l_g_hbfe8ab706140.hxc_payload.hxc_CampaignPortalReady.hxc_portal : NULL;
                      switch (hxc_l_g_hbfe8ab706140.hxc_tag) {
                        case hxc_caxecraft_app_CampaignPortalPreloadResult_CampaignPortalNotDeclared:
                          {
                            break;
                          }
                        case hxc_caxecraft_app_CampaignPortalPreloadResult_CampaignPortalReady:
                          {
                            hxc_l_gc_roots[454] = hxc_l_g_hbfe8ab706140.hxc_tag == hxc_caxecraft_app_CampaignPortalPreloadResult_CampaignPortalReady ? (const void *)hxc_l_g_hbfe8ab706140.hxc_payload.hxc_CampaignPortalReady.hxc_portal : NULL;
                            if (hxc_l_g_hbfe8ab706140.hxc_tag != hxc_caxecraft_app_CampaignPortalPreloadResult_CampaignPortalReady)
                            {
                              abort();
                            }
                            struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_tmp_enum_payload_project_n728 = hxc_l_g_hbfe8ab706140.hxc_payload.hxc_CampaignPortalReady.hxc_portal;
                            hxc_l_gc_roots[455] = (const void *)hxc_l_tmp_enum_payload_project_n728;
                            struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_portal_hdabe762535be = hxc_l_tmp_enum_payload_project_n728;
                            hxc_l_gc_roots[456] = (const void *)hxc_l_portal_hdabe762535be;
                            hxc_l_preparedPortal = hxc_l_portal_hdabe762535be;
                            struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_tmp_load_result_n730 = hxc_l_portal_hdabe762535be;
                            hxc_l_gc_roots[457] = (const void *)hxc_l_tmp_load_result_n730;
                            if (hxc_l_tmp_load_result_n730 == NULL)
                            {
                              abort();
                            }
                            struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_class_field_load_result_n731 = (*hxc_l_tmp_load_result_n730).hxc_destinationValue;
                            hxc_l_gc_roots[458] = (const void *)hxc_l_tmp_class_field_load_result_n731;
                            if (hxc_l_tmp_class_field_load_result_n731 == NULL)
                            {
                              abort();
                            }
                            hxc_string hxc_l_tmp_class_field_load_result_n732 = (*hxc_l_tmp_class_field_load_result_n731).hxc_id;
                            hxc_string hxc_l_tmp_string_concat_result_n733 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                            if (hxc_string_concat_ref((hxc_string){ (const uint8_t *)"caxecraft: campaign-portal=", 27, true, NULL }, hxc_l_tmp_class_field_load_result_n732, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n733) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            hxc_l_tmp_sys_println_string_argument_owner_n270 = hxc_l_tmp_string_concat_result_n733;
                            if (hxc_io_println(hxc_l_tmp_sys_println_string_argument_owner_n270) != HXC_STATUS_OK)
                            {
                              if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n270) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              hxc_enum_9b450cfc_destroy(&hxc_l_g_hbfe8ab706140);
                              if (hxc_array_ref_release(hxc_l_publishedEnemies) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              if (hxc_array_ref_release(hxc_l_phases) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              hxc_enum_2c0e695d_destroy(&hxc_l_tmp_static_call_argument_0_owner_n255);
                              hxc_record_b103f3ac_destroy(&hxc_l_arrival);
                              hxc_record_79b0ed08_destroy(&hxc_l_belongings);
                              hxc_record_afcab840_destroy(&hxc_l_initialView);
                              hxc_record_afcab840_destroy(&hxc_l_initialPresentation);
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
                            if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n270) != HXC_STATUS_OK)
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
                      hxc_enum_9b450cfc_destroy(&hxc_l_g_hbfe8ab706140);
                    }
                    hxc_l_resetMotionThisFrame = true;
                    if (hxc_l_requestedFromCampaignMenu)
                    {
                      enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n737 = hxc_caxecraft_app_AppScreen_startSelectedCampaign(hxc_l_screen);
                      hxc_l_screen = hxc_l_tmp_call_result_n737;
                      hxc_l_recapturedThisFrame = true;
                      DisableCursor();
                    }
                    hxc_string hxc_l_tmp_string_concat_result_n739 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                    if (hxc_string_concat_ref((hxc_string){ (const uint8_t *)"caxecraft: campaign-level=", 26, true, NULL }, hxc_l_levelLabel, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n739) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_l_tmp_string_concat_left_owner_n271 = hxc_l_tmp_string_concat_result_n739;
                    hxc_string hxc_l_tmp_string_concat_result_n741 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                    if (hxc_string_concat_ref(hxc_l_tmp_string_concat_left_owner_n271, (hxc_string){ (const uint8_t *)" generation=", 12, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n741) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_l_tmp_string_concat_left_owner_n272 = hxc_l_tmp_string_concat_result_n741;
                    hxc_string hxc_l_tmp_string_concat_left_borrow_result_n742 = hxc_l_tmp_string_concat_left_owner_n272;
                    hxc_string hxc_l_tmp_std_string_int_result_n744 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                    if (hxc_string_from_int32(hxc_l_selected, hxc_default_allocator(), &hxc_l_tmp_std_string_int_result_n744) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_l_tmp_string_concat_right_owner_n273 = hxc_l_tmp_std_string_int_result_n744;
                    hxc_string hxc_l_tmp_string_concat_result_n746 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                    if (hxc_string_concat_ref(hxc_l_tmp_string_concat_left_borrow_result_n742, hxc_l_tmp_string_concat_right_owner_n273, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n746) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_l_tmp_sys_println_string_argument_owner_n274 = hxc_l_tmp_string_concat_result_n746;
                    if (hxc_io_println(hxc_l_tmp_sys_println_string_argument_owner_n274) != HXC_STATUS_OK)
                    {
                      if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n274) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n273) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n272) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n271) != HXC_STATUS_OK)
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
                      hxc_enum_2c0e695d_destroy(&hxc_l_tmp_static_call_argument_0_owner_n255);
                      hxc_record_b103f3ac_destroy(&hxc_l_arrival);
                      hxc_record_79b0ed08_destroy(&hxc_l_belongings);
                      hxc_record_afcab840_destroy(&hxc_l_initialView);
                      hxc_record_afcab840_destroy(&hxc_l_initialPresentation);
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
                    if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n274) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n273) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n272) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n271) != HXC_STATUS_OK)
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
                    hxc_enum_2c0e695d_destroy(&hxc_l_tmp_static_call_argument_0_owner_n255);
                  }
                  hxc_record_b103f3ac_destroy(&hxc_l_arrival);
                  break;
                }
              case hxc_caxecraft_app_PlayableLevelPublicationResult_PlayableLevelPublicationRejected:
                {
                  if (hxc_io_println((hxc_string){ (const uint8_t *)"caxecraft: campaign level could not replace the active level", 60, true, NULL }) != HXC_STATUS_OK)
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
          }
          struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_tmp_load_result_n748 = hxc_l_requestedCampaignPortal;
          hxc_l_gc_roots[400] = (const void *)hxc_l_tmp_load_result_n748;
          hxc_l_gc_roots[401] = (const void *)NULL;
          bool hxc_l_tmp_short_circuit_result_n275 = hxc_l_tmp_load_result_n748 != NULL;
          if (hxc_l_tmp_load_result_n748 != NULL)
          {
            hxc_l_tmp_short_circuit_result_n275 = !hxc_l_destinationPublished;
          }
          if (hxc_l_tmp_short_circuit_result_n275)
          {
            hxc_l_gc_roots[459] = (const void *)hxc_l_destination_hf0f36b9666ba;
            hxc_l_pendingCampaignLevel = hxc_l_destination_hf0f36b9666ba;
            struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n752 = hxc_l_destination_hf0f36b9666ba;
            hxc_l_gc_roots[460] = (const void *)hxc_l_tmp_load_result_n752;
            if (hxc_l_tmp_load_result_n752 == NULL)
            {
              abort();
            }
            hxc_string hxc_l_tmp_class_field_load_result_n753 = (*hxc_l_tmp_load_result_n752).hxc_id;
            hxc_string hxc_l_tmp_string_assignment_replacement_owner_n276 = hxc_l_tmp_class_field_load_result_n753;
            if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n276) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n754 = hxc_l_tmp_string_assignment_replacement_owner_n276;
            if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_pendingCampaignLabel = hxc_l_tmp_string_assignment_replacement_owned_load_result_n754;
            hxc_l_loadingFramePresented = false;
            enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n756 = hxc_caxecraft_app_AppScreen_beginLoading(hxc_l_screen);
            hxc_l_screen = hxc_l_tmp_call_result_n756;
            EnableCursor();
          }
          if (hxc_l_requestedFromAuthoredExit)
          {
            hxc_l_gc_roots[461] = (const void *)NULL;
            hxc_l_pendingCampaignLevel = NULL;
            hxc_string hxc_l_tmp_string_assignment_replacement_owner_n277 = (hxc_string){ (const uint8_t *)"", 0, true, NULL };
            if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n277) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n758 = hxc_l_tmp_string_assignment_replacement_owner_n277;
            if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_pendingCampaignLabel = hxc_l_tmp_string_assignment_replacement_owned_load_result_n758;
            hxc_l_loadingFramePresented = false;
            enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n760 = hxc_caxecraft_app_AppScreen_finishLoading(hxc_l_screen);
            hxc_l_screen = hxc_l_tmp_call_result_n760;
            hxc_l_recapturedThisFrame = true;
            DisableCursor();
          }
          hxc_record_79b0ed08_destroy(&hxc_l_belongings);
        }
        struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n761 = hxc_l_levelView_h37960af8bef4;
        hxc_l_gc_roots[373] = (const void *)hxc_l_tmp_load_result_n761;
        if (hxc_l_tmp_load_result_n761 == NULL)
        {
          abort();
        }
        struct hxc_caxecraft_scenario_ScenarioTransform hxc_l_tmp_class_field_load_result_n762 = (*hxc_l_tmp_load_result_n761).hxc_playerSpawn;
        struct hxc_caxecraft_scenario_ScenarioTransform hxc_l_spawnTransform = hxc_l_tmp_class_field_load_result_n762;
        if (hxc_l_quitPressed)
        {
          hxc_l_quit = true;
        }
        if (hxc_l_hotbarSelection >= 0)
        {
          struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_load_result_n765 = hxc_l_inventory;
          struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_call_result_n767 = hxc_caxecraft_gameplay_Inventory_select(hxc_l_tmp_load_result_n765, hxc_l_hotbarSelection);
          hxc_record_87f21908_destroy(&hxc_l_inventory);
          hxc_l_inventory = hxc_l_tmp_call_result_n767;
        }
        if (hxc_l_hotbarCycle != 0)
        {
          struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_load_result_n769 = hxc_l_inventory;
          struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_call_result_n771 = hxc_caxecraft_gameplay_Inventory_cycle(hxc_l_tmp_load_result_n769, hxc_l_hotbarCycle);
          hxc_record_87f21908_destroy(&hxc_l_inventory);
          hxc_l_inventory = hxc_l_tmp_call_result_n771;
        }
        bool hxc_l_conversationOwnedInput = false;
        struct hxc_optional_caxecraft_app_ConversationState hxc_l_openConversation = hxc_l_conversation;
        bool hxc_l_tmp_call_result_n774 = hxc_caxecraft_app_AppScreen_isPlaying(hxc_l_screen);
        bool hxc_l_tmp_short_circuit_result_n281 = hxc_l_tmp_call_result_n774;
        if (hxc_l_tmp_call_result_n774)
        {
          hxc_l_tmp_short_circuit_result_n281 = hxc_l_openConversation.hxc_has_value;
        }
        bool hxc_l_tmp_short_circuit_load_result_n776 = hxc_l_tmp_short_circuit_result_n281;
        bool hxc_l_tmp_short_circuit_result_n282 = hxc_l_tmp_short_circuit_load_result_n776;
        if (hxc_l_tmp_short_circuit_load_result_n776)
        {
          bool hxc_l_tmp_string_null_equality_result_n283 = hxc_l_activeDialogue.data != NULL;
          hxc_l_tmp_short_circuit_result_n282 = hxc_l_tmp_string_null_equality_result_n283;
        }
        if (hxc_l_tmp_short_circuit_result_n282)
        {
          hxc_l_conversationOwnedInput = true;
          struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n780 = hxc_l_levelView_h37960af8bef4;
          hxc_l_gc_roots[462] = (const void *)hxc_l_tmp_load_result_n780;
          if (hxc_l_tmp_load_result_n780 == NULL)
          {
            abort();
          }
          struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n781 = (*hxc_l_tmp_load_result_n780).hxc_levelPresentation;
          hxc_l_gc_roots[463] = (const void *)hxc_l_tmp_class_field_load_result_n781;
          struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_levelView1_h70514ac67375 = hxc_l_tmp_class_field_load_result_n781;
          struct hxc_optional_caxecraft_app_ConversationState hxc_l_tmp_load_result_n782 = hxc_l_openConversation;
          if (!hxc_l_tmp_load_result_n782.hxc_has_value)
          {
            abort();
          }
          int32_t hxc_l_openConversation1 = hxc_l_tmp_load_result_n782.hxc_value.hxc_lineIndex;
          hxc_string hxc_l_line_h63fada5c225b = { 0 };
          switch (hxc_l_locale) {
            case 0:
              {
                hxc_l_line_h63fada5c225b = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                if (hxc_string_retain(hxc_l_line_h63fada5c225b) != HXC_STATUS_OK)
                {
                  abort();
                }
                break;
              }
            case 1:
              {
                hxc_l_line_h63fada5c225b = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                if (hxc_string_retain(hxc_l_line_h63fada5c225b) != HXC_STATUS_OK)
                {
                  abort();
                }
                break;
              }
            default:
              {
                hxc_l_line_h63fada5c225b = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                if (hxc_string_retain(hxc_l_line_h63fada5c225b) != HXC_STATUS_OK)
                {
                  abort();
                }
                break;
              }
          }
          hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n786 = hxc_l_line_h63fada5c225b;
          hxc_l_tmp_managed_flow_owner_n287 = hxc_l_tmp_managed_flow_carrier_move_result_n786;
          struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n787 = hxc_l_levelView1_h70514ac67375;
          hxc_l_gc_roots[464] = (const void *)hxc_l_tmp_load_result_n787;
          if (hxc_l_tmp_load_result_n787 == NULL)
          {
            abort();
          }
          hxc_string hxc_l_tmp_load_result_n788 = hxc_l_activeDialogue;
          int32_t hxc_l_tmp_load_result_n789 = hxc_l_openConversation1;
          hxc_string hxc_l_tmp_instance_call_result_n791 = hxc_caxecraft_content_RuntimeLevelPresentation_dialogueLine(hxc_l_tmp_load_result_n787, hxc_l_tmp_load_result_n788, hxc_l_tmp_load_result_n789, hxc_l_tmp_managed_flow_owner_n287);
          hxc_l_line_h11cb8f65cec2 = hxc_l_tmp_instance_call_result_n791;
          struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n792 = hxc_l_levelView_h37960af8bef4;
          hxc_l_gc_roots[465] = (const void *)hxc_l_tmp_load_result_n792;
          if (hxc_l_tmp_load_result_n792 == NULL)
          {
            abort();
          }
          struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n793 = (*hxc_l_tmp_load_result_n792).hxc_levelPresentation;
          hxc_l_gc_roots[466] = (const void *)hxc_l_tmp_class_field_load_result_n793;
          if (hxc_l_tmp_class_field_load_result_n793 == NULL)
          {
            abort();
          }
          int32_t hxc_l_tmp_instance_call_result_n795 = hxc_caxecraft_content_RuntimeLevelPresentation_dialogueLineCount(hxc_l_tmp_class_field_load_result_n793, hxc_l_activeDialogue);
          int32_t hxc_l_lineCount = hxc_l_tmp_instance_call_result_n795;
          struct hxc_optional_caxecraft_app_ConversationState hxc_l_tmp_load_result_n796 = hxc_l_openConversation;
          if (!hxc_l_tmp_load_result_n796.hxc_has_value)
          {
            abort();
          }
          hxc_string hxc_l_tmp_load_result_n798 = hxc_l_line_h11cb8f65cec2;
          if (hxc_l_tmp_load_result_n798.data == NULL)
          {
            abort();
          }
          int32_t hxc_l_tmp_string_length_result_n799;
          if (hxc_string_haxe_length(hxc_l_tmp_load_result_n798, &hxc_l_tmp_string_length_result_n799) != HXC_STATUS_OK)
          {
            abort();
          }
          int32_t hxc_l_tmp_load_result_n800 = hxc_l_lineCount;
          double hxc_l_tmp_load_result_n801 = hxc_l_frameSeconds;
          bool hxc_l_tmp_load_result_n802 = hxc_l_interactPressed;
          struct hxc_caxecraft_app_ConversationAdvance hxc_l_tmp_call_result_n804 = hxc_caxecraft_app_ConversationFlow_advanceConversation(hxc_l_tmp_load_result_n796.hxc_value, hxc_l_tmp_string_length_result_n799, hxc_l_tmp_load_result_n800, hxc_f64_to_i32_saturating(hxc_l_tmp_load_result_n801 * 1000.0), hxc_l_tmp_load_result_n802, hxc_l_riseHeld);
          struct hxc_caxecraft_app_ConversationAdvance hxc_l_g_h09ddfce788ab = hxc_l_tmp_call_result_n804;
          switch (hxc_l_g_h09ddfce788ab.hxc_tag) {
            case hxc_caxecraft_app_ConversationAdvance_ConversationContinues:
              {
                if (hxc_l_g_h09ddfce788ab.hxc_tag != hxc_caxecraft_app_ConversationAdvance_ConversationContinues)
                {
                  abort();
                }
                struct hxc_caxecraft_app_ConversationState hxc_l_tmp_enum_payload_project_n807 = hxc_l_g_h09ddfce788ab.hxc_payload.hxc_ConversationContinues.hxc_state;
                struct hxc_caxecraft_app_ConversationState hxc_l_next = hxc_l_tmp_enum_payload_project_n807;
                hxc_l_conversation = (struct hxc_optional_caxecraft_app_ConversationState){ .hxc_has_value = true, .hxc_value = hxc_l_next };
                break;
              }
            case hxc_caxecraft_app_ConversationAdvance_ConversationCloses:
              {
                hxc_l_conversation = (struct hxc_optional_caxecraft_app_ConversationState){ .hxc_has_value = false };
                hxc_string hxc_l_tmp_string_assignment_replacement_owner_n292 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n292) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n810 = hxc_l_tmp_string_assignment_replacement_owner_n292;
                if (hxc_string_release(&hxc_l_activeDialogue) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_l_activeDialogue = hxc_l_tmp_string_assignment_replacement_owned_load_result_n810;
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
          if (hxc_string_release(&hxc_l_line_h11cb8f65cec2) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n287) != HXC_STATUS_OK)
          {
            abort();
          }
        }
        else
        {
          bool hxc_l_tmp_call_result_n812 = hxc_caxecraft_app_AppScreen_isPlaying(hxc_l_screen);
          bool hxc_l_tmp_short_circuit_result_n293 = hxc_l_tmp_call_result_n812;
          if (hxc_l_tmp_call_result_n812)
          {
            hxc_l_tmp_short_circuit_result_n293 = hxc_l_interactPressed;
          }
          if (hxc_l_tmp_short_circuit_result_n293)
          {
            if (hxc_l_character.hxc_vitals.hxc_health <= 0)
            {
              struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n816 = hxc_l_session;
              hxc_l_gc_roots[467] = (const void *)hxc_l_tmp_load_result_n816;
              if (hxc_l_tmp_load_result_n816 == NULL)
              {
                abort();
              }
              hxc_l_gc_roots[468] = (const void *)hxc_l_session;
              size_t hxc_l_tmp_length_n819;
              const uint8_t *hxc_l_tmp_instance_call_result_n818 = hxc_caxecraft_domain_GameSession_worldView(hxc_l_session, &hxc_l_tmp_length_n819);
              struct hxc_caxecraft_domain_CharacterBody hxc_l_tmp_call_result_n821 = hxc_caxecraft_app_CaxecraftApp_spawnPlayer(hxc_l_tmp_instance_call_result_n818, hxc_l_tmp_length_n819, hxc_l_spawnTransform);
              struct hxc_caxecraft_domain_LocalCharacterCommandResult hxc_l_tmp_instance_call_result_n822 = hxc_caxecraft_domain_GameSession_reviveLocalPlayerAt(hxc_l_tmp_load_result_n816, hxc_l_tmp_call_result_n821);
              struct hxc_caxecraft_domain_LocalCharacterCommandResult hxc_l_revival = hxc_l_tmp_instance_call_result_n822;
              hxc_l_character = hxc_l_revival.hxc_character;
              if (!hxc_l_revival.hxc_resolved)
              {
                hxc_l_quit = true;
              }
              else
              {
                struct hxc_caxecraft_domain_CompanionPoint hxc_l_tmp_call_result_n826 = hxc_caxecraft_app_SpawnCameraHeading_headingForSpawn(hxc_l_spawnTransform);
                struct hxc_caxecraft_domain_CompanionPoint hxc_l_revivedHeading = hxc_l_tmp_call_result_n826;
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
              struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n830 = hxc_l_session;
              hxc_l_gc_roots[469] = (const void *)hxc_l_tmp_load_result_n830;
              hxc_l_gc_roots[470] = (const void *)hxc_l_levelView_h37960af8bef4;
              struct hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget hxc_l_tmp_call_result_n832 = hxc_caxecraft_app_CaxecraftApp_nearestAvailableInteraction(hxc_l_tmp_load_result_n830, hxc_l_levelView_h37960af8bef4);
              hxc_l_g_h6e7333cdfcce = hxc_l_tmp_call_result_n832;
              switch (hxc_l_g_h6e7333cdfcce.hxc_tag) {
                case hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget_NoAvailableInteraction:
                  {
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n834 = hxc_l_session;
                    hxc_l_gc_roots[471] = (const void *)hxc_l_tmp_load_result_n834;
                    if (hxc_l_tmp_load_result_n834 == NULL)
                    {
                      abort();
                    }
                    double hxc_l_tmp_load_result_n835 = hxc_l_lookX;
                    hxc_caxecraft_domain_GameSession_askCompanion(hxc_l_tmp_load_result_n834, hxc_l_tmp_load_result_n835, hxc_l_lookZ);
                    break;
                  }
                case hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget_DialogueInteraction:
                  {
                    if (hxc_l_g_h6e7333cdfcce.hxc_tag != hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget_DialogueInteraction)
                    {
                      abort();
                    }
                    int32_t hxc_l_tmp_enum_payload_project_n838 = hxc_l_g_h6e7333cdfcce.hxc_payload.hxc_DialogueInteraction.hxc_id;
                    int32_t hxc_l_id_hc71f81432520 = hxc_l_tmp_enum_payload_project_n838;
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n839 = hxc_l_session;
                    hxc_l_gc_roots[472] = (const void *)hxc_l_tmp_load_result_n839;
                    if (hxc_l_tmp_load_result_n839 == NULL)
                    {
                      abort();
                    }
                    bool hxc_l_tmp_instance_call_result_n841 = hxc_caxecraft_domain_GameSession_interactWithActor(hxc_l_tmp_load_result_n839, hxc_l_id_hc71f81432520);
                    if (!hxc_l_tmp_instance_call_result_n841)
                    {
                      hxc_l_quit = true;
                    }
                    break;
                  }
                case hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget_StatefulObjectInteraction:
                  {
                    if (hxc_l_g_h6e7333cdfcce.hxc_tag != hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget_StatefulObjectInteraction)
                    {
                      abort();
                    }
                    hxc_string hxc_l_tmp_enum_payload_project_n843 = hxc_l_g_h6e7333cdfcce.hxc_payload.hxc_StatefulObjectInteraction.hxc_id;
                    hxc_l_id_h5a5dbf8581d5 = hxc_l_tmp_enum_payload_project_n843;
                    if (hxc_string_retain(hxc_l_id_h5a5dbf8581d5) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n844 = hxc_l_session;
                    hxc_l_gc_roots[473] = (const void *)hxc_l_tmp_load_result_n844;
                    if (hxc_l_tmp_load_result_n844 == NULL)
                    {
                      abort();
                    }
                    bool hxc_l_tmp_instance_call_result_n846 = hxc_caxecraft_domain_GameSession_interactWithStatefulObject(hxc_l_tmp_load_result_n844, hxc_l_id_h5a5dbf8581d5);
                    if (!hxc_l_tmp_instance_call_result_n846)
                    {
                      hxc_l_quit = true;
                    }
                    if (hxc_string_release(&hxc_l_id_h5a5dbf8581d5) != HXC_STATUS_OK)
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
              hxc_enum_2c0e695d_destroy(&hxc_l_g_h6e7333cdfcce);
            }
          }
        }
        enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n847 = hxc_l_screen;
        bool hxc_l_tmp_load_result_n848 = hxc_l_focused;
        int32_t hxc_l_tmp_record_field_load_result_n849 = hxc_l_character.hxc_vitals.hxc_health;
        bool hxc_l_tmp_load_result_n850 = hxc_l_pausePressed;
        struct hxc_caxecraft_app_PlayScreenFrameOutcome hxc_l_tmp_call_result_n853 = hxc_caxecraft_app_AppScreen_advancePlayScreenFrame((struct hxc_caxecraft_app_PlayScreenFrameInput){ .hxc_capturePressed = hxc_l_capturePressed, .hxc_focused = hxc_l_tmp_load_result_n848, .hxc_pausePressed = hxc_l_tmp_load_result_n850, .hxc_playerDefeated = hxc_l_tmp_record_field_load_result_n849 <= 0, .hxc_screen = hxc_l_tmp_load_result_n847 });
        struct hxc_caxecraft_app_PlayScreenFrameOutcome hxc_l_playScreenFrame = hxc_l_tmp_call_result_n853;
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
        bool hxc_l_tmp_call_result_n861 = hxc_caxecraft_app_AppScreen_showsTitle(hxc_l_screen);
        bool hxc_l_onTitle = hxc_l_tmp_call_result_n861;
        bool hxc_l_tmp_call_result_n863 = hxc_caxecraft_app_AppScreen_showsCampaignSelection(hxc_l_screen);
        bool hxc_l_onCampaignSelect = hxc_l_tmp_call_result_n863;
        bool hxc_l_tmp_call_result_n865 = hxc_caxecraft_app_AppScreen_showsLoading(hxc_l_screen);
        bool hxc_l_onLoading = hxc_l_tmp_call_result_n865;
        bool hxc_l_tmp_call_result_n867 = hxc_caxecraft_app_AppScreen_showsEditor(hxc_l_screen);
        bool hxc_l_onEditor = hxc_l_tmp_call_result_n867;
        bool hxc_l_tmp_call_result_n869 = hxc_caxecraft_app_AppScreen_pausesSimulation(hxc_l_screen);
        bool hxc_l_paused = hxc_l_tmp_call_result_n869;
        bool hxc_l_tmp_call_result_n871 = hxc_caxecraft_app_AppScreen_capturesPointer(hxc_l_screen);
        bool hxc_l_captured = hxc_l_tmp_call_result_n871;
        int32_t hxc_l_editorNavigationCommand = 0;
        hxc_l_editorActionForFrame = (struct hxc_caxecraft_app_EditorScreenAction){ .hxc_tag = hxc_caxecraft_app_EditorScreenAction_StayInEditor };
        if (hxc_l_onEditor)
        {
          if (hxc_l_self == NULL)
          {
            abort();
          }
          struct hxc_caxecraft_input_NavigationRepeater *hxc_l_tmp_owned_class_field_address_n874 = &(*hxc_l_self).hxc_editorNavigation;
          struct hxc_caxecraft_input_NavigationSample hxc_l_tmp_call_result_n875 = hxc_caxecraft_app_RaylibNavigationInput_samplePrimaryGamepad();
          int32_t hxc_l_tmp_instance_call_result_n877 = hxc_caxecraft_input_NavigationRepeater_advance(hxc_l_tmp_owned_class_field_address_n874, hxc_l_tmp_call_result_n875, hxc_l_frameSeconds);
          hxc_l_editorNavigationCommand = hxc_l_tmp_instance_call_result_n877;
        }
        else
        {
          if (hxc_l_self == NULL)
          {
            abort();
          }
          struct hxc_caxecraft_input_NavigationRepeater *hxc_l_tmp_owned_class_field_address_n878 = &(*hxc_l_self).hxc_editorNavigation;
          hxc_caxecraft_input_NavigationRepeater_release(hxc_l_tmp_owned_class_field_address_n878);
        }
        enum hxc_caxecraft_domain_PlayerCameraMode hxc_l_tmp_load_result_n879 = hxc_l_cameraMode;
        double hxc_l_tmp_load_result_n880 = hxc_l_lookX;
        double hxc_l_tmp_load_result_n881 = hxc_l_lookY;
        double hxc_l_tmp_load_result_n882 = hxc_l_lookZ;
        bool hxc_l_tmp_load_result_n883 = hxc_l_captured;
        bool hxc_l_tmp_load_result_n884 = hxc_l_conversationOwnedInput;
        bool hxc_l_tmp_load_result_n885 = hxc_l_cameraTogglePressed;
        double hxc_l_tmp_load_result_n886 = hxc_l_lookYaw;
        double hxc_l_tmp_load_result_n887 = hxc_l_lookPitch;
        bool hxc_l_tmp_load_result_n888 = hxc_l_jumpPressed;
        struct hxc_caxecraft_domain_PlayerLookFrameOutcome hxc_l_tmp_call_result_n891 = hxc_caxecraft_domain_PlayerCamera_advancePlayerLookFrame((struct hxc_caxecraft_domain_PlayerLookFrameInput){ .hxc_blockedByConversation = hxc_l_tmp_load_result_n884, .hxc_captured = hxc_l_tmp_load_result_n883, .hxc_jumpPressed = hxc_l_tmp_load_result_n888, .hxc_jumpQueued = hxc_l_jumpQueued, .hxc_lookX = hxc_l_tmp_load_result_n880, .hxc_lookY = hxc_l_tmp_load_result_n881, .hxc_lookZ = hxc_l_tmp_load_result_n882, .hxc_mode = hxc_l_tmp_load_result_n879, .hxc_pitchDelta = hxc_l_tmp_load_result_n887, .hxc_togglePressed = hxc_l_tmp_load_result_n885, .hxc_yawDelta = hxc_l_tmp_load_result_n886 });
        struct hxc_caxecraft_domain_PlayerLookFrameOutcome hxc_l_lookFrame = hxc_l_tmp_call_result_n891;
        hxc_l_cameraMode = hxc_l_lookFrame.hxc_mode;
        hxc_l_lookX = hxc_l_lookFrame.hxc_lookX;
        hxc_l_lookY = hxc_l_lookFrame.hxc_lookY;
        hxc_l_lookZ = hxc_l_lookFrame.hxc_lookZ;
        hxc_l_jumpQueued = hxc_l_lookFrame.hxc_jumpQueued;
        bool hxc_l_tmp_load_result_n897 = hxc_l_captured;
        bool hxc_l_tmp_short_circuit_result_n309 = hxc_l_tmp_load_result_n897;
        if (hxc_l_tmp_load_result_n897)
        {
          hxc_l_tmp_short_circuit_result_n309 = !hxc_l_conversationOwnedInput;
        }
        bool hxc_l_tmp_short_circuit_load_result_n899 = hxc_l_tmp_short_circuit_result_n309;
        bool hxc_l_tmp_short_circuit_result_n310 = hxc_l_tmp_short_circuit_load_result_n899;
        if (hxc_l_tmp_short_circuit_load_result_n899)
        {
          hxc_l_tmp_short_circuit_result_n310 = !hxc_l_recapturedThisFrame;
        }
        bool hxc_l_tmp_short_circuit_load_result_n901 = hxc_l_tmp_short_circuit_result_n310;
        bool hxc_l_tmp_short_circuit_result_n311 = hxc_l_tmp_short_circuit_load_result_n901;
        if (hxc_l_tmp_short_circuit_load_result_n901)
        {
          hxc_l_tmp_short_circuit_result_n311 = hxc_l_primaryPressed;
        }
        bool hxc_l_tmp_short_circuit_load_result_n903 = hxc_l_tmp_short_circuit_result_n311;
        bool hxc_l_tmp_short_circuit_result_n312 = hxc_l_tmp_short_circuit_load_result_n903;
        if (hxc_l_tmp_short_circuit_load_result_n903)
        {
          hxc_l_tmp_short_circuit_result_n312 = hxc_l_selectedMode == 1;
        }
        bool hxc_l_tmp_short_circuit_load_result_n905 = hxc_l_tmp_short_circuit_result_n312;
        bool hxc_l_tmp_short_circuit_result_n313 = hxc_l_tmp_short_circuit_load_result_n905;
        if (hxc_l_tmp_short_circuit_load_result_n905)
        {
          enum hxc_caxecraft_gameplay_ItemUse hxc_l_tmp_call_result_n907 = hxc_caxecraft_gameplay_Inventory_selectedUse(hxc_l_inventory);
          hxc_l_tmp_short_circuit_result_n313 = hxc_l_tmp_call_result_n907 == hxc_caxecraft_gameplay_ItemUse_MeleeSword;
        }
        if (hxc_l_tmp_short_circuit_result_n313)
        {
          hxc_l_swordQueued = true;
        }
        bool hxc_l_tmp_load_result_n910 = hxc_l_captured;
        bool hxc_l_tmp_short_circuit_result_n314 = hxc_l_tmp_load_result_n910;
        if (hxc_l_tmp_load_result_n910)
        {
          hxc_l_tmp_short_circuit_result_n314 = !hxc_l_conversationOwnedInput;
        }
        bool hxc_l_tmp_short_circuit_load_result_n912 = hxc_l_tmp_short_circuit_result_n314;
        bool hxc_l_tmp_short_circuit_result_n315 = hxc_l_tmp_short_circuit_load_result_n912;
        if (hxc_l_tmp_short_circuit_load_result_n912)
        {
          hxc_l_tmp_short_circuit_result_n315 = !hxc_l_recapturedThisFrame;
        }
        bool hxc_l_tmp_short_circuit_load_result_n914 = hxc_l_tmp_short_circuit_result_n315;
        bool hxc_l_tmp_short_circuit_result_n316 = hxc_l_tmp_short_circuit_load_result_n914;
        if (hxc_l_tmp_short_circuit_load_result_n914)
        {
          bool hxc_l_tmp_load_result_n915 = hxc_l_primaryPressed;
          bool hxc_l_tmp_short_circuit_result_n317 = hxc_l_tmp_load_result_n915;
          if (!hxc_l_tmp_load_result_n915)
          {
            hxc_l_tmp_short_circuit_result_n317 = hxc_l_secondaryPressed;
          }
          hxc_l_tmp_short_circuit_result_n316 = hxc_l_tmp_short_circuit_result_n317;
        }
        if (hxc_l_tmp_short_circuit_result_n316)
        {
          hxc_l_workQueued = true;
        }
        bool hxc_l_tmp_load_result_n919 = hxc_l_paused;
        bool hxc_l_tmp_short_circuit_result_n318 = !hxc_l_tmp_load_result_n919;
        if (!hxc_l_tmp_load_result_n919)
        {
          hxc_l_tmp_short_circuit_result_n318 = !hxc_l_conversationOwnedInput;
        }
        if (hxc_l_tmp_short_circuit_result_n318)
        {
          double hxc_l_tmp_compound_load_result_n922 = hxc_l_accumulator;
          hxc_l_accumulator = hxc_l_tmp_compound_load_result_n922 + hxc_l_frameSeconds;
        }
        while (1)
        {
          bool hxc_l_tmp_call_result_n925 = hxc_caxecraft_app_AppScreen_pausesSimulation(hxc_l_screen);
          bool hxc_l_tmp_short_circuit_result_n319 = !hxc_l_tmp_call_result_n925;
          if (!hxc_l_tmp_call_result_n925)
          {
            hxc_l_tmp_short_circuit_result_n319 = !hxc_l_conversation.hxc_has_value;
          }
          bool hxc_l_tmp_short_circuit_load_result_n927 = hxc_l_tmp_short_circuit_result_n319;
          bool hxc_l_tmp_short_circuit_result_n320 = hxc_l_tmp_short_circuit_load_result_n927;
          if (hxc_l_tmp_short_circuit_load_result_n927)
          {
            hxc_l_tmp_short_circuit_result_n320 = hxc_l_accumulator >= 0.05;
          }
          if (!hxc_l_tmp_short_circuit_result_n320)
          {
            break;
          }
          double hxc_l_tmp_load_result_n930 = hxc_l_moveForward;
          double hxc_l_tmp_load_result_n931 = hxc_l_lookX;
          double hxc_l_tmp_load_result_n932 = hxc_l_moveRight;
          double hxc_l_moveX = hxc_l_tmp_load_result_n930 * hxc_l_tmp_load_result_n931 - hxc_l_tmp_load_result_n932 * hxc_l_lookZ;
          double hxc_l_tmp_load_result_n934 = hxc_l_moveForward;
          double hxc_l_tmp_load_result_n935 = hxc_l_lookZ;
          double hxc_l_tmp_load_result_n936 = hxc_l_moveRight;
          double hxc_l_moveZ = hxc_l_tmp_load_result_n934 * hxc_l_tmp_load_result_n935 + hxc_l_tmp_load_result_n936 * hxc_l_lookX;
          double hxc_l_tmp_load_result_n938 = hxc_l_moveForward;
          bool hxc_l_tmp_short_circuit_result_n323 = hxc_l_tmp_load_result_n938 != 0.0;
          if (hxc_l_tmp_load_result_n938 != 0.0)
          {
            hxc_l_tmp_short_circuit_result_n323 = hxc_l_moveRight != 0.0;
          }
          if (hxc_l_tmp_short_circuit_result_n323)
          {
            hxc_l_moveX = hxc_l_moveX * 0.7071067811865476;
            hxc_l_moveZ = hxc_l_moveZ * 0.7071067811865476;
          }
          int32_t hxc_l_tmp_load_result_n943 = hxc_l_selectedMode;
          int32_t hxc_l_tmp_conditional_result_n325 = 0;
          if (hxc_l_tmp_load_result_n943 == 1)
          {
            hxc_l_tmp_conditional_result_n325 = 1;
          }
          else
          {
            hxc_l_tmp_conditional_result_n325 = 0;
          }
          int32_t hxc_l_damagePolicy = hxc_l_tmp_conditional_result_n325;
          bool hxc_l_tmp_load_result_n945 = hxc_l_jumpQueued;
          bool hxc_l_tmp_short_circuit_result_n327 = hxc_l_tmp_load_result_n945;
          if (!hxc_l_tmp_load_result_n945)
          {
            int32_t hxc_l_tmp_record_field_load_result_n946 = hxc_l_character.hxc_aquatic.hxc_medium;
            bool hxc_l_tmp_short_circuit_result_n328 = hxc_l_tmp_record_field_load_result_n946 != 0;
            if (hxc_l_tmp_record_field_load_result_n946 != 0)
            {
              hxc_l_tmp_short_circuit_result_n328 = hxc_l_riseHeld;
            }
            hxc_l_tmp_short_circuit_result_n327 = hxc_l_tmp_short_circuit_result_n328;
          }
          bool hxc_l_rising = hxc_l_tmp_short_circuit_result_n327;
          struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n950 = hxc_l_session;
          hxc_l_gc_roots[476] = (const void *)hxc_l_tmp_load_result_n950;
          if (hxc_l_tmp_load_result_n950 == NULL)
          {
            abort();
          }
          double hxc_l_tmp_load_result_n951 = hxc_l_moveX;
          double hxc_l_tmp_load_result_n952 = hxc_l_moveZ;
          bool hxc_l_tmp_load_result_n953 = hxc_l_rising;
          struct hxc_caxecraft_domain_CharacterIntent hxc_l_tmp_call_result_n955 = hxc_caxecraft_domain_Aquatics_input(hxc_l_tmp_load_result_n951, hxc_l_tmp_load_result_n952, hxc_l_tmp_load_result_n953, hxc_l_descendHeld);
          int32_t hxc_l_tmp_load_result_n956 = hxc_l_damagePolicy;
          struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_field_inventory_owner_n330 = hxc_l_inventory;
          if (hxc_record_87f21908_retain(&hxc_l_tmp_record_field_inventory_owner_n330) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_l_tmp_instance_call_argument_0_owner_n331 = (struct hxc_caxecraft_domain_GameTickInput){ .hxc_damagePolicy = hxc_l_tmp_load_result_n956, .hxc_intent = hxc_l_tmp_call_result_n955, .hxc_inventory = hxc_l_tmp_record_field_inventory_owner_n330, .hxc_waterUpdateBudget = 64 };
          struct hxc_caxecraft_domain_GameTickResult hxc_l_tmp_instance_call_result_n961 = hxc_caxecraft_domain_GameSession_tick(hxc_l_tmp_load_result_n950, hxc_l_tmp_instance_call_argument_0_owner_n331);
          hxc_l_gameTick = hxc_l_tmp_instance_call_result_n961;
          hxc_l_character = hxc_l_gameTick.hxc_character;
          struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owner_n332 = hxc_l_gameTick.hxc_inventory;
          if (hxc_record_87f21908_retain(&hxc_l_tmp_record_assignment_replacement_owner_n332) != HXC_STATUS_OK)
          {
            abort();
          }
          struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owned_load_result_n964 = hxc_l_tmp_record_assignment_replacement_owner_n332;
          hxc_record_87f21908_destroy(&hxc_l_inventory);
          hxc_l_inventory = hxc_l_tmp_record_assignment_replacement_owned_load_result_n964;
          int32_t hxc_l_g_he1b85e3cdc18 = 0;
          hxc_l_g1_h8799bdbf8c4a = hxc_l_gameTick.hxc_itemDrops;
          if (hxc_array_ref_retain(hxc_l_g1_h8799bdbf8c4a) != HXC_STATUS_OK)
          {
            abort();
          }
          while (1)
          {
            int32_t hxc_l_tmp_load_result_n966 = hxc_l_g_he1b85e3cdc18;
            int32_t hxc_l_tmp_array_length_result_n968;
            if (hxc_array_ref_length(hxc_l_g1_h8799bdbf8c4a, &hxc_l_tmp_array_length_result_n968) != HXC_STATUS_OK)
            {
              abort();
            }
            if (!(hxc_l_tmp_load_result_n966 < hxc_l_tmp_array_length_result_n968))
            {
              break;
            }
            struct hxc_array_ref *hxc_l_tmp_load_result_n969 = hxc_l_g1_h8799bdbf8c4a;
            struct hxc_caxecraft_gameplay_ItemDropState hxc_l_tmp_array_get_result_n971;
            if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n969, (size_t)hxc_l_g_he1b85e3cdc18, &hxc_l_tmp_array_get_result_n971) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_tmp_array_element_owner_n336 = hxc_l_tmp_array_get_result_n971;
            hxc_l_drop_h6ebaa4690254 = hxc_l_tmp_array_element_owner_n336;
            if (hxc_record_aadcc2cb_retain(&hxc_l_drop_h6ebaa4690254) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_g_he1b85e3cdc18 = hxc_i32_add_wrapping(hxc_l_g_he1b85e3cdc18, 1);
            struct hxc_array_ref *hxc_l_tmp_load_result_n974 = hxc_l_itemDrops;
            struct hxc_array_ref *hxc_l_tmp_call_result_n976 = hxc_caxecraft_gameplay_ItemDrop_withDrop(hxc_l_tmp_load_result_n974, hxc_l_drop_h6ebaa4690254);
            if (hxc_array_ref_release(hxc_l_itemDrops) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_itemDrops = hxc_l_tmp_call_result_n976;
            hxc_record_aadcc2cb_destroy(&hxc_l_drop_h6ebaa4690254);
            hxc_array_7ef113d8_element_destroy(NULL, &hxc_l_tmp_array_element_owner_n336);
          }
          struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n977 = hxc_l_session;
          hxc_l_gc_roots[477] = (const void *)hxc_l_tmp_load_result_n977;
          if (hxc_l_tmp_load_result_n977 == NULL)
          {
            abort();
          }
          struct hxc_array_ref *hxc_l_tmp_instance_call_result_n979 = hxc_caxecraft_domain_GameSession_settleGifts(hxc_l_tmp_load_result_n977, hxc_l_itemDrops);
          if (hxc_array_ref_release(hxc_l_itemDrops) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_l_itemDrops = hxc_l_tmp_instance_call_result_n979;
          struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n980 = hxc_l_session;
          hxc_l_gc_roots[478] = (const void *)hxc_l_tmp_load_result_n980;
          double hxc_l_tmp_load_result_n981 = hxc_l_lookX;
          double hxc_l_tmp_load_result_n982 = hxc_l_lookZ;
          hxc_caxecraft_domain_GameSession_stepCompanion(hxc_l_tmp_load_result_n980, hxc_l_tmp_load_result_n981, hxc_l_tmp_load_result_n982, hxc_l_workQueued);
          hxc_l_workQueued = false;
          hxc_l_flow = hxc_l_gameTick.hxc_flow;
          if (hxc_optional_594996a9_retain(&hxc_l_flow) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_l_flow.hxc_has_value)
          {
            if (hxc_l_screen == hxc_caxecraft_app_AppScreen_EditorTestPlay)
            {
              struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n988 = hxc_l_editorScreen;
              hxc_l_gc_roots[479] = (const void *)hxc_l_tmp_load_result_n988;
              if (hxc_l_tmp_load_result_n988 == NULL)
              {
                abort();
              }
              struct hxc_optional_caxecraft_scenario_FlowTickResult hxc_l_tmp_load_result_n989 = hxc_l_flow;
              if (!hxc_l_tmp_load_result_n989.hxc_has_value)
              {
                abort();
              }
              hxc_caxecraft_app_CaxecraftEditorScreen_observeFlowTrace(hxc_l_tmp_load_result_n988, hxc_l_tmp_load_result_n989.hxc_value.hxc_trace);
            }
            struct hxc_optional_caxecraft_scenario_FlowTickResult hxc_l_tmp_load_result_n992 = hxc_l_flow;
            if (!hxc_l_tmp_load_result_n992.hxc_has_value)
            {
              abort();
            }
            int32_t hxc_l_tmp_array_length_result_n995;
            if (hxc_array_ref_length(hxc_l_tmp_load_result_n992.hxc_value.hxc_diagnostics, &hxc_l_tmp_array_length_result_n995) != HXC_STATUS_OK)
            {
              abort();
            }
            if (hxc_l_tmp_array_length_result_n995 == 0)
            {
              int32_t hxc_l_g_hb8ce9fce454e = 0;
              struct hxc_optional_caxecraft_scenario_FlowTickResult hxc_l_tmp_load_result_n996 = hxc_l_flow;
              if (!hxc_l_tmp_load_result_n996.hxc_has_value)
              {
                abort();
              }
              hxc_l_g1_hefad70c46f55 = hxc_l_tmp_load_result_n996.hxc_value.hxc_presentation;
              if (hxc_array_ref_retain(hxc_l_g1_hefad70c46f55) != HXC_STATUS_OK)
              {
                abort();
              }
              while (1)
              {
                int32_t hxc_l_tmp_load_result_n999 = hxc_l_g_hb8ce9fce454e;
                int32_t hxc_l_tmp_array_length_result_n1001;
                if (hxc_array_ref_length(hxc_l_g1_hefad70c46f55, &hxc_l_tmp_array_length_result_n1001) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (!(hxc_l_tmp_load_result_n999 < hxc_l_tmp_array_length_result_n1001))
                {
                  break;
                }
                struct hxc_array_ref *hxc_l_tmp_load_result_n1002 = hxc_l_g1_hefad70c46f55;
                struct hxc_caxecraft_scenario_FlowPresentationEvent hxc_l_tmp_array_get_result_n1004;
                if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n1002, (size_t)hxc_l_g_hb8ce9fce454e, &hxc_l_tmp_array_get_result_n1004) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_l_tmp_array_element_owner_n341 = hxc_l_tmp_array_get_result_n1004;
                hxc_l_event_hca54bd015c09 = hxc_l_tmp_array_element_owner_n341;
                if (hxc_enum_147eda7c_retain(&hxc_l_event_hca54bd015c09) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_l_g_hb8ce9fce454e = hxc_i32_add_wrapping(hxc_l_g_hb8ce9fce454e, 1);
                switch (hxc_l_event_hca54bd015c09.hxc_tag) {
                  case hxc_caxecraft_scenario_FlowPresentationEvent_DialogueRequested:
                    {
                      if (hxc_l_event_hca54bd015c09.hxc_tag != hxc_caxecraft_scenario_FlowPresentationEvent_DialogueRequested)
                      {
                        abort();
                      }
                      hxc_string hxc_l_tmp_enum_payload_project_n1009 = hxc_l_event_hca54bd015c09.hxc_payload.hxc_DialogueRequested.hxc_id;
                      hxc_l_id_hb31341502129 = hxc_l_tmp_enum_payload_project_n1009;
                      if (hxc_string_retain(hxc_l_id_hb31341502129) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_string hxc_l_tmp_string_assignment_replacement_owner_n343 = hxc_l_id_hb31341502129;
                      if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n343) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n1011 = hxc_l_tmp_string_assignment_replacement_owner_n343;
                      if (hxc_string_release(&hxc_l_activeDialogue) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_l_activeDialogue = hxc_l_tmp_string_assignment_replacement_owned_load_result_n1011;
                      struct hxc_caxecraft_app_ConversationState hxc_l_tmp_call_result_n1012 = hxc_caxecraft_app_ConversationFlow_beginConversation();
                      hxc_l_conversation = (struct hxc_optional_caxecraft_app_ConversationState){ .hxc_has_value = true, .hxc_value = hxc_l_tmp_call_result_n1012 };
                      if (hxc_string_release(&hxc_l_id_hb31341502129) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      break;
                    }
                  case hxc_caxecraft_scenario_FlowPresentationEvent_JournalAdded:
                    {
                      if (hxc_l_event_hca54bd015c09.hxc_tag != hxc_caxecraft_scenario_FlowPresentationEvent_JournalAdded)
                      {
                        abort();
                      }
                      hxc_string hxc_l_tmp_enum_payload_project_n1015 = hxc_l_event_hca54bd015c09.hxc_payload.hxc_JournalAdded.hxc_id;
                      hxc_l_id_h50388296effa = hxc_l_tmp_enum_payload_project_n1015;
                      if (hxc_string_retain(hxc_l_id_h50388296effa) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_string hxc_l_tmp_string_assignment_replacement_owner_n345 = hxc_l_id_h50388296effa;
                      if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n345) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n1017 = hxc_l_tmp_string_assignment_replacement_owner_n345;
                      if (hxc_string_release(&hxc_l_latestJournalId) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_l_latestJournalId = hxc_l_tmp_string_assignment_replacement_owned_load_result_n1017;
                      if (hxc_string_release(&hxc_l_id_h50388296effa) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      break;
                    }
                  case hxc_caxecraft_scenario_FlowPresentationEvent_CampaignExitRequested:
                    {
                      if (hxc_l_event_hca54bd015c09.hxc_tag != hxc_caxecraft_scenario_FlowPresentationEvent_CampaignExitRequested)
                      {
                        abort();
                      }
                      hxc_string hxc_l_tmp_enum_payload_project_n1019 = hxc_l_event_hca54bd015c09.hxc_payload.hxc_CampaignExitRequested.hxc_exit;
                      hxc_l_exit = hxc_l_tmp_enum_payload_project_n1019;
                      if (hxc_string_retain(hxc_l_exit) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      int32_t hxc_l_tmp_load_result_n1020 = hxc_l_selectedMode;
                      bool hxc_l_tmp_short_circuit_result_n347 = hxc_l_tmp_load_result_n1020 != 1;
                      if (!(hxc_l_tmp_load_result_n1020 != 1))
                      {
                        bool hxc_l_tmp_call_result_n1022 = hxc_caxecraft_app_AppScreen_acceptsCampaignExit(hxc_l_screen);
                        hxc_l_tmp_short_circuit_result_n347 = !hxc_l_tmp_call_result_n1022;
                      }
                      if (hxc_l_tmp_short_circuit_result_n347)
                      {
                        hxc_string hxc_l_tmp_string_concat_result_n1025 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                        if (hxc_string_concat_ref((hxc_string){ (const uint8_t *)"caxecraft: ignored campaign exit outside active Adventure play: ", 64, true, NULL }, hxc_l_exit, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n1025) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        hxc_l_tmp_sys_println_string_argument_owner_n348 = hxc_l_tmp_string_concat_result_n1025;
                        if (hxc_io_println(hxc_l_tmp_sys_println_string_argument_owner_n348) != HXC_STATUS_OK)
                        {
                          if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n348) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          if (hxc_string_release(&hxc_l_exit) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_enum_147eda7c_destroy(&hxc_l_event_hca54bd015c09);
                          hxc_array_ce94fc36_element_destroy(NULL, &hxc_l_tmp_array_element_owner_n341);
                          if (hxc_array_ref_release(hxc_l_g1_hefad70c46f55) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_optional_594996a9_destroy(&hxc_l_flow);
                          if (hxc_array_ref_release(hxc_l_g1_h8799bdbf8c4a) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_record_7f5c62bf_destroy(&hxc_l_gameTick);
                          hxc_record_07303bf4_destroy(&hxc_l_tmp_instance_call_argument_0_owner_n331);
                          hxc_enum_59188943_destroy(&hxc_l_editorActionForFrame);
                          hxc_record_afcab840_destroy(&hxc_l_initialView);
                          hxc_record_afcab840_destroy(&hxc_l_initialPresentation);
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
                        if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n348) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                      }
                      else
                      {
                        hxc_l_gc_roots[480] = (const void *)hxc_l_campaign;
                        struct hxc_caxecraft_content_CampaignManifest *hxc_l_selectedCampaign_h244c050a253b = hxc_l_campaign;
                        hxc_l_gc_roots[481] = (const void *)hxc_l_campaignLevel;
                        struct hxc_caxecraft_content_CampaignLevel *hxc_l_sourceLevel_h0822300ee886 = hxc_l_campaignLevel;
                        struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n1029 = hxc_l_selectedCampaign_h244c050a253b;
                        hxc_l_gc_roots[482] = (const void *)hxc_l_tmp_load_result_n1029;
                        hxc_l_gc_roots[483] = (const void *)NULL;
                        bool hxc_l_tmp_short_circuit_result_n351 = hxc_l_tmp_load_result_n1029 == NULL;
                        if (!(hxc_l_tmp_load_result_n1029 == NULL))
                        {
                          hxc_l_gc_roots[484] = (const void *)hxc_l_sourceLevel_h0822300ee886;
                          hxc_l_gc_roots[485] = (const void *)NULL;
                          hxc_l_tmp_short_circuit_result_n351 = hxc_l_sourceLevel_h0822300ee886 == NULL;
                        }
                        if (hxc_l_tmp_short_circuit_result_n351)
                        {
                          hxc_string hxc_l_tmp_string_concat_result_n1033 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                          if (hxc_string_concat_ref((hxc_string){ (const uint8_t *)"caxecraft: ignored campaign exit without an active campaign: ", 61, true, NULL }, hxc_l_exit, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n1033) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_l_tmp_sys_println_string_argument_owner_n352 = hxc_l_tmp_string_concat_result_n1033;
                          if (hxc_io_println(hxc_l_tmp_sys_println_string_argument_owner_n352) != HXC_STATUS_OK)
                          {
                            if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n352) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            if (hxc_string_release(&hxc_l_exit) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            hxc_enum_147eda7c_destroy(&hxc_l_event_hca54bd015c09);
                            hxc_array_ce94fc36_element_destroy(NULL, &hxc_l_tmp_array_element_owner_n341);
                            if (hxc_array_ref_release(hxc_l_g1_hefad70c46f55) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            hxc_optional_594996a9_destroy(&hxc_l_flow);
                            if (hxc_array_ref_release(hxc_l_g1_h8799bdbf8c4a) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            hxc_record_7f5c62bf_destroy(&hxc_l_gameTick);
                            hxc_record_07303bf4_destroy(&hxc_l_tmp_instance_call_argument_0_owner_n331);
                            hxc_enum_59188943_destroy(&hxc_l_editorActionForFrame);
                            hxc_record_afcab840_destroy(&hxc_l_initialView);
                            hxc_record_afcab840_destroy(&hxc_l_initialPresentation);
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
                          if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n352) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                        }
                        else
                        {
                          struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n1035 = hxc_l_selectedCampaign_h244c050a253b;
                          hxc_l_gc_roots[486] = (const void *)hxc_l_tmp_load_result_n1035;
                          if (hxc_l_tmp_load_result_n1035 == NULL)
                          {
                            abort();
                          }
                          struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n1036 = hxc_l_sourceLevel_h0822300ee886;
                          hxc_l_gc_roots[487] = (const void *)hxc_l_tmp_load_result_n1036;
                          if (hxc_l_tmp_load_result_n1036 == NULL)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_class_field_load_result_n1037 = (*hxc_l_tmp_load_result_n1036).hxc_id;
                          struct hxc_caxecraft_content_CampaignTransition *hxc_l_tmp_instance_call_result_n1039 = hxc_caxecraft_content_CampaignManifest_transitionForRequest(hxc_l_tmp_load_result_n1035, hxc_l_tmp_class_field_load_result_n1037, hxc_l_exit);
                          hxc_l_gc_roots[488] = (const void *)hxc_l_tmp_instance_call_result_n1039;
                          struct hxc_caxecraft_content_CampaignTransition *hxc_l_transition_hfdb9dac0da5b = hxc_l_tmp_instance_call_result_n1039;
                          hxc_l_gc_roots[489] = (const void *)hxc_l_transition_hfdb9dac0da5b;
                          hxc_l_gc_roots[490] = (const void *)NULL;
                          if (hxc_l_transition_hfdb9dac0da5b == NULL)
                          {
                            hxc_string hxc_l_tmp_string_concat_result_n1042 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                            if (hxc_string_concat_ref((hxc_string){ (const uint8_t *)"caxecraft: ignored unknown campaign exit ", 41, true, NULL }, hxc_l_exit, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n1042) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            hxc_l_tmp_string_concat_left_owner_n354 = hxc_l_tmp_string_concat_result_n1042;
                            hxc_string hxc_l_tmp_string_concat_result_n1044 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                            if (hxc_string_concat_ref(hxc_l_tmp_string_concat_left_owner_n354, (hxc_string){ (const uint8_t *)" from ", 6, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n1044) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            hxc_l_tmp_string_concat_left_owner_n355 = hxc_l_tmp_string_concat_result_n1044;
                            hxc_string hxc_l_tmp_string_concat_left_borrow_result_n1045 = hxc_l_tmp_string_concat_left_owner_n355;
                            struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n1046 = hxc_l_sourceLevel_h0822300ee886;
                            hxc_l_gc_roots[491] = (const void *)hxc_l_tmp_load_result_n1046;
                            if (hxc_l_tmp_load_result_n1046 == NULL)
                            {
                              abort();
                            }
                            hxc_string hxc_l_tmp_class_field_load_result_n1047 = (*hxc_l_tmp_load_result_n1046).hxc_id;
                            hxc_string hxc_l_tmp_string_concat_result_n1048 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                            if (hxc_string_concat_ref(hxc_l_tmp_string_concat_left_borrow_result_n1045, hxc_l_tmp_class_field_load_result_n1047, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n1048) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            hxc_l_tmp_sys_println_string_argument_owner_n356 = hxc_l_tmp_string_concat_result_n1048;
                            if (hxc_io_println(hxc_l_tmp_sys_println_string_argument_owner_n356) != HXC_STATUS_OK)
                            {
                              if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n356) != HXC_STATUS_OK)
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
                              if (hxc_string_release(&hxc_l_exit) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              hxc_enum_147eda7c_destroy(&hxc_l_event_hca54bd015c09);
                              hxc_array_ce94fc36_element_destroy(NULL, &hxc_l_tmp_array_element_owner_n341);
                              if (hxc_array_ref_release(hxc_l_g1_hefad70c46f55) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              hxc_optional_594996a9_destroy(&hxc_l_flow);
                              if (hxc_array_ref_release(hxc_l_g1_h8799bdbf8c4a) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              hxc_record_7f5c62bf_destroy(&hxc_l_gameTick);
                              hxc_record_07303bf4_destroy(&hxc_l_tmp_instance_call_argument_0_owner_n331);
                              hxc_enum_59188943_destroy(&hxc_l_editorActionForFrame);
                              hxc_record_afcab840_destroy(&hxc_l_initialView);
                              hxc_record_afcab840_destroy(&hxc_l_initialPresentation);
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
                            if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n356) != HXC_STATUS_OK)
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
                          }
                          else
                          {
                            struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n1050 = hxc_l_selectedCampaign_h244c050a253b;
                            hxc_l_gc_roots[492] = (const void *)hxc_l_tmp_load_result_n1050;
                            if (hxc_l_tmp_load_result_n1050 == NULL)
                            {
                              abort();
                            }
                            struct hxc_caxecraft_content_CampaignTransition *hxc_l_tmp_load_result_n1051 = hxc_l_transition_hfdb9dac0da5b;
                            hxc_l_gc_roots[493] = (const void *)hxc_l_tmp_load_result_n1051;
                            if (hxc_l_tmp_load_result_n1051 == NULL)
                            {
                              abort();
                            }
                            hxc_string hxc_l_tmp_class_field_load_result_n1052 = (*hxc_l_tmp_load_result_n1051).hxc_destinationLevel;
                            struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_instance_call_result_n1053 = hxc_caxecraft_content_CampaignManifest_level(hxc_l_tmp_load_result_n1050, hxc_l_tmp_class_field_load_result_n1052);
                            hxc_l_gc_roots[494] = (const void *)hxc_l_tmp_instance_call_result_n1053;
                            struct hxc_caxecraft_content_CampaignLevel *hxc_l_nextLevel = hxc_l_tmp_instance_call_result_n1053;
                            hxc_l_gc_roots[495] = (const void *)hxc_l_nextLevel;
                            hxc_l_gc_roots[496] = (const void *)NULL;
                            if (hxc_l_nextLevel == NULL)
                            {
                              if (hxc_io_println((hxc_string){ (const uint8_t *)"caxecraft: campaign destination disappeared after manifest validation", 69, true, NULL }) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                            }
                            else
                            {
                              hxc_l_gc_roots[497] = (const void *)hxc_l_preparedPortal;
                              struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_portal_hbddce8d7381f = hxc_l_preparedPortal;
                              struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_tmp_load_result_n1056 = hxc_l_portal_hbddce8d7381f;
                              hxc_l_gc_roots[498] = (const void *)hxc_l_tmp_load_result_n1056;
                              hxc_l_gc_roots[499] = (const void *)NULL;
                              bool hxc_l_tmp_short_circuit_result_n359 = hxc_l_tmp_load_result_n1056 != NULL;
                              if (hxc_l_tmp_load_result_n1056 != NULL)
                              {
                                hxc_l_gc_roots[500] = (const void *)hxc_l_portal_hbddce8d7381f;
                                struct hxc_caxecraft_content_CampaignTransition *hxc_l_tmp_class_field_load_result_n1058 = (*hxc_l_portal_hbddce8d7381f).hxc_transitionValue;
                                hxc_l_gc_roots[501] = (const void *)hxc_l_tmp_class_field_load_result_n1058;
                                if (hxc_l_tmp_class_field_load_result_n1058 == NULL)
                                {
                                  abort();
                                }
                                hxc_string hxc_l_tmp_class_field_load_result_n1059 = (*hxc_l_tmp_class_field_load_result_n1058).hxc_exit;
                                struct hxc_caxecraft_content_CampaignTransition *hxc_l_tmp_load_result_n1060 = hxc_l_transition_hfdb9dac0da5b;
                                hxc_l_gc_roots[502] = (const void *)hxc_l_tmp_load_result_n1060;
                                if (hxc_l_tmp_load_result_n1060 == NULL)
                                {
                                  abort();
                                }
                                hxc_string hxc_l_tmp_class_field_load_result_n1061 = (*hxc_l_tmp_load_result_n1060).hxc_exit;
                                bool hxc_l_tmp_string_equality_result_n360 = hxc_l_tmp_class_field_load_result_n1059.data == NULL || hxc_l_tmp_class_field_load_result_n1061.data == NULL ? hxc_l_tmp_class_field_load_result_n1059.data == hxc_l_tmp_class_field_load_result_n1061.data : hxc_l_tmp_class_field_load_result_n1059.byte_length == hxc_l_tmp_class_field_load_result_n1061.byte_length && (hxc_l_tmp_class_field_load_result_n1059.byte_length == 0 || memcmp(hxc_l_tmp_class_field_load_result_n1059.data, hxc_l_tmp_class_field_load_result_n1061.data, hxc_l_tmp_class_field_load_result_n1059.byte_length) == 0);
                                bool hxc_l_tmp_string_equality_result_result_n1063 = hxc_l_tmp_string_equality_result_n360;
                                bool hxc_l_tmp_short_circuit_result_n361 = hxc_l_tmp_string_equality_result_result_n1063;
                                if (hxc_l_tmp_string_equality_result_result_n1063)
                                {
                                  hxc_l_gc_roots[503] = (const void *)hxc_l_portal_hbddce8d7381f;
                                  struct hxc_caxecraft_content_CampaignTransition *hxc_l_tmp_class_field_load_result_n1065 = (*hxc_l_portal_hbddce8d7381f).hxc_transitionValue;
                                  hxc_l_gc_roots[504] = (const void *)hxc_l_tmp_class_field_load_result_n1065;
                                  if (hxc_l_tmp_class_field_load_result_n1065 == NULL)
                                  {
                                    abort();
                                  }
                                  hxc_string hxc_l_tmp_class_field_load_result_n1066 = (*hxc_l_tmp_class_field_load_result_n1065).hxc_sourceLevel;
                                  struct hxc_caxecraft_content_CampaignTransition *hxc_l_tmp_load_result_n1067 = hxc_l_transition_hfdb9dac0da5b;
                                  hxc_l_gc_roots[505] = (const void *)hxc_l_tmp_load_result_n1067;
                                  if (hxc_l_tmp_load_result_n1067 == NULL)
                                  {
                                    abort();
                                  }
                                  hxc_string hxc_l_tmp_class_field_load_result_n1068 = (*hxc_l_tmp_load_result_n1067).hxc_sourceLevel;
                                  bool hxc_l_tmp_string_equality_result_n362 = hxc_l_tmp_class_field_load_result_n1066.data == NULL || hxc_l_tmp_class_field_load_result_n1068.data == NULL ? hxc_l_tmp_class_field_load_result_n1066.data == hxc_l_tmp_class_field_load_result_n1068.data : hxc_l_tmp_class_field_load_result_n1066.byte_length == hxc_l_tmp_class_field_load_result_n1068.byte_length && (hxc_l_tmp_class_field_load_result_n1066.byte_length == 0 || memcmp(hxc_l_tmp_class_field_load_result_n1066.data, hxc_l_tmp_class_field_load_result_n1068.data, hxc_l_tmp_class_field_load_result_n1066.byte_length) == 0);
                                  hxc_l_tmp_short_circuit_result_n361 = hxc_l_tmp_string_equality_result_n362;
                                }
                                bool hxc_l_tmp_short_circuit_load_result_n1071 = hxc_l_tmp_short_circuit_result_n361;
                                bool hxc_l_tmp_short_circuit_result_n363 = hxc_l_tmp_short_circuit_load_result_n1071;
                                if (hxc_l_tmp_short_circuit_load_result_n1071)
                                {
                                  hxc_l_gc_roots[506] = (const void *)hxc_l_portal_hbddce8d7381f;
                                  struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_class_field_load_result_n1073 = (*hxc_l_portal_hbddce8d7381f).hxc_destinationValue;
                                  hxc_l_gc_roots[507] = (const void *)hxc_l_tmp_class_field_load_result_n1073;
                                  if (hxc_l_tmp_class_field_load_result_n1073 == NULL)
                                  {
                                    abort();
                                  }
                                  hxc_string hxc_l_tmp_class_field_load_result_n1074 = (*hxc_l_tmp_class_field_load_result_n1073).hxc_id;
                                  struct hxc_caxecraft_content_CampaignTransition *hxc_l_tmp_load_result_n1075 = hxc_l_transition_hfdb9dac0da5b;
                                  hxc_l_gc_roots[508] = (const void *)hxc_l_tmp_load_result_n1075;
                                  if (hxc_l_tmp_load_result_n1075 == NULL)
                                  {
                                    abort();
                                  }
                                  hxc_string hxc_l_tmp_class_field_load_result_n1076 = (*hxc_l_tmp_load_result_n1075).hxc_destinationLevel;
                                  bool hxc_l_tmp_string_equality_result_n364 = hxc_l_tmp_class_field_load_result_n1074.data == NULL || hxc_l_tmp_class_field_load_result_n1076.data == NULL ? hxc_l_tmp_class_field_load_result_n1074.data == hxc_l_tmp_class_field_load_result_n1076.data : hxc_l_tmp_class_field_load_result_n1074.byte_length == hxc_l_tmp_class_field_load_result_n1076.byte_length && (hxc_l_tmp_class_field_load_result_n1074.byte_length == 0 || memcmp(hxc_l_tmp_class_field_load_result_n1074.data, hxc_l_tmp_class_field_load_result_n1076.data, hxc_l_tmp_class_field_load_result_n1074.byte_length) == 0);
                                  hxc_l_tmp_short_circuit_result_n363 = hxc_l_tmp_string_equality_result_n364;
                                }
                                hxc_l_tmp_short_circuit_result_n359 = hxc_l_tmp_short_circuit_result_n363;
                              }
                              if (hxc_l_tmp_short_circuit_result_n359)
                              {
                                hxc_l_gc_roots[509] = (const void *)hxc_l_portal_hbddce8d7381f;
                                hxc_l_pendingCampaignPortal = hxc_l_portal_hbddce8d7381f;
                                hxc_l_gc_roots[510] = (const void *)NULL;
                                hxc_l_preparedPortal = NULL;
                              }
                              else
                              {
                                hxc_l_gc_roots[511] = (const void *)hxc_l_nextLevel;
                                hxc_l_pendingCampaignLevel = hxc_l_nextLevel;
                                struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n1083 = hxc_l_nextLevel;
                                hxc_l_gc_roots[512] = (const void *)hxc_l_tmp_load_result_n1083;
                                if (hxc_l_tmp_load_result_n1083 == NULL)
                                {
                                  abort();
                                }
                                hxc_string hxc_l_tmp_class_field_load_result_n1084 = (*hxc_l_tmp_load_result_n1083).hxc_id;
                                hxc_string hxc_l_tmp_string_assignment_replacement_owner_n365 = hxc_l_tmp_class_field_load_result_n1084;
                                if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n365) != HXC_STATUS_OK)
                                {
                                  abort();
                                }
                                hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n1085 = hxc_l_tmp_string_assignment_replacement_owner_n365;
                                if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
                                {
                                  abort();
                                }
                                hxc_l_pendingCampaignLabel = hxc_l_tmp_string_assignment_replacement_owned_load_result_n1085;
                                hxc_l_loadingFramePresented = false;
                                enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n1087 = hxc_caxecraft_app_AppScreen_beginLoading(hxc_l_screen);
                                hxc_l_screen = hxc_l_tmp_call_result_n1087;
                                EnableCursor();
                              }
                              hxc_l_accumulator = 0.0;
                              hxc_l_jumpQueued = false;
                            }
                          }
                        }
                      }
                      if (hxc_string_release(&hxc_l_exit) != HXC_STATUS_OK)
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
                hxc_enum_147eda7c_destroy(&hxc_l_event_hca54bd015c09);
                hxc_array_ce94fc36_element_destroy(NULL, &hxc_l_tmp_array_element_owner_n341);
              }
              struct hxc_optional_caxecraft_scenario_FlowTickResult hxc_l_tmp_load_result_n1088 = hxc_l_flow;
              if (!hxc_l_tmp_load_result_n1088.hxc_has_value)
              {
                abort();
              }
              hxc_string hxc_l_tmp_string_assignment_replacement_owner_n366 = hxc_l_tmp_load_result_n1088.hxc_value.hxc_activeObjective;
              if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n366) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n1091 = hxc_l_tmp_string_assignment_replacement_owner_n366;
              if (hxc_string_release(&hxc_l_currentObjectiveId) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_l_currentObjectiveId = hxc_l_tmp_string_assignment_replacement_owned_load_result_n1091;
              if (hxc_array_ref_release(hxc_l_g1_hefad70c46f55) != HXC_STATUS_OK)
              {
                abort();
              }
            }
          }
          if (hxc_l_gameTick.hxc_committed)
          {
            struct hxc_caxecraft_app_MotionHistory hxc_l_tmp_load_result_n1093 = hxc_l_motionHistory;
            struct hxc_caxecraft_app_MotionHistory hxc_l_tmp_call_result_n1095 = hxc_caxecraft_app_MotionInterpolation_advance(hxc_l_tmp_load_result_n1093, hxc_l_character.hxc_body);
            hxc_l_motionHistory = hxc_l_tmp_call_result_n1095;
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
              int32_t hxc_l_tmp_load_result_n1099 = hxc_l_pickupIndex;
              struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1100 = hxc_l_levelView_h37960af8bef4;
              hxc_l_gc_roots[513] = (const void *)hxc_l_tmp_load_result_n1100;
              if (hxc_l_tmp_load_result_n1100 == NULL)
              {
                abort();
              }
              struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n1101 = (*hxc_l_tmp_load_result_n1100).hxc_items;
              int32_t hxc_l_tmp_array_length_result_n1102;
              if (hxc_array_ref_length(hxc_l_tmp_class_field_load_result_n1101, &hxc_l_tmp_array_length_result_n1102) != HXC_STATUS_OK)
              {
                abort();
              }
              if (!(hxc_l_tmp_load_result_n1099 < hxc_l_tmp_array_length_result_n1102))
              {
                break;
              }
              struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1103 = hxc_l_levelView_h37960af8bef4;
              hxc_l_gc_roots[514] = (const void *)hxc_l_tmp_load_result_n1103;
              if (hxc_l_tmp_load_result_n1103 == NULL)
              {
                abort();
              }
              struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n1104 = (*hxc_l_tmp_load_result_n1103).hxc_items;
              struct hxc_caxecraft_app_LoadedWorldItem hxc_l_tmp_array_get_result_n1106;
              if (hxc_array_ref_get_copy(hxc_l_tmp_class_field_load_result_n1104, (size_t)hxc_l_pickupIndex, &hxc_l_tmp_array_get_result_n1106) != HXC_STATUS_OK)
              {
                abort();
              }
              struct hxc_caxecraft_app_LoadedWorldItem hxc_l_loadedItem = hxc_l_tmp_array_get_result_n1106;
              struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1107 = hxc_l_session;
              hxc_l_gc_roots[515] = (const void *)hxc_l_tmp_load_result_n1107;
              if (hxc_l_tmp_load_result_n1107 == NULL)
              {
                abort();
              }
              bool hxc_l_tmp_instance_call_result_n1109 = hxc_caxecraft_domain_GameSession_authoredItemIsActive(hxc_l_tmp_load_result_n1107, hxc_l_pickupIndex);
              bool hxc_l_tmp_short_circuit_result_n369 = hxc_l_tmp_instance_call_result_n1109;
              if (hxc_l_tmp_instance_call_result_n1109)
              {
                double hxc_l_tmp_record_field_load_result_n1110 = hxc_l_character.hxc_body.hxc_x;
                double hxc_l_tmp_record_field_load_result_n1111 = hxc_l_character.hxc_body.hxc_y;
                double hxc_l_tmp_record_field_load_result_n1112 = hxc_l_character.hxc_body.hxc_z;
                int32_t hxc_l_tmp_record_field_load_result_n1113 = hxc_l_loadedItem.hxc_xMilli;
                int32_t hxc_l_tmp_record_field_load_result_n1114 = hxc_l_loadedItem.hxc_yMilli;
                bool hxc_l_tmp_call_result_n1116 = hxc_caxecraft_gameplay_WorldItemPickup_isInRange(hxc_l_tmp_record_field_load_result_n1110, hxc_l_tmp_record_field_load_result_n1111, hxc_l_tmp_record_field_load_result_n1112, hxc_l_tmp_record_field_load_result_n1113, hxc_l_tmp_record_field_load_result_n1114, hxc_l_loadedItem.hxc_zMilli);
                hxc_l_tmp_short_circuit_result_n369 = hxc_l_tmp_call_result_n1116;
              }
              if (hxc_l_tmp_short_circuit_result_n369)
              {
                int32_t hxc_l_itemCode = hxc_l_loadedItem.hxc_storageCode;
                struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n1119 = hxc_l_contentRegistry;
                hxc_l_gc_roots[516] = (const void *)hxc_l_tmp_load_result_n1119;
                if (hxc_l_tmp_load_result_n1119 == NULL)
                {
                  abort();
                }
                struct hxc_optional_caxecraft_domain_AquaticEquipment hxc_l_tmp_instance_call_result_n1121 = hxc_caxecraft_content_RuntimeContentRegistry_itemAquaticEquipment(hxc_l_tmp_load_result_n1119, hxc_l_itemCode);
                hxc_l_equipment = hxc_l_tmp_instance_call_result_n1121;
                struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n1122 = hxc_l_contentRegistry;
                hxc_l_gc_roots[517] = (const void *)hxc_l_tmp_load_result_n1122;
                enum hxc_caxecraft_gameplay_ItemUse hxc_l_tmp_instance_call_result_n1124 = hxc_caxecraft_content_RuntimeContentRegistry_itemUseProfile(hxc_l_tmp_load_result_n1122, hxc_l_itemCode);
                bool hxc_l_tmp_short_circuit_result_n372 = hxc_l_tmp_instance_call_result_n1124 == hxc_caxecraft_gameplay_ItemUse_EquipAquatic;
                if (hxc_l_tmp_instance_call_result_n1124 == hxc_caxecraft_gameplay_ItemUse_EquipAquatic)
                {
                  hxc_l_tmp_short_circuit_result_n372 = hxc_l_equipment.hxc_has_value;
                }
                if (hxc_l_tmp_short_circuit_result_n372)
                {
                  struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1128 = hxc_l_session;
                  hxc_l_gc_roots[518] = (const void *)hxc_l_tmp_load_result_n1128;
                  if (hxc_l_tmp_load_result_n1128 == NULL)
                  {
                    abort();
                  }
                  int32_t hxc_l_tmp_load_result_n1129 = hxc_l_pickupIndex;
                  struct hxc_optional_caxecraft_domain_AquaticEquipment hxc_l_tmp_load_result_n1130 = hxc_l_equipment;
                  if (!hxc_l_tmp_load_result_n1130.hxc_has_value)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_domain_AuthoredAquaticEquipmentResult hxc_l_tmp_instance_call_result_n1132 = hxc_caxecraft_domain_GameSession_collectAuthoredAquaticEquipment(hxc_l_tmp_load_result_n1128, hxc_l_tmp_load_result_n1129, hxc_l_tmp_load_result_n1130.hxc_value);
                  struct hxc_caxecraft_domain_AuthoredAquaticEquipmentResult hxc_l_pickup_h4349cd184c2a = hxc_l_tmp_instance_call_result_n1132;
                  hxc_l_character = hxc_l_pickup_h4349cd184c2a.hxc_character;
                  if (!hxc_l_pickup_h4349cd184c2a.hxc_resolved)
                  {
                    hxc_l_quit = true;
                  }
                  else
                  {
                    if (hxc_l_pickup_h4349cd184c2a.hxc_collected)
                    {
                      hxc_l_aquaticEquipmentFrames = 120;
                    }
                  }
                }
                else
                {
                  struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n1136 = hxc_l_contentRegistry;
                  hxc_l_gc_roots[519] = (const void *)hxc_l_tmp_load_result_n1136;
                  if (hxc_l_tmp_load_result_n1136 == NULL)
                  {
                    abort();
                  }
                  struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_tmp_instance_call_result_n1138 = hxc_caxecraft_content_RuntimeContentRegistry_itemDefinitionAt(hxc_l_tmp_load_result_n1136, hxc_l_itemCode);
                  hxc_l_pickedItem = hxc_l_tmp_instance_call_result_n1138;
                  if (hxc_l_pickedItem.hxc_has_value)
                  {
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1140 = hxc_l_session;
                    hxc_l_gc_roots[520] = (const void *)hxc_l_tmp_load_result_n1140;
                    if (hxc_l_tmp_load_result_n1140 == NULL)
                    {
                      abort();
                    }
                    int32_t hxc_l_tmp_load_result_n1141 = hxc_l_pickupIndex;
                    struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_load_result_n1142 = hxc_l_inventory;
                    struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_tmp_load_result_n1143 = hxc_l_pickedItem;
                    if (!hxc_l_tmp_load_result_n1143.hxc_has_value)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_domain_AuthoredInventoryItemResult hxc_l_tmp_instance_call_result_n1146 = hxc_caxecraft_domain_GameSession_collectAuthoredInventoryItem(hxc_l_tmp_load_result_n1140, hxc_l_tmp_load_result_n1141, hxc_l_tmp_load_result_n1142, hxc_l_tmp_load_result_n1143.hxc_value, hxc_l_loadedItem.hxc_quantity);
                    hxc_l_pickup_he343a9ea9622 = hxc_l_tmp_instance_call_result_n1146;
                    struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owner_n376 = hxc_l_pickup_he343a9ea9622.hxc_inventory;
                    if (hxc_record_87f21908_retain(&hxc_l_tmp_record_assignment_replacement_owner_n376) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owned_load_result_n1148 = hxc_l_tmp_record_assignment_replacement_owner_n376;
                    hxc_record_87f21908_destroy(&hxc_l_inventory);
                    hxc_l_inventory = hxc_l_tmp_record_assignment_replacement_owned_load_result_n1148;
                    if (!hxc_l_pickup_he343a9ea9622.hxc_resolved)
                    {
                      hxc_l_quit = true;
                    }
                    hxc_record_e37a1cb5_destroy(&hxc_l_pickup_he343a9ea9622);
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
              struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1153 = hxc_l_session;
              hxc_l_gc_roots[521] = (const void *)hxc_l_tmp_load_result_n1153;
              if (hxc_l_tmp_load_result_n1153 == NULL)
              {
                abort();
              }
              int32_t hxc_l_tmp_record_field_load_result_n1154 = hxc_l_gameTick.hxc_tickIndex;
              struct hxc_caxecraft_domain_ActorControllerTickResult hxc_l_tmp_instance_call_result_n1156 = hxc_caxecraft_domain_GameSession_stepAuthoredActorControllers(hxc_l_tmp_load_result_n1153, hxc_l_tmp_record_field_load_result_n1154, hxc_l_damagePolicy);
              struct hxc_caxecraft_domain_ActorControllerTickResult hxc_l_actorTick = hxc_l_tmp_instance_call_result_n1156;
              switch (hxc_l_actorTick.hxc_status.hxc_tag) {
                case hxc_caxecraft_domain_ActorControllerTickStatus_ControllersAdvanced:
                  {
                    hxc_l_availableInteractionPrompt = hxc_caxecraft_app_InteractionPrompt_NoInteractionPrompt;
                    int32_t hxc_l_g_h840aab444fd8 = 0;
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1159 = hxc_l_session;
                    hxc_l_gc_roots[527] = (const void *)hxc_l_tmp_load_result_n1159;
                    if (hxc_l_tmp_load_result_n1159 == NULL)
                    {
                      abort();
                    }
                    struct hxc_array_ref *hxc_l_tmp_instance_call_result_n1160 = hxc_caxecraft_domain_GameSession_actorControllerEventSnapshots(hxc_l_tmp_load_result_n1159);
                    hxc_l_g1_h3ac9f516ae1a = hxc_l_tmp_instance_call_result_n1160;
                    while (1)
                    {
                      int32_t hxc_l_tmp_load_result_n1161 = hxc_l_g_h840aab444fd8;
                      int32_t hxc_l_tmp_array_length_result_n1163;
                      if (hxc_array_ref_length(hxc_l_g1_h3ac9f516ae1a, &hxc_l_tmp_array_length_result_n1163) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      if (!(hxc_l_tmp_load_result_n1161 < hxc_l_tmp_array_length_result_n1163))
                      {
                        break;
                      }
                      struct hxc_array_ref *hxc_l_tmp_load_result_n1164 = hxc_l_g1_h3ac9f516ae1a;
                      struct hxc_caxecraft_domain_ActorControllerEvent hxc_l_tmp_array_get_result_n1166;
                      if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n1164, (size_t)hxc_l_g_h840aab444fd8, &hxc_l_tmp_array_get_result_n1166) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_l_tmp_array_element_owner_n381 = hxc_l_tmp_array_get_result_n1166;
                      hxc_l_event_h635382eab1aa = hxc_l_tmp_array_element_owner_n381;
                      if (hxc_enum_8b2a26b8_retain(&hxc_l_event_h635382eab1aa) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_l_g_h840aab444fd8 = hxc_i32_add_wrapping(hxc_l_g_h840aab444fd8, 1);
                      switch (hxc_l_event_h635382eab1aa.hxc_tag) {
                        case hxc_caxecraft_domain_ActorControllerEvent_NoControllerEvent:
                          {
                            break;
                          }
                        case hxc_caxecraft_domain_ActorControllerEvent_InteractionAvailable:
                          {
                            if (hxc_l_event_h635382eab1aa.hxc_tag != hxc_caxecraft_domain_ActorControllerEvent_InteractionAvailable)
                            {
                              abort();
                            }
                            int32_t hxc_l_tmp_enum_payload_project_n1171 = hxc_l_event_h635382eab1aa.hxc_payload.hxc_InteractionAvailable.hxc_characterId;
                            int32_t hxc_l_source_haf3e1a16aee8 = hxc_l_tmp_enum_payload_project_n1171;
                            struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1172 = hxc_l_levelView_h37960af8bef4;
                            hxc_l_gc_roots[528] = (const void *)hxc_l_tmp_load_result_n1172;
                            if (hxc_l_tmp_load_result_n1172 == NULL)
                            {
                              abort();
                            }
                            bool hxc_l_tmp_instance_call_result_n1174 = hxc_caxecraft_app_PlayableLevelView_hasDialogueActor(hxc_l_tmp_load_result_n1172, hxc_l_source_haf3e1a16aee8);
                            if (hxc_l_tmp_instance_call_result_n1174)
                            {
                              hxc_l_availableInteractionPrompt = hxc_caxecraft_app_InteractionPrompt_TalkInteractionPrompt;
                            }
                            break;
                          }
                        case hxc_caxecraft_domain_ActorControllerEvent_LocalPlayerAttack:
                          {
                            if (hxc_l_event_h635382eab1aa.hxc_tag != hxc_caxecraft_domain_ActorControllerEvent_LocalPlayerAttack)
                            {
                              abort();
                            }
                            int32_t hxc_l_tmp_enum_payload_project_n1177 = hxc_l_event_h635382eab1aa.hxc_payload.hxc_LocalPlayerAttack.hxc_characterId;
                            int32_t hxc_l_source_h487d6c1ea50a = hxc_l_tmp_enum_payload_project_n1177;
                            struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1178 = hxc_l_levelView_h37960af8bef4;
                            hxc_l_gc_roots[529] = (const void *)hxc_l_tmp_load_result_n1178;
                            if (hxc_l_tmp_load_result_n1178 == NULL)
                            {
                              abort();
                            }
                            bool hxc_l_tmp_instance_call_result_n1180 = hxc_caxecraft_app_PlayableLevelView_hasEnemyActor(hxc_l_tmp_load_result_n1178, hxc_l_source_h487d6c1ea50a);
                            if (hxc_l_tmp_instance_call_result_n1180)
                            {
                              hxc_l_enemyAttackFrames = 120;
                            }
                            break;
                          }
                        case hxc_caxecraft_domain_ActorControllerEvent_DropRequested:
                          {
                            if (hxc_l_event_h635382eab1aa.hxc_tag != hxc_caxecraft_domain_ActorControllerEvent_DropRequested)
                            {
                              abort();
                            }
                            int32_t hxc_l_tmp_enum_payload_project_n1182 = hxc_l_event_h635382eab1aa.hxc_payload.hxc_DropRequested.hxc_characterId;
                            int32_t hxc_l_source_h695ea428ff7b = hxc_l_tmp_enum_payload_project_n1182;
                            if (hxc_l_event_h635382eab1aa.hxc_tag != hxc_caxecraft_domain_ActorControllerEvent_DropRequested)
                            {
                              abort();
                            }
                            hxc_string hxc_l_tmp_enum_payload_project_n1184 = hxc_l_event_h635382eab1aa.hxc_payload.hxc_DropRequested.hxc_drop;
                            hxc_l_drop_hd29b45b6394a = hxc_l_tmp_enum_payload_project_n1184;
                            if (hxc_string_retain(hxc_l_drop_hd29b45b6394a) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n1185 = hxc_l_contentRegistry;
                            hxc_l_gc_roots[530] = (const void *)hxc_l_tmp_load_result_n1185;
                            if (hxc_l_tmp_load_result_n1185 == NULL)
                            {
                              abort();
                            }
                            struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_tmp_instance_call_result_n1187 = hxc_caxecraft_content_RuntimeContentRegistry_dropItemById(hxc_l_tmp_load_result_n1185, hxc_l_drop_hd29b45b6394a);
                            hxc_l_dropItem = hxc_l_tmp_instance_call_result_n1187;
                            struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n1188 = hxc_l_contentRegistry;
                            hxc_l_gc_roots[531] = (const void *)hxc_l_tmp_load_result_n1188;
                            int32_t hxc_l_tmp_instance_call_result_n1190 = hxc_caxecraft_content_RuntimeContentRegistry_dropQuantityById(hxc_l_tmp_load_result_n1188, hxc_l_drop_hd29b45b6394a);
                            int32_t hxc_l_quantity = hxc_l_tmp_instance_call_result_n1190;
                            struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1191 = hxc_l_session;
                            hxc_l_gc_roots[532] = (const void *)hxc_l_tmp_load_result_n1191;
                            if (hxc_l_tmp_load_result_n1191 == NULL)
                            {
                              abort();
                            }
                            struct hxc_caxecraft_domain_Character hxc_l_tmp_instance_call_result_n1193 = hxc_caxecraft_domain_GameSession_readCharacter(hxc_l_tmp_load_result_n1191, hxc_l_source_h695ea428ff7b);
                            struct hxc_caxecraft_domain_Character hxc_l_defeatedActor = hxc_l_tmp_instance_call_result_n1193;
                            struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_tmp_load_result_n1194 = hxc_l_dropItem;
                            bool hxc_l_tmp_short_circuit_result_n389 = !hxc_l_tmp_load_result_n1194.hxc_has_value;
                            if (!!hxc_l_tmp_load_result_n1194.hxc_has_value)
                            {
                              hxc_l_tmp_short_circuit_result_n389 = hxc_l_quantity <= 0;
                            }
                            bool hxc_l_tmp_short_circuit_load_result_n1196 = hxc_l_tmp_short_circuit_result_n389;
                            bool hxc_l_tmp_short_circuit_result_n390 = hxc_l_tmp_short_circuit_load_result_n1196;
                            if (!hxc_l_tmp_short_circuit_load_result_n1196)
                            {
                              hxc_l_tmp_short_circuit_result_n390 = hxc_l_defeatedActor.hxc_id <= 0;
                            }
                            if (hxc_l_tmp_short_circuit_result_n390)
                            {
                              hxc_l_quit = true;
                            }
                            else
                            {
                              struct hxc_array_ref *hxc_l_tmp_load_result_n1199 = hxc_l_itemDrops;
                              struct hxc_caxecraft_domain_Character hxc_l_tmp_load_result_n1200 = hxc_l_defeatedActor;
                              struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_tmp_load_result_n1201 = hxc_l_dropItem;
                              if (!hxc_l_tmp_load_result_n1201.hxc_has_value)
                              {
                                abort();
                              }
                              struct hxc_caxecraft_gameplay_ItemDropState hxc_l_tmp_call_result_n1204 = hxc_caxecraft_gameplay_ItemDrop_fromDefeatedCharacter(hxc_l_tmp_load_result_n1200, hxc_l_tmp_load_result_n1201.hxc_value, hxc_l_quantity);
                              hxc_l_tmp_static_call_argument_1_owner_n391 = hxc_l_tmp_call_result_n1204;
                              struct hxc_array_ref *hxc_l_tmp_call_result_n1206 = hxc_caxecraft_gameplay_ItemDrop_withDrop(hxc_l_tmp_load_result_n1199, hxc_l_tmp_static_call_argument_1_owner_n391);
                              if (hxc_array_ref_release(hxc_l_itemDrops) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              hxc_l_itemDrops = hxc_l_tmp_call_result_n1206;
                              hxc_l_enemyDefeatedFrames = 120;
                              hxc_record_aadcc2cb_destroy(&hxc_l_tmp_static_call_argument_1_owner_n391);
                            }
                            hxc_optional_455d283d_destroy(&hxc_l_dropItem);
                            if (hxc_string_release(&hxc_l_drop_hd29b45b6394a) != HXC_STATUS_OK)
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
                      hxc_enum_8b2a26b8_destroy(&hxc_l_event_h635382eab1aa);
                      hxc_array_43e9f8ca_element_destroy(NULL, &hxc_l_tmp_array_element_owner_n381);
                    }
                    if (hxc_array_ref_release(hxc_l_g1_h3ac9f516ae1a) != HXC_STATUS_OK)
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
            struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1207 = hxc_l_session;
            hxc_l_gc_roots[522] = (const void *)hxc_l_tmp_load_result_n1207;
            if (hxc_l_tmp_load_result_n1207 == NULL)
            {
              abort();
            }
            struct hxc_array_ref *hxc_l_tmp_instance_call_result_n1208 = hxc_caxecraft_domain_GameSession_actorControllerStateSnapshots(hxc_l_tmp_load_result_n1207);
            hxc_l_actorPhases = hxc_l_tmp_instance_call_result_n1208;
            struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1209 = hxc_l_session;
            hxc_l_gc_roots[523] = (const void *)hxc_l_tmp_load_result_n1209;
            struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1210 = hxc_l_levelView_h37960af8bef4;
            hxc_l_gc_roots[524] = (const void *)hxc_l_tmp_load_result_n1210;
            struct hxc_array_ref *hxc_l_tmp_call_result_n1212 = hxc_caxecraft_app_EnemyRoster_observeEnemies(hxc_l_tmp_load_result_n1209, hxc_l_tmp_load_result_n1210, hxc_l_actorPhases);
            hxc_l_tickEnemies = hxc_l_tmp_call_result_n1212;
            struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1213 = hxc_l_session;
            hxc_l_gc_roots[525] = (const void *)hxc_l_tmp_load_result_n1213;
            struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1214 = hxc_l_levelView_h37960af8bef4;
            hxc_l_gc_roots[526] = (const void *)hxc_l_tmp_load_result_n1214;
            bool hxc_l_tmp_call_result_n1216 = hxc_caxecraft_app_CaxecraftApp_dialogueActorsAreValid(hxc_l_tmp_load_result_n1213, hxc_l_tmp_load_result_n1214, hxc_l_actorPhases);
            bool hxc_l_tmp_short_circuit_result_n394 = !hxc_l_tmp_call_result_n1216;
            if (!!hxc_l_tmp_call_result_n1216)
            {
              bool hxc_l_tmp_array_reference_equality_result_n395 = hxc_l_tickEnemies == NULL;
              hxc_l_tmp_short_circuit_result_n394 = hxc_l_tmp_array_reference_equality_result_n395;
            }
            if (hxc_l_tmp_short_circuit_result_n394)
            {
              hxc_l_quit = true;
            }
            bool hxc_l_tmp_array_reference_equality_result_n396 = hxc_l_tickEnemies == NULL;
            bool hxc_l_tmp_array_reference_equality_result_result_n1221 = hxc_l_tmp_array_reference_equality_result_n396;
            struct hxc_array_ref *hxc_l_tmp_conditional_managed_result_n397 = { 0 };
            if (hxc_l_tmp_array_reference_equality_result_result_n1221)
            {
              struct hxc_array_ref *hxc_l_tmp_array_create_result_n1222 = NULL;
              if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(struct hxc_caxecraft_app_EnemyObservation), _Alignof(struct hxc_caxecraft_app_EnemyObservation), NULL, hxc_array_d2712f07_element_copy, hxc_array_d2712f07_element_assign, hxc_array_d2712f07_element_destroy }, &hxc_l_tmp_array_create_result_n1222) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_l_tmp_conditional_managed_result_n397 = hxc_l_tmp_array_create_result_n1222;
            }
            else
            {
              hxc_l_tmp_conditional_managed_result_n397 = hxc_l_tickEnemies;
              if (hxc_array_ref_retain(hxc_l_tmp_conditional_managed_result_n397) != HXC_STATUS_OK)
              {
                abort();
              }
            }
            struct hxc_array_ref *hxc_l_tmp_conditional_managed_move_result_n1224 = hxc_l_tmp_conditional_managed_result_n397;
            if (hxc_array_ref_release(hxc_l_enemies) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_enemies = hxc_l_tmp_conditional_managed_move_result_n1224;
            struct hxc_caxecraft_gameplay_SwordCombatState hxc_l_tmp_call_result_n1226 = hxc_caxecraft_gameplay_SwordCombat_step(hxc_l_swordCombat);
            hxc_l_swordCombat = hxc_l_tmp_call_result_n1226;
            bool hxc_l_tmp_load_result_n1227 = hxc_l_swordQueued;
            bool hxc_l_tmp_short_circuit_result_n398 = hxc_l_tmp_load_result_n1227;
            if (hxc_l_tmp_load_result_n1227)
            {
              hxc_l_tmp_short_circuit_result_n398 = !hxc_l_conversation.hxc_has_value;
            }
            if (hxc_l_tmp_short_circuit_result_n398)
            {
              struct hxc_caxecraft_gameplay_SwordCombatState hxc_l_tmp_load_result_n1230 = hxc_l_swordCombat;
              struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_load_result_n1231 = hxc_l_inventory;
              struct hxc_caxecraft_domain_VitalsState hxc_l_tmp_record_field_load_result_n1232 = hxc_l_character.hxc_vitals;
              struct hxc_array_ref *hxc_l_tmp_call_result_n1234 = hxc_caxecraft_app_EnemyRoster_enemyCharacters(hxc_l_enemies);
              hxc_l_tmp_static_call_argument_3_owner_n400 = hxc_l_tmp_call_result_n1234;
              struct hxc_array_ref *hxc_l_tmp_static_call_argument_3_borrow_result_n1235 = hxc_l_tmp_static_call_argument_3_owner_n400;
              double hxc_l_tmp_record_field_load_result_n1236 = hxc_l_character.hxc_body.hxc_x;
              double hxc_l_tmp_record_field_load_result_n1237 = hxc_l_character.hxc_body.hxc_z;
              double hxc_l_tmp_load_result_n1238 = hxc_l_lookX;
              struct hxc_caxecraft_gameplay_SwordStrike hxc_l_tmp_call_result_n1240 = hxc_caxecraft_gameplay_SwordCombat_decideAmong(hxc_l_tmp_load_result_n1230, hxc_l_tmp_load_result_n1231, hxc_l_tmp_record_field_load_result_n1232, hxc_l_tmp_static_call_argument_3_borrow_result_n1235, hxc_l_tmp_record_field_load_result_n1236, hxc_l_tmp_record_field_load_result_n1237, hxc_l_tmp_load_result_n1238, hxc_l_lookZ);
              struct hxc_caxecraft_gameplay_SwordStrike hxc_l_swordStrike = hxc_l_tmp_call_result_n1240;
              switch (hxc_l_swordStrike.hxc_tag) {
                case hxc_caxecraft_gameplay_SwordStrike_Struck:
                  {
                    if (hxc_l_swordStrike.hxc_tag != hxc_caxecraft_gameplay_SwordStrike_Struck)
                    {
                      abort();
                    }
                    int32_t hxc_l_tmp_enum_payload_project_n1243 = hxc_l_swordStrike.hxc_payload.hxc_Struck.hxc_targetIndex;
                    int32_t hxc_l_targetIndex = hxc_l_tmp_enum_payload_project_n1243;
                    struct hxc_array_ref *hxc_l_tmp_load_result_n1244 = hxc_l_enemies;
                    struct hxc_caxecraft_app_EnemyObservation hxc_l_tmp_array_get_result_n1246;
                    if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n1244, (size_t)hxc_l_targetIndex, &hxc_l_tmp_array_get_result_n1246) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_l_tmp_array_element_owner_n403 = hxc_l_tmp_array_get_result_n1246;
                    int32_t hxc_l_struckEnemyId = hxc_l_tmp_array_element_owner_n403.hxc_entityId;
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1249 = hxc_l_session;
                    hxc_l_gc_roots[533] = (const void *)hxc_l_tmp_load_result_n1249;
                    if (hxc_l_tmp_load_result_n1249 == NULL)
                    {
                      abort();
                    }
                    bool hxc_l_tmp_instance_call_result_n1251 = hxc_caxecraft_domain_GameSession_characterAcceptsMeleeDamage(hxc_l_tmp_load_result_n1249, hxc_l_struckEnemyId);
                    if (hxc_l_tmp_instance_call_result_n1251)
                    {
                      struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_tmp_call_result_n1253 = hxc_caxecraft_gameplay_Inventory_selectedItem(hxc_l_inventory);
                      hxc_l_swordItem = hxc_l_tmp_call_result_n1253;
                      struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_tmp_load_result_n1254 = hxc_l_swordItem;
                      struct hxc_optional_caxecraft_domain_CharacterDamageResult hxc_l_tmp_conditional_result_n406 = (struct hxc_optional_caxecraft_domain_CharacterDamageResult){ .hxc_has_value = false };
                      if (!hxc_l_tmp_load_result_n1254.hxc_has_value)
                      {
                        hxc_l_tmp_conditional_result_n406 = (struct hxc_optional_caxecraft_domain_CharacterDamageResult){ .hxc_has_value = false };
                      }
                      else
                      {
                        struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1255 = hxc_l_session;
                        hxc_l_gc_roots[534] = (const void *)hxc_l_tmp_load_result_n1255;
                        if (hxc_l_tmp_load_result_n1255 == NULL)
                        {
                          abort();
                        }
                        int32_t hxc_l_tmp_load_result_n1256 = hxc_l_struckEnemyId;
                        struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_tmp_load_result_n1257 = hxc_l_swordItem;
                        if (!hxc_l_tmp_load_result_n1257.hxc_has_value)
                        {
                          abort();
                        }
                        hxc_string hxc_l_tmp_enum_payload_0_owner_n407 = hxc_l_tmp_load_result_n1257.hxc_value.hxc_id;
                        if (hxc_string_retain(hxc_l_tmp_enum_payload_0_owner_n407) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        hxc_l_tmp_instance_call_argument_0_owner_n408 = (struct hxc_caxecraft_domain_CharacterDamageCommand){ .hxc_amount = 1, .hxc_cause = (struct hxc_caxecraft_domain_CharacterDamageCause){ .hxc_tag = hxc_caxecraft_domain_CharacterDamageCause_LocalPlayerItem, .hxc_payload.hxc_LocalPlayerItem.hxc_itemType = hxc_l_tmp_enum_payload_0_owner_n407 }, .hxc_target = hxc_l_tmp_load_result_n1256 };
                        struct hxc_caxecraft_domain_CharacterDamageResult hxc_l_tmp_instance_call_result_n1264 = hxc_caxecraft_domain_GameSession_damageCharacter(hxc_l_tmp_load_result_n1255, hxc_l_tmp_instance_call_argument_0_owner_n408);
                        hxc_l_tmp_conditional_result_n406 = (struct hxc_optional_caxecraft_domain_CharacterDamageResult){ .hxc_has_value = true, .hxc_value = hxc_l_tmp_instance_call_result_n1264 };
                        hxc_record_d86f2bdc_destroy(&hxc_l_tmp_instance_call_argument_0_owner_n408);
                      }
                      struct hxc_optional_caxecraft_domain_CharacterDamageResult hxc_l_damage = hxc_l_tmp_conditional_result_n406;
                      struct hxc_optional_caxecraft_domain_CharacterDamageResult hxc_l_tmp_load_result_n1267 = hxc_l_damage;
                      bool hxc_l_tmp_short_circuit_result_n409 = !hxc_l_tmp_load_result_n1267.hxc_has_value;
                      if (!!hxc_l_tmp_load_result_n1267.hxc_has_value)
                      {
                        struct hxc_optional_caxecraft_domain_CharacterDamageResult hxc_l_tmp_load_result_n1268 = hxc_l_damage;
                        if (!hxc_l_tmp_load_result_n1268.hxc_has_value)
                        {
                          abort();
                        }
                        hxc_l_tmp_short_circuit_result_n409 = !hxc_l_tmp_load_result_n1268.hxc_value.hxc_resolved;
                      }
                      if (hxc_l_tmp_short_circuit_result_n409)
                      {
                        hxc_l_quit = true;
                      }
                      else
                      {
                        struct hxc_optional_caxecraft_domain_CharacterDamageResult hxc_l_tmp_load_result_n1272 = hxc_l_damage;
                        if (!hxc_l_tmp_load_result_n1272.hxc_has_value)
                        {
                          abort();
                        }
                        if (hxc_l_tmp_load_result_n1272.hxc_value.hxc_damageApplied > 0)
                        {
                          hxc_l_strikeHitFrames = 16;
                        }
                      }
                      hxc_optional_455d283d_destroy(&hxc_l_swordItem);
                    }
                    hxc_array_d2712f07_element_destroy(NULL, &hxc_l_tmp_array_element_owner_n403);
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
              int32_t hxc_l_tmp_call_result_n1276 = hxc_caxecraft_gameplay_SwordCombat_strikeDecision(hxc_l_swordStrike);
              struct hxc_caxecraft_gameplay_SwordCombatState hxc_l_tmp_call_result_n1278 = hxc_caxecraft_gameplay_SwordCombat_after(hxc_l_tmp_call_result_n1276, hxc_l_swordCombat);
              hxc_l_swordCombat = hxc_l_tmp_call_result_n1278;
              hxc_l_swordQueued = false;
              if (hxc_array_ref_release(hxc_l_tmp_static_call_argument_3_owner_n400) != HXC_STATUS_OK)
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
          hxc_optional_594996a9_destroy(&hxc_l_flow);
          if (hxc_array_ref_release(hxc_l_g1_h8799bdbf8c4a) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_record_7f5c62bf_destroy(&hxc_l_gameTick);
          hxc_record_07303bf4_destroy(&hxc_l_tmp_instance_call_argument_0_owner_n331);
        }
        struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1280 = hxc_l_session;
        hxc_l_gc_roots[474] = (const void *)hxc_l_tmp_load_result_n1280;
        if (hxc_l_tmp_load_result_n1280 == NULL)
        {
          abort();
        }
        struct hxc_caxecraft_domain_CharacterBody hxc_l_tmp_record_field_load_result_n1282 = hxc_l_character.hxc_body;
        double hxc_l_tmp_load_result_n1283 = hxc_l_lookX;
        double hxc_l_tmp_load_result_n1284 = hxc_l_lookY;
        struct hxc_caxecraft_domain_PlayerCameraView hxc_l_tmp_instance_call_result_n1286 = hxc_caxecraft_domain_GameSession_playerCamera(hxc_l_tmp_load_result_n1280, hxc_caxecraft_domain_PlayerCameraMode_FirstPerson, hxc_l_tmp_record_field_load_result_n1282, hxc_l_tmp_load_result_n1283, hxc_l_tmp_load_result_n1284, hxc_l_lookZ);
        struct hxc_caxecraft_domain_PlayerCameraView hxc_l_interactionView = hxc_l_tmp_instance_call_result_n1286;
        hxc_l_gc_roots[475] = (const void *)hxc_l_session;
        size_t hxc_l_tmp_length_n1289;
        const uint8_t *hxc_l_tmp_instance_call_result_n1288 = hxc_caxecraft_domain_GameSession_worldView(hxc_l_session, &hxc_l_tmp_length_n1289);
        double hxc_l_tmp_record_field_load_result_n1290 = hxc_l_interactionView.hxc_interactionOriginX;
        double hxc_l_tmp_record_field_load_result_n1291 = hxc_l_interactionView.hxc_interactionOriginY;
        double hxc_l_tmp_record_field_load_result_n1292 = hxc_l_interactionView.hxc_interactionOriginZ;
        double hxc_l_tmp_record_field_load_result_n1293 = hxc_l_interactionView.hxc_interactionDirectionX;
        double hxc_l_tmp_record_field_load_result_n1294 = hxc_l_interactionView.hxc_interactionDirectionY;
        struct hxc_caxecraft_domain_RaycastHit hxc_l_tmp_call_result_n1296 = hxc_caxecraft_domain_VoxelRaycast_trace(hxc_l_tmp_instance_call_result_n1288, hxc_l_tmp_length_n1289, hxc_l_tmp_record_field_load_result_n1290, hxc_l_tmp_record_field_load_result_n1291, hxc_l_tmp_record_field_load_result_n1292, hxc_l_tmp_record_field_load_result_n1293, hxc_l_tmp_record_field_load_result_n1294, hxc_l_interactionView.hxc_interactionDirectionZ, 7.0);
        struct hxc_caxecraft_domain_RaycastHit hxc_l_hit = hxc_l_tmp_call_result_n1296;
        bool hxc_l_tmp_call_result_n1298 = hxc_caxecraft_app_AppScreen_capturesPointer(hxc_l_screen);
        bool hxc_l_tmp_short_circuit_result_n412 = hxc_l_tmp_call_result_n1298;
        if (hxc_l_tmp_call_result_n1298)
        {
          hxc_l_tmp_short_circuit_result_n412 = !hxc_l_conversation.hxc_has_value;
        }
        bool hxc_l_tmp_short_circuit_load_result_n1300 = hxc_l_tmp_short_circuit_result_n412;
        bool hxc_l_tmp_short_circuit_result_n413 = hxc_l_tmp_short_circuit_load_result_n1300;
        if (hxc_l_tmp_short_circuit_load_result_n1300)
        {
          hxc_l_tmp_short_circuit_result_n413 = !hxc_l_conversationOwnedInput;
        }
        bool hxc_l_tmp_short_circuit_load_result_n1302 = hxc_l_tmp_short_circuit_result_n413;
        bool hxc_l_tmp_short_circuit_result_n414 = hxc_l_tmp_short_circuit_load_result_n1302;
        if (hxc_l_tmp_short_circuit_load_result_n1302)
        {
          hxc_l_tmp_short_circuit_result_n414 = !hxc_l_recapturedThisFrame;
        }
        bool hxc_l_tmp_short_circuit_load_result_n1304 = hxc_l_tmp_short_circuit_result_n414;
        bool hxc_l_tmp_short_circuit_result_n415 = hxc_l_tmp_short_circuit_load_result_n1304;
        if (hxc_l_tmp_short_circuit_load_result_n1304)
        {
          hxc_l_tmp_short_circuit_result_n415 = hxc_l_primaryPressed;
        }
        if (hxc_l_tmp_short_circuit_result_n415)
        {
          if (hxc_l_character.hxc_vitals.hxc_health > 0)
          {
            if (hxc_l_selectedMode == 1)
            {
              enum hxc_caxecraft_gameplay_ItemUse hxc_l_tmp_call_result_n1310 = hxc_caxecraft_gameplay_Inventory_selectedUse(hxc_l_inventory);
              bool hxc_l_tmp_short_circuit_result_n416 = hxc_l_tmp_call_result_n1310 != hxc_caxecraft_gameplay_ItemUse_MeleeSword;
              if (hxc_l_tmp_call_result_n1310 != hxc_caxecraft_gameplay_ItemUse_MeleeSword)
              {
                hxc_l_tmp_short_circuit_result_n416 = hxc_l_hit.hxc_hit;
              }
              bool hxc_l_tmp_short_circuit_load_result_n1313 = hxc_l_tmp_short_circuit_result_n416;
              bool hxc_l_tmp_short_circuit_result_n417 = hxc_l_tmp_short_circuit_load_result_n1313;
              if (hxc_l_tmp_short_circuit_load_result_n1313)
              {
                struct hxc_caxecraft_domain_AquaticState hxc_l_tmp_record_field_load_result_n1314 = hxc_l_character.hxc_aquatic;
                bool hxc_l_tmp_call_result_n1316 = hxc_caxecraft_domain_Aquatics_canMine(hxc_l_tmp_record_field_load_result_n1314, hxc_l_character.hxc_aquaticProfile);
                hxc_l_tmp_short_circuit_result_n417 = hxc_l_tmp_call_result_n1316;
              }
              if (hxc_l_tmp_short_circuit_result_n417)
              {
                int32_t hxc_l_tmp_record_field_load_result_n1318 = hxc_l_hit.hxc_cellX;
                int32_t hxc_l_tmp_record_field_load_result_n1319 = hxc_l_hit.hxc_cellY;
                struct hxc_caxecraft_scenario_VoxelPoint hxc_l_tmp_call_result_n1321 = hxc_caxecraft_domain_World_coord(hxc_l_tmp_record_field_load_result_n1318, hxc_l_tmp_record_field_load_result_n1319, hxc_l_hit.hxc_cellZ);
                struct hxc_caxecraft_scenario_VoxelPoint hxc_l_minedCoordinate = hxc_l_tmp_call_result_n1321;
                struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n1322 = hxc_l_contentRegistry;
                hxc_l_gc_roots[535] = (const void *)hxc_l_tmp_load_result_n1322;
                if (hxc_l_tmp_load_result_n1322 == NULL)
                {
                  abort();
                }
                struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1323 = hxc_l_session;
                hxc_l_gc_roots[536] = (const void *)hxc_l_tmp_load_result_n1323;
                if (hxc_l_tmp_load_result_n1323 == NULL)
                {
                  abort();
                }
                size_t hxc_l_tmp_length_n1325;
                const uint8_t *hxc_l_tmp_instance_call_result_n1324 = hxc_caxecraft_domain_GameSession_worldView(hxc_l_tmp_load_result_n1323, &hxc_l_tmp_length_n1325);
                enum hxc_caxecraft_domain_BlockKind hxc_l_tmp_call_result_n1327 = hxc_caxecraft_domain_WorldRead_query(hxc_l_tmp_instance_call_result_n1324, hxc_l_tmp_length_n1325, hxc_l_minedCoordinate);
                struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_tmp_instance_call_result_n1328 = hxc_caxecraft_content_RuntimeContentRegistry_itemDroppedByBlock(hxc_l_tmp_load_result_n1322, hxc_l_tmp_call_result_n1327);
                hxc_l_minedItem = hxc_l_tmp_instance_call_result_n1328;
                struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1329 = hxc_l_session;
                hxc_l_gc_roots[537] = (const void *)hxc_l_tmp_load_result_n1329;
                struct hxc_caxecraft_scenario_VoxelPoint hxc_l_tmp_load_result_n1330 = hxc_l_minedCoordinate;
                struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_load_result_n1331 = hxc_l_inventory;
                struct hxc_caxecraft_gameplay_MiningResult hxc_l_tmp_instance_call_result_n1333 = hxc_caxecraft_domain_GameSession_mineTerrain(hxc_l_tmp_load_result_n1329, hxc_l_tmp_load_result_n1330, hxc_l_tmp_load_result_n1331, hxc_l_minedItem);
                hxc_l_mining = hxc_l_tmp_instance_call_result_n1333;
                struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owner_n421 = hxc_l_mining.hxc_inventory;
                if (hxc_record_87f21908_retain(&hxc_l_tmp_record_assignment_replacement_owner_n421) != HXC_STATUS_OK)
                {
                  abort();
                }
                struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owned_load_result_n1335 = hxc_l_tmp_record_assignment_replacement_owner_n421;
                hxc_record_87f21908_destroy(&hxc_l_inventory);
                hxc_l_inventory = hxc_l_tmp_record_assignment_replacement_owned_load_result_n1335;
                if (hxc_l_mining.hxc_outcome == 2)
                {
                  if (hxc_l_self == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_app_TerrainRenderer *hxc_l_tmp_owned_class_field_address_n1337 = &(*hxc_l_self).hxc_terrainRenderer;
                  struct hxc_caxecraft_app_TerrainChunkCache *hxc_l_tmp_owned_class_field_address_n1338 = &(*hxc_l_tmp_owned_class_field_address_n1337).hxc_cache;
                  hxc_caxecraft_app_TerrainChunkCache_invalidate(hxc_l_tmp_owned_class_field_address_n1338, hxc_l_minedCoordinate);
                }
                if (hxc_l_mining.hxc_outcome == 1)
                {
                  hxc_l_inventoryFullReason = 2;
                  hxc_l_inventoryFullFrames = 90;
                }
                if (hxc_l_mining.hxc_outcome == 3)
                {
                  hxc_l_quit = true;
                }
                hxc_record_7e1579c7_destroy(&hxc_l_mining);
                hxc_optional_455d283d_destroy(&hxc_l_minedItem);
              }
            }
            else
            {
              if (hxc_l_hit.hxc_hit)
              {
                int32_t hxc_l_tmp_record_field_load_result_n1343 = hxc_l_hit.hxc_cellX;
                int32_t hxc_l_tmp_record_field_load_result_n1344 = hxc_l_hit.hxc_cellY;
                struct hxc_caxecraft_scenario_VoxelPoint hxc_l_tmp_call_result_n1346 = hxc_caxecraft_domain_World_coord(hxc_l_tmp_record_field_load_result_n1343, hxc_l_tmp_record_field_load_result_n1344, hxc_l_hit.hxc_cellZ);
                struct hxc_caxecraft_scenario_VoxelPoint hxc_l_removedCoordinate = hxc_l_tmp_call_result_n1346;
                struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1347 = hxc_l_session;
                hxc_l_gc_roots[538] = (const void *)hxc_l_tmp_load_result_n1347;
                if (hxc_l_tmp_load_result_n1347 == NULL)
                {
                  abort();
                }
                bool hxc_l_tmp_instance_call_result_n1349 = hxc_caxecraft_domain_GameSession_removeTerrain(hxc_l_tmp_load_result_n1347, hxc_l_removedCoordinate);
                bool hxc_l_removed = hxc_l_tmp_instance_call_result_n1349;
                if (hxc_l_removed)
                {
                  if (hxc_l_self == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_app_TerrainRenderer *hxc_l_tmp_owned_class_field_address_n1351 = &(*hxc_l_self).hxc_terrainRenderer;
                  struct hxc_caxecraft_app_TerrainChunkCache *hxc_l_tmp_owned_class_field_address_n1352 = &(*hxc_l_tmp_owned_class_field_address_n1351).hxc_cache;
                  hxc_caxecraft_app_TerrainChunkCache_invalidate(hxc_l_tmp_owned_class_field_address_n1352, hxc_l_removedCoordinate);
                }
              }
            }
          }
        }
        bool hxc_l_tmp_call_result_n1355 = hxc_caxecraft_app_AppScreen_capturesPointer(hxc_l_screen);
        bool hxc_l_tmp_short_circuit_result_n424 = hxc_l_tmp_call_result_n1355;
        if (hxc_l_tmp_call_result_n1355)
        {
          hxc_l_tmp_short_circuit_result_n424 = !hxc_l_conversation.hxc_has_value;
        }
        bool hxc_l_tmp_short_circuit_load_result_n1357 = hxc_l_tmp_short_circuit_result_n424;
        bool hxc_l_tmp_short_circuit_result_n425 = hxc_l_tmp_short_circuit_load_result_n1357;
        if (hxc_l_tmp_short_circuit_load_result_n1357)
        {
          hxc_l_tmp_short_circuit_result_n425 = !hxc_l_conversationOwnedInput;
        }
        bool hxc_l_tmp_short_circuit_load_result_n1359 = hxc_l_tmp_short_circuit_result_n425;
        bool hxc_l_tmp_short_circuit_result_n426 = hxc_l_tmp_short_circuit_load_result_n1359;
        if (hxc_l_tmp_short_circuit_load_result_n1359)
        {
          hxc_l_tmp_short_circuit_result_n426 = hxc_l_secondaryPressed;
        }
        if (hxc_l_tmp_short_circuit_result_n426)
        {
          if (hxc_l_character.hxc_vitals.hxc_health > 0)
          {
            struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_tmp_call_result_n1364 = hxc_caxecraft_gameplay_Inventory_selectedItem(hxc_l_inventory);
            hxc_l_selectedItem = hxc_l_tmp_call_result_n1364;
            struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_tmp_load_result_n1365 = hxc_l_selectedItem;
            hxc_string hxc_l_tmp_conditional_managed_result_n429 = { 0 };
            if (!hxc_l_tmp_load_result_n1365.hxc_has_value)
            {
              hxc_l_tmp_conditional_managed_result_n429 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
              if (hxc_string_retain(hxc_l_tmp_conditional_managed_result_n429) != HXC_STATUS_OK)
              {
                abort();
              }
            }
            else
            {
              struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_tmp_load_result_n1366 = hxc_l_selectedItem;
              if (!hxc_l_tmp_load_result_n1366.hxc_has_value)
              {
                abort();
              }
              hxc_l_tmp_conditional_managed_result_n429 = hxc_l_tmp_load_result_n1366.hxc_value.hxc_id;
              if (hxc_string_retain(hxc_l_tmp_conditional_managed_result_n429) != HXC_STATUS_OK)
              {
                abort();
              }
            }
            hxc_string hxc_l_tmp_conditional_managed_move_result_n1369 = hxc_l_tmp_conditional_managed_result_n429;
            hxc_l_selectedItemType = hxc_l_tmp_conditional_managed_move_result_n1369;
            struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1370 = hxc_l_session;
            hxc_l_gc_roots[539] = (const void *)hxc_l_tmp_load_result_n1370;
            if (hxc_l_tmp_load_result_n1370 == NULL)
            {
              abort();
            }
            struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_load_result_n1371 = hxc_l_inventory;
            struct hxc_caxecraft_domain_LocalRecoveryResult hxc_l_tmp_instance_call_result_n1373 = hxc_caxecraft_domain_GameSession_useSelectedRecovery(hxc_l_tmp_load_result_n1370, hxc_l_tmp_load_result_n1371, hxc_l_selectedItemType);
            hxc_l_recovery = hxc_l_tmp_instance_call_result_n1373;
            hxc_l_character = hxc_l_recovery.hxc_character;
            if (!hxc_l_recovery.hxc_resolved)
            {
              hxc_l_quit = true;
            }
            else
            {
              if (hxc_l_recovery.hxc_decision != 0)
              {
                hxc_l_recoveryFeedback = hxc_l_recovery.hxc_decision;
                hxc_l_recoveryFeedbackFrames = 90;
                struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owner_n431 = hxc_l_recovery.hxc_inventory;
                if (hxc_record_87f21908_retain(&hxc_l_tmp_record_assignment_replacement_owner_n431) != HXC_STATUS_OK)
                {
                  abort();
                }
                struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owned_load_result_n1379 = hxc_l_tmp_record_assignment_replacement_owner_n431;
                hxc_record_87f21908_destroy(&hxc_l_inventory);
                hxc_l_inventory = hxc_l_tmp_record_assignment_replacement_owned_load_result_n1379;
              }
              else
              {
                if (hxc_l_hit.hxc_hit)
                {
                  int32_t hxc_l_tmp_record_field_load_result_n1381 = hxc_l_hit.hxc_previousX;
                  int32_t hxc_l_tmp_record_field_load_result_n1382 = hxc_l_hit.hxc_previousY;
                  struct hxc_caxecraft_scenario_VoxelPoint hxc_l_tmp_call_result_n1384 = hxc_caxecraft_domain_World_coord(hxc_l_tmp_record_field_load_result_n1381, hxc_l_tmp_record_field_load_result_n1382, hxc_l_hit.hxc_previousZ);
                  struct hxc_caxecraft_scenario_VoxelPoint hxc_l_placement = hxc_l_tmp_call_result_n1384;
                  enum hxc_caxecraft_domain_BlockKind hxc_l_tmp_call_result_n1386 = hxc_caxecraft_gameplay_Inventory_selectedBlock(hxc_l_inventory);
                  enum hxc_caxecraft_domain_BlockKind hxc_l_selectedBlock = hxc_l_tmp_call_result_n1386;
                  struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_load_result_n1387 = hxc_l_inventory;
                  int32_t hxc_l_tmp_call_result_n1389 = hxc_caxecraft_gameplay_Inventory_countAt(hxc_l_tmp_load_result_n1387, hxc_l_inventory.hxc_selected);
                  bool hxc_l_hasItem = hxc_l_tmp_call_result_n1389 > 0;
                  int32_t hxc_l_tmp_load_result_n1390 = hxc_l_selectedMode;
                  hxc_string hxc_l_tmp_conditional_managed_result_n436 = { 0 };
                  if (hxc_l_tmp_load_result_n1390 == 1)
                  {
                    hxc_l_tmp_conditional_managed_result_n436 = hxc_l_selectedItemType;
                    if (hxc_string_retain(hxc_l_tmp_conditional_managed_result_n436) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                  }
                  else
                  {
                    hxc_l_tmp_conditional_managed_result_n436 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                    if (hxc_string_retain(hxc_l_tmp_conditional_managed_result_n436) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                  }
                  hxc_string hxc_l_tmp_conditional_managed_move_result_n1392 = hxc_l_tmp_conditional_managed_result_n436;
                  hxc_l_placementItemType = hxc_l_tmp_conditional_managed_move_result_n1392;
                  bool hxc_l_tmp_load_result_n1393 = hxc_l_hasItem;
                  bool hxc_l_tmp_short_circuit_result_n437 = !hxc_l_tmp_load_result_n1393;
                  if (!!hxc_l_tmp_load_result_n1393)
                  {
                    bool hxc_l_tmp_call_result_n1395 = hxc_caxecraft_domain_World_isPlaceable(hxc_l_selectedBlock);
                    hxc_l_tmp_short_circuit_result_n437 = !hxc_l_tmp_call_result_n1395;
                  }
                  bool hxc_l_tmp_short_circuit_load_result_n1396 = hxc_l_tmp_short_circuit_result_n437;
                  bool hxc_l_tmp_short_circuit_result_n438 = hxc_l_tmp_short_circuit_load_result_n1396;
                  if (!hxc_l_tmp_short_circuit_load_result_n1396)
                  {
                    struct hxc_caxecraft_domain_CharacterBody hxc_l_tmp_record_field_load_result_n1397 = hxc_l_character.hxc_body;
                    bool hxc_l_tmp_call_result_n1399 = hxc_caxecraft_domain_CharacterPhysics_canPlaceAt(hxc_l_tmp_record_field_load_result_n1397, hxc_l_placement);
                    hxc_l_tmp_short_circuit_result_n438 = !hxc_l_tmp_call_result_n1399;
                  }
                  bool hxc_l_tmp_short_circuit_load_result_n1400 = hxc_l_tmp_short_circuit_result_n438;
                  bool hxc_l_tmp_short_circuit_result_n439 = hxc_l_tmp_short_circuit_load_result_n1400;
                  if (!hxc_l_tmp_short_circuit_load_result_n1400)
                  {
                    int32_t hxc_l_tmp_load_result_n1401 = hxc_l_selectedMode;
                    bool hxc_l_tmp_short_circuit_result_n440 = hxc_l_tmp_load_result_n1401 == 1;
                    if (hxc_l_tmp_load_result_n1401 == 1)
                    {
                      bool hxc_l_tmp_string_null_equality_result_n441 = hxc_l_placementItemType.data == NULL;
                      hxc_l_tmp_short_circuit_result_n440 = hxc_l_tmp_string_null_equality_result_n441;
                    }
                    hxc_l_tmp_short_circuit_result_n439 = hxc_l_tmp_short_circuit_result_n440;
                  }
                  bool hxc_l_tmp_short_circuit_load_result_n1405 = hxc_l_tmp_short_circuit_result_n439;
                  bool hxc_l_tmp_short_circuit_result_n442 = hxc_l_tmp_short_circuit_load_result_n1405;
                  if (!hxc_l_tmp_short_circuit_load_result_n1405)
                  {
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1406 = hxc_l_session;
                    hxc_l_gc_roots[540] = (const void *)hxc_l_tmp_load_result_n1406;
                    if (hxc_l_tmp_load_result_n1406 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_scenario_VoxelPoint hxc_l_tmp_load_result_n1407 = hxc_l_placement;
                    enum hxc_caxecraft_domain_BlockKind hxc_l_tmp_load_result_n1408 = hxc_l_selectedBlock;
                    bool hxc_l_tmp_instance_call_result_n1410 = hxc_caxecraft_domain_GameSession_placeTerrain(hxc_l_tmp_load_result_n1406, hxc_l_tmp_load_result_n1407, hxc_l_tmp_load_result_n1408, hxc_l_placementItemType);
                    hxc_l_tmp_short_circuit_result_n442 = !hxc_l_tmp_instance_call_result_n1410;
                  }
                  if (hxc_l_tmp_short_circuit_result_n442)
                  {
                    hxc_l_placementBlockedFrames = 60;
                  }
                  else
                  {
                    if (hxc_l_self == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_app_TerrainRenderer *hxc_l_tmp_owned_class_field_address_n1412 = &(*hxc_l_self).hxc_terrainRenderer;
                    struct hxc_caxecraft_app_TerrainChunkCache *hxc_l_tmp_owned_class_field_address_n1413 = &(*hxc_l_tmp_owned_class_field_address_n1412).hxc_cache;
                    hxc_caxecraft_app_TerrainChunkCache_invalidate(hxc_l_tmp_owned_class_field_address_n1413, hxc_l_placement);
                    if (hxc_l_selectedMode == 1)
                    {
                      struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_call_result_n1417 = hxc_caxecraft_gameplay_Inventory_consumeSelected(hxc_l_inventory);
                      hxc_record_87f21908_destroy(&hxc_l_inventory);
                      hxc_l_inventory = hxc_l_tmp_call_result_n1417;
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
        bool hxc_l_tmp_call_result_n1421 = hxc_caxecraft_app_AppScreen_pausesSimulation(hxc_l_screen);
        if (!hxc_l_tmp_call_result_n1421)
        {
          struct hxc_array_ref *hxc_l_tmp_load_result_n1422 = hxc_l_itemDrops;
          double hxc_l_tmp_record_field_load_result_n1423 = hxc_l_character.hxc_body.hxc_x;
          double hxc_l_tmp_record_field_load_result_n1424 = hxc_l_character.hxc_body.hxc_y;
          bool hxc_l_tmp_call_result_n1426 = hxc_caxecraft_gameplay_ItemDrop_anyInRange(hxc_l_tmp_load_result_n1422, hxc_l_tmp_record_field_load_result_n1423, hxc_l_tmp_record_field_load_result_n1424, hxc_l_character.hxc_body.hxc_z);
          if (hxc_l_tmp_call_result_n1426)
          {
            struct hxc_array_ref *hxc_l_tmp_load_result_n1427 = hxc_l_itemDrops;
            struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_load_result_n1428 = hxc_l_inventory;
            double hxc_l_tmp_record_field_load_result_n1429 = hxc_l_character.hxc_body.hxc_x;
            double hxc_l_tmp_record_field_load_result_n1430 = hxc_l_character.hxc_body.hxc_y;
            struct hxc_caxecraft_gameplay_DropCollection hxc_l_tmp_call_result_n1432 = hxc_caxecraft_gameplay_ItemDrop_collectInRange(hxc_l_tmp_load_result_n1427, hxc_l_tmp_load_result_n1428, hxc_l_tmp_record_field_load_result_n1429, hxc_l_tmp_record_field_load_result_n1430, hxc_l_character.hxc_body.hxc_z);
            hxc_l_collection = hxc_l_tmp_call_result_n1432;
            struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owner_n444 = hxc_l_collection.hxc_inventory;
            if (hxc_record_87f21908_retain(&hxc_l_tmp_record_assignment_replacement_owner_n444) != HXC_STATUS_OK)
            {
              abort();
            }
            struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owned_load_result_n1434 = hxc_l_tmp_record_assignment_replacement_owner_n444;
            hxc_record_87f21908_destroy(&hxc_l_inventory);
            hxc_l_inventory = hxc_l_tmp_record_assignment_replacement_owned_load_result_n1434;
            struct hxc_array_ref *hxc_l_tmp_array_local_assignment_replacement_owner_n445 = hxc_l_collection.hxc_remaining;
            if (hxc_array_ref_retain(hxc_l_tmp_array_local_assignment_replacement_owner_n445) != HXC_STATUS_OK)
            {
              abort();
            }
            struct hxc_array_ref *hxc_l_tmp_array_local_assignment_replacement_owned_load_result_n1436 = hxc_l_tmp_array_local_assignment_replacement_owner_n445;
            if (hxc_array_ref_release(hxc_l_itemDrops) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_itemDrops = hxc_l_tmp_array_local_assignment_replacement_owned_load_result_n1436;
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
        struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1456 = hxc_l_session;
        hxc_l_gc_roots[541] = (const void *)hxc_l_tmp_load_result_n1456;
        if (hxc_l_tmp_load_result_n1456 == NULL)
        {
          abort();
        }
        struct hxc_caxecraft_domain_GameView hxc_l_tmp_instance_call_result_n1457 = hxc_caxecraft_domain_GameSession_view(hxc_l_tmp_load_result_n1456);
        hxc_l_committedView = hxc_l_tmp_instance_call_result_n1457;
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
        struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1461 = hxc_l_session;
        hxc_l_gc_roots[542] = (const void *)hxc_l_tmp_load_result_n1461;
        hxc_l_gc_roots[543] = (const void *)hxc_l_levelView_h37960af8bef4;
        struct hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget hxc_l_tmp_call_result_n1463 = hxc_caxecraft_app_CaxecraftApp_nearestAvailableInteraction(hxc_l_tmp_load_result_n1461, hxc_l_levelView_h37960af8bef4);
        hxc_l_tmp_static_call_argument_0_owner_n448 = hxc_l_tmp_call_result_n1463;
        enum hxc_caxecraft_app_InteractionPrompt hxc_l_tmp_call_result_n1465 = hxc_caxecraft_app_CaxecraftApp_promptForAvailableInteraction(hxc_l_tmp_static_call_argument_0_owner_n448);
        hxc_l_availableInteractionPrompt = hxc_l_tmp_call_result_n1465;
        struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1466 = hxc_l_session;
        hxc_l_gc_roots[544] = (const void *)hxc_l_tmp_load_result_n1466;
        if (hxc_l_tmp_load_result_n1466 == NULL)
        {
          abort();
        }
        struct hxc_array_ref *hxc_l_tmp_instance_call_result_n1467 = hxc_caxecraft_domain_GameSession_actorControllerStateSnapshots(hxc_l_tmp_load_result_n1466);
        hxc_l_presentationActorPhases = hxc_l_tmp_instance_call_result_n1467;
        struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1468 = hxc_l_session;
        hxc_l_gc_roots[545] = (const void *)hxc_l_tmp_load_result_n1468;
        struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1469 = hxc_l_levelView_h37960af8bef4;
        hxc_l_gc_roots[546] = (const void *)hxc_l_tmp_load_result_n1469;
        struct hxc_array_ref *hxc_l_tmp_call_result_n1471 = hxc_caxecraft_app_EnemyRoster_observeEnemies(hxc_l_tmp_load_result_n1468, hxc_l_tmp_load_result_n1469, hxc_l_presentationActorPhases);
        hxc_l_presentationEnemies = hxc_l_tmp_call_result_n1471;
        struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1472 = hxc_l_session;
        hxc_l_gc_roots[547] = (const void *)hxc_l_tmp_load_result_n1472;
        struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1473 = hxc_l_levelView_h37960af8bef4;
        hxc_l_gc_roots[548] = (const void *)hxc_l_tmp_load_result_n1473;
        bool hxc_l_tmp_call_result_n1475 = hxc_caxecraft_app_CaxecraftApp_dialogueActorsAreValid(hxc_l_tmp_load_result_n1472, hxc_l_tmp_load_result_n1473, hxc_l_presentationActorPhases);
        bool hxc_l_tmp_short_circuit_result_n451 = !hxc_l_tmp_call_result_n1475;
        if (!!hxc_l_tmp_call_result_n1475)
        {
          bool hxc_l_tmp_array_reference_equality_result_n452 = hxc_l_presentationEnemies == NULL;
          hxc_l_tmp_short_circuit_result_n451 = hxc_l_tmp_array_reference_equality_result_n452;
        }
        if (hxc_l_tmp_short_circuit_result_n451)
        {
          hxc_l_quit = true;
        }
        bool hxc_l_tmp_array_reference_equality_result_n453 = hxc_l_presentationEnemies == NULL;
        bool hxc_l_tmp_array_reference_equality_result_result_n1480 = hxc_l_tmp_array_reference_equality_result_n453;
        struct hxc_array_ref *hxc_l_tmp_conditional_managed_result_n454 = { 0 };
        if (hxc_l_tmp_array_reference_equality_result_result_n1480)
        {
          struct hxc_array_ref *hxc_l_tmp_array_create_result_n1481 = NULL;
          if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(struct hxc_caxecraft_app_EnemyObservation), _Alignof(struct hxc_caxecraft_app_EnemyObservation), NULL, hxc_array_d2712f07_element_copy, hxc_array_d2712f07_element_assign, hxc_array_d2712f07_element_destroy }, &hxc_l_tmp_array_create_result_n1481) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_l_tmp_conditional_managed_result_n454 = hxc_l_tmp_array_create_result_n1481;
        }
        else
        {
          hxc_l_tmp_conditional_managed_result_n454 = hxc_l_presentationEnemies;
          if (hxc_array_ref_retain(hxc_l_tmp_conditional_managed_result_n454) != HXC_STATUS_OK)
          {
            abort();
          }
        }
        struct hxc_array_ref *hxc_l_tmp_conditional_managed_move_result_n1483 = hxc_l_tmp_conditional_managed_result_n454;
        if (hxc_array_ref_release(hxc_l_enemies) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_enemies = hxc_l_tmp_conditional_managed_move_result_n1483;
        struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1484 = hxc_l_session;
        hxc_l_gc_roots[549] = (const void *)hxc_l_tmp_load_result_n1484;
        hxc_l_gc_roots[550] = (const void *)hxc_l_levelView_h37960af8bef4;
        struct hxc_array_ref *hxc_l_tmp_call_result_n1486 = hxc_caxecraft_app_CaxecraftApp_dialogueActorSnapshots(hxc_l_tmp_load_result_n1484, hxc_l_levelView_h37960af8bef4);
        hxc_l_dialogueActors = hxc_l_tmp_call_result_n1486;
        int32_t hxc_l_completedTicks = hxc_l_committedView.hxc_completedTicks;
        if (hxc_l_resetMotionThisFrame)
        {
          struct hxc_caxecraft_app_MotionHistory hxc_l_tmp_call_result_n1490 = hxc_caxecraft_app_MotionInterpolation_start(hxc_l_character.hxc_body);
          hxc_l_motionHistory = hxc_l_tmp_call_result_n1490;
        }
        struct hxc_caxecraft_app_MotionHistory hxc_l_tmp_load_result_n1491 = hxc_l_motionHistory;
        struct hxc_caxecraft_domain_CompanionPoint hxc_l_tmp_call_result_n1493 = hxc_caxecraft_app_MotionInterpolation_sample(hxc_l_tmp_load_result_n1491, hxc_l_accumulator, 0.05);
        struct hxc_caxecraft_domain_CompanionPoint hxc_l_renderPosition = hxc_l_tmp_call_result_n1493;
        double hxc_l_tmp_record_field_load_result_n1494 = hxc_l_renderPosition.hxc_x;
        double hxc_l_tmp_record_field_load_result_n1495 = hxc_l_renderPosition.hxc_y;
        struct hxc_caxecraft_domain_CharacterBody hxc_l_tmp_call_result_n1497 = hxc_caxecraft_domain_CharacterPhysics_body(hxc_l_tmp_record_field_load_result_n1494, hxc_l_tmp_record_field_load_result_n1495, hxc_l_renderPosition.hxc_z);
        struct hxc_caxecraft_domain_CharacterBody hxc_l_presentationBody = hxc_l_tmp_call_result_n1497;
        struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1498 = hxc_l_session;
        hxc_l_gc_roots[551] = (const void *)hxc_l_tmp_load_result_n1498;
        if (hxc_l_tmp_load_result_n1498 == NULL)
        {
          abort();
        }
        enum hxc_caxecraft_domain_PlayerCameraMode hxc_l_tmp_load_result_n1499 = hxc_l_cameraMode;
        struct hxc_caxecraft_domain_CharacterBody hxc_l_tmp_load_result_n1500 = hxc_l_presentationBody;
        double hxc_l_tmp_load_result_n1501 = hxc_l_lookX;
        double hxc_l_tmp_load_result_n1502 = hxc_l_lookY;
        struct hxc_caxecraft_domain_PlayerCameraView hxc_l_tmp_instance_call_result_n1504 = hxc_caxecraft_domain_GameSession_playerCamera(hxc_l_tmp_load_result_n1498, hxc_l_tmp_load_result_n1499, hxc_l_tmp_load_result_n1500, hxc_l_tmp_load_result_n1501, hxc_l_tmp_load_result_n1502, hxc_l_lookZ);
        struct hxc_caxecraft_domain_PlayerCameraView hxc_l_cameraView = hxc_l_tmp_instance_call_result_n1504;
        double hxc_l_eyeX = hxc_l_cameraView.hxc_positionX;
        double hxc_l_eyeY = hxc_l_cameraView.hxc_positionY;
        double hxc_l_eyeZ = hxc_l_cameraView.hxc_positionZ;
        double hxc_l_tmp_load_result_n1508 = hxc_l_eyeX;
        double hxc_l_tmp_load_result_n1509 = hxc_l_eyeY;
        struct Vector3 hxc_l_this1_h71138cc6223b = (struct Vector3){ .x = (float)hxc_l_tmp_load_result_n1508, .y = (float)hxc_l_tmp_load_result_n1509, .z = (float)hxc_l_eyeZ };
        double hxc_l_y_h871c19be0121 = hxc_l_cameraView.hxc_targetY;
        double hxc_l_z_h890822f5e07e = hxc_l_cameraView.hxc_targetZ;
        struct Vector3 hxc_l_tmp_load_result_n1514 = hxc_l_this1_h71138cc6223b;
        double hxc_l_tmp_record_field_load_result_n1515 = hxc_l_cameraView.hxc_targetX;
        double hxc_l_tmp_load_result_n1516 = hxc_l_y_h871c19be0121;
        struct Camera3D hxc_l_camera = (struct Camera3D){ .position = hxc_l_tmp_load_result_n1514, .target = (struct Vector3){ .x = (float)hxc_l_tmp_record_field_load_result_n1515, .y = (float)hxc_l_tmp_load_result_n1516, .z = (float)hxc_l_z_h890822f5e07e }, .up = (struct Vector3){ .x = (float)0.0, .y = (float)1.0, .z = (float)0.0 }, .fovy = (float)70.0, .projection = 0 };
        BeginDrawing();
        if (hxc_l_onTitle)
        {
          hxc_string hxc_l_locale1_h42c578f206a9 = { 0 };
          switch (hxc_l_locale) {
            case 0:
              {
                hxc_l_locale1_h42c578f206a9 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                if (hxc_string_retain(hxc_l_locale1_h42c578f206a9) != HXC_STATUS_OK)
                {
                  abort();
                }
                break;
              }
            case 1:
              {
                hxc_l_locale1_h42c578f206a9 = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                if (hxc_string_retain(hxc_l_locale1_h42c578f206a9) != HXC_STATUS_OK)
                {
                  abort();
                }
                break;
              }
            default:
              {
                hxc_l_locale1_h42c578f206a9 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                if (hxc_string_retain(hxc_l_locale1_h42c578f206a9) != HXC_STATUS_OK)
                {
                  abort();
                }
                break;
              }
          }
          hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n1523 = hxc_l_locale1_h42c578f206a9;
          hxc_l_tmp_managed_flow_owner_n468 = hxc_l_tmp_managed_flow_carrier_move_result_n1523;
          struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1524 = hxc_l_levelView_h37960af8bef4;
          hxc_l_gc_roots[552] = (const void *)hxc_l_tmp_load_result_n1524;
          if (hxc_l_tmp_load_result_n1524 == NULL)
          {
            abort();
          }
          struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n1525 = (*hxc_l_tmp_load_result_n1524).hxc_levelPresentation;
          hxc_l_gc_roots[553] = (const void *)hxc_l_tmp_class_field_load_result_n1525;
          if (hxc_l_tmp_class_field_load_result_n1525 == NULL)
          {
            abort();
          }
          hxc_string hxc_l_tmp_instance_call_result_n1527 = hxc_caxecraft_content_RuntimeLevelPresentation_message(hxc_l_tmp_class_field_load_result_n1525, (hxc_string){ (const uint8_t *)"adventure_tagline", 17, true, NULL }, hxc_l_tmp_managed_flow_owner_n468);
          hxc_l_adventureTagline = hxc_l_tmp_instance_call_result_n1527;
          int32_t hxc_l_tmp_native_call_result_n1528 = GetScreenWidth();
          int32_t hxc_l_width_hd2676874df2f = (int32_t)hxc_l_tmp_native_call_result_n1528;
          int32_t hxc_l_tmp_native_call_result_n1529 = GetScreenHeight();
          int32_t hxc_l_height_hc456a73a73c8 = (int32_t)hxc_l_tmp_native_call_result_n1529;
          if (hxc_l_titleTextureReady)
          {
            struct Color hxc_l_this1_h0626e9b0afed = (struct Color){ .r = 255, .g = 255, .b = 255, .a = 255 };
            struct Texture hxc_l_tmp_load_result_n1532 = hxc_l_titleTexture;
            double hxc_l_imageAspect = hxc_f64_divide_zero_safe((double)(int32_t)hxc_l_tmp_load_result_n1532.width, (double)(int32_t)hxc_l_titleTexture.height);
            int32_t hxc_l_tmp_load_result_n1536 = hxc_l_width_hd2676874df2f;
            double hxc_l_screenAspect = hxc_f64_divide_zero_safe((double)hxc_l_tmp_load_result_n1536, (double)hxc_l_height_hc456a73a73c8);
            double hxc_l_sourceX = 0.0;
            double hxc_l_sourceY = 0.0;
            double hxc_l_sourceWidth = (double)(int32_t)hxc_l_titleTexture.width;
            double hxc_l_sourceHeight = (double)(int32_t)hxc_l_titleTexture.height;
            double hxc_l_tmp_load_result_n1542 = hxc_l_screenAspect;
            if (hxc_l_tmp_load_result_n1542 > hxc_l_imageAspect)
            {
              struct Texture hxc_l_tmp_load_result_n1544 = hxc_l_titleTexture;
              hxc_l_sourceHeight = hxc_f64_divide_zero_safe((double)(int32_t)hxc_l_tmp_load_result_n1544.width, hxc_l_screenAspect);
              struct Texture hxc_l_tmp_load_result_n1547 = hxc_l_titleTexture;
              hxc_l_sourceY = ((double)(int32_t)hxc_l_tmp_load_result_n1547.height - hxc_l_sourceHeight) * 0.5;
            }
            else
            {
              struct Texture hxc_l_tmp_load_result_n1550 = hxc_l_titleTexture;
              hxc_l_sourceWidth = (double)(int32_t)hxc_l_tmp_load_result_n1550.height * hxc_l_screenAspect;
              struct Texture hxc_l_tmp_load_result_n1553 = hxc_l_titleTexture;
              hxc_l_sourceX = ((double)(int32_t)hxc_l_tmp_load_result_n1553.width - hxc_l_sourceWidth) * 0.5;
            }
            struct Texture hxc_l_tmp_load_result_n1556 = hxc_l_titleTexture;
            double hxc_l_tmp_load_result_n1557 = hxc_l_sourceX;
            double hxc_l_tmp_load_result_n1558 = hxc_l_sourceY;
            double hxc_l_tmp_load_result_n1559 = hxc_l_sourceWidth;
            double hxc_l_tmp_load_result_n1560 = hxc_l_sourceHeight;
            int32_t hxc_l_tmp_load_result_n1562 = hxc_l_width_hd2676874df2f;
            int32_t hxc_l_tmp_load_result_n1563 = hxc_l_height_hc456a73a73c8;
            DrawTexturePro(hxc_l_tmp_load_result_n1556, (struct Rectangle){ .x = (float)hxc_l_tmp_load_result_n1557, .y = (float)hxc_l_tmp_load_result_n1558, .width = (float)hxc_l_tmp_load_result_n1559, .height = (float)hxc_l_tmp_load_result_n1560 }, (struct Rectangle){ .x = (float)0.0, .y = (float)0.0, .width = (float)((double)hxc_l_tmp_load_result_n1562 + 0.0), .height = (float)((double)hxc_l_tmp_load_result_n1563 + 0.0) }, (struct Vector2){ .x = (float)0.0, .y = (float)0.0 }, (float)0.0, hxc_l_this1_h0626e9b0afed);
          }
          else
          {
            ClearBackground((struct Color){ .r = 126, .g = 190, .b = 201, .a = 255 });
          }
          struct Color hxc_l_this1_h4f06d0862927 = (struct Color){ .r = 4, .g = 14, .b = 23, .a = 132 };
          int32_t hxc_l_tmp_load_result_n1569 = hxc_l_width_hd2676874df2f;
          int32_t hxc_l_tmp_load_result_n1570 = hxc_l_height_hc456a73a73c8;
          DrawRectangle((int32_t)0, (int32_t)0, (int32_t)hxc_l_tmp_load_result_n1569, (int32_t)hxc_l_tmp_load_result_n1570, hxc_l_this1_h4f06d0862927);
          if (hxc_l_wordmarkTextureReady)
          {
            int32_t hxc_l_centerX = hxc_l_width_hd2676874df2f / 2;
            struct Color hxc_l_this1_had540e7d6ab0 = (struct Color){ .r = 255, .g = 255, .b = 255, .a = 255 };
            double hxc_l_scale = hxc_f64_divide_zero_safe((double)560, (double)(int32_t)hxc_l_wordmarkTexture.width);
            double hxc_l_heightScale = hxc_f64_divide_zero_safe((double)132, (double)(int32_t)hxc_l_wordmarkTexture.height);
            double hxc_l_tmp_load_result_n1579 = hxc_l_heightScale;
            if (hxc_l_tmp_load_result_n1579 < hxc_l_scale)
            {
              hxc_l_scale = hxc_l_heightScale;
            }
            struct Texture hxc_l_tmp_load_result_n1582 = hxc_l_wordmarkTexture;
            double hxc_l_width_h03f337edc137 = (double)(int32_t)hxc_l_tmp_load_result_n1582.width * hxc_l_scale;
            struct Texture hxc_l_tmp_load_result_n1585 = hxc_l_wordmarkTexture;
            double hxc_l_height_h19221cebd5cd = (double)(int32_t)hxc_l_tmp_load_result_n1585.height * hxc_l_scale;
            double hxc_l_width1 = (double)(int32_t)hxc_l_wordmarkTexture.width + 0.0;
            double hxc_l_height1 = (double)(int32_t)hxc_l_wordmarkTexture.height + 0.0;
            struct Texture hxc_l_tmp_load_result_n1592 = hxc_l_wordmarkTexture;
            double hxc_l_tmp_load_result_n1593 = hxc_l_width1;
            double hxc_l_tmp_load_result_n1594 = hxc_l_height1;
            int32_t hxc_l_tmp_load_result_n1596 = hxc_l_centerX;
            double hxc_l_tmp_load_result_n1597 = hxc_l_width_h03f337edc137;
            double hxc_l_tmp_load_result_n1598 = hxc_l_width_h03f337edc137;
            double hxc_l_tmp_load_result_n1599 = hxc_l_height_h19221cebd5cd;
            DrawTexturePro(hxc_l_tmp_load_result_n1592, (struct Rectangle){ .x = (float)0.0, .y = (float)0.0, .width = (float)hxc_l_tmp_load_result_n1593, .height = (float)hxc_l_tmp_load_result_n1594 }, (struct Rectangle){ .x = (float)((double)hxc_l_tmp_load_result_n1596 - hxc_l_tmp_load_result_n1597 * 0.5), .y = (float)28.0, .width = (float)hxc_l_tmp_load_result_n1598, .height = (float)hxc_l_tmp_load_result_n1599 }, (struct Vector2){ .x = (float)0.0, .y = (float)0.0 }, (float)0.0, hxc_l_this1_had540e7d6ab0);
          }
          else
          {
            int32_t hxc_l_x_hf3048612f723 = hxc_i32_subtract_wrapping(hxc_l_width_hd2676874df2f / 2, 92);
            struct Color hxc_l_this1_h8122788b9413 = (struct Color){ .r = 242, .g = 249, .b = 245, .a = 255 };
            struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n1605 = hxc_l_uiCatalog;
            hxc_l_gc_roots[554] = (const void *)hxc_l_tmp_load_result_n1605;
            if (hxc_l_tmp_load_result_n1605 == NULL)
            {
              abort();
            }
            hxc_string hxc_l_tmp_instance_call_result_n1607 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_tmp_load_result_n1605, hxc_l_locale, (hxc_string){ (const uint8_t *)"title_fallback", 14, true, NULL });
            hxc_l_tmp_cstring_arg_owner_owner_n490 = hxc_l_tmp_instance_call_result_n1607;
            hxc_string hxc_l_tmp_cstring_arg_owner_borrow_result_n1608 = hxc_l_tmp_cstring_arg_owner_owner_n490;
            int32_t hxc_l_tmp_load_result_n1609 = hxc_l_x_hf3048612f723;
            struct Color hxc_l_tmp_load_result_n1610 = hxc_l_this1_h8122788b9413;
            hxc_call_cstring hxc_l_tmp_string_prepare_cstring_result_n1611 = HXC_CALL_CSTRING_INITIALIZER;
            if (hxc_string_prepare_call_cstring(&hxc_l_tmp_cstring_arg_owner_borrow_result_n1608, hxc_default_allocator(), &hxc_l_tmp_string_prepare_cstring_result_n1611) != HXC_STATUS_OK)
            {
              abort();
            }
            DrawText(hxc_l_tmp_string_prepare_cstring_result_n1611.data, (int32_t)hxc_l_tmp_load_result_n1609, (int32_t)52, (int32_t)34, hxc_l_tmp_load_result_n1610);
            if (hxc_call_cstring_dispose(&hxc_l_tmp_string_prepare_cstring_result_n1611) != HXC_STATUS_OK)
            {
              abort();
            }
            if (hxc_string_release(&hxc_l_tmp_cstring_arg_owner_owner_n490) != HXC_STATUS_OK)
            {
              abort();
            }
          }
          int32_t hxc_l_firstTop = hxc_i32_subtract_wrapping(hxc_l_height_hc456a73a73c8, 293);
          int32_t hxc_l_left_h40b6502d9e89 = hxc_i32_subtract_wrapping(hxc_l_width_hd2676874df2f / 2, 180);
          if (hxc_l_selectedMode == 0)
          {
            struct Color hxc_l_this1_h60f6a6402d17 = (struct Color){ .r = 16, .g = 88, .b = 102, .a = 232 };
            int32_t hxc_l_tmp_load_result_n1616 = hxc_l_left_h40b6502d9e89;
            int32_t hxc_l_tmp_load_result_n1617 = hxc_l_firstTop;
            DrawRectangle((int32_t)hxc_l_tmp_load_result_n1616, (int32_t)hxc_l_tmp_load_result_n1617, (int32_t)360, (int32_t)54, hxc_l_this1_h60f6a6402d17);
            struct Color hxc_l_this1_h2daeb1ebd186 = (struct Color){ .r = 255, .g = 190, .b = 55, .a = 255 };
            int32_t hxc_l_tmp_load_result_n1620 = hxc_l_left_h40b6502d9e89;
            int32_t hxc_l_tmp_load_result_n1621 = hxc_l_firstTop;
            DrawRectangleLines((int32_t)hxc_l_tmp_load_result_n1620, (int32_t)hxc_l_tmp_load_result_n1621, (int32_t)360, (int32_t)54, hxc_l_this1_h2daeb1ebd186);
          }
          else
          {
            struct Color hxc_l_this1_h9fcc4808f5b3 = (struct Color){ .r = 6, .g = 26, .b = 36, .a = 218 };
            int32_t hxc_l_tmp_load_result_n1624 = hxc_l_left_h40b6502d9e89;
            int32_t hxc_l_tmp_load_result_n1625 = hxc_l_firstTop;
            DrawRectangle((int32_t)hxc_l_tmp_load_result_n1624, (int32_t)hxc_l_tmp_load_result_n1625, (int32_t)360, (int32_t)54, hxc_l_this1_h9fcc4808f5b3);
            struct Color hxc_l_this1_hf7c701018d17 = (struct Color){ .r = 92, .g = 194, .b = 188, .a = 255 };
            int32_t hxc_l_tmp_load_result_n1628 = hxc_l_left_h40b6502d9e89;
            int32_t hxc_l_tmp_load_result_n1629 = hxc_l_firstTop;
            DrawRectangleLines((int32_t)hxc_l_tmp_load_result_n1628, (int32_t)hxc_l_tmp_load_result_n1629, (int32_t)360, (int32_t)54, hxc_l_this1_hf7c701018d17);
          }
          struct Color hxc_l_this1_h41707e40eeff = (struct Color){ .r = 242, .g = 249, .b = 245, .a = 255 };
          struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n1632 = hxc_l_uiCatalog;
          hxc_l_gc_roots[555] = (const void *)hxc_l_tmp_load_result_n1632;
          if (hxc_l_tmp_load_result_n1632 == NULL)
          {
            abort();
          }
          hxc_string hxc_l_tmp_instance_call_result_n1634 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_tmp_load_result_n1632, hxc_l_locale, (hxc_string){ (const uint8_t *)"menu_creative", 13, true, NULL });
          hxc_l_tmp_cstring_arg_owner_owner_n498 = hxc_l_tmp_instance_call_result_n1634;
          hxc_string hxc_l_tmp_cstring_arg_owner_borrow_result_n1635 = hxc_l_tmp_cstring_arg_owner_owner_n498;
          int32_t hxc_l_tmp_load_result_n1636 = hxc_l_left_h40b6502d9e89;
          int32_t hxc_l_tmp_load_result_n1637 = hxc_l_firstTop;
          struct Color hxc_l_tmp_load_result_n1638 = hxc_l_this1_h41707e40eeff;
          hxc_call_cstring hxc_l_tmp_string_prepare_cstring_result_n1639 = HXC_CALL_CSTRING_INITIALIZER;
          if (hxc_string_prepare_call_cstring(&hxc_l_tmp_cstring_arg_owner_borrow_result_n1635, hxc_default_allocator(), &hxc_l_tmp_string_prepare_cstring_result_n1639) != HXC_STATUS_OK)
          {
            abort();
          }
          DrawText(hxc_l_tmp_string_prepare_cstring_result_n1639.data, (int32_t)hxc_i32_add_wrapping(hxc_l_tmp_load_result_n1636, 28), (int32_t)hxc_i32_add_wrapping(hxc_l_tmp_load_result_n1637, 16), (int32_t)21, hxc_l_tmp_load_result_n1638);
          if (hxc_call_cstring_dispose(&hxc_l_tmp_string_prepare_cstring_result_n1639) != HXC_STATUS_OK)
          {
            abort();
          }
          int32_t hxc_l_top_h50ffdbccc502 = hxc_i32_add_wrapping(hxc_i32_add_wrapping(hxc_l_firstTop, 54), 14);
          int32_t hxc_l_left_h2ba69d1ee78e = hxc_i32_subtract_wrapping(hxc_l_width_hd2676874df2f / 2, 180);
          if (hxc_l_selectedMode == 1)
          {
            struct Color hxc_l_this1_hd995d48f2fc5 = (struct Color){ .r = 16, .g = 88, .b = 102, .a = 232 };
            int32_t hxc_l_tmp_load_result_n1644 = hxc_l_left_h2ba69d1ee78e;
            int32_t hxc_l_tmp_load_result_n1645 = hxc_l_top_h50ffdbccc502;
            DrawRectangle((int32_t)hxc_l_tmp_load_result_n1644, (int32_t)hxc_l_tmp_load_result_n1645, (int32_t)360, (int32_t)54, hxc_l_this1_hd995d48f2fc5);
            struct Color hxc_l_this1_h52c58a2cb611 = (struct Color){ .r = 255, .g = 190, .b = 55, .a = 255 };
            int32_t hxc_l_tmp_load_result_n1648 = hxc_l_left_h2ba69d1ee78e;
            int32_t hxc_l_tmp_load_result_n1649 = hxc_l_top_h50ffdbccc502;
            DrawRectangleLines((int32_t)hxc_l_tmp_load_result_n1648, (int32_t)hxc_l_tmp_load_result_n1649, (int32_t)360, (int32_t)54, hxc_l_this1_h52c58a2cb611);
          }
          else
          {
            struct Color hxc_l_this1_h20226d86f76f = (struct Color){ .r = 6, .g = 26, .b = 36, .a = 218 };
            int32_t hxc_l_tmp_load_result_n1652 = hxc_l_left_h2ba69d1ee78e;
            int32_t hxc_l_tmp_load_result_n1653 = hxc_l_top_h50ffdbccc502;
            DrawRectangle((int32_t)hxc_l_tmp_load_result_n1652, (int32_t)hxc_l_tmp_load_result_n1653, (int32_t)360, (int32_t)54, hxc_l_this1_h20226d86f76f);
            struct Color hxc_l_this1_h8b62cffd0eca = (struct Color){ .r = 92, .g = 194, .b = 188, .a = 255 };
            int32_t hxc_l_tmp_load_result_n1656 = hxc_l_left_h2ba69d1ee78e;
            int32_t hxc_l_tmp_load_result_n1657 = hxc_l_top_h50ffdbccc502;
            DrawRectangleLines((int32_t)hxc_l_tmp_load_result_n1656, (int32_t)hxc_l_tmp_load_result_n1657, (int32_t)360, (int32_t)54, hxc_l_this1_h8b62cffd0eca);
          }
          struct Color hxc_l_this1_h4b2d20c759d0 = (struct Color){ .r = 242, .g = 249, .b = 245, .a = 255 };
          struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n1660 = hxc_l_uiCatalog;
          hxc_l_gc_roots[556] = (const void *)hxc_l_tmp_load_result_n1660;
          if (hxc_l_tmp_load_result_n1660 == NULL)
          {
            abort();
          }
          hxc_string hxc_l_tmp_instance_call_result_n1662 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_tmp_load_result_n1660, hxc_l_locale, (hxc_string){ (const uint8_t *)"menu_adventure", 14, true, NULL });
          hxc_l_tmp_cstring_arg_owner_owner_n506 = hxc_l_tmp_instance_call_result_n1662;
          hxc_string hxc_l_tmp_cstring_arg_owner_borrow_result_n1663 = hxc_l_tmp_cstring_arg_owner_owner_n506;
          int32_t hxc_l_tmp_load_result_n1664 = hxc_l_left_h2ba69d1ee78e;
          int32_t hxc_l_tmp_load_result_n1665 = hxc_l_top_h50ffdbccc502;
          struct Color hxc_l_tmp_load_result_n1666 = hxc_l_this1_h4b2d20c759d0;
          hxc_call_cstring hxc_l_tmp_string_prepare_cstring_result_n1667 = HXC_CALL_CSTRING_INITIALIZER;
          if (hxc_string_prepare_call_cstring(&hxc_l_tmp_cstring_arg_owner_borrow_result_n1663, hxc_default_allocator(), &hxc_l_tmp_string_prepare_cstring_result_n1667) != HXC_STATUS_OK)
          {
            abort();
          }
          DrawText(hxc_l_tmp_string_prepare_cstring_result_n1667.data, (int32_t)hxc_i32_add_wrapping(hxc_l_tmp_load_result_n1664, 28), (int32_t)hxc_i32_add_wrapping(hxc_l_tmp_load_result_n1665, 16), (int32_t)21, hxc_l_tmp_load_result_n1666);
          if (hxc_call_cstring_dispose(&hxc_l_tmp_string_prepare_cstring_result_n1667) != HXC_STATUS_OK)
          {
            abort();
          }
          int32_t hxc_l_top_h254c1e111988 = hxc_i32_add_wrapping(hxc_l_firstTop, 136);
          int32_t hxc_l_left_hfe80f6548981 = hxc_i32_subtract_wrapping(hxc_l_width_hd2676874df2f / 2, 180);
          struct Color hxc_l_this1_h4b75c7e8bf57 = (struct Color){ .r = 6, .g = 26, .b = 36, .a = 218 };
          int32_t hxc_l_tmp_load_result_n1671 = hxc_l_left_hfe80f6548981;
          int32_t hxc_l_tmp_load_result_n1672 = hxc_l_top_h254c1e111988;
          DrawRectangle((int32_t)hxc_l_tmp_load_result_n1671, (int32_t)hxc_l_tmp_load_result_n1672, (int32_t)360, (int32_t)54, hxc_l_this1_h4b75c7e8bf57);
          struct Color hxc_l_this1_h7125c8642e7e = (struct Color){ .r = 92, .g = 194, .b = 188, .a = 255 };
          int32_t hxc_l_tmp_load_result_n1675 = hxc_l_left_hfe80f6548981;
          int32_t hxc_l_tmp_load_result_n1676 = hxc_l_top_h254c1e111988;
          DrawRectangleLines((int32_t)hxc_l_tmp_load_result_n1675, (int32_t)hxc_l_tmp_load_result_n1676, (int32_t)360, (int32_t)54, hxc_l_this1_h7125c8642e7e);
          struct Color hxc_l_this1_h2ceac874f8de = (struct Color){ .r = 242, .g = 249, .b = 245, .a = 255 };
          struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n1679 = hxc_l_uiCatalog;
          hxc_l_gc_roots[557] = (const void *)hxc_l_tmp_load_result_n1679;
          if (hxc_l_tmp_load_result_n1679 == NULL)
          {
            abort();
          }
          hxc_string hxc_l_tmp_instance_call_result_n1681 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_tmp_load_result_n1679, hxc_l_locale, (hxc_string){ (const uint8_t *)"menu_editor", 11, true, NULL });
          hxc_l_tmp_cstring_arg_owner_owner_n512 = hxc_l_tmp_instance_call_result_n1681;
          hxc_string hxc_l_tmp_cstring_arg_owner_borrow_result_n1682 = hxc_l_tmp_cstring_arg_owner_owner_n512;
          int32_t hxc_l_tmp_load_result_n1683 = hxc_l_left_hfe80f6548981;
          int32_t hxc_l_tmp_load_result_n1684 = hxc_l_top_h254c1e111988;
          struct Color hxc_l_tmp_load_result_n1685 = hxc_l_this1_h2ceac874f8de;
          hxc_call_cstring hxc_l_tmp_string_prepare_cstring_result_n1686 = HXC_CALL_CSTRING_INITIALIZER;
          if (hxc_string_prepare_call_cstring(&hxc_l_tmp_cstring_arg_owner_borrow_result_n1682, hxc_default_allocator(), &hxc_l_tmp_string_prepare_cstring_result_n1686) != HXC_STATUS_OK)
          {
            abort();
          }
          DrawText(hxc_l_tmp_string_prepare_cstring_result_n1686.data, (int32_t)hxc_i32_add_wrapping(hxc_l_tmp_load_result_n1683, 28), (int32_t)hxc_i32_add_wrapping(hxc_l_tmp_load_result_n1684, 16), (int32_t)21, hxc_l_tmp_load_result_n1685);
          if (hxc_call_cstring_dispose(&hxc_l_tmp_string_prepare_cstring_result_n1686) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_string hxc_l_tmp_call_result_n1688 = hxc_caxecraft_input_ControlPrompts_menuInstructionsMessage(hxc_l_promptDevice);
          hxc_l_message_ha0999d867dbb = hxc_l_tmp_call_result_n1688;
          int32_t hxc_l_x_h9402294857fa = hxc_i32_subtract_wrapping(hxc_l_width_hd2676874df2f / 2, 330);
          struct Color hxc_l_this1_hd778135aada2 = (struct Color){ .r = 229, .g = 241, .b = 235, .a = 255 };
          struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n1691 = hxc_l_uiCatalog;
          hxc_l_gc_roots[558] = (const void *)hxc_l_tmp_load_result_n1691;
          if (hxc_l_tmp_load_result_n1691 == NULL)
          {
            abort();
          }
          int32_t hxc_l_tmp_load_result_n1692 = hxc_l_locale;
          hxc_string hxc_l_tmp_instance_call_result_n1694 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_tmp_load_result_n1691, hxc_l_tmp_load_result_n1692, hxc_l_message_ha0999d867dbb);
          hxc_l_tmp_cstring_arg_owner_owner_n516 = hxc_l_tmp_instance_call_result_n1694;
          hxc_string hxc_l_tmp_cstring_arg_owner_borrow_result_n1695 = hxc_l_tmp_cstring_arg_owner_owner_n516;
          int32_t hxc_l_tmp_load_result_n1696 = hxc_l_x_h9402294857fa;
          int32_t hxc_l_tmp_load_result_n1697 = hxc_l_height_hc456a73a73c8;
          struct Color hxc_l_tmp_load_result_n1698 = hxc_l_this1_hd778135aada2;
          hxc_call_cstring hxc_l_tmp_string_prepare_cstring_result_n1699 = HXC_CALL_CSTRING_INITIALIZER;
          if (hxc_string_prepare_call_cstring(&hxc_l_tmp_cstring_arg_owner_borrow_result_n1695, hxc_default_allocator(), &hxc_l_tmp_string_prepare_cstring_result_n1699) != HXC_STATUS_OK)
          {
            abort();
          }
          DrawText(hxc_l_tmp_string_prepare_cstring_result_n1699.data, (int32_t)hxc_l_tmp_load_result_n1696, (int32_t)hxc_i32_subtract_wrapping(hxc_l_tmp_load_result_n1697, 58), (int32_t)16, hxc_l_tmp_load_result_n1698);
          if (hxc_call_cstring_dispose(&hxc_l_tmp_string_prepare_cstring_result_n1699) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_string hxc_l_tmp_call_result_n1701 = hxc_caxecraft_input_ControlPrompts_controlsMessage(hxc_l_promptDevice);
          hxc_l_message_h79b9eab9e9a7 = hxc_l_tmp_call_result_n1701;
          struct Color hxc_l_this1_hf0c0987e726c = (struct Color){ .r = 142, .g = 210, .b = 205, .a = 255 };
          struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n1703 = hxc_l_uiCatalog;
          hxc_l_gc_roots[559] = (const void *)hxc_l_tmp_load_result_n1703;
          if (hxc_l_tmp_load_result_n1703 == NULL)
          {
            abort();
          }
          int32_t hxc_l_tmp_load_result_n1704 = hxc_l_locale;
          hxc_string hxc_l_tmp_instance_call_result_n1706 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_tmp_load_result_n1703, hxc_l_tmp_load_result_n1704, hxc_l_message_h79b9eab9e9a7);
          hxc_l_tmp_cstring_arg_owner_owner_n519 = hxc_l_tmp_instance_call_result_n1706;
          hxc_string hxc_l_tmp_cstring_arg_owner_borrow_result_n1707 = hxc_l_tmp_cstring_arg_owner_owner_n519;
          int32_t hxc_l_tmp_load_result_n1708 = hxc_l_height_hc456a73a73c8;
          struct Color hxc_l_tmp_load_result_n1709 = hxc_l_this1_hf0c0987e726c;
          hxc_call_cstring hxc_l_tmp_string_prepare_cstring_result_n1710 = HXC_CALL_CSTRING_INITIALIZER;
          if (hxc_string_prepare_call_cstring(&hxc_l_tmp_cstring_arg_owner_borrow_result_n1707, hxc_default_allocator(), &hxc_l_tmp_string_prepare_cstring_result_n1710) != HXC_STATUS_OK)
          {
            abort();
          }
          DrawText(hxc_l_tmp_string_prepare_cstring_result_n1710.data, (int32_t)18, (int32_t)hxc_i32_subtract_wrapping(hxc_l_tmp_load_result_n1708, 30), (int32_t)13, hxc_l_tmp_load_result_n1709);
          if (hxc_call_cstring_dispose(&hxc_l_tmp_string_prepare_cstring_result_n1710) != HXC_STATUS_OK)
          {
            abort();
          }
          int32_t hxc_l_tmp_load_result_n1711 = hxc_l_selectedMode;
          bool hxc_l_tmp_short_circuit_result_n520 = hxc_l_tmp_load_result_n1711 == 1;
          if (hxc_l_tmp_load_result_n1711 == 1)
          {
            hxc_string hxc_l_tmp_load_result_n1712 = hxc_l_adventureTagline;
            if (hxc_l_tmp_load_result_n1712.data == NULL)
            {
              abort();
            }
            int32_t hxc_l_tmp_string_length_result_n1713;
            if (hxc_string_haxe_length(hxc_l_tmp_load_result_n1712, &hxc_l_tmp_string_length_result_n1713) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_tmp_short_circuit_result_n520 = hxc_l_tmp_string_length_result_n1713 > 0;
          }
          if (hxc_l_tmp_short_circuit_result_n520)
          {
            int32_t hxc_l_x_h80b1a7dc8895 = hxc_i32_subtract_wrapping(hxc_l_width_hd2676874df2f / 2, 230);
            struct Color hxc_l_this1_hd392d06cd585 = (struct Color){ .r = 255, .g = 205, .b = 91, .a = 255 };
            hxc_string hxc_l_tmp_load_result_n1717 = hxc_l_adventureTagline;
            int32_t hxc_l_tmp_load_result_n1718 = hxc_l_x_h80b1a7dc8895;
            int32_t hxc_l_tmp_load_result_n1719 = hxc_l_firstTop;
            struct Color hxc_l_tmp_load_result_n1720 = hxc_l_this1_hd392d06cd585;
            hxc_call_cstring hxc_l_tmp_string_prepare_cstring_result_n1721 = HXC_CALL_CSTRING_INITIALIZER;
            if (hxc_string_prepare_call_cstring(&hxc_l_tmp_load_result_n1717, hxc_default_allocator(), &hxc_l_tmp_string_prepare_cstring_result_n1721) != HXC_STATUS_OK)
            {
              abort();
            }
            DrawText(hxc_l_tmp_string_prepare_cstring_result_n1721.data, (int32_t)hxc_l_tmp_load_result_n1718, (int32_t)hxc_i32_subtract_wrapping(hxc_l_tmp_load_result_n1719, 36), (int32_t)17, hxc_l_tmp_load_result_n1720);
            if (hxc_call_cstring_dispose(&hxc_l_tmp_string_prepare_cstring_result_n1721) != HXC_STATUS_OK)
            {
              abort();
            }
          }
          if (hxc_string_release(&hxc_l_tmp_cstring_arg_owner_owner_n519) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_message_h79b9eab9e9a7) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_cstring_arg_owner_owner_n516) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_message_ha0999d867dbb) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_cstring_arg_owner_owner_n512) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_cstring_arg_owner_owner_n506) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_cstring_arg_owner_owner_n498) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_adventureTagline) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n468) != HXC_STATUS_OK)
          {
            abort();
          }
        }
        else
        {
          if (hxc_l_onCampaignSelect)
          {
            hxc_l_gc_roots[560] = (const void *)hxc_l_campaign;
            struct hxc_caxecraft_content_CampaignManifest *hxc_l_selectedCampaign_h3a66ff970f91 = hxc_l_campaign;
            hxc_l_gc_roots[561] = (const void *)hxc_l_selectedCampaign_h3a66ff970f91;
            hxc_l_gc_roots[562] = (const void *)NULL;
            if (hxc_l_selectedCampaign_h3a66ff970f91 == NULL)
            {
              enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n1726 = hxc_caxecraft_app_AppScreen_closeCampaignSelection(hxc_l_screen);
              hxc_l_screen = hxc_l_tmp_call_result_n1726;
            }
            else
            {
              hxc_string hxc_l_locale1_hb7e970386f38 = { 0 };
              switch (hxc_l_locale) {
                case 0:
                  {
                    hxc_l_locale1_hb7e970386f38 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                    if (hxc_string_retain(hxc_l_locale1_hb7e970386f38) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    break;
                  }
                case 1:
                  {
                    hxc_l_locale1_hb7e970386f38 = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                    if (hxc_string_retain(hxc_l_locale1_hb7e970386f38) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    break;
                  }
                default:
                  {
                    hxc_l_locale1_hb7e970386f38 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                    if (hxc_string_retain(hxc_l_locale1_hb7e970386f38) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    break;
                  }
              }
              hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n1728 = hxc_l_locale1_hb7e970386f38;
              hxc_l_tmp_managed_flow_owner_n525 = hxc_l_tmp_managed_flow_carrier_move_result_n1728;
              struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1729 = hxc_l_levelView_h37960af8bef4;
              hxc_l_gc_roots[563] = (const void *)hxc_l_tmp_load_result_n1729;
              if (hxc_l_tmp_load_result_n1729 == NULL)
              {
                abort();
              }
              struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n1730 = (*hxc_l_tmp_load_result_n1729).hxc_levelPresentation;
              hxc_l_gc_roots[564] = (const void *)hxc_l_tmp_class_field_load_result_n1730;
              struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_this_hf6b59ea1ba95 = hxc_l_tmp_class_field_load_result_n1730;
              struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n1731 = hxc_l_this_hf6b59ea1ba95;
              hxc_l_gc_roots[565] = (const void *)hxc_l_tmp_load_result_n1731;
              if (hxc_l_tmp_load_result_n1731 == NULL)
              {
                abort();
              }
              hxc_l_gc_roots[566] = (const void *)hxc_l_this_hf6b59ea1ba95;
              struct hxc_caxecraft_scenario_ScenarioText hxc_l_tmp_class_field_load_result_n1733 = (*hxc_l_this_hf6b59ea1ba95).hxc_title;
              hxc_string hxc_l_tmp_instance_call_result_n1735 = hxc_caxecraft_content_RuntimeLevelPresentation_resolve(hxc_l_tmp_load_result_n1731, hxc_l_tmp_class_field_load_result_n1733, hxc_l_tmp_managed_flow_owner_n525);
              hxc_l_tmp = hxc_l_tmp_instance_call_result_n1735;
              hxc_string hxc_l_locale1_h2f05b0126c75 = { 0 };
              switch (hxc_l_locale) {
                case 0:
                  {
                    hxc_l_locale1_h2f05b0126c75 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                    if (hxc_string_retain(hxc_l_locale1_h2f05b0126c75) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    break;
                  }
                case 1:
                  {
                    hxc_l_locale1_h2f05b0126c75 = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                    if (hxc_string_retain(hxc_l_locale1_h2f05b0126c75) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    break;
                  }
                default:
                  {
                    hxc_l_locale1_h2f05b0126c75 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                    if (hxc_string_retain(hxc_l_locale1_h2f05b0126c75) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    break;
                  }
              }
              hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n1737 = hxc_l_locale1_h2f05b0126c75;
              hxc_l_tmp_managed_flow_owner_n529 = hxc_l_tmp_managed_flow_carrier_move_result_n1737;
              struct Texture hxc_l_tmp_load_result_n1738 = hxc_l_titleTexture;
              bool hxc_l_tmp_load_result_n1739 = hxc_l_titleTextureReady;
              struct Texture hxc_l_tmp_load_result_n1740 = hxc_l_wordmarkTexture;
              bool hxc_l_tmp_load_result_n1741 = hxc_l_wordmarkTextureReady;
              struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n1742 = hxc_l_selectedCampaign_h3a66ff970f91;
              hxc_l_gc_roots[567] = (const void *)hxc_l_tmp_load_result_n1742;
              int32_t hxc_l_tmp_load_result_n1743 = hxc_l_locale;
              struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n1744 = hxc_l_uiCatalog;
              hxc_l_gc_roots[568] = (const void *)hxc_l_tmp_load_result_n1744;
              int32_t hxc_l_tmp_load_result_n1745 = hxc_l_selectedCampaignLevelIndex;
              hxc_string hxc_l_tmp_load_result_n1746 = hxc_l_tmp;
              struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1747 = hxc_l_levelView_h37960af8bef4;
              hxc_l_gc_roots[569] = (const void *)hxc_l_tmp_load_result_n1747;
              if (hxc_l_tmp_load_result_n1747 == NULL)
              {
                abort();
              }
              struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n1748 = (*hxc_l_tmp_load_result_n1747).hxc_levelPresentation;
              hxc_l_gc_roots[570] = (const void *)hxc_l_tmp_class_field_load_result_n1748;
              if (hxc_l_tmp_class_field_load_result_n1748 == NULL)
              {
                abort();
              }
              hxc_string hxc_l_tmp_instance_call_result_n1750 = hxc_caxecraft_content_RuntimeLevelPresentation_message(hxc_l_tmp_class_field_load_result_n1748, (hxc_string){ (const uint8_t *)"adventure_tagline", 17, true, NULL }, hxc_l_tmp_managed_flow_owner_n529);
              hxc_l_tmp_static_call_argument_9_owner_n530 = hxc_l_tmp_instance_call_result_n1750;
              hxc_string hxc_l_tmp_static_call_argument_9_borrow_result_n1751 = hxc_l_tmp_static_call_argument_9_owner_n530;
              hxc_caxecraft_app_CampaignMenu_draw(hxc_l_tmp_load_result_n1738, hxc_l_tmp_load_result_n1739, hxc_l_tmp_load_result_n1740, hxc_l_tmp_load_result_n1741, hxc_l_tmp_load_result_n1742, hxc_l_tmp_load_result_n1743, hxc_l_tmp_load_result_n1744, hxc_l_tmp_load_result_n1745, hxc_l_tmp_load_result_n1746, hxc_l_tmp_static_call_argument_9_borrow_result_n1751, hxc_l_promptDevice);
              if (hxc_string_release(&hxc_l_tmp_static_call_argument_9_owner_n530) != HXC_STATUS_OK)
              {
                abort();
              }
              if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n529) != HXC_STATUS_OK)
              {
                abort();
              }
              if (hxc_string_release(&hxc_l_tmp) != HXC_STATUS_OK)
              {
                abort();
              }
              if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n525) != HXC_STATUS_OK)
              {
                abort();
              }
            }
          }
          else
          {
            if (hxc_l_onLoading)
            {
              hxc_string hxc_l_tmp_load_result_n1754 = hxc_l_pendingCampaignLabel;
              int32_t hxc_l_tmp_load_result_n1755 = hxc_l_locale;
              hxc_l_gc_roots[571] = (const void *)hxc_l_uiCatalog;
              hxc_caxecraft_app_CaxecraftApp_drawCampaignLoading(hxc_l_tmp_load_result_n1754, hxc_l_tmp_load_result_n1755, hxc_l_uiCatalog);
            }
            else
            {
              if (hxc_l_onEditor)
              {
                struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n1758 = hxc_l_editorScreen;
                hxc_l_gc_roots[572] = (const void *)hxc_l_tmp_load_result_n1758;
                if (hxc_l_tmp_load_result_n1758 == NULL)
                {
                  abort();
                }
                int32_t hxc_l_tmp_load_result_n1759 = hxc_l_locale;
                int32_t hxc_l_tmp_load_result_n1760 = hxc_l_editorNavigationCommand;
                struct hxc_caxecraft_app_HudResources hxc_l_tmp_load_result_n1761 = hxc_l_hudResources;
                struct Texture hxc_l_tmp_load_result_n1762 = hxc_l_terrainTexture;
                bool hxc_l_tmp_load_result_n1763 = hxc_l_terrainTextureReady;
                struct Texture hxc_l_tmp_load_result_n1764 = hxc_l_adventureTerrainTexture;
                bool hxc_l_tmp_load_result_n1765 = hxc_l_adventureTerrainTextureReady;
                hxc_l_gc_roots[573] = (const void *)hxc_l_runtimeTextures;
                hxc_l_gc_roots[574] = (const void *)(struct hxc_caxecraft_app_EditorRenderResources){ .hxc_adventureTerrainTexture = hxc_l_tmp_load_result_n1764, .hxc_adventureTerrainTextureReady = hxc_l_tmp_load_result_n1765, .hxc_runtimeTextures = hxc_l_runtimeTextures, .hxc_shared = hxc_l_tmp_load_result_n1761, .hxc_terrainTexture = hxc_l_tmp_load_result_n1762, .hxc_terrainTextureReady = hxc_l_tmp_load_result_n1763 }.hxc_runtimeTextures;
                struct hxc_caxecraft_app_EditorScreenAction hxc_l_tmp_instance_call_result_n1768 = hxc_caxecraft_app_CaxecraftEditorScreen_draw(hxc_l_tmp_load_result_n1758, hxc_l_tmp_load_result_n1759, hxc_l_tmp_load_result_n1760, (struct hxc_caxecraft_app_EditorRenderResources){ .hxc_adventureTerrainTexture = hxc_l_tmp_load_result_n1764, .hxc_adventureTerrainTextureReady = hxc_l_tmp_load_result_n1765, .hxc_runtimeTextures = hxc_l_runtimeTextures, .hxc_shared = hxc_l_tmp_load_result_n1761, .hxc_terrainTexture = hxc_l_tmp_load_result_n1762, .hxc_terrainTextureReady = hxc_l_tmp_load_result_n1763 });
                hxc_enum_59188943_destroy(&hxc_l_editorActionForFrame);
                hxc_l_editorActionForFrame = hxc_l_tmp_instance_call_result_n1768;
              }
              else
              {
                struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1769 = hxc_l_levelView_h37960af8bef4;
                hxc_l_gc_roots[575] = (const void *)hxc_l_tmp_load_result_n1769;
                if (hxc_l_tmp_load_result_n1769 == NULL)
                {
                  abort();
                }
                struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n1770 = (*hxc_l_tmp_load_result_n1769).hxc_levelPresentation;
                hxc_l_gc_roots[576] = (const void *)hxc_l_tmp_class_field_load_result_n1770;
                if (hxc_l_tmp_class_field_load_result_n1770 == NULL)
                {
                  abort();
                }
                bool hxc_l_tmp_class_field_load_result_n1771 = (*hxc_l_tmp_class_field_load_result_n1770).hxc_environmentAuthored;
                bool hxc_l_hasEnvironment = hxc_l_tmp_class_field_load_result_n1771;
                struct Color hxc_l_color = { 0 };
                if (hxc_l_hasEnvironment)
                {
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1773 = hxc_l_levelView_h37960af8bef4;
                  hxc_l_gc_roots[577] = (const void *)hxc_l_tmp_load_result_n1773;
                  if (hxc_l_tmp_load_result_n1773 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n1774 = (*hxc_l_tmp_load_result_n1773).hxc_levelPresentation;
                  hxc_l_gc_roots[578] = (const void *)hxc_l_tmp_class_field_load_result_n1774;
                  if (hxc_l_tmp_class_field_load_result_n1774 == NULL)
                  {
                    abort();
                  }
                  int32_t hxc_l_tmp_class_field_load_result_n1775 = (*hxc_l_tmp_class_field_load_result_n1774).hxc_environmentSkyRedValue;
                  int32_t hxc_l_r = hxc_l_tmp_class_field_load_result_n1775;
                  hxc_l_gc_roots[579] = (const void *)hxc_l_levelView_h37960af8bef4;
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n1777 = (*hxc_l_levelView_h37960af8bef4).hxc_levelPresentation;
                  hxc_l_gc_roots[580] = (const void *)hxc_l_tmp_class_field_load_result_n1777;
                  if (hxc_l_tmp_class_field_load_result_n1777 == NULL)
                  {
                    abort();
                  }
                  int32_t hxc_l_tmp_class_field_load_result_n1778 = (*hxc_l_tmp_class_field_load_result_n1777).hxc_environmentSkyGreenValue;
                  int32_t hxc_l_g_had92e5be1c58 = hxc_l_tmp_class_field_load_result_n1778;
                  hxc_l_gc_roots[581] = (const void *)hxc_l_levelView_h37960af8bef4;
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n1780 = (*hxc_l_levelView_h37960af8bef4).hxc_levelPresentation;
                  hxc_l_gc_roots[582] = (const void *)hxc_l_tmp_class_field_load_result_n1780;
                  if (hxc_l_tmp_class_field_load_result_n1780 == NULL)
                  {
                    abort();
                  }
                  int32_t hxc_l_tmp_class_field_load_result_n1781 = (*hxc_l_tmp_class_field_load_result_n1780).hxc_environmentSkyBlueValue;
                  int32_t hxc_l_b = hxc_l_tmp_class_field_load_result_n1781;
                  int32_t hxc_l_a = 255;
                  int32_t hxc_l_tmp_load_result_n1782 = hxc_l_r;
                  int32_t hxc_l_tmp_conditional_result_n538 = 0;
                  if (hxc_l_tmp_load_result_n1782 < 0)
                  {
                    hxc_l_tmp_conditional_result_n538 = 0;
                  }
                  else
                  {
                    int32_t hxc_l_tmp_load_result_n1783 = hxc_l_r;
                    int32_t hxc_l_tmp_conditional_result_n539 = 0;
                    if (hxc_l_tmp_load_result_n1783 > 255)
                    {
                      hxc_l_tmp_conditional_result_n539 = 255;
                    }
                    else
                    {
                      hxc_l_tmp_conditional_result_n539 = hxc_l_r;
                    }
                    hxc_l_tmp_conditional_result_n538 = hxc_l_tmp_conditional_result_n539;
                  }
                  uint8_t hxc_l_red_h9fcc7cfe0644 = (uint8_t)hxc_l_tmp_conditional_result_n538;
                  int32_t hxc_l_tmp_load_result_n1787 = hxc_l_g_had92e5be1c58;
                  int32_t hxc_l_tmp_conditional_result_n541 = 0;
                  if (hxc_l_tmp_load_result_n1787 < 0)
                  {
                    hxc_l_tmp_conditional_result_n541 = 0;
                  }
                  else
                  {
                    int32_t hxc_l_tmp_load_result_n1788 = hxc_l_g_had92e5be1c58;
                    int32_t hxc_l_tmp_conditional_result_n542 = 0;
                    if (hxc_l_tmp_load_result_n1788 > 255)
                    {
                      hxc_l_tmp_conditional_result_n542 = 255;
                    }
                    else
                    {
                      hxc_l_tmp_conditional_result_n542 = hxc_l_g_had92e5be1c58;
                    }
                    hxc_l_tmp_conditional_result_n541 = hxc_l_tmp_conditional_result_n542;
                  }
                  uint8_t hxc_l_green_h5d1a1e9a7471 = (uint8_t)hxc_l_tmp_conditional_result_n541;
                  int32_t hxc_l_tmp_load_result_n1792 = hxc_l_b;
                  int32_t hxc_l_tmp_conditional_result_n544 = 0;
                  if (hxc_l_tmp_load_result_n1792 < 0)
                  {
                    hxc_l_tmp_conditional_result_n544 = 0;
                  }
                  else
                  {
                    int32_t hxc_l_tmp_load_result_n1793 = hxc_l_b;
                    int32_t hxc_l_tmp_conditional_result_n545 = 0;
                    if (hxc_l_tmp_load_result_n1793 > 255)
                    {
                      hxc_l_tmp_conditional_result_n545 = 255;
                    }
                    else
                    {
                      hxc_l_tmp_conditional_result_n545 = hxc_l_b;
                    }
                    hxc_l_tmp_conditional_result_n544 = hxc_l_tmp_conditional_result_n545;
                  }
                  uint8_t hxc_l_blue_h0b5b7c9b38ec = (uint8_t)hxc_l_tmp_conditional_result_n544;
                  int32_t hxc_l_tmp_load_result_n1797 = hxc_l_a;
                  int32_t hxc_l_tmp_conditional_result_n547 = 0;
                  if (hxc_l_tmp_load_result_n1797 < 0)
                  {
                    hxc_l_tmp_conditional_result_n547 = 0;
                  }
                  else
                  {
                    int32_t hxc_l_tmp_load_result_n1798 = hxc_l_a;
                    int32_t hxc_l_tmp_conditional_result_n548 = 0;
                    if (hxc_l_tmp_load_result_n1798 > 255)
                    {
                      hxc_l_tmp_conditional_result_n548 = 255;
                    }
                    else
                    {
                      hxc_l_tmp_conditional_result_n548 = hxc_l_a;
                    }
                    hxc_l_tmp_conditional_result_n547 = hxc_l_tmp_conditional_result_n548;
                  }
                  uint8_t hxc_l_alpha_h6b8321f52f6b = (uint8_t)hxc_l_tmp_conditional_result_n547;
                  uint8_t hxc_l_tmp_load_result_n1802 = hxc_l_red_h9fcc7cfe0644;
                  uint8_t hxc_l_tmp_load_result_n1803 = hxc_l_green_h5d1a1e9a7471;
                  uint8_t hxc_l_tmp_load_result_n1804 = hxc_l_blue_h0b5b7c9b38ec;
                  hxc_l_color = (struct Color){ .r = hxc_l_tmp_load_result_n1802, .g = hxc_l_tmp_load_result_n1803, .b = hxc_l_tmp_load_result_n1804, .a = hxc_l_alpha_h6b8321f52f6b };
                }
                else
                {
                  hxc_l_color = (struct Color){ .r = 126, .g = 190, .b = 201, .a = 255 };
                }
                ClearBackground(hxc_l_color);
                BeginMode3D(hxc_l_camera);
                hxc_l_gc_roots[583] = (const void *)hxc_l_preparedPortal;
                struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_portal_h9ec8b7509e7f = hxc_l_preparedPortal;
                if (hxc_l_screen == hxc_caxecraft_app_AppScreen_EditorTestPlay)
                {
                  hxc_l_gc_roots[584] = (const void *)NULL;
                  hxc_l_portal_h9ec8b7509e7f = NULL;
                }
                bool hxc_l_portalVisible = { 0 };
                hxc_l_gc_roots[585] = (const void *)hxc_l_portal_h9ec8b7509e7f;
                hxc_l_gc_roots[586] = (const void *)NULL;
                if (hxc_l_portal_h9ec8b7509e7f != NULL)
                {
                  double hxc_l_tmp_record_field_load_result_n1814 = hxc_l_renderPosition.hxc_x;
                  hxc_l_gc_roots[587] = (const void *)hxc_l_portal_h9ec8b7509e7f;
                  double hxc_l_tmp_class_field_load_result_n1816 = (*hxc_l_portal_h9ec8b7509e7f).hxc_sourceCenterXValue;
                  double hxc_l_dx = hxc_l_tmp_record_field_load_result_n1814 - hxc_l_tmp_class_field_load_result_n1816;
                  double hxc_l_tmp_record_field_load_result_n1817 = hxc_l_renderPosition.hxc_z;
                  hxc_l_gc_roots[588] = (const void *)hxc_l_portal_h9ec8b7509e7f;
                  double hxc_l_tmp_class_field_load_result_n1819 = (*hxc_l_portal_h9ec8b7509e7f).hxc_sourceCenterZValue;
                  double hxc_l_dz = hxc_l_tmp_record_field_load_result_n1817 - hxc_l_tmp_class_field_load_result_n1819;
                  double hxc_l_tmp_load_result_n1820 = hxc_l_dx;
                  double hxc_l_tmp_load_result_n1821 = hxc_l_dx;
                  double hxc_l_tmp_load_result_n1822 = hxc_l_dz;
                  hxc_l_portalVisible = hxc_l_tmp_load_result_n1820 * hxc_l_tmp_load_result_n1821 + hxc_l_tmp_load_result_n1822 * hxc_l_dz <= 100.0;
                }
                else
                {
                  hxc_l_portalVisible = false;
                }
                if (hxc_l_hasEnvironment)
                {
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1825 = hxc_l_levelView_h37960af8bef4;
                  hxc_l_gc_roots[589] = (const void *)hxc_l_tmp_load_result_n1825;
                  if (hxc_l_tmp_load_result_n1825 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n1826 = (*hxc_l_tmp_load_result_n1825).hxc_levelPresentation;
                  hxc_l_gc_roots[590] = (const void *)hxc_l_tmp_class_field_load_result_n1826;
                  if (hxc_l_tmp_class_field_load_result_n1826 == NULL)
                  {
                    abort();
                  }
                  bool hxc_l_tmp_class_field_load_result_n1827 = (*hxc_l_tmp_class_field_load_result_n1826).hxc_environmentHasSunValue;
                  hxc_l_gc_roots[591] = (const void *)hxc_l_levelView_h37960af8bef4;
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n1829 = (*hxc_l_levelView_h37960af8bef4).hxc_levelPresentation;
                  hxc_l_gc_roots[592] = (const void *)hxc_l_tmp_class_field_load_result_n1829;
                  if (hxc_l_tmp_class_field_load_result_n1829 == NULL)
                  {
                    abort();
                  }
                  int32_t hxc_l_tmp_class_field_load_result_n1830 = (*hxc_l_tmp_class_field_load_result_n1829).hxc_environmentSunXValue;
                  hxc_l_gc_roots[593] = (const void *)hxc_l_levelView_h37960af8bef4;
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n1832 = (*hxc_l_levelView_h37960af8bef4).hxc_levelPresentation;
                  hxc_l_gc_roots[594] = (const void *)hxc_l_tmp_class_field_load_result_n1832;
                  if (hxc_l_tmp_class_field_load_result_n1832 == NULL)
                  {
                    abort();
                  }
                  int32_t hxc_l_tmp_class_field_load_result_n1833 = (*hxc_l_tmp_class_field_load_result_n1832).hxc_environmentSunYValue;
                  hxc_l_gc_roots[595] = (const void *)hxc_l_levelView_h37960af8bef4;
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n1835 = (*hxc_l_levelView_h37960af8bef4).hxc_levelPresentation;
                  hxc_l_gc_roots[596] = (const void *)hxc_l_tmp_class_field_load_result_n1835;
                  if (hxc_l_tmp_class_field_load_result_n1835 == NULL)
                  {
                    abort();
                  }
                  int32_t hxc_l_tmp_class_field_load_result_n1836 = (*hxc_l_tmp_class_field_load_result_n1835).hxc_environmentSunZValue;
                  hxc_l_gc_roots[597] = (const void *)hxc_l_levelView_h37960af8bef4;
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n1838 = (*hxc_l_levelView_h37960af8bef4).hxc_levelPresentation;
                  hxc_l_gc_roots[598] = (const void *)hxc_l_tmp_class_field_load_result_n1838;
                  if (hxc_l_tmp_class_field_load_result_n1838 == NULL)
                  {
                    abort();
                  }
                  int32_t hxc_l_tmp_class_field_load_result_n1839 = (*hxc_l_tmp_class_field_load_result_n1838).hxc_environmentSunRadiusMilliValue;
                  hxc_l_gc_roots[599] = (const void *)hxc_l_levelView_h37960af8bef4;
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n1841 = (*hxc_l_levelView_h37960af8bef4).hxc_levelPresentation;
                  hxc_l_gc_roots[600] = (const void *)hxc_l_tmp_class_field_load_result_n1841;
                  if (hxc_l_tmp_class_field_load_result_n1841 == NULL)
                  {
                    abort();
                  }
                  int32_t hxc_l_tmp_class_field_load_result_n1842 = (*hxc_l_tmp_class_field_load_result_n1841).hxc_environmentCloudCountValue;
                  hxc_l_gc_roots[601] = (const void *)hxc_l_levelView_h37960af8bef4;
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n1844 = (*hxc_l_levelView_h37960af8bef4).hxc_levelPresentation;
                  hxc_l_gc_roots[602] = (const void *)hxc_l_tmp_class_field_load_result_n1844;
                  if (hxc_l_tmp_class_field_load_result_n1844 == NULL)
                  {
                    abort();
                  }
                  int32_t hxc_l_tmp_class_field_load_result_n1845 = (*hxc_l_tmp_class_field_load_result_n1844).hxc_environmentCloudSpeedMilliValue;
                  hxc_l_gc_roots[603] = (const void *)hxc_l_levelView_h37960af8bef4;
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n1847 = (*hxc_l_levelView_h37960af8bef4).hxc_levelPresentation;
                  hxc_l_gc_roots[604] = (const void *)hxc_l_tmp_class_field_load_result_n1847;
                  if (hxc_l_tmp_class_field_load_result_n1847 == NULL)
                  {
                    abort();
                  }
                  int32_t hxc_l_tmp_class_field_load_result_n1848 = (*hxc_l_tmp_class_field_load_result_n1847).hxc_environmentCloudSeedValue;
                  double hxc_l_tmp_load_result_n1849 = hxc_l_eyeX;
                  double hxc_l_tmp_load_result_n1850 = hxc_l_eyeY;
                  double hxc_l_tmp_load_result_n1851 = hxc_l_eyeZ;
                  hxc_caxecraft_app_CaxecraftApp_drawWorldSunAndClouds(hxc_l_tmp_class_field_load_result_n1827, hxc_l_tmp_class_field_load_result_n1830, hxc_l_tmp_class_field_load_result_n1833, hxc_l_tmp_class_field_load_result_n1836, hxc_l_tmp_class_field_load_result_n1839, hxc_l_tmp_class_field_load_result_n1842, hxc_l_tmp_class_field_load_result_n1845, hxc_l_tmp_class_field_load_result_n1848, hxc_l_tmp_load_result_n1849, hxc_l_tmp_load_result_n1850, hxc_l_tmp_load_result_n1851, (double)hxc_l_completedTicks * 0.05);
                  bool hxc_l_tmp_load_result_n1853 = hxc_l_portalVisible;
                  int32_t hxc_l_tmp_conditional_result_n554 = 0;
                  if (!hxc_l_tmp_load_result_n1853)
                  {
                    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1854 = hxc_l_levelView_h37960af8bef4;
                    hxc_l_gc_roots[605] = (const void *)hxc_l_tmp_load_result_n1854;
                    if (hxc_l_tmp_load_result_n1854 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n1855 = (*hxc_l_tmp_load_result_n1854).hxc_levelPresentation;
                    hxc_l_gc_roots[606] = (const void *)hxc_l_tmp_class_field_load_result_n1855;
                    if (hxc_l_tmp_class_field_load_result_n1855 == NULL)
                    {
                      abort();
                    }
                    int32_t hxc_l_tmp_class_field_load_result_n1856 = (*hxc_l_tmp_class_field_load_result_n1855).hxc_environmentHorizonMaskValue;
                    hxc_l_tmp_conditional_result_n554 = hxc_l_tmp_class_field_load_result_n1856;
                  }
                  else
                  {
                    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1857 = hxc_l_levelView_h37960af8bef4;
                    hxc_l_gc_roots[607] = (const void *)hxc_l_tmp_load_result_n1857;
                    if (hxc_l_tmp_load_result_n1857 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n1858 = (*hxc_l_tmp_load_result_n1857).hxc_levelPresentation;
                    hxc_l_gc_roots[608] = (const void *)hxc_l_tmp_class_field_load_result_n1858;
                    if (hxc_l_tmp_class_field_load_result_n1858 == NULL)
                    {
                      abort();
                    }
                    int32_t hxc_l_tmp_class_field_load_result_n1859 = (*hxc_l_tmp_class_field_load_result_n1858).hxc_environmentHorizonMaskValue;
                    struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_tmp_load_result_n1860 = hxc_l_portal_h9ec8b7509e7f;
                    hxc_l_gc_roots[609] = (const void *)hxc_l_tmp_load_result_n1860;
                    if (hxc_l_tmp_load_result_n1860 == NULL)
                    {
                      abort();
                    }
                    int32_t hxc_l_tmp_class_field_load_result_n1861 = (*hxc_l_tmp_load_result_n1860).hxc_sourceEdgeMaskValue;
                    hxc_l_tmp_conditional_result_n554 = hxc_i32_bit_and(hxc_l_tmp_class_field_load_result_n1859, hxc_i32_bit_not(hxc_l_tmp_class_field_load_result_n1861));
                  }
                  int32_t hxc_l_horizonMask = hxc_l_tmp_conditional_result_n554;
                  if (hxc_l_self == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_app_DistantHorizonRenderer *hxc_l_tmp_owned_class_field_address_n1863 = &(*hxc_l_self).hxc_distantHorizonRenderer;
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1864 = hxc_l_levelView_h37960af8bef4;
                  hxc_l_gc_roots[610] = (const void *)hxc_l_tmp_load_result_n1864;
                  if (hxc_l_tmp_load_result_n1864 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n1865 = (*hxc_l_tmp_load_result_n1864).hxc_levelPresentation;
                  hxc_l_gc_roots[611] = (const void *)hxc_l_tmp_class_field_load_result_n1865;
                  if (hxc_l_tmp_class_field_load_result_n1865 == NULL)
                  {
                    abort();
                  }
                  int32_t hxc_l_tmp_class_field_load_result_n1866 = (*hxc_l_tmp_class_field_load_result_n1865).hxc_worldWidth;
                  (*hxc_l_tmp_owned_class_field_address_n1863).hxc_descriptorValue = hxc_i32_bit_or(hxc_l_tmp_class_field_load_result_n1866, hxc_i32_shift_left_masked(hxc_l_horizonMask, 8));
                  if (hxc_l_self == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_app_DistantHorizonRenderer *hxc_l_tmp_owned_class_field_address_n1868 = &(*hxc_l_self).hxc_distantHorizonRenderer;
                  struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1869 = hxc_l_session;
                  hxc_l_gc_roots[612] = (const void *)hxc_l_tmp_load_result_n1869;
                  if (hxc_l_tmp_load_result_n1869 == NULL)
                  {
                    abort();
                  }
                  size_t hxc_l_tmp_length_n1871;
                  const uint8_t *hxc_l_tmp_instance_call_result_n1870 = hxc_caxecraft_domain_GameSession_worldView(hxc_l_tmp_load_result_n1869, &hxc_l_tmp_length_n1871);
                  struct Texture hxc_l_tmp_load_result_n1872 = hxc_l_terrainTexture;
                  bool hxc_l_tmp_load_result_n1873 = hxc_l_terrainTextureReady;
                  struct Texture hxc_l_tmp_load_result_n1874 = hxc_l_adventureTerrainTexture;
                  bool hxc_l_tmp_load_result_n1875 = hxc_l_adventureTerrainTextureReady;
                  hxc_l_gc_roots[613] = (const void *)hxc_l_levelView_h37960af8bef4;
                  int32_t hxc_l_tmp_class_field_load_result_n1877 = (*hxc_l_levelView_h37960af8bef4).hxc_waterCell;
                  hxc_caxecraft_app_DistantHorizonRenderer_draw(hxc_l_tmp_owned_class_field_address_n1868, hxc_l_tmp_instance_call_result_n1870, hxc_l_tmp_length_n1871, hxc_l_tmp_load_result_n1872, hxc_l_tmp_load_result_n1873, hxc_l_tmp_load_result_n1874, hxc_l_tmp_load_result_n1875, hxc_l_tmp_class_field_load_result_n1877);
                }
                if (hxc_l_portalVisible)
                {
                  hxc_l_gc_roots[614] = (const void *)hxc_l_portal_h9ec8b7509e7f;
                  struct hxc_caxecraft_app_StagedPlayableLevel *hxc_l_tmp_class_field_load_result_n1880 = (*hxc_l_portal_h9ec8b7509e7f).hxc_stagedValue;
                  hxc_l_gc_roots[615] = (const void *)hxc_l_tmp_class_field_load_result_n1880;
                  struct hxc_caxecraft_app_StagedPlayableLevel *hxc_l_preview_h12995226dacb = hxc_l_tmp_class_field_load_result_n1880;
                  if (hxc_l_self == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_app_TerrainRenderer *hxc_l_tmp_owned_class_field_address_n1881 = &(*hxc_l_self).hxc_portalTerrainRenderer;
                  struct hxc_caxecraft_app_StagedPlayableLevel *hxc_l_tmp_load_result_n1882 = hxc_l_preview_h12995226dacb;
                  hxc_l_gc_roots[616] = (const void *)hxc_l_tmp_load_result_n1882;
                  if (hxc_l_tmp_load_result_n1882 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_class_field_load_result_n1883 = (*hxc_l_tmp_load_result_n1882).hxc_stagedView;
                  hxc_l_gc_roots[617] = (const void *)hxc_l_tmp_class_field_load_result_n1883;
                  if (hxc_l_tmp_class_field_load_result_n1883 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_LoadedContentGeneration *hxc_l_tmp_class_field_load_result_n1884 = (*hxc_l_tmp_class_field_load_result_n1883).hxc_loadedGeneration;
                  hxc_l_gc_roots[618] = (const void *)hxc_l_tmp_class_field_load_result_n1884;
                  if (hxc_l_tmp_class_field_load_result_n1884 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_class_field_load_result_n1885 = (*hxc_l_tmp_class_field_load_result_n1884).hxc_ownedSession;
                  hxc_l_gc_roots[619] = (const void *)hxc_l_tmp_class_field_load_result_n1885;
                  if (hxc_l_tmp_class_field_load_result_n1885 == NULL)
                  {
                    abort();
                  }
                  size_t hxc_l_tmp_length_n1887;
                  const uint8_t *hxc_l_tmp_instance_call_result_n1886 = hxc_caxecraft_domain_GameSession_worldView(hxc_l_tmp_class_field_load_result_n1885, &hxc_l_tmp_length_n1887);
                  struct Texture hxc_l_tmp_load_result_n1888 = hxc_l_terrainTexture;
                  bool hxc_l_tmp_load_result_n1889 = hxc_l_terrainTextureReady;
                  struct Texture hxc_l_tmp_load_result_n1890 = hxc_l_adventureTerrainTexture;
                  bool hxc_l_tmp_load_result_n1891 = hxc_l_adventureTerrainTextureReady;
                  double hxc_l_tmp_record_field_load_result_n1892 = hxc_l_renderPosition.hxc_x;
                  double hxc_l_tmp_record_field_load_result_n1893 = hxc_l_renderPosition.hxc_z;
                  hxc_l_gc_roots[620] = (const void *)hxc_l_portal_h9ec8b7509e7f;
                  double hxc_l_tmp_class_field_load_result_n1895 = (*hxc_l_portal_h9ec8b7509e7f).hxc_offsetXValue;
                  hxc_l_gc_roots[621] = (const void *)hxc_l_portal_h9ec8b7509e7f;
                  double hxc_l_tmp_class_field_load_result_n1897 = (*hxc_l_portal_h9ec8b7509e7f).hxc_offsetYValue;
                  hxc_l_gc_roots[622] = (const void *)hxc_l_portal_h9ec8b7509e7f;
                  double hxc_l_tmp_class_field_load_result_n1899 = (*hxc_l_portal_h9ec8b7509e7f).hxc_offsetZValue;
                  hxc_caxecraft_app_TerrainRenderer_drawTranslated(hxc_l_tmp_owned_class_field_address_n1881, hxc_l_tmp_instance_call_result_n1886, hxc_l_tmp_length_n1887, hxc_l_tmp_load_result_n1888, hxc_l_tmp_load_result_n1889, hxc_l_tmp_load_result_n1890, hxc_l_tmp_load_result_n1891, hxc_l_tmp_record_field_load_result_n1892, hxc_l_tmp_record_field_load_result_n1893, hxc_l_tmp_class_field_load_result_n1895, hxc_l_tmp_class_field_load_result_n1897, hxc_l_tmp_class_field_load_result_n1899);
                }
                if (hxc_l_self == NULL)
                {
                  abort();
                }
                struct hxc_caxecraft_app_TerrainRenderer *hxc_l_tmp_owned_class_field_address_n1900 = &(*hxc_l_self).hxc_terrainRenderer;
                struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1901 = hxc_l_session;
                hxc_l_gc_roots[623] = (const void *)hxc_l_tmp_load_result_n1901;
                if (hxc_l_tmp_load_result_n1901 == NULL)
                {
                  abort();
                }
                size_t hxc_l_tmp_length_n1903;
                const uint8_t *hxc_l_tmp_instance_call_result_n1902 = hxc_caxecraft_domain_GameSession_worldView(hxc_l_tmp_load_result_n1901, &hxc_l_tmp_length_n1903);
                struct Texture hxc_l_tmp_load_result_n1904 = hxc_l_terrainTexture;
                bool hxc_l_tmp_load_result_n1905 = hxc_l_terrainTextureReady;
                struct Texture hxc_l_tmp_load_result_n1906 = hxc_l_adventureTerrainTexture;
                bool hxc_l_tmp_load_result_n1907 = hxc_l_adventureTerrainTextureReady;
                double hxc_l_tmp_record_field_load_result_n1908 = hxc_l_renderPosition.hxc_x;
                struct hxc_caxecraft_app_TerrainRenderCounters hxc_l_tmp_instance_call_result_n1910 = hxc_caxecraft_app_TerrainRenderer_draw(hxc_l_tmp_owned_class_field_address_n1900, hxc_l_tmp_instance_call_result_n1902, hxc_l_tmp_length_n1903, hxc_l_tmp_load_result_n1904, hxc_l_tmp_load_result_n1905, hxc_l_tmp_load_result_n1906, hxc_l_tmp_load_result_n1907, hxc_l_tmp_record_field_load_result_n1908, hxc_l_renderPosition.hxc_z);
                struct hxc_caxecraft_app_TerrainRenderCounters hxc_l_renderCounters = hxc_l_tmp_instance_call_result_n1910;
                if (hxc_l_portalVisible)
                {
                  hxc_l_gc_roots[624] = (const void *)hxc_l_portal_h9ec8b7509e7f;
                  struct hxc_caxecraft_app_StagedPlayableLevel *hxc_l_tmp_class_field_load_result_n1913 = (*hxc_l_portal_h9ec8b7509e7f).hxc_stagedValue;
                  hxc_l_gc_roots[625] = (const void *)hxc_l_tmp_class_field_load_result_n1913;
                  struct hxc_caxecraft_app_StagedPlayableLevel *hxc_l_preview_h4028820911a1 = hxc_l_tmp_class_field_load_result_n1913;
                  if (hxc_l_self == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_app_WaterRenderer *hxc_l_tmp_owned_class_field_address_n1914 = &(*hxc_l_self).hxc_portalWaterRenderer;
                  struct hxc_caxecraft_app_StagedPlayableLevel *hxc_l_tmp_load_result_n1915 = hxc_l_preview_h4028820911a1;
                  hxc_l_gc_roots[626] = (const void *)hxc_l_tmp_load_result_n1915;
                  if (hxc_l_tmp_load_result_n1915 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_class_field_load_result_n1916 = (*hxc_l_tmp_load_result_n1915).hxc_stagedView;
                  hxc_l_gc_roots[627] = (const void *)hxc_l_tmp_class_field_load_result_n1916;
                  if (hxc_l_tmp_class_field_load_result_n1916 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_LoadedContentGeneration *hxc_l_tmp_class_field_load_result_n1917 = (*hxc_l_tmp_class_field_load_result_n1916).hxc_loadedGeneration;
                  hxc_l_gc_roots[628] = (const void *)hxc_l_tmp_class_field_load_result_n1917;
                  if (hxc_l_tmp_class_field_load_result_n1917 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_class_field_load_result_n1918 = (*hxc_l_tmp_class_field_load_result_n1917).hxc_ownedSession;
                  hxc_l_gc_roots[629] = (const void *)hxc_l_tmp_class_field_load_result_n1918;
                  if (hxc_l_tmp_class_field_load_result_n1918 == NULL)
                  {
                    abort();
                  }
                  size_t hxc_l_tmp_length_n1920;
                  const uint8_t *hxc_l_tmp_instance_call_result_n1919 = hxc_caxecraft_domain_GameSession_worldView(hxc_l_tmp_class_field_load_result_n1918, &hxc_l_tmp_length_n1920);
                  struct Texture hxc_l_tmp_load_result_n1921 = hxc_l_terrainTexture;
                  bool hxc_l_tmp_load_result_n1922 = hxc_l_terrainTextureReady;
                  hxc_l_gc_roots[630] = (const void *)hxc_l_preview_h4028820911a1;
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_class_field_load_result_n1924 = (*hxc_l_preview_h4028820911a1).hxc_stagedView;
                  hxc_l_gc_roots[631] = (const void *)hxc_l_tmp_class_field_load_result_n1924;
                  if (hxc_l_tmp_class_field_load_result_n1924 == NULL)
                  {
                    abort();
                  }
                  int32_t hxc_l_tmp_class_field_load_result_n1925 = (*hxc_l_tmp_class_field_load_result_n1924).hxc_waterCell;
                  double hxc_l_tmp_load_result_n1926 = hxc_l_eyeX;
                  double hxc_l_tmp_load_result_n1927 = hxc_l_eyeY;
                  double hxc_l_tmp_load_result_n1928 = hxc_l_eyeZ;
                  hxc_l_gc_roots[632] = (const void *)hxc_l_portal_h9ec8b7509e7f;
                  double hxc_l_tmp_class_field_load_result_n1930 = (*hxc_l_portal_h9ec8b7509e7f).hxc_offsetXValue;
                  hxc_l_gc_roots[633] = (const void *)hxc_l_portal_h9ec8b7509e7f;
                  double hxc_l_tmp_class_field_load_result_n1932 = (*hxc_l_portal_h9ec8b7509e7f).hxc_offsetYValue;
                  hxc_l_gc_roots[634] = (const void *)hxc_l_portal_h9ec8b7509e7f;
                  double hxc_l_tmp_class_field_load_result_n1934 = (*hxc_l_portal_h9ec8b7509e7f).hxc_offsetZValue;
                  hxc_caxecraft_app_WaterRenderer_drawTranslated(hxc_l_tmp_owned_class_field_address_n1914, hxc_l_tmp_instance_call_result_n1919, hxc_l_tmp_length_n1920, hxc_l_tmp_load_result_n1921, hxc_l_tmp_load_result_n1922, hxc_l_tmp_class_field_load_result_n1925, hxc_l_tmp_load_result_n1926, hxc_l_tmp_load_result_n1927, hxc_l_tmp_load_result_n1928, hxc_l_tmp_class_field_load_result_n1930, hxc_l_tmp_class_field_load_result_n1932, hxc_l_tmp_class_field_load_result_n1934);
                }
                if (hxc_l_self == NULL)
                {
                  abort();
                }
                struct hxc_caxecraft_app_WaterRenderer *hxc_l_tmp_owned_class_field_address_n1935 = &(*hxc_l_self).hxc_waterRenderer;
                struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1936 = hxc_l_session;
                hxc_l_gc_roots[635] = (const void *)hxc_l_tmp_load_result_n1936;
                if (hxc_l_tmp_load_result_n1936 == NULL)
                {
                  abort();
                }
                size_t hxc_l_tmp_length_n1938;
                const uint8_t *hxc_l_tmp_instance_call_result_n1937 = hxc_caxecraft_domain_GameSession_worldView(hxc_l_tmp_load_result_n1936, &hxc_l_tmp_length_n1938);
                struct Texture hxc_l_tmp_load_result_n1939 = hxc_l_terrainTexture;
                bool hxc_l_tmp_load_result_n1940 = hxc_l_terrainTextureReady;
                struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1941 = hxc_l_levelView_h37960af8bef4;
                hxc_l_gc_roots[636] = (const void *)hxc_l_tmp_load_result_n1941;
                if (hxc_l_tmp_load_result_n1941 == NULL)
                {
                  abort();
                }
                int32_t hxc_l_tmp_class_field_load_result_n1942 = (*hxc_l_tmp_load_result_n1941).hxc_waterCell;
                double hxc_l_tmp_load_result_n1943 = hxc_l_eyeX;
                double hxc_l_tmp_load_result_n1944 = hxc_l_eyeY;
                struct hxc_caxecraft_app_WaterRenderCounters hxc_l_tmp_instance_call_result_n1946 = hxc_caxecraft_app_WaterRenderer_draw(hxc_l_tmp_owned_class_field_address_n1935, hxc_l_tmp_instance_call_result_n1937, hxc_l_tmp_length_n1938, hxc_l_tmp_load_result_n1939, hxc_l_tmp_load_result_n1940, hxc_l_tmp_class_field_load_result_n1942, hxc_l_tmp_load_result_n1943, hxc_l_tmp_load_result_n1944, hxc_l_eyeZ);
                struct hxc_caxecraft_app_WaterRenderCounters hxc_l_waterCounters = hxc_l_tmp_instance_call_result_n1946;
                int32_t hxc_l_tmp_record_field_load_result_n1947 = hxc_l_renderCounters.hxc_visible;
                int32_t hxc_l_totalVisible = hxc_i32_add_wrapping(hxc_l_tmp_record_field_load_result_n1947, hxc_l_waterCounters.hxc_visible);
                int32_t hxc_l_tmp_record_field_load_result_n1949 = hxc_l_renderCounters.hxc_drawCalls;
                int32_t hxc_l_totalDrawCalls = hxc_i32_add_wrapping(hxc_l_tmp_record_field_load_result_n1949, hxc_l_waterCounters.hxc_drawCalls);
                struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n1951 = hxc_l_contentRegistry;
                hxc_l_gc_roots[637] = (const void *)hxc_l_tmp_load_result_n1951;
                struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1952 = hxc_l_session;
                hxc_l_gc_roots[638] = (const void *)hxc_l_tmp_load_result_n1952;
                struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1953 = hxc_l_levelView_h37960af8bef4;
                hxc_l_gc_roots[639] = (const void *)hxc_l_tmp_load_result_n1953;
                struct Texture hxc_l_tmp_load_result_n1954 = hxc_l_entityTexture;
                bool hxc_l_tmp_load_result_n1955 = hxc_l_entityTextureReady;
                struct Texture hxc_l_tmp_load_result_n1956 = hxc_l_itemTexture;
                bool hxc_l_tmp_load_result_n1957 = hxc_l_itemTextureReady;
                struct Texture hxc_l_tmp_load_result_n1958 = hxc_l_adventureItemTexture;
                bool hxc_l_tmp_load_result_n1959 = hxc_l_adventureItemTextureReady;
                struct Texture hxc_l_tmp_load_result_n1960 = hxc_l_terrainTexture;
                bool hxc_l_tmp_load_result_n1961 = hxc_l_terrainTextureReady;
                struct hxc_caxecraft_app_RuntimeTextureAtlasCatalog *hxc_l_tmp_load_result_n1962 = hxc_l_runtimeTextures;
                hxc_l_gc_roots[640] = (const void *)hxc_l_tmp_load_result_n1962;
                struct hxc_caxecraft_app_RuntimeVoxelModelCatalog *hxc_l_tmp_load_result_n1963 = hxc_l_runtimeModels;
                hxc_l_gc_roots[641] = (const void *)hxc_l_tmp_load_result_n1963;
                struct hxc_caxecraft_app_VoxelFrameAnimationPlayer *hxc_l_tmp_load_result_n1964 = hxc_l_modelAnimations;
                struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_load_result_n1965 = hxc_l_frameLevelOwner;
                hxc_l_gc_roots[642] = (const void *)hxc_l_tmp_load_result_n1965;
                if (hxc_l_tmp_load_result_n1965 == NULL)
                {
                  abort();
                }
                struct hxc_caxecraft_content_ActiveContent *hxc_l_tmp_class_field_load_result_n1966 = (*hxc_l_tmp_load_result_n1965).hxc_content;
                hxc_l_gc_roots[643] = (const void *)hxc_l_tmp_class_field_load_result_n1966;
                if (hxc_l_tmp_class_field_load_result_n1966 == NULL)
                {
                  abort();
                }
                struct hxc_caxecraft_content_LoadedContentGeneration *hxc_l_tmp_class_field_load_result_n1967 = (*hxc_l_tmp_class_field_load_result_n1966).hxc_active;
                hxc_l_gc_roots[644] = (const void *)hxc_l_tmp_class_field_load_result_n1967;
                if (hxc_l_tmp_class_field_load_result_n1967 == NULL)
                {
                  abort();
                }
                int32_t hxc_l_tmp_class_field_load_result_n1968 = (*hxc_l_tmp_class_field_load_result_n1967).hxc_generationIdValue;
                hxc_caxecraft_app_StatefulObjectRenderer_drawStatefulObjects(hxc_l_tmp_load_result_n1951, hxc_l_tmp_load_result_n1952, hxc_l_tmp_load_result_n1953, hxc_l_tmp_load_result_n1954, hxc_l_tmp_load_result_n1955, hxc_l_tmp_load_result_n1956, hxc_l_tmp_load_result_n1957, hxc_l_tmp_load_result_n1958, hxc_l_tmp_load_result_n1959, hxc_l_tmp_load_result_n1960, hxc_l_tmp_load_result_n1961, hxc_l_tmp_load_result_n1962, hxc_l_tmp_load_result_n1963, hxc_l_tmp_load_result_n1964, hxc_l_tmp_class_field_load_result_n1968, hxc_l_completedTicks);
                if (hxc_l_cameraView.hxc_avatarVisible)
                {
                  struct Camera3D hxc_l_tmp_load_result_n1971 = hxc_l_camera;
                  struct hxc_caxecraft_app_RuntimeTextureAtlasCatalog *hxc_l_tmp_load_result_n1972 = hxc_l_runtimeTextures;
                  hxc_l_gc_roots[645] = (const void *)hxc_l_tmp_load_result_n1972;
                  double hxc_l_tmp_record_field_load_result_n1973 = hxc_l_renderPosition.hxc_x;
                  double hxc_l_tmp_record_field_load_result_n1974 = hxc_l_renderPosition.hxc_y;
                  hxc_caxecraft_app_CaxecraftApp_drawPlayerAvatar(hxc_l_tmp_load_result_n1971, hxc_l_tmp_load_result_n1972, hxc_l_tmp_record_field_load_result_n1973, hxc_l_tmp_record_field_load_result_n1974, hxc_l_renderPosition.hxc_z);
                }
                struct Camera3D hxc_l_tmp_load_result_n1976 = hxc_l_camera;
                struct Texture hxc_l_tmp_load_result_n1977 = hxc_l_entityTexture;
                bool hxc_l_tmp_load_result_n1978 = hxc_l_entityTextureReady;
                struct hxc_caxecraft_app_RuntimeTextureAtlasCatalog *hxc_l_tmp_load_result_n1979 = hxc_l_runtimeTextures;
                hxc_l_gc_roots[646] = (const void *)hxc_l_tmp_load_result_n1979;
                struct hxc_array_ref *hxc_l_tmp_load_result_n1980 = hxc_l_dialogueActors;
                struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1981 = hxc_l_levelView_h37960af8bef4;
                hxc_l_gc_roots[647] = (const void *)hxc_l_tmp_load_result_n1981;
                struct hxc_array_ref *hxc_l_tmp_load_result_n1982 = hxc_l_enemies;
                hxc_caxecraft_app_CaxecraftApp_drawActors(hxc_l_tmp_load_result_n1976, hxc_l_tmp_load_result_n1977, hxc_l_tmp_load_result_n1978, hxc_l_tmp_load_result_n1979, hxc_l_tmp_load_result_n1980, hxc_l_tmp_load_result_n1981, hxc_l_tmp_load_result_n1982, hxc_l_itemDrops);
                struct Camera3D hxc_l_tmp_load_result_n1984 = hxc_l_camera;
                struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n1985 = hxc_l_contentRegistry;
                hxc_l_gc_roots[648] = (const void *)hxc_l_tmp_load_result_n1985;
                struct hxc_caxecraft_app_RuntimeTextureAtlasCatalog *hxc_l_tmp_load_result_n1986 = hxc_l_runtimeTextures;
                hxc_l_gc_roots[649] = (const void *)hxc_l_tmp_load_result_n1986;
                struct hxc_optional_caxecraft_domain_CompanionState hxc_l_tmp_record_field_load_result_n1987 = hxc_l_committedView.hxc_companion;
                double hxc_l_tmp_load_result_n1988 = hxc_l_lookX;
                double hxc_l_tmp_load_result_n1989 = hxc_l_lookZ;
                hxc_caxecraft_app_CompanionRenderer_drawCompanion(hxc_l_tmp_load_result_n1984, hxc_l_tmp_load_result_n1985, hxc_l_tmp_load_result_n1986, hxc_l_tmp_record_field_load_result_n1987, hxc_l_tmp_load_result_n1988, hxc_l_tmp_load_result_n1989, hxc_l_accumulator / 0.05);
                struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n1991 = hxc_l_contentRegistry;
                hxc_l_gc_roots[650] = (const void *)hxc_l_tmp_load_result_n1991;
                struct Camera3D hxc_l_tmp_load_result_n1992 = hxc_l_camera;
                struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1993 = hxc_l_session;
                hxc_l_gc_roots[651] = (const void *)hxc_l_tmp_load_result_n1993;
                if (hxc_l_tmp_load_result_n1993 == NULL)
                {
                  abort();
                }
                size_t hxc_l_tmp_length_n1995;
                const int32_t *hxc_l_tmp_instance_call_result_n1994 = hxc_caxecraft_domain_GameSession_authoredItemsView(hxc_l_tmp_load_result_n1993, &hxc_l_tmp_length_n1995);
                struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1996 = hxc_l_levelView_h37960af8bef4;
                hxc_l_gc_roots[652] = (const void *)hxc_l_tmp_load_result_n1996;
                struct Texture hxc_l_tmp_load_result_n1997 = hxc_l_itemTexture;
                bool hxc_l_tmp_load_result_n1998 = hxc_l_itemTextureReady;
                struct Texture hxc_l_tmp_load_result_n1999 = hxc_l_adventureItemTexture;
                bool hxc_l_tmp_load_result_n2000 = hxc_l_adventureItemTextureReady;
                hxc_l_gc_roots[653] = (const void *)hxc_l_runtimeTextures;
                hxc_caxecraft_app_AuthoredItemRenderer_drawWorldItems(hxc_l_tmp_load_result_n1991, hxc_l_tmp_load_result_n1992, hxc_l_tmp_instance_call_result_n1994, hxc_l_tmp_length_n1995, hxc_l_tmp_load_result_n1996, hxc_l_tmp_load_result_n1997, hxc_l_tmp_load_result_n1998, hxc_l_tmp_load_result_n1999, hxc_l_tmp_load_result_n2000, hxc_l_runtimeTextures);
                struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n2002 = hxc_l_contentRegistry;
                hxc_l_gc_roots[654] = (const void *)hxc_l_tmp_load_result_n2002;
                struct Camera3D hxc_l_tmp_load_result_n2003 = hxc_l_camera;
                struct hxc_array_ref *hxc_l_tmp_load_result_n2004 = hxc_l_itemDrops;
                struct Texture hxc_l_tmp_load_result_n2005 = hxc_l_itemTexture;
                bool hxc_l_tmp_load_result_n2006 = hxc_l_itemTextureReady;
                struct Texture hxc_l_tmp_load_result_n2007 = hxc_l_adventureItemTexture;
                bool hxc_l_tmp_load_result_n2008 = hxc_l_adventureItemTextureReady;
                hxc_l_gc_roots[655] = (const void *)hxc_l_runtimeTextures;
                hxc_caxecraft_app_AuthoredItemRenderer_drawItemDrops(hxc_l_tmp_load_result_n2002, hxc_l_tmp_load_result_n2003, hxc_l_tmp_load_result_n2004, hxc_l_tmp_load_result_n2005, hxc_l_tmp_load_result_n2006, hxc_l_tmp_load_result_n2007, hxc_l_tmp_load_result_n2008, hxc_l_runtimeTextures);
                if (hxc_l_hit.hxc_hit)
                {
                  double hxc_l_y_hff588ffd689d = (double)hxc_l_hit.hxc_cellY + 0.5;
                  double hxc_l_z_h07533bcb0df0 = (double)hxc_l_hit.hxc_cellZ + 0.5;
                  int32_t hxc_l_tmp_record_field_load_result_n2013 = hxc_l_hit.hxc_cellX;
                  double hxc_l_tmp_load_result_n2014 = hxc_l_y_hff588ffd689d;
                  DrawCubeWires((struct Vector3){ .x = (float)((double)hxc_l_tmp_record_field_load_result_n2013 + 0.5), .y = (float)hxc_l_tmp_load_result_n2014, .z = (float)hxc_l_z_h07533bcb0df0 }, (float)1.04, (float)1.04, (float)1.04, (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 });
                }
                EndMode3D();
                if (hxc_l_cameraWaterBlend > 0.0)
                {
                  int32_t hxc_l_overlayAlpha = hxc_f64_to_i32_saturating(105.0 * hxc_l_cameraWaterBlend);
                  int32_t hxc_l_tmp_native_call_result_n2020 = GetScreenWidth();
                  int32_t hxc_l_width_h7177cf3b8bb6 = (int32_t)hxc_l_tmp_native_call_result_n2020;
                  int32_t hxc_l_tmp_native_call_result_n2021 = GetScreenHeight();
                  int32_t hxc_l_height_he6367ea6675f = (int32_t)hxc_l_tmp_native_call_result_n2021;
                  uint8_t hxc_l_red_h919cb4565089 = (uint8_t)31;
                  uint8_t hxc_l_green_h9de9a0d6aa3b = (uint8_t)115;
                  uint8_t hxc_l_blue_hcc1852602693 = (uint8_t)154;
                  int32_t hxc_l_tmp_load_result_n2022 = hxc_l_overlayAlpha;
                  int32_t hxc_l_tmp_conditional_result_n570 = 0;
                  if (hxc_l_tmp_load_result_n2022 < 0)
                  {
                    hxc_l_tmp_conditional_result_n570 = 0;
                  }
                  else
                  {
                    int32_t hxc_l_tmp_load_result_n2023 = hxc_l_overlayAlpha;
                    int32_t hxc_l_tmp_conditional_result_n571 = 0;
                    if (hxc_l_tmp_load_result_n2023 > 255)
                    {
                      hxc_l_tmp_conditional_result_n571 = 255;
                    }
                    else
                    {
                      hxc_l_tmp_conditional_result_n571 = hxc_l_overlayAlpha;
                    }
                    hxc_l_tmp_conditional_result_n570 = hxc_l_tmp_conditional_result_n571;
                  }
                  uint8_t hxc_l_alpha_hd788f51bba0c = (uint8_t)hxc_l_tmp_conditional_result_n570;
                  uint8_t hxc_l_tmp_load_result_n2027 = hxc_l_red_h919cb4565089;
                  uint8_t hxc_l_tmp_load_result_n2028 = hxc_l_green_h9de9a0d6aa3b;
                  uint8_t hxc_l_tmp_load_result_n2029 = hxc_l_blue_hcc1852602693;
                  struct Color hxc_l_this1_h738c2f6d96ed = (struct Color){ .r = hxc_l_tmp_load_result_n2027, .g = hxc_l_tmp_load_result_n2028, .b = hxc_l_tmp_load_result_n2029, .a = hxc_l_alpha_hd788f51bba0c };
                  int32_t hxc_l_tmp_load_result_n2032 = hxc_l_width_h7177cf3b8bb6;
                  int32_t hxc_l_tmp_load_result_n2033 = hxc_l_height_he6367ea6675f;
                  DrawRectangle((int32_t)0, (int32_t)0, (int32_t)hxc_l_tmp_load_result_n2032, (int32_t)hxc_l_tmp_load_result_n2033, hxc_l_this1_h738c2f6d96ed);
                }
                struct hxc_optional_caxecraft_app_ConversationState hxc_l_tmp_load_result_n2035 = hxc_l_conversation;
                bool hxc_l_tmp_short_circuit_result_n574 = !hxc_l_tmp_load_result_n2035.hxc_has_value;
                if (!!hxc_l_tmp_load_result_n2035.hxc_has_value)
                {
                  bool hxc_l_tmp_string_null_equality_result_n575 = hxc_l_activeDialogue.data == NULL;
                  hxc_l_tmp_short_circuit_result_n574 = hxc_l_tmp_string_null_equality_result_n575;
                }
                bool hxc_l_tmp_short_circuit_load_result_n2038 = hxc_l_tmp_short_circuit_result_n574;
                hxc_string hxc_l_tmp_conditional_managed_result_n576 = { 0 };
                if (hxc_l_tmp_short_circuit_load_result_n2038)
                {
                  hxc_l_tmp_conditional_managed_result_n576 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                  if (hxc_string_retain(hxc_l_tmp_conditional_managed_result_n576) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                }
                else
                {
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2039 = hxc_l_levelView_h37960af8bef4;
                  hxc_l_gc_roots[656] = (const void *)hxc_l_tmp_load_result_n2039;
                  if (hxc_l_tmp_load_result_n2039 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2040 = (*hxc_l_tmp_load_result_n2039).hxc_levelPresentation;
                  hxc_l_gc_roots[657] = (const void *)hxc_l_tmp_class_field_load_result_n2040;
                  if (hxc_l_tmp_class_field_load_result_n2040 == NULL)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_load_result_n2041 = hxc_l_activeDialogue;
                  struct hxc_optional_caxecraft_app_ConversationState hxc_l_tmp_load_result_n2042 = hxc_l_conversation;
                  if (!hxc_l_tmp_load_result_n2042.hxc_has_value)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_instance_call_result_n2045 = hxc_caxecraft_content_RuntimeLevelPresentation_dialogueSpeaker(hxc_l_tmp_class_field_load_result_n2040, hxc_l_tmp_load_result_n2041, hxc_l_tmp_load_result_n2042.hxc_value.hxc_lineIndex);
                  hxc_l_tmp_conditional_managed_result_n576 = hxc_l_tmp_instance_call_result_n2045;
                }
                hxc_string hxc_l_tmp_conditional_managed_move_result_n2046 = hxc_l_tmp_conditional_managed_result_n576;
                hxc_l_conversationSpeaker = hxc_l_tmp_conditional_managed_move_result_n2046;
                double hxc_l_tmp_record_field_x_n578 = hxc_l_character.hxc_body.hxc_x;
                double hxc_l_tmp_record_field_z_n579 = hxc_l_character.hxc_body.hxc_z;
                struct hxc_caxecraft_domain_VitalsState hxc_l_tmp_record_field_vitals_n580 = hxc_l_character.hxc_vitals;
                struct hxc_optional_caxecraft_domain_AquaticEquipment hxc_l_tmp_load_result_n2050 = hxc_l_wornEquipment;
                int32_t hxc_l_tmp_conditional_result_n581 = 0;
                if (!hxc_l_tmp_load_result_n2050.hxc_has_value)
                {
                  hxc_l_tmp_conditional_result_n581 = -1;
                }
                else
                {
                  struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n2051 = hxc_l_contentRegistry;
                  hxc_l_gc_roots[658] = (const void *)hxc_l_tmp_load_result_n2051;
                  if (hxc_l_tmp_load_result_n2051 == NULL)
                  {
                    abort();
                  }
                  struct hxc_optional_caxecraft_domain_AquaticEquipment hxc_l_tmp_load_result_n2052 = hxc_l_wornEquipment;
                  if (!hxc_l_tmp_load_result_n2052.hxc_has_value)
                  {
                    abort();
                  }
                  int32_t hxc_l_tmp_instance_call_result_n2055 = hxc_caxecraft_content_RuntimeContentRegistry_itemStorageCode(hxc_l_tmp_load_result_n2051, hxc_l_tmp_load_result_n2052.hxc_value.hxc_item);
                  hxc_l_tmp_conditional_result_n581 = hxc_l_tmp_instance_call_result_n2055;
                }
                int32_t hxc_l_tmp_conditional_load_result_n2056 = hxc_l_tmp_conditional_result_n581;
                int32_t hxc_l_tmp_load_result_n2057 = hxc_l_aquaticEquipmentFrames;
                bool hxc_l_tmp_record_field_load_result_n2058 = hxc_l_character.hxc_aquatic.hxc_headSubmerged;
                int32_t hxc_l_tmp_record_field_load_result_n2059 = hxc_l_character.hxc_aquatic.hxc_breathTicks;
                int32_t hxc_l_tmp_record_field_load_result_n2060 = hxc_l_character.hxc_aquaticProfile.hxc_maximumBreathTicks;
                struct hxc_caxecraft_domain_VitalsState hxc_l_tmp_record_field_vitals_load_result_n2061 = hxc_l_tmp_record_field_vitals_n580;
                double hxc_l_tmp_record_field_x_load_result_n2062 = hxc_l_tmp_record_field_x_n578;
                struct hxc_caxecraft_app_HudCharacterView hxc_l_hudView_h26a9d94cf0ea = (struct hxc_caxecraft_app_HudCharacterView){ .hxc_aquaticEquipmentCode = hxc_l_tmp_conditional_load_result_n2056, .hxc_aquaticEquipmentVisible = hxc_l_tmp_load_result_n2057 > 0, .hxc_breathTicks = hxc_l_tmp_record_field_load_result_n2059, .hxc_headSubmerged = hxc_l_tmp_record_field_load_result_n2058, .hxc_maximumBreathTicks = hxc_l_tmp_record_field_load_result_n2060, .hxc_vitals = hxc_l_tmp_record_field_vitals_load_result_n2061, .hxc_x = hxc_l_tmp_record_field_x_load_result_n2062, .hxc_z = hxc_l_tmp_record_field_z_n579 };
                bool hxc_l_hudView1 = hxc_l_placementBlockedFrames > 0;
                bool hxc_l_hudView2 = hxc_l_strikeHitFrames > 0;
                bool hxc_l_hudView3 = hxc_l_enemyDefeatedFrames > 0;
                bool hxc_l_hudView4 = hxc_l_enemyAttackFrames > 0;
                bool hxc_l_hudView5 = hxc_l_pickupFrames > 0;
                bool hxc_l_hudView6 = hxc_l_recoveryFeedbackFrames > 0;
                struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2071 = hxc_l_levelView_h37960af8bef4;
                hxc_l_gc_roots[659] = (const void *)hxc_l_tmp_load_result_n2071;
                if (hxc_l_tmp_load_result_n2071 == NULL)
                {
                  abort();
                }
                struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2072 = (*hxc_l_tmp_load_result_n2071).hxc_levelPresentation;
                hxc_l_gc_roots[660] = (const void *)hxc_l_tmp_class_field_load_result_n2072;
                struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_levelView1_ha05b2190ed1d = hxc_l_tmp_class_field_load_result_n2072;
                hxc_string hxc_l_hudView7_h99839ea2c812 = { 0 };
                switch (hxc_l_locale) {
                  case 0:
                    {
                      hxc_l_hudView7_h99839ea2c812 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                      if (hxc_string_retain(hxc_l_hudView7_h99839ea2c812) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      break;
                    }
                  case 1:
                    {
                      hxc_l_hudView7_h99839ea2c812 = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                      if (hxc_string_retain(hxc_l_hudView7_h99839ea2c812) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      break;
                    }
                  default:
                    {
                      hxc_l_hudView7_h99839ea2c812 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                      if (hxc_string_retain(hxc_l_hudView7_h99839ea2c812) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      break;
                    }
                }
                hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n2074 = hxc_l_hudView7_h99839ea2c812;
                hxc_l_tmp_managed_flow_owner_n590 = hxc_l_tmp_managed_flow_carrier_move_result_n2074;
                struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n2075 = hxc_l_levelView1_ha05b2190ed1d;
                hxc_l_gc_roots[661] = (const void *)hxc_l_tmp_load_result_n2075;
                if (hxc_l_tmp_load_result_n2075 == NULL)
                {
                  abort();
                }
                hxc_string hxc_l_tmp_load_result_n2076 = hxc_l_conversationSpeaker;
                hxc_string hxc_l_tmp_instance_call_result_n2078 = hxc_caxecraft_content_RuntimeLevelPresentation_speakerName(hxc_l_tmp_load_result_n2075, hxc_l_tmp_load_result_n2076, hxc_l_tmp_managed_flow_owner_n590);
                hxc_l_hudView7_ha84f71d90214 = hxc_l_tmp_instance_call_result_n2078;
                struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2079 = hxc_l_levelView_h37960af8bef4;
                hxc_l_gc_roots[662] = (const void *)hxc_l_tmp_load_result_n2079;
                if (hxc_l_tmp_load_result_n2079 == NULL)
                {
                  abort();
                }
                hxc_string hxc_l_tmp_instance_call_result_n2081 = hxc_caxecraft_app_PlayableLevelView_dialogueActorPresentationAsset(hxc_l_tmp_load_result_n2079, hxc_l_conversationSpeaker);
                hxc_l_hudView8 = hxc_l_tmp_instance_call_result_n2081;
                struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2082 = hxc_l_levelView_h37960af8bef4;
                hxc_l_gc_roots[663] = (const void *)hxc_l_tmp_load_result_n2082;
                int32_t hxc_l_tmp_instance_call_result_n2084 = hxc_caxecraft_app_PlayableLevelView_dialogueActorPresentationCell(hxc_l_tmp_load_result_n2082, hxc_l_conversationSpeaker);
                int32_t hxc_l_hudView9 = hxc_l_tmp_instance_call_result_n2084;
                struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n2085 = hxc_l_session;
                hxc_l_gc_roots[664] = (const void *)hxc_l_tmp_load_result_n2085;
                struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n2086 = hxc_l_uiCatalog;
                hxc_l_gc_roots[665] = (const void *)hxc_l_tmp_load_result_n2086;
                int32_t hxc_l_tmp_load_result_n2087 = hxc_l_locale;
                int32_t hxc_l_tmp_load_result_n2088 = hxc_l_promptDevice;
                double hxc_l_tmp_load_result_n2089 = hxc_l_lookX;
                hxc_string hxc_l_tmp_call_result_n2091 = hxc_caxecraft_app_CompanionRenderer_companionNotice(hxc_l_tmp_load_result_n2085, hxc_l_tmp_load_result_n2086, hxc_l_tmp_load_result_n2087, hxc_l_tmp_load_result_n2088, hxc_l_tmp_load_result_n2089, hxc_l_lookZ);
                hxc_l_hudView10 = hxc_l_tmp_call_result_n2091;
                struct hxc_array_ref *hxc_l_tmp_load_result_n2092 = hxc_l_enemies;
                double hxc_l_tmp_record_field_load_result_n2093 = hxc_l_character.hxc_body.hxc_x;
                enum hxc_caxecraft_app_EnemyAlert hxc_l_tmp_call_result_n2095 = hxc_caxecraft_app_EnemyRoster_alertEnemy(hxc_l_tmp_load_result_n2092, hxc_l_tmp_record_field_load_result_n2093, hxc_l_character.hxc_body.hxc_z);
                enum hxc_caxecraft_app_EnemyAlert hxc_l_hudView11 = hxc_l_tmp_call_result_n2095;
                hxc_string hxc_l_locale1_he2b42e11695f = { 0 };
                switch (hxc_l_locale) {
                  case 0:
                    {
                      hxc_l_locale1_he2b42e11695f = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                      if (hxc_string_retain(hxc_l_locale1_he2b42e11695f) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      break;
                    }
                  case 1:
                    {
                      hxc_l_locale1_he2b42e11695f = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                      if (hxc_string_retain(hxc_l_locale1_he2b42e11695f) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      break;
                    }
                  default:
                    {
                      hxc_l_locale1_he2b42e11695f = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                      if (hxc_string_retain(hxc_l_locale1_he2b42e11695f) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      break;
                    }
                }
                hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n2097 = hxc_l_locale1_he2b42e11695f;
                hxc_l_tmp_managed_flow_owner_n597 = hxc_l_tmp_managed_flow_carrier_move_result_n2097;
                struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2098 = hxc_l_levelView_h37960af8bef4;
                hxc_l_gc_roots[666] = (const void *)hxc_l_tmp_load_result_n2098;
                if (hxc_l_tmp_load_result_n2098 == NULL)
                {
                  abort();
                }
                struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2099 = (*hxc_l_tmp_load_result_n2098).hxc_levelPresentation;
                hxc_l_gc_roots[667] = (const void *)hxc_l_tmp_class_field_load_result_n2099;
                struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_this_h1b74aa983dae = hxc_l_tmp_class_field_load_result_n2099;
                struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n2100 = hxc_l_this_h1b74aa983dae;
                hxc_l_gc_roots[668] = (const void *)hxc_l_tmp_load_result_n2100;
                if (hxc_l_tmp_load_result_n2100 == NULL)
                {
                  abort();
                }
                hxc_l_gc_roots[669] = (const void *)hxc_l_this_h1b74aa983dae;
                struct hxc_caxecraft_scenario_ScenarioText hxc_l_tmp_class_field_load_result_n2102 = (*hxc_l_this_h1b74aa983dae).hxc_title;
                hxc_string hxc_l_tmp_instance_call_result_n2104 = hxc_caxecraft_content_RuntimeLevelPresentation_resolve(hxc_l_tmp_load_result_n2100, hxc_l_tmp_class_field_load_result_n2102, hxc_l_tmp_managed_flow_owner_n597);
                hxc_l_hudView12 = hxc_l_tmp_instance_call_result_n2104;
                hxc_string hxc_l_locale1_h1ff3827b7ec5 = { 0 };
                switch (hxc_l_locale) {
                  case 0:
                    {
                      hxc_l_locale1_h1ff3827b7ec5 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                      if (hxc_string_retain(hxc_l_locale1_h1ff3827b7ec5) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      break;
                    }
                  case 1:
                    {
                      hxc_l_locale1_h1ff3827b7ec5 = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                      if (hxc_string_retain(hxc_l_locale1_h1ff3827b7ec5) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      break;
                    }
                  default:
                    {
                      hxc_l_locale1_h1ff3827b7ec5 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                      if (hxc_string_retain(hxc_l_locale1_h1ff3827b7ec5) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      break;
                    }
                }
                hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n2106 = hxc_l_locale1_h1ff3827b7ec5;
                hxc_l_tmp_managed_flow_owner_n601 = hxc_l_tmp_managed_flow_carrier_move_result_n2106;
                struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2107 = hxc_l_levelView_h37960af8bef4;
                hxc_l_gc_roots[670] = (const void *)hxc_l_tmp_load_result_n2107;
                if (hxc_l_tmp_load_result_n2107 == NULL)
                {
                  abort();
                }
                struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2108 = (*hxc_l_tmp_load_result_n2107).hxc_levelPresentation;
                hxc_l_gc_roots[671] = (const void *)hxc_l_tmp_class_field_load_result_n2108;
                if (hxc_l_tmp_class_field_load_result_n2108 == NULL)
                {
                  abort();
                }
                hxc_string hxc_l_tmp_load_result_n2109 = hxc_l_currentObjectiveId;
                hxc_string hxc_l_tmp_instance_call_result_n2111 = hxc_caxecraft_content_RuntimeLevelPresentation_objectiveTitle(hxc_l_tmp_class_field_load_result_n2108, hxc_l_tmp_load_result_n2109, hxc_l_tmp_managed_flow_owner_n601);
                hxc_l_hudView13 = hxc_l_tmp_instance_call_result_n2111;
                hxc_string hxc_l_hudView14 = { 0 };
                bool hxc_l_tmp_string_null_equality_result_n604 = hxc_l_latestJournalId.data == NULL;
                if (hxc_l_tmp_string_null_equality_result_n604)
                {
                  hxc_l_hudView14 = (hxc_string){ (const uint8_t *)"", 0, true, NULL };
                  if (hxc_string_retain(hxc_l_hudView14) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                }
                else
                {
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2114 = hxc_l_levelView_h37960af8bef4;
                  hxc_l_gc_roots[672] = (const void *)hxc_l_tmp_load_result_n2114;
                  if (hxc_l_tmp_load_result_n2114 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2115 = (*hxc_l_tmp_load_result_n2114).hxc_levelPresentation;
                  hxc_l_gc_roots[673] = (const void *)hxc_l_tmp_class_field_load_result_n2115;
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_levelView_hb8afd79dcdaa = hxc_l_tmp_class_field_load_result_n2115;
                  hxc_string hxc_l_hudView_ha7ad23a5c39b = { 0 };
                  switch (hxc_l_locale) {
                    case 0:
                      {
                        hxc_l_hudView_ha7ad23a5c39b = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                        if (hxc_string_retain(hxc_l_hudView_ha7ad23a5c39b) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        break;
                      }
                    case 1:
                      {
                        hxc_l_hudView_ha7ad23a5c39b = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                        if (hxc_string_retain(hxc_l_hudView_ha7ad23a5c39b) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        break;
                      }
                    default:
                      {
                        hxc_l_hudView_ha7ad23a5c39b = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                        if (hxc_string_retain(hxc_l_hudView_ha7ad23a5c39b) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        break;
                      }
                  }
                  hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n2117 = hxc_l_hudView_ha7ad23a5c39b;
                  hxc_l_tmp_managed_flow_owner_n607 = hxc_l_tmp_managed_flow_carrier_move_result_n2117;
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n2118 = hxc_l_levelView_hb8afd79dcdaa;
                  hxc_l_gc_roots[674] = (const void *)hxc_l_tmp_load_result_n2118;
                  if (hxc_l_tmp_load_result_n2118 == NULL)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_load_result_n2119 = hxc_l_latestJournalId;
                  hxc_string hxc_l_tmp_instance_call_result_n2121 = hxc_caxecraft_content_RuntimeLevelPresentation_journalTitle(hxc_l_tmp_load_result_n2118, hxc_l_tmp_load_result_n2119, hxc_l_tmp_managed_flow_owner_n607);
                  hxc_l_hudView14 = hxc_l_tmp_instance_call_result_n2121;
                  if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n607) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                }
                hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n2122 = hxc_l_hudView14;
                hxc_l_tmp_managed_flow_owner_n608 = hxc_l_tmp_managed_flow_carrier_move_result_n2122;
                hxc_string hxc_l_hudView15 = { 0 };
                bool hxc_l_tmp_string_null_equality_result_n610 = hxc_l_latestJournalId.data == NULL;
                if (hxc_l_tmp_string_null_equality_result_n610)
                {
                  hxc_l_hudView15 = (hxc_string){ (const uint8_t *)"", 0, true, NULL };
                  if (hxc_string_retain(hxc_l_hudView15) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                }
                else
                {
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2125 = hxc_l_levelView_h37960af8bef4;
                  hxc_l_gc_roots[675] = (const void *)hxc_l_tmp_load_result_n2125;
                  if (hxc_l_tmp_load_result_n2125 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2126 = (*hxc_l_tmp_load_result_n2125).hxc_levelPresentation;
                  hxc_l_gc_roots[676] = (const void *)hxc_l_tmp_class_field_load_result_n2126;
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_levelView_hd42d2527b037 = hxc_l_tmp_class_field_load_result_n2126;
                  hxc_string hxc_l_hudView_hf6a628233de1 = { 0 };
                  switch (hxc_l_locale) {
                    case 0:
                      {
                        hxc_l_hudView_hf6a628233de1 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                        if (hxc_string_retain(hxc_l_hudView_hf6a628233de1) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        break;
                      }
                    case 1:
                      {
                        hxc_l_hudView_hf6a628233de1 = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                        if (hxc_string_retain(hxc_l_hudView_hf6a628233de1) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        break;
                      }
                    default:
                      {
                        hxc_l_hudView_hf6a628233de1 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                        if (hxc_string_retain(hxc_l_hudView_hf6a628233de1) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        break;
                      }
                  }
                  hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n2128 = hxc_l_hudView_hf6a628233de1;
                  hxc_l_tmp_managed_flow_owner_n613 = hxc_l_tmp_managed_flow_carrier_move_result_n2128;
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n2129 = hxc_l_levelView_hd42d2527b037;
                  hxc_l_gc_roots[677] = (const void *)hxc_l_tmp_load_result_n2129;
                  if (hxc_l_tmp_load_result_n2129 == NULL)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_load_result_n2130 = hxc_l_latestJournalId;
                  hxc_string hxc_l_tmp_instance_call_result_n2132 = hxc_caxecraft_content_RuntimeLevelPresentation_journalBody(hxc_l_tmp_load_result_n2129, hxc_l_tmp_load_result_n2130, hxc_l_tmp_managed_flow_owner_n613);
                  hxc_l_hudView15 = hxc_l_tmp_instance_call_result_n2132;
                  if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n613) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                }
                hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n2133 = hxc_l_hudView15;
                hxc_l_tmp_managed_flow_owner_n614 = hxc_l_tmp_managed_flow_carrier_move_result_n2133;
                bool hxc_l_tmp_load_result_n2134 = hxc_l_debugHudVisible;
                int32_t hxc_l_tmp_load_result_n2135 = hxc_l_totalVisible;
                int32_t hxc_l_tmp_load_result_n2136 = hxc_l_totalDrawCalls;
                int32_t hxc_l_tmp_load_result_n2137 = hxc_l_frameCount;
                int32_t hxc_l_tmp_load_result_n2138 = hxc_l_completedTicks;
                struct hxc_caxecraft_app_HudCharacterView hxc_l_tmp_load_result_n2140 = hxc_l_hudView_h26a9d94cf0ea;
                bool hxc_l_tmp_load_result_n2141 = hxc_l_hudView1;
                bool hxc_l_tmp_load_result_n2142 = hxc_l_hudView2;
                bool hxc_l_tmp_load_result_n2143 = hxc_l_hudView3;
                bool hxc_l_tmp_load_result_n2144 = hxc_l_hudView4;
                bool hxc_l_tmp_load_result_n2145 = hxc_l_hudView5;
                int32_t hxc_l_tmp_load_result_n2146 = hxc_l_pickupAmount;
                int32_t hxc_l_tmp_load_result_n2147 = hxc_l_inventoryFullReason;
                int32_t hxc_l_tmp_load_result_n2148 = hxc_l_recoveryFeedback;
                bool hxc_l_tmp_load_result_n2149 = hxc_l_hudView6;
                bool hxc_l_tmp_load_result_n2151 = hxc_l_paused;
                bool hxc_l_tmp_load_result_n2152 = hxc_l_captured;
                int32_t hxc_l_tmp_load_result_n2153 = hxc_l_promptDevice;
                struct hxc_caxecraft_domain_RaycastHit hxc_l_tmp_load_result_n2154 = hxc_l_hit;
                int32_t hxc_l_tmp_load_result_n2155 = hxc_l_selectedMode;
                int32_t hxc_l_tmp_load_result_n2156 = hxc_l_locale;
                struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_field_inventory_owner_n616 = hxc_l_inventory;
                if (hxc_record_87f21908_retain(&hxc_l_tmp_record_field_inventory_owner_n616) != HXC_STATUS_OK)
                {
                  abort();
                }
                struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_field_inventory_owned_load_result_n2158 = hxc_l_tmp_record_field_inventory_owner_n616;
                struct hxc_optional_caxecraft_app_ConversationState hxc_l_tmp_load_result_n2159 = hxc_l_conversation;
                hxc_string hxc_l_tmp_record_field_activeDialogue_owner_n617 = hxc_l_activeDialogue;
                if (hxc_string_retain(hxc_l_tmp_record_field_activeDialogue_owner_n617) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_string hxc_l_tmp_record_field_activeDialogue_owned_load_result_n2161 = hxc_l_tmp_record_field_activeDialogue_owner_n617;
                hxc_string hxc_l_tmp_record_field_conversationSpeaker_owner_n618 = hxc_l_conversationSpeaker;
                if (hxc_string_retain(hxc_l_tmp_record_field_conversationSpeaker_owner_n618) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_string hxc_l_tmp_record_field_conversationSpeaker_owned_load_result_n2163 = hxc_l_tmp_record_field_conversationSpeaker_owner_n618;
                hxc_string hxc_l_tmp_record_field_conversationSpeakerName_owner_n619 = hxc_l_hudView7_ha84f71d90214;
                if (hxc_string_retain(hxc_l_tmp_record_field_conversationSpeakerName_owner_n619) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_string hxc_l_tmp_record_field_conversationSpeakerName_owned_load_result_n2165 = hxc_l_tmp_record_field_conversationSpeakerName_owner_n619;
                hxc_string hxc_l_tmp_record_field_conversationPortraitAsset_owner_n620 = hxc_l_hudView8;
                if (hxc_string_retain(hxc_l_tmp_record_field_conversationPortraitAsset_owner_n620) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_string hxc_l_tmp_record_field_conversationPortraitAsset_owned_load_result_n2167 = hxc_l_tmp_record_field_conversationPortraitAsset_owner_n620;
                int32_t hxc_l_tmp_load_result_n2168 = hxc_l_hudView9;
                enum hxc_caxecraft_app_InteractionPrompt hxc_l_tmp_load_result_n2169 = hxc_l_availableInteractionPrompt;
                hxc_string hxc_l_tmp_record_field_companionNotice_owner_n621 = hxc_l_hudView10;
                if (hxc_string_retain(hxc_l_tmp_record_field_companionNotice_owner_n621) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_string hxc_l_tmp_record_field_companionNotice_owned_load_result_n2171 = hxc_l_tmp_record_field_companionNotice_owner_n621;
                enum hxc_caxecraft_app_EnemyAlert hxc_l_tmp_load_result_n2172 = hxc_l_hudView11;
                hxc_string hxc_l_tmp_record_field_levelTitle_owner_n622 = hxc_l_hudView12;
                if (hxc_string_retain(hxc_l_tmp_record_field_levelTitle_owner_n622) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_string hxc_l_tmp_record_field_levelTitle_owned_load_result_n2174 = hxc_l_tmp_record_field_levelTitle_owner_n622;
                hxc_string hxc_l_tmp_record_field_objectiveTitle_owner_n623 = hxc_l_hudView13;
                if (hxc_string_retain(hxc_l_tmp_record_field_objectiveTitle_owner_n623) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_string hxc_l_tmp_record_field_objectiveTitle_owned_load_result_n2176 = hxc_l_tmp_record_field_objectiveTitle_owner_n623;
                hxc_string hxc_l_tmp_record_field_journalTitle_owner_n624 = hxc_l_tmp_managed_flow_owner_n608;
                if (hxc_string_retain(hxc_l_tmp_record_field_journalTitle_owner_n624) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_string hxc_l_tmp_record_field_journalTitle_owned_load_result_n2178 = hxc_l_tmp_record_field_journalTitle_owner_n624;
                hxc_string hxc_l_tmp_record_field_journalBody_owner_n625 = hxc_l_tmp_managed_flow_owner_n614;
                if (hxc_string_retain(hxc_l_tmp_record_field_journalBody_owner_n625) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_string hxc_l_tmp_record_field_journalBody_owned_load_result_n2180 = hxc_l_tmp_record_field_journalBody_owner_n625;
                struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2181 = hxc_l_levelView_h37960af8bef4;
                hxc_l_gc_roots[678] = (const void *)hxc_l_tmp_load_result_n2181;
                if (hxc_l_tmp_load_result_n2181 == NULL)
                {
                  abort();
                }
                struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2182 = (*hxc_l_tmp_load_result_n2181).hxc_levelPresentation;
                hxc_l_gc_roots[679] = (const void *)hxc_l_tmp_class_field_load_result_n2182;
                hxc_l_gc_roots[680] = (const void *)(struct hxc_caxecraft_app_HudView){ .hxc_activeDialogue = hxc_l_tmp_record_field_activeDialogue_owned_load_result_n2161, .hxc_character = hxc_l_tmp_load_result_n2140, .hxc_companionNotice = hxc_l_tmp_record_field_companionNotice_owned_load_result_n2171, .hxc_conversation = hxc_l_tmp_load_result_n2159, .hxc_conversationPortraitAsset = hxc_l_tmp_record_field_conversationPortraitAsset_owned_load_result_n2167, .hxc_conversationPortraitCell = hxc_l_tmp_load_result_n2168, .hxc_conversationSpeaker = hxc_l_tmp_record_field_conversationSpeaker_owned_load_result_n2163, .hxc_conversationSpeakerName = hxc_l_tmp_record_field_conversationSpeakerName_owned_load_result_n2165, .hxc_debugMetricsVisible = hxc_l_tmp_load_result_n2134, .hxc_enemyAlert = hxc_l_tmp_load_result_n2172, .hxc_feedback = (struct hxc_caxecraft_app_HudFeedbackView){ .hxc_enemyAttacked = hxc_l_tmp_load_result_n2144, .hxc_enemyDefeated = hxc_l_tmp_load_result_n2143, .hxc_inventoryFullReason = hxc_l_tmp_load_result_n2147, .hxc_pickedUp = hxc_l_tmp_load_result_n2145, .hxc_pickupAmount = hxc_l_tmp_load_result_n2146, .hxc_placementBlocked = hxc_l_tmp_load_result_n2141, .hxc_recoveryDecision = hxc_l_tmp_load_result_n2148, .hxc_recoveryVisible = hxc_l_tmp_load_result_n2149, .hxc_strikeHit = hxc_l_tmp_load_result_n2142 }, .hxc_hit = hxc_l_tmp_load_result_n2154, .hxc_interactionPrompt = hxc_l_tmp_load_result_n2169, .hxc_inventory = hxc_l_tmp_record_field_inventory_owned_load_result_n2158, .hxc_journalBody = hxc_l_tmp_record_field_journalBody_owned_load_result_n2180, .hxc_journalTitle = hxc_l_tmp_record_field_journalTitle_owned_load_result_n2178, .hxc_levelTitle = hxc_l_tmp_record_field_levelTitle_owned_load_result_n2174, .hxc_locale = hxc_l_tmp_load_result_n2156, .hxc_metrics = (struct hxc_caxecraft_app_HudMetricsView){ .hxc_completedTicks = hxc_l_tmp_load_result_n2138, .hxc_drawCalls = hxc_l_tmp_load_result_n2136, .hxc_renderedFrames = hxc_l_tmp_load_result_n2137, .hxc_visibleBlocks = hxc_l_tmp_load_result_n2135 }, .hxc_mode = hxc_l_tmp_load_result_n2155, .hxc_objectiveTitle = hxc_l_tmp_record_field_objectiveTitle_owned_load_result_n2176, .hxc_paused = hxc_l_tmp_load_result_n2151, .hxc_pointerCaptured = hxc_l_tmp_load_result_n2152, .hxc_presentation = hxc_l_tmp_class_field_load_result_n2182, .hxc_promptDevice = hxc_l_tmp_load_result_n2153 }.hxc_presentation;
                hxc_l_hudView_haff80877b6a2 = (struct hxc_caxecraft_app_HudView){ .hxc_activeDialogue = hxc_l_tmp_record_field_activeDialogue_owned_load_result_n2161, .hxc_character = hxc_l_tmp_load_result_n2140, .hxc_companionNotice = hxc_l_tmp_record_field_companionNotice_owned_load_result_n2171, .hxc_conversation = hxc_l_tmp_load_result_n2159, .hxc_conversationPortraitAsset = hxc_l_tmp_record_field_conversationPortraitAsset_owned_load_result_n2167, .hxc_conversationPortraitCell = hxc_l_tmp_load_result_n2168, .hxc_conversationSpeaker = hxc_l_tmp_record_field_conversationSpeaker_owned_load_result_n2163, .hxc_conversationSpeakerName = hxc_l_tmp_record_field_conversationSpeakerName_owned_load_result_n2165, .hxc_debugMetricsVisible = hxc_l_tmp_load_result_n2134, .hxc_enemyAlert = hxc_l_tmp_load_result_n2172, .hxc_feedback = (struct hxc_caxecraft_app_HudFeedbackView){ .hxc_enemyAttacked = hxc_l_tmp_load_result_n2144, .hxc_enemyDefeated = hxc_l_tmp_load_result_n2143, .hxc_inventoryFullReason = hxc_l_tmp_load_result_n2147, .hxc_pickedUp = hxc_l_tmp_load_result_n2145, .hxc_pickupAmount = hxc_l_tmp_load_result_n2146, .hxc_placementBlocked = hxc_l_tmp_load_result_n2141, .hxc_recoveryDecision = hxc_l_tmp_load_result_n2148, .hxc_recoveryVisible = hxc_l_tmp_load_result_n2149, .hxc_strikeHit = hxc_l_tmp_load_result_n2142 }, .hxc_hit = hxc_l_tmp_load_result_n2154, .hxc_interactionPrompt = hxc_l_tmp_load_result_n2169, .hxc_inventory = hxc_l_tmp_record_field_inventory_owned_load_result_n2158, .hxc_journalBody = hxc_l_tmp_record_field_journalBody_owned_load_result_n2180, .hxc_journalTitle = hxc_l_tmp_record_field_journalTitle_owned_load_result_n2178, .hxc_levelTitle = hxc_l_tmp_record_field_levelTitle_owned_load_result_n2174, .hxc_locale = hxc_l_tmp_load_result_n2156, .hxc_metrics = (struct hxc_caxecraft_app_HudMetricsView){ .hxc_completedTicks = hxc_l_tmp_load_result_n2138, .hxc_drawCalls = hxc_l_tmp_load_result_n2136, .hxc_renderedFrames = hxc_l_tmp_load_result_n2137, .hxc_visibleBlocks = hxc_l_tmp_load_result_n2135 }, .hxc_mode = hxc_l_tmp_load_result_n2155, .hxc_objectiveTitle = hxc_l_tmp_record_field_objectiveTitle_owned_load_result_n2176, .hxc_paused = hxc_l_tmp_load_result_n2151, .hxc_pointerCaptured = hxc_l_tmp_load_result_n2152, .hxc_presentation = hxc_l_tmp_class_field_load_result_n2182, .hxc_promptDevice = hxc_l_tmp_load_result_n2153 };
                struct hxc_caxecraft_app_HudView hxc_l_tmp_load_result_n2184 = hxc_l_hudView_haff80877b6a2;
                hxc_l_gc_roots[681] = (const void *)hxc_l_tmp_load_result_n2184.hxc_presentation;
                struct hxc_caxecraft_app_HudResources hxc_l_tmp_load_result_n2185 = hxc_l_hudResources;
                struct hxc_caxecraft_app_RuntimeTextureAtlasCatalog *hxc_l_tmp_load_result_n2186 = hxc_l_runtimeTextures;
                hxc_l_gc_roots[682] = (const void *)hxc_l_tmp_load_result_n2186;
                struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n2187 = hxc_l_contentRegistry;
                hxc_l_gc_roots[683] = (const void *)hxc_l_tmp_load_result_n2187;
                hxc_l_gc_roots[684] = (const void *)hxc_l_uiCatalog;
                hxc_caxecraft_app_CaxecraftApp_drawHud(hxc_l_tmp_load_result_n2184, hxc_l_tmp_load_result_n2185, hxc_l_tmp_load_result_n2186, hxc_l_tmp_load_result_n2187, hxc_l_uiCatalog);
                hxc_record_93a89ace_destroy(&hxc_l_hudView_haff80877b6a2);
                if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n614) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n608) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_string_release(&hxc_l_hudView13) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n601) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_string_release(&hxc_l_hudView12) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n597) != HXC_STATUS_OK)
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
                if (hxc_string_release(&hxc_l_hudView7_ha84f71d90214) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n590) != HXC_STATUS_OK)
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
        EndDrawing();
        switch (hxc_l_editorActionForFrame.hxc_tag) {
          case hxc_caxecraft_app_EditorScreenAction_StayInEditor:
            {
              break;
            }
          case hxc_caxecraft_app_EditorScreenAction_ReturnToTitle:
            {
              enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n2191 = hxc_caxecraft_app_AppScreen_closeEditor(hxc_l_screen);
              hxc_l_screen = hxc_l_tmp_call_result_n2191;
              break;
            }
          case hxc_caxecraft_app_EditorScreenAction_StartTestPlay:
            {
              if (hxc_l_editorActionForFrame.hxc_tag != hxc_caxecraft_app_EditorScreenAction_StartTestPlay)
              {
                abort();
              }
              struct hxc_bytes_ref *hxc_l_tmp_enum_payload_project_n2193 = hxc_l_editorActionForFrame.hxc_payload.hxc_StartTestPlay.hxc_canonical;
              hxc_l_canonical = hxc_l_tmp_enum_payload_project_n2193;
              if (hxc_bytes_ref_retain(hxc_l_canonical) != HXC_STATUS_OK)
              {
                abort();
              }
              struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_load_result_n2194 = hxc_l_activeLevel;
              hxc_l_gc_roots[685] = (const void *)hxc_l_tmp_load_result_n2194;
              if (hxc_l_tmp_load_result_n2194 == NULL)
              {
                abort();
              }
              struct hxc_caxecraft_content_ActiveContent *hxc_l_tmp_class_field_load_result_n2195 = (*hxc_l_tmp_load_result_n2194).hxc_content;
              hxc_l_gc_roots[686] = (const void *)hxc_l_tmp_class_field_load_result_n2195;
              if (hxc_l_tmp_class_field_load_result_n2195 == NULL)
              {
                abort();
              }
              struct hxc_caxecraft_content_LoadedContentGeneration *hxc_l_tmp_class_field_load_result_n2196 = (*hxc_l_tmp_class_field_load_result_n2195).hxc_active;
              hxc_l_gc_roots[687] = (const void *)hxc_l_tmp_class_field_load_result_n2196;
              if (hxc_l_tmp_class_field_load_result_n2196 == NULL)
              {
                abort();
              }
              struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_class_field_load_result_n2197 = (*hxc_l_tmp_class_field_load_result_n2196).hxc_ownedSession;
              hxc_l_gc_roots[688] = (const void *)hxc_l_tmp_class_field_load_result_n2197;
              if (hxc_l_tmp_class_field_load_result_n2197 == NULL)
              {
                abort();
              }
              struct hxc_caxecraft_domain_GameView hxc_l_tmp_instance_call_result_n2198 = hxc_caxecraft_domain_GameSession_view(hxc_l_tmp_class_field_load_result_n2197);
              hxc_l_tmp_record_field_localPlayer_receiver_owner_n628 = hxc_l_tmp_instance_call_result_n2198;
              struct hxc_caxecraft_domain_Character hxc_l_ordinaryPlayer = hxc_l_tmp_record_field_localPlayer_receiver_owner_n628.hxc_localPlayer;
              struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n2201 = hxc_l_contentRegistry;
              hxc_l_gc_roots[689] = (const void *)hxc_l_tmp_load_result_n2201;
              if (hxc_l_tmp_load_result_n2201 == NULL)
              {
                abort();
              }
              struct hxc_compiler_interface_dispatch_caxecraft_scenario_ScenarioContentRegistry_value hxc_l_tmp_interface_value_n2202 = (struct hxc_compiler_interface_dispatch_caxecraft_scenario_ScenarioContentRegistry_value){ .object = hxc_l_tmp_load_result_n2201, .table = &hxc_itable_compiler_interface_dispatch_caxecraft_content_RuntimeContentRegistry_itable_layout_caxecraf_hb3f384641e1a61bf };
              hxc_l_gc_roots[690] = (const void *)hxc_l_tmp_interface_value_n2202.object;
              hxc_l_gc_roots[691] = (const void *)hxc_l_contentRegistry;
              struct hxc_compiler_interface_dispatch_caxecraft_content_LevelContentResolver_value hxc_l_tmp_interface_value_n2204 = (struct hxc_compiler_interface_dispatch_caxecraft_content_LevelContentResolver_value){ .object = hxc_l_contentRegistry, .table = &hxc_itable_compiler_interface_dispatch_caxecraft_content_RuntimeContentRegistry_itable_layout_caxecraf_h82ca4f24ca7a7b5a };
              hxc_l_gc_roots[692] = (const void *)hxc_l_tmp_interface_value_n2204.object;
              struct hxc_caxecraft_content_ContentGenerationSequence *hxc_l_tmp_load_result_n2205 = hxc_l_generationSequence;
              hxc_l_gc_roots[693] = (const void *)hxc_l_tmp_load_result_n2205;
              struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_managed_class_result_n2206 = NULL;
              if (hxc_gc_allocate(&hxc_program_gc, &hxc_caxecraft_app_EditorTestPlayRuntime_descriptor, (void **)&hxc_l_tmp_managed_class_result_n2206) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_l_gc_roots[694] = (const void *)hxc_l_tmp_managed_class_result_n2206;
              hxc_compiler_constructor_caxecraft_app_EditorTestPlayRuntime(hxc_l_tmp_managed_class_result_n2206, hxc_l_tmp_interface_value_n2202, hxc_l_tmp_interface_value_n2204, hxc_l_tmp_load_result_n2205);
              hxc_l_gc_roots[695] = (const void *)hxc_l_tmp_managed_class_result_n2206;
              struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_proposedRuntime = hxc_l_tmp_managed_class_result_n2206;
              struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_load_result_n2207 = hxc_l_proposedRuntime;
              hxc_l_gc_roots[696] = (const void *)hxc_l_tmp_load_result_n2207;
              if (hxc_l_tmp_load_result_n2207 == NULL)
              {
                abort();
              }
              struct hxc_bytes_ref *hxc_l_tmp_record_field_canonical_owner_n630 = hxc_l_canonical;
              if (hxc_bytes_ref_retain(hxc_l_tmp_record_field_canonical_owner_n630) != HXC_STATUS_OK)
              {
                abort();
              }
              struct hxc_bytes_ref *hxc_l_tmp_record_field_canonical_owned_load_result_n2209 = hxc_l_tmp_record_field_canonical_owner_n630;
              int32_t hxc_l_tmp_record_field_load_result_n2210 = hxc_l_ordinaryPlayer.hxc_id;
              int32_t hxc_l_tmp_record_field_load_result_n2211 = hxc_l_ordinaryPlayer.hxc_vitals.hxc_health;
              struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n2212 = hxc_l_contentRegistry;
              hxc_l_gc_roots[697] = (const void *)hxc_l_tmp_load_result_n2212;
              if (hxc_l_tmp_load_result_n2212 == NULL)
              {
                abort();
              }
              struct hxc_caxecraft_domain_AquaticProfile hxc_l_tmp_instance_call_result_n2213 = hxc_caxecraft_content_RuntimeContentRegistry_defaultAquaticProfile(hxc_l_tmp_load_result_n2212);
              hxc_l_tmp_instance_call_argument_0_owner_n631 = (struct hxc_caxecraft_app_EditorTestPlayRequest){ .hxc_canonical = hxc_l_tmp_record_field_canonical_owned_load_result_n2209, .hxc_playerOptions = (struct hxc_caxecraft_content_LevelPlayerOptions){ .hxc_aquaticProfile = hxc_l_tmp_instance_call_result_n2213, .hxc_entityId = hxc_l_tmp_record_field_load_result_n2210, .hxc_initialHealth = hxc_l_tmp_record_field_load_result_n2211 } };
              struct hxc_caxecraft_app_EditorTestPlayStartResult hxc_l_tmp_instance_call_result_n2217 = hxc_caxecraft_app_EditorTestPlayRuntime_start(hxc_l_tmp_load_result_n2207, hxc_l_tmp_instance_call_argument_0_owner_n631);
              hxc_l_tmp_enum_switch_subject_owner_n632 = hxc_l_tmp_instance_call_result_n2217;
              switch (hxc_l_tmp_enum_switch_subject_owner_n632.hxc_tag) {
                case hxc_caxecraft_app_EditorTestPlayStartResult_EditorTestPlayStarted:
                  {
                    struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_load_result_n2219 = hxc_l_proposedRuntime;
                    hxc_l_gc_roots[698] = (const void *)hxc_l_tmp_load_result_n2219;
                    if (hxc_l_tmp_load_result_n2219 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_class_field_load_result_n2220 = (*hxc_l_tmp_load_result_n2219).hxc_active;
                    hxc_l_gc_roots[699] = (const void *)hxc_l_tmp_class_field_load_result_n2220;
                    struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_testOwner = hxc_l_tmp_class_field_load_result_n2220;
                    hxc_l_gc_roots[700] = (const void *)hxc_l_testOwner;
                    hxc_l_gc_roots[701] = (const void *)NULL;
                    if (hxc_l_testOwner == NULL)
                    {
                      struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n2222 = hxc_l_editorScreen;
                      hxc_l_gc_roots[704] = (const void *)hxc_l_tmp_load_result_n2222;
                      if (hxc_l_tmp_load_result_n2222 == NULL)
                      {
                        abort();
                      }
                      hxc_caxecraft_app_CaxecraftEditorScreen_finishTestPlay(hxc_l_tmp_load_result_n2222, false);
                    }
                    else
                    {
                      struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_load_result_n2223 = hxc_l_testOwner;
                      hxc_l_gc_roots[705] = (const void *)hxc_l_tmp_load_result_n2223;
                      if (hxc_l_tmp_load_result_n2223 == NULL)
                      {
                        abort();
                      }
                      struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_class_field_load_result_n2224 = (*hxc_l_tmp_load_result_n2223).hxc_activeView;
                      hxc_l_gc_roots[706] = (const void *)hxc_l_tmp_class_field_load_result_n2224;
                      struct hxc_caxecraft_app_PlayableLevelView *hxc_l_testLevel_h83fdd6bce407 = hxc_l_tmp_class_field_load_result_n2224;
                      hxc_l_gc_roots[707] = (const void *)hxc_l_testOwner;
                      struct hxc_caxecraft_content_ActiveContent *hxc_l_tmp_class_field_load_result_n2226 = (*hxc_l_testOwner).hxc_content;
                      hxc_l_gc_roots[708] = (const void *)hxc_l_tmp_class_field_load_result_n2226;
                      if (hxc_l_tmp_class_field_load_result_n2226 == NULL)
                      {
                        abort();
                      }
                      struct hxc_caxecraft_content_LoadedContentGeneration *hxc_l_tmp_class_field_load_result_n2227 = (*hxc_l_tmp_class_field_load_result_n2226).hxc_active;
                      hxc_l_gc_roots[709] = (const void *)hxc_l_tmp_class_field_load_result_n2227;
                      if (hxc_l_tmp_class_field_load_result_n2227 == NULL)
                      {
                        abort();
                      }
                      struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_class_field_load_result_n2228 = (*hxc_l_tmp_class_field_load_result_n2227).hxc_ownedSession;
                      hxc_l_gc_roots[710] = (const void *)hxc_l_tmp_class_field_load_result_n2228;
                      struct hxc_caxecraft_domain_GameSession *hxc_l_testSession = hxc_l_tmp_class_field_load_result_n2228;
                      struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n2229 = hxc_l_testSession;
                      hxc_l_gc_roots[711] = (const void *)hxc_l_tmp_load_result_n2229;
                      if (hxc_l_tmp_load_result_n2229 == NULL)
                      {
                        abort();
                      }
                      struct hxc_caxecraft_domain_GameView hxc_l_tmp_instance_call_result_n2230 = hxc_caxecraft_domain_GameSession_view(hxc_l_tmp_load_result_n2229);
                      hxc_l_testView = hxc_l_tmp_instance_call_result_n2230;
                      hxc_l_gc_roots[712] = (const void *)hxc_l_testSession;
                      struct hxc_array_ref *hxc_l_tmp_instance_call_result_n2232 = hxc_caxecraft_domain_GameSession_actorControllerStateSnapshots(hxc_l_testSession);
                      hxc_l_testPhases = hxc_l_tmp_instance_call_result_n2232;
                      struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n2233 = hxc_l_testSession;
                      hxc_l_gc_roots[713] = (const void *)hxc_l_tmp_load_result_n2233;
                      struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2234 = hxc_l_testLevel_h83fdd6bce407;
                      hxc_l_gc_roots[714] = (const void *)hxc_l_tmp_load_result_n2234;
                      struct hxc_array_ref *hxc_l_tmp_call_result_n2236 = hxc_caxecraft_app_EnemyRoster_observeEnemies(hxc_l_tmp_load_result_n2233, hxc_l_tmp_load_result_n2234, hxc_l_testPhases);
                      hxc_l_testEnemies = hxc_l_tmp_call_result_n2236;
                      bool hxc_l_tmp_record_field_load_result_n2237 = hxc_l_testView.hxc_valid;
                      bool hxc_l_tmp_short_circuit_result_n639 = !hxc_l_tmp_record_field_load_result_n2237;
                      if (!!hxc_l_tmp_record_field_load_result_n2237)
                      {
                        bool hxc_l_tmp_array_reference_equality_result_n640 = hxc_l_testEnemies == NULL;
                        hxc_l_tmp_short_circuit_result_n639 = hxc_l_tmp_array_reference_equality_result_n640;
                      }
                      bool hxc_l_tmp_short_circuit_load_result_n2240 = hxc_l_tmp_short_circuit_result_n639;
                      bool hxc_l_tmp_short_circuit_result_n641 = hxc_l_tmp_short_circuit_load_result_n2240;
                      if (!hxc_l_tmp_short_circuit_load_result_n2240)
                      {
                        struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n2241 = hxc_l_testSession;
                        hxc_l_gc_roots[715] = (const void *)hxc_l_tmp_load_result_n2241;
                        struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2242 = hxc_l_testLevel_h83fdd6bce407;
                        hxc_l_gc_roots[716] = (const void *)hxc_l_tmp_load_result_n2242;
                        bool hxc_l_tmp_call_result_n2244 = hxc_caxecraft_app_CaxecraftApp_dialogueActorsAreValid(hxc_l_tmp_load_result_n2241, hxc_l_tmp_load_result_n2242, hxc_l_testPhases);
                        hxc_l_tmp_short_circuit_result_n641 = !hxc_l_tmp_call_result_n2244;
                      }
                      if (hxc_l_tmp_short_circuit_result_n641)
                      {
                        struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_load_result_n2246 = hxc_l_proposedRuntime;
                        hxc_l_gc_roots[717] = (const void *)hxc_l_tmp_load_result_n2246;
                        if (hxc_l_tmp_load_result_n2246 == NULL)
                        {
                          abort();
                        }
                        hxc_caxecraft_app_EditorTestPlayRuntime_stop(hxc_l_tmp_load_result_n2246);
                        struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n2247 = hxc_l_editorScreen;
                        hxc_l_gc_roots[718] = (const void *)hxc_l_tmp_load_result_n2247;
                        if (hxc_l_tmp_load_result_n2247 == NULL)
                        {
                          abort();
                        }
                        hxc_caxecraft_app_CaxecraftEditorScreen_finishTestPlay(hxc_l_tmp_load_result_n2247, false);
                      }
                      else
                      {
                        struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n2248 = hxc_l_editorScreen;
                        hxc_l_gc_roots[719] = (const void *)hxc_l_tmp_load_result_n2248;
                        if (hxc_l_tmp_load_result_n2248 == NULL)
                        {
                          abort();
                        }
                        bool hxc_l_tmp_instance_call_result_n2249 = hxc_caxecraft_app_CaxecraftEditorScreen_beginTestPlay(hxc_l_tmp_load_result_n2248);
                        if (!hxc_l_tmp_instance_call_result_n2249)
                        {
                          struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_load_result_n2250 = hxc_l_proposedRuntime;
                          hxc_l_gc_roots[720] = (const void *)hxc_l_tmp_load_result_n2250;
                          if (hxc_l_tmp_load_result_n2250 == NULL)
                          {
                            abort();
                          }
                          hxc_caxecraft_app_EditorTestPlayRuntime_stop(hxc_l_tmp_load_result_n2250);
                          struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n2251 = hxc_l_editorScreen;
                          hxc_l_gc_roots[721] = (const void *)hxc_l_tmp_load_result_n2251;
                          if (hxc_l_tmp_load_result_n2251 == NULL)
                          {
                            abort();
                          }
                          hxc_caxecraft_app_CaxecraftEditorScreen_finishTestPlay(hxc_l_tmp_load_result_n2251, false);
                        }
                        else
                        {
                          struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_field_inventory_owner_n643 = hxc_l_inventory;
                          if (hxc_record_87f21908_retain(&hxc_l_tmp_record_field_inventory_owner_n643) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_field_inventory_owned_load_result_n2253 = hxc_l_tmp_record_field_inventory_owner_n643;
                          struct hxc_optional_caxecraft_app_ConversationState hxc_l_tmp_load_result_n2254 = hxc_l_conversation;
                          hxc_string hxc_l_tmp_record_field_activeDialogue_owner_n644 = hxc_l_activeDialogue;
                          if (hxc_string_retain(hxc_l_tmp_record_field_activeDialogue_owner_n644) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_record_field_activeDialogue_owned_load_result_n2256 = hxc_l_tmp_record_field_activeDialogue_owner_n644;
                          hxc_string hxc_l_tmp_record_field_latestJournalId_owner_n645 = hxc_l_latestJournalId;
                          if (hxc_string_retain(hxc_l_tmp_record_field_latestJournalId_owner_n645) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_record_field_latestJournalId_owned_load_result_n2258 = hxc_l_tmp_record_field_latestJournalId_owner_n645;
                          hxc_string hxc_l_tmp_record_field_currentObjectiveId_owner_n646 = hxc_l_currentObjectiveId;
                          if (hxc_string_retain(hxc_l_tmp_record_field_currentObjectiveId_owner_n646) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_record_field_currentObjectiveId_owned_load_result_n2260 = hxc_l_tmp_record_field_currentObjectiveId_owner_n646;
                          enum hxc_caxecraft_app_InteractionPrompt hxc_l_tmp_load_result_n2261 = hxc_l_availableInteractionPrompt;
                          struct hxc_array_ref *hxc_l_tmp_record_field_enemies_owner_n647 = hxc_l_enemies;
                          if (hxc_array_ref_retain(hxc_l_tmp_record_field_enemies_owner_n647) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          struct hxc_array_ref *hxc_l_tmp_record_field_enemies_owned_load_result_n2263 = hxc_l_tmp_record_field_enemies_owner_n647;
                          struct hxc_caxecraft_gameplay_SwordCombatState hxc_l_tmp_load_result_n2264 = hxc_l_swordCombat;
                          struct hxc_array_ref *hxc_l_tmp_record_field_itemDrops_owner_n648 = hxc_l_itemDrops;
                          if (hxc_array_ref_retain(hxc_l_tmp_record_field_itemDrops_owner_n648) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          struct hxc_array_ref *hxc_l_tmp_record_field_itemDrops_owned_load_result_n2266 = hxc_l_tmp_record_field_itemDrops_owner_n648;
                          double hxc_l_tmp_load_result_n2267 = hxc_l_cameraWaterBlend;
                          enum hxc_caxecraft_domain_PlayerCameraMode hxc_l_tmp_load_result_n2268 = hxc_l_cameraMode;
                          double hxc_l_tmp_load_result_n2269 = hxc_l_lookX;
                          double hxc_l_tmp_load_result_n2270 = hxc_l_lookY;
                          double hxc_l_tmp_load_result_n2271 = hxc_l_lookZ;
                          double hxc_l_tmp_load_result_n2272 = hxc_l_accumulator;
                          struct hxc_caxecraft_app_MotionHistory hxc_l_tmp_load_result_n2273 = hxc_l_motionHistory;
                          bool hxc_l_tmp_load_result_n2274 = hxc_l_jumpQueued;
                          bool hxc_l_tmp_load_result_n2275 = hxc_l_swordQueued;
                          int32_t hxc_l_tmp_load_result_n2276 = hxc_l_placementBlockedFrames;
                          int32_t hxc_l_tmp_load_result_n2277 = hxc_l_strikeHitFrames;
                          int32_t hxc_l_tmp_load_result_n2278 = hxc_l_enemyDefeatedFrames;
                          int32_t hxc_l_tmp_load_result_n2279 = hxc_l_enemyAttackFrames;
                          int32_t hxc_l_tmp_load_result_n2280 = hxc_l_pickupFrames;
                          int32_t hxc_l_tmp_load_result_n2281 = hxc_l_pickupAmount;
                          int32_t hxc_l_tmp_load_result_n2282 = hxc_l_inventoryFullFrames;
                          int32_t hxc_l_tmp_load_result_n2283 = hxc_l_inventoryFullReason;
                          int32_t hxc_l_tmp_load_result_n2284 = hxc_l_recoveryFeedback;
                          int32_t hxc_l_tmp_load_result_n2285 = hxc_l_recoveryFeedbackFrames;
                          int32_t hxc_l_tmp_load_result_n2286 = hxc_l_aquaticEquipmentFrames;
                          struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n2287 = hxc_l_campaignLevel;
                          hxc_l_gc_roots[722] = (const void *)hxc_l_tmp_load_result_n2287;
                          struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n2288 = hxc_l_pendingCampaignLevel;
                          hxc_l_gc_roots[723] = (const void *)hxc_l_tmp_load_result_n2288;
                          struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_tmp_load_result_n2289 = hxc_l_pendingCampaignPortal;
                          hxc_l_gc_roots[724] = (const void *)hxc_l_tmp_load_result_n2289;
                          hxc_string hxc_l_tmp_record_field_pendingCampaignLabel_owner_n649 = hxc_l_pendingCampaignLabel;
                          if (hxc_string_retain(hxc_l_tmp_record_field_pendingCampaignLabel_owner_n649) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_record_field_pendingCampaignLabel_owned_load_result_n2291 = hxc_l_tmp_record_field_pendingCampaignLabel_owner_n649;
                          bool hxc_l_tmp_load_result_n2292 = hxc_l_loadingFramePresented;
                          hxc_string hxc_l_tmp_record_field_levelLabel_owner_n650 = hxc_l_levelLabel;
                          if (hxc_string_retain(hxc_l_tmp_record_field_levelLabel_owner_n650) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_record_field_levelLabel_owned_load_result_n2294 = hxc_l_tmp_record_field_levelLabel_owner_n650;
                          int32_t hxc_l_tmp_load_result_n2295 = hxc_l_selectedCampaignLevelIndex;
                          hxc_l_gc_roots[725] = (const void *)hxc_l_preparedPortal;
                          hxc_l_gc_roots[726] = (const void *)(struct hxc_caxecraft_app_CaxecraftApp_EditorTestPlayShellSnapshot){ .hxc_accumulator = hxc_l_tmp_load_result_n2272, .hxc_activeDialogue = hxc_l_tmp_record_field_activeDialogue_owned_load_result_n2256, .hxc_aquaticEquipmentFrames = hxc_l_tmp_load_result_n2286, .hxc_availableInteractionPrompt = hxc_l_tmp_load_result_n2261, .hxc_cameraMode = hxc_l_tmp_load_result_n2268, .hxc_cameraWaterBlend = hxc_l_tmp_load_result_n2267, .hxc_campaignLevel = hxc_l_tmp_load_result_n2287, .hxc_conversation = hxc_l_tmp_load_result_n2254, .hxc_currentObjectiveId = hxc_l_tmp_record_field_currentObjectiveId_owned_load_result_n2260, .hxc_enemies = hxc_l_tmp_record_field_enemies_owned_load_result_n2263, .hxc_enemyAttackFrames = hxc_l_tmp_load_result_n2279, .hxc_enemyDefeatedFrames = hxc_l_tmp_load_result_n2278, .hxc_inventory = hxc_l_tmp_record_field_inventory_owned_load_result_n2253, .hxc_inventoryFullFrames = hxc_l_tmp_load_result_n2282, .hxc_inventoryFullReason = hxc_l_tmp_load_result_n2283, .hxc_itemDrops = hxc_l_tmp_record_field_itemDrops_owned_load_result_n2266, .hxc_jumpQueued = hxc_l_tmp_load_result_n2274, .hxc_latestJournalId = hxc_l_tmp_record_field_latestJournalId_owned_load_result_n2258, .hxc_levelLabel = hxc_l_tmp_record_field_levelLabel_owned_load_result_n2294, .hxc_loadingFramePresented = hxc_l_tmp_load_result_n2292, .hxc_lookX = hxc_l_tmp_load_result_n2269, .hxc_lookY = hxc_l_tmp_load_result_n2270, .hxc_lookZ = hxc_l_tmp_load_result_n2271, .hxc_motionHistory = hxc_l_tmp_load_result_n2273, .hxc_pendingCampaignLabel = hxc_l_tmp_record_field_pendingCampaignLabel_owned_load_result_n2291, .hxc_pendingCampaignLevel = hxc_l_tmp_load_result_n2288, .hxc_pendingCampaignPortal = hxc_l_tmp_load_result_n2289, .hxc_pickupAmount = hxc_l_tmp_load_result_n2281, .hxc_pickupFrames = hxc_l_tmp_load_result_n2280, .hxc_placementBlockedFrames = hxc_l_tmp_load_result_n2276, .hxc_preparedPortal = hxc_l_preparedPortal, .hxc_recoveryFeedback = hxc_l_tmp_load_result_n2284, .hxc_recoveryFeedbackFrames = hxc_l_tmp_load_result_n2285, .hxc_selectedCampaignLevelIndex = hxc_l_tmp_load_result_n2295, .hxc_strikeHitFrames = hxc_l_tmp_load_result_n2277, .hxc_swordCombat = hxc_l_tmp_load_result_n2264, .hxc_swordQueued = hxc_l_tmp_load_result_n2275 }.hxc_campaignLevel;
                          hxc_l_gc_roots[727] = (const void *)(struct hxc_caxecraft_app_CaxecraftApp_EditorTestPlayShellSnapshot){ .hxc_accumulator = hxc_l_tmp_load_result_n2272, .hxc_activeDialogue = hxc_l_tmp_record_field_activeDialogue_owned_load_result_n2256, .hxc_aquaticEquipmentFrames = hxc_l_tmp_load_result_n2286, .hxc_availableInteractionPrompt = hxc_l_tmp_load_result_n2261, .hxc_cameraMode = hxc_l_tmp_load_result_n2268, .hxc_cameraWaterBlend = hxc_l_tmp_load_result_n2267, .hxc_campaignLevel = hxc_l_tmp_load_result_n2287, .hxc_conversation = hxc_l_tmp_load_result_n2254, .hxc_currentObjectiveId = hxc_l_tmp_record_field_currentObjectiveId_owned_load_result_n2260, .hxc_enemies = hxc_l_tmp_record_field_enemies_owned_load_result_n2263, .hxc_enemyAttackFrames = hxc_l_tmp_load_result_n2279, .hxc_enemyDefeatedFrames = hxc_l_tmp_load_result_n2278, .hxc_inventory = hxc_l_tmp_record_field_inventory_owned_load_result_n2253, .hxc_inventoryFullFrames = hxc_l_tmp_load_result_n2282, .hxc_inventoryFullReason = hxc_l_tmp_load_result_n2283, .hxc_itemDrops = hxc_l_tmp_record_field_itemDrops_owned_load_result_n2266, .hxc_jumpQueued = hxc_l_tmp_load_result_n2274, .hxc_latestJournalId = hxc_l_tmp_record_field_latestJournalId_owned_load_result_n2258, .hxc_levelLabel = hxc_l_tmp_record_field_levelLabel_owned_load_result_n2294, .hxc_loadingFramePresented = hxc_l_tmp_load_result_n2292, .hxc_lookX = hxc_l_tmp_load_result_n2269, .hxc_lookY = hxc_l_tmp_load_result_n2270, .hxc_lookZ = hxc_l_tmp_load_result_n2271, .hxc_motionHistory = hxc_l_tmp_load_result_n2273, .hxc_pendingCampaignLabel = hxc_l_tmp_record_field_pendingCampaignLabel_owned_load_result_n2291, .hxc_pendingCampaignLevel = hxc_l_tmp_load_result_n2288, .hxc_pendingCampaignPortal = hxc_l_tmp_load_result_n2289, .hxc_pickupAmount = hxc_l_tmp_load_result_n2281, .hxc_pickupFrames = hxc_l_tmp_load_result_n2280, .hxc_placementBlockedFrames = hxc_l_tmp_load_result_n2276, .hxc_preparedPortal = hxc_l_preparedPortal, .hxc_recoveryFeedback = hxc_l_tmp_load_result_n2284, .hxc_recoveryFeedbackFrames = hxc_l_tmp_load_result_n2285, .hxc_selectedCampaignLevelIndex = hxc_l_tmp_load_result_n2295, .hxc_strikeHitFrames = hxc_l_tmp_load_result_n2277, .hxc_swordCombat = hxc_l_tmp_load_result_n2264, .hxc_swordQueued = hxc_l_tmp_load_result_n2275 }.hxc_pendingCampaignLevel;
                          hxc_l_gc_roots[728] = (const void *)(struct hxc_caxecraft_app_CaxecraftApp_EditorTestPlayShellSnapshot){ .hxc_accumulator = hxc_l_tmp_load_result_n2272, .hxc_activeDialogue = hxc_l_tmp_record_field_activeDialogue_owned_load_result_n2256, .hxc_aquaticEquipmentFrames = hxc_l_tmp_load_result_n2286, .hxc_availableInteractionPrompt = hxc_l_tmp_load_result_n2261, .hxc_cameraMode = hxc_l_tmp_load_result_n2268, .hxc_cameraWaterBlend = hxc_l_tmp_load_result_n2267, .hxc_campaignLevel = hxc_l_tmp_load_result_n2287, .hxc_conversation = hxc_l_tmp_load_result_n2254, .hxc_currentObjectiveId = hxc_l_tmp_record_field_currentObjectiveId_owned_load_result_n2260, .hxc_enemies = hxc_l_tmp_record_field_enemies_owned_load_result_n2263, .hxc_enemyAttackFrames = hxc_l_tmp_load_result_n2279, .hxc_enemyDefeatedFrames = hxc_l_tmp_load_result_n2278, .hxc_inventory = hxc_l_tmp_record_field_inventory_owned_load_result_n2253, .hxc_inventoryFullFrames = hxc_l_tmp_load_result_n2282, .hxc_inventoryFullReason = hxc_l_tmp_load_result_n2283, .hxc_itemDrops = hxc_l_tmp_record_field_itemDrops_owned_load_result_n2266, .hxc_jumpQueued = hxc_l_tmp_load_result_n2274, .hxc_latestJournalId = hxc_l_tmp_record_field_latestJournalId_owned_load_result_n2258, .hxc_levelLabel = hxc_l_tmp_record_field_levelLabel_owned_load_result_n2294, .hxc_loadingFramePresented = hxc_l_tmp_load_result_n2292, .hxc_lookX = hxc_l_tmp_load_result_n2269, .hxc_lookY = hxc_l_tmp_load_result_n2270, .hxc_lookZ = hxc_l_tmp_load_result_n2271, .hxc_motionHistory = hxc_l_tmp_load_result_n2273, .hxc_pendingCampaignLabel = hxc_l_tmp_record_field_pendingCampaignLabel_owned_load_result_n2291, .hxc_pendingCampaignLevel = hxc_l_tmp_load_result_n2288, .hxc_pendingCampaignPortal = hxc_l_tmp_load_result_n2289, .hxc_pickupAmount = hxc_l_tmp_load_result_n2281, .hxc_pickupFrames = hxc_l_tmp_load_result_n2280, .hxc_placementBlockedFrames = hxc_l_tmp_load_result_n2276, .hxc_preparedPortal = hxc_l_preparedPortal, .hxc_recoveryFeedback = hxc_l_tmp_load_result_n2284, .hxc_recoveryFeedbackFrames = hxc_l_tmp_load_result_n2285, .hxc_selectedCampaignLevelIndex = hxc_l_tmp_load_result_n2295, .hxc_strikeHitFrames = hxc_l_tmp_load_result_n2277, .hxc_swordCombat = hxc_l_tmp_load_result_n2264, .hxc_swordQueued = hxc_l_tmp_load_result_n2275 }.hxc_pendingCampaignPortal;
                          hxc_l_gc_roots[729] = (const void *)(struct hxc_caxecraft_app_CaxecraftApp_EditorTestPlayShellSnapshot){ .hxc_accumulator = hxc_l_tmp_load_result_n2272, .hxc_activeDialogue = hxc_l_tmp_record_field_activeDialogue_owned_load_result_n2256, .hxc_aquaticEquipmentFrames = hxc_l_tmp_load_result_n2286, .hxc_availableInteractionPrompt = hxc_l_tmp_load_result_n2261, .hxc_cameraMode = hxc_l_tmp_load_result_n2268, .hxc_cameraWaterBlend = hxc_l_tmp_load_result_n2267, .hxc_campaignLevel = hxc_l_tmp_load_result_n2287, .hxc_conversation = hxc_l_tmp_load_result_n2254, .hxc_currentObjectiveId = hxc_l_tmp_record_field_currentObjectiveId_owned_load_result_n2260, .hxc_enemies = hxc_l_tmp_record_field_enemies_owned_load_result_n2263, .hxc_enemyAttackFrames = hxc_l_tmp_load_result_n2279, .hxc_enemyDefeatedFrames = hxc_l_tmp_load_result_n2278, .hxc_inventory = hxc_l_tmp_record_field_inventory_owned_load_result_n2253, .hxc_inventoryFullFrames = hxc_l_tmp_load_result_n2282, .hxc_inventoryFullReason = hxc_l_tmp_load_result_n2283, .hxc_itemDrops = hxc_l_tmp_record_field_itemDrops_owned_load_result_n2266, .hxc_jumpQueued = hxc_l_tmp_load_result_n2274, .hxc_latestJournalId = hxc_l_tmp_record_field_latestJournalId_owned_load_result_n2258, .hxc_levelLabel = hxc_l_tmp_record_field_levelLabel_owned_load_result_n2294, .hxc_loadingFramePresented = hxc_l_tmp_load_result_n2292, .hxc_lookX = hxc_l_tmp_load_result_n2269, .hxc_lookY = hxc_l_tmp_load_result_n2270, .hxc_lookZ = hxc_l_tmp_load_result_n2271, .hxc_motionHistory = hxc_l_tmp_load_result_n2273, .hxc_pendingCampaignLabel = hxc_l_tmp_record_field_pendingCampaignLabel_owned_load_result_n2291, .hxc_pendingCampaignLevel = hxc_l_tmp_load_result_n2288, .hxc_pendingCampaignPortal = hxc_l_tmp_load_result_n2289, .hxc_pickupAmount = hxc_l_tmp_load_result_n2281, .hxc_pickupFrames = hxc_l_tmp_load_result_n2280, .hxc_placementBlockedFrames = hxc_l_tmp_load_result_n2276, .hxc_preparedPortal = hxc_l_preparedPortal, .hxc_recoveryFeedback = hxc_l_tmp_load_result_n2284, .hxc_recoveryFeedbackFrames = hxc_l_tmp_load_result_n2285, .hxc_selectedCampaignLevelIndex = hxc_l_tmp_load_result_n2295, .hxc_strikeHitFrames = hxc_l_tmp_load_result_n2277, .hxc_swordCombat = hxc_l_tmp_load_result_n2264, .hxc_swordQueued = hxc_l_tmp_load_result_n2275 }.hxc_preparedPortal;
                          hxc_l_snapshot = (struct hxc_caxecraft_app_CaxecraftApp_EditorTestPlayShellSnapshot){ .hxc_accumulator = hxc_l_tmp_load_result_n2272, .hxc_activeDialogue = hxc_l_tmp_record_field_activeDialogue_owned_load_result_n2256, .hxc_aquaticEquipmentFrames = hxc_l_tmp_load_result_n2286, .hxc_availableInteractionPrompt = hxc_l_tmp_load_result_n2261, .hxc_cameraMode = hxc_l_tmp_load_result_n2268, .hxc_cameraWaterBlend = hxc_l_tmp_load_result_n2267, .hxc_campaignLevel = hxc_l_tmp_load_result_n2287, .hxc_conversation = hxc_l_tmp_load_result_n2254, .hxc_currentObjectiveId = hxc_l_tmp_record_field_currentObjectiveId_owned_load_result_n2260, .hxc_enemies = hxc_l_tmp_record_field_enemies_owned_load_result_n2263, .hxc_enemyAttackFrames = hxc_l_tmp_load_result_n2279, .hxc_enemyDefeatedFrames = hxc_l_tmp_load_result_n2278, .hxc_inventory = hxc_l_tmp_record_field_inventory_owned_load_result_n2253, .hxc_inventoryFullFrames = hxc_l_tmp_load_result_n2282, .hxc_inventoryFullReason = hxc_l_tmp_load_result_n2283, .hxc_itemDrops = hxc_l_tmp_record_field_itemDrops_owned_load_result_n2266, .hxc_jumpQueued = hxc_l_tmp_load_result_n2274, .hxc_latestJournalId = hxc_l_tmp_record_field_latestJournalId_owned_load_result_n2258, .hxc_levelLabel = hxc_l_tmp_record_field_levelLabel_owned_load_result_n2294, .hxc_loadingFramePresented = hxc_l_tmp_load_result_n2292, .hxc_lookX = hxc_l_tmp_load_result_n2269, .hxc_lookY = hxc_l_tmp_load_result_n2270, .hxc_lookZ = hxc_l_tmp_load_result_n2271, .hxc_motionHistory = hxc_l_tmp_load_result_n2273, .hxc_pendingCampaignLabel = hxc_l_tmp_record_field_pendingCampaignLabel_owned_load_result_n2291, .hxc_pendingCampaignLevel = hxc_l_tmp_load_result_n2288, .hxc_pendingCampaignPortal = hxc_l_tmp_load_result_n2289, .hxc_pickupAmount = hxc_l_tmp_load_result_n2281, .hxc_pickupFrames = hxc_l_tmp_load_result_n2280, .hxc_placementBlockedFrames = hxc_l_tmp_load_result_n2276, .hxc_preparedPortal = hxc_l_preparedPortal, .hxc_recoveryFeedback = hxc_l_tmp_load_result_n2284, .hxc_recoveryFeedbackFrames = hxc_l_tmp_load_result_n2285, .hxc_selectedCampaignLevelIndex = hxc_l_tmp_load_result_n2295, .hxc_strikeHitFrames = hxc_l_tmp_load_result_n2277, .hxc_swordCombat = hxc_l_tmp_load_result_n2264, .hxc_swordQueued = hxc_l_tmp_load_result_n2275 };
                          struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_load_result_n2298 = hxc_l_proposedRuntime;
                          hxc_l_gc_roots[730] = (const void *)hxc_l_tmp_load_result_n2298;
                          hxc_l_gc_roots[731] = (const void *)hxc_l_snapshot.hxc_campaignLevel;
                          hxc_l_gc_roots[732] = (const void *)hxc_l_snapshot.hxc_pendingCampaignLevel;
                          hxc_l_gc_roots[733] = (const void *)hxc_l_snapshot.hxc_pendingCampaignPortal;
                          hxc_l_gc_roots[734] = (const void *)hxc_l_snapshot.hxc_preparedPortal;
                          struct hxc_caxecraft_app_CaxecraftApp_EditorTestPlayShellSnapshot hxc_l_tmp_record_field_snapshot_owner_n651 = hxc_l_snapshot;
                          if (hxc_record_fc6cf068_retain(&hxc_l_tmp_record_field_snapshot_owner_n651) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          struct hxc_caxecraft_app_CaxecraftApp_EditorTestPlayShellSnapshot hxc_l_tmp_record_field_snapshot_owned_load_result_n2300 = hxc_l_tmp_record_field_snapshot_owner_n651;
                          hxc_l_gc_roots[735] = (const void *)hxc_l_tmp_record_field_snapshot_owned_load_result_n2300.hxc_campaignLevel;
                          hxc_l_gc_roots[736] = (const void *)hxc_l_tmp_record_field_snapshot_owned_load_result_n2300.hxc_pendingCampaignLevel;
                          hxc_l_gc_roots[737] = (const void *)hxc_l_tmp_record_field_snapshot_owned_load_result_n2300.hxc_pendingCampaignPortal;
                          hxc_l_gc_roots[738] = (const void *)hxc_l_tmp_record_field_snapshot_owned_load_result_n2300.hxc_preparedPortal;
                          struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_load_result_n2301 = hxc_l_testOwner;
                          hxc_l_gc_roots[739] = (const void *)hxc_l_tmp_load_result_n2301;
                          if (hxc_l_tmp_load_result_n2301 == NULL)
                          {
                            abort();
                          }
                          struct hxc_caxecraft_content_ActiveContent *hxc_l_tmp_class_field_load_result_n2302 = (*hxc_l_tmp_load_result_n2301).hxc_content;
                          hxc_l_gc_roots[740] = (const void *)hxc_l_tmp_class_field_load_result_n2302;
                          if (hxc_l_tmp_class_field_load_result_n2302 == NULL)
                          {
                            abort();
                          }
                          struct hxc_caxecraft_content_LoadedContentGeneration *hxc_l_tmp_class_field_load_result_n2303 = (*hxc_l_tmp_class_field_load_result_n2302).hxc_active;
                          hxc_l_gc_roots[741] = (const void *)hxc_l_tmp_class_field_load_result_n2303;
                          if (hxc_l_tmp_class_field_load_result_n2303 == NULL)
                          {
                            abort();
                          }
                          int32_t hxc_l_tmp_class_field_load_result_n2304 = (*hxc_l_tmp_class_field_load_result_n2303).hxc_generationIdValue;
                          hxc_l_gc_roots[742] = (const void *)(struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2304, .hxc_runtime = hxc_l_tmp_load_result_n2298, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2300 }.hxc_runtime;
                          hxc_l_gc_roots[743] = (const void *)(struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2304, .hxc_runtime = hxc_l_tmp_load_result_n2298, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2300 }.hxc_snapshot.hxc_campaignLevel;
                          hxc_l_gc_roots[744] = (const void *)(struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2304, .hxc_runtime = hxc_l_tmp_load_result_n2298, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2300 }.hxc_snapshot.hxc_pendingCampaignLevel;
                          hxc_l_gc_roots[745] = (const void *)(struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2304, .hxc_runtime = hxc_l_tmp_load_result_n2298, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2300 }.hxc_snapshot.hxc_pendingCampaignPortal;
                          hxc_l_gc_roots[746] = (const void *)(struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2304, .hxc_runtime = hxc_l_tmp_load_result_n2298, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2300 }.hxc_snapshot.hxc_preparedPortal;
                          hxc_l_gc_roots[747] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = true, .hxc_value = (struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2304, .hxc_runtime = hxc_l_tmp_load_result_n2298, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2300 } }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = true, .hxc_value = (struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2304, .hxc_runtime = hxc_l_tmp_load_result_n2298, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2300 } }.hxc_value.hxc_runtime : NULL;
                          hxc_l_gc_roots[748] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = true, .hxc_value = (struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2304, .hxc_runtime = hxc_l_tmp_load_result_n2298, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2300 } }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = true, .hxc_value = (struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2304, .hxc_runtime = hxc_l_tmp_load_result_n2298, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2300 } }.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
                          hxc_l_gc_roots[749] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = true, .hxc_value = (struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2304, .hxc_runtime = hxc_l_tmp_load_result_n2298, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2300 } }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = true, .hxc_value = (struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2304, .hxc_runtime = hxc_l_tmp_load_result_n2298, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2300 } }.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
                          hxc_l_gc_roots[750] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = true, .hxc_value = (struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2304, .hxc_runtime = hxc_l_tmp_load_result_n2298, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2300 } }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = true, .hxc_value = (struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2304, .hxc_runtime = hxc_l_tmp_load_result_n2298, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2300 } }.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
                          hxc_l_gc_roots[751] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = true, .hxc_value = (struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2304, .hxc_runtime = hxc_l_tmp_load_result_n2298, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2300 } }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = true, .hxc_value = (struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2304, .hxc_runtime = hxc_l_tmp_load_result_n2298, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2300 } }.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
                          hxc_optional_0b09f110_destroy(&hxc_l_activeEditorTestPlay);
                          hxc_l_activeEditorTestPlay = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = true, .hxc_value = (struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2304, .hxc_runtime = hxc_l_tmp_load_result_n2298, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2300 } };
                          struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n2307 = hxc_l_contentRegistry;
                          hxc_l_gc_roots[752] = (const void *)hxc_l_tmp_load_result_n2307;
                          if (hxc_l_tmp_load_result_n2307 == NULL)
                          {
                            abort();
                          }
                          struct hxc_compiler_interface_dispatch_caxecraft_scenario_ScenarioContentRegistry_value hxc_l_tmp_interface_value_n2308 = (struct hxc_compiler_interface_dispatch_caxecraft_scenario_ScenarioContentRegistry_value){ .object = hxc_l_tmp_load_result_n2307, .table = &hxc_itable_compiler_interface_dispatch_caxecraft_content_RuntimeContentRegistry_itable_layout_caxecraf_hb3f384641e1a61bf };
                          hxc_l_gc_roots[753] = (const void *)hxc_l_tmp_interface_value_n2308.object;
                          struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_call_result_n2309 = hxc_caxecraft_gameplay_StarterKit_starterInventory(hxc_l_tmp_interface_value_n2308);
                          hxc_record_87f21908_destroy(&hxc_l_inventory);
                          hxc_l_inventory = hxc_l_tmp_call_result_n2309;
                          hxc_l_conversation = (struct hxc_optional_caxecraft_app_ConversationState){ .hxc_has_value = false };
                          hxc_string hxc_l_tmp_string_assignment_replacement_owner_n652 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                          if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n652) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n2310 = hxc_l_tmp_string_assignment_replacement_owner_n652;
                          if (hxc_string_release(&hxc_l_activeDialogue) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_l_activeDialogue = hxc_l_tmp_string_assignment_replacement_owned_load_result_n2310;
                          hxc_string hxc_l_tmp_string_assignment_replacement_owner_n653 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                          if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n653) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n2311 = hxc_l_tmp_string_assignment_replacement_owner_n653;
                          if (hxc_string_release(&hxc_l_latestJournalId) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_l_latestJournalId = hxc_l_tmp_string_assignment_replacement_owned_load_result_n2311;
                          struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2312 = hxc_l_testLevel_h83fdd6bce407;
                          hxc_l_gc_roots[754] = (const void *)hxc_l_tmp_load_result_n2312;
                          if (hxc_l_tmp_load_result_n2312 == NULL)
                          {
                            abort();
                          }
                          struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2313 = (*hxc_l_tmp_load_result_n2312).hxc_levelPresentation;
                          hxc_l_gc_roots[755] = (const void *)hxc_l_tmp_class_field_load_result_n2313;
                          if (hxc_l_tmp_class_field_load_result_n2313 == NULL)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_class_field_load_result_n2314 = (*hxc_l_tmp_class_field_load_result_n2313).hxc_startingObjective;
                          hxc_string hxc_l_tmp_string_assignment_replacement_owner_n654 = hxc_l_tmp_class_field_load_result_n2314;
                          if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n654) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n2315 = hxc_l_tmp_string_assignment_replacement_owner_n654;
                          if (hxc_string_release(&hxc_l_currentObjectiveId) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_l_currentObjectiveId = hxc_l_tmp_string_assignment_replacement_owned_load_result_n2315;
                          struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n2316 = hxc_l_testSession;
                          hxc_l_gc_roots[756] = (const void *)hxc_l_tmp_load_result_n2316;
                          hxc_l_gc_roots[757] = (const void *)hxc_l_testLevel_h83fdd6bce407;
                          struct hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget hxc_l_tmp_call_result_n2318 = hxc_caxecraft_app_CaxecraftApp_nearestAvailableInteraction(hxc_l_tmp_load_result_n2316, hxc_l_testLevel_h83fdd6bce407);
                          hxc_l_tmp_static_call_argument_0_owner_n655 = hxc_l_tmp_call_result_n2318;
                          enum hxc_caxecraft_app_InteractionPrompt hxc_l_tmp_call_result_n2320 = hxc_caxecraft_app_CaxecraftApp_promptForAvailableInteraction(hxc_l_tmp_static_call_argument_0_owner_n655);
                          hxc_l_availableInteractionPrompt = hxc_l_tmp_call_result_n2320;
                          struct hxc_array_ref *hxc_l_tmp_array_local_assignment_replacement_owner_n656 = hxc_l_testEnemies;
                          if (hxc_array_ref_retain(hxc_l_tmp_array_local_assignment_replacement_owner_n656) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          struct hxc_array_ref *hxc_l_tmp_array_local_assignment_replacement_owned_load_result_n2322 = hxc_l_tmp_array_local_assignment_replacement_owner_n656;
                          if (hxc_array_ref_release(hxc_l_enemies) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_l_enemies = hxc_l_tmp_array_local_assignment_replacement_owned_load_result_n2322;
                          hxc_l_swordCombat = (struct hxc_caxecraft_gameplay_SwordCombatState){ .hxc_cooldownTicks = 0 };
                          struct hxc_array_ref *hxc_l_tmp_array_create_result_n2324 = NULL;
                          if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(struct hxc_caxecraft_gameplay_ItemDropState), _Alignof(struct hxc_caxecraft_gameplay_ItemDropState), NULL, hxc_array_7ef113d8_element_copy, hxc_array_7ef113d8_element_assign, hxc_array_7ef113d8_element_destroy }, &hxc_l_tmp_array_create_result_n2324) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          if (hxc_array_ref_release(hxc_l_itemDrops) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_l_itemDrops = hxc_l_tmp_array_create_result_n2324;
                          hxc_l_cameraWaterBlend = 0.0;
                          hxc_l_cameraMode = hxc_caxecraft_domain_PlayerCameraMode_FirstPerson;
                          struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2326 = hxc_l_testLevel_h83fdd6bce407;
                          hxc_l_gc_roots[758] = (const void *)hxc_l_tmp_load_result_n2326;
                          if (hxc_l_tmp_load_result_n2326 == NULL)
                          {
                            abort();
                          }
                          struct hxc_caxecraft_scenario_ScenarioTransform hxc_l_tmp_class_field_load_result_n2327 = (*hxc_l_tmp_load_result_n2326).hxc_playerSpawn;
                          struct hxc_caxecraft_domain_CompanionPoint hxc_l_tmp_call_result_n2328 = hxc_caxecraft_app_SpawnCameraHeading_headingForSpawn(hxc_l_tmp_class_field_load_result_n2327);
                          struct hxc_caxecraft_domain_CompanionPoint hxc_l_testHeading = hxc_l_tmp_call_result_n2328;
                          hxc_l_lookX = hxc_l_testHeading.hxc_x;
                          hxc_l_lookY = hxc_l_testHeading.hxc_y;
                          hxc_l_lookZ = hxc_l_testHeading.hxc_z;
                          hxc_l_accumulator = 0.0;
                          struct hxc_caxecraft_app_MotionHistory hxc_l_tmp_call_result_n2333 = hxc_caxecraft_app_MotionInterpolation_start(hxc_l_testView.hxc_localPlayer.hxc_body);
                          hxc_l_motionHistory = hxc_l_tmp_call_result_n2333;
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
                          struct hxc_caxecraft_app_TerrainRenderer *hxc_l_tmp_owned_class_field_address_n2334 = &(*hxc_l_self).hxc_terrainRenderer;
                          struct hxc_caxecraft_app_TerrainChunkCache *hxc_l_tmp_owned_class_field_address_n2335 = &(*hxc_l_tmp_owned_class_field_address_n2334).hxc_cache;
                          hxc_caxecraft_app_TerrainChunkCache_invalidateAll(hxc_l_tmp_owned_class_field_address_n2335);
                          if (hxc_l_self == NULL)
                          {
                            abort();
                          }
                          struct hxc_caxecraft_input_NavigationRepeater *hxc_l_tmp_owned_class_field_address_n2336 = &(*hxc_l_self).hxc_editorNavigation;
                          hxc_caxecraft_input_NavigationRepeater_release(hxc_l_tmp_owned_class_field_address_n2336);
                          enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n2338 = hxc_caxecraft_app_AppScreen_beginEditorTestPlay(hxc_l_screen);
                          hxc_l_screen = hxc_l_tmp_call_result_n2338;
                          DisableCursor();
                          hxc_enum_2c0e695d_destroy(&hxc_l_tmp_static_call_argument_0_owner_n655);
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
                    struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_load_result_n2339 = hxc_l_proposedRuntime;
                    hxc_l_gc_roots[702] = (const void *)hxc_l_tmp_load_result_n2339;
                    if (hxc_l_tmp_load_result_n2339 == NULL)
                    {
                      abort();
                    }
                    hxc_caxecraft_app_EditorTestPlayRuntime_stop(hxc_l_tmp_load_result_n2339);
                    struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n2340 = hxc_l_editorScreen;
                    hxc_l_gc_roots[703] = (const void *)hxc_l_tmp_load_result_n2340;
                    if (hxc_l_tmp_load_result_n2340 == NULL)
                    {
                      abort();
                    }
                    hxc_caxecraft_app_CaxecraftEditorScreen_finishTestPlay(hxc_l_tmp_load_result_n2340, false);
                    break;
                  }
                default:
                  {
                    abort();
                  }
              }
              hxc_enum_447e0e6e_destroy(&hxc_l_tmp_enum_switch_subject_owner_n632);
              hxc_record_79135587_destroy(&hxc_l_tmp_instance_call_argument_0_owner_n631);
              hxc_record_afcab840_destroy(&hxc_l_tmp_record_field_localPlayer_receiver_owner_n628);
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
        hxc_enum_2c0e695d_destroy(&hxc_l_tmp_static_call_argument_0_owner_n448);
        hxc_optional_9b155619_destroy(&hxc_l_wornEquipment);
        hxc_record_afcab840_destroy(&hxc_l_committedView);
        hxc_enum_59188943_destroy(&hxc_l_editorActionForFrame);
        hxc_record_afcab840_destroy(&hxc_l_initialView);
        continue;
      }
      hxc_l_gc_roots[274] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_runtime : NULL;
      hxc_l_gc_roots[275] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
      hxc_l_gc_roots[276] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
      hxc_l_gc_roots[277] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
      hxc_l_gc_roots[278] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
      hxc_l_run_hab9bcd6c1cb0 = hxc_l_activeEditorTestPlay;
      if (hxc_optional_0b09f110_retain(&hxc_l_run_hab9bcd6c1cb0) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_l_gc_roots[279] = hxc_l_run_hab9bcd6c1cb0.hxc_has_value ? (const void *)hxc_l_run_hab9bcd6c1cb0.hxc_value.hxc_runtime : NULL;
      hxc_l_gc_roots[280] = hxc_l_run_hab9bcd6c1cb0.hxc_has_value ? (const void *)hxc_l_run_hab9bcd6c1cb0.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
      hxc_l_gc_roots[281] = hxc_l_run_hab9bcd6c1cb0.hxc_has_value ? (const void *)hxc_l_run_hab9bcd6c1cb0.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
      hxc_l_gc_roots[282] = hxc_l_run_hab9bcd6c1cb0.hxc_has_value ? (const void *)hxc_l_run_hab9bcd6c1cb0.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
      hxc_l_gc_roots[283] = hxc_l_run_hab9bcd6c1cb0.hxc_has_value ? (const void *)hxc_l_run_hab9bcd6c1cb0.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
      if (!hxc_l_run_hab9bcd6c1cb0.hxc_has_value)
      {
        if (hxc_io_println((hxc_string){ (const uint8_t *)"caxecraft: editor Test Play stop had no active run", 50, true, NULL }) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_quit = true;
      }
      else
      {
        struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_tmp_load_result_n379 = hxc_l_run_hab9bcd6c1cb0;
        hxc_l_gc_roots[286] = hxc_l_tmp_load_result_n379.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n379.hxc_value.hxc_runtime : NULL;
        hxc_l_gc_roots[287] = hxc_l_tmp_load_result_n379.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n379.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
        hxc_l_gc_roots[288] = hxc_l_tmp_load_result_n379.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n379.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
        hxc_l_gc_roots[289] = hxc_l_tmp_load_result_n379.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n379.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
        hxc_l_gc_roots[290] = hxc_l_tmp_load_result_n379.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n379.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
        if (!hxc_l_tmp_load_result_n379.hxc_has_value)
        {
          abort();
        }
        hxc_l_gc_roots[291] = (const void *)hxc_l_tmp_load_result_n379.hxc_value.hxc_runtime;
        hxc_l_gc_roots[292] = (const void *)hxc_l_tmp_load_result_n379.hxc_value.hxc_snapshot.hxc_campaignLevel;
        hxc_l_gc_roots[293] = (const void *)hxc_l_tmp_load_result_n379.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel;
        hxc_l_gc_roots[294] = (const void *)hxc_l_tmp_load_result_n379.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal;
        hxc_l_gc_roots[295] = (const void *)hxc_l_tmp_load_result_n379.hxc_value.hxc_snapshot.hxc_preparedPortal;
        struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_optional_record_field_project_n381 = hxc_l_tmp_load_result_n379.hxc_value.hxc_runtime;
        hxc_l_gc_roots[296] = (const void *)hxc_l_tmp_optional_record_field_project_n381;
        if (hxc_l_tmp_optional_record_field_project_n381 == NULL)
        {
          abort();
        }
        hxc_caxecraft_app_EditorTestPlayRuntime_stop(hxc_l_tmp_optional_record_field_project_n381);
        hxc_l_gc_roots[297] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_runtime : NULL;
        hxc_l_gc_roots[298] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
        hxc_l_gc_roots[299] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
        hxc_l_gc_roots[300] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
        hxc_l_gc_roots[301] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
        hxc_optional_0b09f110_destroy(&hxc_l_activeEditorTestPlay);
        hxc_l_activeEditorTestPlay = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false };
        struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n382 = hxc_l_editorScreen;
        hxc_l_gc_roots[302] = (const void *)hxc_l_tmp_load_result_n382;
        if (hxc_l_tmp_load_result_n382 == NULL)
        {
          abort();
        }
        hxc_caxecraft_app_CaxecraftEditorScreen_finishTestPlay(hxc_l_tmp_load_result_n382, true);
        enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n384 = hxc_caxecraft_app_AppScreen_finishEditorTestPlay(hxc_l_screen);
        hxc_l_screen = hxc_l_tmp_call_result_n384;
        struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_tmp_load_result_n385 = hxc_l_run_hab9bcd6c1cb0;
        hxc_l_gc_roots[303] = hxc_l_tmp_load_result_n385.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n385.hxc_value.hxc_runtime : NULL;
        hxc_l_gc_roots[304] = hxc_l_tmp_load_result_n385.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n385.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
        hxc_l_gc_roots[305] = hxc_l_tmp_load_result_n385.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n385.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
        hxc_l_gc_roots[306] = hxc_l_tmp_load_result_n385.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n385.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
        hxc_l_gc_roots[307] = hxc_l_tmp_load_result_n385.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n385.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
        if (!hxc_l_tmp_load_result_n385.hxc_has_value)
        {
          abort();
        }
        hxc_l_gc_roots[308] = (const void *)hxc_l_tmp_load_result_n385.hxc_value.hxc_runtime;
        hxc_l_gc_roots[309] = (const void *)hxc_l_tmp_load_result_n385.hxc_value.hxc_snapshot.hxc_campaignLevel;
        hxc_l_gc_roots[310] = (const void *)hxc_l_tmp_load_result_n385.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel;
        hxc_l_gc_roots[311] = (const void *)hxc_l_tmp_load_result_n385.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal;
        hxc_l_gc_roots[312] = (const void *)hxc_l_tmp_load_result_n385.hxc_value.hxc_snapshot.hxc_preparedPortal;
        hxc_l_gc_roots[313] = (const void *)hxc_l_tmp_load_result_n385.hxc_value.hxc_snapshot.hxc_campaignLevel;
        hxc_l_gc_roots[314] = (const void *)hxc_l_tmp_load_result_n385.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel;
        hxc_l_gc_roots[315] = (const void *)hxc_l_tmp_load_result_n385.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal;
        hxc_l_gc_roots[316] = (const void *)hxc_l_tmp_load_result_n385.hxc_value.hxc_snapshot.hxc_preparedPortal;
        hxc_l_saved = hxc_l_tmp_load_result_n385.hxc_value.hxc_snapshot;
        if (hxc_record_fc6cf068_retain(&hxc_l_saved) != HXC_STATUS_OK)
        {
          abort();
        }
        struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owner_n184 = hxc_l_saved.hxc_inventory;
        if (hxc_record_87f21908_retain(&hxc_l_tmp_record_assignment_replacement_owner_n184) != HXC_STATUS_OK)
        {
          abort();
        }
        struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_assignment_replacement_owned_load_result_n389 = hxc_l_tmp_record_assignment_replacement_owner_n184;
        hxc_record_87f21908_destroy(&hxc_l_inventory);
        hxc_l_inventory = hxc_l_tmp_record_assignment_replacement_owned_load_result_n389;
        hxc_l_conversation = hxc_l_saved.hxc_conversation;
        hxc_string hxc_l_tmp_string_assignment_replacement_owner_n185 = hxc_l_saved.hxc_activeDialogue;
        if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n185) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n392 = hxc_l_tmp_string_assignment_replacement_owner_n185;
        if (hxc_string_release(&hxc_l_activeDialogue) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_activeDialogue = hxc_l_tmp_string_assignment_replacement_owned_load_result_n392;
        hxc_string hxc_l_tmp_string_assignment_replacement_owner_n186 = hxc_l_saved.hxc_latestJournalId;
        if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n186) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n394 = hxc_l_tmp_string_assignment_replacement_owner_n186;
        if (hxc_string_release(&hxc_l_latestJournalId) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_latestJournalId = hxc_l_tmp_string_assignment_replacement_owned_load_result_n394;
        hxc_string hxc_l_tmp_string_assignment_replacement_owner_n187 = hxc_l_saved.hxc_currentObjectiveId;
        if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n187) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n396 = hxc_l_tmp_string_assignment_replacement_owner_n187;
        if (hxc_string_release(&hxc_l_currentObjectiveId) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_currentObjectiveId = hxc_l_tmp_string_assignment_replacement_owned_load_result_n396;
        hxc_l_availableInteractionPrompt = hxc_l_saved.hxc_availableInteractionPrompt;
        struct hxc_array_ref *hxc_l_tmp_array_local_assignment_replacement_owner_n188 = hxc_l_saved.hxc_enemies;
        if (hxc_array_ref_retain(hxc_l_tmp_array_local_assignment_replacement_owner_n188) != HXC_STATUS_OK)
        {
          abort();
        }
        struct hxc_array_ref *hxc_l_tmp_array_local_assignment_replacement_owned_load_result_n399 = hxc_l_tmp_array_local_assignment_replacement_owner_n188;
        if (hxc_array_ref_release(hxc_l_enemies) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_enemies = hxc_l_tmp_array_local_assignment_replacement_owned_load_result_n399;
        hxc_l_swordCombat = hxc_l_saved.hxc_swordCombat;
        struct hxc_array_ref *hxc_l_tmp_array_local_assignment_replacement_owner_n189 = hxc_l_saved.hxc_itemDrops;
        if (hxc_array_ref_retain(hxc_l_tmp_array_local_assignment_replacement_owner_n189) != HXC_STATUS_OK)
        {
          abort();
        }
        struct hxc_array_ref *hxc_l_tmp_array_local_assignment_replacement_owned_load_result_n402 = hxc_l_tmp_array_local_assignment_replacement_owner_n189;
        if (hxc_array_ref_release(hxc_l_itemDrops) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_itemDrops = hxc_l_tmp_array_local_assignment_replacement_owned_load_result_n402;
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
        hxc_l_gc_roots[317] = (const void *)hxc_l_saved.hxc_campaignLevel;
        hxc_l_campaignLevel = hxc_l_saved.hxc_campaignLevel;
        hxc_l_gc_roots[318] = (const void *)hxc_l_saved.hxc_pendingCampaignLevel;
        hxc_l_pendingCampaignLevel = hxc_l_saved.hxc_pendingCampaignLevel;
        hxc_l_gc_roots[319] = (const void *)hxc_l_saved.hxc_pendingCampaignPortal;
        hxc_l_pendingCampaignPortal = hxc_l_saved.hxc_pendingCampaignPortal;
        hxc_string hxc_l_tmp_string_assignment_replacement_owner_n190 = hxc_l_saved.hxc_pendingCampaignLabel;
        if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n190) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n427 = hxc_l_tmp_string_assignment_replacement_owner_n190;
        if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_pendingCampaignLabel = hxc_l_tmp_string_assignment_replacement_owned_load_result_n427;
        hxc_l_loadingFramePresented = hxc_l_saved.hxc_loadingFramePresented;
        hxc_string hxc_l_tmp_string_assignment_replacement_owner_n191 = hxc_l_saved.hxc_levelLabel;
        if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n191) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n430 = hxc_l_tmp_string_assignment_replacement_owner_n191;
        if (hxc_string_release(&hxc_l_levelLabel) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_levelLabel = hxc_l_tmp_string_assignment_replacement_owned_load_result_n430;
        hxc_l_selectedCampaignLevelIndex = hxc_l_saved.hxc_selectedCampaignLevelIndex;
        hxc_l_gc_roots[320] = (const void *)hxc_l_saved.hxc_preparedPortal;
        hxc_l_preparedPortal = hxc_l_saved.hxc_preparedPortal;
        if (hxc_l_self == NULL)
        {
          abort();
        }
        struct hxc_caxecraft_app_TerrainRenderer *hxc_l_tmp_owned_class_field_address_n433 = &(*hxc_l_self).hxc_terrainRenderer;
        struct hxc_caxecraft_app_TerrainChunkCache *hxc_l_tmp_owned_class_field_address_n434 = &(*hxc_l_tmp_owned_class_field_address_n433).hxc_cache;
        hxc_caxecraft_app_TerrainChunkCache_invalidateAll(hxc_l_tmp_owned_class_field_address_n434);
        if (hxc_l_self == NULL)
        {
          abort();
        }
        struct hxc_caxecraft_input_NavigationRepeater *hxc_l_tmp_owned_class_field_address_n435 = &(*hxc_l_self).hxc_editorNavigation;
        hxc_caxecraft_input_NavigationRepeater_release(hxc_l_tmp_owned_class_field_address_n435);
        EnableCursor();
        hxc_record_fc6cf068_destroy(&hxc_l_saved);
      }
      hxc_l_frameCount = hxc_i32_add_wrapping(hxc_l_frameCount, 1);
      hxc_optional_0b09f110_destroy(&hxc_l_run_hab9bcd6c1cb0);
      hxc_record_afcab840_destroy(&hxc_l_initialView);
    }
    hxc_l_gc_roots[164] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_runtime : NULL;
    hxc_l_gc_roots[165] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
    hxc_l_gc_roots[166] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
    hxc_l_gc_roots[167] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
    hxc_l_gc_roots[168] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
    hxc_l_unfinishedEditorTestPlay = hxc_l_activeEditorTestPlay;
    if (hxc_optional_0b09f110_retain(&hxc_l_unfinishedEditorTestPlay) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[169] = hxc_l_unfinishedEditorTestPlay.hxc_has_value ? (const void *)hxc_l_unfinishedEditorTestPlay.hxc_value.hxc_runtime : NULL;
    hxc_l_gc_roots[170] = hxc_l_unfinishedEditorTestPlay.hxc_has_value ? (const void *)hxc_l_unfinishedEditorTestPlay.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
    hxc_l_gc_roots[171] = hxc_l_unfinishedEditorTestPlay.hxc_has_value ? (const void *)hxc_l_unfinishedEditorTestPlay.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
    hxc_l_gc_roots[172] = hxc_l_unfinishedEditorTestPlay.hxc_has_value ? (const void *)hxc_l_unfinishedEditorTestPlay.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
    hxc_l_gc_roots[173] = hxc_l_unfinishedEditorTestPlay.hxc_has_value ? (const void *)hxc_l_unfinishedEditorTestPlay.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
    if (hxc_l_unfinishedEditorTestPlay.hxc_has_value)
    {
      struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_tmp_load_result_n2345 = hxc_l_unfinishedEditorTestPlay;
      hxc_l_gc_roots[759] = hxc_l_tmp_load_result_n2345.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n2345.hxc_value.hxc_runtime : NULL;
      hxc_l_gc_roots[760] = hxc_l_tmp_load_result_n2345.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n2345.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
      hxc_l_gc_roots[761] = hxc_l_tmp_load_result_n2345.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n2345.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
      hxc_l_gc_roots[762] = hxc_l_tmp_load_result_n2345.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n2345.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
      hxc_l_gc_roots[763] = hxc_l_tmp_load_result_n2345.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n2345.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
      if (!hxc_l_tmp_load_result_n2345.hxc_has_value)
      {
        abort();
      }
      hxc_l_gc_roots[764] = (const void *)hxc_l_tmp_load_result_n2345.hxc_value.hxc_runtime;
      hxc_l_gc_roots[765] = (const void *)hxc_l_tmp_load_result_n2345.hxc_value.hxc_snapshot.hxc_campaignLevel;
      hxc_l_gc_roots[766] = (const void *)hxc_l_tmp_load_result_n2345.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel;
      hxc_l_gc_roots[767] = (const void *)hxc_l_tmp_load_result_n2345.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal;
      hxc_l_gc_roots[768] = (const void *)hxc_l_tmp_load_result_n2345.hxc_value.hxc_snapshot.hxc_preparedPortal;
      struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_optional_record_field_project_n2347 = hxc_l_tmp_load_result_n2345.hxc_value.hxc_runtime;
      hxc_l_gc_roots[769] = (const void *)hxc_l_tmp_optional_record_field_project_n2347;
      if (hxc_l_tmp_optional_record_field_project_n2347 == NULL)
      {
        abort();
      }
      hxc_caxecraft_app_EditorTestPlayRuntime_stop(hxc_l_tmp_optional_record_field_project_n2347);
      hxc_l_gc_roots[770] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_runtime : NULL;
      hxc_l_gc_roots[771] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
      hxc_l_gc_roots[772] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
      hxc_l_gc_roots[773] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
      hxc_l_gc_roots[774] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
      hxc_optional_0b09f110_destroy(&hxc_l_activeEditorTestPlay);
      hxc_l_activeEditorTestPlay = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false };
      struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n2348 = hxc_l_editorScreen;
      hxc_l_gc_roots[775] = (const void *)hxc_l_tmp_load_result_n2348;
      if (hxc_l_tmp_load_result_n2348 == NULL)
      {
        abort();
      }
      hxc_caxecraft_app_CaxecraftEditorScreen_finishTestPlay(hxc_l_tmp_load_result_n2348, false);
    }
    EnableCursor();
    struct hxc_caxecraft_app_RuntimeVoxelModelCatalog *hxc_l_tmp_load_result_n2349 = hxc_l_runtimeModels;
    hxc_l_gc_roots[776] = (const void *)hxc_l_tmp_load_result_n2349;
    if (hxc_l_tmp_load_result_n2349 == NULL)
    {
      abort();
    }
    hxc_caxecraft_app_RuntimeVoxelModelCatalog_unload(hxc_l_tmp_load_result_n2349);
    struct hxc_caxecraft_app_RuntimeTextureAtlasCatalog *hxc_l_tmp_load_result_n2350 = hxc_l_runtimeTextures;
    hxc_l_gc_roots[777] = (const void *)hxc_l_tmp_load_result_n2350;
    if (hxc_l_tmp_load_result_n2350 == NULL)
    {
      abort();
    }
    hxc_caxecraft_app_RuntimeTextureAtlasCatalog_unload(hxc_l_tmp_load_result_n2350);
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
    hxc_record_afcab840_destroy(&hxc_l_initialPresentation);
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
