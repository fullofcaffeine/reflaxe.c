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
    (void)hxc_l_tmp_string_substring_result_n9;
    hxc_string hxc_l_tmp_string_substring_owner_n6 = { 0 };
    hxc_l_tmp_string_substring_owner_n6 = hxc_l_tmp_string_substring_result_n9;
    if (hxc_string_retain(hxc_l_tmp_string_substring_owner_n6) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_string hxc_l_tmp_string_substring_owned_result_n10 = hxc_l_tmp_string_substring_owner_n6;
    (void)hxc_l_tmp_string_substring_owned_result_n10;
    hxc_l_tmp_conditional_managed_result_n5 = hxc_l_tmp_string_substring_owned_result_n10;
  }
  else
  {
    (void)hxc_l_source;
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
  const void *volatile hxc_l_gc_roots[2] = { NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_session;
  hxc_l_gc_roots[1] = (const void *)hxc_l_level;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 2, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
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
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return hxc_l_actors;
}

bool hxc_caxecraft_app_CaxecraftApp_dialogueActorsAreValid(struct hxc_caxecraft_domain_GameSession *hxc_l_session, struct hxc_caxecraft_app_PlayableLevelView *hxc_l_level, struct hxc_array_ref *hxc_l_states)
{
  const void *volatile hxc_l_gc_roots[2] = { NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_session;
  hxc_l_gc_roots[1] = (const void *)hxc_l_level;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 2, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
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
      if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
      {
        abort();
      }
      return false;
    }
    hxc_array_b0c1cde1_element_destroy(NULL, &hxc_l_tmp_array_element_owner_n7);
  }
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return true;
}

void hxc_caxecraft_app_CaxecraftApp_drawActionNotice(struct hxc_caxecraft_app_HudView hxc_l_view_h46e0477f6c8c, struct hxc_caxecraft_app_HudLayout hxc_l_layout, struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_uiCatalog, int32_t hxc_l_locale, struct Color hxc_l_color)
{
  const void *volatile hxc_l_gc_roots[20] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_view_h46e0477f6c8c.hxc_presentation;
  hxc_l_gc_roots[1] = (const void *)hxc_l_uiCatalog;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 20, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_value1_h8083c77abef1 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n12 = { 0 };
  hxc_string hxc_l_value1_hcc0aadb7327e = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n16 = { 0 };
  hxc_string hxc_l_value1_h8e8b2756499b = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n20 = { 0 };
  hxc_string hxc_l_value1_h3190ed06a543 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n24 = { 0 };
  hxc_string hxc_l_value1_hf85dde4e45a2 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n28 = { 0 };
  hxc_string hxc_l_value1_hd569e5ccca2d = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n33 = { 0 };
  hxc_string hxc_l_value1_h2b5360448266 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n37 = { 0 };
  hxc_string hxc_l_value1_h7c5304e99048 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n41 = { 0 };
  hxc_string hxc_l_value1_h922956e85c39 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n47 = { 0 };
  hxc_string hxc_l_tmp_static_call_argument_1_owner_n48 = { 0 };
  hxc_string hxc_l_tmp_instance_call_argument_1_owner_n8 = { 0 };
  hxc_string hxc_l_value = (hxc_string){ (const uint8_t *)"", 0, true, NULL };
  if (hxc_string_retain(hxc_l_value) != HXC_STATUS_OK)
  {
    abort();
  }
  struct Color hxc_l_noticeColor = hxc_l_color;
  struct hxc_caxecraft_app_HudFeedbackView hxc_l_feedback = hxc_l_view_h46e0477f6c8c.hxc_feedback;
  if (!hxc_l_view_h46e0477f6c8c.hxc_pointerCaptured)
  {
    if (hxc_l_uiCatalog == NULL)
    {
      abort();
    }
    hxc_string hxc_l_tmp_call_result_n3 = hxc_caxecraft_input_ControlPrompts_capturePromptMessage(hxc_l_view_h46e0477f6c8c.hxc_promptDevice);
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
      hxc_l_gc_roots[2] = (const void *)hxc_l_view_h46e0477f6c8c.hxc_presentation;
      struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_view_ha632e10bdf8a = hxc_l_view_h46e0477f6c8c.hxc_presentation;
      hxc_string hxc_l_tmp_call_result_n8 = hxc_caxecraft_app_GameplayMessage_gameplayMessageId(15);
      hxc_l_value1_h8083c77abef1 = hxc_l_tmp_call_result_n8;
      hxc_string hxc_l_value2_h3c4cec64eef4 = { 0 };
      switch (hxc_l_locale) {
        case 0:
          {
            hxc_l_value2_h3c4cec64eef4 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
            if (hxc_string_retain(hxc_l_value2_h3c4cec64eef4) != HXC_STATUS_OK)
            {
              abort();
            }
            break;
          }
        case 1:
          {
            hxc_l_value2_h3c4cec64eef4 = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
            if (hxc_string_retain(hxc_l_value2_h3c4cec64eef4) != HXC_STATUS_OK)
            {
              abort();
            }
            break;
          }
        default:
          {
            hxc_l_value2_h3c4cec64eef4 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
            if (hxc_string_retain(hxc_l_value2_h3c4cec64eef4) != HXC_STATUS_OK)
            {
              abort();
            }
            break;
          }
      }
      hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n9 = hxc_l_value2_h3c4cec64eef4;
      hxc_l_tmp_managed_flow_owner_n12 = hxc_l_tmp_managed_flow_carrier_move_result_n9;
      struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n10 = hxc_l_view_ha632e10bdf8a;
      hxc_l_gc_roots[3] = (const void *)hxc_l_tmp_load_result_n10;
      if (hxc_l_tmp_load_result_n10 == NULL)
      {
        abort();
      }
      hxc_string hxc_l_tmp_load_result_n11 = hxc_l_value1_h8083c77abef1;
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
      if (hxc_string_release(&hxc_l_value1_h8083c77abef1) != HXC_STATUS_OK)
      {
        abort();
      }
    }
    else
    {
      if (hxc_l_feedback.hxc_inventoryFullReason == 1)
      {
        hxc_l_gc_roots[4] = (const void *)hxc_l_view_h46e0477f6c8c.hxc_presentation;
        struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_view_h5fbe1e2e4bd9 = hxc_l_view_h46e0477f6c8c.hxc_presentation;
        hxc_string hxc_l_tmp_call_result_n17 = hxc_caxecraft_app_GameplayMessage_gameplayMessageId(3);
        hxc_l_value1_hcc0aadb7327e = hxc_l_tmp_call_result_n17;
        hxc_string hxc_l_value2_hb80a3434a179 = { 0 };
        switch (hxc_l_locale) {
          case 0:
            {
              hxc_l_value2_hb80a3434a179 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
              if (hxc_string_retain(hxc_l_value2_hb80a3434a179) != HXC_STATUS_OK)
              {
                abort();
              }
              break;
            }
          case 1:
            {
              hxc_l_value2_hb80a3434a179 = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
              if (hxc_string_retain(hxc_l_value2_hb80a3434a179) != HXC_STATUS_OK)
              {
                abort();
              }
              break;
            }
          default:
            {
              hxc_l_value2_hb80a3434a179 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
              if (hxc_string_retain(hxc_l_value2_hb80a3434a179) != HXC_STATUS_OK)
              {
                abort();
              }
              break;
            }
        }
        hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n18 = hxc_l_value2_hb80a3434a179;
        hxc_l_tmp_managed_flow_owner_n16 = hxc_l_tmp_managed_flow_carrier_move_result_n18;
        struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n19 = hxc_l_view_h5fbe1e2e4bd9;
        hxc_l_gc_roots[5] = (const void *)hxc_l_tmp_load_result_n19;
        if (hxc_l_tmp_load_result_n19 == NULL)
        {
          abort();
        }
        hxc_string hxc_l_tmp_load_result_n20 = hxc_l_value1_hcc0aadb7327e;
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
        if (hxc_string_release(&hxc_l_value1_hcc0aadb7327e) != HXC_STATUS_OK)
        {
          abort();
        }
      }
      else
      {
        if (hxc_l_feedback.hxc_inventoryFullReason == 2)
        {
          hxc_l_gc_roots[6] = (const void *)hxc_l_view_h46e0477f6c8c.hxc_presentation;
          struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_view_h886226e9a2d6 = hxc_l_view_h46e0477f6c8c.hxc_presentation;
          hxc_string hxc_l_tmp_call_result_n26 = hxc_caxecraft_app_GameplayMessage_gameplayMessageId(4);
          hxc_l_value1_h8e8b2756499b = hxc_l_tmp_call_result_n26;
          hxc_string hxc_l_value2_h18de4a3e024e = { 0 };
          switch (hxc_l_locale) {
            case 0:
              {
                hxc_l_value2_h18de4a3e024e = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                if (hxc_string_retain(hxc_l_value2_h18de4a3e024e) != HXC_STATUS_OK)
                {
                  abort();
                }
                break;
              }
            case 1:
              {
                hxc_l_value2_h18de4a3e024e = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                if (hxc_string_retain(hxc_l_value2_h18de4a3e024e) != HXC_STATUS_OK)
                {
                  abort();
                }
                break;
              }
            default:
              {
                hxc_l_value2_h18de4a3e024e = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                if (hxc_string_retain(hxc_l_value2_h18de4a3e024e) != HXC_STATUS_OK)
                {
                  abort();
                }
                break;
              }
          }
          hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n27 = hxc_l_value2_h18de4a3e024e;
          hxc_l_tmp_managed_flow_owner_n20 = hxc_l_tmp_managed_flow_carrier_move_result_n27;
          struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n28 = hxc_l_view_h886226e9a2d6;
          hxc_l_gc_roots[7] = (const void *)hxc_l_tmp_load_result_n28;
          if (hxc_l_tmp_load_result_n28 == NULL)
          {
            abort();
          }
          hxc_string hxc_l_tmp_load_result_n29 = hxc_l_value1_h8e8b2756499b;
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
          if (hxc_string_release(&hxc_l_value1_h8e8b2756499b) != HXC_STATUS_OK)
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
            hxc_string hxc_l_tmp_instance_call_result_n34 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_locale, (hxc_string){ (const uint8_t *)"place_blocked", 13, true, NULL });
            if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_value = hxc_l_tmp_instance_call_result_n34;
          }
          else
          {
            if (hxc_l_feedback.hxc_enemyDefeated)
            {
              hxc_l_gc_roots[8] = (const void *)hxc_l_view_h46e0477f6c8c.hxc_presentation;
              struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_view_ha31735c6826e = hxc_l_view_h46e0477f6c8c.hxc_presentation;
              hxc_string hxc_l_tmp_call_result_n37 = hxc_caxecraft_app_GameplayMessage_gameplayMessageId(8);
              hxc_l_value1_h3190ed06a543 = hxc_l_tmp_call_result_n37;
              hxc_string hxc_l_value2_hdad67a09e7ae = { 0 };
              switch (hxc_l_locale) {
                case 0:
                  {
                    hxc_l_value2_hdad67a09e7ae = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                    if (hxc_string_retain(hxc_l_value2_hdad67a09e7ae) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    break;
                  }
                case 1:
                  {
                    hxc_l_value2_hdad67a09e7ae = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                    if (hxc_string_retain(hxc_l_value2_hdad67a09e7ae) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    break;
                  }
                default:
                  {
                    hxc_l_value2_hdad67a09e7ae = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                    if (hxc_string_retain(hxc_l_value2_hdad67a09e7ae) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    break;
                  }
              }
              hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n38 = hxc_l_value2_hdad67a09e7ae;
              hxc_l_tmp_managed_flow_owner_n24 = hxc_l_tmp_managed_flow_carrier_move_result_n38;
              struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n39 = hxc_l_view_ha31735c6826e;
              hxc_l_gc_roots[9] = (const void *)hxc_l_tmp_load_result_n39;
              if (hxc_l_tmp_load_result_n39 == NULL)
              {
                abort();
              }
              hxc_string hxc_l_tmp_load_result_n40 = hxc_l_value1_h3190ed06a543;
              hxc_string hxc_l_tmp_instance_call_result_n42 = hxc_caxecraft_content_RuntimeLevelPresentation_message(hxc_l_tmp_load_result_n39, hxc_l_tmp_load_result_n40, hxc_l_tmp_managed_flow_owner_n24);
              if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_l_value = hxc_l_tmp_instance_call_result_n42;
              if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n24) != HXC_STATUS_OK)
              {
                abort();
              }
              if (hxc_string_release(&hxc_l_value1_h3190ed06a543) != HXC_STATUS_OK)
              {
                abort();
              }
            }
            else
            {
              if (hxc_l_feedback.hxc_strikeHit)
              {
                hxc_l_gc_roots[10] = (const void *)hxc_l_view_h46e0477f6c8c.hxc_presentation;
                struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_view_h55df421ea0f0 = hxc_l_view_h46e0477f6c8c.hxc_presentation;
                hxc_string hxc_l_tmp_call_result_n45 = hxc_caxecraft_app_GameplayMessage_gameplayMessageId(5);
                hxc_l_value1_hf85dde4e45a2 = hxc_l_tmp_call_result_n45;
                hxc_string hxc_l_value2_hdb84c2056c52 = { 0 };
                switch (hxc_l_locale) {
                  case 0:
                    {
                      hxc_l_value2_hdb84c2056c52 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                      if (hxc_string_retain(hxc_l_value2_hdb84c2056c52) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      break;
                    }
                  case 1:
                    {
                      hxc_l_value2_hdb84c2056c52 = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                      if (hxc_string_retain(hxc_l_value2_hdb84c2056c52) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      break;
                    }
                  default:
                    {
                      hxc_l_value2_hdb84c2056c52 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                      if (hxc_string_retain(hxc_l_value2_hdb84c2056c52) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      break;
                    }
                }
                hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n46 = hxc_l_value2_hdb84c2056c52;
                hxc_l_tmp_managed_flow_owner_n28 = hxc_l_tmp_managed_flow_carrier_move_result_n46;
                struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n47 = hxc_l_view_h55df421ea0f0;
                hxc_l_gc_roots[11] = (const void *)hxc_l_tmp_load_result_n47;
                if (hxc_l_tmp_load_result_n47 == NULL)
                {
                  abort();
                }
                hxc_string hxc_l_tmp_load_result_n48 = hxc_l_value1_hf85dde4e45a2;
                hxc_string hxc_l_tmp_instance_call_result_n50 = hxc_caxecraft_content_RuntimeLevelPresentation_message(hxc_l_tmp_load_result_n47, hxc_l_tmp_load_result_n48, hxc_l_tmp_managed_flow_owner_n28);
                if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_l_value = hxc_l_tmp_instance_call_result_n50;
                if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n28) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_string_release(&hxc_l_value1_hf85dde4e45a2) != HXC_STATUS_OK)
                {
                  abort();
                }
              }
              else
              {
                if (hxc_l_feedback.hxc_pickedUp)
                {
                  hxc_l_gc_roots[12] = (const void *)hxc_l_view_h46e0477f6c8c.hxc_presentation;
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_view_h776dc83c0a0f = hxc_l_view_h46e0477f6c8c.hxc_presentation;
                  int32_t hxc_l_tmp_record_field_load_result_n53 = hxc_l_feedback.hxc_pickupAmount;
                  int32_t hxc_l_tmp_conditional_result_n31 = 0;
                  if (hxc_l_tmp_record_field_load_result_n53 == 1)
                  {
                    hxc_l_tmp_conditional_result_n31 = 0;
                  }
                  else
                  {
                    hxc_l_tmp_conditional_result_n31 = 1;
                  }
                  hxc_string hxc_l_tmp_call_result_n55 = hxc_caxecraft_app_GameplayMessage_gameplayMessageId(hxc_l_tmp_conditional_result_n31);
                  hxc_l_value1_hd569e5ccca2d = hxc_l_tmp_call_result_n55;
                  hxc_string hxc_l_value2_h436c23216811 = { 0 };
                  switch (hxc_l_locale) {
                    case 0:
                      {
                        hxc_l_value2_h436c23216811 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                        if (hxc_string_retain(hxc_l_value2_h436c23216811) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        break;
                      }
                    case 1:
                      {
                        hxc_l_value2_h436c23216811 = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                        if (hxc_string_retain(hxc_l_value2_h436c23216811) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        break;
                      }
                    default:
                      {
                        hxc_l_value2_h436c23216811 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                        if (hxc_string_retain(hxc_l_value2_h436c23216811) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        break;
                      }
                  }
                  hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n56 = hxc_l_value2_h436c23216811;
                  hxc_l_tmp_managed_flow_owner_n33 = hxc_l_tmp_managed_flow_carrier_move_result_n56;
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n57 = hxc_l_view_h776dc83c0a0f;
                  hxc_l_gc_roots[13] = (const void *)hxc_l_tmp_load_result_n57;
                  if (hxc_l_tmp_load_result_n57 == NULL)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_load_result_n58 = hxc_l_value1_hd569e5ccca2d;
                  hxc_string hxc_l_tmp_instance_call_result_n60 = hxc_caxecraft_content_RuntimeLevelPresentation_message(hxc_l_tmp_load_result_n57, hxc_l_tmp_load_result_n58, hxc_l_tmp_managed_flow_owner_n33);
                  if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_l_value = hxc_l_tmp_instance_call_result_n60;
                  if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n33) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  if (hxc_string_release(&hxc_l_value1_hd569e5ccca2d) != HXC_STATUS_OK)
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
                      hxc_l_gc_roots[14] = (const void *)hxc_l_view_h46e0477f6c8c.hxc_presentation;
                      struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_view_h03d234cbe461 = hxc_l_view_h46e0477f6c8c.hxc_presentation;
                      hxc_string hxc_l_tmp_call_result_n64 = hxc_caxecraft_app_GameplayMessage_gameplayMessageId(2);
                      hxc_l_value1_h2b5360448266 = hxc_l_tmp_call_result_n64;
                      hxc_string hxc_l_value2_h977519e15d66 = { 0 };
                      switch (hxc_l_locale) {
                        case 0:
                          {
                            hxc_l_value2_h977519e15d66 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                            if (hxc_string_retain(hxc_l_value2_h977519e15d66) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            break;
                          }
                        case 1:
                          {
                            hxc_l_value2_h977519e15d66 = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                            if (hxc_string_retain(hxc_l_value2_h977519e15d66) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            break;
                          }
                        default:
                          {
                            hxc_l_value2_h977519e15d66 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                            if (hxc_string_retain(hxc_l_value2_h977519e15d66) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            break;
                          }
                      }
                      hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n65 = hxc_l_value2_h977519e15d66;
                      hxc_l_tmp_managed_flow_owner_n37 = hxc_l_tmp_managed_flow_carrier_move_result_n65;
                      struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n66 = hxc_l_view_h03d234cbe461;
                      hxc_l_gc_roots[15] = (const void *)hxc_l_tmp_load_result_n66;
                      if (hxc_l_tmp_load_result_n66 == NULL)
                      {
                        abort();
                      }
                      hxc_string hxc_l_tmp_load_result_n67 = hxc_l_value1_h2b5360448266;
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
                      if (hxc_string_release(&hxc_l_value1_h2b5360448266) != HXC_STATUS_OK)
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
                        hxc_string hxc_l_tmp_instance_call_result_n71 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_locale, (hxc_string){ (const uint8_t *)"health_full", 11, true, NULL });
                        if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        hxc_l_value = hxc_l_tmp_instance_call_result_n71;
                      }
                      else
                      {
                        if (hxc_l_feedback.hxc_recoveryDecision == 3)
                        {
                          hxc_l_gc_roots[16] = (const void *)hxc_l_view_h46e0477f6c8c.hxc_presentation;
                          struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_view_hdbb4468e5e36 = hxc_l_view_h46e0477f6c8c.hxc_presentation;
                          hxc_string hxc_l_tmp_call_result_n74 = hxc_caxecraft_app_GameplayMessage_gameplayMessageId(13);
                          hxc_l_value1_h7c5304e99048 = hxc_l_tmp_call_result_n74;
                          hxc_string hxc_l_value2_h6a1e2b55fa50 = { 0 };
                          switch (hxc_l_locale) {
                            case 0:
                              {
                                hxc_l_value2_h6a1e2b55fa50 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                                if (hxc_string_retain(hxc_l_value2_h6a1e2b55fa50) != HXC_STATUS_OK)
                                {
                                  abort();
                                }
                                break;
                              }
                            case 1:
                              {
                                hxc_l_value2_h6a1e2b55fa50 = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                                if (hxc_string_retain(hxc_l_value2_h6a1e2b55fa50) != HXC_STATUS_OK)
                                {
                                  abort();
                                }
                                break;
                              }
                            default:
                              {
                                hxc_l_value2_h6a1e2b55fa50 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                                if (hxc_string_retain(hxc_l_value2_h6a1e2b55fa50) != HXC_STATUS_OK)
                                {
                                  abort();
                                }
                                break;
                              }
                          }
                          hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n75 = hxc_l_value2_h6a1e2b55fa50;
                          hxc_l_tmp_managed_flow_owner_n41 = hxc_l_tmp_managed_flow_carrier_move_result_n75;
                          struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n76 = hxc_l_view_hdbb4468e5e36;
                          hxc_l_gc_roots[17] = (const void *)hxc_l_tmp_load_result_n76;
                          if (hxc_l_tmp_load_result_n76 == NULL)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_load_result_n77 = hxc_l_value1_h7c5304e99048;
                          hxc_string hxc_l_tmp_instance_call_result_n79 = hxc_caxecraft_content_RuntimeLevelPresentation_message(hxc_l_tmp_load_result_n76, hxc_l_tmp_load_result_n77, hxc_l_tmp_managed_flow_owner_n41);
                          if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_l_value = hxc_l_tmp_instance_call_result_n79;
                          if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n41) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          if (hxc_string_release(&hxc_l_value1_h7c5304e99048) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                        }
                      }
                    }
                  }
                  else
                  {
                    if (hxc_l_view_h46e0477f6c8c.hxc_character.hxc_aquaticEquipmentVisible)
                    {
                      if (hxc_l_uiCatalog == NULL)
                      {
                        abort();
                      }
                      hxc_string hxc_l_tmp_instance_call_result_n82 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_locale, (hxc_string){ (const uint8_t *)"aquatic_gear_equipped", 21, true, NULL });
                      if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_l_value = hxc_l_tmp_instance_call_result_n82;
                    }
                    else
                    {
                      if (hxc_l_view_h46e0477f6c8c.hxc_interactionPrompt != hxc_caxecraft_app_InteractionPrompt_NoInteractionPrompt)
                      {
                        int32_t hxc_l_tmp_conditional_result_n43 = 0;
                        if (hxc_l_view_h46e0477f6c8c.hxc_interactionPrompt == hxc_caxecraft_app_InteractionPrompt_TalkInteractionPrompt)
                        {
                          hxc_l_tmp_conditional_result_n43 = 11;
                        }
                        else
                        {
                          hxc_l_tmp_conditional_result_n43 = 12;
                        }
                        int32_t hxc_l_message = hxc_l_tmp_conditional_result_n43;
                        hxc_l_gc_roots[18] = (const void *)hxc_l_view_h46e0477f6c8c.hxc_presentation;
                        struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_view1 = hxc_l_view_h46e0477f6c8c.hxc_presentation;
                        hxc_string hxc_l_tmp_call_result_n90 = hxc_caxecraft_app_GameplayMessage_gameplayMessageId(hxc_l_message);
                        hxc_l_value1_h922956e85c39 = hxc_l_tmp_call_result_n90;
                        hxc_string hxc_l_value2_h0bf50e802028 = { 0 };
                        switch (hxc_l_locale) {
                          case 0:
                            {
                              hxc_l_value2_h0bf50e802028 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                              if (hxc_string_retain(hxc_l_value2_h0bf50e802028) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              break;
                            }
                          case 1:
                            {
                              hxc_l_value2_h0bf50e802028 = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                              if (hxc_string_retain(hxc_l_value2_h0bf50e802028) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              break;
                            }
                          default:
                            {
                              hxc_l_value2_h0bf50e802028 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                              if (hxc_string_retain(hxc_l_value2_h0bf50e802028) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              break;
                            }
                        }
                        hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n91 = hxc_l_value2_h0bf50e802028;
                        hxc_l_tmp_managed_flow_owner_n47 = hxc_l_tmp_managed_flow_carrier_move_result_n91;
                        struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n92 = hxc_l_view1;
                        hxc_l_gc_roots[19] = (const void *)hxc_l_tmp_load_result_n92;
                        if (hxc_l_tmp_load_result_n92 == NULL)
                        {
                          abort();
                        }
                        hxc_string hxc_l_tmp_load_result_n93 = hxc_l_value1_h922956e85c39;
                        hxc_string hxc_l_tmp_instance_call_result_n95 = hxc_caxecraft_content_RuntimeLevelPresentation_message(hxc_l_tmp_load_result_n92, hxc_l_tmp_load_result_n93, hxc_l_tmp_managed_flow_owner_n47);
                        if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        hxc_l_value = hxc_l_tmp_instance_call_result_n95;
                        if (hxc_l_view_h46e0477f6c8c.hxc_promptDevice == 1)
                        {
                          hxc_string hxc_l_tmp_load_result_n97 = hxc_l_value;
                          if (hxc_l_uiCatalog == NULL)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_instance_call_result_n98 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_locale, (hxc_string){ (const uint8_t *)"interaction_control_gamepad", 27, true, NULL });
                          hxc_l_tmp_static_call_argument_1_owner_n48 = hxc_l_tmp_instance_call_result_n98;
                          hxc_string hxc_l_tmp_call_result_n100 = hxc_caxecraft_input_ControlPrompts_gamepadInteractionPrompt(hxc_l_tmp_load_result_n97, hxc_l_tmp_static_call_argument_1_owner_n48);
                          if (hxc_string_release(&hxc_l_value) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_l_value = hxc_l_tmp_call_result_n100;
                          if (hxc_string_release(&hxc_l_tmp_static_call_argument_1_owner_n48) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                        }
                        if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n47) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        if (hxc_string_release(&hxc_l_value1_h922956e85c39) != HXC_STATUS_OK)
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
  hxc_string hxc_l_tmp_load_result_n101 = hxc_l_value;
  if (hxc_l_tmp_load_result_n101.data == NULL)
  {
    abort();
  }
  int32_t hxc_l_tmp_string_length_result_n102;
  if (hxc_string_haxe_length(hxc_l_tmp_load_result_n101, &hxc_l_tmp_string_length_result_n102) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_l_tmp_string_length_result_n102 > 0)
  {
    struct hxc_caxecraft_app_HudRectangle hxc_l_tmp_static_call_argument_0_n49 = hxc_l_layout.hxc_action;
    hxc_string hxc_l_tmp_static_call_argument_1_n50 = hxc_l_value;
    int32_t hxc_l_tmp_conditional_result_n51 = 0;
    if (hxc_l_layout.hxc_compact)
    {
      hxc_l_tmp_conditional_result_n51 = 13;
    }
    else
    {
      hxc_l_tmp_conditional_result_n51 = 15;
    }
    int32_t hxc_l_tmp_static_call_argument_2_n52 = hxc_l_tmp_conditional_result_n51;
    struct Color hxc_l_tmp_static_call_argument_3_n53 = hxc_l_noticeColor;
    struct Color hxc_l_tmp_static_call_argument_4_n54 = (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 };
    int32_t hxc_l_tmp_conditional_result_n55 = 0;
    if (hxc_l_layout.hxc_compact)
    {
      hxc_l_tmp_conditional_result_n55 = 31;
    }
    else
    {
      hxc_l_tmp_conditional_result_n55 = 38;
    }
    int32_t hxc_l_tmp_conditional_load_result_n110 = hxc_l_tmp_conditional_result_n55;
    struct hxc_caxecraft_app_HudRectangle hxc_l_tmp_static_call_argument_0_load_result_n111 = hxc_l_tmp_static_call_argument_0_n49;
    hxc_string hxc_l_tmp_static_call_argument_1_load_result_n112 = hxc_l_tmp_static_call_argument_1_n50;
    int32_t hxc_l_tmp_static_call_argument_2_load_result_n113 = hxc_l_tmp_static_call_argument_2_n52;
    struct Color hxc_l_tmp_static_call_argument_3_load_result_n114 = hxc_l_tmp_static_call_argument_3_n53;
    hxc_caxecraft_app_CaxecraftApp_drawNoticePanel(hxc_l_tmp_static_call_argument_0_load_result_n111, hxc_l_tmp_static_call_argument_1_load_result_n112, hxc_l_tmp_static_call_argument_2_load_result_n113, hxc_l_tmp_static_call_argument_3_load_result_n114, hxc_l_tmp_static_call_argument_4_n54, hxc_l_tmp_conditional_load_result_n110);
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

void hxc_caxecraft_app_CaxecraftApp_drawActors(struct Camera3D hxc_l_camera, struct Texture hxc_l_entityTexture, bool hxc_l_entityTextureReady, struct hxc_caxecraft_app_RuntimeTextureAtlasCatalog *hxc_l_runtimeTextures, struct hxc_array_ref *hxc_l_dialogueActors, struct hxc_caxecraft_app_PlayableLevelView *hxc_l_level, struct hxc_array_ref *hxc_l_enemies, struct hxc_array_ref *hxc_l_berryDrops)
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
  int32_t hxc_l_g_hc6038c2bb0aa = 0;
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
    int32_t hxc_l_tmp_load_result_n2 = hxc_l_g_hc6038c2bb0aa;
    if (!(hxc_l_tmp_load_result_n2 < hxc_l_g1))
    {
      break;
    }
    int32_t hxc_l_tmp_increment_load_result_n4 = hxc_l_g_hc6038c2bb0aa;
    hxc_l_g_hc6038c2bb0aa = hxc_i32_add_wrapping(hxc_l_tmp_increment_load_result_n4, 1);
    int32_t hxc_l_index = hxc_l_tmp_increment_load_result_n4;
    struct hxc_caxecraft_domain_Character hxc_l_tmp_array_get_result_n6;
    if (hxc_array_ref_get_copy(hxc_l_dialogueActors, (size_t)hxc_l_index, &hxc_l_tmp_array_get_result_n6) != HXC_STATUS_OK)
    {
      abort();
    }
    struct hxc_caxecraft_domain_Character hxc_l_actor = hxc_l_tmp_array_get_result_n6;
    double hxc_l_y_hd556a36e8800 = hxc_l_actor.hxc_body.hxc_y + 0.76;
    double hxc_l_z_h27198ca845e1 = hxc_l_actor.hxc_body.hxc_z;
    double hxc_l_tmp_record_field_load_result_n9 = hxc_l_actor.hxc_body.hxc_x;
    double hxc_l_tmp_load_result_n10 = hxc_l_y_hd556a36e8800;
    struct Vector3 hxc_l_position = (struct Vector3){ .x = (float)hxc_l_tmp_record_field_load_result_n9, .y = (float)hxc_l_tmp_load_result_n10, .z = (float)hxc_l_z_h27198ca845e1 };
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
      double hxc_l_y_h572d30c50f9a = hxc_l_actor.hxc_body.hxc_y + 0.54;
      double hxc_l_z_he1fba09045c3 = hxc_l_actor.hxc_body.hxc_z;
      double hxc_l_tmp_record_field_load_result_n27 = hxc_l_actor.hxc_body.hxc_x;
      double hxc_l_tmp_load_result_n28 = hxc_l_y_h572d30c50f9a;
      DrawCube((struct Vector3){ .x = (float)hxc_l_tmp_record_field_load_result_n27, .y = (float)hxc_l_tmp_load_result_n28, .z = (float)hxc_l_z_he1fba09045c3 }, (float)0.50, (float)0.86, (float)0.42, (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 });
      double hxc_l_y_h12b34cd55c5c = hxc_l_actor.hxc_body.hxc_y + 1.18;
      double hxc_l_z_h3643515b44e8 = hxc_l_actor.hxc_body.hxc_z;
      double hxc_l_tmp_record_field_load_result_n34 = hxc_l_actor.hxc_body.hxc_x;
      double hxc_l_tmp_load_result_n35 = hxc_l_y_h12b34cd55c5c;
      DrawCube((struct Vector3){ .x = (float)hxc_l_tmp_record_field_load_result_n34, .y = (float)hxc_l_tmp_load_result_n35, .z = (float)hxc_l_z_h3643515b44e8 }, (float)0.44, (float)0.44, (float)0.44, (struct Color){ .r = 228, .g = 239, .b = 227, .a = 255 });
      double hxc_l_y_hca141ace43a5 = hxc_l_actor.hxc_body.hxc_y + 1.41;
      double hxc_l_z_hee3a6a19d3ab = hxc_l_actor.hxc_body.hxc_z;
      double hxc_l_tmp_record_field_load_result_n41 = hxc_l_actor.hxc_body.hxc_x;
      double hxc_l_tmp_load_result_n42 = hxc_l_y_hca141ace43a5;
      DrawCube((struct Vector3){ .x = (float)hxc_l_tmp_record_field_load_result_n41, .y = (float)hxc_l_tmp_load_result_n42, .z = (float)hxc_l_z_hee3a6a19d3ab }, (float)0.48, (float)0.16, (float)0.48, (struct Color){ .r = 15, .g = 27, .b = 39, .a = 220 });
    }
  }
  int32_t hxc_l_g_h2dca5835c4dc = 0;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n46 = hxc_l_g_h2dca5835c4dc;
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
    if (hxc_array_ref_get_copy(hxc_l_enemies, (size_t)hxc_l_g_h2dca5835c4dc, &hxc_l_tmp_array_get_result_n49) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_array_element_owner_n25 = hxc_l_tmp_array_get_result_n49;
    hxc_l_observed = hxc_l_tmp_array_element_owner_n25;
    if (hxc_record_9d4802c2_retain(&hxc_l_observed) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_g_h2dca5835c4dc = hxc_i32_add_wrapping(hxc_l_g_h2dca5835c4dc, 1);
    hxc_caxecraft_app_CaxecraftApp_drawEnemy(hxc_l_camera, hxc_l_entityTexture, hxc_l_entityTextureReady, hxc_l_runtimeTextures, hxc_l_observed);
    hxc_record_9d4802c2_destroy(&hxc_l_observed);
    hxc_array_d2712f07_element_destroy(NULL, &hxc_l_tmp_array_element_owner_n25);
  }
  int32_t hxc_l_g_h6985f6cae1f1 = 0;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n53 = hxc_l_g_h6985f6cae1f1;
    int32_t hxc_l_tmp_array_length_result_n54;
    if (hxc_array_ref_length(hxc_l_berryDrops, &hxc_l_tmp_array_length_result_n54) != HXC_STATUS_OK)
    {
      abort();
    }
    if (!(hxc_l_tmp_load_result_n53 < hxc_l_tmp_array_length_result_n54))
    {
      break;
    }
    struct hxc_caxecraft_gameplay_BerryDropState hxc_l_tmp_array_get_result_n56;
    if (hxc_array_ref_get_copy(hxc_l_berryDrops, (size_t)hxc_l_g_h6985f6cae1f1, &hxc_l_tmp_array_get_result_n56) != HXC_STATUS_OK)
    {
      abort();
    }
    struct hxc_caxecraft_gameplay_BerryDropState hxc_l_berryDrop = hxc_l_tmp_array_get_result_n56;
    hxc_l_g_h6985f6cae1f1 = hxc_i32_add_wrapping(hxc_l_g_h6985f6cae1f1, 1);
    if (hxc_l_berryDrop.hxc_active)
    {
      double hxc_l_y_h20b0222c019d = hxc_l_berryDrop.hxc_y;
      double hxc_l_z_h84831e2cff5f = hxc_l_berryDrop.hxc_z;
      double hxc_l_tmp_record_field_load_result_n61 = hxc_l_berryDrop.hxc_x;
      double hxc_l_tmp_load_result_n62 = hxc_l_y_h20b0222c019d;
      DrawCube((struct Vector3){ .x = (float)(hxc_l_tmp_record_field_load_result_n61 - 0.12), .y = (float)hxc_l_tmp_load_result_n62, .z = (float)hxc_l_z_h84831e2cff5f }, (float)0.18, (float)0.18, (float)0.18, (struct Color){ .r = 174, .g = 78, .b = 136, .a = 255 });
      double hxc_l_y_h8d32203d1e34 = hxc_l_berryDrop.hxc_y;
      double hxc_l_z_he5811f629c05 = hxc_l_berryDrop.hxc_z;
      double hxc_l_tmp_record_field_load_result_n68 = hxc_l_berryDrop.hxc_x;
      double hxc_l_tmp_load_result_n69 = hxc_l_y_h8d32203d1e34;
      DrawCube((struct Vector3){ .x = (float)(hxc_l_tmp_record_field_load_result_n68 + 0.12), .y = (float)hxc_l_tmp_load_result_n69, .z = (float)hxc_l_z_he5811f629c05 }, (float)0.18, (float)0.18, (float)0.18, (struct Color){ .r = 174, .g = 78, .b = 136, .a = 255 });
    }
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

void hxc_caxecraft_app_CaxecraftApp_drawConversation(struct hxc_caxecraft_app_HudView hxc_l_view, struct hxc_caxecraft_app_HudResources hxc_l_resources, struct hxc_caxecraft_app_RuntimeTextureAtlasCatalog *hxc_l_runtimeTextures, struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_uiCatalog, int32_t hxc_l_locale, int32_t hxc_l_width_h1f5599b07e64, int32_t hxc_l_height_hc252a3fef38b, struct Color hxc_l_color)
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
  hxc_string hxc_l_source_h77f4163403c0 = { 0 };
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
  struct hxc_caxecraft_app_HudModalLayout hxc_l_tmp_call_result_n6 = hxc_caxecraft_app_HudLayout_hudModalLayout(hxc_l_width_h1f5599b07e64, hxc_l_height_hc252a3fef38b, false);
  struct hxc_caxecraft_app_HudModalLayout hxc_l_layout = hxc_l_tmp_call_result_n6;
  struct hxc_caxecraft_app_HudRectangle hxc_l_panel = hxc_l_layout.hxc_conversation;
  struct hxc_caxecraft_app_HudRectangle hxc_l_portrait = hxc_l_layout.hxc_conversationPortrait;
  struct hxc_caxecraft_app_HudRectangle hxc_l_textArea = hxc_l_layout.hxc_conversationText;
  struct hxc_caxecraft_app_HudRectangle hxc_l_help = hxc_l_layout.hxc_conversationHelp;
  int32_t hxc_l_x_he18e0dc263ef = hxc_l_panel.hxc_x;
  int32_t hxc_l_y_hdde174fc14dd = hxc_l_panel.hxc_y;
  int32_t hxc_l_width_h9993cd0049a6 = hxc_l_panel.hxc_width;
  int32_t hxc_l_height_h1b441ac37a1e = hxc_l_panel.hxc_height;
  struct Color hxc_l_this1_h8c512161a5d2 = (struct Color){ .r = 15, .g = 27, .b = 39, .a = 220 };
  int32_t hxc_l_tmp_load_result_n16 = hxc_l_x_he18e0dc263ef;
  int32_t hxc_l_tmp_load_result_n17 = hxc_l_y_hdde174fc14dd;
  int32_t hxc_l_tmp_load_result_n18 = hxc_l_width_h9993cd0049a6;
  int32_t hxc_l_tmp_load_result_n19 = hxc_l_height_h1b441ac37a1e;
  DrawRectangle((int32_t)hxc_l_tmp_load_result_n16, (int32_t)hxc_l_tmp_load_result_n17, (int32_t)hxc_l_tmp_load_result_n18, (int32_t)hxc_l_tmp_load_result_n19, hxc_l_this1_h8c512161a5d2);
  int32_t hxc_l_x_h12f95104d281 = hxc_l_panel.hxc_x;
  int32_t hxc_l_y_hba8ddeeff160 = hxc_l_panel.hxc_y;
  int32_t hxc_l_width_h9b86db860772 = hxc_l_panel.hxc_width;
  int32_t hxc_l_height_h97fbb34a5968 = hxc_l_panel.hxc_height;
  struct Color hxc_l_this1_h4e82d6a7f84e = (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 };
  int32_t hxc_l_tmp_load_result_n26 = hxc_l_x_h12f95104d281;
  int32_t hxc_l_tmp_load_result_n27 = hxc_l_y_hba8ddeeff160;
  int32_t hxc_l_tmp_load_result_n28 = hxc_l_width_h9b86db860772;
  int32_t hxc_l_tmp_load_result_n29 = hxc_l_height_h97fbb34a5968;
  DrawRectangleLines((int32_t)hxc_l_tmp_load_result_n26, (int32_t)hxc_l_tmp_load_result_n27, (int32_t)hxc_l_tmp_load_result_n28, (int32_t)hxc_l_tmp_load_result_n29, hxc_l_this1_h4e82d6a7f84e);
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
    int32_t hxc_l_x_h1e2ca68debbb = hxc_l_portrait.hxc_x;
    int32_t hxc_l_y_ha6feb855a841 = hxc_l_portrait.hxc_y;
    int32_t hxc_l_width_h6b0d9b4197b2 = hxc_l_portrait.hxc_width;
    int32_t hxc_l_height_h0301704213fb = hxc_l_portrait.hxc_height;
    struct Color hxc_l_this1_h294dc45ea67f = (struct Color){ .r = 126, .g = 190, .b = 201, .a = 255 };
    int32_t hxc_l_tmp_load_result_n56 = hxc_l_x_h1e2ca68debbb;
    int32_t hxc_l_tmp_load_result_n57 = hxc_l_y_ha6feb855a841;
    int32_t hxc_l_tmp_load_result_n58 = hxc_l_width_h6b0d9b4197b2;
    int32_t hxc_l_tmp_load_result_n59 = hxc_l_height_h0301704213fb;
    DrawRectangle((int32_t)hxc_l_tmp_load_result_n56, (int32_t)hxc_l_tmp_load_result_n57, (int32_t)hxc_l_tmp_load_result_n58, (int32_t)hxc_l_tmp_load_result_n59, hxc_l_this1_h294dc45ea67f);
    int32_t hxc_l_x_h8389d618325e = hxc_l_portrait.hxc_x;
    int32_t hxc_l_y_hae5f550fbb1a = hxc_l_portrait.hxc_y;
    int32_t hxc_l_width_h3144b07fd2b8 = hxc_l_portrait.hxc_width;
    int32_t hxc_l_height_he86057b37255 = hxc_l_portrait.hxc_height;
    struct Color hxc_l_this1_h6091bc8e3957 = (struct Color){ .r = 228, .g = 239, .b = 227, .a = 255 };
    int32_t hxc_l_tmp_load_result_n66 = hxc_l_x_h8389d618325e;
    int32_t hxc_l_tmp_load_result_n67 = hxc_l_y_hae5f550fbb1a;
    int32_t hxc_l_tmp_load_result_n68 = hxc_l_width_h3144b07fd2b8;
    int32_t hxc_l_tmp_load_result_n69 = hxc_l_height_he86057b37255;
    DrawRectangleLines((int32_t)hxc_l_tmp_load_result_n66, (int32_t)hxc_l_tmp_load_result_n67, (int32_t)hxc_l_tmp_load_result_n68, (int32_t)hxc_l_tmp_load_result_n69, hxc_l_this1_h6091bc8e3957);
  }
  bool hxc_l_tmp_string_null_equality_result_n40 = hxc_l_view.hxc_conversationSpeaker.data == NULL;
  if (hxc_l_tmp_string_null_equality_result_n40)
  {
    int32_t hxc_l_x_hdf704a9c5f3b = hxc_l_textArea.hxc_x;
    int32_t hxc_l_y_hcae63aaaa30a = hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 18);
    struct Color hxc_l_this1_h50f2f536a413 = (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 };
    if (hxc_l_uiCatalog == NULL)
    {
      abort();
    }
    hxc_string hxc_l_tmp_instance_call_result_n76 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_locale, (hxc_string){ (const uint8_t *)"conversation_narrator", 21, true, NULL });
    hxc_l_tmp_cstring_arg_owner_owner_n44 = hxc_l_tmp_instance_call_result_n76;
    hxc_string hxc_l_tmp_cstring_arg_owner_borrow_result_n77 = hxc_l_tmp_cstring_arg_owner_owner_n44;
    int32_t hxc_l_tmp_load_result_n78 = hxc_l_x_hdf704a9c5f3b;
    int32_t hxc_l_tmp_load_result_n79 = hxc_l_y_hcae63aaaa30a;
    struct Color hxc_l_tmp_load_result_n80 = hxc_l_this1_h50f2f536a413;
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
      (void)hxc_l_view.hxc_conversationSpeakerName;
      hxc_l_tmp_conditional_managed_result_n46 = hxc_l_view.hxc_conversationSpeakerName;
      if (hxc_string_retain(hxc_l_tmp_conditional_managed_result_n46) != HXC_STATUS_OK)
      {
        abort();
      }
    }
    hxc_string hxc_l_tmp_conditional_managed_move_result_n87 = hxc_l_tmp_conditional_managed_result_n46;
    hxc_l_text = hxc_l_tmp_conditional_managed_move_result_n87;
    int32_t hxc_l_x_h73852fbfdf3b = hxc_l_textArea.hxc_x;
    int32_t hxc_l_y_had24202843c1 = hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 18);
    struct Color hxc_l_this1_ha84962dd1952 = (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 };
    hxc_string hxc_l_tmp_load_result_n91 = hxc_l_text;
    int32_t hxc_l_tmp_load_result_n92 = hxc_l_x_h73852fbfdf3b;
    int32_t hxc_l_tmp_load_result_n93 = hxc_l_y_had24202843c1;
    struct Color hxc_l_tmp_load_result_n94 = hxc_l_this1_ha84962dd1952;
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
  hxc_string hxc_l_source_h2786f7cd48eb = { 0 };
  switch (hxc_l_locale) {
    case 0:
      {
        hxc_l_source_h2786f7cd48eb = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
        if (hxc_string_retain(hxc_l_source_h2786f7cd48eb) != HXC_STATUS_OK)
        {
          abort();
        }
        break;
      }
    case 1:
      {
        hxc_l_source_h2786f7cd48eb = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
        if (hxc_string_retain(hxc_l_source_h2786f7cd48eb) != HXC_STATUS_OK)
        {
          abort();
        }
        break;
      }
    default:
      {
        hxc_l_source_h2786f7cd48eb = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
        if (hxc_string_retain(hxc_l_source_h2786f7cd48eb) != HXC_STATUS_OK)
        {
          abort();
        }
        break;
      }
  }
  hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n100 = hxc_l_source_h2786f7cd48eb;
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
  hxc_l_source_h77f4163403c0 = hxc_l_tmp_instance_call_result_n105;
  struct hxc_optional_caxecraft_app_ConversationState hxc_l_tmp_load_result_n106 = hxc_l_conversation;
  if (!hxc_l_tmp_load_result_n106.hxc_has_value)
  {
    abort();
  }
  hxc_string hxc_l_tmp_load_result_n109 = hxc_l_source_h77f4163403c0;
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
    hxc_string hxc_l_tmp_load_result_n114 = hxc_l_source_h77f4163403c0;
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
  hxc_string hxc_l_tmp_load_result_n117 = hxc_l_source_h77f4163403c0;
  if (hxc_l_tmp_load_result_n117.data == NULL)
  {
    abort();
  }
  hxc_string hxc_l_tmp_string_substring_result_n119 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
  if (hxc_string_substring(hxc_l_tmp_load_result_n117, 0, true, hxc_l_visibleCount, &hxc_l_tmp_string_substring_result_n119) != HXC_STATUS_OK)
  {
    abort();
  }
  (void)hxc_l_tmp_string_substring_result_n119;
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
  hxc_string hxc_l_tmp_static_call_argument_0_n63 = hxc_l_source_h77f4163403c0;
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
  int32_t hxc_l_x_h9108b957658d = hxc_i32_subtract_wrapping(hxc_i32_add_wrapping(hxc_l_tmp_record_field_load_result_n162, hxc_l_panel.hxc_width), 52);
  int32_t hxc_l_y_h5c7fd7337f8c = hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 18);
  int32_t hxc_l_tmp_load_result_n165 = hxc_l_x_h9108b957658d;
  int32_t hxc_l_tmp_load_result_n166 = hxc_l_y_h5c7fd7337f8c;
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
  int32_t hxc_l_x_h8ee24586b6c2 = hxc_l_help.hxc_x;
  int32_t hxc_l_y_h780ac94a4851 = hxc_l_help.hxc_y;
  if (hxc_l_uiCatalog == NULL)
  {
    abort();
  }
  hxc_string hxc_l_tmp_instance_call_result_n178 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_locale, hxc_l_message);
  hxc_l_tmp_cstring_arg_owner_owner_n77 = hxc_l_tmp_instance_call_result_n178;
  hxc_string hxc_l_tmp_cstring_arg_owner_borrow_result_n179 = hxc_l_tmp_cstring_arg_owner_owner_n77;
  int32_t hxc_l_tmp_load_result_n180 = hxc_l_x_h8ee24586b6c2;
  int32_t hxc_l_tmp_load_result_n181 = hxc_l_y_h780ac94a4851;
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
  if (hxc_string_release(&hxc_l_source_h77f4163403c0) != HXC_STATUS_OK)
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

void hxc_caxecraft_app_CaxecraftApp_drawDefeat(struct hxc_caxecraft_app_HudView hxc_l_view, struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_uiCatalog, int32_t hxc_l_width_hf5dc2645666c, int32_t hxc_l_height_h7b965bd8ed9f, struct Color hxc_l_color)
{
  const void *volatile hxc_l_gc_roots[2] = { NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_view.hxc_presentation;
  hxc_l_gc_roots[1] = (const void *)hxc_l_uiCatalog;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 2, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  struct hxc_caxecraft_app_HudModalLayout hxc_l_tmp_call_result_n0 = hxc_caxecraft_app_HudLayout_hudModalLayout(hxc_l_width_hf5dc2645666c, hxc_l_height_h7b965bd8ed9f, false);
  struct hxc_caxecraft_app_HudRectangle hxc_l_panel = hxc_l_tmp_call_result_n0.hxc_defeat;
  int32_t hxc_l_x_hfce22bcb2b2c = hxc_l_panel.hxc_x;
  int32_t hxc_l_y_hd20f5df22d08 = hxc_l_panel.hxc_y;
  int32_t hxc_l_width_h71a9c450be47 = hxc_l_panel.hxc_width;
  int32_t hxc_l_height_h8f4f79cd8cfe = hxc_l_panel.hxc_height;
  struct Color hxc_l_this1_h37a670def2c6 = (struct Color){ .r = 15, .g = 27, .b = 39, .a = 220 };
  int32_t hxc_l_tmp_load_result_n7 = hxc_l_x_hfce22bcb2b2c;
  int32_t hxc_l_tmp_load_result_n8 = hxc_l_y_hd20f5df22d08;
  int32_t hxc_l_tmp_load_result_n9 = hxc_l_width_h71a9c450be47;
  int32_t hxc_l_tmp_load_result_n10 = hxc_l_height_h8f4f79cd8cfe;
  DrawRectangle((int32_t)hxc_l_tmp_load_result_n7, (int32_t)hxc_l_tmp_load_result_n8, (int32_t)hxc_l_tmp_load_result_n9, (int32_t)hxc_l_tmp_load_result_n10, hxc_l_this1_h37a670def2c6);
  int32_t hxc_l_x_h28916768fe8f = hxc_l_panel.hxc_x;
  int32_t hxc_l_y_h907212562949 = hxc_l_panel.hxc_y;
  int32_t hxc_l_width_h18ecf163155d = hxc_l_panel.hxc_width;
  int32_t hxc_l_height_h248a559a6dfb = hxc_l_panel.hxc_height;
  struct Color hxc_l_this1_hf73be6a593df = (struct Color){ .r = 218, .g = 65, .b = 72, .a = 255 };
  int32_t hxc_l_tmp_load_result_n17 = hxc_l_x_h28916768fe8f;
  int32_t hxc_l_tmp_load_result_n18 = hxc_l_y_h907212562949;
  int32_t hxc_l_tmp_load_result_n19 = hxc_l_width_h18ecf163155d;
  int32_t hxc_l_tmp_load_result_n20 = hxc_l_height_h248a559a6dfb;
  DrawRectangleLines((int32_t)hxc_l_tmp_load_result_n17, (int32_t)hxc_l_tmp_load_result_n18, (int32_t)hxc_l_tmp_load_result_n19, (int32_t)hxc_l_tmp_load_result_n20, hxc_l_this1_hf73be6a593df);
  int32_t hxc_l_x_hca81158d9d17 = hxc_i32_add_wrapping(hxc_l_panel.hxc_x, 28);
  int32_t hxc_l_y_h00bc111d399e = hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 32);
  if (hxc_l_uiCatalog == NULL)
  {
    abort();
  }
  hxc_string hxc_l_tmp_instance_call_result_n25 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_view.hxc_locale, (hxc_string){ (const uint8_t *)"player_fallen", 13, true, NULL });
  hxc_string hxc_l_tmp_cstring_arg_owner_owner_n18 = hxc_l_tmp_instance_call_result_n25;
  hxc_string hxc_l_tmp_cstring_arg_owner_borrow_result_n26 = hxc_l_tmp_cstring_arg_owner_owner_n18;
  int32_t hxc_l_tmp_load_result_n27 = hxc_l_x_hca81158d9d17;
  int32_t hxc_l_tmp_load_result_n28 = hxc_l_y_h00bc111d399e;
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
  int32_t hxc_l_x_hddf957a81709 = hxc_i32_add_wrapping(hxc_l_panel.hxc_x, 28);
  int32_t hxc_l_y_h8bca1939ab5e = hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 84);
  struct Color hxc_l_this1_h38418479e423 = (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 };
  int32_t hxc_l_tmp_load_result_n36 = hxc_l_locale;
  hxc_string hxc_l_tmp_instance_call_result_n38 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_tmp_load_result_n36, hxc_l_message);
  hxc_string hxc_l_tmp_cstring_arg_owner_owner_n24 = hxc_l_tmp_instance_call_result_n38;
  hxc_string hxc_l_tmp_cstring_arg_owner_borrow_result_n39 = hxc_l_tmp_cstring_arg_owner_owner_n24;
  int32_t hxc_l_tmp_load_result_n40 = hxc_l_x_hddf957a81709;
  int32_t hxc_l_tmp_load_result_n41 = hxc_l_y_h8bca1939ab5e;
  struct Color hxc_l_tmp_load_result_n42 = hxc_l_this1_h38418479e423;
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
  int32_t hxc_l_x_he2679f0a8bb9 = hxc_l_panel.hxc_x;
  int32_t hxc_l_y_h868ce500774f = hxc_l_panel.hxc_y;
  int32_t hxc_l_width_h0dd2363da389 = hxc_l_panel.hxc_width;
  int32_t hxc_l_height_hd75b9cd0aa4f = hxc_l_panel.hxc_height;
  struct Color hxc_l_this1_h3e33d9986e48 = (struct Color){ .r = 15, .g = 27, .b = 39, .a = 220 };
  int32_t hxc_l_tmp_load_result_n7 = hxc_l_x_he2679f0a8bb9;
  int32_t hxc_l_tmp_load_result_n8 = hxc_l_y_h868ce500774f;
  int32_t hxc_l_tmp_load_result_n9 = hxc_l_width_h0dd2363da389;
  int32_t hxc_l_tmp_load_result_n10 = hxc_l_height_hd75b9cd0aa4f;
  DrawRectangle((int32_t)hxc_l_tmp_load_result_n7, (int32_t)hxc_l_tmp_load_result_n8, (int32_t)hxc_l_tmp_load_result_n9, (int32_t)hxc_l_tmp_load_result_n10, hxc_l_this1_h3e33d9986e48);
  int32_t hxc_l_x_h100a5938b195 = hxc_l_panel.hxc_x;
  int32_t hxc_l_y_h4238fa586eb5 = hxc_l_panel.hxc_y;
  int32_t hxc_l_width_h3c9ff810f165 = hxc_l_panel.hxc_width;
  int32_t hxc_l_height_he6a3ecd1f6bb = hxc_l_panel.hxc_height;
  struct Color hxc_l_this1_h66dc9fc1b200 = (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 };
  int32_t hxc_l_tmp_load_result_n17 = hxc_l_x_h100a5938b195;
  int32_t hxc_l_tmp_load_result_n18 = hxc_l_y_h4238fa586eb5;
  int32_t hxc_l_tmp_load_result_n19 = hxc_l_width_h3c9ff810f165;
  int32_t hxc_l_tmp_load_result_n20 = hxc_l_height_he6a3ecd1f6bb;
  DrawRectangleLines((int32_t)hxc_l_tmp_load_result_n17, (int32_t)hxc_l_tmp_load_result_n18, (int32_t)hxc_l_tmp_load_result_n19, (int32_t)hxc_l_tmp_load_result_n20, hxc_l_this1_h66dc9fc1b200);
  int32_t hxc_l_x_h05e2cfe3585e = hxc_i32_add_wrapping(hxc_l_panel.hxc_x, 10);
  int32_t hxc_l_y_h3c894388e5f8 = hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 8);
  if (hxc_l_uiCatalog == NULL)
  {
    abort();
  }
  hxc_string hxc_l_tmp_instance_call_result_n24 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_locale, (hxc_string){ (const uint8_t *)"debug_visible", 13, true, NULL });
  hxc_string hxc_l_tmp_cstring_arg_owner_owner_n19 = hxc_l_tmp_instance_call_result_n24;
  hxc_string hxc_l_tmp_cstring_arg_owner_borrow_result_n25 = hxc_l_tmp_cstring_arg_owner_owner_n19;
  int32_t hxc_l_tmp_load_result_n26 = hxc_l_x_h05e2cfe3585e;
  int32_t hxc_l_tmp_load_result_n27 = hxc_l_y_h3c894388e5f8;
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
  int32_t hxc_l_x_h8a2c8b8c29b6 = hxc_i32_add_wrapping(hxc_l_panel.hxc_x, 162);
  int32_t hxc_l_y_h842bf1c511c3 = hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 8);
  hxc_string hxc_l_tmp_instance_call_result_n35 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_locale, (hxc_string){ (const uint8_t *)"debug_draws", 11, true, NULL });
  hxc_string hxc_l_tmp_cstring_arg_owner_owner_n22 = hxc_l_tmp_instance_call_result_n35;
  hxc_string hxc_l_tmp_cstring_arg_owner_borrow_result_n36 = hxc_l_tmp_cstring_arg_owner_owner_n22;
  int32_t hxc_l_tmp_load_result_n37 = hxc_l_x_h8a2c8b8c29b6;
  int32_t hxc_l_tmp_load_result_n38 = hxc_l_y_h842bf1c511c3;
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
  int32_t hxc_l_x_hcff4d899da8f = hxc_i32_add_wrapping(hxc_l_panel.hxc_x, 10);
  int32_t hxc_l_y_h1c463eedd20b = hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 32);
  hxc_string hxc_l_tmp_instance_call_result_n46 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_locale, (hxc_string){ (const uint8_t *)"debug_frame", 11, true, NULL });
  hxc_string hxc_l_tmp_cstring_arg_owner_owner_n25 = hxc_l_tmp_instance_call_result_n46;
  hxc_string hxc_l_tmp_cstring_arg_owner_borrow_result_n47 = hxc_l_tmp_cstring_arg_owner_owner_n25;
  int32_t hxc_l_tmp_load_result_n48 = hxc_l_x_hcff4d899da8f;
  int32_t hxc_l_tmp_load_result_n49 = hxc_l_y_h1c463eedd20b;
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
  int32_t hxc_l_x_ha0291cf0d77d = hxc_i32_add_wrapping(hxc_l_panel.hxc_x, 164);
  int32_t hxc_l_y_h212acf9ccc1d = hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 32);
  hxc_string hxc_l_tmp_instance_call_result_n56 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_locale, (hxc_string){ (const uint8_t *)"debug_tick", 10, true, NULL });
  hxc_string hxc_l_tmp_cstring_arg_owner_owner_n28 = hxc_l_tmp_instance_call_result_n56;
  hxc_string hxc_l_tmp_cstring_arg_owner_borrow_result_n57 = hxc_l_tmp_cstring_arg_owner_owner_n28;
  int32_t hxc_l_tmp_load_result_n58 = hxc_l_x_ha0291cf0d77d;
  int32_t hxc_l_tmp_load_result_n59 = hxc_l_y_h212acf9ccc1d;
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

void hxc_caxecraft_app_CaxecraftApp_drawEnemyAlert(struct hxc_caxecraft_app_HudView hxc_l_view_hb296b2cb036b, struct hxc_caxecraft_app_HudLayout hxc_l_layout, int32_t hxc_l_locale, struct Color hxc_l_color)
{
  const void *volatile hxc_l_gc_roots[3] = { NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_view_hb296b2cb036b.hxc_presentation;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 3, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_value_h9ae4227fc43b = { 0 };
  hxc_string hxc_l_value_h2bd1ccb85d31 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n9 = { 0 };
  int32_t hxc_l_message = 7;
  struct Color hxc_l_border = (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 };
  switch (hxc_l_view_hb296b2cb036b.hxc_enemyAlert) {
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
  hxc_l_gc_roots[1] = (const void *)hxc_l_view_hb296b2cb036b.hxc_presentation;
  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_view_h573cd8833ca8 = hxc_l_view_hb296b2cb036b.hxc_presentation;
  hxc_string hxc_l_tmp_call_result_n6 = hxc_caxecraft_app_GameplayMessage_gameplayMessageId(hxc_l_message);
  hxc_l_value_h2bd1ccb85d31 = hxc_l_tmp_call_result_n6;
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
  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n8 = hxc_l_view_h573cd8833ca8;
  hxc_l_gc_roots[2] = (const void *)hxc_l_tmp_load_result_n8;
  if (hxc_l_tmp_load_result_n8 == NULL)
  {
    abort();
  }
  hxc_string hxc_l_tmp_load_result_n9 = hxc_l_value_h2bd1ccb85d31;
  hxc_string hxc_l_tmp_instance_call_result_n11 = hxc_caxecraft_content_RuntimeLevelPresentation_message(hxc_l_tmp_load_result_n8, hxc_l_tmp_load_result_n9, hxc_l_tmp_managed_flow_owner_n9);
  hxc_l_value_h9ae4227fc43b = hxc_l_tmp_instance_call_result_n11;
  hxc_string hxc_l_tmp_load_result_n12 = hxc_l_value_h9ae4227fc43b;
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
    if (hxc_string_release(&hxc_l_value_h9ae4227fc43b) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n9) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_string_release(&hxc_l_value_h2bd1ccb85d31) != HXC_STATUS_OK)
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
  hxc_string hxc_l_tmp_static_call_argument_1_n12 = hxc_l_value_h9ae4227fc43b;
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
  if (hxc_string_release(&hxc_l_value_h9ae4227fc43b) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n9) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_string_release(&hxc_l_value_h2bd1ccb85d31) != HXC_STATUS_OK)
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

void hxc_caxecraft_app_CaxecraftApp_drawHotbar(struct hxc_caxecraft_gameplay_InventoryState hxc_l_inventory, struct Texture hxc_l_hudTexture, bool hxc_l_hudTextureReady, struct Texture hxc_l_itemTexture, bool hxc_l_itemTextureReady, struct hxc_caxecraft_app_HudLayout hxc_l_layout)
{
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
      struct Color hxc_l_tmp_conditional_result_n14 = { 0 };
      if (hxc_l_tmp_load_result_n27 == hxc_l_inventory.hxc_selected)
      {
        hxc_l_tmp_conditional_result_n14 = (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 };
      }
      else
      {
        hxc_l_tmp_conditional_result_n14 = (struct Color){ .r = 228, .g = 239, .b = 227, .a = 255 };
      }
      struct Color hxc_l_color = hxc_l_tmp_conditional_result_n14;
      int32_t hxc_l_tmp_load_result_n32 = hxc_l_x;
      int32_t hxc_l_tmp_load_result_n33 = hxc_l_y;
      int32_t hxc_l_tmp_load_result_n34 = hxc_l_slotSize;
      int32_t hxc_l_tmp_load_result_n35 = hxc_l_slotSize;
      DrawRectangleLines((int32_t)hxc_l_tmp_load_result_n32, (int32_t)hxc_l_tmp_load_result_n33, (int32_t)hxc_l_tmp_load_result_n34, (int32_t)hxc_l_tmp_load_result_n35, hxc_l_color);
    }
    if (hxc_l_itemTextureReady)
    {
      enum hxc_caxecraft_gameplay_ItemKind hxc_l_tmp_call_result_n38 = hxc_caxecraft_gameplay_Inventory_itemAt(hxc_l_slot);
      int32_t hxc_l_tmp_load_result_n39 = hxc_l_x;
      int32_t hxc_l_tmp_load_result_n40 = hxc_l_y;
      hxc_caxecraft_app_CaxecraftAtlas_drawItem(hxc_l_itemTexture, hxc_l_tmp_call_result_n38, hxc_i32_add_wrapping(hxc_l_tmp_load_result_n39, 6), hxc_i32_add_wrapping(hxc_l_tmp_load_result_n40, 4), hxc_i32_subtract_wrapping(hxc_l_slotSize, 12));
    }
    int32_t hxc_l_tmp_call_result_n43 = hxc_caxecraft_gameplay_Inventory_countAt(hxc_l_inventory, hxc_l_slot);
    int32_t hxc_l_tmp_load_result_n44 = hxc_l_x;
    int32_t hxc_l_tmp_load_result_n45 = hxc_l_slotSize;
    int32_t hxc_l_tmp_load_result_n46 = hxc_l_y;
    hxc_caxecraft_app_HudDigits_drawNumber(hxc_l_tmp_call_result_n43, hxc_i32_subtract_wrapping(hxc_i32_add_wrapping(hxc_l_tmp_load_result_n44, hxc_l_tmp_load_result_n45), 25), hxc_i32_subtract_wrapping(hxc_i32_add_wrapping(hxc_l_tmp_load_result_n46, hxc_l_slotSize), 20), 2, (struct Color){ .r = 228, .g = 239, .b = 227, .a = 255 });
    hxc_l_slot = hxc_i32_add_wrapping(hxc_l_slot, 1);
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
        hxc_caxecraft_app_CaxecraftApp_drawHotbar(hxc_l_tmp_load_result_n56, hxc_l_tmp_load_result_n57, hxc_l_tmp_load_result_n58, hxc_l_tmp_load_result_n59, hxc_l_tmp_load_result_n60, hxc_l_layout);
        struct hxc_caxecraft_domain_VitalsState hxc_l_tmp_load_result_n62 = hxc_l_vitals;
        struct Texture hxc_l_tmp_load_result_n63 = hxc_l_hudTexture;
        bool hxc_l_tmp_load_result_n64 = hxc_l_hudTextureReady;
        hxc_caxecraft_app_CaxecraftApp_drawHealth(hxc_l_tmp_load_result_n62, hxc_l_tmp_load_result_n63, hxc_l_tmp_load_result_n64, hxc_l_layout);
        if (hxc_l_aquaticEquipmentCode >= 0)
        {
          int32_t hxc_l_tmp_load_result_n67 = hxc_l_aquaticEquipmentCode;
          struct Texture hxc_l_tmp_load_result_n68 = hxc_l_itemTexture;
          bool hxc_l_tmp_load_result_n69 = hxc_l_itemTextureReady;
          struct Texture hxc_l_tmp_load_result_n70 = hxc_l_adventureItemTexture;
          bool hxc_l_tmp_load_result_n71 = hxc_l_adventureItemTextureReady;
          int32_t hxc_l_tmp_record_field_load_result_n72 = hxc_l_layout.hxc_equipment.hxc_x;
          int32_t hxc_l_tmp_record_field_load_result_n73 = hxc_l_layout.hxc_equipment.hxc_y;
          hxc_caxecraft_app_AuthoredItemRenderer_drawEquippedIcon(hxc_l_contentRegistry, hxc_l_tmp_load_result_n67, hxc_l_tmp_load_result_n68, hxc_l_tmp_load_result_n69, hxc_l_tmp_load_result_n70, hxc_l_tmp_load_result_n71, hxc_l_tmp_record_field_load_result_n72, hxc_l_tmp_record_field_load_result_n73, hxc_l_layout.hxc_equipment.hxc_width);
        }
        if (hxc_l_headSubmerged)
        {
          int32_t hxc_l_tmp_load_result_n76 = hxc_l_breathTicks;
          int32_t hxc_l_tmp_load_result_n77 = hxc_l_maximumBreathTicks;
          struct hxc_caxecraft_app_HudLayout hxc_l_tmp_load_result_n78 = hxc_l_layout;
          hxc_caxecraft_app_CaxecraftApp_drawBreath(hxc_l_tmp_load_result_n76, hxc_l_tmp_load_result_n77, hxc_l_tmp_load_result_n78, hxc_l_width);
        }
        struct hxc_caxecraft_app_HudLayout hxc_l_tmp_load_result_n80 = hxc_l_layout;
        int32_t hxc_l_tmp_load_result_n81 = hxc_l_locale;
        hxc_caxecraft_app_CaxecraftApp_drawEnemyAlert(hxc_l_view, hxc_l_tmp_load_result_n80, hxc_l_tmp_load_result_n81, hxc_l_text);
        struct hxc_caxecraft_app_HudLayout hxc_l_tmp_load_result_n83 = hxc_l_layout;
        int32_t hxc_l_tmp_load_result_n84 = hxc_l_locale;
        hxc_caxecraft_app_CaxecraftApp_drawActionNotice(hxc_l_view, hxc_l_tmp_load_result_n83, hxc_l_uiCatalog, hxc_l_tmp_load_result_n84, hxc_l_text);
        if (hxc_l_view.hxc_debugMetricsVisible)
        {
          struct hxc_caxecraft_app_HudLayout hxc_l_tmp_load_result_n87 = hxc_l_layout;
          int32_t hxc_l_tmp_load_result_n88 = hxc_l_locale;
          hxc_caxecraft_app_CaxecraftApp_drawDiagnostics(hxc_l_view, hxc_l_tmp_load_result_n87, hxc_l_uiCatalog, hxc_l_tmp_load_result_n88, hxc_l_text);
        }
        if (hxc_l_vitals.hxc_safeTicks > 15)
        {
          struct Color hxc_l_this1 = (struct Color){ .r = 218, .g = 65, .b = 72, .a = 255 };
          int32_t hxc_l_tmp_load_result_n92 = hxc_l_width;
          int32_t hxc_l_tmp_load_result_n93 = hxc_l_height;
          DrawRectangleLines((int32_t)4, (int32_t)4, (int32_t)hxc_i32_subtract_wrapping(hxc_l_tmp_load_result_n92, 8), (int32_t)hxc_i32_subtract_wrapping(hxc_l_tmp_load_result_n93, 8), hxc_l_this1);
        }
        break;
      }
    case hxc_caxecraft_app_HudReplacementState_ConversationHud:
      {
        int32_t hxc_l_tmp_load_result_n95 = hxc_l_locale;
        int32_t hxc_l_tmp_load_result_n96 = hxc_l_width;
        int32_t hxc_l_tmp_load_result_n97 = hxc_l_height;
        hxc_caxecraft_app_CaxecraftApp_drawConversation(hxc_l_view, hxc_l_resources, hxc_l_runtimeTextures, hxc_l_uiCatalog, hxc_l_tmp_load_result_n95, hxc_l_tmp_load_result_n96, hxc_l_tmp_load_result_n97, hxc_l_text);
        break;
      }
    case hxc_caxecraft_app_HudReplacementState_PausedHud:
      {
        int32_t hxc_l_tmp_load_result_n99 = hxc_l_width;
        int32_t hxc_l_tmp_load_result_n100 = hxc_l_height;
        hxc_caxecraft_app_CaxecraftApp_drawPause(hxc_l_view, hxc_l_uiCatalog, hxc_l_tmp_load_result_n99, hxc_l_tmp_load_result_n100, hxc_l_text);
        break;
      }
    case hxc_caxecraft_app_HudReplacementState_DefeatedHud:
      {
        int32_t hxc_l_tmp_load_result_n102 = hxc_l_width;
        int32_t hxc_l_tmp_load_result_n103 = hxc_l_height;
        hxc_caxecraft_app_CaxecraftApp_drawDefeat(hxc_l_view, hxc_l_uiCatalog, hxc_l_tmp_load_result_n102, hxc_l_tmp_load_result_n103, hxc_l_text);
        break;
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

void hxc_caxecraft_app_CaxecraftApp_drawPause(struct hxc_caxecraft_app_HudView hxc_l_view, struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_uiCatalog, int32_t hxc_l_width_h6541e985de48, int32_t hxc_l_height_hf938b4be31e7, struct Color hxc_l_color)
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
  struct hxc_caxecraft_app_HudModalLayout hxc_l_tmp_call_result_n6 = hxc_caxecraft_app_HudLayout_hudModalLayout(hxc_l_width_h6541e985de48, hxc_l_height_hf938b4be31e7, hxc_l_hasJournal);
  struct hxc_caxecraft_app_HudRectangle hxc_l_panel = hxc_l_tmp_call_result_n6.hxc_pause;
  int32_t hxc_l_x_h59e5dede01f1 = hxc_l_panel.hxc_x;
  int32_t hxc_l_y_h723e8ac350b6 = hxc_l_panel.hxc_y;
  int32_t hxc_l_width_h8fc3a0b19bc0 = hxc_l_panel.hxc_width;
  int32_t hxc_l_height_hdae87ddbfb50 = hxc_l_panel.hxc_height;
  struct Color hxc_l_this1_h2c77409214dc = (struct Color){ .r = 15, .g = 27, .b = 39, .a = 220 };
  int32_t hxc_l_tmp_load_result_n13 = hxc_l_x_h59e5dede01f1;
  int32_t hxc_l_tmp_load_result_n14 = hxc_l_y_h723e8ac350b6;
  int32_t hxc_l_tmp_load_result_n15 = hxc_l_width_h8fc3a0b19bc0;
  int32_t hxc_l_tmp_load_result_n16 = hxc_l_height_hdae87ddbfb50;
  DrawRectangle((int32_t)hxc_l_tmp_load_result_n13, (int32_t)hxc_l_tmp_load_result_n14, (int32_t)hxc_l_tmp_load_result_n15, (int32_t)hxc_l_tmp_load_result_n16, hxc_l_this1_h2c77409214dc);
  int32_t hxc_l_x_h96c4eee9ac41 = hxc_l_panel.hxc_x;
  int32_t hxc_l_y_h360eddd8398e = hxc_l_panel.hxc_y;
  int32_t hxc_l_width_hfdb5d03dc1af = hxc_l_panel.hxc_width;
  int32_t hxc_l_height_hd5da896a71fb = hxc_l_panel.hxc_height;
  struct Color hxc_l_this1_hfca966a6fd19 = (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 };
  int32_t hxc_l_tmp_load_result_n23 = hxc_l_x_h96c4eee9ac41;
  int32_t hxc_l_tmp_load_result_n24 = hxc_l_y_h360eddd8398e;
  int32_t hxc_l_tmp_load_result_n25 = hxc_l_width_hfdb5d03dc1af;
  int32_t hxc_l_tmp_load_result_n26 = hxc_l_height_hd5da896a71fb;
  DrawRectangleLines((int32_t)hxc_l_tmp_load_result_n23, (int32_t)hxc_l_tmp_load_result_n24, (int32_t)hxc_l_tmp_load_result_n25, (int32_t)hxc_l_tmp_load_result_n26, hxc_l_this1_hfca966a6fd19);
  int32_t hxc_l_x_h797fd2bb7533 = hxc_i32_add_wrapping(hxc_l_panel.hxc_x, 30);
  int32_t hxc_l_y_h6a00988a3a9a = hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 18);
  if (hxc_l_uiCatalog == NULL)
  {
    abort();
  }
  hxc_string hxc_l_tmp_instance_call_result_n31 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_view.hxc_locale, (hxc_string){ (const uint8_t *)"pause_title", 11, true, NULL });
  hxc_l_tmp_cstring_arg_owner_owner_n20 = hxc_l_tmp_instance_call_result_n31;
  hxc_string hxc_l_tmp_cstring_arg_owner_borrow_result_n32 = hxc_l_tmp_cstring_arg_owner_owner_n20;
  int32_t hxc_l_tmp_load_result_n33 = hxc_l_x_h797fd2bb7533;
  int32_t hxc_l_tmp_load_result_n34 = hxc_l_y_h6a00988a3a9a;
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
    int32_t hxc_l_x_h2029bb5d20d8 = hxc_i32_add_wrapping(hxc_l_panel.hxc_x, 30);
    int32_t hxc_l_y_h8bc9ce63e67c = hxc_i32_add_wrapping(hxc_l_panel.hxc_y, 68);
    struct Color hxc_l_this1_h75c74310bebd = (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 };
    hxc_string hxc_l_tmp_load_result_n41 = hxc_l_text;
    int32_t hxc_l_tmp_load_result_n42 = hxc_l_x_h2029bb5d20d8;
    int32_t hxc_l_tmp_load_result_n43 = hxc_l_y_h8bc9ce63e67c;
    struct Color hxc_l_tmp_load_result_n44 = hxc_l_this1_h75c74310bebd;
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
  int32_t hxc_l_x_ha64f8677c421 = hxc_i32_add_wrapping(hxc_l_panel.hxc_x, 30);
  int32_t hxc_l_tmp_record_field_load_result_n54 = hxc_l_panel.hxc_y;
  int32_t hxc_l_y_hb3d0e45fde27 = hxc_i32_subtract_wrapping(hxc_i32_add_wrapping(hxc_l_tmp_record_field_load_result_n54, hxc_l_panel.hxc_height), 34);
  int32_t hxc_l_tmp_load_result_n56 = hxc_l_locale;
  hxc_string hxc_l_tmp_instance_call_result_n58 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_uiCatalog, hxc_l_tmp_load_result_n56, hxc_l_message);
  hxc_l_tmp_cstring_arg_owner_owner_n29 = hxc_l_tmp_instance_call_result_n58;
  hxc_string hxc_l_tmp_cstring_arg_owner_borrow_result_n59 = hxc_l_tmp_cstring_arg_owner_owner_n29;
  int32_t hxc_l_tmp_load_result_n60 = hxc_l_x_ha64f8677c421;
  int32_t hxc_l_tmp_load_result_n61 = hxc_l_y_hb3d0e45fde27;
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
      (void)hxc_l_word;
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
      (void)hxc_l_tmp_string_concat_result_n16;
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
  const void *volatile hxc_l_gc_roots[2] = { NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_session;
  hxc_l_gc_roots[1] = (const void *)hxc_l_level;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 2, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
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
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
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
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return hxc_l_selected;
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
  const void *volatile hxc_l_gc_roots[750] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 750, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_string hxc_l_currentObjectiveId = { 0 };
  struct hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget hxc_l_tmp_static_call_argument_0_owner_n102 = { 0 };
  struct hxc_array_ref *hxc_l_initialActorPhases = { 0 };
  struct hxc_array_ref *hxc_l_initialEnemies = { 0 };
  struct hxc_array_ref *hxc_l_enemies = { 0 };
  struct hxc_array_ref *hxc_l_berryDrops = { 0 };
  struct hxc_caxecraft_app_CampaignPortalPreloadResult hxc_l_g_h5245aa56229c = { 0 };
  hxc_string hxc_l_tmp_sys_println_string_argument_owner_n124 = { 0 };
  struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_run_hefd5b31713eb = { 0 };
  struct hxc_caxecraft_content_RuntimeLevelEditableSourceClaim hxc_l_g_h1d9290112915 = { 0 };
  struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_run_hfdde9b22adea = { 0 };
  struct hxc_caxecraft_content_RuntimeLevelEditableSource hxc_l_source_hf8825c3e7561 = { 0 };
  struct hxc_caxecraft_content_RuntimeLevelEditableSource hxc_l_tmp_managed_flow_owner_n17 = { 0 };
  struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_run_hab9bcd6c1cb0 = { 0 };
  struct hxc_caxecraft_app_CaxecraftApp_EditorTestPlayShellSnapshot hxc_l_saved = { 0 };
  struct hxc_caxecraft_editor_EditorOpenResult hxc_l_g_h6904c3060e30 = { 0 };
  hxc_string hxc_l_tmp_sys_println_string_argument_owner_n203 = { 0 };
  struct hxc_caxecraft_editor_EditorPackageOpenResult hxc_l_g_h1d08383de4f8 = { 0 };
  struct hxc_caxecraft_content_RuntimeLevelReceipt hxc_l_tmp_record_field_logicalPath_receiver_owner_n23 = { 0 };
  struct hxc_caxecraft_content_CampaignLevelLoadResult hxc_l_g_haf7b7ab9367d = { 0 };
  struct hxc_caxecraft_content_CampaignLevelLoadError hxc_l_error_hda62fe69ce27 = { 0 };
  hxc_string hxc_l_tmp_string_concat_right_owner_n237 = { 0 };
  hxc_string hxc_l_tmp_sys_println_string_argument_owner_n238 = { 0 };
  struct hxc_caxecraft_editor_EditorPackageError hxc_l_error_hc49dda9de41e = { 0 };
  struct hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget hxc_l_tmp_static_call_argument_0_owner_n252 = { 0 };
  struct hxc_array_ref *hxc_l_phases = { 0 };
  struct hxc_array_ref *hxc_l_publishedEnemies = { 0 };
  hxc_string hxc_l_tmp_string_concat_right_owner_n26 = { 0 };
  struct hxc_caxecraft_app_CampaignPortalPreloadResult hxc_l_g_h06b19d6207c5 = { 0 };
  hxc_string hxc_l_tmp_sys_println_string_argument_owner_n266 = { 0 };
  hxc_string hxc_l_tmp_string_concat_left_owner_n267 = { 0 };
  hxc_string hxc_l_tmp_string_concat_left_owner_n268 = { 0 };
  hxc_string hxc_l_tmp_string_concat_right_owner_n269 = { 0 };
  hxc_string hxc_l_tmp_sys_println_string_argument_owner_n27 = { 0 };
  hxc_string hxc_l_tmp_sys_println_string_argument_owner_n270 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n283 = { 0 };
  hxc_string hxc_l_line_h983035ed0cd4 = { 0 };
  struct hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget hxc_l_g_ha2c07b413467 = { 0 };
  hxc_string hxc_l_id_h738abc8a43d4 = { 0 };
  struct hxc_caxecraft_app_EditorScreenAction hxc_l_editorActionForFrame = { 0 };
  struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_activeEditorTestPlay = { 0 };
  struct hxc_caxecraft_domain_GameTickResult hxc_l_gameTick = { 0 };
  struct hxc_optional_caxecraft_scenario_FlowTickResult hxc_l_flow = { 0 };
  struct hxc_array_ref *hxc_l_g1_h1ecf24419fb8 = { 0 };
  struct hxc_caxecraft_scenario_FlowPresentationEvent hxc_l_event_h72632d5dbd15 = { 0 };
  struct hxc_caxecraft_scenario_FlowPresentationEvent hxc_l_tmp_array_element_owner_n326 = { 0 };
  hxc_string hxc_l_id_h0aa5f61c02b7 = { 0 };
  hxc_string hxc_l_id_h214393f8cfff = { 0 };
  hxc_string hxc_l_exit = { 0 };
  hxc_string hxc_l_tmp_sys_println_string_argument_owner_n333 = { 0 };
  hxc_string hxc_l_tmp_sys_println_string_argument_owner_n337 = { 0 };
  hxc_string hxc_l_tmp_string_concat_left_owner_n339 = { 0 };
  hxc_string hxc_l_tmp_string_concat_left_owner_n340 = { 0 };
  hxc_string hxc_l_tmp_sys_println_string_argument_owner_n341 = { 0 };
  struct hxc_array_ref *hxc_l_g1_h25bb72a6cb0e = { 0 };
  struct hxc_caxecraft_domain_ActorControllerEvent hxc_l_event_h40f20783c361 = { 0 };
  struct hxc_caxecraft_domain_ActorControllerEvent hxc_l_tmp_array_element_owner_n365 = { 0 };
  hxc_string hxc_l_drop_h789188a22acd = { 0 };
  hxc_string hxc_l_pendingCampaignLabel = { 0 };
  struct hxc_array_ref *hxc_l_actorPhases = { 0 };
  struct hxc_array_ref *hxc_l_tickEnemies = { 0 };
  struct hxc_array_ref *hxc_l_tmp_static_call_argument_3_owner_n381 = { 0 };
  struct hxc_caxecraft_app_EnemyObservation hxc_l_tmp_array_element_owner_n384 = { 0 };
  hxc_string hxc_l_swordItemType = { 0 };
  struct hxc_caxecraft_content_CampaignPackageLoadResult hxc_l_g_hccea2de18028 = { 0 };
  struct hxc_caxecraft_domain_CharacterDamageCommand hxc_l_tmp_instance_call_argument_0_owner_n390 = { 0 };
  hxc_string hxc_l_selectedItemType = { 0 };
  hxc_string hxc_l_placementItemType = { 0 };
  struct hxc_caxecraft_content_RuntimeLevelReceipt hxc_l_tmp_record_field_logicalPath_receiver_owner_n42 = { 0 };
  struct hxc_array_ref *hxc_l_remainingDrops = { 0 };
  struct hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget hxc_l_tmp_static_call_argument_0_owner_n428 = { 0 };
  struct hxc_array_ref *hxc_l_presentationActorPhases = { 0 };
  struct hxc_array_ref *hxc_l_presentationEnemies = { 0 };
  struct hxc_array_ref *hxc_l_dialogueActors = { 0 };
  struct hxc_caxecraft_content_CampaignPackageLoadError hxc_l_gerror = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n448 = { 0 };
  hxc_string hxc_l_adventureTagline = { 0 };
  hxc_string hxc_l_levelLabel = { 0 };
  struct hxc_caxecraft_content_RuntimeLevelReceipt hxc_l_tmp_record_field_logicalPath_receiver_owner_n47 = { 0 };
  hxc_string hxc_l_tmp_cstring_arg_owner_owner_n470 = { 0 };
  hxc_string hxc_l_tmp_cstring_arg_owner_owner_n478 = { 0 };
  hxc_string hxc_l_tmp_cstring_arg_owner_owner_n486 = { 0 };
  hxc_string hxc_l_tmp_cstring_arg_owner_owner_n492 = { 0 };
  hxc_string hxc_l_message_hd6c6adec3062 = { 0 };
  hxc_string hxc_l_tmp_cstring_arg_owner_owner_n496 = { 0 };
  hxc_string hxc_l_message_h36c6d9050e2b = { 0 };
  hxc_string hxc_l_tmp_cstring_arg_owner_owner_n499 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n505 = { 0 };
  hxc_string hxc_l_tmp = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n509 = { 0 };
  hxc_string hxc_l_tmp_static_call_argument_9_owner_n510 = { 0 };
  hxc_string hxc_l_conversationSpeaker = { 0 };
  struct hxc_caxecraft_content_RuntimeLevelReceipt hxc_l_receipt = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n566 = { 0 };
  hxc_string hxc_l_hudView7_h0b3c385bdb39 = { 0 };
  hxc_string hxc_l_hudView8 = { 0 };
  hxc_string hxc_l_tmp_sys_println_string_argument_owner_n57 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n572 = { 0 };
  hxc_string hxc_l_hudView11 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n576 = { 0 };
  hxc_string hxc_l_hudView12 = { 0 };
  hxc_string hxc_l_tmp_string_concat_right_owner_n58 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n582 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n583 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n588 = { 0 };
  hxc_string hxc_l_tmp_managed_flow_owner_n589 = { 0 };
  hxc_string hxc_l_tmp_sys_println_string_argument_owner_n59 = { 0 };
  struct hxc_caxecraft_app_HudView hxc_l_hudView_hb9a1ac151415 = { 0 };
  hxc_string hxc_l_tmp_string_concat_right_owner_n60 = { 0 };
  struct hxc_caxecraft_app_EditorTestPlayRequest hxc_l_tmp_instance_call_argument_0_owner_n603 = { 0 };
  struct hxc_caxecraft_app_EditorTestPlayStartResult hxc_l_tmp_enum_switch_subject_owner_n604 = { 0 };
  struct hxc_array_ref *hxc_l_testPhases = { 0 };
  hxc_string hxc_l_tmp_sys_println_string_argument_owner_n61 = { 0 };
  struct hxc_array_ref *hxc_l_testEnemies = { 0 };
  struct hxc_caxecraft_app_CaxecraftApp_EditorTestPlayShellSnapshot hxc_l_snapshot = { 0 };
  struct hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget hxc_l_tmp_static_call_argument_0_owner_n626 = { 0 };
  struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_unfinishedEditorTestPlay = { 0 };
  struct hxc_caxecraft_content_RuntimeContentLoadResult hxc_l_g_h14daa0fd57c5 = { 0 };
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
  struct hxc_caxecraft_content_RuntimeContentGeneration *hxc_l_tmp_load_result_n22 = hxc_l_runtimeContent;
  hxc_l_gc_roots[23] = (const void *)hxc_l_tmp_load_result_n22;
  if (hxc_l_tmp_load_result_n22 == NULL)
  {
    abort();
  }
  struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_class_field_load_result_n23 = (*hxc_l_tmp_load_result_n22).hxc_uiCatalog;
  hxc_l_gc_roots[24] = (const void *)hxc_l_tmp_class_field_load_result_n23;
  struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_uiCatalog = hxc_l_tmp_class_field_load_result_n23;
  struct hxc_caxecraft_content_RuntimeContentGeneration *hxc_l_tmp_load_result_n24 = hxc_l_runtimeContent;
  hxc_l_gc_roots[25] = (const void *)hxc_l_tmp_load_result_n24;
  if (hxc_l_tmp_load_result_n24 == NULL)
  {
    abort();
  }
  struct hxc_caxecraft_content_RuntimeLevelCandidate *hxc_l_tmp_class_field_load_result_n25 = (*hxc_l_tmp_load_result_n24).hxc_loadedLevel;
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
  struct hxc_caxecraft_editor_EditorOpenResult hxc_l_tmp_call_result_n37 = hxc_caxecraft_editor_EditorSession_openParsed(hxc_l_tmp_record_field_load_result_n33, hxc_l_tmp_record_field_load_result_n34, hxc_l_tmp_interface_value_n36, (struct hxc_optional_caxecraft_editor_EditorSettings){ .hxc_has_value = false });
  hxc_l_gc_roots[44] = hxc_l_tmp_call_result_n37.hxc_tag == hxc_caxecraft_editor_EditorOpenResult_EditorOpened ? (const void *)hxc_l_tmp_call_result_n37.hxc_payload.hxc_EditorOpened.hxc_session : NULL;
  hxc_l_g_h6904c3060e30 = hxc_l_tmp_call_result_n37;
  hxc_l_gc_roots[45] = hxc_l_g_h6904c3060e30.hxc_tag == hxc_caxecraft_editor_EditorOpenResult_EditorOpened ? (const void *)hxc_l_g_h6904c3060e30.hxc_payload.hxc_EditorOpened.hxc_session : NULL;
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
  hxc_l_gc_roots[46] = hxc_l_g_h6904c3060e30.hxc_tag == hxc_caxecraft_editor_EditorOpenResult_EditorOpened ? (const void *)hxc_l_g_h6904c3060e30.hxc_payload.hxc_EditorOpened.hxc_session : NULL;
  if (hxc_l_g_h6904c3060e30.hxc_tag != hxc_caxecraft_editor_EditorOpenResult_EditorOpened)
  {
    abort();
  }
  struct hxc_caxecraft_editor_EditorSession *hxc_l_tmp_enum_payload_project_n40 = hxc_l_g_h6904c3060e30.hxc_payload.hxc_EditorOpened.hxc_session;
  hxc_l_gc_roots[47] = (const void *)hxc_l_tmp_enum_payload_project_n40;
  struct hxc_caxecraft_editor_EditorSession *hxc_l_value_hf3a8ec549210 = hxc_l_tmp_enum_payload_project_n40;
  hxc_l_gc_roots[48] = (const void *)hxc_l_value_hf3a8ec549210;
  hxc_l_editorSession = hxc_l_value_hf3a8ec549210;
  hxc_l_gc_roots[49] = (const void *)NULL;
  struct hxc_caxecraft_editor_EditorPackageSession *hxc_l_editorPackage = NULL;
  struct hxc_caxecraft_content_RuntimeLevelCandidate *hxc_l_tmp_load_result_n42 = hxc_l_loadedCandidate;
  hxc_l_gc_roots[50] = (const void *)hxc_l_tmp_load_result_n42;
  if (hxc_l_tmp_load_result_n42 == NULL)
  {
    abort();
  }
  struct hxc_caxecraft_content_RuntimeLevelReceipt hxc_l_tmp_instance_call_result_n43 = hxc_caxecraft_content_RuntimeLevelCandidate_receipt(hxc_l_tmp_load_result_n42);
  hxc_l_tmp_record_field_logicalPath_receiver_owner_n23 = hxc_l_tmp_instance_call_result_n43;
  struct hxc_caxecraft_content_RuntimeLevelReceipt hxc_l_tmp_record_field_logicalPath_receiver_borrow_result_n44 = hxc_l_tmp_record_field_logicalPath_receiver_owner_n23;
  hxc_l_gc_roots[51] = (const void *)hxc_l_editorSession;
  struct hxc_caxecraft_editor_EditorPackageOpenResult hxc_l_tmp_call_result_n47 = hxc_caxecraft_editor_EditorPackageSession_attach((hxc_string){ (const uint8_t *)"content", 7, true, NULL }, (hxc_string){ (const uint8_t *)".", 1, true, NULL }, (hxc_string){ (const uint8_t *)"caxecraft.package.json", 22, true, NULL }, hxc_l_tmp_record_field_logicalPath_receiver_borrow_result_n44.hxc_logicalPath, hxc_l_editorSession);
  hxc_l_gc_roots[52] = hxc_l_tmp_call_result_n47.hxc_tag == hxc_caxecraft_editor_EditorPackageOpenResult_EditorPackageOpened ? (const void *)hxc_l_tmp_call_result_n47.hxc_payload.hxc_EditorPackageOpened.hxc_value : NULL;
  hxc_l_g_h1d08383de4f8 = hxc_l_tmp_call_result_n47;
  hxc_l_gc_roots[53] = hxc_l_g_h1d08383de4f8.hxc_tag == hxc_caxecraft_editor_EditorPackageOpenResult_EditorPackageOpened ? (const void *)hxc_l_g_h1d08383de4f8.hxc_payload.hxc_EditorPackageOpened.hxc_value : NULL;
  switch (hxc_l_g_h1d08383de4f8.hxc_tag) {
    case hxc_caxecraft_editor_EditorPackageOpenResult_EditorPackageOpened:
      {
        break;
      }
    case hxc_caxecraft_editor_EditorPackageOpenResult_EditorPackageOpenRejected:
      {
        hxc_l_gc_roots[57] = hxc_l_g_h1d08383de4f8.hxc_tag == hxc_caxecraft_editor_EditorPackageOpenResult_EditorPackageOpened ? (const void *)hxc_l_g_h1d08383de4f8.hxc_payload.hxc_EditorPackageOpened.hxc_value : NULL;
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
  hxc_l_gc_roots[54] = hxc_l_g_h1d08383de4f8.hxc_tag == hxc_caxecraft_editor_EditorPackageOpenResult_EditorPackageOpened ? (const void *)hxc_l_g_h1d08383de4f8.hxc_payload.hxc_EditorPackageOpened.hxc_value : NULL;
  if (hxc_l_g_h1d08383de4f8.hxc_tag != hxc_caxecraft_editor_EditorPackageOpenResult_EditorPackageOpened)
  {
    abort();
  }
  struct hxc_caxecraft_editor_EditorPackageSession *hxc_l_tmp_enum_payload_project_n50 = hxc_l_g_h1d08383de4f8.hxc_payload.hxc_EditorPackageOpened.hxc_value;
  hxc_l_gc_roots[55] = (const void *)hxc_l_tmp_enum_payload_project_n50;
  struct hxc_caxecraft_editor_EditorPackageSession *hxc_l_value_h6771cfe5e0ae = hxc_l_tmp_enum_payload_project_n50;
  hxc_l_gc_roots[56] = (const void *)hxc_l_value_h6771cfe5e0ae;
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
        struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n76 = hxc_l_manifest;
        hxc_l_gc_roots[86] = (const void *)hxc_l_tmp_load_result_n76;
        if (hxc_l_tmp_load_result_n76 == NULL)
        {
          abort();
        }
        int32_t hxc_l_tmp_class_field_load_result_n77 = (*hxc_l_tmp_load_result_n76).hxc_entryIndexValue;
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
          hxc_optional_f3c6a518_destroy(&hxc_l_activeEditorTestPlay);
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
            hxc_optional_f3c6a518_destroy(&hxc_l_activeEditorTestPlay);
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
          hxc_optional_f3c6a518_destroy(&hxc_l_activeEditorTestPlay);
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
    (void)hxc_l_tmp_record_field_logicalPath_receiver_owner_n47.hxc_logicalPath;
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
    (void)hxc_l_tmp_class_field_load_result_n100;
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
  struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_load_result_n123 = hxc_l_activeLevel;
  hxc_l_gc_roots[105] = (const void *)hxc_l_tmp_load_result_n123;
  if (hxc_l_tmp_load_result_n123 == NULL)
  {
    abort();
  }
  struct hxc_caxecraft_content_ActiveContent *hxc_l_tmp_class_field_load_result_n124 = (*hxc_l_tmp_load_result_n123).hxc_content;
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
    hxc_optional_f3c6a518_destroy(&hxc_l_activeEditorTestPlay);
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
    hxc_optional_f3c6a518_destroy(&hxc_l_activeEditorTestPlay);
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
    hxc_optional_f3c6a518_destroy(&hxc_l_activeEditorTestPlay);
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
    hxc_optional_f3c6a518_destroy(&hxc_l_activeEditorTestPlay);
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
    struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_call_result_n219 = hxc_caxecraft_gameplay_Inventory_starter();
    struct hxc_caxecraft_gameplay_InventoryState hxc_l_inventory = hxc_l_tmp_call_result_n219;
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
    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n220 = hxc_l_initialLevel;
    hxc_l_gc_roots[123] = (const void *)hxc_l_tmp_load_result_n220;
    if (hxc_l_tmp_load_result_n220 == NULL)
    {
      abort();
    }
    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n221 = (*hxc_l_tmp_load_result_n220).hxc_levelPresentation;
    hxc_l_gc_roots[124] = (const void *)hxc_l_tmp_class_field_load_result_n221;
    if (hxc_l_tmp_class_field_load_result_n221 == NULL)
    {
      abort();
    }
    hxc_string hxc_l_tmp_class_field_load_result_n222 = (*hxc_l_tmp_class_field_load_result_n221).hxc_startingObjective;
    hxc_l_currentObjectiveId = hxc_l_tmp_class_field_load_result_n222;
    if (hxc_string_retain(hxc_l_currentObjectiveId) != HXC_STATUS_OK)
    {
      abort();
    }
    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n223 = hxc_l_initialSession;
    hxc_l_gc_roots[125] = (const void *)hxc_l_tmp_load_result_n223;
    hxc_l_gc_roots[126] = (const void *)hxc_l_initialLevel;
    struct hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget hxc_l_tmp_call_result_n225 = hxc_caxecraft_app_CaxecraftApp_nearestAvailableInteraction(hxc_l_tmp_load_result_n223, hxc_l_initialLevel);
    hxc_l_tmp_static_call_argument_0_owner_n102 = hxc_l_tmp_call_result_n225;
    enum hxc_caxecraft_app_InteractionPrompt hxc_l_tmp_call_result_n227 = hxc_caxecraft_app_CaxecraftApp_promptForAvailableInteraction(hxc_l_tmp_static_call_argument_0_owner_n102);
    enum hxc_caxecraft_app_InteractionPrompt hxc_l_availableInteractionPrompt = hxc_l_tmp_call_result_n227;
    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n228 = hxc_l_initialSession;
    hxc_l_gc_roots[127] = (const void *)hxc_l_tmp_load_result_n228;
    if (hxc_l_tmp_load_result_n228 == NULL)
    {
      abort();
    }
    struct hxc_array_ref *hxc_l_tmp_instance_call_result_n229 = hxc_caxecraft_domain_GameSession_actorControllerStateSnapshots(hxc_l_tmp_load_result_n228);
    hxc_l_initialActorPhases = hxc_l_tmp_instance_call_result_n229;
    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n230 = hxc_l_initialSession;
    hxc_l_gc_roots[128] = (const void *)hxc_l_tmp_load_result_n230;
    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n231 = hxc_l_initialLevel;
    hxc_l_gc_roots[129] = (const void *)hxc_l_tmp_load_result_n231;
    struct hxc_array_ref *hxc_l_tmp_call_result_n233 = hxc_caxecraft_app_EnemyRoster_observeEnemies(hxc_l_tmp_load_result_n230, hxc_l_tmp_load_result_n231, hxc_l_initialActorPhases);
    hxc_l_initialEnemies = hxc_l_tmp_call_result_n233;
    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n234 = hxc_l_initialSession;
    hxc_l_gc_roots[130] = (const void *)hxc_l_tmp_load_result_n234;
    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n235 = hxc_l_initialLevel;
    hxc_l_gc_roots[131] = (const void *)hxc_l_tmp_load_result_n235;
    bool hxc_l_tmp_call_result_n237 = hxc_caxecraft_app_CaxecraftApp_dialogueActorsAreValid(hxc_l_tmp_load_result_n234, hxc_l_tmp_load_result_n235, hxc_l_initialActorPhases);
    bool hxc_l_tmp_short_circuit_result_n105 = !hxc_l_tmp_call_result_n237;
    if (!!hxc_l_tmp_call_result_n237)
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
      hxc_optional_f3c6a518_destroy(&hxc_l_activeEditorTestPlay);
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
    struct hxc_array_ref *hxc_l_tmp_array_create_result_n243 = NULL;
    if (hxc_array_ref_create_trivial(hxc_default_allocator(), sizeof(struct hxc_caxecraft_gameplay_BerryDropState), _Alignof(struct hxc_caxecraft_gameplay_BerryDropState), &hxc_l_tmp_array_create_result_n243) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_berryDrops = hxc_l_tmp_array_create_result_n243;
    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n244 = hxc_l_initialLevel;
    hxc_l_gc_roots[132] = (const void *)hxc_l_tmp_load_result_n244;
    if (hxc_l_tmp_load_result_n244 == NULL)
    {
      abort();
    }
    struct hxc_caxecraft_scenario_ScenarioTransform hxc_l_tmp_class_field_load_result_n245 = (*hxc_l_tmp_load_result_n244).hxc_playerSpawn;
    struct hxc_caxecraft_app_RenderPosition hxc_l_tmp_call_result_n246 = hxc_caxecraft_app_SpawnCameraHeading_headingForSpawn(hxc_l_tmp_class_field_load_result_n245);
    struct hxc_caxecraft_app_RenderPosition hxc_l_initialHeading = hxc_l_tmp_call_result_n246;
    double hxc_l_lookX = hxc_l_initialHeading.hxc_x;
    double hxc_l_lookY = hxc_l_initialHeading.hxc_y;
    double hxc_l_lookZ = hxc_l_initialHeading.hxc_z;
    double hxc_l_accumulator = 0.0;
    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n250 = hxc_l_initialSession;
    hxc_l_gc_roots[133] = (const void *)hxc_l_tmp_load_result_n250;
    if (hxc_l_tmp_load_result_n250 == NULL)
    {
      abort();
    }
    struct hxc_caxecraft_domain_GameView hxc_l_tmp_instance_call_result_n251 = hxc_caxecraft_domain_GameSession_view(hxc_l_tmp_load_result_n250);
    struct hxc_caxecraft_domain_GameView hxc_l_initialPresentation = hxc_l_tmp_instance_call_result_n251;
    if (!hxc_l_initialPresentation.hxc_valid)
    {
      if (hxc_array_ref_release(hxc_l_berryDrops) != HXC_STATUS_OK)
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
      hxc_optional_f3c6a518_destroy(&hxc_l_activeEditorTestPlay);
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
    struct hxc_caxecraft_app_MotionHistory hxc_l_tmp_call_result_n254 = hxc_caxecraft_app_MotionInterpolation_start(hxc_l_initialPresentation.hxc_localPlayer.hxc_body);
    struct hxc_caxecraft_app_MotionHistory hxc_l_motionHistory = hxc_l_tmp_call_result_n254;
    hxc_l_gc_roots[134] = (const void *)NULL;
    struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_preparedPortal = NULL;
    hxc_l_gc_roots[135] = (const void *)hxc_l_campaign;
    struct hxc_caxecraft_content_CampaignManifest *hxc_l_initialCampaign = hxc_l_campaign;
    hxc_l_gc_roots[136] = (const void *)hxc_l_campaignLevel;
    struct hxc_caxecraft_content_CampaignLevel *hxc_l_initialCampaignLevel = hxc_l_campaignLevel;
    struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n257 = hxc_l_initialCampaign;
    hxc_l_gc_roots[137] = (const void *)hxc_l_tmp_load_result_n257;
    hxc_l_gc_roots[138] = (const void *)NULL;
    bool hxc_l_tmp_short_circuit_result_n120 = hxc_l_tmp_load_result_n257 != NULL;
    if (hxc_l_tmp_load_result_n257 != NULL)
    {
      hxc_l_gc_roots[139] = (const void *)hxc_l_initialCampaignLevel;
      hxc_l_gc_roots[140] = (const void *)NULL;
      hxc_l_tmp_short_circuit_result_n120 = hxc_l_initialCampaignLevel != NULL;
    }
    if (hxc_l_tmp_short_circuit_result_n120)
    {
      int32_t hxc_l_tmp_record_field_load_result_n260 = hxc_l_initialPresentation.hxc_localPlayer.hxc_id;
      int32_t hxc_l_tmp_record_field_load_result_n261 = hxc_l_initialPresentation.hxc_localPlayer.hxc_vitals.hxc_health;
      struct hxc_caxecraft_content_LevelPlayerOptions hxc_l_portalPlayer = (struct hxc_caxecraft_content_LevelPlayerOptions){ .hxc_aquaticProfile = hxc_l_initialPresentation.hxc_localPlayer.hxc_aquaticProfile, .hxc_entityId = hxc_l_tmp_record_field_load_result_n260, .hxc_initialHealth = hxc_l_tmp_record_field_load_result_n261 };
      struct hxc_caxecraft_content_ContentPackageStore *hxc_l_tmp_load_result_n264 = hxc_l_contentStore;
      hxc_l_gc_roots[141] = (const void *)hxc_l_tmp_load_result_n264;
      struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n265 = hxc_l_initialCampaign;
      hxc_l_gc_roots[142] = (const void *)hxc_l_tmp_load_result_n265;
      struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n266 = hxc_l_initialCampaignLevel;
      hxc_l_gc_roots[143] = (const void *)hxc_l_tmp_load_result_n266;
      struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n267 = hxc_l_initialLevel;
      hxc_l_gc_roots[144] = (const void *)hxc_l_tmp_load_result_n267;
      struct hxc_caxecraft_content_ContentGenerationSequence *hxc_l_tmp_load_result_n268 = hxc_l_generationSequence;
      hxc_l_gc_roots[145] = (const void *)hxc_l_tmp_load_result_n268;
      if (hxc_l_tmp_load_result_n268 == NULL)
      {
        abort();
      }
      int32_t hxc_l_tmp_instance_call_result_n269 = hxc_caxecraft_content_ContentGenerationSequence_allocate(hxc_l_tmp_load_result_n268);
      struct hxc_caxecraft_content_LevelPlayerOptions hxc_l_tmp_load_result_n270 = hxc_l_portalPlayer;
      hxc_l_gc_roots[146] = (const void *)(struct hxc_caxecraft_app_CampaignPortalPreloadRequest){ .hxc_campaign = hxc_l_tmp_load_result_n265, .hxc_nextGeneration = hxc_l_tmp_instance_call_result_n269, .hxc_playerOptions = hxc_l_tmp_load_result_n270, .hxc_sourceLevel = hxc_l_tmp_load_result_n266, .hxc_sourceView = hxc_l_tmp_load_result_n267, .hxc_store = hxc_l_tmp_load_result_n264 }.hxc_campaign;
      hxc_l_gc_roots[147] = (const void *)(struct hxc_caxecraft_app_CampaignPortalPreloadRequest){ .hxc_campaign = hxc_l_tmp_load_result_n265, .hxc_nextGeneration = hxc_l_tmp_instance_call_result_n269, .hxc_playerOptions = hxc_l_tmp_load_result_n270, .hxc_sourceLevel = hxc_l_tmp_load_result_n266, .hxc_sourceView = hxc_l_tmp_load_result_n267, .hxc_store = hxc_l_tmp_load_result_n264 }.hxc_sourceLevel;
      hxc_l_gc_roots[148] = (const void *)(struct hxc_caxecraft_app_CampaignPortalPreloadRequest){ .hxc_campaign = hxc_l_tmp_load_result_n265, .hxc_nextGeneration = hxc_l_tmp_instance_call_result_n269, .hxc_playerOptions = hxc_l_tmp_load_result_n270, .hxc_sourceLevel = hxc_l_tmp_load_result_n266, .hxc_sourceView = hxc_l_tmp_load_result_n267, .hxc_store = hxc_l_tmp_load_result_n264 }.hxc_sourceView;
      hxc_l_gc_roots[149] = (const void *)(struct hxc_caxecraft_app_CampaignPortalPreloadRequest){ .hxc_campaign = hxc_l_tmp_load_result_n265, .hxc_nextGeneration = hxc_l_tmp_instance_call_result_n269, .hxc_playerOptions = hxc_l_tmp_load_result_n270, .hxc_sourceLevel = hxc_l_tmp_load_result_n266, .hxc_sourceView = hxc_l_tmp_load_result_n267, .hxc_store = hxc_l_tmp_load_result_n264 }.hxc_store;
      struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n272 = hxc_l_contentRegistry;
      hxc_l_gc_roots[150] = (const void *)hxc_l_tmp_load_result_n272;
      if (hxc_l_tmp_load_result_n272 == NULL)
      {
        abort();
      }
      struct hxc_compiler_interface_dispatch_caxecraft_scenario_ScenarioContentRegistry_value hxc_l_tmp_interface_value_n273 = (struct hxc_compiler_interface_dispatch_caxecraft_scenario_ScenarioContentRegistry_value){ .object = hxc_l_tmp_load_result_n272, .table = &hxc_itable_compiler_interface_dispatch_caxecraft_content_RuntimeContentRegistry_itable_layout_caxecraf_hb3f384641e1a61bf };
      struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n274 = hxc_l_contentRegistry;
      hxc_l_gc_roots[151] = (const void *)hxc_l_tmp_load_result_n274;
      if (hxc_l_tmp_load_result_n274 == NULL)
      {
        abort();
      }
      struct hxc_compiler_interface_dispatch_caxecraft_content_LevelContentResolver_value hxc_l_tmp_interface_value_n275 = (struct hxc_compiler_interface_dispatch_caxecraft_content_LevelContentResolver_value){ .object = hxc_l_tmp_load_result_n274, .table = &hxc_itable_compiler_interface_dispatch_caxecraft_content_RuntimeContentRegistry_itable_layout_caxecraf_h82ca4f24ca7a7b5a };
      struct hxc_caxecraft_app_CampaignPortalPreloadResult hxc_l_tmp_call_result_n276 = hxc_caxecraft_app_CampaignPortal_preloadCampaignPortal((struct hxc_caxecraft_app_CampaignPortalPreloadRequest){ .hxc_campaign = hxc_l_tmp_load_result_n265, .hxc_nextGeneration = hxc_l_tmp_instance_call_result_n269, .hxc_playerOptions = hxc_l_tmp_load_result_n270, .hxc_sourceLevel = hxc_l_tmp_load_result_n266, .hxc_sourceView = hxc_l_tmp_load_result_n267, .hxc_store = hxc_l_tmp_load_result_n264 }, hxc_l_tmp_interface_value_n273, hxc_l_tmp_interface_value_n275);
      hxc_l_gc_roots[152] = hxc_l_tmp_call_result_n276.hxc_tag == hxc_caxecraft_app_CampaignPortalPreloadResult_CampaignPortalReady ? (const void *)hxc_l_tmp_call_result_n276.hxc_payload.hxc_CampaignPortalReady.hxc_portal : NULL;
      hxc_l_g_h5245aa56229c = hxc_l_tmp_call_result_n276;
      hxc_l_gc_roots[153] = hxc_l_g_h5245aa56229c.hxc_tag == hxc_caxecraft_app_CampaignPortalPreloadResult_CampaignPortalReady ? (const void *)hxc_l_g_h5245aa56229c.hxc_payload.hxc_CampaignPortalReady.hxc_portal : NULL;
      switch (hxc_l_g_h5245aa56229c.hxc_tag) {
        case hxc_caxecraft_app_CampaignPortalPreloadResult_CampaignPortalNotDeclared:
          {
            break;
          }
        case hxc_caxecraft_app_CampaignPortalPreloadResult_CampaignPortalReady:
          {
            hxc_l_gc_roots[154] = hxc_l_g_h5245aa56229c.hxc_tag == hxc_caxecraft_app_CampaignPortalPreloadResult_CampaignPortalReady ? (const void *)hxc_l_g_h5245aa56229c.hxc_payload.hxc_CampaignPortalReady.hxc_portal : NULL;
            if (hxc_l_g_h5245aa56229c.hxc_tag != hxc_caxecraft_app_CampaignPortalPreloadResult_CampaignPortalReady)
            {
              abort();
            }
            struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_tmp_enum_payload_project_n279 = hxc_l_g_h5245aa56229c.hxc_payload.hxc_CampaignPortalReady.hxc_portal;
            hxc_l_gc_roots[155] = (const void *)hxc_l_tmp_enum_payload_project_n279;
            struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_portal_h6534aab6a27c = hxc_l_tmp_enum_payload_project_n279;
            hxc_l_gc_roots[156] = (const void *)hxc_l_portal_h6534aab6a27c;
            hxc_l_preparedPortal = hxc_l_portal_h6534aab6a27c;
            struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_tmp_load_result_n281 = hxc_l_portal_h6534aab6a27c;
            hxc_l_gc_roots[157] = (const void *)hxc_l_tmp_load_result_n281;
            if (hxc_l_tmp_load_result_n281 == NULL)
            {
              abort();
            }
            struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_class_field_load_result_n282 = (*hxc_l_tmp_load_result_n281).hxc_destinationValue;
            hxc_l_gc_roots[158] = (const void *)hxc_l_tmp_class_field_load_result_n282;
            if (hxc_l_tmp_class_field_load_result_n282 == NULL)
            {
              abort();
            }
            hxc_string hxc_l_tmp_class_field_load_result_n283 = (*hxc_l_tmp_class_field_load_result_n282).hxc_id;
            hxc_string hxc_l_tmp_string_concat_result_n284 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
            if (hxc_string_concat_ref((hxc_string){ (const uint8_t *)"caxecraft: campaign-portal=", 27, true, NULL }, hxc_l_tmp_class_field_load_result_n283, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n284) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_tmp_sys_println_string_argument_owner_n124 = hxc_l_tmp_string_concat_result_n284;
            if (hxc_io_println(hxc_l_tmp_sys_println_string_argument_owner_n124) != HXC_STATUS_OK)
            {
              if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n124) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_enum_9b450cfc_destroy(&hxc_l_g_h5245aa56229c);
              if (hxc_array_ref_release(hxc_l_berryDrops) != HXC_STATUS_OK)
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
              hxc_optional_f3c6a518_destroy(&hxc_l_activeEditorTestPlay);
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
    int32_t hxc_l_selectedMode = 0;
    int32_t hxc_l_locale = 0;
    bool hxc_l_showInitialTitle = true;
    enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n287 = hxc_caxecraft_app_AppScreen_initialScreen(hxc_l_showInitialTitle);
    enum hxc_caxecraft_app_AppScreen hxc_l_screen = hxc_l_tmp_call_result_n287;
    bool hxc_l_tmp_call_result_n289 = hxc_caxecraft_app_AppScreen_capturesPointer(hxc_l_screen);
    if (hxc_l_tmp_call_result_n289)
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
    int32_t hxc_l_aquaticEquipmentCode = -1;
    int32_t hxc_l_aquaticEquipmentFrames = 0;
    while (1)
    {
      bool hxc_l_tmp_load_result_n290 = hxc_l_quit;
      bool hxc_l_tmp_short_circuit_result_n145 = !hxc_l_tmp_load_result_n290;
      if (!hxc_l_tmp_load_result_n290)
      {
        bool hxc_l_tmp_native_call_result_n291 = WindowShouldClose();
        hxc_l_tmp_short_circuit_result_n145 = !hxc_l_tmp_native_call_result_n291;
      }
      if (!hxc_l_tmp_short_circuit_result_n145)
      {
        break;
      }
      if (hxc_l_screen == hxc_caxecraft_app_AppScreen_EditorTestPlay)
      {
        hxc_l_gc_roots[169] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_runtime : NULL;
        hxc_l_gc_roots[170] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
        hxc_l_gc_roots[171] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
        hxc_l_gc_roots[172] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
        hxc_l_gc_roots[173] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
        hxc_l_run_hefd5b31713eb = hxc_l_activeEditorTestPlay;
        if (hxc_optional_f3c6a518_retain(&hxc_l_run_hefd5b31713eb) != HXC_STATUS_OK)
        {
          abort();
        }
        struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_tmp_load_result_n296 = hxc_l_run_hefd5b31713eb;
        hxc_l_gc_roots[174] = hxc_l_tmp_load_result_n296.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n296.hxc_value.hxc_runtime : NULL;
        hxc_l_gc_roots[175] = hxc_l_tmp_load_result_n296.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n296.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
        hxc_l_gc_roots[176] = hxc_l_tmp_load_result_n296.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n296.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
        hxc_l_gc_roots[177] = hxc_l_tmp_load_result_n296.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n296.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
        hxc_l_gc_roots[178] = hxc_l_tmp_load_result_n296.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n296.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
        bool hxc_l_tmp_short_circuit_result_n147 = !hxc_l_tmp_load_result_n296.hxc_has_value;
        if (!!hxc_l_tmp_load_result_n296.hxc_has_value)
        {
          struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_tmp_load_result_n297 = hxc_l_run_hefd5b31713eb;
          hxc_l_gc_roots[184] = hxc_l_tmp_load_result_n297.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n297.hxc_value.hxc_runtime : NULL;
          hxc_l_gc_roots[185] = hxc_l_tmp_load_result_n297.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n297.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
          hxc_l_gc_roots[186] = hxc_l_tmp_load_result_n297.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n297.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
          hxc_l_gc_roots[187] = hxc_l_tmp_load_result_n297.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n297.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
          hxc_l_gc_roots[188] = hxc_l_tmp_load_result_n297.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n297.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
          if (!hxc_l_tmp_load_result_n297.hxc_has_value)
          {
            abort();
          }
          hxc_l_gc_roots[189] = (const void *)hxc_l_tmp_load_result_n297.hxc_value.hxc_runtime;
          hxc_l_gc_roots[190] = (const void *)hxc_l_tmp_load_result_n297.hxc_value.hxc_snapshot.hxc_campaignLevel;
          hxc_l_gc_roots[191] = (const void *)hxc_l_tmp_load_result_n297.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel;
          hxc_l_gc_roots[192] = (const void *)hxc_l_tmp_load_result_n297.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal;
          hxc_l_gc_roots[193] = (const void *)hxc_l_tmp_load_result_n297.hxc_value.hxc_snapshot.hxc_preparedPortal;
          struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_optional_record_field_project_n299 = hxc_l_tmp_load_result_n297.hxc_value.hxc_runtime;
          hxc_l_gc_roots[194] = (const void *)hxc_l_tmp_optional_record_field_project_n299;
          if (hxc_l_tmp_optional_record_field_project_n299 == NULL)
          {
            abort();
          }
          struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_class_field_load_result_n300 = (*hxc_l_tmp_optional_record_field_project_n299).hxc_active;
          hxc_l_gc_roots[195] = (const void *)hxc_l_tmp_class_field_load_result_n300;
          hxc_l_gc_roots[196] = (const void *)NULL;
          hxc_l_tmp_short_circuit_result_n147 = hxc_l_tmp_class_field_load_result_n300 == NULL;
        }
        if (hxc_l_tmp_short_circuit_result_n147)
        {
          if (hxc_io_println((hxc_string){ (const uint8_t *)"caxecraft: editor Test Play lost its disposable runtime", 55, true, NULL }) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_l_gc_roots[197] = hxc_l_run_hefd5b31713eb.hxc_has_value ? (const void *)hxc_l_run_hefd5b31713eb.hxc_value.hxc_runtime : NULL;
          hxc_l_gc_roots[198] = hxc_l_run_hefd5b31713eb.hxc_has_value ? (const void *)hxc_l_run_hefd5b31713eb.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
          hxc_l_gc_roots[199] = hxc_l_run_hefd5b31713eb.hxc_has_value ? (const void *)hxc_l_run_hefd5b31713eb.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
          hxc_l_gc_roots[200] = hxc_l_run_hefd5b31713eb.hxc_has_value ? (const void *)hxc_l_run_hefd5b31713eb.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
          hxc_l_gc_roots[201] = hxc_l_run_hefd5b31713eb.hxc_has_value ? (const void *)hxc_l_run_hefd5b31713eb.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
          if (hxc_l_run_hefd5b31713eb.hxc_has_value)
          {
            struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_tmp_load_result_n303 = hxc_l_run_hefd5b31713eb;
            hxc_l_gc_roots[202] = hxc_l_tmp_load_result_n303.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n303.hxc_value.hxc_runtime : NULL;
            hxc_l_gc_roots[203] = hxc_l_tmp_load_result_n303.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n303.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
            hxc_l_gc_roots[204] = hxc_l_tmp_load_result_n303.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n303.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
            hxc_l_gc_roots[205] = hxc_l_tmp_load_result_n303.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n303.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
            hxc_l_gc_roots[206] = hxc_l_tmp_load_result_n303.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n303.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
            if (!hxc_l_tmp_load_result_n303.hxc_has_value)
            {
              abort();
            }
            hxc_l_gc_roots[207] = (const void *)hxc_l_tmp_load_result_n303.hxc_value.hxc_runtime;
            hxc_l_gc_roots[208] = (const void *)hxc_l_tmp_load_result_n303.hxc_value.hxc_snapshot.hxc_campaignLevel;
            hxc_l_gc_roots[209] = (const void *)hxc_l_tmp_load_result_n303.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel;
            hxc_l_gc_roots[210] = (const void *)hxc_l_tmp_load_result_n303.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal;
            hxc_l_gc_roots[211] = (const void *)hxc_l_tmp_load_result_n303.hxc_value.hxc_snapshot.hxc_preparedPortal;
            struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_optional_record_field_project_n305 = hxc_l_tmp_load_result_n303.hxc_value.hxc_runtime;
            hxc_l_gc_roots[212] = (const void *)hxc_l_tmp_optional_record_field_project_n305;
            if (hxc_l_tmp_optional_record_field_project_n305 == NULL)
            {
              abort();
            }
            hxc_caxecraft_app_EditorTestPlayRuntime_stop(hxc_l_tmp_optional_record_field_project_n305);
          }
          hxc_l_gc_roots[213] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_runtime : NULL;
          hxc_l_gc_roots[214] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
          hxc_l_gc_roots[215] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
          hxc_l_gc_roots[216] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
          hxc_l_gc_roots[217] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
          hxc_optional_f3c6a518_destroy(&hxc_l_activeEditorTestPlay);
          hxc_l_activeEditorTestPlay = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false };
          struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n306 = hxc_l_editorScreen;
          hxc_l_gc_roots[218] = (const void *)hxc_l_tmp_load_result_n306;
          if (hxc_l_tmp_load_result_n306 == NULL)
          {
            abort();
          }
          hxc_caxecraft_app_CaxecraftEditorScreen_finishTestPlay(hxc_l_tmp_load_result_n306, false);
          hxc_l_quit = true;
          hxc_optional_f3c6a518_destroy(&hxc_l_run_hefd5b31713eb);
          break;
        }
        else
        {
          hxc_optional_f3c6a518_destroy(&hxc_l_run_hefd5b31713eb);
        }
      }
      else
      {
        hxc_l_gc_roots[179] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_runtime : NULL;
        hxc_l_gc_roots[180] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
        hxc_l_gc_roots[181] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
        hxc_l_gc_roots[182] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
        hxc_l_gc_roots[183] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
        if (hxc_l_activeEditorTestPlay.hxc_has_value)
        {
          if (hxc_io_println((hxc_string){ (const uint8_t *)"caxecraft: editor Test Play runtime escaped its screen", 54, true, NULL }) != HXC_STATUS_OK)
          {
            abort();
          }
          struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_tmp_load_result_n308 = hxc_l_activeEditorTestPlay;
          hxc_l_gc_roots[219] = hxc_l_tmp_load_result_n308.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n308.hxc_value.hxc_runtime : NULL;
          hxc_l_gc_roots[220] = hxc_l_tmp_load_result_n308.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n308.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
          hxc_l_gc_roots[221] = hxc_l_tmp_load_result_n308.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n308.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
          hxc_l_gc_roots[222] = hxc_l_tmp_load_result_n308.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n308.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
          hxc_l_gc_roots[223] = hxc_l_tmp_load_result_n308.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n308.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
          if (!hxc_l_tmp_load_result_n308.hxc_has_value)
          {
            abort();
          }
          hxc_l_gc_roots[224] = (const void *)hxc_l_tmp_load_result_n308.hxc_value.hxc_runtime;
          hxc_l_gc_roots[225] = (const void *)hxc_l_tmp_load_result_n308.hxc_value.hxc_snapshot.hxc_campaignLevel;
          hxc_l_gc_roots[226] = (const void *)hxc_l_tmp_load_result_n308.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel;
          hxc_l_gc_roots[227] = (const void *)hxc_l_tmp_load_result_n308.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal;
          hxc_l_gc_roots[228] = (const void *)hxc_l_tmp_load_result_n308.hxc_value.hxc_snapshot.hxc_preparedPortal;
          struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_optional_record_field_project_n310 = hxc_l_tmp_load_result_n308.hxc_value.hxc_runtime;
          hxc_l_gc_roots[229] = (const void *)hxc_l_tmp_optional_record_field_project_n310;
          if (hxc_l_tmp_optional_record_field_project_n310 == NULL)
          {
            abort();
          }
          hxc_caxecraft_app_EditorTestPlayRuntime_stop(hxc_l_tmp_optional_record_field_project_n310);
          hxc_l_gc_roots[230] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_runtime : NULL;
          hxc_l_gc_roots[231] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
          hxc_l_gc_roots[232] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
          hxc_l_gc_roots[233] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
          hxc_l_gc_roots[234] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
          hxc_optional_f3c6a518_destroy(&hxc_l_activeEditorTestPlay);
          hxc_l_activeEditorTestPlay = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false };
          struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n311 = hxc_l_editorScreen;
          hxc_l_gc_roots[235] = (const void *)hxc_l_tmp_load_result_n311;
          if (hxc_l_tmp_load_result_n311 == NULL)
          {
            abort();
          }
          hxc_caxecraft_app_CaxecraftEditorScreen_finishTestPlay(hxc_l_tmp_load_result_n311, false);
          hxc_l_quit = true;
          break;
        }
      }
      bool hxc_l_tmp_call_result_n313 = hxc_caxecraft_app_AppScreen_showsLoading(hxc_l_screen);
      bool hxc_l_loadingAtFrameStart = hxc_l_tmp_call_result_n313;
      hxc_l_gc_roots[236] = (const void *)hxc_l_activeLevel;
      struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_frameLevelOwner = hxc_l_activeLevel;
      if (hxc_l_screen == hxc_caxecraft_app_AppScreen_EditorTestPlay)
      {
        hxc_l_gc_roots[237] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_runtime : NULL;
        hxc_l_gc_roots[238] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
        hxc_l_gc_roots[239] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
        hxc_l_gc_roots[240] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
        hxc_l_gc_roots[241] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
        hxc_l_run_hfdde9b22adea = hxc_l_activeEditorTestPlay;
        if (hxc_optional_f3c6a518_retain(&hxc_l_run_hfdde9b22adea) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_gc_roots[242] = hxc_l_run_hfdde9b22adea.hxc_has_value ? (const void *)hxc_l_run_hfdde9b22adea.hxc_value.hxc_runtime : NULL;
        hxc_l_gc_roots[243] = hxc_l_run_hfdde9b22adea.hxc_has_value ? (const void *)hxc_l_run_hfdde9b22adea.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
        hxc_l_gc_roots[244] = hxc_l_run_hfdde9b22adea.hxc_has_value ? (const void *)hxc_l_run_hfdde9b22adea.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
        hxc_l_gc_roots[245] = hxc_l_run_hfdde9b22adea.hxc_has_value ? (const void *)hxc_l_run_hfdde9b22adea.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
        hxc_l_gc_roots[246] = hxc_l_run_hfdde9b22adea.hxc_has_value ? (const void *)hxc_l_run_hfdde9b22adea.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
        if (hxc_l_run_hfdde9b22adea.hxc_has_value)
        {
          struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_tmp_load_result_n319 = hxc_l_run_hfdde9b22adea;
          hxc_l_gc_roots[254] = hxc_l_tmp_load_result_n319.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n319.hxc_value.hxc_runtime : NULL;
          hxc_l_gc_roots[255] = hxc_l_tmp_load_result_n319.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n319.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
          hxc_l_gc_roots[256] = hxc_l_tmp_load_result_n319.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n319.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
          hxc_l_gc_roots[257] = hxc_l_tmp_load_result_n319.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n319.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
          hxc_l_gc_roots[258] = hxc_l_tmp_load_result_n319.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n319.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
          if (!hxc_l_tmp_load_result_n319.hxc_has_value)
          {
            abort();
          }
          hxc_l_gc_roots[259] = (const void *)hxc_l_tmp_load_result_n319.hxc_value.hxc_runtime;
          hxc_l_gc_roots[260] = (const void *)hxc_l_tmp_load_result_n319.hxc_value.hxc_snapshot.hxc_campaignLevel;
          hxc_l_gc_roots[261] = (const void *)hxc_l_tmp_load_result_n319.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel;
          hxc_l_gc_roots[262] = (const void *)hxc_l_tmp_load_result_n319.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal;
          hxc_l_gc_roots[263] = (const void *)hxc_l_tmp_load_result_n319.hxc_value.hxc_snapshot.hxc_preparedPortal;
          struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_optional_record_field_project_n321 = hxc_l_tmp_load_result_n319.hxc_value.hxc_runtime;
          hxc_l_gc_roots[264] = (const void *)hxc_l_tmp_optional_record_field_project_n321;
          if (hxc_l_tmp_optional_record_field_project_n321 == NULL)
          {
            abort();
          }
          struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_class_field_load_result_n322 = (*hxc_l_tmp_optional_record_field_project_n321).hxc_active;
          hxc_l_gc_roots[265] = (const void *)hxc_l_tmp_class_field_load_result_n322;
          struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_testLevel_hf602be188e18 = hxc_l_tmp_class_field_load_result_n322;
          hxc_l_gc_roots[266] = (const void *)hxc_l_testLevel_hf602be188e18;
          hxc_l_gc_roots[267] = (const void *)NULL;
          if (hxc_l_testLevel_hf602be188e18 != NULL)
          {
            hxc_l_gc_roots[268] = (const void *)hxc_l_testLevel_hf602be188e18;
            hxc_l_frameLevelOwner = hxc_l_testLevel_hf602be188e18;
          }
        }
        hxc_optional_f3c6a518_destroy(&hxc_l_run_hfdde9b22adea);
      }
      struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_load_result_n325 = hxc_l_frameLevelOwner;
      hxc_l_gc_roots[247] = (const void *)hxc_l_tmp_load_result_n325;
      if (hxc_l_tmp_load_result_n325 == NULL)
      {
        abort();
      }
      struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_class_field_load_result_n326 = (*hxc_l_tmp_load_result_n325).hxc_activeView;
      hxc_l_gc_roots[248] = (const void *)hxc_l_tmp_class_field_load_result_n326;
      struct hxc_caxecraft_app_PlayableLevelView *hxc_l_levelView_h37960af8bef4 = hxc_l_tmp_class_field_load_result_n326;
      struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_load_result_n327 = hxc_l_frameLevelOwner;
      hxc_l_gc_roots[249] = (const void *)hxc_l_tmp_load_result_n327;
      if (hxc_l_tmp_load_result_n327 == NULL)
      {
        abort();
      }
      struct hxc_caxecraft_content_ActiveContent *hxc_l_tmp_class_field_load_result_n328 = (*hxc_l_tmp_load_result_n327).hxc_content;
      hxc_l_gc_roots[250] = (const void *)hxc_l_tmp_class_field_load_result_n328;
      if (hxc_l_tmp_class_field_load_result_n328 == NULL)
      {
        abort();
      }
      struct hxc_caxecraft_content_LoadedContentGeneration *hxc_l_tmp_class_field_load_result_n329 = (*hxc_l_tmp_class_field_load_result_n328).hxc_active;
      hxc_l_gc_roots[251] = (const void *)hxc_l_tmp_class_field_load_result_n329;
      if (hxc_l_tmp_class_field_load_result_n329 == NULL)
      {
        abort();
      }
      struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_class_field_load_result_n330 = (*hxc_l_tmp_class_field_load_result_n329).hxc_ownedSession;
      hxc_l_gc_roots[252] = (const void *)hxc_l_tmp_class_field_load_result_n330;
      struct hxc_caxecraft_domain_GameSession *hxc_l_session = hxc_l_tmp_class_field_load_result_n330;
      struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n331 = hxc_l_session;
      hxc_l_gc_roots[253] = (const void *)hxc_l_tmp_load_result_n331;
      if (hxc_l_tmp_load_result_n331 == NULL)
      {
        abort();
      }
      struct hxc_caxecraft_domain_GameView hxc_l_tmp_instance_call_result_n332 = hxc_caxecraft_domain_GameSession_view(hxc_l_tmp_load_result_n331);
      struct hxc_caxecraft_domain_GameView hxc_l_initialView = hxc_l_tmp_instance_call_result_n332;
      if (!hxc_l_initialView.hxc_valid)
      {
        hxc_l_quit = true;
      }
      struct hxc_caxecraft_domain_Character hxc_l_character = hxc_l_initialView.hxc_localPlayer;
      bool hxc_l_recapturedThisFrame = false;
      bool hxc_l_resetMotionThisFrame = false;
      float hxc_l_tmp_native_call_result_n335 = GetFrameTime();
      double hxc_l_frameSeconds = (double)hxc_l_tmp_native_call_result_n335;
      if (hxc_l_frameSeconds > 0.25)
      {
        hxc_l_frameSeconds = 0.25;
      }
      bool hxc_l_tmp_native_call_result_n337 = IsWindowFocused();
      bool hxc_l_focused = hxc_l_tmp_native_call_result_n337;
      bool hxc_l_tmp_call_result_n339 = hxc_caxecraft_app_AppScreen_capturesPointer(hxc_l_screen);
      bool hxc_l_tmp_call_result_n341 = hxc_caxecraft_app_AppScreen_pausesSimulation(hxc_l_screen);
      bool hxc_l_tmp_load_result_n342 = hxc_l_focused;
      struct hxc_caxecraft_app_RaylibGameInputSample hxc_l_tmp_call_result_n344 = hxc_caxecraft_app_RaylibGameInput_sampleGameInput(hxc_l_tmp_call_result_n339, hxc_l_tmp_call_result_n341, hxc_l_tmp_load_result_n342, hxc_l_frameSeconds);
      struct hxc_caxecraft_app_RaylibGameInputSample hxc_l_realInput = hxc_l_tmp_call_result_n344;
      struct hxc_caxecraft_pilot_GameInputFrame hxc_l_frameInput = hxc_l_realInput.hxc_frame;
      int32_t hxc_l_promptDevice = hxc_l_realInput.hxc_promptDevice;
      bool hxc_l_tmp_call_result_n347 = hxc_caxecraft_app_RaylibGameInput_debugHudTogglePressed();
      if (hxc_l_tmp_call_result_n347)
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
      bool hxc_l_tmp_call_result_n368 = hxc_caxecraft_app_AppScreen_capturesPointer(hxc_l_screen);
      bool hxc_l_tmp_call_result_n369 = hxc_caxecraft_app_RaylibGameInput_cameraTogglePressed(hxc_l_tmp_call_result_n368);
      bool hxc_l_cameraTogglePressed = hxc_l_tmp_call_result_n369;
      enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n370 = hxc_l_screen;
      bool hxc_l_tmp_load_result_n371 = hxc_l_focused;
      bool hxc_l_tmp_call_result_n373 = hxc_caxecraft_app_AppScreen_stopsEditorTestPlay(hxc_l_tmp_load_result_n370, hxc_l_tmp_load_result_n371, hxc_l_pausePressed);
      if (!hxc_l_tmp_call_result_n373)
      {
        hxc_l_gc_roots[279] = (const void *)NULL;
        struct hxc_caxecraft_content_CampaignLevel *hxc_l_requestedCampaignLevel = NULL;
        hxc_l_gc_roots[280] = (const void *)NULL;
        struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_requestedCampaignPortal = NULL;
        if (hxc_l_screen == hxc_caxecraft_app_AppScreen_Playing)
        {
          hxc_l_gc_roots[316] = (const void *)hxc_l_pendingCampaignPortal;
          hxc_l_requestedCampaignPortal = hxc_l_pendingCampaignPortal;
          hxc_l_gc_roots[317] = (const void *)NULL;
          hxc_l_pendingCampaignPortal = NULL;
        }
        bool hxc_l_tmp_load_result_n437 = hxc_l_loadingAtFrameStart;
        bool hxc_l_tmp_short_circuit_result_n193 = hxc_l_tmp_load_result_n437;
        if (hxc_l_tmp_load_result_n437)
        {
          hxc_l_tmp_short_circuit_result_n193 = hxc_l_loadingFramePresented;
        }
        if (hxc_l_tmp_short_circuit_result_n193)
        {
          hxc_l_gc_roots[318] = (const void *)hxc_l_pendingCampaignLevel;
          hxc_l_requestedCampaignLevel = hxc_l_pendingCampaignLevel;
        }
        bool hxc_l_requestedFromCampaignMenu = false;
        struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n441 = hxc_l_requestedCampaignLevel;
        hxc_l_gc_roots[319] = (const void *)hxc_l_tmp_load_result_n441;
        hxc_l_gc_roots[320] = (const void *)NULL;
        bool hxc_l_tmp_short_circuit_result_n196 = hxc_l_tmp_load_result_n441 != NULL;
        if (hxc_l_tmp_load_result_n441 != NULL)
        {
          hxc_l_tmp_short_circuit_result_n196 = hxc_l_loadingAtFrameStart;
        }
        bool hxc_l_requestedFromAuthoredExit = hxc_l_tmp_short_circuit_result_n196;
        bool hxc_l_tmp_load_result_n444 = hxc_l_quit;
        bool hxc_l_tmp_short_circuit_result_n197 = !hxc_l_tmp_load_result_n444;
        if (!hxc_l_tmp_load_result_n444)
        {
          enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n445 = hxc_l_screen;
          bool hxc_l_tmp_call_result_n447 = hxc_caxecraft_app_TitleMenuFlow_allowsCampaignTravel(hxc_l_tmp_load_result_n445, hxc_l_selectedMode);
          hxc_l_tmp_short_circuit_result_n197 = hxc_l_tmp_call_result_n447;
        }
        bool hxc_l_tmp_short_circuit_load_result_n448 = hxc_l_tmp_short_circuit_result_n197;
        bool hxc_l_tmp_short_circuit_result_n198 = hxc_l_tmp_short_circuit_load_result_n448;
        if (hxc_l_tmp_short_circuit_load_result_n448)
        {
          hxc_l_tmp_short_circuit_result_n198 = hxc_l_travelPressed;
        }
        if (hxc_l_tmp_short_circuit_result_n198)
        {
          hxc_l_gc_roots[321] = (const void *)hxc_l_campaign;
          struct hxc_caxecraft_content_CampaignManifest *hxc_l_selectedCampaign_hc1e0a070194e = hxc_l_campaign;
          hxc_l_gc_roots[322] = (const void *)hxc_l_campaignLevel;
          struct hxc_caxecraft_content_CampaignLevel *hxc_l_sourceLevel_hceb913a889be = hxc_l_campaignLevel;
          struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n453 = hxc_l_selectedCampaign_hc1e0a070194e;
          hxc_l_gc_roots[323] = (const void *)hxc_l_tmp_load_result_n453;
          hxc_l_gc_roots[324] = (const void *)NULL;
          bool hxc_l_tmp_short_circuit_result_n201 = hxc_l_tmp_load_result_n453 != NULL;
          if (hxc_l_tmp_load_result_n453 != NULL)
          {
            hxc_l_gc_roots[325] = (const void *)hxc_l_sourceLevel_hceb913a889be;
            hxc_l_gc_roots[326] = (const void *)NULL;
            hxc_l_tmp_short_circuit_result_n201 = hxc_l_sourceLevel_hceb913a889be != NULL;
          }
          if (hxc_l_tmp_short_circuit_result_n201)
          {
            struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n456 = hxc_l_selectedCampaign_hc1e0a070194e;
            hxc_l_gc_roots[327] = (const void *)hxc_l_tmp_load_result_n456;
            if (hxc_l_tmp_load_result_n456 == NULL)
            {
              abort();
            }
            struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n457 = hxc_l_sourceLevel_hceb913a889be;
            hxc_l_gc_roots[328] = (const void *)hxc_l_tmp_load_result_n457;
            if (hxc_l_tmp_load_result_n457 == NULL)
            {
              abort();
            }
            hxc_string hxc_l_tmp_class_field_load_result_n458 = (*hxc_l_tmp_load_result_n457).hxc_id;
            struct hxc_caxecraft_content_CampaignTransition *hxc_l_tmp_instance_call_result_n459 = hxc_caxecraft_content_CampaignManifest_unambiguousTransitionFrom(hxc_l_tmp_load_result_n456, hxc_l_tmp_class_field_load_result_n458);
            hxc_l_gc_roots[329] = (const void *)hxc_l_tmp_instance_call_result_n459;
            struct hxc_caxecraft_content_CampaignTransition *hxc_l_transition_h117573b51b5f = hxc_l_tmp_instance_call_result_n459;
            hxc_l_gc_roots[330] = (const void *)hxc_l_transition_h117573b51b5f;
            hxc_l_gc_roots[331] = (const void *)NULL;
            if (hxc_l_transition_h117573b51b5f == NULL)
            {
              struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n461 = hxc_l_sourceLevel_hceb913a889be;
              hxc_l_gc_roots[332] = (const void *)hxc_l_tmp_load_result_n461;
              if (hxc_l_tmp_load_result_n461 == NULL)
              {
                abort();
              }
              hxc_string hxc_l_tmp_class_field_load_result_n462 = (*hxc_l_tmp_load_result_n461).hxc_id;
              hxc_string hxc_l_tmp_string_concat_result_n463 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
              if (hxc_string_concat_ref((hxc_string){ (const uint8_t *)"caxecraft: campaign travel requires exactly one outgoing transition from ", 73, true, NULL }, hxc_l_tmp_class_field_load_result_n462, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n463) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_l_tmp_sys_println_string_argument_owner_n203 = hxc_l_tmp_string_concat_result_n463;
              if (hxc_io_println(hxc_l_tmp_sys_println_string_argument_owner_n203) != HXC_STATUS_OK)
              {
                if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n203) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_array_ref_release(hxc_l_berryDrops) != HXC_STATUS_OK)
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
                hxc_optional_f3c6a518_destroy(&hxc_l_activeEditorTestPlay);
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
              if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n203) != HXC_STATUS_OK)
              {
                abort();
              }
            }
            else
            {
              struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n465 = hxc_l_selectedCampaign_hc1e0a070194e;
              hxc_l_gc_roots[333] = (const void *)hxc_l_tmp_load_result_n465;
              if (hxc_l_tmp_load_result_n465 == NULL)
              {
                abort();
              }
              struct hxc_caxecraft_content_CampaignTransition *hxc_l_tmp_load_result_n466 = hxc_l_transition_h117573b51b5f;
              hxc_l_gc_roots[334] = (const void *)hxc_l_tmp_load_result_n466;
              if (hxc_l_tmp_load_result_n466 == NULL)
              {
                abort();
              }
              hxc_string hxc_l_tmp_class_field_load_result_n467 = (*hxc_l_tmp_load_result_n466).hxc_destinationLevel;
              struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_instance_call_result_n468 = hxc_caxecraft_content_CampaignManifest_level(hxc_l_tmp_load_result_n465, hxc_l_tmp_class_field_load_result_n467);
              hxc_l_gc_roots[335] = (const void *)hxc_l_tmp_instance_call_result_n468;
              struct hxc_caxecraft_content_CampaignLevel *hxc_l_destination_h8de3702358b7 = hxc_l_tmp_instance_call_result_n468;
              hxc_l_gc_roots[336] = (const void *)hxc_l_destination_h8de3702358b7;
              hxc_l_gc_roots[337] = (const void *)NULL;
              if (hxc_l_destination_h8de3702358b7 == NULL)
              {
                if (hxc_io_println((hxc_string){ (const uint8_t *)"caxecraft: campaign destination disappeared after manifest validation", 69, true, NULL }) != HXC_STATUS_OK)
                {
                  abort();
                }
              }
              else
              {
                hxc_l_gc_roots[338] = (const void *)hxc_l_destination_h8de3702358b7;
                hxc_l_requestedCampaignLevel = hxc_l_destination_h8de3702358b7;
              }
            }
          }
        }
        bool hxc_l_tmp_call_result_n472 = hxc_caxecraft_app_AppScreen_showsCampaignSelection(hxc_l_screen);
        bool hxc_l_tmp_short_circuit_result_n205 = hxc_l_tmp_call_result_n472;
        if (hxc_l_tmp_call_result_n472)
        {
          hxc_l_tmp_short_circuit_result_n205 = hxc_l_focused;
        }
        if (hxc_l_tmp_short_circuit_result_n205)
        {
          bool hxc_l_tmp_native_call_result_n475 = IsKeyPressed((int32_t)76);
          if (hxc_l_tmp_native_call_result_n475)
          {
            struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n476 = hxc_l_uiCatalog;
            hxc_l_gc_roots[339] = (const void *)hxc_l_tmp_load_result_n476;
            if (hxc_l_tmp_load_result_n476 == NULL)
            {
              abort();
            }
            int32_t hxc_l_tmp_instance_call_result_n478 = hxc_caxecraft_localization_RuntimeUiCatalog_nextLocale(hxc_l_tmp_load_result_n476, hxc_l_locale);
            hxc_l_locale = hxc_l_tmp_instance_call_result_n478;
          }
          struct Vector2 hxc_l_tmp_native_call_result_n479 = GetMousePosition();
          struct Vector2 hxc_l_campaignMouse = hxc_l_tmp_native_call_result_n479;
          double hxc_l_tmp_static_call_argument_0_n208 = (double)hxc_l_campaignMouse.x;
          double hxc_l_tmp_static_call_argument_1_n209 = (double)hxc_l_campaignMouse.y;
          int32_t hxc_l_tmp_native_call_result_n484 = GetScreenWidth();
          int32_t hxc_l_tmp_static_call_argument_2_n210 = (int32_t)hxc_l_tmp_native_call_result_n484;
          int32_t hxc_l_tmp_native_call_result_n485 = GetScreenHeight();
          int32_t hxc_l_tmp_static_call_argument_3_n211 = (int32_t)hxc_l_tmp_native_call_result_n485;
          struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n486 = hxc_l_campaign;
          hxc_l_gc_roots[340] = (const void *)hxc_l_tmp_load_result_n486;
          hxc_l_gc_roots[341] = (const void *)NULL;
          int32_t hxc_l_tmp_conditional_result_n212 = 0;
          if (hxc_l_tmp_load_result_n486 == NULL)
          {
            hxc_l_tmp_conditional_result_n212 = 0;
          }
          else
          {
            struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n487 = hxc_l_campaign;
            hxc_l_gc_roots[342] = (const void *)hxc_l_tmp_load_result_n487;
            if (hxc_l_tmp_load_result_n487 == NULL)
            {
              abort();
            }
            struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n488 = (*hxc_l_tmp_load_result_n487).hxc_admittedLevels;
            hxc_l_gc_roots[343] = (const void *)hxc_l_tmp_class_field_load_result_n488;
            int32_t hxc_l_tmp_array_length_result_n489;
            if (hxc_array_ref_length(hxc_l_tmp_class_field_load_result_n488, &hxc_l_tmp_array_length_result_n489) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_tmp_conditional_result_n212 = hxc_l_tmp_array_length_result_n489;
          }
          int32_t hxc_l_tmp_conditional_load_result_n490 = hxc_l_tmp_conditional_result_n212;
          int32_t hxc_l_tmp_load_result_n491 = hxc_l_selectedCampaignLevelIndex;
          double hxc_l_tmp_static_call_argument_0_load_result_n492 = hxc_l_tmp_static_call_argument_0_n208;
          double hxc_l_tmp_static_call_argument_1_load_result_n493 = hxc_l_tmp_static_call_argument_1_n209;
          int32_t hxc_l_tmp_static_call_argument_2_load_result_n494 = hxc_l_tmp_static_call_argument_2_n210;
          struct hxc_caxecraft_app_CampaignMenuHit hxc_l_tmp_call_result_n496 = hxc_caxecraft_app_CampaignMenu_selectionAt(hxc_l_tmp_static_call_argument_0_load_result_n492, hxc_l_tmp_static_call_argument_1_load_result_n493, hxc_l_tmp_static_call_argument_2_load_result_n494, hxc_l_tmp_static_call_argument_3_n211, hxc_l_tmp_conditional_load_result_n490, hxc_l_tmp_load_result_n491);
          struct hxc_caxecraft_app_CampaignMenuHit hxc_l_campaignChoice = hxc_l_tmp_call_result_n496;
          bool hxc_l_tmp_native_call_result_n497 = IsMouseButtonPressed((int32_t)0);
          bool hxc_l_campaignPointerPressed = hxc_l_tmp_native_call_result_n497;
          int32_t hxc_l_tmp_record_field_selectedLevelIndex_n215 = hxc_l_selectedCampaignLevelIndex;
          struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n499 = hxc_l_campaign;
          hxc_l_gc_roots[344] = (const void *)hxc_l_tmp_load_result_n499;
          hxc_l_gc_roots[345] = (const void *)NULL;
          int32_t hxc_l_tmp_conditional_result_n216 = 0;
          if (hxc_l_tmp_load_result_n499 == NULL)
          {
            hxc_l_tmp_conditional_result_n216 = 0;
          }
          else
          {
            struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n500 = hxc_l_campaign;
            hxc_l_gc_roots[346] = (const void *)hxc_l_tmp_load_result_n500;
            if (hxc_l_tmp_load_result_n500 == NULL)
            {
              abort();
            }
            struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n501 = (*hxc_l_tmp_load_result_n500).hxc_admittedLevels;
            hxc_l_gc_roots[347] = (const void *)hxc_l_tmp_class_field_load_result_n501;
            int32_t hxc_l_tmp_array_length_result_n502;
            if (hxc_array_ref_length(hxc_l_tmp_class_field_load_result_n501, &hxc_l_tmp_array_length_result_n502) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_tmp_conditional_result_n216 = hxc_l_tmp_array_length_result_n502;
          }
          int32_t hxc_l_tmp_conditional_load_result_n503 = hxc_l_tmp_conditional_result_n216;
          bool hxc_l_tmp_load_result_n504 = hxc_l_menuNextPressed;
          bool hxc_l_tmp_load_result_n505 = hxc_l_menuConfirmPressed;
          bool hxc_l_tmp_load_result_n506 = hxc_l_pausePressed;
          struct hxc_caxecraft_app_CampaignMenuHit hxc_l_tmp_load_result_n507 = hxc_l_campaignChoice;
          bool hxc_l_tmp_load_result_n508 = hxc_l_campaignPointerPressed;
          struct hxc_caxecraft_app_CampaignMenuFrameOutcome hxc_l_tmp_call_result_n511 = hxc_caxecraft_app_CampaignMenuFlow_advanceCampaignMenuFrame((struct hxc_caxecraft_app_CampaignMenuFrameInput){ .hxc_cancelSelection = hxc_l_tmp_load_result_n506, .hxc_confirmSelection = hxc_l_tmp_load_result_n505, .hxc_cycleSelection = hxc_l_tmp_load_result_n504, .hxc_levelCount = hxc_l_tmp_conditional_load_result_n503, .hxc_pointerHit = hxc_l_tmp_load_result_n507, .hxc_pointerPressed = hxc_l_tmp_load_result_n508, .hxc_selectedLevelIndex = hxc_l_tmp_record_field_selectedLevelIndex_n215, .hxc_selectionEnabled = true });
          struct hxc_caxecraft_app_CampaignMenuFrameOutcome hxc_l_campaignFrame = hxc_l_tmp_call_result_n511;
          hxc_l_selectedCampaignLevelIndex = hxc_l_campaignFrame.hxc_selectedLevelIndex;
          if (hxc_l_campaignFrame.hxc_backRequested)
          {
            enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n515 = hxc_caxecraft_app_AppScreen_closeCampaignSelection(hxc_l_screen);
            hxc_l_screen = hxc_l_tmp_call_result_n515;
            hxc_l_accumulator = 0.0;
            hxc_l_resetMotionThisFrame = true;
          }
          else
          {
            struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n516 = hxc_l_campaign;
            hxc_l_gc_roots[348] = (const void *)hxc_l_tmp_load_result_n516;
            hxc_l_gc_roots[349] = (const void *)NULL;
            bool hxc_l_tmp_short_circuit_result_n217 = hxc_l_tmp_load_result_n516 != NULL;
            if (hxc_l_tmp_load_result_n516 != NULL)
            {
              hxc_l_tmp_short_circuit_result_n217 = hxc_l_campaignFrame.hxc_launchRequested;
            }
            if (hxc_l_tmp_short_circuit_result_n217)
            {
              struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n519 = hxc_l_campaign;
              hxc_l_gc_roots[350] = (const void *)hxc_l_tmp_load_result_n519;
              if (hxc_l_tmp_load_result_n519 == NULL)
              {
                abort();
              }
              struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n520 = (*hxc_l_tmp_load_result_n519).hxc_admittedLevels;
              hxc_l_gc_roots[351] = (const void *)hxc_l_tmp_class_field_load_result_n520;
              struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_array_get_result_n522;
              if (hxc_array_ref_get_copy(hxc_l_tmp_class_field_load_result_n520, (size_t)hxc_l_selectedCampaignLevelIndex, &hxc_l_tmp_array_get_result_n522) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_l_gc_roots[352] = (const void *)hxc_l_tmp_array_get_result_n522;
              hxc_l_requestedCampaignLevel = hxc_l_tmp_array_get_result_n522;
              hxc_l_requestedFromCampaignMenu = true;
            }
          }
        }
        bool hxc_l_tmp_call_result_n524 = hxc_caxecraft_app_AppScreen_showsTitle(hxc_l_screen);
        bool hxc_l_tmp_short_circuit_result_n218 = hxc_l_tmp_call_result_n524;
        if (hxc_l_tmp_call_result_n524)
        {
          hxc_l_tmp_short_circuit_result_n218 = hxc_l_focused;
        }
        if (hxc_l_tmp_short_circuit_result_n218)
        {
          enum hxc_caxecraft_app_AppScreen hxc_l_screenBeforeMenu = hxc_l_screen;
          int32_t hxc_l_modeBeforeMenu = hxc_l_selectedMode;
          bool hxc_l_tmp_native_call_result_n529 = IsKeyPressed((int32_t)76);
          if (hxc_l_tmp_native_call_result_n529)
          {
            struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n530 = hxc_l_uiCatalog;
            hxc_l_gc_roots[356] = (const void *)hxc_l_tmp_load_result_n530;
            if (hxc_l_tmp_load_result_n530 == NULL)
            {
              abort();
            }
            int32_t hxc_l_tmp_instance_call_result_n532 = hxc_caxecraft_localization_RuntimeUiCatalog_nextLocale(hxc_l_tmp_load_result_n530, hxc_l_locale);
            hxc_l_locale = hxc_l_tmp_instance_call_result_n532;
          }
          struct Vector2 hxc_l_tmp_native_call_result_n533 = GetMousePosition();
          struct Vector2 hxc_l_menuMouse = hxc_l_tmp_native_call_result_n533;
          struct Vector2 hxc_l_tmp_load_result_n534 = hxc_l_menuMouse;
          struct Vector2 hxc_l_tmp_load_result_n536 = hxc_l_menuMouse;
          int32_t hxc_l_tmp_native_call_result_n538 = GetScreenWidth();
          int32_t hxc_l_tmp_native_call_result_n539 = GetScreenHeight();
          int32_t hxc_l_tmp_call_result_n540 = hxc_caxecraft_app_TitleMenu_selectionAt((double)hxc_l_tmp_load_result_n534.x, (double)hxc_l_tmp_load_result_n536.y, (int32_t)hxc_l_tmp_native_call_result_n538, (int32_t)hxc_l_tmp_native_call_result_n539);
          int32_t hxc_l_hovered = hxc_l_tmp_call_result_n540;
          int32_t hxc_l_tmp_load_result_n541 = hxc_l_hovered;
          bool hxc_l_tmp_short_circuit_result_n224 = hxc_l_tmp_load_result_n541 >= 0;
          if (hxc_l_tmp_load_result_n541 >= 0)
          {
            bool hxc_l_tmp_native_call_result_n542 = IsMouseButtonPressed((int32_t)0);
            hxc_l_tmp_short_circuit_result_n224 = hxc_l_tmp_native_call_result_n542;
          }
          bool hxc_l_pointerPressed = hxc_l_tmp_short_circuit_result_n224;
          enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n544 = hxc_l_screen;
          struct hxc_caxecraft_app_TitleMenuState hxc_l_tmp_call_result_n546 = hxc_caxecraft_app_TitleMenuFlow_titleMenuState(hxc_l_tmp_load_result_n544, hxc_l_selectedMode);
          struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n547 = hxc_l_campaign;
          hxc_l_gc_roots[357] = (const void *)hxc_l_tmp_load_result_n547;
          hxc_l_gc_roots[358] = (const void *)NULL;
          bool hxc_l_tmp_load_result_n548 = hxc_l_menuNextPressed;
          bool hxc_l_tmp_load_result_n549 = hxc_l_menuConfirmPressed;
          int32_t hxc_l_tmp_load_result_n550 = hxc_l_hovered;
          struct hxc_caxecraft_app_TitleMenuState hxc_l_tmp_call_result_n553 = hxc_caxecraft_app_TitleMenuFlow_advanceTitleMenuFrame((struct hxc_caxecraft_app_TitleMenuFrameInput){ .hxc_campaignAvailable = hxc_l_tmp_load_result_n547 != NULL, .hxc_confirmMode = hxc_l_tmp_load_result_n549, .hxc_cycleMode = hxc_l_tmp_load_result_n548, .hxc_pointerChoice = hxc_l_tmp_load_result_n550, .hxc_pointerPressed = hxc_l_pointerPressed, .hxc_state = hxc_l_tmp_call_result_n546 });
          struct hxc_caxecraft_app_TitleMenuState hxc_l_menuState = hxc_l_tmp_call_result_n553;
          hxc_l_screen = hxc_l_menuState.hxc_screen;
          hxc_l_selectedMode = hxc_l_menuState.hxc_mode;
          enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n556 = hxc_l_screen;
          enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n557 = hxc_l_screenBeforeMenu;
          bool hxc_l_tmp_short_circuit_result_n226 = hxc_l_tmp_load_result_n556 != hxc_l_tmp_load_result_n557;
          if (!(hxc_l_tmp_load_result_n556 != hxc_l_tmp_load_result_n557))
          {
            int32_t hxc_l_tmp_load_result_n558 = hxc_l_selectedMode;
            hxc_l_tmp_short_circuit_result_n226 = hxc_l_tmp_load_result_n558 != hxc_l_modeBeforeMenu;
          }
          if (hxc_l_tmp_short_circuit_result_n226)
          {
            hxc_l_accumulator = 0.0;
            hxc_l_resetMotionThisFrame = true;
          }
          enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n561 = hxc_l_screenBeforeMenu;
          bool hxc_l_tmp_short_circuit_result_n227 = hxc_l_tmp_load_result_n561 == hxc_caxecraft_app_AppScreen_Title;
          if (hxc_l_tmp_load_result_n561 == hxc_caxecraft_app_AppScreen_Title)
          {
            bool hxc_l_tmp_call_result_n564 = hxc_caxecraft_app_AppScreen_isPlaying(hxc_l_screen);
            hxc_l_tmp_short_circuit_result_n227 = hxc_l_tmp_call_result_n564;
          }
          if (hxc_l_tmp_short_circuit_result_n227)
          {
            hxc_l_recapturedThisFrame = true;
            DisableCursor();
          }
          else
          {
            bool hxc_l_tmp_call_result_n567 = hxc_caxecraft_app_AppScreen_showsEditor(hxc_l_screen);
            if (hxc_l_tmp_call_result_n567)
            {
              EnableCursor();
            }
          }
        }
        hxc_l_gc_roots[353] = (const void *)hxc_l_requestedCampaignLevel;
        struct hxc_caxecraft_content_CampaignLevel *hxc_l_destination_h03339c8fd1ef = hxc_l_requestedCampaignLevel;
        hxc_l_gc_roots[354] = (const void *)hxc_l_requestedCampaignPortal;
        hxc_l_gc_roots[355] = (const void *)NULL;
        if (hxc_l_requestedCampaignPortal != NULL)
        {
          hxc_l_gc_roots[359] = (const void *)hxc_l_requestedCampaignPortal;
          struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_class_field_load_result_n571 = (*hxc_l_requestedCampaignPortal).hxc_destinationValue;
          hxc_l_gc_roots[360] = (const void *)hxc_l_tmp_class_field_load_result_n571;
          hxc_l_destination_h03339c8fd1ef = hxc_l_tmp_class_field_load_result_n571;
        }
        hxc_l_gc_roots[361] = (const void *)hxc_l_destination_h03339c8fd1ef;
        hxc_l_gc_roots[362] = (const void *)NULL;
        if (hxc_l_destination_h03339c8fd1ef != NULL)
        {
          int32_t hxc_l_tmp_record_field_load_result_n573 = hxc_l_character.hxc_id;
          int32_t hxc_l_tmp_record_field_load_result_n574 = hxc_l_character.hxc_vitals.hxc_health;
          struct hxc_caxecraft_content_LevelPlayerOptions hxc_l_playerOptions = (struct hxc_caxecraft_content_LevelPlayerOptions){ .hxc_aquaticProfile = hxc_l_character.hxc_aquaticProfile, .hxc_entityId = hxc_l_tmp_record_field_load_result_n573, .hxc_initialHealth = hxc_l_tmp_record_field_load_result_n574 };
          struct hxc_caxecraft_content_ContentGenerationSequence *hxc_l_tmp_load_result_n577 = hxc_l_generationSequence;
          hxc_l_gc_roots[363] = (const void *)hxc_l_tmp_load_result_n577;
          if (hxc_l_tmp_load_result_n577 == NULL)
          {
            abort();
          }
          int32_t hxc_l_tmp_instance_call_result_n578 = hxc_caxecraft_content_ContentGenerationSequence_allocate(hxc_l_tmp_load_result_n577);
          int32_t hxc_l_nextGeneration = hxc_l_tmp_instance_call_result_n578;
          hxc_l_gc_roots[364] = (const void *)NULL;
          struct hxc_caxecraft_app_StagedPlayableLevel *hxc_l_stagedDestination = NULL;
          hxc_l_gc_roots[365] = (const void *)hxc_l_requestedCampaignPortal;
          hxc_l_gc_roots[366] = (const void *)NULL;
          if (hxc_l_requestedCampaignPortal != NULL)
          {
            hxc_l_gc_roots[368] = (const void *)hxc_l_requestedCampaignPortal;
            struct hxc_caxecraft_app_StagedPlayableLevel *hxc_l_tmp_class_field_load_result_n581 = (*hxc_l_requestedCampaignPortal).hxc_stagedValue;
            hxc_l_gc_roots[369] = (const void *)hxc_l_tmp_class_field_load_result_n581;
            hxc_l_stagedDestination = hxc_l_tmp_class_field_load_result_n581;
          }
          hxc_l_gc_roots[370] = (const void *)hxc_l_stagedDestination;
          hxc_l_gc_roots[371] = (const void *)NULL;
          if (hxc_l_stagedDestination == NULL)
          {
            struct hxc_caxecraft_content_ContentPackageStore *hxc_l_tmp_load_result_n583 = hxc_l_contentStore;
            hxc_l_gc_roots[372] = (const void *)hxc_l_tmp_load_result_n583;
            struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n584 = hxc_l_destination_h03339c8fd1ef;
            hxc_l_gc_roots[373] = (const void *)hxc_l_tmp_load_result_n584;
            int32_t hxc_l_tmp_load_result_n585 = hxc_l_nextGeneration;
            struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n586 = hxc_l_contentRegistry;
            hxc_l_gc_roots[374] = (const void *)hxc_l_tmp_load_result_n586;
            if (hxc_l_tmp_load_result_n586 == NULL)
            {
              abort();
            }
            struct hxc_compiler_interface_dispatch_caxecraft_scenario_ScenarioContentRegistry_value hxc_l_tmp_interface_value_n587 = (struct hxc_compiler_interface_dispatch_caxecraft_scenario_ScenarioContentRegistry_value){ .object = hxc_l_tmp_load_result_n586, .table = &hxc_itable_compiler_interface_dispatch_caxecraft_content_RuntimeContentRegistry_itable_layout_caxecraf_hb3f384641e1a61bf };
            struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n588 = hxc_l_contentRegistry;
            hxc_l_gc_roots[375] = (const void *)hxc_l_tmp_load_result_n588;
            if (hxc_l_tmp_load_result_n588 == NULL)
            {
              abort();
            }
            struct hxc_compiler_interface_dispatch_caxecraft_content_LevelContentResolver_value hxc_l_tmp_interface_value_n589 = (struct hxc_compiler_interface_dispatch_caxecraft_content_LevelContentResolver_value){ .object = hxc_l_tmp_load_result_n588, .table = &hxc_itable_compiler_interface_dispatch_caxecraft_content_RuntimeContentRegistry_itable_layout_caxecraf_h82ca4f24ca7a7b5a };
            struct hxc_caxecraft_content_CampaignLevelLoadResult hxc_l_tmp_call_result_n591 = hxc_caxecraft_content_CampaignRuntime_loadCampaignLevel(hxc_l_tmp_load_result_n583, hxc_l_tmp_load_result_n584, hxc_l_tmp_load_result_n585, hxc_l_tmp_interface_value_n587, hxc_l_tmp_interface_value_n589, hxc_l_playerOptions);
            hxc_l_gc_roots[376] = hxc_l_tmp_call_result_n591.hxc_tag == hxc_caxecraft_content_CampaignLevelLoadResult_CampaignLevelReady ? (const void *)hxc_l_tmp_call_result_n591.hxc_payload.hxc_CampaignLevelReady.hxc_candidate : NULL;
            hxc_l_g_haf7b7ab9367d = hxc_l_tmp_call_result_n591;
            hxc_l_gc_roots[377] = hxc_l_g_haf7b7ab9367d.hxc_tag == hxc_caxecraft_content_CampaignLevelLoadResult_CampaignLevelReady ? (const void *)hxc_l_g_haf7b7ab9367d.hxc_payload.hxc_CampaignLevelReady.hxc_candidate : NULL;
            switch (hxc_l_g_haf7b7ab9367d.hxc_tag) {
              case hxc_caxecraft_content_CampaignLevelLoadResult_CampaignLevelReady:
                {
                  hxc_l_gc_roots[381] = hxc_l_g_haf7b7ab9367d.hxc_tag == hxc_caxecraft_content_CampaignLevelLoadResult_CampaignLevelReady ? (const void *)hxc_l_g_haf7b7ab9367d.hxc_payload.hxc_CampaignLevelReady.hxc_candidate : NULL;
                  if (hxc_l_g_haf7b7ab9367d.hxc_tag != hxc_caxecraft_content_CampaignLevelLoadResult_CampaignLevelReady)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_RuntimeLevelCandidate *hxc_l_tmp_enum_payload_project_n594 = hxc_l_g_haf7b7ab9367d.hxc_payload.hxc_CampaignLevelReady.hxc_candidate;
                  hxc_l_gc_roots[382] = (const void *)hxc_l_tmp_enum_payload_project_n594;
                  struct hxc_caxecraft_content_RuntimeLevelCandidate *hxc_l_candidate_h0109455edd2a = hxc_l_tmp_enum_payload_project_n594;
                  hxc_l_gc_roots[383] = (const void *)hxc_l_candidate_h0109455edd2a;
                  struct hxc_caxecraft_app_PlayableLevelStageResult hxc_l_tmp_call_result_n596 = hxc_caxecraft_app_ActivePlayableLevel_stage(hxc_l_candidate_h0109455edd2a);
                  hxc_l_gc_roots[384] = hxc_l_tmp_call_result_n596.hxc_tag == hxc_caxecraft_app_PlayableLevelStageResult_PlayableLevelStaged ? (const void *)hxc_l_tmp_call_result_n596.hxc_payload.hxc_PlayableLevelStaged.hxc_stage : NULL;
                  struct hxc_caxecraft_app_PlayableLevelStageResult hxc_l_g_h498cd7aec431 = hxc_l_tmp_call_result_n596;
                  hxc_l_gc_roots[385] = hxc_l_g_h498cd7aec431.hxc_tag == hxc_caxecraft_app_PlayableLevelStageResult_PlayableLevelStaged ? (const void *)hxc_l_g_h498cd7aec431.hxc_payload.hxc_PlayableLevelStaged.hxc_stage : NULL;
                  switch (hxc_l_g_h498cd7aec431.hxc_tag) {
                    case hxc_caxecraft_app_PlayableLevelStageResult_PlayableLevelStaged:
                      {
                        hxc_l_gc_roots[387] = hxc_l_g_h498cd7aec431.hxc_tag == hxc_caxecraft_app_PlayableLevelStageResult_PlayableLevelStaged ? (const void *)hxc_l_g_h498cd7aec431.hxc_payload.hxc_PlayableLevelStaged.hxc_stage : NULL;
                        if (hxc_l_g_h498cd7aec431.hxc_tag != hxc_caxecraft_app_PlayableLevelStageResult_PlayableLevelStaged)
                        {
                          abort();
                        }
                        struct hxc_caxecraft_app_StagedPlayableLevel *hxc_l_tmp_enum_payload_project_n599 = hxc_l_g_h498cd7aec431.hxc_payload.hxc_PlayableLevelStaged.hxc_stage;
                        hxc_l_gc_roots[388] = (const void *)hxc_l_tmp_enum_payload_project_n599;
                        struct hxc_caxecraft_app_StagedPlayableLevel *hxc_l_staged = hxc_l_tmp_enum_payload_project_n599;
                        hxc_l_gc_roots[389] = (const void *)hxc_l_staged;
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
                  hxc_l_gc_roots[386] = hxc_l_g_haf7b7ab9367d.hxc_tag == hxc_caxecraft_content_CampaignLevelLoadResult_CampaignLevelReady ? (const void *)hxc_l_g_haf7b7ab9367d.hxc_payload.hxc_CampaignLevelReady.hxc_candidate : NULL;
                  if (hxc_l_g_haf7b7ab9367d.hxc_tag != hxc_caxecraft_content_CampaignLevelLoadResult_CampaignLevelRejected)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_CampaignLevelLoadError hxc_l_tmp_enum_payload_project_n602 = hxc_l_g_haf7b7ab9367d.hxc_payload.hxc_CampaignLevelRejected.hxc_error;
                  hxc_l_error_hda62fe69ce27 = hxc_l_tmp_enum_payload_project_n602;
                  if (hxc_enum_40863044_retain(&hxc_l_error_hda62fe69ce27) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_call_result_n604 = hxc_caxecraft_app_CaxecraftApp_campaignLevelLoadFailure(hxc_l_error_hda62fe69ce27);
                  hxc_l_tmp_string_concat_right_owner_n237 = hxc_l_tmp_call_result_n604;
                  hxc_string hxc_l_tmp_string_concat_result_n606 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                  if (hxc_string_concat_ref((hxc_string){ (const uint8_t *)"caxecraft: campaign level rejected: ", 36, true, NULL }, hxc_l_tmp_string_concat_right_owner_n237, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n606) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_l_tmp_sys_println_string_argument_owner_n238 = hxc_l_tmp_string_concat_result_n606;
                  if (hxc_io_println(hxc_l_tmp_sys_println_string_argument_owner_n238) != HXC_STATUS_OK)
                  {
                    if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n238) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n237) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_enum_40863044_destroy(&hxc_l_error_hda62fe69ce27);
                    hxc_enum_5543d34a_destroy(&hxc_l_g_haf7b7ab9367d);
                    if (hxc_array_ref_release(hxc_l_berryDrops) != HXC_STATUS_OK)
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
                    hxc_optional_f3c6a518_destroy(&hxc_l_activeEditorTestPlay);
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
                  if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n238) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n237) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_enum_40863044_destroy(&hxc_l_error_hda62fe69ce27);
                  break;
                }
              default:
                {
                  abort();
                }
            }
            hxc_enum_5543d34a_destroy(&hxc_l_g_haf7b7ab9367d);
          }
          hxc_l_gc_roots[378] = (const void *)hxc_l_stagedDestination;
          struct hxc_caxecraft_app_StagedPlayableLevel *hxc_l_readyDestination = hxc_l_stagedDestination;
          bool hxc_l_destinationPublished = false;
          hxc_l_gc_roots[379] = (const void *)hxc_l_readyDestination;
          hxc_l_gc_roots[380] = (const void *)NULL;
          if (hxc_l_readyDestination != NULL)
          {
            struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_load_result_n610 = hxc_l_activeLevel;
            hxc_l_gc_roots[390] = (const void *)hxc_l_tmp_load_result_n610;
            if (hxc_l_tmp_load_result_n610 == NULL)
            {
              abort();
            }
            hxc_l_gc_roots[391] = (const void *)hxc_l_readyDestination;
            struct hxc_caxecraft_app_PlayableLevelPublicationResult hxc_l_tmp_instance_call_result_n612 = hxc_caxecraft_app_ActivePlayableLevel_publishStaged(hxc_l_tmp_load_result_n610, hxc_l_readyDestination);
            struct hxc_caxecraft_app_PlayableLevelPublicationResult hxc_l_g_h54db12afbc80 = hxc_l_tmp_instance_call_result_n612;
            switch (hxc_l_g_h54db12afbc80.hxc_tag) {
              case hxc_caxecraft_app_PlayableLevelPublicationResult_PlayableLevelPublished:
                {
                  if (hxc_l_g_h54db12afbc80.hxc_tag != hxc_caxecraft_app_PlayableLevelPublicationResult_PlayableLevelPublished)
                  {
                    abort();
                  }
                  int32_t hxc_l_tmp_enum_payload_project_n615 = hxc_l_g_h54db12afbc80.hxc_payload.hxc_PlayableLevelPublished.hxc_active;
                  int32_t hxc_l_selected = hxc_l_tmp_enum_payload_project_n615;
                  hxc_l_destinationPublished = true;
                  hxc_l_gc_roots[394] = (const void *)hxc_l_destination_h03339c8fd1ef;
                  hxc_l_campaignLevel = hxc_l_destination_h03339c8fd1ef;
                  struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n617 = hxc_l_destination_h03339c8fd1ef;
                  hxc_l_gc_roots[395] = (const void *)hxc_l_tmp_load_result_n617;
                  if (hxc_l_tmp_load_result_n617 == NULL)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_class_field_load_result_n618 = (*hxc_l_tmp_load_result_n617).hxc_id;
                  hxc_string hxc_l_tmp_string_assignment_replacement_owner_n243 = hxc_l_tmp_class_field_load_result_n618;
                  if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n243) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n619 = hxc_l_tmp_string_assignment_replacement_owner_n243;
                  if (hxc_string_release(&hxc_l_levelLabel) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                  hxc_l_levelLabel = hxc_l_tmp_string_assignment_replacement_owned_load_result_n619;
                  hxc_l_gc_roots[396] = (const void *)hxc_l_campaign;
                  struct hxc_caxecraft_content_CampaignManifest *hxc_l_selectedCampaign_ha8d16d703489 = hxc_l_campaign;
                  hxc_l_gc_roots[397] = (const void *)hxc_l_selectedCampaign_ha8d16d703489;
                  hxc_l_gc_roots[398] = (const void *)NULL;
                  if (hxc_l_selectedCampaign_ha8d16d703489 != NULL)
                  {
                    int32_t hxc_l_g_h7aac6e0fe453 = 0;
                    struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n622 = hxc_l_selectedCampaign_ha8d16d703489;
                    hxc_l_gc_roots[399] = (const void *)hxc_l_tmp_load_result_n622;
                    if (hxc_l_tmp_load_result_n622 == NULL)
                    {
                      abort();
                    }
                    struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n623 = (*hxc_l_tmp_load_result_n622).hxc_admittedLevels;
                    hxc_l_gc_roots[400] = (const void *)hxc_l_tmp_class_field_load_result_n623;
                    int32_t hxc_l_tmp_array_length_result_n624;
                    if (hxc_array_ref_length(hxc_l_tmp_class_field_load_result_n623, &hxc_l_tmp_array_length_result_n624) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    int32_t hxc_l_g1_h64264dd038a1 = hxc_l_tmp_array_length_result_n624;
                    while (1)
                    {
                      int32_t hxc_l_tmp_load_result_n625 = hxc_l_g_h7aac6e0fe453;
                      if (!(hxc_l_tmp_load_result_n625 < hxc_l_g1_h64264dd038a1))
                      {
                        break;
                      }
                      int32_t hxc_l_tmp_increment_load_result_n627 = hxc_l_g_h7aac6e0fe453;
                      hxc_l_g_h7aac6e0fe453 = hxc_i32_add_wrapping(hxc_l_tmp_increment_load_result_n627, 1);
                      int32_t hxc_l_index_h062ce8e5ff42 = hxc_l_tmp_increment_load_result_n627;
                      struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n628 = hxc_l_selectedCampaign_ha8d16d703489;
                      hxc_l_gc_roots[408] = (const void *)hxc_l_tmp_load_result_n628;
                      if (hxc_l_tmp_load_result_n628 == NULL)
                      {
                        abort();
                      }
                      struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n629 = (*hxc_l_tmp_load_result_n628).hxc_admittedLevels;
                      hxc_l_gc_roots[409] = (const void *)hxc_l_tmp_class_field_load_result_n629;
                      struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_array_get_result_n631;
                      if (hxc_array_ref_get_copy(hxc_l_tmp_class_field_load_result_n629, (size_t)hxc_l_index_h062ce8e5ff42, &hxc_l_tmp_array_get_result_n631) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_l_gc_roots[410] = (const void *)hxc_l_tmp_array_get_result_n631;
                      if (hxc_l_tmp_array_get_result_n631 == NULL)
                      {
                        abort();
                      }
                      hxc_string hxc_l_tmp_class_field_load_result_n632 = (*hxc_l_tmp_array_get_result_n631).hxc_id;
                      struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n633 = hxc_l_destination_h03339c8fd1ef;
                      hxc_l_gc_roots[411] = (const void *)hxc_l_tmp_load_result_n633;
                      if (hxc_l_tmp_load_result_n633 == NULL)
                      {
                        abort();
                      }
                      hxc_string hxc_l_tmp_class_field_load_result_n634 = (*hxc_l_tmp_load_result_n633).hxc_id;
                      bool hxc_l_tmp_string_equality_result_n248 = hxc_l_tmp_class_field_load_result_n632.data == NULL || hxc_l_tmp_class_field_load_result_n634.data == NULL ? hxc_l_tmp_class_field_load_result_n632.data == hxc_l_tmp_class_field_load_result_n634.data : hxc_l_tmp_class_field_load_result_n632.byte_length == hxc_l_tmp_class_field_load_result_n634.byte_length && (hxc_l_tmp_class_field_load_result_n632.byte_length == 0 || memcmp(hxc_l_tmp_class_field_load_result_n632.data, hxc_l_tmp_class_field_load_result_n634.data, hxc_l_tmp_class_field_load_result_n632.byte_length) == 0);
                      if (hxc_l_tmp_string_equality_result_n248)
                      {
                        hxc_l_selectedCampaignLevelIndex = hxc_l_index_h062ce8e5ff42;
                      }
                    }
                  }
                  struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_load_result_n638 = hxc_l_activeLevel;
                  hxc_l_gc_roots[401] = (const void *)hxc_l_tmp_load_result_n638;
                  if (hxc_l_tmp_load_result_n638 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_class_field_load_result_n639 = (*hxc_l_tmp_load_result_n638).hxc_activeView;
                  hxc_l_gc_roots[402] = (const void *)hxc_l_tmp_class_field_load_result_n639;
                  hxc_l_levelView_h37960af8bef4 = hxc_l_tmp_class_field_load_result_n639;
                  struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_load_result_n640 = hxc_l_activeLevel;
                  hxc_l_gc_roots[403] = (const void *)hxc_l_tmp_load_result_n640;
                  if (hxc_l_tmp_load_result_n640 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_ActiveContent *hxc_l_tmp_class_field_load_result_n641 = (*hxc_l_tmp_load_result_n640).hxc_content;
                  hxc_l_gc_roots[404] = (const void *)hxc_l_tmp_class_field_load_result_n641;
                  if (hxc_l_tmp_class_field_load_result_n641 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_LoadedContentGeneration *hxc_l_tmp_class_field_load_result_n642 = (*hxc_l_tmp_class_field_load_result_n641).hxc_active;
                  hxc_l_gc_roots[405] = (const void *)hxc_l_tmp_class_field_load_result_n642;
                  if (hxc_l_tmp_class_field_load_result_n642 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_class_field_load_result_n643 = (*hxc_l_tmp_class_field_load_result_n642).hxc_ownedSession;
                  hxc_l_gc_roots[406] = (const void *)hxc_l_tmp_class_field_load_result_n643;
                  hxc_l_session = hxc_l_tmp_class_field_load_result_n643;
                  struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n644 = hxc_l_session;
                  hxc_l_gc_roots[407] = (const void *)hxc_l_tmp_load_result_n644;
                  if (hxc_l_tmp_load_result_n644 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_domain_GameView hxc_l_tmp_instance_call_result_n645 = hxc_caxecraft_domain_GameSession_view(hxc_l_tmp_load_result_n644);
                  hxc_l_initialView = hxc_l_tmp_instance_call_result_n645;
                  if (!hxc_l_initialView.hxc_valid)
                  {
                    hxc_l_quit = true;
                  }
                  else
                  {
                    hxc_l_character = hxc_l_initialView.hxc_localPlayer;
                    hxc_l_conversation = (struct hxc_optional_caxecraft_app_ConversationState){ .hxc_has_value = false };
                    hxc_string hxc_l_tmp_string_assignment_replacement_owner_n249 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                    if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n249) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n648 = hxc_l_tmp_string_assignment_replacement_owner_n249;
                    if (hxc_string_release(&hxc_l_activeDialogue) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_l_activeDialogue = hxc_l_tmp_string_assignment_replacement_owned_load_result_n648;
                    hxc_string hxc_l_tmp_string_assignment_replacement_owner_n250 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                    if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n250) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n649 = hxc_l_tmp_string_assignment_replacement_owner_n250;
                    if (hxc_string_release(&hxc_l_latestJournalId) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_l_latestJournalId = hxc_l_tmp_string_assignment_replacement_owned_load_result_n649;
                    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n650 = hxc_l_levelView_h37960af8bef4;
                    hxc_l_gc_roots[412] = (const void *)hxc_l_tmp_load_result_n650;
                    if (hxc_l_tmp_load_result_n650 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n651 = (*hxc_l_tmp_load_result_n650).hxc_levelPresentation;
                    hxc_l_gc_roots[413] = (const void *)hxc_l_tmp_class_field_load_result_n651;
                    if (hxc_l_tmp_class_field_load_result_n651 == NULL)
                    {
                      abort();
                    }
                    hxc_string hxc_l_tmp_class_field_load_result_n652 = (*hxc_l_tmp_class_field_load_result_n651).hxc_startingObjective;
                    hxc_string hxc_l_tmp_string_assignment_replacement_owner_n251 = hxc_l_tmp_class_field_load_result_n652;
                    if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n251) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n653 = hxc_l_tmp_string_assignment_replacement_owner_n251;
                    if (hxc_string_release(&hxc_l_currentObjectiveId) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_l_currentObjectiveId = hxc_l_tmp_string_assignment_replacement_owned_load_result_n653;
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n654 = hxc_l_session;
                    hxc_l_gc_roots[414] = (const void *)hxc_l_tmp_load_result_n654;
                    hxc_l_gc_roots[415] = (const void *)hxc_l_levelView_h37960af8bef4;
                    struct hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget hxc_l_tmp_call_result_n656 = hxc_caxecraft_app_CaxecraftApp_nearestAvailableInteraction(hxc_l_tmp_load_result_n654, hxc_l_levelView_h37960af8bef4);
                    hxc_l_tmp_static_call_argument_0_owner_n252 = hxc_l_tmp_call_result_n656;
                    enum hxc_caxecraft_app_InteractionPrompt hxc_l_tmp_call_result_n658 = hxc_caxecraft_app_CaxecraftApp_promptForAvailableInteraction(hxc_l_tmp_static_call_argument_0_owner_n252);
                    hxc_l_availableInteractionPrompt = hxc_l_tmp_call_result_n658;
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n659 = hxc_l_session;
                    hxc_l_gc_roots[416] = (const void *)hxc_l_tmp_load_result_n659;
                    if (hxc_l_tmp_load_result_n659 == NULL)
                    {
                      abort();
                    }
                    struct hxc_array_ref *hxc_l_tmp_instance_call_result_n660 = hxc_caxecraft_domain_GameSession_actorControllerStateSnapshots(hxc_l_tmp_load_result_n659);
                    hxc_l_phases = hxc_l_tmp_instance_call_result_n660;
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n661 = hxc_l_session;
                    hxc_l_gc_roots[417] = (const void *)hxc_l_tmp_load_result_n661;
                    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n662 = hxc_l_levelView_h37960af8bef4;
                    hxc_l_gc_roots[418] = (const void *)hxc_l_tmp_load_result_n662;
                    struct hxc_array_ref *hxc_l_tmp_call_result_n664 = hxc_caxecraft_app_EnemyRoster_observeEnemies(hxc_l_tmp_load_result_n661, hxc_l_tmp_load_result_n662, hxc_l_phases);
                    hxc_l_publishedEnemies = hxc_l_tmp_call_result_n664;
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n665 = hxc_l_session;
                    hxc_l_gc_roots[419] = (const void *)hxc_l_tmp_load_result_n665;
                    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n666 = hxc_l_levelView_h37960af8bef4;
                    hxc_l_gc_roots[420] = (const void *)hxc_l_tmp_load_result_n666;
                    bool hxc_l_tmp_call_result_n668 = hxc_caxecraft_app_CaxecraftApp_dialogueActorsAreValid(hxc_l_tmp_load_result_n665, hxc_l_tmp_load_result_n666, hxc_l_phases);
                    bool hxc_l_tmp_short_circuit_result_n255 = !hxc_l_tmp_call_result_n668;
                    if (!!hxc_l_tmp_call_result_n668)
                    {
                      bool hxc_l_tmp_array_reference_equality_result_n256 = hxc_l_publishedEnemies == NULL;
                      hxc_l_tmp_short_circuit_result_n255 = hxc_l_tmp_array_reference_equality_result_n256;
                    }
                    if (hxc_l_tmp_short_circuit_result_n255)
                    {
                      hxc_l_quit = true;
                    }
                    bool hxc_l_tmp_array_reference_equality_result_n257 = hxc_l_publishedEnemies == NULL;
                    bool hxc_l_tmp_array_reference_equality_result_result_n673 = hxc_l_tmp_array_reference_equality_result_n257;
                    struct hxc_array_ref *hxc_l_tmp_conditional_managed_result_n258 = { 0 };
                    if (hxc_l_tmp_array_reference_equality_result_result_n673)
                    {
                      struct hxc_array_ref *hxc_l_tmp_array_create_result_n674 = NULL;
                      if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(struct hxc_caxecraft_app_EnemyObservation), _Alignof(struct hxc_caxecraft_app_EnemyObservation), NULL, hxc_array_d2712f07_element_copy, hxc_array_d2712f07_element_assign, hxc_array_d2712f07_element_destroy }, &hxc_l_tmp_array_create_result_n674) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      (void)hxc_l_tmp_array_create_result_n674;
                      hxc_l_tmp_conditional_managed_result_n258 = hxc_l_tmp_array_create_result_n674;
                    }
                    else
                    {
                      (void)hxc_l_publishedEnemies;
                      hxc_l_tmp_conditional_managed_result_n258 = hxc_l_publishedEnemies;
                      if (hxc_array_ref_retain(hxc_l_tmp_conditional_managed_result_n258) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                    }
                    struct hxc_array_ref *hxc_l_tmp_conditional_managed_move_result_n676 = hxc_l_tmp_conditional_managed_result_n258;
                    if (hxc_array_ref_release(hxc_l_enemies) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_l_enemies = hxc_l_tmp_conditional_managed_move_result_n676;
                    hxc_l_swordCombat = (struct hxc_caxecraft_gameplay_SwordCombatState){ .hxc_cooldownTicks = 0 };
                    struct hxc_array_ref *hxc_l_tmp_array_create_result_n678 = NULL;
                    if (hxc_array_ref_create_trivial(hxc_default_allocator(), sizeof(struct hxc_caxecraft_gameplay_BerryDropState), _Alignof(struct hxc_caxecraft_gameplay_BerryDropState), &hxc_l_tmp_array_create_result_n678) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    if (hxc_array_ref_release(hxc_l_berryDrops) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_l_berryDrops = hxc_l_tmp_array_create_result_n678;
                    hxc_l_cameraWaterBlend = 0.0;
                    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n679 = hxc_l_levelView_h37960af8bef4;
                    hxc_l_gc_roots[421] = (const void *)hxc_l_tmp_load_result_n679;
                    if (hxc_l_tmp_load_result_n679 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_scenario_ScenarioTransform hxc_l_tmp_class_field_load_result_n680 = (*hxc_l_tmp_load_result_n679).hxc_playerSpawn;
                    struct hxc_caxecraft_app_RenderPosition hxc_l_tmp_call_result_n681 = hxc_caxecraft_app_SpawnCameraHeading_headingForSpawn(hxc_l_tmp_class_field_load_result_n680);
                    struct hxc_caxecraft_app_RenderPosition hxc_l_publishedHeading = hxc_l_tmp_call_result_n681;
                    hxc_l_lookX = hxc_l_publishedHeading.hxc_x;
                    hxc_l_lookY = hxc_l_publishedHeading.hxc_y;
                    hxc_l_lookZ = hxc_l_publishedHeading.hxc_z;
                    hxc_l_accumulator = 0.0;
                    struct hxc_caxecraft_app_MotionHistory hxc_l_tmp_call_result_n686 = hxc_caxecraft_app_MotionInterpolation_start(hxc_l_character.hxc_body);
                    hxc_l_motionHistory = hxc_l_tmp_call_result_n686;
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
                    struct hxc_caxecraft_app_TerrainRenderer *hxc_l_tmp_owned_class_field_address_n687 = &(*hxc_l_self).hxc_terrainRenderer;
                    struct hxc_caxecraft_app_TerrainChunkCache *hxc_l_tmp_owned_class_field_address_n688 = &(*hxc_l_tmp_owned_class_field_address_n687).hxc_cache;
                    if (hxc_l_tmp_owned_class_field_address_n688 == NULL)
                    {
                      abort();
                    }
                    hxc_caxecraft_app_TerrainChunkCache_invalidateAll(hxc_l_tmp_owned_class_field_address_n688);
                    hxc_l_gc_roots[422] = (const void *)NULL;
                    hxc_l_preparedPortal = NULL;
                    if (hxc_l_self == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_app_TerrainRenderer *hxc_l_tmp_owned_class_field_address_n689 = &(*hxc_l_self).hxc_portalTerrainRenderer;
                    struct hxc_caxecraft_app_TerrainChunkCache *hxc_l_tmp_owned_class_field_address_n690 = &(*hxc_l_tmp_owned_class_field_address_n689).hxc_cache;
                    if (hxc_l_tmp_owned_class_field_address_n690 == NULL)
                    {
                      abort();
                    }
                    hxc_caxecraft_app_TerrainChunkCache_invalidateAll(hxc_l_tmp_owned_class_field_address_n690);
                    hxc_l_gc_roots[423] = (const void *)hxc_l_campaign;
                    struct hxc_caxecraft_content_CampaignManifest *hxc_l_nextCampaign = hxc_l_campaign;
                    hxc_l_gc_roots[424] = (const void *)hxc_l_campaignLevel;
                    struct hxc_caxecraft_content_CampaignLevel *hxc_l_nextCampaignLevel = hxc_l_campaignLevel;
                    struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n693 = hxc_l_nextCampaign;
                    hxc_l_gc_roots[425] = (const void *)hxc_l_tmp_load_result_n693;
                    hxc_l_gc_roots[426] = (const void *)NULL;
                    bool hxc_l_tmp_short_circuit_result_n262 = hxc_l_tmp_load_result_n693 != NULL;
                    if (hxc_l_tmp_load_result_n693 != NULL)
                    {
                      hxc_l_gc_roots[427] = (const void *)hxc_l_nextCampaignLevel;
                      hxc_l_gc_roots[428] = (const void *)NULL;
                      hxc_l_tmp_short_circuit_result_n262 = hxc_l_nextCampaignLevel != NULL;
                    }
                    if (hxc_l_tmp_short_circuit_result_n262)
                    {
                      int32_t hxc_l_tmp_record_field_load_result_n696 = hxc_l_character.hxc_id;
                      int32_t hxc_l_tmp_record_field_load_result_n697 = hxc_l_character.hxc_vitals.hxc_health;
                      struct hxc_caxecraft_content_LevelPlayerOptions hxc_l_nextPortalPlayer = (struct hxc_caxecraft_content_LevelPlayerOptions){ .hxc_aquaticProfile = hxc_l_character.hxc_aquaticProfile, .hxc_entityId = hxc_l_tmp_record_field_load_result_n696, .hxc_initialHealth = hxc_l_tmp_record_field_load_result_n697 };
                      struct hxc_caxecraft_content_ContentPackageStore *hxc_l_tmp_load_result_n700 = hxc_l_contentStore;
                      hxc_l_gc_roots[429] = (const void *)hxc_l_tmp_load_result_n700;
                      struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n701 = hxc_l_nextCampaign;
                      hxc_l_gc_roots[430] = (const void *)hxc_l_tmp_load_result_n701;
                      struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n702 = hxc_l_nextCampaignLevel;
                      hxc_l_gc_roots[431] = (const void *)hxc_l_tmp_load_result_n702;
                      struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n703 = hxc_l_levelView_h37960af8bef4;
                      hxc_l_gc_roots[432] = (const void *)hxc_l_tmp_load_result_n703;
                      struct hxc_caxecraft_content_ContentGenerationSequence *hxc_l_tmp_load_result_n704 = hxc_l_generationSequence;
                      hxc_l_gc_roots[433] = (const void *)hxc_l_tmp_load_result_n704;
                      if (hxc_l_tmp_load_result_n704 == NULL)
                      {
                        abort();
                      }
                      int32_t hxc_l_tmp_instance_call_result_n705 = hxc_caxecraft_content_ContentGenerationSequence_allocate(hxc_l_tmp_load_result_n704);
                      struct hxc_caxecraft_content_LevelPlayerOptions hxc_l_tmp_load_result_n706 = hxc_l_nextPortalPlayer;
                      hxc_l_gc_roots[434] = (const void *)(struct hxc_caxecraft_app_CampaignPortalPreloadRequest){ .hxc_campaign = hxc_l_tmp_load_result_n701, .hxc_nextGeneration = hxc_l_tmp_instance_call_result_n705, .hxc_playerOptions = hxc_l_tmp_load_result_n706, .hxc_sourceLevel = hxc_l_tmp_load_result_n702, .hxc_sourceView = hxc_l_tmp_load_result_n703, .hxc_store = hxc_l_tmp_load_result_n700 }.hxc_campaign;
                      hxc_l_gc_roots[435] = (const void *)(struct hxc_caxecraft_app_CampaignPortalPreloadRequest){ .hxc_campaign = hxc_l_tmp_load_result_n701, .hxc_nextGeneration = hxc_l_tmp_instance_call_result_n705, .hxc_playerOptions = hxc_l_tmp_load_result_n706, .hxc_sourceLevel = hxc_l_tmp_load_result_n702, .hxc_sourceView = hxc_l_tmp_load_result_n703, .hxc_store = hxc_l_tmp_load_result_n700 }.hxc_sourceLevel;
                      hxc_l_gc_roots[436] = (const void *)(struct hxc_caxecraft_app_CampaignPortalPreloadRequest){ .hxc_campaign = hxc_l_tmp_load_result_n701, .hxc_nextGeneration = hxc_l_tmp_instance_call_result_n705, .hxc_playerOptions = hxc_l_tmp_load_result_n706, .hxc_sourceLevel = hxc_l_tmp_load_result_n702, .hxc_sourceView = hxc_l_tmp_load_result_n703, .hxc_store = hxc_l_tmp_load_result_n700 }.hxc_sourceView;
                      hxc_l_gc_roots[437] = (const void *)(struct hxc_caxecraft_app_CampaignPortalPreloadRequest){ .hxc_campaign = hxc_l_tmp_load_result_n701, .hxc_nextGeneration = hxc_l_tmp_instance_call_result_n705, .hxc_playerOptions = hxc_l_tmp_load_result_n706, .hxc_sourceLevel = hxc_l_tmp_load_result_n702, .hxc_sourceView = hxc_l_tmp_load_result_n703, .hxc_store = hxc_l_tmp_load_result_n700 }.hxc_store;
                      struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n708 = hxc_l_contentRegistry;
                      hxc_l_gc_roots[438] = (const void *)hxc_l_tmp_load_result_n708;
                      if (hxc_l_tmp_load_result_n708 == NULL)
                      {
                        abort();
                      }
                      struct hxc_compiler_interface_dispatch_caxecraft_scenario_ScenarioContentRegistry_value hxc_l_tmp_interface_value_n709 = (struct hxc_compiler_interface_dispatch_caxecraft_scenario_ScenarioContentRegistry_value){ .object = hxc_l_tmp_load_result_n708, .table = &hxc_itable_compiler_interface_dispatch_caxecraft_content_RuntimeContentRegistry_itable_layout_caxecraf_hb3f384641e1a61bf };
                      struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n710 = hxc_l_contentRegistry;
                      hxc_l_gc_roots[439] = (const void *)hxc_l_tmp_load_result_n710;
                      if (hxc_l_tmp_load_result_n710 == NULL)
                      {
                        abort();
                      }
                      struct hxc_compiler_interface_dispatch_caxecraft_content_LevelContentResolver_value hxc_l_tmp_interface_value_n711 = (struct hxc_compiler_interface_dispatch_caxecraft_content_LevelContentResolver_value){ .object = hxc_l_tmp_load_result_n710, .table = &hxc_itable_compiler_interface_dispatch_caxecraft_content_RuntimeContentRegistry_itable_layout_caxecraf_h82ca4f24ca7a7b5a };
                      struct hxc_caxecraft_app_CampaignPortalPreloadResult hxc_l_tmp_call_result_n712 = hxc_caxecraft_app_CampaignPortal_preloadCampaignPortal((struct hxc_caxecraft_app_CampaignPortalPreloadRequest){ .hxc_campaign = hxc_l_tmp_load_result_n701, .hxc_nextGeneration = hxc_l_tmp_instance_call_result_n705, .hxc_playerOptions = hxc_l_tmp_load_result_n706, .hxc_sourceLevel = hxc_l_tmp_load_result_n702, .hxc_sourceView = hxc_l_tmp_load_result_n703, .hxc_store = hxc_l_tmp_load_result_n700 }, hxc_l_tmp_interface_value_n709, hxc_l_tmp_interface_value_n711);
                      hxc_l_gc_roots[440] = hxc_l_tmp_call_result_n712.hxc_tag == hxc_caxecraft_app_CampaignPortalPreloadResult_CampaignPortalReady ? (const void *)hxc_l_tmp_call_result_n712.hxc_payload.hxc_CampaignPortalReady.hxc_portal : NULL;
                      hxc_l_g_h06b19d6207c5 = hxc_l_tmp_call_result_n712;
                      hxc_l_gc_roots[441] = hxc_l_g_h06b19d6207c5.hxc_tag == hxc_caxecraft_app_CampaignPortalPreloadResult_CampaignPortalReady ? (const void *)hxc_l_g_h06b19d6207c5.hxc_payload.hxc_CampaignPortalReady.hxc_portal : NULL;
                      switch (hxc_l_g_h06b19d6207c5.hxc_tag) {
                        case hxc_caxecraft_app_CampaignPortalPreloadResult_CampaignPortalNotDeclared:
                          {
                            break;
                          }
                        case hxc_caxecraft_app_CampaignPortalPreloadResult_CampaignPortalReady:
                          {
                            hxc_l_gc_roots[442] = hxc_l_g_h06b19d6207c5.hxc_tag == hxc_caxecraft_app_CampaignPortalPreloadResult_CampaignPortalReady ? (const void *)hxc_l_g_h06b19d6207c5.hxc_payload.hxc_CampaignPortalReady.hxc_portal : NULL;
                            if (hxc_l_g_h06b19d6207c5.hxc_tag != hxc_caxecraft_app_CampaignPortalPreloadResult_CampaignPortalReady)
                            {
                              abort();
                            }
                            struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_tmp_enum_payload_project_n715 = hxc_l_g_h06b19d6207c5.hxc_payload.hxc_CampaignPortalReady.hxc_portal;
                            hxc_l_gc_roots[443] = (const void *)hxc_l_tmp_enum_payload_project_n715;
                            struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_portal_h60435a1f66c4 = hxc_l_tmp_enum_payload_project_n715;
                            hxc_l_gc_roots[444] = (const void *)hxc_l_portal_h60435a1f66c4;
                            hxc_l_preparedPortal = hxc_l_portal_h60435a1f66c4;
                            struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_tmp_load_result_n717 = hxc_l_portal_h60435a1f66c4;
                            hxc_l_gc_roots[445] = (const void *)hxc_l_tmp_load_result_n717;
                            if (hxc_l_tmp_load_result_n717 == NULL)
                            {
                              abort();
                            }
                            struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_class_field_load_result_n718 = (*hxc_l_tmp_load_result_n717).hxc_destinationValue;
                            hxc_l_gc_roots[446] = (const void *)hxc_l_tmp_class_field_load_result_n718;
                            if (hxc_l_tmp_class_field_load_result_n718 == NULL)
                            {
                              abort();
                            }
                            hxc_string hxc_l_tmp_class_field_load_result_n719 = (*hxc_l_tmp_class_field_load_result_n718).hxc_id;
                            hxc_string hxc_l_tmp_string_concat_result_n720 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                            if (hxc_string_concat_ref((hxc_string){ (const uint8_t *)"caxecraft: campaign-portal=", 27, true, NULL }, hxc_l_tmp_class_field_load_result_n719, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n720) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            hxc_l_tmp_sys_println_string_argument_owner_n266 = hxc_l_tmp_string_concat_result_n720;
                            if (hxc_io_println(hxc_l_tmp_sys_println_string_argument_owner_n266) != HXC_STATUS_OK)
                            {
                              if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n266) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              hxc_enum_9b450cfc_destroy(&hxc_l_g_h06b19d6207c5);
                              if (hxc_array_ref_release(hxc_l_publishedEnemies) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              if (hxc_array_ref_release(hxc_l_phases) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              hxc_enum_2c0e695d_destroy(&hxc_l_tmp_static_call_argument_0_owner_n252);
                              if (hxc_array_ref_release(hxc_l_berryDrops) != HXC_STATUS_OK)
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
                              hxc_optional_f3c6a518_destroy(&hxc_l_activeEditorTestPlay);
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
                            if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n266) != HXC_STATUS_OK)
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
                      hxc_enum_9b450cfc_destroy(&hxc_l_g_h06b19d6207c5);
                    }
                    hxc_l_resetMotionThisFrame = true;
                    if (hxc_l_requestedFromCampaignMenu)
                    {
                      enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n724 = hxc_caxecraft_app_AppScreen_startSelectedCampaign(hxc_l_screen);
                      hxc_l_screen = hxc_l_tmp_call_result_n724;
                      hxc_l_recapturedThisFrame = true;
                      DisableCursor();
                    }
                    hxc_string hxc_l_tmp_string_concat_result_n726 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                    if (hxc_string_concat_ref((hxc_string){ (const uint8_t *)"caxecraft: campaign-level=", 26, true, NULL }, hxc_l_levelLabel, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n726) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_l_tmp_string_concat_left_owner_n267 = hxc_l_tmp_string_concat_result_n726;
                    hxc_string hxc_l_tmp_string_concat_result_n728 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                    if (hxc_string_concat_ref(hxc_l_tmp_string_concat_left_owner_n267, (hxc_string){ (const uint8_t *)" generation=", 12, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n728) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_l_tmp_string_concat_left_owner_n268 = hxc_l_tmp_string_concat_result_n728;
                    hxc_string hxc_l_tmp_string_concat_left_borrow_result_n729 = hxc_l_tmp_string_concat_left_owner_n268;
                    hxc_string hxc_l_tmp_std_string_int_result_n731 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                    if (hxc_string_from_int32(hxc_l_selected, hxc_default_allocator(), &hxc_l_tmp_std_string_int_result_n731) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_l_tmp_string_concat_right_owner_n269 = hxc_l_tmp_std_string_int_result_n731;
                    hxc_string hxc_l_tmp_string_concat_result_n733 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                    if (hxc_string_concat_ref(hxc_l_tmp_string_concat_left_borrow_result_n729, hxc_l_tmp_string_concat_right_owner_n269, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n733) != HXC_STATUS_OK)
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
                      if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n269) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n268) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n267) != HXC_STATUS_OK)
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
                      hxc_enum_2c0e695d_destroy(&hxc_l_tmp_static_call_argument_0_owner_n252);
                      if (hxc_array_ref_release(hxc_l_berryDrops) != HXC_STATUS_OK)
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
                      hxc_optional_f3c6a518_destroy(&hxc_l_activeEditorTestPlay);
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
                    if (hxc_string_release(&hxc_l_tmp_string_concat_right_owner_n269) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n268) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n267) != HXC_STATUS_OK)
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
                    hxc_enum_2c0e695d_destroy(&hxc_l_tmp_static_call_argument_0_owner_n252);
                  }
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
          struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_tmp_load_result_n735 = hxc_l_requestedCampaignPortal;
          hxc_l_gc_roots[392] = (const void *)hxc_l_tmp_load_result_n735;
          hxc_l_gc_roots[393] = (const void *)NULL;
          bool hxc_l_tmp_short_circuit_result_n271 = hxc_l_tmp_load_result_n735 != NULL;
          if (hxc_l_tmp_load_result_n735 != NULL)
          {
            hxc_l_tmp_short_circuit_result_n271 = !hxc_l_destinationPublished;
          }
          if (hxc_l_tmp_short_circuit_result_n271)
          {
            hxc_l_gc_roots[447] = (const void *)hxc_l_destination_h03339c8fd1ef;
            hxc_l_pendingCampaignLevel = hxc_l_destination_h03339c8fd1ef;
            struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n739 = hxc_l_destination_h03339c8fd1ef;
            hxc_l_gc_roots[448] = (const void *)hxc_l_tmp_load_result_n739;
            if (hxc_l_tmp_load_result_n739 == NULL)
            {
              abort();
            }
            hxc_string hxc_l_tmp_class_field_load_result_n740 = (*hxc_l_tmp_load_result_n739).hxc_id;
            hxc_string hxc_l_tmp_string_assignment_replacement_owner_n272 = hxc_l_tmp_class_field_load_result_n740;
            if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n272) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n741 = hxc_l_tmp_string_assignment_replacement_owner_n272;
            if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_pendingCampaignLabel = hxc_l_tmp_string_assignment_replacement_owned_load_result_n741;
            hxc_l_loadingFramePresented = false;
            enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n743 = hxc_caxecraft_app_AppScreen_beginLoading(hxc_l_screen);
            hxc_l_screen = hxc_l_tmp_call_result_n743;
            EnableCursor();
          }
          if (hxc_l_requestedFromAuthoredExit)
          {
            hxc_l_gc_roots[449] = (const void *)NULL;
            hxc_l_pendingCampaignLevel = NULL;
            hxc_string hxc_l_tmp_string_assignment_replacement_owner_n273 = (hxc_string){ (const uint8_t *)"", 0, true, NULL };
            if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n273) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n745 = hxc_l_tmp_string_assignment_replacement_owner_n273;
            if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_pendingCampaignLabel = hxc_l_tmp_string_assignment_replacement_owned_load_result_n745;
            hxc_l_loadingFramePresented = false;
            enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n747 = hxc_caxecraft_app_AppScreen_finishLoading(hxc_l_screen);
            hxc_l_screen = hxc_l_tmp_call_result_n747;
            hxc_l_recapturedThisFrame = true;
            DisableCursor();
          }
        }
        struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n748 = hxc_l_levelView_h37960af8bef4;
        hxc_l_gc_roots[367] = (const void *)hxc_l_tmp_load_result_n748;
        if (hxc_l_tmp_load_result_n748 == NULL)
        {
          abort();
        }
        struct hxc_caxecraft_scenario_ScenarioTransform hxc_l_tmp_class_field_load_result_n749 = (*hxc_l_tmp_load_result_n748).hxc_playerSpawn;
        struct hxc_caxecraft_scenario_ScenarioTransform hxc_l_spawnTransform = hxc_l_tmp_class_field_load_result_n749;
        if (hxc_l_quitPressed)
        {
          hxc_l_quit = true;
        }
        if (hxc_l_hotbarSelection >= 0)
        {
          struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_load_result_n752 = hxc_l_inventory;
          struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_call_result_n754 = hxc_caxecraft_gameplay_Inventory_select(hxc_l_tmp_load_result_n752, hxc_l_hotbarSelection);
          hxc_l_inventory = hxc_l_tmp_call_result_n754;
        }
        if (hxc_l_hotbarCycle != 0)
        {
          struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_load_result_n756 = hxc_l_inventory;
          struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_call_result_n758 = hxc_caxecraft_gameplay_Inventory_cycle(hxc_l_tmp_load_result_n756, hxc_l_hotbarCycle);
          hxc_l_inventory = hxc_l_tmp_call_result_n758;
        }
        bool hxc_l_conversationOwnedInput = false;
        struct hxc_optional_caxecraft_app_ConversationState hxc_l_openConversation = hxc_l_conversation;
        bool hxc_l_tmp_call_result_n761 = hxc_caxecraft_app_AppScreen_isPlaying(hxc_l_screen);
        bool hxc_l_tmp_short_circuit_result_n277 = hxc_l_tmp_call_result_n761;
        if (hxc_l_tmp_call_result_n761)
        {
          hxc_l_tmp_short_circuit_result_n277 = hxc_l_openConversation.hxc_has_value;
        }
        bool hxc_l_tmp_short_circuit_load_result_n763 = hxc_l_tmp_short_circuit_result_n277;
        bool hxc_l_tmp_short_circuit_result_n278 = hxc_l_tmp_short_circuit_load_result_n763;
        if (hxc_l_tmp_short_circuit_load_result_n763)
        {
          bool hxc_l_tmp_string_null_equality_result_n279 = hxc_l_activeDialogue.data != NULL;
          hxc_l_tmp_short_circuit_result_n278 = hxc_l_tmp_string_null_equality_result_n279;
        }
        if (hxc_l_tmp_short_circuit_result_n278)
        {
          hxc_l_conversationOwnedInput = true;
          struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n767 = hxc_l_levelView_h37960af8bef4;
          hxc_l_gc_roots[450] = (const void *)hxc_l_tmp_load_result_n767;
          if (hxc_l_tmp_load_result_n767 == NULL)
          {
            abort();
          }
          struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n768 = (*hxc_l_tmp_load_result_n767).hxc_levelPresentation;
          hxc_l_gc_roots[451] = (const void *)hxc_l_tmp_class_field_load_result_n768;
          struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_levelView1_ha34da20049a6 = hxc_l_tmp_class_field_load_result_n768;
          struct hxc_optional_caxecraft_app_ConversationState hxc_l_tmp_load_result_n769 = hxc_l_openConversation;
          if (!hxc_l_tmp_load_result_n769.hxc_has_value)
          {
            abort();
          }
          int32_t hxc_l_openConversation1 = hxc_l_tmp_load_result_n769.hxc_value.hxc_lineIndex;
          hxc_string hxc_l_line_h84e8d8e88685 = { 0 };
          switch (hxc_l_locale) {
            case 0:
              {
                hxc_l_line_h84e8d8e88685 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                if (hxc_string_retain(hxc_l_line_h84e8d8e88685) != HXC_STATUS_OK)
                {
                  abort();
                }
                break;
              }
            case 1:
              {
                hxc_l_line_h84e8d8e88685 = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                if (hxc_string_retain(hxc_l_line_h84e8d8e88685) != HXC_STATUS_OK)
                {
                  abort();
                }
                break;
              }
            default:
              {
                hxc_l_line_h84e8d8e88685 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                if (hxc_string_retain(hxc_l_line_h84e8d8e88685) != HXC_STATUS_OK)
                {
                  abort();
                }
                break;
              }
          }
          hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n773 = hxc_l_line_h84e8d8e88685;
          hxc_l_tmp_managed_flow_owner_n283 = hxc_l_tmp_managed_flow_carrier_move_result_n773;
          struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n774 = hxc_l_levelView1_ha34da20049a6;
          hxc_l_gc_roots[452] = (const void *)hxc_l_tmp_load_result_n774;
          if (hxc_l_tmp_load_result_n774 == NULL)
          {
            abort();
          }
          hxc_string hxc_l_tmp_load_result_n775 = hxc_l_activeDialogue;
          int32_t hxc_l_tmp_load_result_n776 = hxc_l_openConversation1;
          hxc_string hxc_l_tmp_instance_call_result_n778 = hxc_caxecraft_content_RuntimeLevelPresentation_dialogueLine(hxc_l_tmp_load_result_n774, hxc_l_tmp_load_result_n775, hxc_l_tmp_load_result_n776, hxc_l_tmp_managed_flow_owner_n283);
          hxc_l_line_h983035ed0cd4 = hxc_l_tmp_instance_call_result_n778;
          struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n779 = hxc_l_levelView_h37960af8bef4;
          hxc_l_gc_roots[453] = (const void *)hxc_l_tmp_load_result_n779;
          if (hxc_l_tmp_load_result_n779 == NULL)
          {
            abort();
          }
          struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n780 = (*hxc_l_tmp_load_result_n779).hxc_levelPresentation;
          hxc_l_gc_roots[454] = (const void *)hxc_l_tmp_class_field_load_result_n780;
          if (hxc_l_tmp_class_field_load_result_n780 == NULL)
          {
            abort();
          }
          int32_t hxc_l_tmp_instance_call_result_n782 = hxc_caxecraft_content_RuntimeLevelPresentation_dialogueLineCount(hxc_l_tmp_class_field_load_result_n780, hxc_l_activeDialogue);
          int32_t hxc_l_lineCount = hxc_l_tmp_instance_call_result_n782;
          struct hxc_optional_caxecraft_app_ConversationState hxc_l_tmp_load_result_n783 = hxc_l_openConversation;
          if (!hxc_l_tmp_load_result_n783.hxc_has_value)
          {
            abort();
          }
          hxc_string hxc_l_tmp_load_result_n785 = hxc_l_line_h983035ed0cd4;
          if (hxc_l_tmp_load_result_n785.data == NULL)
          {
            abort();
          }
          int32_t hxc_l_tmp_string_length_result_n786;
          if (hxc_string_haxe_length(hxc_l_tmp_load_result_n785, &hxc_l_tmp_string_length_result_n786) != HXC_STATUS_OK)
          {
            abort();
          }
          int32_t hxc_l_tmp_load_result_n787 = hxc_l_lineCount;
          double hxc_l_tmp_load_result_n788 = hxc_l_frameSeconds;
          bool hxc_l_tmp_load_result_n789 = hxc_l_interactPressed;
          struct hxc_caxecraft_app_ConversationAdvance hxc_l_tmp_call_result_n791 = hxc_caxecraft_app_ConversationFlow_advanceConversation(hxc_l_tmp_load_result_n783.hxc_value, hxc_l_tmp_string_length_result_n786, hxc_l_tmp_load_result_n787, hxc_f64_to_i32_saturating(hxc_l_tmp_load_result_n788 * 1000.0), hxc_l_tmp_load_result_n789, hxc_l_riseHeld);
          struct hxc_caxecraft_app_ConversationAdvance hxc_l_g_h6e9d73d91230 = hxc_l_tmp_call_result_n791;
          switch (hxc_l_g_h6e9d73d91230.hxc_tag) {
            case hxc_caxecraft_app_ConversationAdvance_ConversationContinues:
              {
                if (hxc_l_g_h6e9d73d91230.hxc_tag != hxc_caxecraft_app_ConversationAdvance_ConversationContinues)
                {
                  abort();
                }
                struct hxc_caxecraft_app_ConversationState hxc_l_tmp_enum_payload_project_n794 = hxc_l_g_h6e9d73d91230.hxc_payload.hxc_ConversationContinues.hxc_state;
                struct hxc_caxecraft_app_ConversationState hxc_l_next = hxc_l_tmp_enum_payload_project_n794;
                hxc_l_conversation = (struct hxc_optional_caxecraft_app_ConversationState){ .hxc_has_value = true, .hxc_value = hxc_l_next };
                break;
              }
            case hxc_caxecraft_app_ConversationAdvance_ConversationCloses:
              {
                hxc_l_conversation = (struct hxc_optional_caxecraft_app_ConversationState){ .hxc_has_value = false };
                hxc_string hxc_l_tmp_string_assignment_replacement_owner_n288 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n288) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n797 = hxc_l_tmp_string_assignment_replacement_owner_n288;
                if (hxc_string_release(&hxc_l_activeDialogue) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_l_activeDialogue = hxc_l_tmp_string_assignment_replacement_owned_load_result_n797;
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
          if (hxc_string_release(&hxc_l_line_h983035ed0cd4) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n283) != HXC_STATUS_OK)
          {
            abort();
          }
        }
        else
        {
          bool hxc_l_tmp_call_result_n799 = hxc_caxecraft_app_AppScreen_isPlaying(hxc_l_screen);
          bool hxc_l_tmp_short_circuit_result_n289 = hxc_l_tmp_call_result_n799;
          if (hxc_l_tmp_call_result_n799)
          {
            hxc_l_tmp_short_circuit_result_n289 = hxc_l_interactPressed;
          }
          if (hxc_l_tmp_short_circuit_result_n289)
          {
            if (hxc_l_character.hxc_vitals.hxc_health <= 0)
            {
              struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n803 = hxc_l_session;
              hxc_l_gc_roots[455] = (const void *)hxc_l_tmp_load_result_n803;
              if (hxc_l_tmp_load_result_n803 == NULL)
              {
                abort();
              }
              struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n804 = hxc_l_session;
              hxc_l_gc_roots[456] = (const void *)hxc_l_tmp_load_result_n804;
              if (hxc_l_tmp_load_result_n804 == NULL)
              {
                abort();
              }
              size_t hxc_l_tmp_length_n806;
              const uint8_t *hxc_l_tmp_instance_call_result_n805 = hxc_caxecraft_domain_GameSession_worldView(hxc_l_tmp_load_result_n804, &hxc_l_tmp_length_n806);
              struct hxc_caxecraft_domain_CharacterBody hxc_l_tmp_call_result_n808 = hxc_caxecraft_app_CaxecraftApp_spawnPlayer(hxc_l_tmp_instance_call_result_n805, hxc_l_tmp_length_n806, hxc_l_spawnTransform);
              struct hxc_caxecraft_domain_LocalCharacterCommandResult hxc_l_tmp_instance_call_result_n809 = hxc_caxecraft_domain_GameSession_reviveLocalPlayerAt(hxc_l_tmp_load_result_n803, hxc_l_tmp_call_result_n808);
              struct hxc_caxecraft_domain_LocalCharacterCommandResult hxc_l_revival = hxc_l_tmp_instance_call_result_n809;
              hxc_l_character = hxc_l_revival.hxc_character;
              if (!hxc_l_revival.hxc_resolved)
              {
                hxc_l_quit = true;
              }
              else
              {
                struct hxc_caxecraft_app_RenderPosition hxc_l_tmp_call_result_n813 = hxc_caxecraft_app_SpawnCameraHeading_headingForSpawn(hxc_l_spawnTransform);
                struct hxc_caxecraft_app_RenderPosition hxc_l_revivedHeading = hxc_l_tmp_call_result_n813;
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
              struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n817 = hxc_l_session;
              hxc_l_gc_roots[457] = (const void *)hxc_l_tmp_load_result_n817;
              hxc_l_gc_roots[458] = (const void *)hxc_l_levelView_h37960af8bef4;
              struct hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget hxc_l_tmp_call_result_n819 = hxc_caxecraft_app_CaxecraftApp_nearestAvailableInteraction(hxc_l_tmp_load_result_n817, hxc_l_levelView_h37960af8bef4);
              hxc_l_g_ha2c07b413467 = hxc_l_tmp_call_result_n819;
              switch (hxc_l_g_ha2c07b413467.hxc_tag) {
                case hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget_NoAvailableInteraction:
                  {
                    break;
                  }
                case hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget_DialogueInteraction:
                  {
                    if (hxc_l_g_ha2c07b413467.hxc_tag != hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget_DialogueInteraction)
                    {
                      abort();
                    }
                    int32_t hxc_l_tmp_enum_payload_project_n822 = hxc_l_g_ha2c07b413467.hxc_payload.hxc_DialogueInteraction.hxc_id;
                    int32_t hxc_l_id_hbf73e727b76d = hxc_l_tmp_enum_payload_project_n822;
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n823 = hxc_l_session;
                    hxc_l_gc_roots[459] = (const void *)hxc_l_tmp_load_result_n823;
                    if (hxc_l_tmp_load_result_n823 == NULL)
                    {
                      abort();
                    }
                    bool hxc_l_tmp_instance_call_result_n825 = hxc_caxecraft_domain_GameSession_interactWithActor(hxc_l_tmp_load_result_n823, hxc_l_id_hbf73e727b76d);
                    if (!hxc_l_tmp_instance_call_result_n825)
                    {
                      hxc_l_quit = true;
                    }
                    break;
                  }
                case hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget_StatefulObjectInteraction:
                  {
                    if (hxc_l_g_ha2c07b413467.hxc_tag != hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget_StatefulObjectInteraction)
                    {
                      abort();
                    }
                    hxc_string hxc_l_tmp_enum_payload_project_n827 = hxc_l_g_ha2c07b413467.hxc_payload.hxc_StatefulObjectInteraction.hxc_id;
                    hxc_l_id_h738abc8a43d4 = hxc_l_tmp_enum_payload_project_n827;
                    if (hxc_string_retain(hxc_l_id_h738abc8a43d4) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n828 = hxc_l_session;
                    hxc_l_gc_roots[460] = (const void *)hxc_l_tmp_load_result_n828;
                    if (hxc_l_tmp_load_result_n828 == NULL)
                    {
                      abort();
                    }
                    bool hxc_l_tmp_instance_call_result_n830 = hxc_caxecraft_domain_GameSession_interactWithStatefulObject(hxc_l_tmp_load_result_n828, hxc_l_id_h738abc8a43d4);
                    if (!hxc_l_tmp_instance_call_result_n830)
                    {
                      hxc_l_quit = true;
                    }
                    if (hxc_string_release(&hxc_l_id_h738abc8a43d4) != HXC_STATUS_OK)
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
              hxc_enum_2c0e695d_destroy(&hxc_l_g_ha2c07b413467);
            }
          }
        }
        enum hxc_caxecraft_app_AppScreen hxc_l_tmp_load_result_n831 = hxc_l_screen;
        bool hxc_l_tmp_load_result_n832 = hxc_l_focused;
        int32_t hxc_l_tmp_record_field_load_result_n833 = hxc_l_character.hxc_vitals.hxc_health;
        bool hxc_l_tmp_load_result_n834 = hxc_l_pausePressed;
        struct hxc_caxecraft_app_PlayScreenFrameOutcome hxc_l_tmp_call_result_n837 = hxc_caxecraft_app_AppScreen_advancePlayScreenFrame((struct hxc_caxecraft_app_PlayScreenFrameInput){ .hxc_capturePressed = hxc_l_capturePressed, .hxc_focused = hxc_l_tmp_load_result_n832, .hxc_pausePressed = hxc_l_tmp_load_result_n834, .hxc_playerDefeated = hxc_l_tmp_record_field_load_result_n833 <= 0, .hxc_screen = hxc_l_tmp_load_result_n831 });
        struct hxc_caxecraft_app_PlayScreenFrameOutcome hxc_l_playScreenFrame = hxc_l_tmp_call_result_n837;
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
        bool hxc_l_tmp_call_result_n845 = hxc_caxecraft_app_AppScreen_showsTitle(hxc_l_screen);
        bool hxc_l_onTitle = hxc_l_tmp_call_result_n845;
        bool hxc_l_tmp_call_result_n847 = hxc_caxecraft_app_AppScreen_showsCampaignSelection(hxc_l_screen);
        bool hxc_l_onCampaignSelect = hxc_l_tmp_call_result_n847;
        bool hxc_l_tmp_call_result_n849 = hxc_caxecraft_app_AppScreen_showsLoading(hxc_l_screen);
        bool hxc_l_onLoading = hxc_l_tmp_call_result_n849;
        bool hxc_l_tmp_call_result_n851 = hxc_caxecraft_app_AppScreen_showsEditor(hxc_l_screen);
        bool hxc_l_onEditor = hxc_l_tmp_call_result_n851;
        bool hxc_l_tmp_call_result_n853 = hxc_caxecraft_app_AppScreen_pausesSimulation(hxc_l_screen);
        bool hxc_l_paused = hxc_l_tmp_call_result_n853;
        bool hxc_l_tmp_call_result_n855 = hxc_caxecraft_app_AppScreen_capturesPointer(hxc_l_screen);
        bool hxc_l_captured = hxc_l_tmp_call_result_n855;
        int32_t hxc_l_editorNavigationCommand = 0;
        hxc_l_editorActionForFrame = (struct hxc_caxecraft_app_EditorScreenAction){ .hxc_tag = hxc_caxecraft_app_EditorScreenAction_StayInEditor };
        if (hxc_l_onEditor)
        {
          if (hxc_l_self == NULL)
          {
            abort();
          }
          struct hxc_caxecraft_input_NavigationRepeater *hxc_l_tmp_owned_class_field_address_n858 = &(*hxc_l_self).hxc_editorNavigation;
          struct hxc_caxecraft_input_NavigationSample hxc_l_tmp_call_result_n859 = hxc_caxecraft_app_RaylibNavigationInput_samplePrimaryGamepad();
          int32_t hxc_l_tmp_instance_call_result_n861 = hxc_caxecraft_input_NavigationRepeater_advance(hxc_l_tmp_owned_class_field_address_n858, hxc_l_tmp_call_result_n859, hxc_l_frameSeconds);
          hxc_l_editorNavigationCommand = hxc_l_tmp_instance_call_result_n861;
        }
        else
        {
          if (hxc_l_self == NULL)
          {
            abort();
          }
          struct hxc_caxecraft_input_NavigationRepeater *hxc_l_tmp_owned_class_field_address_n862 = &(*hxc_l_self).hxc_editorNavigation;
          hxc_caxecraft_input_NavigationRepeater_release(hxc_l_tmp_owned_class_field_address_n862);
        }
        enum hxc_caxecraft_domain_PlayerCameraMode hxc_l_tmp_load_result_n863 = hxc_l_cameraMode;
        double hxc_l_tmp_load_result_n864 = hxc_l_lookX;
        double hxc_l_tmp_load_result_n865 = hxc_l_lookY;
        double hxc_l_tmp_load_result_n866 = hxc_l_lookZ;
        bool hxc_l_tmp_load_result_n867 = hxc_l_captured;
        bool hxc_l_tmp_load_result_n868 = hxc_l_conversationOwnedInput;
        bool hxc_l_tmp_load_result_n869 = hxc_l_cameraTogglePressed;
        double hxc_l_tmp_load_result_n870 = hxc_l_lookYaw;
        double hxc_l_tmp_load_result_n871 = hxc_l_lookPitch;
        bool hxc_l_tmp_load_result_n872 = hxc_l_jumpPressed;
        struct hxc_caxecraft_domain_PlayerLookFrameOutcome hxc_l_tmp_call_result_n875 = hxc_caxecraft_domain_PlayerCamera_advancePlayerLookFrame((struct hxc_caxecraft_domain_PlayerLookFrameInput){ .hxc_blockedByConversation = hxc_l_tmp_load_result_n868, .hxc_captured = hxc_l_tmp_load_result_n867, .hxc_jumpPressed = hxc_l_tmp_load_result_n872, .hxc_jumpQueued = hxc_l_jumpQueued, .hxc_lookX = hxc_l_tmp_load_result_n864, .hxc_lookY = hxc_l_tmp_load_result_n865, .hxc_lookZ = hxc_l_tmp_load_result_n866, .hxc_mode = hxc_l_tmp_load_result_n863, .hxc_pitchDelta = hxc_l_tmp_load_result_n871, .hxc_togglePressed = hxc_l_tmp_load_result_n869, .hxc_yawDelta = hxc_l_tmp_load_result_n870 });
        struct hxc_caxecraft_domain_PlayerLookFrameOutcome hxc_l_lookFrame = hxc_l_tmp_call_result_n875;
        hxc_l_cameraMode = hxc_l_lookFrame.hxc_mode;
        hxc_l_lookX = hxc_l_lookFrame.hxc_lookX;
        hxc_l_lookY = hxc_l_lookFrame.hxc_lookY;
        hxc_l_lookZ = hxc_l_lookFrame.hxc_lookZ;
        hxc_l_jumpQueued = hxc_l_lookFrame.hxc_jumpQueued;
        bool hxc_l_tmp_load_result_n881 = hxc_l_captured;
        bool hxc_l_tmp_short_circuit_result_n305 = hxc_l_tmp_load_result_n881;
        if (hxc_l_tmp_load_result_n881)
        {
          hxc_l_tmp_short_circuit_result_n305 = !hxc_l_conversationOwnedInput;
        }
        bool hxc_l_tmp_short_circuit_load_result_n883 = hxc_l_tmp_short_circuit_result_n305;
        bool hxc_l_tmp_short_circuit_result_n306 = hxc_l_tmp_short_circuit_load_result_n883;
        if (hxc_l_tmp_short_circuit_load_result_n883)
        {
          hxc_l_tmp_short_circuit_result_n306 = !hxc_l_recapturedThisFrame;
        }
        bool hxc_l_tmp_short_circuit_load_result_n885 = hxc_l_tmp_short_circuit_result_n306;
        bool hxc_l_tmp_short_circuit_result_n307 = hxc_l_tmp_short_circuit_load_result_n885;
        if (hxc_l_tmp_short_circuit_load_result_n885)
        {
          hxc_l_tmp_short_circuit_result_n307 = hxc_l_primaryPressed;
        }
        bool hxc_l_tmp_short_circuit_load_result_n887 = hxc_l_tmp_short_circuit_result_n307;
        bool hxc_l_tmp_short_circuit_result_n308 = hxc_l_tmp_short_circuit_load_result_n887;
        if (hxc_l_tmp_short_circuit_load_result_n887)
        {
          hxc_l_tmp_short_circuit_result_n308 = hxc_l_selectedMode == 1;
        }
        bool hxc_l_tmp_short_circuit_load_result_n889 = hxc_l_tmp_short_circuit_result_n308;
        bool hxc_l_tmp_short_circuit_result_n309 = hxc_l_tmp_short_circuit_load_result_n889;
        if (hxc_l_tmp_short_circuit_load_result_n889)
        {
          bool hxc_l_tmp_call_result_n892 = hxc_caxecraft_gameplay_Inventory_selectedIs(hxc_l_inventory, hxc_caxecraft_gameplay_ItemKind_CopperSword);
          hxc_l_tmp_short_circuit_result_n309 = hxc_l_tmp_call_result_n892;
        }
        if (hxc_l_tmp_short_circuit_result_n309)
        {
          hxc_l_swordQueued = true;
        }
        bool hxc_l_tmp_load_result_n894 = hxc_l_paused;
        bool hxc_l_tmp_short_circuit_result_n310 = !hxc_l_tmp_load_result_n894;
        if (!hxc_l_tmp_load_result_n894)
        {
          hxc_l_tmp_short_circuit_result_n310 = !hxc_l_conversationOwnedInput;
        }
        if (hxc_l_tmp_short_circuit_result_n310)
        {
          double hxc_l_tmp_compound_load_result_n897 = hxc_l_accumulator;
          hxc_l_accumulator = hxc_l_tmp_compound_load_result_n897 + hxc_l_frameSeconds;
        }
        while (1)
        {
          bool hxc_l_tmp_call_result_n900 = hxc_caxecraft_app_AppScreen_pausesSimulation(hxc_l_screen);
          bool hxc_l_tmp_short_circuit_result_n311 = !hxc_l_tmp_call_result_n900;
          if (!hxc_l_tmp_call_result_n900)
          {
            hxc_l_tmp_short_circuit_result_n311 = !hxc_l_conversation.hxc_has_value;
          }
          bool hxc_l_tmp_short_circuit_load_result_n902 = hxc_l_tmp_short_circuit_result_n311;
          bool hxc_l_tmp_short_circuit_result_n312 = hxc_l_tmp_short_circuit_load_result_n902;
          if (hxc_l_tmp_short_circuit_load_result_n902)
          {
            hxc_l_tmp_short_circuit_result_n312 = hxc_l_accumulator >= 0.05;
          }
          if (!hxc_l_tmp_short_circuit_result_n312)
          {
            break;
          }
          double hxc_l_tmp_load_result_n905 = hxc_l_moveForward;
          double hxc_l_tmp_load_result_n906 = hxc_l_lookX;
          double hxc_l_tmp_load_result_n907 = hxc_l_moveRight;
          double hxc_l_moveX = hxc_l_tmp_load_result_n905 * hxc_l_tmp_load_result_n906 - hxc_l_tmp_load_result_n907 * hxc_l_lookZ;
          double hxc_l_tmp_load_result_n909 = hxc_l_moveForward;
          double hxc_l_tmp_load_result_n910 = hxc_l_lookZ;
          double hxc_l_tmp_load_result_n911 = hxc_l_moveRight;
          double hxc_l_moveZ = hxc_l_tmp_load_result_n909 * hxc_l_tmp_load_result_n910 + hxc_l_tmp_load_result_n911 * hxc_l_lookX;
          double hxc_l_tmp_load_result_n913 = hxc_l_moveForward;
          bool hxc_l_tmp_short_circuit_result_n315 = hxc_l_tmp_load_result_n913 != 0.0;
          if (hxc_l_tmp_load_result_n913 != 0.0)
          {
            hxc_l_tmp_short_circuit_result_n315 = hxc_l_moveRight != 0.0;
          }
          if (hxc_l_tmp_short_circuit_result_n315)
          {
            hxc_l_moveX = hxc_l_moveX * 0.7071067811865476;
            hxc_l_moveZ = hxc_l_moveZ * 0.7071067811865476;
          }
          int32_t hxc_l_tmp_load_result_n918 = hxc_l_selectedMode;
          int32_t hxc_l_tmp_conditional_result_n317 = 0;
          if (hxc_l_tmp_load_result_n918 == 1)
          {
            hxc_l_tmp_conditional_result_n317 = 1;
          }
          else
          {
            hxc_l_tmp_conditional_result_n317 = 0;
          }
          int32_t hxc_l_damagePolicy = hxc_l_tmp_conditional_result_n317;
          bool hxc_l_tmp_load_result_n920 = hxc_l_jumpQueued;
          bool hxc_l_tmp_short_circuit_result_n319 = hxc_l_tmp_load_result_n920;
          if (!hxc_l_tmp_load_result_n920)
          {
            int32_t hxc_l_tmp_record_field_load_result_n921 = hxc_l_character.hxc_aquatic.hxc_medium;
            bool hxc_l_tmp_short_circuit_result_n320 = hxc_l_tmp_record_field_load_result_n921 != 0;
            if (hxc_l_tmp_record_field_load_result_n921 != 0)
            {
              hxc_l_tmp_short_circuit_result_n320 = hxc_l_riseHeld;
            }
            hxc_l_tmp_short_circuit_result_n319 = hxc_l_tmp_short_circuit_result_n320;
          }
          bool hxc_l_rising = hxc_l_tmp_short_circuit_result_n319;
          struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n925 = hxc_l_session;
          hxc_l_gc_roots[463] = (const void *)hxc_l_tmp_load_result_n925;
          if (hxc_l_tmp_load_result_n925 == NULL)
          {
            abort();
          }
          double hxc_l_tmp_load_result_n926 = hxc_l_moveX;
          double hxc_l_tmp_load_result_n927 = hxc_l_moveZ;
          bool hxc_l_tmp_load_result_n928 = hxc_l_rising;
          struct hxc_caxecraft_domain_CharacterIntent hxc_l_tmp_call_result_n930 = hxc_caxecraft_domain_Aquatics_input(hxc_l_tmp_load_result_n926, hxc_l_tmp_load_result_n927, hxc_l_tmp_load_result_n928, hxc_l_descendHeld);
          struct hxc_caxecraft_domain_GameTickResult hxc_l_tmp_instance_call_result_n933 = hxc_caxecraft_domain_GameSession_tick(hxc_l_tmp_load_result_n925, (struct hxc_caxecraft_domain_GameTickInput){ .hxc_damagePolicy = hxc_l_damagePolicy, .hxc_intent = hxc_l_tmp_call_result_n930, .hxc_waterUpdateBudget = 64 });
          hxc_l_gameTick = hxc_l_tmp_instance_call_result_n933;
          hxc_l_character = hxc_l_gameTick.hxc_character;
          hxc_l_flow = hxc_l_gameTick.hxc_flow;
          if (hxc_optional_594996a9_retain(&hxc_l_flow) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_l_flow.hxc_has_value)
          {
            if (hxc_l_screen == hxc_caxecraft_app_AppScreen_EditorTestPlay)
            {
              struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n939 = hxc_l_editorScreen;
              hxc_l_gc_roots[464] = (const void *)hxc_l_tmp_load_result_n939;
              if (hxc_l_tmp_load_result_n939 == NULL)
              {
                abort();
              }
              struct hxc_optional_caxecraft_scenario_FlowTickResult hxc_l_tmp_load_result_n940 = hxc_l_flow;
              if (!hxc_l_tmp_load_result_n940.hxc_has_value)
              {
                abort();
              }
              hxc_caxecraft_app_CaxecraftEditorScreen_observeFlowTrace(hxc_l_tmp_load_result_n939, hxc_l_tmp_load_result_n940.hxc_value.hxc_trace);
            }
            struct hxc_optional_caxecraft_scenario_FlowTickResult hxc_l_tmp_load_result_n943 = hxc_l_flow;
            if (!hxc_l_tmp_load_result_n943.hxc_has_value)
            {
              abort();
            }
            int32_t hxc_l_tmp_array_length_result_n946;
            if (hxc_array_ref_length(hxc_l_tmp_load_result_n943.hxc_value.hxc_diagnostics, &hxc_l_tmp_array_length_result_n946) != HXC_STATUS_OK)
            {
              abort();
            }
            if (hxc_l_tmp_array_length_result_n946 == 0)
            {
              int32_t hxc_l_g_h51460f7bb638 = 0;
              struct hxc_optional_caxecraft_scenario_FlowTickResult hxc_l_tmp_load_result_n947 = hxc_l_flow;
              if (!hxc_l_tmp_load_result_n947.hxc_has_value)
              {
                abort();
              }
              hxc_l_g1_h1ecf24419fb8 = hxc_l_tmp_load_result_n947.hxc_value.hxc_presentation;
              if (hxc_array_ref_retain(hxc_l_g1_h1ecf24419fb8) != HXC_STATUS_OK)
              {
                abort();
              }
              while (1)
              {
                int32_t hxc_l_tmp_load_result_n950 = hxc_l_g_h51460f7bb638;
                int32_t hxc_l_tmp_array_length_result_n952;
                if (hxc_array_ref_length(hxc_l_g1_h1ecf24419fb8, &hxc_l_tmp_array_length_result_n952) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (!(hxc_l_tmp_load_result_n950 < hxc_l_tmp_array_length_result_n952))
                {
                  break;
                }
                struct hxc_array_ref *hxc_l_tmp_load_result_n953 = hxc_l_g1_h1ecf24419fb8;
                struct hxc_caxecraft_scenario_FlowPresentationEvent hxc_l_tmp_array_get_result_n955;
                if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n953, (size_t)hxc_l_g_h51460f7bb638, &hxc_l_tmp_array_get_result_n955) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_l_tmp_array_element_owner_n326 = hxc_l_tmp_array_get_result_n955;
                hxc_l_event_h72632d5dbd15 = hxc_l_tmp_array_element_owner_n326;
                if (hxc_enum_147eda7c_retain(&hxc_l_event_h72632d5dbd15) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_l_g_h51460f7bb638 = hxc_i32_add_wrapping(hxc_l_g_h51460f7bb638, 1);
                switch (hxc_l_event_h72632d5dbd15.hxc_tag) {
                  case hxc_caxecraft_scenario_FlowPresentationEvent_DialogueRequested:
                    {
                      if (hxc_l_event_h72632d5dbd15.hxc_tag != hxc_caxecraft_scenario_FlowPresentationEvent_DialogueRequested)
                      {
                        abort();
                      }
                      hxc_string hxc_l_tmp_enum_payload_project_n960 = hxc_l_event_h72632d5dbd15.hxc_payload.hxc_DialogueRequested.hxc_id;
                      hxc_l_id_h0aa5f61c02b7 = hxc_l_tmp_enum_payload_project_n960;
                      if (hxc_string_retain(hxc_l_id_h0aa5f61c02b7) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_string hxc_l_tmp_string_assignment_replacement_owner_n328 = hxc_l_id_h0aa5f61c02b7;
                      if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n328) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n962 = hxc_l_tmp_string_assignment_replacement_owner_n328;
                      if (hxc_string_release(&hxc_l_activeDialogue) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_l_activeDialogue = hxc_l_tmp_string_assignment_replacement_owned_load_result_n962;
                      struct hxc_caxecraft_app_ConversationState hxc_l_tmp_call_result_n963 = hxc_caxecraft_app_ConversationFlow_beginConversation();
                      hxc_l_conversation = (struct hxc_optional_caxecraft_app_ConversationState){ .hxc_has_value = true, .hxc_value = hxc_l_tmp_call_result_n963 };
                      if (hxc_string_release(&hxc_l_id_h0aa5f61c02b7) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      break;
                    }
                  case hxc_caxecraft_scenario_FlowPresentationEvent_JournalAdded:
                    {
                      if (hxc_l_event_h72632d5dbd15.hxc_tag != hxc_caxecraft_scenario_FlowPresentationEvent_JournalAdded)
                      {
                        abort();
                      }
                      hxc_string hxc_l_tmp_enum_payload_project_n966 = hxc_l_event_h72632d5dbd15.hxc_payload.hxc_JournalAdded.hxc_id;
                      hxc_l_id_h214393f8cfff = hxc_l_tmp_enum_payload_project_n966;
                      if (hxc_string_retain(hxc_l_id_h214393f8cfff) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_string hxc_l_tmp_string_assignment_replacement_owner_n330 = hxc_l_id_h214393f8cfff;
                      if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n330) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n968 = hxc_l_tmp_string_assignment_replacement_owner_n330;
                      if (hxc_string_release(&hxc_l_latestJournalId) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_l_latestJournalId = hxc_l_tmp_string_assignment_replacement_owned_load_result_n968;
                      if (hxc_string_release(&hxc_l_id_h214393f8cfff) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      break;
                    }
                  case hxc_caxecraft_scenario_FlowPresentationEvent_CampaignExitRequested:
                    {
                      if (hxc_l_event_h72632d5dbd15.hxc_tag != hxc_caxecraft_scenario_FlowPresentationEvent_CampaignExitRequested)
                      {
                        abort();
                      }
                      hxc_string hxc_l_tmp_enum_payload_project_n970 = hxc_l_event_h72632d5dbd15.hxc_payload.hxc_CampaignExitRequested.hxc_exit;
                      hxc_l_exit = hxc_l_tmp_enum_payload_project_n970;
                      if (hxc_string_retain(hxc_l_exit) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      int32_t hxc_l_tmp_load_result_n971 = hxc_l_selectedMode;
                      bool hxc_l_tmp_short_circuit_result_n332 = hxc_l_tmp_load_result_n971 != 1;
                      if (!(hxc_l_tmp_load_result_n971 != 1))
                      {
                        bool hxc_l_tmp_call_result_n973 = hxc_caxecraft_app_AppScreen_acceptsCampaignExit(hxc_l_screen);
                        hxc_l_tmp_short_circuit_result_n332 = !hxc_l_tmp_call_result_n973;
                      }
                      if (hxc_l_tmp_short_circuit_result_n332)
                      {
                        hxc_string hxc_l_tmp_string_concat_result_n976 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                        if (hxc_string_concat_ref((hxc_string){ (const uint8_t *)"caxecraft: ignored campaign exit outside active Adventure play: ", 64, true, NULL }, hxc_l_exit, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n976) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        hxc_l_tmp_sys_println_string_argument_owner_n333 = hxc_l_tmp_string_concat_result_n976;
                        if (hxc_io_println(hxc_l_tmp_sys_println_string_argument_owner_n333) != HXC_STATUS_OK)
                        {
                          if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n333) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          if (hxc_string_release(&hxc_l_exit) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_enum_147eda7c_destroy(&hxc_l_event_h72632d5dbd15);
                          hxc_array_ce94fc36_element_destroy(NULL, &hxc_l_tmp_array_element_owner_n326);
                          if (hxc_array_ref_release(hxc_l_g1_h1ecf24419fb8) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_optional_594996a9_destroy(&hxc_l_flow);
                          hxc_record_a5e9158f_destroy(&hxc_l_gameTick);
                          hxc_enum_59188943_destroy(&hxc_l_editorActionForFrame);
                          if (hxc_array_ref_release(hxc_l_berryDrops) != HXC_STATUS_OK)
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
                          hxc_optional_f3c6a518_destroy(&hxc_l_activeEditorTestPlay);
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
                        if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n333) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                      }
                      else
                      {
                        hxc_l_gc_roots[465] = (const void *)hxc_l_campaign;
                        struct hxc_caxecraft_content_CampaignManifest *hxc_l_selectedCampaign_hd4a84fb913fe = hxc_l_campaign;
                        hxc_l_gc_roots[466] = (const void *)hxc_l_campaignLevel;
                        struct hxc_caxecraft_content_CampaignLevel *hxc_l_sourceLevel_hed616108dd65 = hxc_l_campaignLevel;
                        struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n980 = hxc_l_selectedCampaign_hd4a84fb913fe;
                        hxc_l_gc_roots[467] = (const void *)hxc_l_tmp_load_result_n980;
                        hxc_l_gc_roots[468] = (const void *)NULL;
                        bool hxc_l_tmp_short_circuit_result_n336 = hxc_l_tmp_load_result_n980 == NULL;
                        if (!(hxc_l_tmp_load_result_n980 == NULL))
                        {
                          hxc_l_gc_roots[469] = (const void *)hxc_l_sourceLevel_hed616108dd65;
                          hxc_l_gc_roots[470] = (const void *)NULL;
                          hxc_l_tmp_short_circuit_result_n336 = hxc_l_sourceLevel_hed616108dd65 == NULL;
                        }
                        if (hxc_l_tmp_short_circuit_result_n336)
                        {
                          hxc_string hxc_l_tmp_string_concat_result_n984 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                          if (hxc_string_concat_ref((hxc_string){ (const uint8_t *)"caxecraft: ignored campaign exit without an active campaign: ", 61, true, NULL }, hxc_l_exit, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n984) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_l_tmp_sys_println_string_argument_owner_n337 = hxc_l_tmp_string_concat_result_n984;
                          if (hxc_io_println(hxc_l_tmp_sys_println_string_argument_owner_n337) != HXC_STATUS_OK)
                          {
                            if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n337) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            if (hxc_string_release(&hxc_l_exit) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            hxc_enum_147eda7c_destroy(&hxc_l_event_h72632d5dbd15);
                            hxc_array_ce94fc36_element_destroy(NULL, &hxc_l_tmp_array_element_owner_n326);
                            if (hxc_array_ref_release(hxc_l_g1_h1ecf24419fb8) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            hxc_optional_594996a9_destroy(&hxc_l_flow);
                            hxc_record_a5e9158f_destroy(&hxc_l_gameTick);
                            hxc_enum_59188943_destroy(&hxc_l_editorActionForFrame);
                            if (hxc_array_ref_release(hxc_l_berryDrops) != HXC_STATUS_OK)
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
                            hxc_optional_f3c6a518_destroy(&hxc_l_activeEditorTestPlay);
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
                          if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n337) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                        }
                        else
                        {
                          struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n986 = hxc_l_selectedCampaign_hd4a84fb913fe;
                          hxc_l_gc_roots[471] = (const void *)hxc_l_tmp_load_result_n986;
                          if (hxc_l_tmp_load_result_n986 == NULL)
                          {
                            abort();
                          }
                          struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n987 = hxc_l_sourceLevel_hed616108dd65;
                          hxc_l_gc_roots[472] = (const void *)hxc_l_tmp_load_result_n987;
                          if (hxc_l_tmp_load_result_n987 == NULL)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_class_field_load_result_n988 = (*hxc_l_tmp_load_result_n987).hxc_id;
                          struct hxc_caxecraft_content_CampaignTransition *hxc_l_tmp_instance_call_result_n990 = hxc_caxecraft_content_CampaignManifest_transitionForRequest(hxc_l_tmp_load_result_n986, hxc_l_tmp_class_field_load_result_n988, hxc_l_exit);
                          hxc_l_gc_roots[473] = (const void *)hxc_l_tmp_instance_call_result_n990;
                          struct hxc_caxecraft_content_CampaignTransition *hxc_l_transition_h0cd8f9195f1c = hxc_l_tmp_instance_call_result_n990;
                          hxc_l_gc_roots[474] = (const void *)hxc_l_transition_h0cd8f9195f1c;
                          hxc_l_gc_roots[475] = (const void *)NULL;
                          if (hxc_l_transition_h0cd8f9195f1c == NULL)
                          {
                            hxc_string hxc_l_tmp_string_concat_result_n993 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                            if (hxc_string_concat_ref((hxc_string){ (const uint8_t *)"caxecraft: ignored unknown campaign exit ", 41, true, NULL }, hxc_l_exit, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n993) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            hxc_l_tmp_string_concat_left_owner_n339 = hxc_l_tmp_string_concat_result_n993;
                            hxc_string hxc_l_tmp_string_concat_result_n995 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                            if (hxc_string_concat_ref(hxc_l_tmp_string_concat_left_owner_n339, (hxc_string){ (const uint8_t *)" from ", 6, true, NULL }, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n995) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            hxc_l_tmp_string_concat_left_owner_n340 = hxc_l_tmp_string_concat_result_n995;
                            hxc_string hxc_l_tmp_string_concat_left_borrow_result_n996 = hxc_l_tmp_string_concat_left_owner_n340;
                            struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n997 = hxc_l_sourceLevel_hed616108dd65;
                            hxc_l_gc_roots[476] = (const void *)hxc_l_tmp_load_result_n997;
                            if (hxc_l_tmp_load_result_n997 == NULL)
                            {
                              abort();
                            }
                            hxc_string hxc_l_tmp_class_field_load_result_n998 = (*hxc_l_tmp_load_result_n997).hxc_id;
                            hxc_string hxc_l_tmp_string_concat_result_n999 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                            if (hxc_string_concat_ref(hxc_l_tmp_string_concat_left_borrow_result_n996, hxc_l_tmp_class_field_load_result_n998, hxc_default_allocator(), &hxc_l_tmp_string_concat_result_n999) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            hxc_l_tmp_sys_println_string_argument_owner_n341 = hxc_l_tmp_string_concat_result_n999;
                            if (hxc_io_println(hxc_l_tmp_sys_println_string_argument_owner_n341) != HXC_STATUS_OK)
                            {
                              if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n341) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n340) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n339) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              if (hxc_string_release(&hxc_l_exit) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              hxc_enum_147eda7c_destroy(&hxc_l_event_h72632d5dbd15);
                              hxc_array_ce94fc36_element_destroy(NULL, &hxc_l_tmp_array_element_owner_n326);
                              if (hxc_array_ref_release(hxc_l_g1_h1ecf24419fb8) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              hxc_optional_594996a9_destroy(&hxc_l_flow);
                              hxc_record_a5e9158f_destroy(&hxc_l_gameTick);
                              hxc_enum_59188943_destroy(&hxc_l_editorActionForFrame);
                              if (hxc_array_ref_release(hxc_l_berryDrops) != HXC_STATUS_OK)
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
                              hxc_optional_f3c6a518_destroy(&hxc_l_activeEditorTestPlay);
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
                            if (hxc_string_release(&hxc_l_tmp_sys_println_string_argument_owner_n341) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n340) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            if (hxc_string_release(&hxc_l_tmp_string_concat_left_owner_n339) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                          }
                          else
                          {
                            struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n1001 = hxc_l_selectedCampaign_hd4a84fb913fe;
                            hxc_l_gc_roots[477] = (const void *)hxc_l_tmp_load_result_n1001;
                            if (hxc_l_tmp_load_result_n1001 == NULL)
                            {
                              abort();
                            }
                            struct hxc_caxecraft_content_CampaignTransition *hxc_l_tmp_load_result_n1002 = hxc_l_transition_h0cd8f9195f1c;
                            hxc_l_gc_roots[478] = (const void *)hxc_l_tmp_load_result_n1002;
                            if (hxc_l_tmp_load_result_n1002 == NULL)
                            {
                              abort();
                            }
                            hxc_string hxc_l_tmp_class_field_load_result_n1003 = (*hxc_l_tmp_load_result_n1002).hxc_destinationLevel;
                            struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_instance_call_result_n1004 = hxc_caxecraft_content_CampaignManifest_level(hxc_l_tmp_load_result_n1001, hxc_l_tmp_class_field_load_result_n1003);
                            hxc_l_gc_roots[479] = (const void *)hxc_l_tmp_instance_call_result_n1004;
                            struct hxc_caxecraft_content_CampaignLevel *hxc_l_nextLevel = hxc_l_tmp_instance_call_result_n1004;
                            hxc_l_gc_roots[480] = (const void *)hxc_l_nextLevel;
                            hxc_l_gc_roots[481] = (const void *)NULL;
                            if (hxc_l_nextLevel == NULL)
                            {
                              if (hxc_io_println((hxc_string){ (const uint8_t *)"caxecraft: campaign destination disappeared after manifest validation", 69, true, NULL }) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                            }
                            else
                            {
                              hxc_l_gc_roots[482] = (const void *)hxc_l_preparedPortal;
                              struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_portal_h676f5bafda40 = hxc_l_preparedPortal;
                              struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_tmp_load_result_n1007 = hxc_l_portal_h676f5bafda40;
                              hxc_l_gc_roots[483] = (const void *)hxc_l_tmp_load_result_n1007;
                              hxc_l_gc_roots[484] = (const void *)NULL;
                              bool hxc_l_tmp_short_circuit_result_n344 = hxc_l_tmp_load_result_n1007 != NULL;
                              if (hxc_l_tmp_load_result_n1007 != NULL)
                              {
                                hxc_l_gc_roots[485] = (const void *)hxc_l_portal_h676f5bafda40;
                                struct hxc_caxecraft_content_CampaignTransition *hxc_l_tmp_class_field_load_result_n1009 = (*hxc_l_portal_h676f5bafda40).hxc_transitionValue;
                                hxc_l_gc_roots[486] = (const void *)hxc_l_tmp_class_field_load_result_n1009;
                                if (hxc_l_tmp_class_field_load_result_n1009 == NULL)
                                {
                                  abort();
                                }
                                hxc_string hxc_l_tmp_class_field_load_result_n1010 = (*hxc_l_tmp_class_field_load_result_n1009).hxc_exit;
                                struct hxc_caxecraft_content_CampaignTransition *hxc_l_tmp_load_result_n1011 = hxc_l_transition_h0cd8f9195f1c;
                                hxc_l_gc_roots[487] = (const void *)hxc_l_tmp_load_result_n1011;
                                if (hxc_l_tmp_load_result_n1011 == NULL)
                                {
                                  abort();
                                }
                                hxc_string hxc_l_tmp_class_field_load_result_n1012 = (*hxc_l_tmp_load_result_n1011).hxc_exit;
                                bool hxc_l_tmp_string_equality_result_n345 = hxc_l_tmp_class_field_load_result_n1010.data == NULL || hxc_l_tmp_class_field_load_result_n1012.data == NULL ? hxc_l_tmp_class_field_load_result_n1010.data == hxc_l_tmp_class_field_load_result_n1012.data : hxc_l_tmp_class_field_load_result_n1010.byte_length == hxc_l_tmp_class_field_load_result_n1012.byte_length && (hxc_l_tmp_class_field_load_result_n1010.byte_length == 0 || memcmp(hxc_l_tmp_class_field_load_result_n1010.data, hxc_l_tmp_class_field_load_result_n1012.data, hxc_l_tmp_class_field_load_result_n1010.byte_length) == 0);
                                bool hxc_l_tmp_string_equality_result_result_n1014 = hxc_l_tmp_string_equality_result_n345;
                                bool hxc_l_tmp_short_circuit_result_n346 = hxc_l_tmp_string_equality_result_result_n1014;
                                if (hxc_l_tmp_string_equality_result_result_n1014)
                                {
                                  hxc_l_gc_roots[488] = (const void *)hxc_l_portal_h676f5bafda40;
                                  struct hxc_caxecraft_content_CampaignTransition *hxc_l_tmp_class_field_load_result_n1016 = (*hxc_l_portal_h676f5bafda40).hxc_transitionValue;
                                  hxc_l_gc_roots[489] = (const void *)hxc_l_tmp_class_field_load_result_n1016;
                                  if (hxc_l_tmp_class_field_load_result_n1016 == NULL)
                                  {
                                    abort();
                                  }
                                  hxc_string hxc_l_tmp_class_field_load_result_n1017 = (*hxc_l_tmp_class_field_load_result_n1016).hxc_sourceLevel;
                                  struct hxc_caxecraft_content_CampaignTransition *hxc_l_tmp_load_result_n1018 = hxc_l_transition_h0cd8f9195f1c;
                                  hxc_l_gc_roots[490] = (const void *)hxc_l_tmp_load_result_n1018;
                                  if (hxc_l_tmp_load_result_n1018 == NULL)
                                  {
                                    abort();
                                  }
                                  hxc_string hxc_l_tmp_class_field_load_result_n1019 = (*hxc_l_tmp_load_result_n1018).hxc_sourceLevel;
                                  bool hxc_l_tmp_string_equality_result_n347 = hxc_l_tmp_class_field_load_result_n1017.data == NULL || hxc_l_tmp_class_field_load_result_n1019.data == NULL ? hxc_l_tmp_class_field_load_result_n1017.data == hxc_l_tmp_class_field_load_result_n1019.data : hxc_l_tmp_class_field_load_result_n1017.byte_length == hxc_l_tmp_class_field_load_result_n1019.byte_length && (hxc_l_tmp_class_field_load_result_n1017.byte_length == 0 || memcmp(hxc_l_tmp_class_field_load_result_n1017.data, hxc_l_tmp_class_field_load_result_n1019.data, hxc_l_tmp_class_field_load_result_n1017.byte_length) == 0);
                                  hxc_l_tmp_short_circuit_result_n346 = hxc_l_tmp_string_equality_result_n347;
                                }
                                bool hxc_l_tmp_short_circuit_load_result_n1022 = hxc_l_tmp_short_circuit_result_n346;
                                bool hxc_l_tmp_short_circuit_result_n348 = hxc_l_tmp_short_circuit_load_result_n1022;
                                if (hxc_l_tmp_short_circuit_load_result_n1022)
                                {
                                  hxc_l_gc_roots[491] = (const void *)hxc_l_portal_h676f5bafda40;
                                  struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_class_field_load_result_n1024 = (*hxc_l_portal_h676f5bafda40).hxc_destinationValue;
                                  hxc_l_gc_roots[492] = (const void *)hxc_l_tmp_class_field_load_result_n1024;
                                  if (hxc_l_tmp_class_field_load_result_n1024 == NULL)
                                  {
                                    abort();
                                  }
                                  hxc_string hxc_l_tmp_class_field_load_result_n1025 = (*hxc_l_tmp_class_field_load_result_n1024).hxc_id;
                                  struct hxc_caxecraft_content_CampaignTransition *hxc_l_tmp_load_result_n1026 = hxc_l_transition_h0cd8f9195f1c;
                                  hxc_l_gc_roots[493] = (const void *)hxc_l_tmp_load_result_n1026;
                                  if (hxc_l_tmp_load_result_n1026 == NULL)
                                  {
                                    abort();
                                  }
                                  hxc_string hxc_l_tmp_class_field_load_result_n1027 = (*hxc_l_tmp_load_result_n1026).hxc_destinationLevel;
                                  bool hxc_l_tmp_string_equality_result_n349 = hxc_l_tmp_class_field_load_result_n1025.data == NULL || hxc_l_tmp_class_field_load_result_n1027.data == NULL ? hxc_l_tmp_class_field_load_result_n1025.data == hxc_l_tmp_class_field_load_result_n1027.data : hxc_l_tmp_class_field_load_result_n1025.byte_length == hxc_l_tmp_class_field_load_result_n1027.byte_length && (hxc_l_tmp_class_field_load_result_n1025.byte_length == 0 || memcmp(hxc_l_tmp_class_field_load_result_n1025.data, hxc_l_tmp_class_field_load_result_n1027.data, hxc_l_tmp_class_field_load_result_n1025.byte_length) == 0);
                                  hxc_l_tmp_short_circuit_result_n348 = hxc_l_tmp_string_equality_result_n349;
                                }
                                hxc_l_tmp_short_circuit_result_n344 = hxc_l_tmp_short_circuit_result_n348;
                              }
                              if (hxc_l_tmp_short_circuit_result_n344)
                              {
                                hxc_l_gc_roots[494] = (const void *)hxc_l_portal_h676f5bafda40;
                                hxc_l_pendingCampaignPortal = hxc_l_portal_h676f5bafda40;
                                hxc_l_gc_roots[495] = (const void *)NULL;
                                hxc_l_preparedPortal = NULL;
                              }
                              else
                              {
                                hxc_l_gc_roots[496] = (const void *)hxc_l_nextLevel;
                                hxc_l_pendingCampaignLevel = hxc_l_nextLevel;
                                struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n1034 = hxc_l_nextLevel;
                                hxc_l_gc_roots[497] = (const void *)hxc_l_tmp_load_result_n1034;
                                if (hxc_l_tmp_load_result_n1034 == NULL)
                                {
                                  abort();
                                }
                                hxc_string hxc_l_tmp_class_field_load_result_n1035 = (*hxc_l_tmp_load_result_n1034).hxc_id;
                                hxc_string hxc_l_tmp_string_assignment_replacement_owner_n350 = hxc_l_tmp_class_field_load_result_n1035;
                                if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n350) != HXC_STATUS_OK)
                                {
                                  abort();
                                }
                                hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n1036 = hxc_l_tmp_string_assignment_replacement_owner_n350;
                                if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
                                {
                                  abort();
                                }
                                hxc_l_pendingCampaignLabel = hxc_l_tmp_string_assignment_replacement_owned_load_result_n1036;
                                hxc_l_loadingFramePresented = false;
                                enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n1038 = hxc_caxecraft_app_AppScreen_beginLoading(hxc_l_screen);
                                hxc_l_screen = hxc_l_tmp_call_result_n1038;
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
                hxc_enum_147eda7c_destroy(&hxc_l_event_h72632d5dbd15);
                hxc_array_ce94fc36_element_destroy(NULL, &hxc_l_tmp_array_element_owner_n326);
              }
              struct hxc_optional_caxecraft_scenario_FlowTickResult hxc_l_tmp_load_result_n1039 = hxc_l_flow;
              if (!hxc_l_tmp_load_result_n1039.hxc_has_value)
              {
                abort();
              }
              hxc_string hxc_l_tmp_string_assignment_replacement_owner_n351 = hxc_l_tmp_load_result_n1039.hxc_value.hxc_activeObjective;
              if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n351) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n1042 = hxc_l_tmp_string_assignment_replacement_owner_n351;
              if (hxc_string_release(&hxc_l_currentObjectiveId) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_l_currentObjectiveId = hxc_l_tmp_string_assignment_replacement_owned_load_result_n1042;
              if (hxc_array_ref_release(hxc_l_g1_h1ecf24419fb8) != HXC_STATUS_OK)
              {
                abort();
              }
            }
          }
          if (hxc_l_gameTick.hxc_committed)
          {
            struct hxc_caxecraft_app_MotionHistory hxc_l_tmp_load_result_n1044 = hxc_l_motionHistory;
            struct hxc_caxecraft_app_MotionHistory hxc_l_tmp_call_result_n1046 = hxc_caxecraft_app_MotionInterpolation_advance(hxc_l_tmp_load_result_n1044, hxc_l_character.hxc_body);
            hxc_l_motionHistory = hxc_l_tmp_call_result_n1046;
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
              int32_t hxc_l_tmp_load_result_n1050 = hxc_l_pickupIndex;
              struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1051 = hxc_l_levelView_h37960af8bef4;
              hxc_l_gc_roots[498] = (const void *)hxc_l_tmp_load_result_n1051;
              if (hxc_l_tmp_load_result_n1051 == NULL)
              {
                abort();
              }
              struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n1052 = (*hxc_l_tmp_load_result_n1051).hxc_items;
              int32_t hxc_l_tmp_array_length_result_n1053;
              if (hxc_array_ref_length(hxc_l_tmp_class_field_load_result_n1052, &hxc_l_tmp_array_length_result_n1053) != HXC_STATUS_OK)
              {
                abort();
              }
              if (!(hxc_l_tmp_load_result_n1050 < hxc_l_tmp_array_length_result_n1053))
              {
                break;
              }
              struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1054 = hxc_l_levelView_h37960af8bef4;
              hxc_l_gc_roots[499] = (const void *)hxc_l_tmp_load_result_n1054;
              if (hxc_l_tmp_load_result_n1054 == NULL)
              {
                abort();
              }
              struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n1055 = (*hxc_l_tmp_load_result_n1054).hxc_items;
              struct hxc_caxecraft_app_LoadedWorldItem hxc_l_tmp_array_get_result_n1057;
              if (hxc_array_ref_get_copy(hxc_l_tmp_class_field_load_result_n1055, (size_t)hxc_l_pickupIndex, &hxc_l_tmp_array_get_result_n1057) != HXC_STATUS_OK)
              {
                abort();
              }
              struct hxc_caxecraft_app_LoadedWorldItem hxc_l_loadedItem = hxc_l_tmp_array_get_result_n1057;
              struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1058 = hxc_l_session;
              hxc_l_gc_roots[500] = (const void *)hxc_l_tmp_load_result_n1058;
              if (hxc_l_tmp_load_result_n1058 == NULL)
              {
                abort();
              }
              bool hxc_l_tmp_instance_call_result_n1060 = hxc_caxecraft_domain_GameSession_authoredItemIsActive(hxc_l_tmp_load_result_n1058, hxc_l_pickupIndex);
              bool hxc_l_tmp_short_circuit_result_n354 = hxc_l_tmp_instance_call_result_n1060;
              if (hxc_l_tmp_instance_call_result_n1060)
              {
                double hxc_l_tmp_record_field_load_result_n1061 = hxc_l_character.hxc_body.hxc_x;
                double hxc_l_tmp_record_field_load_result_n1062 = hxc_l_character.hxc_body.hxc_y;
                double hxc_l_tmp_record_field_load_result_n1063 = hxc_l_character.hxc_body.hxc_z;
                int32_t hxc_l_tmp_record_field_load_result_n1064 = hxc_l_loadedItem.hxc_xMilli;
                int32_t hxc_l_tmp_record_field_load_result_n1065 = hxc_l_loadedItem.hxc_yMilli;
                bool hxc_l_tmp_call_result_n1067 = hxc_caxecraft_gameplay_WorldItemPickup_isInRange(hxc_l_tmp_record_field_load_result_n1061, hxc_l_tmp_record_field_load_result_n1062, hxc_l_tmp_record_field_load_result_n1063, hxc_l_tmp_record_field_load_result_n1064, hxc_l_tmp_record_field_load_result_n1065, hxc_l_loadedItem.hxc_zMilli);
                hxc_l_tmp_short_circuit_result_n354 = hxc_l_tmp_call_result_n1067;
              }
              if (hxc_l_tmp_short_circuit_result_n354)
              {
                int32_t hxc_l_itemCode = hxc_l_loadedItem.hxc_storageCode;
                struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n1070 = hxc_l_contentRegistry;
                hxc_l_gc_roots[501] = (const void *)hxc_l_tmp_load_result_n1070;
                if (hxc_l_tmp_load_result_n1070 == NULL)
                {
                  abort();
                }
                enum hxc_caxecraft_content_RuntimeItemUseProfile hxc_l_tmp_instance_call_result_n1072 = hxc_caxecraft_content_RuntimeContentRegistry_itemUseProfile(hxc_l_tmp_load_result_n1070, hxc_l_itemCode);
                bool hxc_l_tmp_short_circuit_result_n356 = hxc_l_tmp_instance_call_result_n1072 == hxc_caxecraft_content_RuntimeItemUseProfile_EquipAquatic;
                if (hxc_l_tmp_instance_call_result_n1072 == hxc_caxecraft_content_RuntimeItemUseProfile_EquipAquatic)
                {
                  struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n1074 = hxc_l_contentRegistry;
                  hxc_l_gc_roots[502] = (const void *)hxc_l_tmp_load_result_n1074;
                  if (hxc_l_tmp_load_result_n1074 == NULL)
                  {
                    abort();
                  }
                  bool hxc_l_tmp_instance_call_result_n1076 = hxc_caxecraft_content_RuntimeContentRegistry_itemProvidesAquaticProfile(hxc_l_tmp_load_result_n1074, hxc_l_itemCode);
                  hxc_l_tmp_short_circuit_result_n356 = hxc_l_tmp_instance_call_result_n1076;
                }
                if (hxc_l_tmp_short_circuit_result_n356)
                {
                  struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n1078 = hxc_l_contentRegistry;
                  hxc_l_gc_roots[503] = (const void *)hxc_l_tmp_load_result_n1078;
                  if (hxc_l_tmp_load_result_n1078 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_domain_AquaticProfile hxc_l_tmp_instance_call_result_n1080 = hxc_caxecraft_content_RuntimeContentRegistry_itemAquaticProfile(hxc_l_tmp_load_result_n1078, hxc_l_itemCode);
                  struct hxc_caxecraft_domain_AquaticProfile hxc_l_replacement = hxc_l_tmp_instance_call_result_n1080;
                  struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1081 = hxc_l_session;
                  hxc_l_gc_roots[504] = (const void *)hxc_l_tmp_load_result_n1081;
                  if (hxc_l_tmp_load_result_n1081 == NULL)
                  {
                    abort();
                  }
                  int32_t hxc_l_tmp_load_result_n1082 = hxc_l_pickupIndex;
                  struct hxc_caxecraft_domain_AuthoredAquaticEquipmentResult hxc_l_tmp_instance_call_result_n1084 = hxc_caxecraft_domain_GameSession_collectAuthoredAquaticEquipment(hxc_l_tmp_load_result_n1081, hxc_l_tmp_load_result_n1082, hxc_l_replacement);
                  struct hxc_caxecraft_domain_AuthoredAquaticEquipmentResult hxc_l_equipment = hxc_l_tmp_instance_call_result_n1084;
                  hxc_l_character = hxc_l_equipment.hxc_character;
                  if (!hxc_l_equipment.hxc_resolved)
                  {
                    hxc_l_quit = true;
                  }
                  else
                  {
                    if (hxc_l_equipment.hxc_collected)
                    {
                      hxc_l_aquaticEquipmentCode = hxc_l_itemCode;
                      hxc_l_aquaticEquipmentFrames = 120;
                    }
                  }
                }
                else
                {
                  struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n1089 = hxc_l_contentRegistry;
                  hxc_l_gc_roots[505] = (const void *)hxc_l_tmp_load_result_n1089;
                  struct hxc_optional_caxecraft_gameplay_ItemKind hxc_l_tmp_call_result_n1091 = hxc_caxecraft_app_RuntimeInventoryBinding_inventoryKindForRuntimeItem(hxc_l_tmp_load_result_n1089, hxc_l_itemCode);
                  struct hxc_optional_caxecraft_gameplay_ItemKind hxc_l_inventoryKind = hxc_l_tmp_call_result_n1091;
                  if (hxc_l_inventoryKind.hxc_has_value)
                  {
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1093 = hxc_l_session;
                    hxc_l_gc_roots[506] = (const void *)hxc_l_tmp_load_result_n1093;
                    if (hxc_l_tmp_load_result_n1093 == NULL)
                    {
                      abort();
                    }
                    int32_t hxc_l_tmp_load_result_n1094 = hxc_l_pickupIndex;
                    struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_load_result_n1095 = hxc_l_inventory;
                    struct hxc_optional_caxecraft_gameplay_ItemKind hxc_l_tmp_load_result_n1096 = hxc_l_inventoryKind;
                    if (!hxc_l_tmp_load_result_n1096.hxc_has_value)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_domain_AuthoredInventoryItemResult hxc_l_tmp_instance_call_result_n1099 = hxc_caxecraft_domain_GameSession_collectAuthoredInventoryItem(hxc_l_tmp_load_result_n1093, hxc_l_tmp_load_result_n1094, hxc_l_tmp_load_result_n1095, hxc_l_tmp_load_result_n1096.hxc_value, hxc_l_loadedItem.hxc_quantity);
                    struct hxc_caxecraft_domain_AuthoredInventoryItemResult hxc_l_pickup = hxc_l_tmp_instance_call_result_n1099;
                    hxc_l_inventory = hxc_l_pickup.hxc_inventory;
                    if (!hxc_l_pickup.hxc_resolved)
                    {
                      hxc_l_quit = true;
                    }
                  }
                }
              }
              hxc_l_pickupIndex = hxc_i32_add_wrapping(hxc_l_pickupIndex, 1);
            }
          }
          if (hxc_l_selectedMode == 1)
          {
            if (hxc_l_character.hxc_vitals.hxc_health > 0)
            {
              struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1105 = hxc_l_session;
              hxc_l_gc_roots[507] = (const void *)hxc_l_tmp_load_result_n1105;
              if (hxc_l_tmp_load_result_n1105 == NULL)
              {
                abort();
              }
              int32_t hxc_l_tmp_record_field_load_result_n1106 = hxc_l_gameTick.hxc_tickIndex;
              struct hxc_caxecraft_domain_ActorControllerTickResult hxc_l_tmp_instance_call_result_n1108 = hxc_caxecraft_domain_GameSession_stepAuthoredActorControllers(hxc_l_tmp_load_result_n1105, hxc_l_tmp_record_field_load_result_n1106, hxc_l_damagePolicy);
              struct hxc_caxecraft_domain_ActorControllerTickResult hxc_l_actorTick = hxc_l_tmp_instance_call_result_n1108;
              switch (hxc_l_actorTick.hxc_status.hxc_tag) {
                case hxc_caxecraft_domain_ActorControllerTickStatus_ControllersAdvanced:
                  {
                    hxc_l_availableInteractionPrompt = hxc_caxecraft_app_InteractionPrompt_NoInteractionPrompt;
                    int32_t hxc_l_g_h2b4cd9141501 = 0;
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1111 = hxc_l_session;
                    hxc_l_gc_roots[513] = (const void *)hxc_l_tmp_load_result_n1111;
                    if (hxc_l_tmp_load_result_n1111 == NULL)
                    {
                      abort();
                    }
                    struct hxc_array_ref *hxc_l_tmp_instance_call_result_n1112 = hxc_caxecraft_domain_GameSession_actorControllerEventSnapshots(hxc_l_tmp_load_result_n1111);
                    hxc_l_g1_h25bb72a6cb0e = hxc_l_tmp_instance_call_result_n1112;
                    while (1)
                    {
                      int32_t hxc_l_tmp_load_result_n1113 = hxc_l_g_h2b4cd9141501;
                      int32_t hxc_l_tmp_array_length_result_n1115;
                      if (hxc_array_ref_length(hxc_l_g1_h25bb72a6cb0e, &hxc_l_tmp_array_length_result_n1115) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      if (!(hxc_l_tmp_load_result_n1113 < hxc_l_tmp_array_length_result_n1115))
                      {
                        break;
                      }
                      struct hxc_array_ref *hxc_l_tmp_load_result_n1116 = hxc_l_g1_h25bb72a6cb0e;
                      struct hxc_caxecraft_domain_ActorControllerEvent hxc_l_tmp_array_get_result_n1118;
                      if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n1116, (size_t)hxc_l_g_h2b4cd9141501, &hxc_l_tmp_array_get_result_n1118) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_l_tmp_array_element_owner_n365 = hxc_l_tmp_array_get_result_n1118;
                      hxc_l_event_h40f20783c361 = hxc_l_tmp_array_element_owner_n365;
                      if (hxc_enum_8b2a26b8_retain(&hxc_l_event_h40f20783c361) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      hxc_l_g_h2b4cd9141501 = hxc_i32_add_wrapping(hxc_l_g_h2b4cd9141501, 1);
                      switch (hxc_l_event_h40f20783c361.hxc_tag) {
                        case hxc_caxecraft_domain_ActorControllerEvent_NoControllerEvent:
                          {
                            break;
                          }
                        case hxc_caxecraft_domain_ActorControllerEvent_InteractionAvailable:
                          {
                            if (hxc_l_event_h40f20783c361.hxc_tag != hxc_caxecraft_domain_ActorControllerEvent_InteractionAvailable)
                            {
                              abort();
                            }
                            int32_t hxc_l_tmp_enum_payload_project_n1123 = hxc_l_event_h40f20783c361.hxc_payload.hxc_InteractionAvailable.hxc_characterId;
                            int32_t hxc_l_source_h7235537c65da = hxc_l_tmp_enum_payload_project_n1123;
                            struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1124 = hxc_l_levelView_h37960af8bef4;
                            hxc_l_gc_roots[514] = (const void *)hxc_l_tmp_load_result_n1124;
                            if (hxc_l_tmp_load_result_n1124 == NULL)
                            {
                              abort();
                            }
                            bool hxc_l_tmp_instance_call_result_n1126 = hxc_caxecraft_app_PlayableLevelView_hasDialogueActor(hxc_l_tmp_load_result_n1124, hxc_l_source_h7235537c65da);
                            if (hxc_l_tmp_instance_call_result_n1126)
                            {
                              hxc_l_availableInteractionPrompt = hxc_caxecraft_app_InteractionPrompt_TalkInteractionPrompt;
                            }
                            break;
                          }
                        case hxc_caxecraft_domain_ActorControllerEvent_LocalPlayerAttack:
                          {
                            if (hxc_l_event_h40f20783c361.hxc_tag != hxc_caxecraft_domain_ActorControllerEvent_LocalPlayerAttack)
                            {
                              abort();
                            }
                            int32_t hxc_l_tmp_enum_payload_project_n1129 = hxc_l_event_h40f20783c361.hxc_payload.hxc_LocalPlayerAttack.hxc_characterId;
                            int32_t hxc_l_source_h4224266f3e8a = hxc_l_tmp_enum_payload_project_n1129;
                            struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1130 = hxc_l_levelView_h37960af8bef4;
                            hxc_l_gc_roots[515] = (const void *)hxc_l_tmp_load_result_n1130;
                            if (hxc_l_tmp_load_result_n1130 == NULL)
                            {
                              abort();
                            }
                            bool hxc_l_tmp_instance_call_result_n1132 = hxc_caxecraft_app_PlayableLevelView_hasEnemyActor(hxc_l_tmp_load_result_n1130, hxc_l_source_h4224266f3e8a);
                            if (hxc_l_tmp_instance_call_result_n1132)
                            {
                              hxc_l_enemyAttackFrames = 120;
                            }
                            break;
                          }
                        case hxc_caxecraft_domain_ActorControllerEvent_DropRequested:
                          {
                            if (hxc_l_event_h40f20783c361.hxc_tag != hxc_caxecraft_domain_ActorControllerEvent_DropRequested)
                            {
                              abort();
                            }
                            int32_t hxc_l_tmp_enum_payload_project_n1134 = hxc_l_event_h40f20783c361.hxc_payload.hxc_DropRequested.hxc_characterId;
                            int32_t hxc_l_source_hc70514a0262e = hxc_l_tmp_enum_payload_project_n1134;
                            if (hxc_l_event_h40f20783c361.hxc_tag != hxc_caxecraft_domain_ActorControllerEvent_DropRequested)
                            {
                              abort();
                            }
                            hxc_string hxc_l_tmp_enum_payload_project_n1136 = hxc_l_event_h40f20783c361.hxc_payload.hxc_DropRequested.hxc_drop;
                            hxc_l_drop_h789188a22acd = hxc_l_tmp_enum_payload_project_n1136;
                            if (hxc_string_retain(hxc_l_drop_h789188a22acd) != HXC_STATUS_OK)
                            {
                              abort();
                            }
                            struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n1137 = hxc_l_contentRegistry;
                            hxc_l_gc_roots[516] = (const void *)hxc_l_tmp_load_result_n1137;
                            if (hxc_l_tmp_load_result_n1137 == NULL)
                            {
                              abort();
                            }
                            int32_t hxc_l_tmp_instance_call_result_n1139 = hxc_caxecraft_content_RuntimeContentRegistry_dropQuantityById(hxc_l_tmp_load_result_n1137, hxc_l_drop_h789188a22acd);
                            int32_t hxc_l_quantity = hxc_l_tmp_instance_call_result_n1139;
                            struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1140 = hxc_l_session;
                            hxc_l_gc_roots[517] = (const void *)hxc_l_tmp_load_result_n1140;
                            if (hxc_l_tmp_load_result_n1140 == NULL)
                            {
                              abort();
                            }
                            struct hxc_caxecraft_domain_Character hxc_l_tmp_instance_call_result_n1142 = hxc_caxecraft_domain_GameSession_readCharacter(hxc_l_tmp_load_result_n1140, hxc_l_source_hc70514a0262e);
                            struct hxc_caxecraft_domain_Character hxc_l_defeatedActor = hxc_l_tmp_instance_call_result_n1142;
                            int32_t hxc_l_tmp_load_result_n1143 = hxc_l_quantity;
                            bool hxc_l_tmp_short_circuit_result_n372 = hxc_l_tmp_load_result_n1143 <= 0;
                            if (!(hxc_l_tmp_load_result_n1143 <= 0))
                            {
                              hxc_l_tmp_short_circuit_result_n372 = hxc_l_defeatedActor.hxc_id <= 0;
                            }
                            if (hxc_l_tmp_short_circuit_result_n372)
                            {
                              hxc_l_quit = true;
                            }
                            else
                            {
                              struct hxc_array_ref *hxc_l_tmp_load_result_n1146 = hxc_l_berryDrops;
                              struct hxc_caxecraft_domain_Character hxc_l_tmp_load_result_n1147 = hxc_l_defeatedActor;
                              struct hxc_caxecraft_gameplay_BerryDropState hxc_l_tmp_call_result_n1149 = hxc_caxecraft_gameplay_BerryDrop_fromDefeatedCharacter(hxc_l_tmp_load_result_n1147, hxc_l_quantity);
                              struct hxc_array_ref *hxc_l_tmp_call_result_n1150 = hxc_caxecraft_gameplay_BerryDrop_withDrop(hxc_l_tmp_load_result_n1146, hxc_l_tmp_call_result_n1149);
                              if (hxc_array_ref_release(hxc_l_berryDrops) != HXC_STATUS_OK)
                              {
                                abort();
                              }
                              hxc_l_berryDrops = hxc_l_tmp_call_result_n1150;
                              hxc_l_enemyDefeatedFrames = 120;
                            }
                            if (hxc_string_release(&hxc_l_drop_h789188a22acd) != HXC_STATUS_OK)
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
                      hxc_enum_8b2a26b8_destroy(&hxc_l_event_h40f20783c361);
                      hxc_array_43e9f8ca_element_destroy(NULL, &hxc_l_tmp_array_element_owner_n365);
                    }
                    if (hxc_array_ref_release(hxc_l_g1_h25bb72a6cb0e) != HXC_STATUS_OK)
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
            struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1151 = hxc_l_session;
            hxc_l_gc_roots[508] = (const void *)hxc_l_tmp_load_result_n1151;
            if (hxc_l_tmp_load_result_n1151 == NULL)
            {
              abort();
            }
            struct hxc_array_ref *hxc_l_tmp_instance_call_result_n1152 = hxc_caxecraft_domain_GameSession_actorControllerStateSnapshots(hxc_l_tmp_load_result_n1151);
            hxc_l_actorPhases = hxc_l_tmp_instance_call_result_n1152;
            struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1153 = hxc_l_session;
            hxc_l_gc_roots[509] = (const void *)hxc_l_tmp_load_result_n1153;
            struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1154 = hxc_l_levelView_h37960af8bef4;
            hxc_l_gc_roots[510] = (const void *)hxc_l_tmp_load_result_n1154;
            struct hxc_array_ref *hxc_l_tmp_call_result_n1156 = hxc_caxecraft_app_EnemyRoster_observeEnemies(hxc_l_tmp_load_result_n1153, hxc_l_tmp_load_result_n1154, hxc_l_actorPhases);
            hxc_l_tickEnemies = hxc_l_tmp_call_result_n1156;
            struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1157 = hxc_l_session;
            hxc_l_gc_roots[511] = (const void *)hxc_l_tmp_load_result_n1157;
            struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1158 = hxc_l_levelView_h37960af8bef4;
            hxc_l_gc_roots[512] = (const void *)hxc_l_tmp_load_result_n1158;
            bool hxc_l_tmp_call_result_n1160 = hxc_caxecraft_app_CaxecraftApp_dialogueActorsAreValid(hxc_l_tmp_load_result_n1157, hxc_l_tmp_load_result_n1158, hxc_l_actorPhases);
            bool hxc_l_tmp_short_circuit_result_n375 = !hxc_l_tmp_call_result_n1160;
            if (!!hxc_l_tmp_call_result_n1160)
            {
              bool hxc_l_tmp_array_reference_equality_result_n376 = hxc_l_tickEnemies == NULL;
              hxc_l_tmp_short_circuit_result_n375 = hxc_l_tmp_array_reference_equality_result_n376;
            }
            if (hxc_l_tmp_short_circuit_result_n375)
            {
              hxc_l_quit = true;
            }
            bool hxc_l_tmp_array_reference_equality_result_n377 = hxc_l_tickEnemies == NULL;
            bool hxc_l_tmp_array_reference_equality_result_result_n1165 = hxc_l_tmp_array_reference_equality_result_n377;
            struct hxc_array_ref *hxc_l_tmp_conditional_managed_result_n378 = { 0 };
            if (hxc_l_tmp_array_reference_equality_result_result_n1165)
            {
              struct hxc_array_ref *hxc_l_tmp_array_create_result_n1166 = NULL;
              if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(struct hxc_caxecraft_app_EnemyObservation), _Alignof(struct hxc_caxecraft_app_EnemyObservation), NULL, hxc_array_d2712f07_element_copy, hxc_array_d2712f07_element_assign, hxc_array_d2712f07_element_destroy }, &hxc_l_tmp_array_create_result_n1166) != HXC_STATUS_OK)
              {
                abort();
              }
              (void)hxc_l_tmp_array_create_result_n1166;
              hxc_l_tmp_conditional_managed_result_n378 = hxc_l_tmp_array_create_result_n1166;
            }
            else
            {
              (void)hxc_l_tickEnemies;
              hxc_l_tmp_conditional_managed_result_n378 = hxc_l_tickEnemies;
              if (hxc_array_ref_retain(hxc_l_tmp_conditional_managed_result_n378) != HXC_STATUS_OK)
              {
                abort();
              }
            }
            struct hxc_array_ref *hxc_l_tmp_conditional_managed_move_result_n1168 = hxc_l_tmp_conditional_managed_result_n378;
            if (hxc_array_ref_release(hxc_l_enemies) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_enemies = hxc_l_tmp_conditional_managed_move_result_n1168;
            struct hxc_caxecraft_gameplay_SwordCombatState hxc_l_tmp_call_result_n1170 = hxc_caxecraft_gameplay_SwordCombat_step(hxc_l_swordCombat);
            hxc_l_swordCombat = hxc_l_tmp_call_result_n1170;
            bool hxc_l_tmp_load_result_n1171 = hxc_l_swordQueued;
            bool hxc_l_tmp_short_circuit_result_n379 = hxc_l_tmp_load_result_n1171;
            if (hxc_l_tmp_load_result_n1171)
            {
              hxc_l_tmp_short_circuit_result_n379 = !hxc_l_conversation.hxc_has_value;
            }
            if (hxc_l_tmp_short_circuit_result_n379)
            {
              struct hxc_caxecraft_gameplay_SwordCombatState hxc_l_tmp_load_result_n1174 = hxc_l_swordCombat;
              struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_load_result_n1175 = hxc_l_inventory;
              struct hxc_caxecraft_domain_VitalsState hxc_l_tmp_record_field_load_result_n1176 = hxc_l_character.hxc_vitals;
              struct hxc_array_ref *hxc_l_tmp_call_result_n1178 = hxc_caxecraft_app_EnemyRoster_enemyCharacters(hxc_l_enemies);
              hxc_l_tmp_static_call_argument_3_owner_n381 = hxc_l_tmp_call_result_n1178;
              struct hxc_array_ref *hxc_l_tmp_static_call_argument_3_borrow_result_n1179 = hxc_l_tmp_static_call_argument_3_owner_n381;
              double hxc_l_tmp_record_field_load_result_n1180 = hxc_l_character.hxc_body.hxc_x;
              double hxc_l_tmp_record_field_load_result_n1181 = hxc_l_character.hxc_body.hxc_z;
              double hxc_l_tmp_load_result_n1182 = hxc_l_lookX;
              struct hxc_caxecraft_gameplay_SwordStrike hxc_l_tmp_call_result_n1184 = hxc_caxecraft_gameplay_SwordCombat_decideAmong(hxc_l_tmp_load_result_n1174, hxc_l_tmp_load_result_n1175, hxc_l_tmp_record_field_load_result_n1176, hxc_l_tmp_static_call_argument_3_borrow_result_n1179, hxc_l_tmp_record_field_load_result_n1180, hxc_l_tmp_record_field_load_result_n1181, hxc_l_tmp_load_result_n1182, hxc_l_lookZ);
              struct hxc_caxecraft_gameplay_SwordStrike hxc_l_swordStrike = hxc_l_tmp_call_result_n1184;
              switch (hxc_l_swordStrike.hxc_tag) {
                case hxc_caxecraft_gameplay_SwordStrike_Struck:
                  {
                    if (hxc_l_swordStrike.hxc_tag != hxc_caxecraft_gameplay_SwordStrike_Struck)
                    {
                      abort();
                    }
                    int32_t hxc_l_tmp_enum_payload_project_n1187 = hxc_l_swordStrike.hxc_payload.hxc_Struck.hxc_targetIndex;
                    int32_t hxc_l_targetIndex = hxc_l_tmp_enum_payload_project_n1187;
                    struct hxc_array_ref *hxc_l_tmp_load_result_n1188 = hxc_l_enemies;
                    struct hxc_caxecraft_app_EnemyObservation hxc_l_tmp_array_get_result_n1190;
                    if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n1188, (size_t)hxc_l_targetIndex, &hxc_l_tmp_array_get_result_n1190) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    hxc_l_tmp_array_element_owner_n384 = hxc_l_tmp_array_get_result_n1190;
                    int32_t hxc_l_struckEnemyId = hxc_l_tmp_array_element_owner_n384.hxc_entityId;
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1193 = hxc_l_session;
                    hxc_l_gc_roots[518] = (const void *)hxc_l_tmp_load_result_n1193;
                    if (hxc_l_tmp_load_result_n1193 == NULL)
                    {
                      abort();
                    }
                    bool hxc_l_tmp_instance_call_result_n1195 = hxc_caxecraft_domain_GameSession_characterAcceptsMeleeDamage(hxc_l_tmp_load_result_n1193, hxc_l_struckEnemyId);
                    if (hxc_l_tmp_instance_call_result_n1195)
                    {
                      hxc_l_gc_roots[519] = (const void *)hxc_l_contentRegistry;
                      hxc_string hxc_l_tmp_call_result_n1198 = hxc_caxecraft_app_RuntimeInventoryBinding_runtimeItemContentIdForInventoryKind(hxc_l_contentRegistry, hxc_caxecraft_gameplay_ItemKind_CopperSword);
                      hxc_l_swordItemType = hxc_l_tmp_call_result_n1198;
                      bool hxc_l_tmp_string_null_equality_result_n387 = hxc_l_swordItemType.data == NULL;
                      bool hxc_l_tmp_string_null_equality_result_result_n1200 = hxc_l_tmp_string_null_equality_result_n387;
                      struct hxc_optional_caxecraft_domain_CharacterDamageResult hxc_l_tmp_conditional_result_n388 = (struct hxc_optional_caxecraft_domain_CharacterDamageResult){ .hxc_has_value = false };
                      if (hxc_l_tmp_string_null_equality_result_result_n1200)
                      {
                        hxc_l_tmp_conditional_result_n388 = (struct hxc_optional_caxecraft_domain_CharacterDamageResult){ .hxc_has_value = false };
                      }
                      else
                      {
                        struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1201 = hxc_l_session;
                        hxc_l_gc_roots[520] = (const void *)hxc_l_tmp_load_result_n1201;
                        if (hxc_l_tmp_load_result_n1201 == NULL)
                        {
                          abort();
                        }
                        int32_t hxc_l_tmp_load_result_n1202 = hxc_l_struckEnemyId;
                        hxc_string hxc_l_tmp_enum_payload_0_owner_n389 = hxc_l_swordItemType;
                        if (hxc_string_retain(hxc_l_tmp_enum_payload_0_owner_n389) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        hxc_l_tmp_instance_call_argument_0_owner_n390 = (struct hxc_caxecraft_domain_CharacterDamageCommand){ .hxc_amount = 1, .hxc_cause = (struct hxc_caxecraft_domain_CharacterDamageCause){ .hxc_tag = hxc_caxecraft_domain_CharacterDamageCause_LocalPlayerItem, .hxc_payload.hxc_LocalPlayerItem.hxc_itemType = hxc_l_tmp_enum_payload_0_owner_n389 }, .hxc_target = hxc_l_tmp_load_result_n1202 };
                        struct hxc_caxecraft_domain_CharacterDamageResult hxc_l_tmp_instance_call_result_n1208 = hxc_caxecraft_domain_GameSession_damageCharacter(hxc_l_tmp_load_result_n1201, hxc_l_tmp_instance_call_argument_0_owner_n390);
                        hxc_l_tmp_conditional_result_n388 = (struct hxc_optional_caxecraft_domain_CharacterDamageResult){ .hxc_has_value = true, .hxc_value = hxc_l_tmp_instance_call_result_n1208 };
                        hxc_record_d86f2bdc_destroy(&hxc_l_tmp_instance_call_argument_0_owner_n390);
                      }
                      struct hxc_optional_caxecraft_domain_CharacterDamageResult hxc_l_damage = hxc_l_tmp_conditional_result_n388;
                      struct hxc_optional_caxecraft_domain_CharacterDamageResult hxc_l_tmp_load_result_n1211 = hxc_l_damage;
                      bool hxc_l_tmp_short_circuit_result_n391 = !hxc_l_tmp_load_result_n1211.hxc_has_value;
                      if (!!hxc_l_tmp_load_result_n1211.hxc_has_value)
                      {
                        struct hxc_optional_caxecraft_domain_CharacterDamageResult hxc_l_tmp_load_result_n1212 = hxc_l_damage;
                        if (!hxc_l_tmp_load_result_n1212.hxc_has_value)
                        {
                          abort();
                        }
                        hxc_l_tmp_short_circuit_result_n391 = !hxc_l_tmp_load_result_n1212.hxc_value.hxc_resolved;
                      }
                      if (hxc_l_tmp_short_circuit_result_n391)
                      {
                        hxc_l_quit = true;
                      }
                      else
                      {
                        struct hxc_optional_caxecraft_domain_CharacterDamageResult hxc_l_tmp_load_result_n1216 = hxc_l_damage;
                        if (!hxc_l_tmp_load_result_n1216.hxc_has_value)
                        {
                          abort();
                        }
                        if (hxc_l_tmp_load_result_n1216.hxc_value.hxc_damageApplied > 0)
                        {
                          hxc_l_strikeHitFrames = 16;
                        }
                      }
                      if (hxc_string_release(&hxc_l_swordItemType) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                    }
                    hxc_array_d2712f07_element_destroy(NULL, &hxc_l_tmp_array_element_owner_n384);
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
              int32_t hxc_l_tmp_call_result_n1220 = hxc_caxecraft_gameplay_SwordCombat_strikeDecision(hxc_l_swordStrike);
              struct hxc_caxecraft_gameplay_SwordCombatState hxc_l_tmp_call_result_n1222 = hxc_caxecraft_gameplay_SwordCombat_after(hxc_l_tmp_call_result_n1220, hxc_l_swordCombat);
              hxc_l_swordCombat = hxc_l_tmp_call_result_n1222;
              hxc_l_swordQueued = false;
              if (hxc_array_ref_release(hxc_l_tmp_static_call_argument_3_owner_n381) != HXC_STATUS_OK)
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
          hxc_record_a5e9158f_destroy(&hxc_l_gameTick);
        }
        struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1224 = hxc_l_session;
        hxc_l_gc_roots[461] = (const void *)hxc_l_tmp_load_result_n1224;
        if (hxc_l_tmp_load_result_n1224 == NULL)
        {
          abort();
        }
        struct hxc_caxecraft_domain_CharacterBody hxc_l_tmp_record_field_load_result_n1226 = hxc_l_character.hxc_body;
        double hxc_l_tmp_load_result_n1227 = hxc_l_lookX;
        double hxc_l_tmp_load_result_n1228 = hxc_l_lookY;
        struct hxc_caxecraft_domain_PlayerCameraView hxc_l_tmp_instance_call_result_n1230 = hxc_caxecraft_domain_GameSession_playerCamera(hxc_l_tmp_load_result_n1224, hxc_caxecraft_domain_PlayerCameraMode_FirstPerson, hxc_l_tmp_record_field_load_result_n1226, hxc_l_tmp_load_result_n1227, hxc_l_tmp_load_result_n1228, hxc_l_lookZ);
        struct hxc_caxecraft_domain_PlayerCameraView hxc_l_interactionView = hxc_l_tmp_instance_call_result_n1230;
        struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1231 = hxc_l_session;
        hxc_l_gc_roots[462] = (const void *)hxc_l_tmp_load_result_n1231;
        if (hxc_l_tmp_load_result_n1231 == NULL)
        {
          abort();
        }
        size_t hxc_l_tmp_length_n1233;
        const uint8_t *hxc_l_tmp_instance_call_result_n1232 = hxc_caxecraft_domain_GameSession_worldView(hxc_l_tmp_load_result_n1231, &hxc_l_tmp_length_n1233);
        double hxc_l_tmp_record_field_load_result_n1234 = hxc_l_interactionView.hxc_interactionOriginX;
        double hxc_l_tmp_record_field_load_result_n1235 = hxc_l_interactionView.hxc_interactionOriginY;
        double hxc_l_tmp_record_field_load_result_n1236 = hxc_l_interactionView.hxc_interactionOriginZ;
        double hxc_l_tmp_record_field_load_result_n1237 = hxc_l_interactionView.hxc_interactionDirectionX;
        double hxc_l_tmp_record_field_load_result_n1238 = hxc_l_interactionView.hxc_interactionDirectionY;
        struct hxc_caxecraft_domain_RaycastHit hxc_l_tmp_call_result_n1240 = hxc_caxecraft_domain_VoxelRaycast_trace(hxc_l_tmp_instance_call_result_n1232, hxc_l_tmp_length_n1233, hxc_l_tmp_record_field_load_result_n1234, hxc_l_tmp_record_field_load_result_n1235, hxc_l_tmp_record_field_load_result_n1236, hxc_l_tmp_record_field_load_result_n1237, hxc_l_tmp_record_field_load_result_n1238, hxc_l_interactionView.hxc_interactionDirectionZ, 7.0);
        struct hxc_caxecraft_domain_RaycastHit hxc_l_hit = hxc_l_tmp_call_result_n1240;
        bool hxc_l_tmp_call_result_n1242 = hxc_caxecraft_app_AppScreen_capturesPointer(hxc_l_screen);
        bool hxc_l_tmp_short_circuit_result_n394 = hxc_l_tmp_call_result_n1242;
        if (hxc_l_tmp_call_result_n1242)
        {
          hxc_l_tmp_short_circuit_result_n394 = !hxc_l_conversation.hxc_has_value;
        }
        bool hxc_l_tmp_short_circuit_load_result_n1244 = hxc_l_tmp_short_circuit_result_n394;
        bool hxc_l_tmp_short_circuit_result_n395 = hxc_l_tmp_short_circuit_load_result_n1244;
        if (hxc_l_tmp_short_circuit_load_result_n1244)
        {
          hxc_l_tmp_short_circuit_result_n395 = !hxc_l_conversationOwnedInput;
        }
        bool hxc_l_tmp_short_circuit_load_result_n1246 = hxc_l_tmp_short_circuit_result_n395;
        bool hxc_l_tmp_short_circuit_result_n396 = hxc_l_tmp_short_circuit_load_result_n1246;
        if (hxc_l_tmp_short_circuit_load_result_n1246)
        {
          hxc_l_tmp_short_circuit_result_n396 = !hxc_l_recapturedThisFrame;
        }
        bool hxc_l_tmp_short_circuit_load_result_n1248 = hxc_l_tmp_short_circuit_result_n396;
        bool hxc_l_tmp_short_circuit_result_n397 = hxc_l_tmp_short_circuit_load_result_n1248;
        if (hxc_l_tmp_short_circuit_load_result_n1248)
        {
          hxc_l_tmp_short_circuit_result_n397 = hxc_l_primaryPressed;
        }
        if (hxc_l_tmp_short_circuit_result_n397)
        {
          if (hxc_l_character.hxc_vitals.hxc_health > 0)
          {
            if (hxc_l_selectedMode == 1)
            {
              bool hxc_l_tmp_call_result_n1255 = hxc_caxecraft_gameplay_Inventory_selectedIs(hxc_l_inventory, hxc_caxecraft_gameplay_ItemKind_CopperSword);
              bool hxc_l_tmp_short_circuit_result_n398 = !hxc_l_tmp_call_result_n1255;
              if (!hxc_l_tmp_call_result_n1255)
              {
                hxc_l_tmp_short_circuit_result_n398 = hxc_l_hit.hxc_hit;
              }
              bool hxc_l_tmp_short_circuit_load_result_n1257 = hxc_l_tmp_short_circuit_result_n398;
              bool hxc_l_tmp_short_circuit_result_n399 = hxc_l_tmp_short_circuit_load_result_n1257;
              if (hxc_l_tmp_short_circuit_load_result_n1257)
              {
                struct hxc_caxecraft_domain_AquaticState hxc_l_tmp_record_field_load_result_n1258 = hxc_l_character.hxc_aquatic;
                bool hxc_l_tmp_call_result_n1260 = hxc_caxecraft_domain_Aquatics_canMine(hxc_l_tmp_record_field_load_result_n1258, hxc_l_character.hxc_aquaticProfile);
                hxc_l_tmp_short_circuit_result_n399 = hxc_l_tmp_call_result_n1260;
              }
              if (hxc_l_tmp_short_circuit_result_n399)
              {
                int32_t hxc_l_tmp_record_field_load_result_n1262 = hxc_l_hit.hxc_cellX;
                int32_t hxc_l_tmp_record_field_load_result_n1263 = hxc_l_hit.hxc_cellY;
                struct hxc_caxecraft_scenario_VoxelPoint hxc_l_tmp_call_result_n1265 = hxc_caxecraft_domain_World_coord(hxc_l_tmp_record_field_load_result_n1262, hxc_l_tmp_record_field_load_result_n1263, hxc_l_hit.hxc_cellZ);
                struct hxc_caxecraft_scenario_VoxelPoint hxc_l_minedCoordinate = hxc_l_tmp_call_result_n1265;
                int32_t hxc_l_sandBefore = hxc_l_inventory.hxc_sand;
                (void)hxc_l_sandBefore;
                struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1267 = hxc_l_session;
                hxc_l_gc_roots[521] = (const void *)hxc_l_tmp_load_result_n1267;
                if (hxc_l_tmp_load_result_n1267 == NULL)
                {
                  abort();
                }
                struct hxc_caxecraft_scenario_VoxelPoint hxc_l_tmp_load_result_n1268 = hxc_l_minedCoordinate;
                struct hxc_caxecraft_gameplay_MiningResult hxc_l_tmp_instance_call_result_n1270 = hxc_caxecraft_domain_GameSession_mineTerrain(hxc_l_tmp_load_result_n1267, hxc_l_tmp_load_result_n1268, hxc_l_inventory);
                struct hxc_caxecraft_gameplay_MiningResult hxc_l_mining = hxc_l_tmp_instance_call_result_n1270;
                hxc_l_inventory = hxc_l_mining.hxc_inventory;
                if (hxc_l_mining.hxc_outcome == 2)
                {
                  if (hxc_l_self == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_app_TerrainRenderer *hxc_l_tmp_owned_class_field_address_n1273 = &(*hxc_l_self).hxc_terrainRenderer;
                  struct hxc_caxecraft_app_TerrainChunkCache *hxc_l_tmp_owned_class_field_address_n1274 = &(*hxc_l_tmp_owned_class_field_address_n1273).hxc_cache;
                  if (hxc_l_tmp_owned_class_field_address_n1274 == NULL)
                  {
                    abort();
                  }
                  hxc_caxecraft_app_TerrainChunkCache_invalidate(hxc_l_tmp_owned_class_field_address_n1274, hxc_l_minedCoordinate);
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
              }
            }
            else
            {
              if (hxc_l_hit.hxc_hit)
              {
                int32_t hxc_l_tmp_record_field_load_result_n1279 = hxc_l_hit.hxc_cellX;
                int32_t hxc_l_tmp_record_field_load_result_n1280 = hxc_l_hit.hxc_cellY;
                struct hxc_caxecraft_scenario_VoxelPoint hxc_l_tmp_call_result_n1282 = hxc_caxecraft_domain_World_coord(hxc_l_tmp_record_field_load_result_n1279, hxc_l_tmp_record_field_load_result_n1280, hxc_l_hit.hxc_cellZ);
                struct hxc_caxecraft_scenario_VoxelPoint hxc_l_removedCoordinate = hxc_l_tmp_call_result_n1282;
                struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1283 = hxc_l_session;
                hxc_l_gc_roots[522] = (const void *)hxc_l_tmp_load_result_n1283;
                if (hxc_l_tmp_load_result_n1283 == NULL)
                {
                  abort();
                }
                bool hxc_l_tmp_instance_call_result_n1285 = hxc_caxecraft_domain_GameSession_removeTerrain(hxc_l_tmp_load_result_n1283, hxc_l_removedCoordinate);
                bool hxc_l_removed = hxc_l_tmp_instance_call_result_n1285;
                if (hxc_l_removed)
                {
                  if (hxc_l_self == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_app_TerrainRenderer *hxc_l_tmp_owned_class_field_address_n1287 = &(*hxc_l_self).hxc_terrainRenderer;
                  struct hxc_caxecraft_app_TerrainChunkCache *hxc_l_tmp_owned_class_field_address_n1288 = &(*hxc_l_tmp_owned_class_field_address_n1287).hxc_cache;
                  if (hxc_l_tmp_owned_class_field_address_n1288 == NULL)
                  {
                    abort();
                  }
                  hxc_caxecraft_app_TerrainChunkCache_invalidate(hxc_l_tmp_owned_class_field_address_n1288, hxc_l_removedCoordinate);
                }
              }
            }
          }
        }
        bool hxc_l_tmp_call_result_n1291 = hxc_caxecraft_app_AppScreen_capturesPointer(hxc_l_screen);
        bool hxc_l_tmp_short_circuit_result_n405 = hxc_l_tmp_call_result_n1291;
        if (hxc_l_tmp_call_result_n1291)
        {
          hxc_l_tmp_short_circuit_result_n405 = !hxc_l_conversation.hxc_has_value;
        }
        bool hxc_l_tmp_short_circuit_load_result_n1293 = hxc_l_tmp_short_circuit_result_n405;
        bool hxc_l_tmp_short_circuit_result_n406 = hxc_l_tmp_short_circuit_load_result_n1293;
        if (hxc_l_tmp_short_circuit_load_result_n1293)
        {
          hxc_l_tmp_short_circuit_result_n406 = !hxc_l_conversationOwnedInput;
        }
        bool hxc_l_tmp_short_circuit_load_result_n1295 = hxc_l_tmp_short_circuit_result_n406;
        bool hxc_l_tmp_short_circuit_result_n407 = hxc_l_tmp_short_circuit_load_result_n1295;
        if (hxc_l_tmp_short_circuit_load_result_n1295)
        {
          hxc_l_tmp_short_circuit_result_n407 = hxc_l_secondaryPressed;
        }
        if (hxc_l_tmp_short_circuit_result_n407)
        {
          if (hxc_l_character.hxc_vitals.hxc_health > 0)
          {
            struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n1299 = hxc_l_contentRegistry;
            hxc_l_gc_roots[523] = (const void *)hxc_l_tmp_load_result_n1299;
            enum hxc_caxecraft_gameplay_ItemKind hxc_l_tmp_call_result_n1301 = hxc_caxecraft_gameplay_Inventory_itemAt(hxc_l_inventory.hxc_selected);
            hxc_string hxc_l_tmp_call_result_n1302 = hxc_caxecraft_app_RuntimeInventoryBinding_runtimeItemContentIdForInventoryKind(hxc_l_tmp_load_result_n1299, hxc_l_tmp_call_result_n1301);
            hxc_l_selectedItemType = hxc_l_tmp_call_result_n1302;
            struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1303 = hxc_l_session;
            hxc_l_gc_roots[524] = (const void *)hxc_l_tmp_load_result_n1303;
            if (hxc_l_tmp_load_result_n1303 == NULL)
            {
              abort();
            }
            struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_load_result_n1304 = hxc_l_inventory;
            struct hxc_caxecraft_domain_LocalRecoveryResult hxc_l_tmp_instance_call_result_n1306 = hxc_caxecraft_domain_GameSession_useSelectedRecovery(hxc_l_tmp_load_result_n1303, hxc_l_tmp_load_result_n1304, hxc_l_selectedItemType);
            struct hxc_caxecraft_domain_LocalRecoveryResult hxc_l_recovery = hxc_l_tmp_instance_call_result_n1306;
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
                hxc_l_inventory = hxc_l_recovery.hxc_inventory;
              }
              else
              {
                if (hxc_l_hit.hxc_hit)
                {
                  int32_t hxc_l_tmp_record_field_load_result_n1313 = hxc_l_hit.hxc_previousX;
                  int32_t hxc_l_tmp_record_field_load_result_n1314 = hxc_l_hit.hxc_previousY;
                  struct hxc_caxecraft_scenario_VoxelPoint hxc_l_tmp_call_result_n1316 = hxc_caxecraft_domain_World_coord(hxc_l_tmp_record_field_load_result_n1313, hxc_l_tmp_record_field_load_result_n1314, hxc_l_hit.hxc_previousZ);
                  struct hxc_caxecraft_scenario_VoxelPoint hxc_l_placement = hxc_l_tmp_call_result_n1316;
                  enum hxc_caxecraft_domain_BlockKind hxc_l_tmp_call_result_n1318 = hxc_caxecraft_gameplay_Inventory_selectedBlock(hxc_l_inventory);
                  enum hxc_caxecraft_domain_BlockKind hxc_l_selectedBlock = hxc_l_tmp_call_result_n1318;
                  struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_load_result_n1319 = hxc_l_inventory;
                  int32_t hxc_l_tmp_call_result_n1321 = hxc_caxecraft_gameplay_Inventory_countAt(hxc_l_tmp_load_result_n1319, hxc_l_inventory.hxc_selected);
                  bool hxc_l_hasItem = hxc_l_tmp_call_result_n1321 > 0;
                  int32_t hxc_l_tmp_load_result_n1322 = hxc_l_selectedMode;
                  hxc_string hxc_l_tmp_conditional_managed_result_n414 = { 0 };
                  if (hxc_l_tmp_load_result_n1322 == 1)
                  {
                    (void)hxc_l_selectedItemType;
                    hxc_l_tmp_conditional_managed_result_n414 = hxc_l_selectedItemType;
                    if (hxc_string_retain(hxc_l_tmp_conditional_managed_result_n414) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                  }
                  else
                  {
                    hxc_l_tmp_conditional_managed_result_n414 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                    if (hxc_string_retain(hxc_l_tmp_conditional_managed_result_n414) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                  }
                  hxc_string hxc_l_tmp_conditional_managed_move_result_n1324 = hxc_l_tmp_conditional_managed_result_n414;
                  hxc_l_placementItemType = hxc_l_tmp_conditional_managed_move_result_n1324;
                  bool hxc_l_tmp_load_result_n1325 = hxc_l_hasItem;
                  bool hxc_l_tmp_short_circuit_result_n415 = !hxc_l_tmp_load_result_n1325;
                  if (!!hxc_l_tmp_load_result_n1325)
                  {
                    bool hxc_l_tmp_call_result_n1327 = hxc_caxecraft_domain_World_isPlaceable(hxc_l_selectedBlock);
                    hxc_l_tmp_short_circuit_result_n415 = !hxc_l_tmp_call_result_n1327;
                  }
                  bool hxc_l_tmp_short_circuit_load_result_n1328 = hxc_l_tmp_short_circuit_result_n415;
                  bool hxc_l_tmp_short_circuit_result_n416 = hxc_l_tmp_short_circuit_load_result_n1328;
                  if (!hxc_l_tmp_short_circuit_load_result_n1328)
                  {
                    struct hxc_caxecraft_domain_CharacterBody hxc_l_tmp_record_field_load_result_n1329 = hxc_l_character.hxc_body;
                    bool hxc_l_tmp_call_result_n1331 = hxc_caxecraft_domain_CharacterPhysics_canPlaceAt(hxc_l_tmp_record_field_load_result_n1329, hxc_l_placement);
                    hxc_l_tmp_short_circuit_result_n416 = !hxc_l_tmp_call_result_n1331;
                  }
                  bool hxc_l_tmp_short_circuit_load_result_n1332 = hxc_l_tmp_short_circuit_result_n416;
                  bool hxc_l_tmp_short_circuit_result_n417 = hxc_l_tmp_short_circuit_load_result_n1332;
                  if (!hxc_l_tmp_short_circuit_load_result_n1332)
                  {
                    int32_t hxc_l_tmp_load_result_n1333 = hxc_l_selectedMode;
                    bool hxc_l_tmp_short_circuit_result_n418 = hxc_l_tmp_load_result_n1333 == 1;
                    if (hxc_l_tmp_load_result_n1333 == 1)
                    {
                      bool hxc_l_tmp_string_null_equality_result_n419 = hxc_l_placementItemType.data == NULL;
                      hxc_l_tmp_short_circuit_result_n418 = hxc_l_tmp_string_null_equality_result_n419;
                    }
                    hxc_l_tmp_short_circuit_result_n417 = hxc_l_tmp_short_circuit_result_n418;
                  }
                  bool hxc_l_tmp_short_circuit_load_result_n1337 = hxc_l_tmp_short_circuit_result_n417;
                  bool hxc_l_tmp_short_circuit_result_n420 = hxc_l_tmp_short_circuit_load_result_n1337;
                  if (!hxc_l_tmp_short_circuit_load_result_n1337)
                  {
                    struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1338 = hxc_l_session;
                    hxc_l_gc_roots[525] = (const void *)hxc_l_tmp_load_result_n1338;
                    if (hxc_l_tmp_load_result_n1338 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_scenario_VoxelPoint hxc_l_tmp_load_result_n1339 = hxc_l_placement;
                    enum hxc_caxecraft_domain_BlockKind hxc_l_tmp_load_result_n1340 = hxc_l_selectedBlock;
                    bool hxc_l_tmp_instance_call_result_n1342 = hxc_caxecraft_domain_GameSession_placeTerrain(hxc_l_tmp_load_result_n1338, hxc_l_tmp_load_result_n1339, hxc_l_tmp_load_result_n1340, hxc_l_placementItemType);
                    hxc_l_tmp_short_circuit_result_n420 = !hxc_l_tmp_instance_call_result_n1342;
                  }
                  if (hxc_l_tmp_short_circuit_result_n420)
                  {
                    hxc_l_placementBlockedFrames = 60;
                  }
                  else
                  {
                    if (hxc_l_self == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_app_TerrainRenderer *hxc_l_tmp_owned_class_field_address_n1344 = &(*hxc_l_self).hxc_terrainRenderer;
                    struct hxc_caxecraft_app_TerrainChunkCache *hxc_l_tmp_owned_class_field_address_n1345 = &(*hxc_l_tmp_owned_class_field_address_n1344).hxc_cache;
                    if (hxc_l_tmp_owned_class_field_address_n1345 == NULL)
                    {
                      abort();
                    }
                    hxc_caxecraft_app_TerrainChunkCache_invalidate(hxc_l_tmp_owned_class_field_address_n1345, hxc_l_placement);
                    if (hxc_l_selectedMode == 1)
                    {
                      struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_call_result_n1349 = hxc_caxecraft_gameplay_Inventory_consumeSelected(hxc_l_inventory);
                      hxc_l_inventory = hxc_l_tmp_call_result_n1349;
                    }
                  }
                  if (hxc_string_release(&hxc_l_placementItemType) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                }
              }
            }
            if (hxc_string_release(&hxc_l_selectedItemType) != HXC_STATUS_OK)
            {
              abort();
            }
          }
        }
        if (hxc_l_placementBlockedFrames > 0)
        {
          hxc_l_placementBlockedFrames = hxc_i32_subtract_wrapping(hxc_l_placementBlockedFrames, 1);
        }
        bool hxc_l_tmp_call_result_n1353 = hxc_caxecraft_app_AppScreen_pausesSimulation(hxc_l_screen);
        if (!hxc_l_tmp_call_result_n1353)
        {
          struct hxc_array_ref *hxc_l_tmp_load_result_n1354 = hxc_l_berryDrops;
          double hxc_l_tmp_record_field_load_result_n1355 = hxc_l_character.hxc_body.hxc_x;
          double hxc_l_tmp_record_field_load_result_n1356 = hxc_l_character.hxc_body.hxc_y;
          bool hxc_l_tmp_call_result_n1358 = hxc_caxecraft_gameplay_BerryDrop_anyInRange(hxc_l_tmp_load_result_n1354, hxc_l_tmp_record_field_load_result_n1355, hxc_l_tmp_record_field_load_result_n1356, hxc_l_character.hxc_body.hxc_z);
          if (hxc_l_tmp_call_result_n1358)
          {
            struct hxc_array_ref *hxc_l_tmp_array_create_result_n1359 = NULL;
            if (hxc_array_ref_create_trivial(hxc_default_allocator(), sizeof(struct hxc_caxecraft_gameplay_BerryDropState), _Alignof(struct hxc_caxecraft_gameplay_BerryDropState), &hxc_l_tmp_array_create_result_n1359) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_remainingDrops = hxc_l_tmp_array_create_result_n1359;
            int32_t hxc_l_g_h5027130a3553 = 0;
            while (1)
            {
              int32_t hxc_l_tmp_load_result_n1360 = hxc_l_g_h5027130a3553;
              int32_t hxc_l_tmp_array_length_result_n1362;
              if (hxc_array_ref_length(hxc_l_berryDrops, &hxc_l_tmp_array_length_result_n1362) != HXC_STATUS_OK)
              {
                abort();
              }
              if (!(hxc_l_tmp_load_result_n1360 < hxc_l_tmp_array_length_result_n1362))
              {
                break;
              }
              struct hxc_array_ref *hxc_l_tmp_load_result_n1363 = hxc_l_berryDrops;
              struct hxc_caxecraft_gameplay_BerryDropState hxc_l_tmp_array_get_result_n1365;
              if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n1363, (size_t)hxc_l_g_h5027130a3553, &hxc_l_tmp_array_get_result_n1365) != HXC_STATUS_OK)
              {
                abort();
              }
              struct hxc_caxecraft_gameplay_BerryDropState hxc_l_drop_h73a3a73286f3 = hxc_l_tmp_array_get_result_n1365;
              hxc_l_g_h5027130a3553 = hxc_i32_add_wrapping(hxc_l_g_h5027130a3553, 1);
              struct hxc_caxecraft_gameplay_BerryDropState hxc_l_kept = hxc_l_drop_h73a3a73286f3;
              struct hxc_caxecraft_gameplay_BerryDropState hxc_l_tmp_load_result_n1368 = hxc_l_drop_h73a3a73286f3;
              double hxc_l_tmp_record_field_load_result_n1369 = hxc_l_character.hxc_body.hxc_x;
              double hxc_l_tmp_record_field_load_result_n1370 = hxc_l_character.hxc_body.hxc_y;
              bool hxc_l_tmp_call_result_n1372 = hxc_caxecraft_gameplay_BerryDrop_isInRange(hxc_l_tmp_load_result_n1368, hxc_l_tmp_record_field_load_result_n1369, hxc_l_tmp_record_field_load_result_n1370, hxc_l_character.hxc_body.hxc_z);
              if (hxc_l_tmp_call_result_n1372)
              {
                struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_load_result_n1373 = hxc_l_inventory;
                int32_t hxc_l_tmp_call_result_n1376 = hxc_caxecraft_gameplay_Inventory_acceptedAmount(hxc_l_tmp_load_result_n1373, hxc_caxecraft_gameplay_ItemKind_Berries, hxc_l_drop_h73a3a73286f3.hxc_amount);
                int32_t hxc_l_acceptedDrop = hxc_l_tmp_call_result_n1376;
                if (hxc_l_acceptedDrop > 0)
                {
                  struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_load_result_n1378 = hxc_l_inventory;
                  struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_call_result_n1381 = hxc_caxecraft_gameplay_Inventory_collectItem(hxc_l_tmp_load_result_n1378, hxc_caxecraft_gameplay_ItemKind_Berries, hxc_l_acceptedDrop);
                  hxc_l_inventory = hxc_l_tmp_call_result_n1381;
                  struct hxc_caxecraft_gameplay_BerryDropState hxc_l_tmp_load_result_n1382 = hxc_l_drop_h73a3a73286f3;
                  struct hxc_caxecraft_gameplay_BerryDropState hxc_l_tmp_call_result_n1384 = hxc_caxecraft_gameplay_BerryDrop_collectAmount(hxc_l_tmp_load_result_n1382, hxc_l_acceptedDrop);
                  hxc_l_kept = hxc_l_tmp_call_result_n1384;
                  hxc_l_pickupAmount = hxc_l_acceptedDrop;
                  hxc_l_pickupFrames = 90;
                }
                else
                {
                  hxc_l_inventoryFullReason = 1;
                  hxc_l_inventoryFullFrames = 90;
                }
              }
              if (hxc_l_kept.hxc_active)
              {
                struct hxc_array_ref *hxc_l_tmp_load_result_n1387 = hxc_l_remainingDrops;
                int32_t hxc_l_tmp_array_push_result_n1389;
                if (hxc_array_ref_push_copy(hxc_l_tmp_load_result_n1387, &hxc_l_kept, &hxc_l_tmp_array_push_result_n1389) != HXC_STATUS_OK)
                {
                  abort();
                }
                (void)hxc_l_tmp_array_push_result_n1389;
              }
            }
            struct hxc_array_ref *hxc_l_tmp_array_local_assignment_replacement_owner_n426 = hxc_l_remainingDrops;
            if (hxc_array_ref_retain(hxc_l_tmp_array_local_assignment_replacement_owner_n426) != HXC_STATUS_OK)
            {
              abort();
            }
            struct hxc_array_ref *hxc_l_tmp_array_local_assignment_replacement_owned_load_result_n1391 = hxc_l_tmp_array_local_assignment_replacement_owner_n426;
            if (hxc_array_ref_release(hxc_l_berryDrops) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_berryDrops = hxc_l_tmp_array_local_assignment_replacement_owned_load_result_n1391;
            if (hxc_array_ref_release(hxc_l_remainingDrops) != HXC_STATUS_OK)
            {
              abort();
            }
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
        struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1407 = hxc_l_session;
        hxc_l_gc_roots[526] = (const void *)hxc_l_tmp_load_result_n1407;
        if (hxc_l_tmp_load_result_n1407 == NULL)
        {
          abort();
        }
        struct hxc_caxecraft_domain_GameView hxc_l_tmp_instance_call_result_n1408 = hxc_caxecraft_domain_GameSession_view(hxc_l_tmp_load_result_n1407);
        struct hxc_caxecraft_domain_GameView hxc_l_committedView = hxc_l_tmp_instance_call_result_n1408;
        if (!hxc_l_committedView.hxc_valid)
        {
          hxc_l_quit = true;
        }
        else
        {
          hxc_l_character = hxc_l_committedView.hxc_localPlayer;
        }
        struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1411 = hxc_l_session;
        hxc_l_gc_roots[527] = (const void *)hxc_l_tmp_load_result_n1411;
        hxc_l_gc_roots[528] = (const void *)hxc_l_levelView_h37960af8bef4;
        struct hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget hxc_l_tmp_call_result_n1413 = hxc_caxecraft_app_CaxecraftApp_nearestAvailableInteraction(hxc_l_tmp_load_result_n1411, hxc_l_levelView_h37960af8bef4);
        hxc_l_tmp_static_call_argument_0_owner_n428 = hxc_l_tmp_call_result_n1413;
        enum hxc_caxecraft_app_InteractionPrompt hxc_l_tmp_call_result_n1415 = hxc_caxecraft_app_CaxecraftApp_promptForAvailableInteraction(hxc_l_tmp_static_call_argument_0_owner_n428);
        hxc_l_availableInteractionPrompt = hxc_l_tmp_call_result_n1415;
        struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1416 = hxc_l_session;
        hxc_l_gc_roots[529] = (const void *)hxc_l_tmp_load_result_n1416;
        if (hxc_l_tmp_load_result_n1416 == NULL)
        {
          abort();
        }
        struct hxc_array_ref *hxc_l_tmp_instance_call_result_n1417 = hxc_caxecraft_domain_GameSession_actorControllerStateSnapshots(hxc_l_tmp_load_result_n1416);
        hxc_l_presentationActorPhases = hxc_l_tmp_instance_call_result_n1417;
        struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1418 = hxc_l_session;
        hxc_l_gc_roots[530] = (const void *)hxc_l_tmp_load_result_n1418;
        struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1419 = hxc_l_levelView_h37960af8bef4;
        hxc_l_gc_roots[531] = (const void *)hxc_l_tmp_load_result_n1419;
        struct hxc_array_ref *hxc_l_tmp_call_result_n1421 = hxc_caxecraft_app_EnemyRoster_observeEnemies(hxc_l_tmp_load_result_n1418, hxc_l_tmp_load_result_n1419, hxc_l_presentationActorPhases);
        hxc_l_presentationEnemies = hxc_l_tmp_call_result_n1421;
        struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1422 = hxc_l_session;
        hxc_l_gc_roots[532] = (const void *)hxc_l_tmp_load_result_n1422;
        struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1423 = hxc_l_levelView_h37960af8bef4;
        hxc_l_gc_roots[533] = (const void *)hxc_l_tmp_load_result_n1423;
        bool hxc_l_tmp_call_result_n1425 = hxc_caxecraft_app_CaxecraftApp_dialogueActorsAreValid(hxc_l_tmp_load_result_n1422, hxc_l_tmp_load_result_n1423, hxc_l_presentationActorPhases);
        bool hxc_l_tmp_short_circuit_result_n431 = !hxc_l_tmp_call_result_n1425;
        if (!!hxc_l_tmp_call_result_n1425)
        {
          bool hxc_l_tmp_array_reference_equality_result_n432 = hxc_l_presentationEnemies == NULL;
          hxc_l_tmp_short_circuit_result_n431 = hxc_l_tmp_array_reference_equality_result_n432;
        }
        if (hxc_l_tmp_short_circuit_result_n431)
        {
          hxc_l_quit = true;
        }
        bool hxc_l_tmp_array_reference_equality_result_n433 = hxc_l_presentationEnemies == NULL;
        bool hxc_l_tmp_array_reference_equality_result_result_n1430 = hxc_l_tmp_array_reference_equality_result_n433;
        struct hxc_array_ref *hxc_l_tmp_conditional_managed_result_n434 = { 0 };
        if (hxc_l_tmp_array_reference_equality_result_result_n1430)
        {
          struct hxc_array_ref *hxc_l_tmp_array_create_result_n1431 = NULL;
          if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(struct hxc_caxecraft_app_EnemyObservation), _Alignof(struct hxc_caxecraft_app_EnemyObservation), NULL, hxc_array_d2712f07_element_copy, hxc_array_d2712f07_element_assign, hxc_array_d2712f07_element_destroy }, &hxc_l_tmp_array_create_result_n1431) != HXC_STATUS_OK)
          {
            abort();
          }
          (void)hxc_l_tmp_array_create_result_n1431;
          hxc_l_tmp_conditional_managed_result_n434 = hxc_l_tmp_array_create_result_n1431;
        }
        else
        {
          (void)hxc_l_presentationEnemies;
          hxc_l_tmp_conditional_managed_result_n434 = hxc_l_presentationEnemies;
          if (hxc_array_ref_retain(hxc_l_tmp_conditional_managed_result_n434) != HXC_STATUS_OK)
          {
            abort();
          }
        }
        struct hxc_array_ref *hxc_l_tmp_conditional_managed_move_result_n1433 = hxc_l_tmp_conditional_managed_result_n434;
        if (hxc_array_ref_release(hxc_l_enemies) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_enemies = hxc_l_tmp_conditional_managed_move_result_n1433;
        struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1434 = hxc_l_session;
        hxc_l_gc_roots[534] = (const void *)hxc_l_tmp_load_result_n1434;
        hxc_l_gc_roots[535] = (const void *)hxc_l_levelView_h37960af8bef4;
        struct hxc_array_ref *hxc_l_tmp_call_result_n1436 = hxc_caxecraft_app_CaxecraftApp_dialogueActorSnapshots(hxc_l_tmp_load_result_n1434, hxc_l_levelView_h37960af8bef4);
        hxc_l_dialogueActors = hxc_l_tmp_call_result_n1436;
        int32_t hxc_l_completedTicks = hxc_l_committedView.hxc_completedTicks;
        if (hxc_l_resetMotionThisFrame)
        {
          struct hxc_caxecraft_app_MotionHistory hxc_l_tmp_call_result_n1440 = hxc_caxecraft_app_MotionInterpolation_start(hxc_l_character.hxc_body);
          hxc_l_motionHistory = hxc_l_tmp_call_result_n1440;
        }
        struct hxc_caxecraft_app_MotionHistory hxc_l_tmp_load_result_n1441 = hxc_l_motionHistory;
        struct hxc_caxecraft_app_RenderPosition hxc_l_tmp_call_result_n1443 = hxc_caxecraft_app_MotionInterpolation_sample(hxc_l_tmp_load_result_n1441, hxc_l_accumulator, 0.05);
        struct hxc_caxecraft_app_RenderPosition hxc_l_renderPosition = hxc_l_tmp_call_result_n1443;
        double hxc_l_tmp_record_field_load_result_n1444 = hxc_l_renderPosition.hxc_x;
        double hxc_l_tmp_record_field_load_result_n1445 = hxc_l_renderPosition.hxc_y;
        struct hxc_caxecraft_domain_CharacterBody hxc_l_tmp_call_result_n1447 = hxc_caxecraft_domain_CharacterPhysics_body(hxc_l_tmp_record_field_load_result_n1444, hxc_l_tmp_record_field_load_result_n1445, hxc_l_renderPosition.hxc_z);
        struct hxc_caxecraft_domain_CharacterBody hxc_l_presentationBody = hxc_l_tmp_call_result_n1447;
        struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1448 = hxc_l_session;
        hxc_l_gc_roots[536] = (const void *)hxc_l_tmp_load_result_n1448;
        if (hxc_l_tmp_load_result_n1448 == NULL)
        {
          abort();
        }
        enum hxc_caxecraft_domain_PlayerCameraMode hxc_l_tmp_load_result_n1449 = hxc_l_cameraMode;
        struct hxc_caxecraft_domain_CharacterBody hxc_l_tmp_load_result_n1450 = hxc_l_presentationBody;
        double hxc_l_tmp_load_result_n1451 = hxc_l_lookX;
        double hxc_l_tmp_load_result_n1452 = hxc_l_lookY;
        struct hxc_caxecraft_domain_PlayerCameraView hxc_l_tmp_instance_call_result_n1454 = hxc_caxecraft_domain_GameSession_playerCamera(hxc_l_tmp_load_result_n1448, hxc_l_tmp_load_result_n1449, hxc_l_tmp_load_result_n1450, hxc_l_tmp_load_result_n1451, hxc_l_tmp_load_result_n1452, hxc_l_lookZ);
        struct hxc_caxecraft_domain_PlayerCameraView hxc_l_cameraView = hxc_l_tmp_instance_call_result_n1454;
        double hxc_l_eyeX = hxc_l_cameraView.hxc_positionX;
        double hxc_l_eyeY = hxc_l_cameraView.hxc_positionY;
        double hxc_l_eyeZ = hxc_l_cameraView.hxc_positionZ;
        double hxc_l_tmp_load_result_n1458 = hxc_l_eyeX;
        double hxc_l_tmp_load_result_n1459 = hxc_l_eyeY;
        struct Vector3 hxc_l_this1_h3dd4334b8a53 = (struct Vector3){ .x = (float)hxc_l_tmp_load_result_n1458, .y = (float)hxc_l_tmp_load_result_n1459, .z = (float)hxc_l_eyeZ };
        double hxc_l_y_h707c681a3367 = hxc_l_cameraView.hxc_targetY;
        double hxc_l_z_h840665e4e869 = hxc_l_cameraView.hxc_targetZ;
        struct Vector3 hxc_l_tmp_load_result_n1464 = hxc_l_this1_h3dd4334b8a53;
        double hxc_l_tmp_record_field_load_result_n1465 = hxc_l_cameraView.hxc_targetX;
        double hxc_l_tmp_load_result_n1466 = hxc_l_y_h707c681a3367;
        struct Camera3D hxc_l_camera = (struct Camera3D){ .position = hxc_l_tmp_load_result_n1464, .target = (struct Vector3){ .x = (float)hxc_l_tmp_record_field_load_result_n1465, .y = (float)hxc_l_tmp_load_result_n1466, .z = (float)hxc_l_z_h840665e4e869 }, .up = (struct Vector3){ .x = (float)0.0, .y = (float)1.0, .z = (float)0.0 }, .fovy = (float)70.0, .projection = 0 };
        BeginDrawing();
        if (hxc_l_onTitle)
        {
          hxc_string hxc_l_locale1_hd6d06af6b474 = { 0 };
          switch (hxc_l_locale) {
            case 0:
              {
                hxc_l_locale1_hd6d06af6b474 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                if (hxc_string_retain(hxc_l_locale1_hd6d06af6b474) != HXC_STATUS_OK)
                {
                  abort();
                }
                break;
              }
            case 1:
              {
                hxc_l_locale1_hd6d06af6b474 = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                if (hxc_string_retain(hxc_l_locale1_hd6d06af6b474) != HXC_STATUS_OK)
                {
                  abort();
                }
                break;
              }
            default:
              {
                hxc_l_locale1_hd6d06af6b474 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                if (hxc_string_retain(hxc_l_locale1_hd6d06af6b474) != HXC_STATUS_OK)
                {
                  abort();
                }
                break;
              }
          }
          hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n1473 = hxc_l_locale1_hd6d06af6b474;
          hxc_l_tmp_managed_flow_owner_n448 = hxc_l_tmp_managed_flow_carrier_move_result_n1473;
          struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1474 = hxc_l_levelView_h37960af8bef4;
          hxc_l_gc_roots[537] = (const void *)hxc_l_tmp_load_result_n1474;
          if (hxc_l_tmp_load_result_n1474 == NULL)
          {
            abort();
          }
          struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n1475 = (*hxc_l_tmp_load_result_n1474).hxc_levelPresentation;
          hxc_l_gc_roots[538] = (const void *)hxc_l_tmp_class_field_load_result_n1475;
          if (hxc_l_tmp_class_field_load_result_n1475 == NULL)
          {
            abort();
          }
          hxc_string hxc_l_tmp_instance_call_result_n1477 = hxc_caxecraft_content_RuntimeLevelPresentation_message(hxc_l_tmp_class_field_load_result_n1475, (hxc_string){ (const uint8_t *)"adventure_tagline", 17, true, NULL }, hxc_l_tmp_managed_flow_owner_n448);
          hxc_l_adventureTagline = hxc_l_tmp_instance_call_result_n1477;
          int32_t hxc_l_tmp_native_call_result_n1478 = GetScreenWidth();
          int32_t hxc_l_width_haab4a6d0c8b8 = (int32_t)hxc_l_tmp_native_call_result_n1478;
          int32_t hxc_l_tmp_native_call_result_n1479 = GetScreenHeight();
          int32_t hxc_l_height_h6c77f1d7678a = (int32_t)hxc_l_tmp_native_call_result_n1479;
          if (hxc_l_titleTextureReady)
          {
            struct Color hxc_l_this1_h119849bae9e2 = (struct Color){ .r = 255, .g = 255, .b = 255, .a = 255 };
            struct Texture hxc_l_tmp_load_result_n1482 = hxc_l_titleTexture;
            double hxc_l_imageAspect = hxc_f64_divide_zero_safe((double)(int32_t)hxc_l_tmp_load_result_n1482.width, (double)(int32_t)hxc_l_titleTexture.height);
            int32_t hxc_l_tmp_load_result_n1486 = hxc_l_width_haab4a6d0c8b8;
            double hxc_l_screenAspect = hxc_f64_divide_zero_safe((double)hxc_l_tmp_load_result_n1486, (double)hxc_l_height_h6c77f1d7678a);
            double hxc_l_sourceX = 0.0;
            double hxc_l_sourceY = 0.0;
            double hxc_l_sourceWidth = (double)(int32_t)hxc_l_titleTexture.width;
            double hxc_l_sourceHeight = (double)(int32_t)hxc_l_titleTexture.height;
            double hxc_l_tmp_load_result_n1492 = hxc_l_screenAspect;
            if (hxc_l_tmp_load_result_n1492 > hxc_l_imageAspect)
            {
              struct Texture hxc_l_tmp_load_result_n1494 = hxc_l_titleTexture;
              hxc_l_sourceHeight = hxc_f64_divide_zero_safe((double)(int32_t)hxc_l_tmp_load_result_n1494.width, hxc_l_screenAspect);
              struct Texture hxc_l_tmp_load_result_n1497 = hxc_l_titleTexture;
              hxc_l_sourceY = ((double)(int32_t)hxc_l_tmp_load_result_n1497.height - hxc_l_sourceHeight) * 0.5;
            }
            else
            {
              struct Texture hxc_l_tmp_load_result_n1500 = hxc_l_titleTexture;
              hxc_l_sourceWidth = (double)(int32_t)hxc_l_tmp_load_result_n1500.height * hxc_l_screenAspect;
              struct Texture hxc_l_tmp_load_result_n1503 = hxc_l_titleTexture;
              hxc_l_sourceX = ((double)(int32_t)hxc_l_tmp_load_result_n1503.width - hxc_l_sourceWidth) * 0.5;
            }
            struct Texture hxc_l_tmp_load_result_n1506 = hxc_l_titleTexture;
            double hxc_l_tmp_load_result_n1507 = hxc_l_sourceX;
            double hxc_l_tmp_load_result_n1508 = hxc_l_sourceY;
            double hxc_l_tmp_load_result_n1509 = hxc_l_sourceWidth;
            double hxc_l_tmp_load_result_n1510 = hxc_l_sourceHeight;
            int32_t hxc_l_tmp_load_result_n1512 = hxc_l_width_haab4a6d0c8b8;
            int32_t hxc_l_tmp_load_result_n1513 = hxc_l_height_h6c77f1d7678a;
            DrawTexturePro(hxc_l_tmp_load_result_n1506, (struct Rectangle){ .x = (float)hxc_l_tmp_load_result_n1507, .y = (float)hxc_l_tmp_load_result_n1508, .width = (float)hxc_l_tmp_load_result_n1509, .height = (float)hxc_l_tmp_load_result_n1510 }, (struct Rectangle){ .x = (float)0.0, .y = (float)0.0, .width = (float)((double)hxc_l_tmp_load_result_n1512 + 0.0), .height = (float)((double)hxc_l_tmp_load_result_n1513 + 0.0) }, (struct Vector2){ .x = (float)0.0, .y = (float)0.0 }, (float)0.0, hxc_l_this1_h119849bae9e2);
          }
          else
          {
            ClearBackground((struct Color){ .r = 126, .g = 190, .b = 201, .a = 255 });
          }
          struct Color hxc_l_this1_h05f74e8d7c08 = (struct Color){ .r = 4, .g = 14, .b = 23, .a = 132 };
          int32_t hxc_l_tmp_load_result_n1519 = hxc_l_width_haab4a6d0c8b8;
          int32_t hxc_l_tmp_load_result_n1520 = hxc_l_height_h6c77f1d7678a;
          DrawRectangle((int32_t)0, (int32_t)0, (int32_t)hxc_l_tmp_load_result_n1519, (int32_t)hxc_l_tmp_load_result_n1520, hxc_l_this1_h05f74e8d7c08);
          if (hxc_l_wordmarkTextureReady)
          {
            int32_t hxc_l_centerX = hxc_l_width_haab4a6d0c8b8 / 2;
            struct Color hxc_l_this1_h6ec0affd185c = (struct Color){ .r = 255, .g = 255, .b = 255, .a = 255 };
            double hxc_l_scale = hxc_f64_divide_zero_safe((double)560, (double)(int32_t)hxc_l_wordmarkTexture.width);
            double hxc_l_heightScale = hxc_f64_divide_zero_safe((double)132, (double)(int32_t)hxc_l_wordmarkTexture.height);
            double hxc_l_tmp_load_result_n1529 = hxc_l_heightScale;
            if (hxc_l_tmp_load_result_n1529 < hxc_l_scale)
            {
              hxc_l_scale = hxc_l_heightScale;
            }
            struct Texture hxc_l_tmp_load_result_n1532 = hxc_l_wordmarkTexture;
            double hxc_l_width_hfb55a8d15a77 = (double)(int32_t)hxc_l_tmp_load_result_n1532.width * hxc_l_scale;
            struct Texture hxc_l_tmp_load_result_n1535 = hxc_l_wordmarkTexture;
            double hxc_l_height_h2905fdd516f8 = (double)(int32_t)hxc_l_tmp_load_result_n1535.height * hxc_l_scale;
            double hxc_l_width1 = (double)(int32_t)hxc_l_wordmarkTexture.width + 0.0;
            double hxc_l_height1 = (double)(int32_t)hxc_l_wordmarkTexture.height + 0.0;
            struct Texture hxc_l_tmp_load_result_n1542 = hxc_l_wordmarkTexture;
            double hxc_l_tmp_load_result_n1543 = hxc_l_width1;
            double hxc_l_tmp_load_result_n1544 = hxc_l_height1;
            int32_t hxc_l_tmp_load_result_n1546 = hxc_l_centerX;
            double hxc_l_tmp_load_result_n1547 = hxc_l_width_hfb55a8d15a77;
            double hxc_l_tmp_load_result_n1548 = hxc_l_width_hfb55a8d15a77;
            double hxc_l_tmp_load_result_n1549 = hxc_l_height_h2905fdd516f8;
            DrawTexturePro(hxc_l_tmp_load_result_n1542, (struct Rectangle){ .x = (float)0.0, .y = (float)0.0, .width = (float)hxc_l_tmp_load_result_n1543, .height = (float)hxc_l_tmp_load_result_n1544 }, (struct Rectangle){ .x = (float)((double)hxc_l_tmp_load_result_n1546 - hxc_l_tmp_load_result_n1547 * 0.5), .y = (float)28.0, .width = (float)hxc_l_tmp_load_result_n1548, .height = (float)hxc_l_tmp_load_result_n1549 }, (struct Vector2){ .x = (float)0.0, .y = (float)0.0 }, (float)0.0, hxc_l_this1_h6ec0affd185c);
          }
          else
          {
            int32_t hxc_l_x_hccba45e88ab1 = hxc_i32_subtract_wrapping(hxc_l_width_haab4a6d0c8b8 / 2, 92);
            struct Color hxc_l_this1_hf0a6d0871401 = (struct Color){ .r = 242, .g = 249, .b = 245, .a = 255 };
            struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n1555 = hxc_l_uiCatalog;
            hxc_l_gc_roots[539] = (const void *)hxc_l_tmp_load_result_n1555;
            if (hxc_l_tmp_load_result_n1555 == NULL)
            {
              abort();
            }
            hxc_string hxc_l_tmp_instance_call_result_n1557 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_tmp_load_result_n1555, hxc_l_locale, (hxc_string){ (const uint8_t *)"title_fallback", 14, true, NULL });
            hxc_l_tmp_cstring_arg_owner_owner_n470 = hxc_l_tmp_instance_call_result_n1557;
            hxc_string hxc_l_tmp_cstring_arg_owner_borrow_result_n1558 = hxc_l_tmp_cstring_arg_owner_owner_n470;
            int32_t hxc_l_tmp_load_result_n1559 = hxc_l_x_hccba45e88ab1;
            struct Color hxc_l_tmp_load_result_n1560 = hxc_l_this1_hf0a6d0871401;
            hxc_call_cstring hxc_l_tmp_string_prepare_cstring_result_n1561 = HXC_CALL_CSTRING_INITIALIZER;
            if (hxc_string_prepare_call_cstring(&hxc_l_tmp_cstring_arg_owner_borrow_result_n1558, hxc_default_allocator(), &hxc_l_tmp_string_prepare_cstring_result_n1561) != HXC_STATUS_OK)
            {
              abort();
            }
            DrawText(hxc_l_tmp_string_prepare_cstring_result_n1561.data, (int32_t)hxc_l_tmp_load_result_n1559, (int32_t)52, (int32_t)34, hxc_l_tmp_load_result_n1560);
            if (hxc_call_cstring_dispose(&hxc_l_tmp_string_prepare_cstring_result_n1561) != HXC_STATUS_OK)
            {
              abort();
            }
            if (hxc_string_release(&hxc_l_tmp_cstring_arg_owner_owner_n470) != HXC_STATUS_OK)
            {
              abort();
            }
          }
          int32_t hxc_l_firstTop = hxc_i32_subtract_wrapping(hxc_l_height_h6c77f1d7678a, 293);
          int32_t hxc_l_left_h42c3fe6ecc06 = hxc_i32_subtract_wrapping(hxc_l_width_haab4a6d0c8b8 / 2, 180);
          if (hxc_l_selectedMode == 0)
          {
            struct Color hxc_l_this1_h7b20de195c48 = (struct Color){ .r = 16, .g = 88, .b = 102, .a = 232 };
            int32_t hxc_l_tmp_load_result_n1566 = hxc_l_left_h42c3fe6ecc06;
            int32_t hxc_l_tmp_load_result_n1567 = hxc_l_firstTop;
            DrawRectangle((int32_t)hxc_l_tmp_load_result_n1566, (int32_t)hxc_l_tmp_load_result_n1567, (int32_t)360, (int32_t)54, hxc_l_this1_h7b20de195c48);
            struct Color hxc_l_this1_h54955b99c405 = (struct Color){ .r = 255, .g = 190, .b = 55, .a = 255 };
            int32_t hxc_l_tmp_load_result_n1570 = hxc_l_left_h42c3fe6ecc06;
            int32_t hxc_l_tmp_load_result_n1571 = hxc_l_firstTop;
            DrawRectangleLines((int32_t)hxc_l_tmp_load_result_n1570, (int32_t)hxc_l_tmp_load_result_n1571, (int32_t)360, (int32_t)54, hxc_l_this1_h54955b99c405);
          }
          else
          {
            struct Color hxc_l_this1_ha9e27776b3dd = (struct Color){ .r = 6, .g = 26, .b = 36, .a = 218 };
            int32_t hxc_l_tmp_load_result_n1574 = hxc_l_left_h42c3fe6ecc06;
            int32_t hxc_l_tmp_load_result_n1575 = hxc_l_firstTop;
            DrawRectangle((int32_t)hxc_l_tmp_load_result_n1574, (int32_t)hxc_l_tmp_load_result_n1575, (int32_t)360, (int32_t)54, hxc_l_this1_ha9e27776b3dd);
            struct Color hxc_l_this1_h5a5670834a29 = (struct Color){ .r = 92, .g = 194, .b = 188, .a = 255 };
            int32_t hxc_l_tmp_load_result_n1578 = hxc_l_left_h42c3fe6ecc06;
            int32_t hxc_l_tmp_load_result_n1579 = hxc_l_firstTop;
            DrawRectangleLines((int32_t)hxc_l_tmp_load_result_n1578, (int32_t)hxc_l_tmp_load_result_n1579, (int32_t)360, (int32_t)54, hxc_l_this1_h5a5670834a29);
          }
          struct Color hxc_l_this1_h0043448f89aa = (struct Color){ .r = 242, .g = 249, .b = 245, .a = 255 };
          struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n1582 = hxc_l_uiCatalog;
          hxc_l_gc_roots[540] = (const void *)hxc_l_tmp_load_result_n1582;
          if (hxc_l_tmp_load_result_n1582 == NULL)
          {
            abort();
          }
          hxc_string hxc_l_tmp_instance_call_result_n1584 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_tmp_load_result_n1582, hxc_l_locale, (hxc_string){ (const uint8_t *)"menu_creative", 13, true, NULL });
          hxc_l_tmp_cstring_arg_owner_owner_n478 = hxc_l_tmp_instance_call_result_n1584;
          hxc_string hxc_l_tmp_cstring_arg_owner_borrow_result_n1585 = hxc_l_tmp_cstring_arg_owner_owner_n478;
          int32_t hxc_l_tmp_load_result_n1586 = hxc_l_left_h42c3fe6ecc06;
          int32_t hxc_l_tmp_load_result_n1587 = hxc_l_firstTop;
          struct Color hxc_l_tmp_load_result_n1588 = hxc_l_this1_h0043448f89aa;
          hxc_call_cstring hxc_l_tmp_string_prepare_cstring_result_n1589 = HXC_CALL_CSTRING_INITIALIZER;
          if (hxc_string_prepare_call_cstring(&hxc_l_tmp_cstring_arg_owner_borrow_result_n1585, hxc_default_allocator(), &hxc_l_tmp_string_prepare_cstring_result_n1589) != HXC_STATUS_OK)
          {
            abort();
          }
          DrawText(hxc_l_tmp_string_prepare_cstring_result_n1589.data, (int32_t)hxc_i32_add_wrapping(hxc_l_tmp_load_result_n1586, 28), (int32_t)hxc_i32_add_wrapping(hxc_l_tmp_load_result_n1587, 16), (int32_t)21, hxc_l_tmp_load_result_n1588);
          if (hxc_call_cstring_dispose(&hxc_l_tmp_string_prepare_cstring_result_n1589) != HXC_STATUS_OK)
          {
            abort();
          }
          int32_t hxc_l_top_hd01cb5147373 = hxc_i32_add_wrapping(hxc_i32_add_wrapping(hxc_l_firstTop, 54), 14);
          int32_t hxc_l_left_h2def2e66ae9d = hxc_i32_subtract_wrapping(hxc_l_width_haab4a6d0c8b8 / 2, 180);
          if (hxc_l_selectedMode == 1)
          {
            struct Color hxc_l_this1_had540e7d6ab0 = (struct Color){ .r = 16, .g = 88, .b = 102, .a = 232 };
            int32_t hxc_l_tmp_load_result_n1594 = hxc_l_left_h2def2e66ae9d;
            int32_t hxc_l_tmp_load_result_n1595 = hxc_l_top_hd01cb5147373;
            DrawRectangle((int32_t)hxc_l_tmp_load_result_n1594, (int32_t)hxc_l_tmp_load_result_n1595, (int32_t)360, (int32_t)54, hxc_l_this1_had540e7d6ab0);
            struct Color hxc_l_this1_h56b4b6f2a1f3 = (struct Color){ .r = 255, .g = 190, .b = 55, .a = 255 };
            int32_t hxc_l_tmp_load_result_n1598 = hxc_l_left_h2def2e66ae9d;
            int32_t hxc_l_tmp_load_result_n1599 = hxc_l_top_hd01cb5147373;
            DrawRectangleLines((int32_t)hxc_l_tmp_load_result_n1598, (int32_t)hxc_l_tmp_load_result_n1599, (int32_t)360, (int32_t)54, hxc_l_this1_h56b4b6f2a1f3);
          }
          else
          {
            struct Color hxc_l_this1_h82475422782a = (struct Color){ .r = 6, .g = 26, .b = 36, .a = 218 };
            int32_t hxc_l_tmp_load_result_n1602 = hxc_l_left_h2def2e66ae9d;
            int32_t hxc_l_tmp_load_result_n1603 = hxc_l_top_hd01cb5147373;
            DrawRectangle((int32_t)hxc_l_tmp_load_result_n1602, (int32_t)hxc_l_tmp_load_result_n1603, (int32_t)360, (int32_t)54, hxc_l_this1_h82475422782a);
            struct Color hxc_l_this1_h795baea2f3d6 = (struct Color){ .r = 92, .g = 194, .b = 188, .a = 255 };
            int32_t hxc_l_tmp_load_result_n1606 = hxc_l_left_h2def2e66ae9d;
            int32_t hxc_l_tmp_load_result_n1607 = hxc_l_top_hd01cb5147373;
            DrawRectangleLines((int32_t)hxc_l_tmp_load_result_n1606, (int32_t)hxc_l_tmp_load_result_n1607, (int32_t)360, (int32_t)54, hxc_l_this1_h795baea2f3d6);
          }
          struct Color hxc_l_this1_hc48147f6f3f8 = (struct Color){ .r = 242, .g = 249, .b = 245, .a = 255 };
          struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n1610 = hxc_l_uiCatalog;
          hxc_l_gc_roots[541] = (const void *)hxc_l_tmp_load_result_n1610;
          if (hxc_l_tmp_load_result_n1610 == NULL)
          {
            abort();
          }
          hxc_string hxc_l_tmp_instance_call_result_n1612 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_tmp_load_result_n1610, hxc_l_locale, (hxc_string){ (const uint8_t *)"menu_adventure", 14, true, NULL });
          hxc_l_tmp_cstring_arg_owner_owner_n486 = hxc_l_tmp_instance_call_result_n1612;
          hxc_string hxc_l_tmp_cstring_arg_owner_borrow_result_n1613 = hxc_l_tmp_cstring_arg_owner_owner_n486;
          int32_t hxc_l_tmp_load_result_n1614 = hxc_l_left_h2def2e66ae9d;
          int32_t hxc_l_tmp_load_result_n1615 = hxc_l_top_hd01cb5147373;
          struct Color hxc_l_tmp_load_result_n1616 = hxc_l_this1_hc48147f6f3f8;
          hxc_call_cstring hxc_l_tmp_string_prepare_cstring_result_n1617 = HXC_CALL_CSTRING_INITIALIZER;
          if (hxc_string_prepare_call_cstring(&hxc_l_tmp_cstring_arg_owner_borrow_result_n1613, hxc_default_allocator(), &hxc_l_tmp_string_prepare_cstring_result_n1617) != HXC_STATUS_OK)
          {
            abort();
          }
          DrawText(hxc_l_tmp_string_prepare_cstring_result_n1617.data, (int32_t)hxc_i32_add_wrapping(hxc_l_tmp_load_result_n1614, 28), (int32_t)hxc_i32_add_wrapping(hxc_l_tmp_load_result_n1615, 16), (int32_t)21, hxc_l_tmp_load_result_n1616);
          if (hxc_call_cstring_dispose(&hxc_l_tmp_string_prepare_cstring_result_n1617) != HXC_STATUS_OK)
          {
            abort();
          }
          int32_t hxc_l_top_h0ab23593f951 = hxc_i32_add_wrapping(hxc_l_firstTop, 136);
          int32_t hxc_l_left_h3b3231470951 = hxc_i32_subtract_wrapping(hxc_l_width_haab4a6d0c8b8 / 2, 180);
          struct Color hxc_l_this1_h8122788b9413 = (struct Color){ .r = 6, .g = 26, .b = 36, .a = 218 };
          int32_t hxc_l_tmp_load_result_n1621 = hxc_l_left_h3b3231470951;
          int32_t hxc_l_tmp_load_result_n1622 = hxc_l_top_h0ab23593f951;
          DrawRectangle((int32_t)hxc_l_tmp_load_result_n1621, (int32_t)hxc_l_tmp_load_result_n1622, (int32_t)360, (int32_t)54, hxc_l_this1_h8122788b9413);
          struct Color hxc_l_this1_h094d670388cd = (struct Color){ .r = 92, .g = 194, .b = 188, .a = 255 };
          int32_t hxc_l_tmp_load_result_n1625 = hxc_l_left_h3b3231470951;
          int32_t hxc_l_tmp_load_result_n1626 = hxc_l_top_h0ab23593f951;
          DrawRectangleLines((int32_t)hxc_l_tmp_load_result_n1625, (int32_t)hxc_l_tmp_load_result_n1626, (int32_t)360, (int32_t)54, hxc_l_this1_h094d670388cd);
          struct Color hxc_l_this1_hf54fb7f3e15a = (struct Color){ .r = 242, .g = 249, .b = 245, .a = 255 };
          struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n1629 = hxc_l_uiCatalog;
          hxc_l_gc_roots[542] = (const void *)hxc_l_tmp_load_result_n1629;
          if (hxc_l_tmp_load_result_n1629 == NULL)
          {
            abort();
          }
          hxc_string hxc_l_tmp_instance_call_result_n1631 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_tmp_load_result_n1629, hxc_l_locale, (hxc_string){ (const uint8_t *)"menu_editor", 11, true, NULL });
          hxc_l_tmp_cstring_arg_owner_owner_n492 = hxc_l_tmp_instance_call_result_n1631;
          hxc_string hxc_l_tmp_cstring_arg_owner_borrow_result_n1632 = hxc_l_tmp_cstring_arg_owner_owner_n492;
          int32_t hxc_l_tmp_load_result_n1633 = hxc_l_left_h3b3231470951;
          int32_t hxc_l_tmp_load_result_n1634 = hxc_l_top_h0ab23593f951;
          struct Color hxc_l_tmp_load_result_n1635 = hxc_l_this1_hf54fb7f3e15a;
          hxc_call_cstring hxc_l_tmp_string_prepare_cstring_result_n1636 = HXC_CALL_CSTRING_INITIALIZER;
          if (hxc_string_prepare_call_cstring(&hxc_l_tmp_cstring_arg_owner_borrow_result_n1632, hxc_default_allocator(), &hxc_l_tmp_string_prepare_cstring_result_n1636) != HXC_STATUS_OK)
          {
            abort();
          }
          DrawText(hxc_l_tmp_string_prepare_cstring_result_n1636.data, (int32_t)hxc_i32_add_wrapping(hxc_l_tmp_load_result_n1633, 28), (int32_t)hxc_i32_add_wrapping(hxc_l_tmp_load_result_n1634, 16), (int32_t)21, hxc_l_tmp_load_result_n1635);
          if (hxc_call_cstring_dispose(&hxc_l_tmp_string_prepare_cstring_result_n1636) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_string hxc_l_tmp_call_result_n1638 = hxc_caxecraft_input_ControlPrompts_menuInstructionsMessage(hxc_l_promptDevice);
          hxc_l_message_hd6c6adec3062 = hxc_l_tmp_call_result_n1638;
          int32_t hxc_l_x_h126c550929dc = hxc_i32_subtract_wrapping(hxc_l_width_haab4a6d0c8b8 / 2, 330);
          struct Color hxc_l_this1_h9fcc4808f5b3 = (struct Color){ .r = 229, .g = 241, .b = 235, .a = 255 };
          struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n1641 = hxc_l_uiCatalog;
          hxc_l_gc_roots[543] = (const void *)hxc_l_tmp_load_result_n1641;
          if (hxc_l_tmp_load_result_n1641 == NULL)
          {
            abort();
          }
          int32_t hxc_l_tmp_load_result_n1642 = hxc_l_locale;
          hxc_string hxc_l_tmp_instance_call_result_n1644 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_tmp_load_result_n1641, hxc_l_tmp_load_result_n1642, hxc_l_message_hd6c6adec3062);
          hxc_l_tmp_cstring_arg_owner_owner_n496 = hxc_l_tmp_instance_call_result_n1644;
          hxc_string hxc_l_tmp_cstring_arg_owner_borrow_result_n1645 = hxc_l_tmp_cstring_arg_owner_owner_n496;
          int32_t hxc_l_tmp_load_result_n1646 = hxc_l_x_h126c550929dc;
          int32_t hxc_l_tmp_load_result_n1647 = hxc_l_height_h6c77f1d7678a;
          struct Color hxc_l_tmp_load_result_n1648 = hxc_l_this1_h9fcc4808f5b3;
          hxc_call_cstring hxc_l_tmp_string_prepare_cstring_result_n1649 = HXC_CALL_CSTRING_INITIALIZER;
          if (hxc_string_prepare_call_cstring(&hxc_l_tmp_cstring_arg_owner_borrow_result_n1645, hxc_default_allocator(), &hxc_l_tmp_string_prepare_cstring_result_n1649) != HXC_STATUS_OK)
          {
            abort();
          }
          DrawText(hxc_l_tmp_string_prepare_cstring_result_n1649.data, (int32_t)hxc_l_tmp_load_result_n1646, (int32_t)hxc_i32_subtract_wrapping(hxc_l_tmp_load_result_n1647, 58), (int32_t)16, hxc_l_tmp_load_result_n1648);
          if (hxc_call_cstring_dispose(&hxc_l_tmp_string_prepare_cstring_result_n1649) != HXC_STATUS_OK)
          {
            abort();
          }
          hxc_string hxc_l_tmp_call_result_n1651 = hxc_caxecraft_input_ControlPrompts_controlsMessage(hxc_l_promptDevice);
          hxc_l_message_h36c6d9050e2b = hxc_l_tmp_call_result_n1651;
          struct Color hxc_l_this1_hc7dcbae38cb1 = (struct Color){ .r = 142, .g = 210, .b = 205, .a = 255 };
          struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n1653 = hxc_l_uiCatalog;
          hxc_l_gc_roots[544] = (const void *)hxc_l_tmp_load_result_n1653;
          if (hxc_l_tmp_load_result_n1653 == NULL)
          {
            abort();
          }
          int32_t hxc_l_tmp_load_result_n1654 = hxc_l_locale;
          hxc_string hxc_l_tmp_instance_call_result_n1656 = hxc_caxecraft_localization_RuntimeUiCatalog_text(hxc_l_tmp_load_result_n1653, hxc_l_tmp_load_result_n1654, hxc_l_message_h36c6d9050e2b);
          hxc_l_tmp_cstring_arg_owner_owner_n499 = hxc_l_tmp_instance_call_result_n1656;
          hxc_string hxc_l_tmp_cstring_arg_owner_borrow_result_n1657 = hxc_l_tmp_cstring_arg_owner_owner_n499;
          int32_t hxc_l_tmp_load_result_n1658 = hxc_l_height_h6c77f1d7678a;
          struct Color hxc_l_tmp_load_result_n1659 = hxc_l_this1_hc7dcbae38cb1;
          hxc_call_cstring hxc_l_tmp_string_prepare_cstring_result_n1660 = HXC_CALL_CSTRING_INITIALIZER;
          if (hxc_string_prepare_call_cstring(&hxc_l_tmp_cstring_arg_owner_borrow_result_n1657, hxc_default_allocator(), &hxc_l_tmp_string_prepare_cstring_result_n1660) != HXC_STATUS_OK)
          {
            abort();
          }
          DrawText(hxc_l_tmp_string_prepare_cstring_result_n1660.data, (int32_t)18, (int32_t)hxc_i32_subtract_wrapping(hxc_l_tmp_load_result_n1658, 30), (int32_t)13, hxc_l_tmp_load_result_n1659);
          if (hxc_call_cstring_dispose(&hxc_l_tmp_string_prepare_cstring_result_n1660) != HXC_STATUS_OK)
          {
            abort();
          }
          int32_t hxc_l_tmp_load_result_n1661 = hxc_l_selectedMode;
          bool hxc_l_tmp_short_circuit_result_n500 = hxc_l_tmp_load_result_n1661 == 1;
          if (hxc_l_tmp_load_result_n1661 == 1)
          {
            hxc_string hxc_l_tmp_load_result_n1662 = hxc_l_adventureTagline;
            if (hxc_l_tmp_load_result_n1662.data == NULL)
            {
              abort();
            }
            int32_t hxc_l_tmp_string_length_result_n1663;
            if (hxc_string_haxe_length(hxc_l_tmp_load_result_n1662, &hxc_l_tmp_string_length_result_n1663) != HXC_STATUS_OK)
            {
              abort();
            }
            hxc_l_tmp_short_circuit_result_n500 = hxc_l_tmp_string_length_result_n1663 > 0;
          }
          if (hxc_l_tmp_short_circuit_result_n500)
          {
            int32_t hxc_l_x_hbf1a076d6638 = hxc_i32_subtract_wrapping(hxc_l_width_haab4a6d0c8b8 / 2, 230);
            struct Color hxc_l_this1_h52c58a2cb611 = (struct Color){ .r = 255, .g = 205, .b = 91, .a = 255 };
            hxc_string hxc_l_tmp_load_result_n1667 = hxc_l_adventureTagline;
            int32_t hxc_l_tmp_load_result_n1668 = hxc_l_x_hbf1a076d6638;
            int32_t hxc_l_tmp_load_result_n1669 = hxc_l_firstTop;
            struct Color hxc_l_tmp_load_result_n1670 = hxc_l_this1_h52c58a2cb611;
            hxc_call_cstring hxc_l_tmp_string_prepare_cstring_result_n1671 = HXC_CALL_CSTRING_INITIALIZER;
            if (hxc_string_prepare_call_cstring(&hxc_l_tmp_load_result_n1667, hxc_default_allocator(), &hxc_l_tmp_string_prepare_cstring_result_n1671) != HXC_STATUS_OK)
            {
              abort();
            }
            DrawText(hxc_l_tmp_string_prepare_cstring_result_n1671.data, (int32_t)hxc_l_tmp_load_result_n1668, (int32_t)hxc_i32_subtract_wrapping(hxc_l_tmp_load_result_n1669, 36), (int32_t)17, hxc_l_tmp_load_result_n1670);
            if (hxc_call_cstring_dispose(&hxc_l_tmp_string_prepare_cstring_result_n1671) != HXC_STATUS_OK)
            {
              abort();
            }
          }
          if (hxc_string_release(&hxc_l_tmp_cstring_arg_owner_owner_n499) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_message_h36c6d9050e2b) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_cstring_arg_owner_owner_n496) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_message_hd6c6adec3062) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_cstring_arg_owner_owner_n492) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_cstring_arg_owner_owner_n486) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_cstring_arg_owner_owner_n478) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_adventureTagline) != HXC_STATUS_OK)
          {
            abort();
          }
          if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n448) != HXC_STATUS_OK)
          {
            abort();
          }
        }
        else
        {
          if (hxc_l_onCampaignSelect)
          {
            hxc_l_gc_roots[545] = (const void *)hxc_l_campaign;
            struct hxc_caxecraft_content_CampaignManifest *hxc_l_selectedCampaign_h1afc4c016729 = hxc_l_campaign;
            hxc_l_gc_roots[546] = (const void *)hxc_l_selectedCampaign_h1afc4c016729;
            hxc_l_gc_roots[547] = (const void *)NULL;
            if (hxc_l_selectedCampaign_h1afc4c016729 == NULL)
            {
              enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n1676 = hxc_caxecraft_app_AppScreen_closeCampaignSelection(hxc_l_screen);
              hxc_l_screen = hxc_l_tmp_call_result_n1676;
            }
            else
            {
              hxc_string hxc_l_locale1_hb1115936e349 = { 0 };
              switch (hxc_l_locale) {
                case 0:
                  {
                    hxc_l_locale1_hb1115936e349 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                    if (hxc_string_retain(hxc_l_locale1_hb1115936e349) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    break;
                  }
                case 1:
                  {
                    hxc_l_locale1_hb1115936e349 = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                    if (hxc_string_retain(hxc_l_locale1_hb1115936e349) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    break;
                  }
                default:
                  {
                    hxc_l_locale1_hb1115936e349 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                    if (hxc_string_retain(hxc_l_locale1_hb1115936e349) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    break;
                  }
              }
              hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n1678 = hxc_l_locale1_hb1115936e349;
              hxc_l_tmp_managed_flow_owner_n505 = hxc_l_tmp_managed_flow_carrier_move_result_n1678;
              struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1679 = hxc_l_levelView_h37960af8bef4;
              hxc_l_gc_roots[548] = (const void *)hxc_l_tmp_load_result_n1679;
              if (hxc_l_tmp_load_result_n1679 == NULL)
              {
                abort();
              }
              struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n1680 = (*hxc_l_tmp_load_result_n1679).hxc_levelPresentation;
              hxc_l_gc_roots[549] = (const void *)hxc_l_tmp_class_field_load_result_n1680;
              struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_this_hb83e44b3da32 = hxc_l_tmp_class_field_load_result_n1680;
              struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n1681 = hxc_l_this_hb83e44b3da32;
              hxc_l_gc_roots[550] = (const void *)hxc_l_tmp_load_result_n1681;
              if (hxc_l_tmp_load_result_n1681 == NULL)
              {
                abort();
              }
              struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n1682 = hxc_l_this_hb83e44b3da32;
              hxc_l_gc_roots[551] = (const void *)hxc_l_tmp_load_result_n1682;
              if (hxc_l_tmp_load_result_n1682 == NULL)
              {
                abort();
              }
              struct hxc_caxecraft_scenario_ScenarioText hxc_l_tmp_class_field_load_result_n1683 = (*hxc_l_tmp_load_result_n1682).hxc_title;
              hxc_string hxc_l_tmp_instance_call_result_n1685 = hxc_caxecraft_content_RuntimeLevelPresentation_resolve(hxc_l_tmp_load_result_n1681, hxc_l_tmp_class_field_load_result_n1683, hxc_l_tmp_managed_flow_owner_n505);
              hxc_l_tmp = hxc_l_tmp_instance_call_result_n1685;
              hxc_string hxc_l_locale1_he8bdcb60b2f6 = { 0 };
              switch (hxc_l_locale) {
                case 0:
                  {
                    hxc_l_locale1_he8bdcb60b2f6 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                    if (hxc_string_retain(hxc_l_locale1_he8bdcb60b2f6) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    break;
                  }
                case 1:
                  {
                    hxc_l_locale1_he8bdcb60b2f6 = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                    if (hxc_string_retain(hxc_l_locale1_he8bdcb60b2f6) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    break;
                  }
                default:
                  {
                    hxc_l_locale1_he8bdcb60b2f6 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                    if (hxc_string_retain(hxc_l_locale1_he8bdcb60b2f6) != HXC_STATUS_OK)
                    {
                      abort();
                    }
                    break;
                  }
              }
              hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n1687 = hxc_l_locale1_he8bdcb60b2f6;
              hxc_l_tmp_managed_flow_owner_n509 = hxc_l_tmp_managed_flow_carrier_move_result_n1687;
              struct Texture hxc_l_tmp_load_result_n1688 = hxc_l_titleTexture;
              bool hxc_l_tmp_load_result_n1689 = hxc_l_titleTextureReady;
              struct Texture hxc_l_tmp_load_result_n1690 = hxc_l_wordmarkTexture;
              bool hxc_l_tmp_load_result_n1691 = hxc_l_wordmarkTextureReady;
              struct hxc_caxecraft_content_CampaignManifest *hxc_l_tmp_load_result_n1692 = hxc_l_selectedCampaign_h1afc4c016729;
              hxc_l_gc_roots[552] = (const void *)hxc_l_tmp_load_result_n1692;
              int32_t hxc_l_tmp_load_result_n1693 = hxc_l_locale;
              struct hxc_caxecraft_localization_RuntimeUiCatalog *hxc_l_tmp_load_result_n1694 = hxc_l_uiCatalog;
              hxc_l_gc_roots[553] = (const void *)hxc_l_tmp_load_result_n1694;
              int32_t hxc_l_tmp_load_result_n1695 = hxc_l_selectedCampaignLevelIndex;
              hxc_string hxc_l_tmp_load_result_n1696 = hxc_l_tmp;
              struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1697 = hxc_l_levelView_h37960af8bef4;
              hxc_l_gc_roots[554] = (const void *)hxc_l_tmp_load_result_n1697;
              if (hxc_l_tmp_load_result_n1697 == NULL)
              {
                abort();
              }
              struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n1698 = (*hxc_l_tmp_load_result_n1697).hxc_levelPresentation;
              hxc_l_gc_roots[555] = (const void *)hxc_l_tmp_class_field_load_result_n1698;
              if (hxc_l_tmp_class_field_load_result_n1698 == NULL)
              {
                abort();
              }
              hxc_string hxc_l_tmp_instance_call_result_n1700 = hxc_caxecraft_content_RuntimeLevelPresentation_message(hxc_l_tmp_class_field_load_result_n1698, (hxc_string){ (const uint8_t *)"adventure_tagline", 17, true, NULL }, hxc_l_tmp_managed_flow_owner_n509);
              hxc_l_tmp_static_call_argument_9_owner_n510 = hxc_l_tmp_instance_call_result_n1700;
              hxc_string hxc_l_tmp_static_call_argument_9_borrow_result_n1701 = hxc_l_tmp_static_call_argument_9_owner_n510;
              hxc_caxecraft_app_CampaignMenu_draw(hxc_l_tmp_load_result_n1688, hxc_l_tmp_load_result_n1689, hxc_l_tmp_load_result_n1690, hxc_l_tmp_load_result_n1691, hxc_l_tmp_load_result_n1692, hxc_l_tmp_load_result_n1693, hxc_l_tmp_load_result_n1694, hxc_l_tmp_load_result_n1695, hxc_l_tmp_load_result_n1696, hxc_l_tmp_static_call_argument_9_borrow_result_n1701, hxc_l_promptDevice);
              if (hxc_string_release(&hxc_l_tmp_static_call_argument_9_owner_n510) != HXC_STATUS_OK)
              {
                abort();
              }
              if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n509) != HXC_STATUS_OK)
              {
                abort();
              }
              if (hxc_string_release(&hxc_l_tmp) != HXC_STATUS_OK)
              {
                abort();
              }
              if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n505) != HXC_STATUS_OK)
              {
                abort();
              }
            }
          }
          else
          {
            if (hxc_l_onLoading)
            {
              hxc_string hxc_l_tmp_load_result_n1704 = hxc_l_pendingCampaignLabel;
              int32_t hxc_l_tmp_load_result_n1705 = hxc_l_locale;
              hxc_l_gc_roots[556] = (const void *)hxc_l_uiCatalog;
              hxc_caxecraft_app_CaxecraftApp_drawCampaignLoading(hxc_l_tmp_load_result_n1704, hxc_l_tmp_load_result_n1705, hxc_l_uiCatalog);
            }
            else
            {
              if (hxc_l_onEditor)
              {
                struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n1708 = hxc_l_editorScreen;
                hxc_l_gc_roots[557] = (const void *)hxc_l_tmp_load_result_n1708;
                if (hxc_l_tmp_load_result_n1708 == NULL)
                {
                  abort();
                }
                int32_t hxc_l_tmp_load_result_n1709 = hxc_l_locale;
                int32_t hxc_l_tmp_load_result_n1710 = hxc_l_editorNavigationCommand;
                struct hxc_caxecraft_app_HudResources hxc_l_tmp_load_result_n1711 = hxc_l_hudResources;
                struct Texture hxc_l_tmp_load_result_n1712 = hxc_l_terrainTexture;
                bool hxc_l_tmp_load_result_n1713 = hxc_l_terrainTextureReady;
                struct Texture hxc_l_tmp_load_result_n1714 = hxc_l_adventureTerrainTexture;
                bool hxc_l_tmp_load_result_n1715 = hxc_l_adventureTerrainTextureReady;
                hxc_l_gc_roots[558] = (const void *)hxc_l_runtimeTextures;
                hxc_l_gc_roots[559] = (const void *)(struct hxc_caxecraft_app_EditorRenderResources){ .hxc_adventureTerrainTexture = hxc_l_tmp_load_result_n1714, .hxc_adventureTerrainTextureReady = hxc_l_tmp_load_result_n1715, .hxc_runtimeTextures = hxc_l_runtimeTextures, .hxc_shared = hxc_l_tmp_load_result_n1711, .hxc_terrainTexture = hxc_l_tmp_load_result_n1712, .hxc_terrainTextureReady = hxc_l_tmp_load_result_n1713 }.hxc_runtimeTextures;
                struct hxc_caxecraft_app_EditorScreenAction hxc_l_tmp_instance_call_result_n1718 = hxc_caxecraft_app_CaxecraftEditorScreen_draw(hxc_l_tmp_load_result_n1708, hxc_l_tmp_load_result_n1709, hxc_l_tmp_load_result_n1710, (struct hxc_caxecraft_app_EditorRenderResources){ .hxc_adventureTerrainTexture = hxc_l_tmp_load_result_n1714, .hxc_adventureTerrainTextureReady = hxc_l_tmp_load_result_n1715, .hxc_runtimeTextures = hxc_l_runtimeTextures, .hxc_shared = hxc_l_tmp_load_result_n1711, .hxc_terrainTexture = hxc_l_tmp_load_result_n1712, .hxc_terrainTextureReady = hxc_l_tmp_load_result_n1713 });
                hxc_enum_59188943_destroy(&hxc_l_editorActionForFrame);
                hxc_l_editorActionForFrame = hxc_l_tmp_instance_call_result_n1718;
              }
              else
              {
                struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1719 = hxc_l_levelView_h37960af8bef4;
                hxc_l_gc_roots[560] = (const void *)hxc_l_tmp_load_result_n1719;
                if (hxc_l_tmp_load_result_n1719 == NULL)
                {
                  abort();
                }
                struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n1720 = (*hxc_l_tmp_load_result_n1719).hxc_levelPresentation;
                hxc_l_gc_roots[561] = (const void *)hxc_l_tmp_class_field_load_result_n1720;
                if (hxc_l_tmp_class_field_load_result_n1720 == NULL)
                {
                  abort();
                }
                bool hxc_l_tmp_class_field_load_result_n1721 = (*hxc_l_tmp_class_field_load_result_n1720).hxc_environmentAuthored;
                bool hxc_l_hasEnvironment = hxc_l_tmp_class_field_load_result_n1721;
                struct Color hxc_l_color = { 0 };
                if (hxc_l_hasEnvironment)
                {
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1723 = hxc_l_levelView_h37960af8bef4;
                  hxc_l_gc_roots[562] = (const void *)hxc_l_tmp_load_result_n1723;
                  if (hxc_l_tmp_load_result_n1723 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n1724 = (*hxc_l_tmp_load_result_n1723).hxc_levelPresentation;
                  hxc_l_gc_roots[563] = (const void *)hxc_l_tmp_class_field_load_result_n1724;
                  if (hxc_l_tmp_class_field_load_result_n1724 == NULL)
                  {
                    abort();
                  }
                  int32_t hxc_l_tmp_class_field_load_result_n1725 = (*hxc_l_tmp_class_field_load_result_n1724).hxc_environmentSkyRedValue;
                  int32_t hxc_l_r = hxc_l_tmp_class_field_load_result_n1725;
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1726 = hxc_l_levelView_h37960af8bef4;
                  hxc_l_gc_roots[564] = (const void *)hxc_l_tmp_load_result_n1726;
                  if (hxc_l_tmp_load_result_n1726 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n1727 = (*hxc_l_tmp_load_result_n1726).hxc_levelPresentation;
                  hxc_l_gc_roots[565] = (const void *)hxc_l_tmp_class_field_load_result_n1727;
                  if (hxc_l_tmp_class_field_load_result_n1727 == NULL)
                  {
                    abort();
                  }
                  int32_t hxc_l_tmp_class_field_load_result_n1728 = (*hxc_l_tmp_class_field_load_result_n1727).hxc_environmentSkyGreenValue;
                  int32_t hxc_l_g_h632aad48ad36 = hxc_l_tmp_class_field_load_result_n1728;
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1729 = hxc_l_levelView_h37960af8bef4;
                  hxc_l_gc_roots[566] = (const void *)hxc_l_tmp_load_result_n1729;
                  if (hxc_l_tmp_load_result_n1729 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n1730 = (*hxc_l_tmp_load_result_n1729).hxc_levelPresentation;
                  hxc_l_gc_roots[567] = (const void *)hxc_l_tmp_class_field_load_result_n1730;
                  if (hxc_l_tmp_class_field_load_result_n1730 == NULL)
                  {
                    abort();
                  }
                  int32_t hxc_l_tmp_class_field_load_result_n1731 = (*hxc_l_tmp_class_field_load_result_n1730).hxc_environmentSkyBlueValue;
                  int32_t hxc_l_b = hxc_l_tmp_class_field_load_result_n1731;
                  int32_t hxc_l_a = 255;
                  int32_t hxc_l_tmp_load_result_n1732 = hxc_l_r;
                  int32_t hxc_l_tmp_conditional_result_n518 = 0;
                  if (hxc_l_tmp_load_result_n1732 < 0)
                  {
                    hxc_l_tmp_conditional_result_n518 = 0;
                  }
                  else
                  {
                    int32_t hxc_l_tmp_load_result_n1733 = hxc_l_r;
                    int32_t hxc_l_tmp_conditional_result_n519 = 0;
                    if (hxc_l_tmp_load_result_n1733 > 255)
                    {
                      hxc_l_tmp_conditional_result_n519 = 255;
                    }
                    else
                    {
                      hxc_l_tmp_conditional_result_n519 = hxc_l_r;
                    }
                    hxc_l_tmp_conditional_result_n518 = hxc_l_tmp_conditional_result_n519;
                  }
                  uint8_t hxc_l_red_hc3beece3cf56 = (uint8_t)hxc_l_tmp_conditional_result_n518;
                  int32_t hxc_l_tmp_load_result_n1737 = hxc_l_g_h632aad48ad36;
                  int32_t hxc_l_tmp_conditional_result_n521 = 0;
                  if (hxc_l_tmp_load_result_n1737 < 0)
                  {
                    hxc_l_tmp_conditional_result_n521 = 0;
                  }
                  else
                  {
                    int32_t hxc_l_tmp_load_result_n1738 = hxc_l_g_h632aad48ad36;
                    int32_t hxc_l_tmp_conditional_result_n522 = 0;
                    if (hxc_l_tmp_load_result_n1738 > 255)
                    {
                      hxc_l_tmp_conditional_result_n522 = 255;
                    }
                    else
                    {
                      hxc_l_tmp_conditional_result_n522 = hxc_l_g_h632aad48ad36;
                    }
                    hxc_l_tmp_conditional_result_n521 = hxc_l_tmp_conditional_result_n522;
                  }
                  uint8_t hxc_l_green_h83b22be8410b = (uint8_t)hxc_l_tmp_conditional_result_n521;
                  int32_t hxc_l_tmp_load_result_n1742 = hxc_l_b;
                  int32_t hxc_l_tmp_conditional_result_n524 = 0;
                  if (hxc_l_tmp_load_result_n1742 < 0)
                  {
                    hxc_l_tmp_conditional_result_n524 = 0;
                  }
                  else
                  {
                    int32_t hxc_l_tmp_load_result_n1743 = hxc_l_b;
                    int32_t hxc_l_tmp_conditional_result_n525 = 0;
                    if (hxc_l_tmp_load_result_n1743 > 255)
                    {
                      hxc_l_tmp_conditional_result_n525 = 255;
                    }
                    else
                    {
                      hxc_l_tmp_conditional_result_n525 = hxc_l_b;
                    }
                    hxc_l_tmp_conditional_result_n524 = hxc_l_tmp_conditional_result_n525;
                  }
                  uint8_t hxc_l_blue_h4655c518917f = (uint8_t)hxc_l_tmp_conditional_result_n524;
                  int32_t hxc_l_tmp_load_result_n1747 = hxc_l_a;
                  int32_t hxc_l_tmp_conditional_result_n527 = 0;
                  if (hxc_l_tmp_load_result_n1747 < 0)
                  {
                    hxc_l_tmp_conditional_result_n527 = 0;
                  }
                  else
                  {
                    int32_t hxc_l_tmp_load_result_n1748 = hxc_l_a;
                    int32_t hxc_l_tmp_conditional_result_n528 = 0;
                    if (hxc_l_tmp_load_result_n1748 > 255)
                    {
                      hxc_l_tmp_conditional_result_n528 = 255;
                    }
                    else
                    {
                      hxc_l_tmp_conditional_result_n528 = hxc_l_a;
                    }
                    hxc_l_tmp_conditional_result_n527 = hxc_l_tmp_conditional_result_n528;
                  }
                  uint8_t hxc_l_alpha_h01742dc82024 = (uint8_t)hxc_l_tmp_conditional_result_n527;
                  uint8_t hxc_l_tmp_load_result_n1752 = hxc_l_red_hc3beece3cf56;
                  uint8_t hxc_l_tmp_load_result_n1753 = hxc_l_green_h83b22be8410b;
                  uint8_t hxc_l_tmp_load_result_n1754 = hxc_l_blue_h4655c518917f;
                  hxc_l_color = (struct Color){ .r = hxc_l_tmp_load_result_n1752, .g = hxc_l_tmp_load_result_n1753, .b = hxc_l_tmp_load_result_n1754, .a = hxc_l_alpha_h01742dc82024 };
                }
                else
                {
                  hxc_l_color = (struct Color){ .r = 126, .g = 190, .b = 201, .a = 255 };
                }
                ClearBackground(hxc_l_color);
                BeginMode3D(hxc_l_camera);
                hxc_l_gc_roots[568] = (const void *)hxc_l_preparedPortal;
                struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_portal_ha6857d884a16 = hxc_l_preparedPortal;
                if (hxc_l_screen == hxc_caxecraft_app_AppScreen_EditorTestPlay)
                {
                  hxc_l_gc_roots[569] = (const void *)NULL;
                  hxc_l_portal_ha6857d884a16 = NULL;
                }
                bool hxc_l_portalVisible = { 0 };
                hxc_l_gc_roots[570] = (const void *)hxc_l_portal_ha6857d884a16;
                hxc_l_gc_roots[571] = (const void *)NULL;
                if (hxc_l_portal_ha6857d884a16 != NULL)
                {
                  double hxc_l_tmp_record_field_load_result_n1764 = hxc_l_renderPosition.hxc_x;
                  hxc_l_gc_roots[572] = (const void *)hxc_l_portal_ha6857d884a16;
                  double hxc_l_tmp_class_field_load_result_n1766 = (*hxc_l_portal_ha6857d884a16).hxc_sourceCenterXValue;
                  double hxc_l_dx = hxc_l_tmp_record_field_load_result_n1764 - hxc_l_tmp_class_field_load_result_n1766;
                  double hxc_l_tmp_record_field_load_result_n1767 = hxc_l_renderPosition.hxc_z;
                  hxc_l_gc_roots[573] = (const void *)hxc_l_portal_ha6857d884a16;
                  double hxc_l_tmp_class_field_load_result_n1769 = (*hxc_l_portal_ha6857d884a16).hxc_sourceCenterZValue;
                  double hxc_l_dz = hxc_l_tmp_record_field_load_result_n1767 - hxc_l_tmp_class_field_load_result_n1769;
                  double hxc_l_tmp_load_result_n1770 = hxc_l_dx;
                  double hxc_l_tmp_load_result_n1771 = hxc_l_dx;
                  double hxc_l_tmp_load_result_n1772 = hxc_l_dz;
                  hxc_l_portalVisible = hxc_l_tmp_load_result_n1770 * hxc_l_tmp_load_result_n1771 + hxc_l_tmp_load_result_n1772 * hxc_l_dz <= 100.0;
                }
                else
                {
                  hxc_l_portalVisible = false;
                }
                if (hxc_l_hasEnvironment)
                {
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1775 = hxc_l_levelView_h37960af8bef4;
                  hxc_l_gc_roots[574] = (const void *)hxc_l_tmp_load_result_n1775;
                  if (hxc_l_tmp_load_result_n1775 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n1776 = (*hxc_l_tmp_load_result_n1775).hxc_levelPresentation;
                  hxc_l_gc_roots[575] = (const void *)hxc_l_tmp_class_field_load_result_n1776;
                  if (hxc_l_tmp_class_field_load_result_n1776 == NULL)
                  {
                    abort();
                  }
                  bool hxc_l_tmp_class_field_load_result_n1777 = (*hxc_l_tmp_class_field_load_result_n1776).hxc_environmentHasSunValue;
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1778 = hxc_l_levelView_h37960af8bef4;
                  hxc_l_gc_roots[576] = (const void *)hxc_l_tmp_load_result_n1778;
                  if (hxc_l_tmp_load_result_n1778 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n1779 = (*hxc_l_tmp_load_result_n1778).hxc_levelPresentation;
                  hxc_l_gc_roots[577] = (const void *)hxc_l_tmp_class_field_load_result_n1779;
                  if (hxc_l_tmp_class_field_load_result_n1779 == NULL)
                  {
                    abort();
                  }
                  int32_t hxc_l_tmp_class_field_load_result_n1780 = (*hxc_l_tmp_class_field_load_result_n1779).hxc_environmentSunXValue;
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1781 = hxc_l_levelView_h37960af8bef4;
                  hxc_l_gc_roots[578] = (const void *)hxc_l_tmp_load_result_n1781;
                  if (hxc_l_tmp_load_result_n1781 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n1782 = (*hxc_l_tmp_load_result_n1781).hxc_levelPresentation;
                  hxc_l_gc_roots[579] = (const void *)hxc_l_tmp_class_field_load_result_n1782;
                  if (hxc_l_tmp_class_field_load_result_n1782 == NULL)
                  {
                    abort();
                  }
                  int32_t hxc_l_tmp_class_field_load_result_n1783 = (*hxc_l_tmp_class_field_load_result_n1782).hxc_environmentSunYValue;
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1784 = hxc_l_levelView_h37960af8bef4;
                  hxc_l_gc_roots[580] = (const void *)hxc_l_tmp_load_result_n1784;
                  if (hxc_l_tmp_load_result_n1784 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n1785 = (*hxc_l_tmp_load_result_n1784).hxc_levelPresentation;
                  hxc_l_gc_roots[581] = (const void *)hxc_l_tmp_class_field_load_result_n1785;
                  if (hxc_l_tmp_class_field_load_result_n1785 == NULL)
                  {
                    abort();
                  }
                  int32_t hxc_l_tmp_class_field_load_result_n1786 = (*hxc_l_tmp_class_field_load_result_n1785).hxc_environmentSunZValue;
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1787 = hxc_l_levelView_h37960af8bef4;
                  hxc_l_gc_roots[582] = (const void *)hxc_l_tmp_load_result_n1787;
                  if (hxc_l_tmp_load_result_n1787 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n1788 = (*hxc_l_tmp_load_result_n1787).hxc_levelPresentation;
                  hxc_l_gc_roots[583] = (const void *)hxc_l_tmp_class_field_load_result_n1788;
                  if (hxc_l_tmp_class_field_load_result_n1788 == NULL)
                  {
                    abort();
                  }
                  int32_t hxc_l_tmp_class_field_load_result_n1789 = (*hxc_l_tmp_class_field_load_result_n1788).hxc_environmentSunRadiusMilliValue;
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1790 = hxc_l_levelView_h37960af8bef4;
                  hxc_l_gc_roots[584] = (const void *)hxc_l_tmp_load_result_n1790;
                  if (hxc_l_tmp_load_result_n1790 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n1791 = (*hxc_l_tmp_load_result_n1790).hxc_levelPresentation;
                  hxc_l_gc_roots[585] = (const void *)hxc_l_tmp_class_field_load_result_n1791;
                  if (hxc_l_tmp_class_field_load_result_n1791 == NULL)
                  {
                    abort();
                  }
                  int32_t hxc_l_tmp_class_field_load_result_n1792 = (*hxc_l_tmp_class_field_load_result_n1791).hxc_environmentCloudCountValue;
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1793 = hxc_l_levelView_h37960af8bef4;
                  hxc_l_gc_roots[586] = (const void *)hxc_l_tmp_load_result_n1793;
                  if (hxc_l_tmp_load_result_n1793 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n1794 = (*hxc_l_tmp_load_result_n1793).hxc_levelPresentation;
                  hxc_l_gc_roots[587] = (const void *)hxc_l_tmp_class_field_load_result_n1794;
                  if (hxc_l_tmp_class_field_load_result_n1794 == NULL)
                  {
                    abort();
                  }
                  int32_t hxc_l_tmp_class_field_load_result_n1795 = (*hxc_l_tmp_class_field_load_result_n1794).hxc_environmentCloudSpeedMilliValue;
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1796 = hxc_l_levelView_h37960af8bef4;
                  hxc_l_gc_roots[588] = (const void *)hxc_l_tmp_load_result_n1796;
                  if (hxc_l_tmp_load_result_n1796 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n1797 = (*hxc_l_tmp_load_result_n1796).hxc_levelPresentation;
                  hxc_l_gc_roots[589] = (const void *)hxc_l_tmp_class_field_load_result_n1797;
                  if (hxc_l_tmp_class_field_load_result_n1797 == NULL)
                  {
                    abort();
                  }
                  int32_t hxc_l_tmp_class_field_load_result_n1798 = (*hxc_l_tmp_class_field_load_result_n1797).hxc_environmentCloudSeedValue;
                  double hxc_l_tmp_load_result_n1799 = hxc_l_eyeX;
                  double hxc_l_tmp_load_result_n1800 = hxc_l_eyeY;
                  double hxc_l_tmp_load_result_n1801 = hxc_l_eyeZ;
                  hxc_caxecraft_app_CaxecraftApp_drawWorldSunAndClouds(hxc_l_tmp_class_field_load_result_n1777, hxc_l_tmp_class_field_load_result_n1780, hxc_l_tmp_class_field_load_result_n1783, hxc_l_tmp_class_field_load_result_n1786, hxc_l_tmp_class_field_load_result_n1789, hxc_l_tmp_class_field_load_result_n1792, hxc_l_tmp_class_field_load_result_n1795, hxc_l_tmp_class_field_load_result_n1798, hxc_l_tmp_load_result_n1799, hxc_l_tmp_load_result_n1800, hxc_l_tmp_load_result_n1801, (double)hxc_l_completedTicks * 0.05);
                  bool hxc_l_tmp_load_result_n1803 = hxc_l_portalVisible;
                  int32_t hxc_l_tmp_conditional_result_n534 = 0;
                  if (!hxc_l_tmp_load_result_n1803)
                  {
                    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1804 = hxc_l_levelView_h37960af8bef4;
                    hxc_l_gc_roots[590] = (const void *)hxc_l_tmp_load_result_n1804;
                    if (hxc_l_tmp_load_result_n1804 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n1805 = (*hxc_l_tmp_load_result_n1804).hxc_levelPresentation;
                    hxc_l_gc_roots[591] = (const void *)hxc_l_tmp_class_field_load_result_n1805;
                    if (hxc_l_tmp_class_field_load_result_n1805 == NULL)
                    {
                      abort();
                    }
                    int32_t hxc_l_tmp_class_field_load_result_n1806 = (*hxc_l_tmp_class_field_load_result_n1805).hxc_environmentHorizonMaskValue;
                    hxc_l_tmp_conditional_result_n534 = hxc_l_tmp_class_field_load_result_n1806;
                  }
                  else
                  {
                    struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1807 = hxc_l_levelView_h37960af8bef4;
                    hxc_l_gc_roots[592] = (const void *)hxc_l_tmp_load_result_n1807;
                    if (hxc_l_tmp_load_result_n1807 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n1808 = (*hxc_l_tmp_load_result_n1807).hxc_levelPresentation;
                    hxc_l_gc_roots[593] = (const void *)hxc_l_tmp_class_field_load_result_n1808;
                    if (hxc_l_tmp_class_field_load_result_n1808 == NULL)
                    {
                      abort();
                    }
                    int32_t hxc_l_tmp_class_field_load_result_n1809 = (*hxc_l_tmp_class_field_load_result_n1808).hxc_environmentHorizonMaskValue;
                    struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_tmp_load_result_n1810 = hxc_l_portal_ha6857d884a16;
                    hxc_l_gc_roots[594] = (const void *)hxc_l_tmp_load_result_n1810;
                    if (hxc_l_tmp_load_result_n1810 == NULL)
                    {
                      abort();
                    }
                    int32_t hxc_l_tmp_class_field_load_result_n1811 = (*hxc_l_tmp_load_result_n1810).hxc_sourceEdgeMaskValue;
                    hxc_l_tmp_conditional_result_n534 = hxc_i32_bit_and(hxc_l_tmp_class_field_load_result_n1809, hxc_i32_bit_not(hxc_l_tmp_class_field_load_result_n1811));
                  }
                  int32_t hxc_l_horizonMask = hxc_l_tmp_conditional_result_n534;
                  if (hxc_l_self == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_app_DistantHorizonRenderer *hxc_l_tmp_owned_class_field_address_n1813 = &(*hxc_l_self).hxc_distantHorizonRenderer;
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1814 = hxc_l_levelView_h37960af8bef4;
                  hxc_l_gc_roots[595] = (const void *)hxc_l_tmp_load_result_n1814;
                  if (hxc_l_tmp_load_result_n1814 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n1815 = (*hxc_l_tmp_load_result_n1814).hxc_levelPresentation;
                  hxc_l_gc_roots[596] = (const void *)hxc_l_tmp_class_field_load_result_n1815;
                  if (hxc_l_tmp_class_field_load_result_n1815 == NULL)
                  {
                    abort();
                  }
                  int32_t hxc_l_tmp_class_field_load_result_n1816 = (*hxc_l_tmp_class_field_load_result_n1815).hxc_worldWidth;
                  (*hxc_l_tmp_owned_class_field_address_n1813).hxc_descriptorValue = hxc_i32_bit_or(hxc_l_tmp_class_field_load_result_n1816, hxc_i32_shift_left_masked(hxc_l_horizonMask, 8));
                  if (hxc_l_self == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_app_DistantHorizonRenderer *hxc_l_tmp_owned_class_field_address_n1818 = &(*hxc_l_self).hxc_distantHorizonRenderer;
                  struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1819 = hxc_l_session;
                  hxc_l_gc_roots[597] = (const void *)hxc_l_tmp_load_result_n1819;
                  if (hxc_l_tmp_load_result_n1819 == NULL)
                  {
                    abort();
                  }
                  size_t hxc_l_tmp_length_n1821;
                  const uint8_t *hxc_l_tmp_instance_call_result_n1820 = hxc_caxecraft_domain_GameSession_worldView(hxc_l_tmp_load_result_n1819, &hxc_l_tmp_length_n1821);
                  struct Texture hxc_l_tmp_load_result_n1822 = hxc_l_terrainTexture;
                  bool hxc_l_tmp_load_result_n1823 = hxc_l_terrainTextureReady;
                  struct Texture hxc_l_tmp_load_result_n1824 = hxc_l_adventureTerrainTexture;
                  bool hxc_l_tmp_load_result_n1825 = hxc_l_adventureTerrainTextureReady;
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1826 = hxc_l_levelView_h37960af8bef4;
                  hxc_l_gc_roots[598] = (const void *)hxc_l_tmp_load_result_n1826;
                  if (hxc_l_tmp_load_result_n1826 == NULL)
                  {
                    abort();
                  }
                  int32_t hxc_l_tmp_class_field_load_result_n1827 = (*hxc_l_tmp_load_result_n1826).hxc_waterCell;
                  hxc_caxecraft_app_DistantHorizonRenderer_draw(hxc_l_tmp_owned_class_field_address_n1818, hxc_l_tmp_instance_call_result_n1820, hxc_l_tmp_length_n1821, hxc_l_tmp_load_result_n1822, hxc_l_tmp_load_result_n1823, hxc_l_tmp_load_result_n1824, hxc_l_tmp_load_result_n1825, hxc_l_tmp_class_field_load_result_n1827);
                }
                if (hxc_l_portalVisible)
                {
                  hxc_l_gc_roots[599] = (const void *)hxc_l_portal_ha6857d884a16;
                  struct hxc_caxecraft_app_StagedPlayableLevel *hxc_l_tmp_class_field_load_result_n1830 = (*hxc_l_portal_ha6857d884a16).hxc_stagedValue;
                  hxc_l_gc_roots[600] = (const void *)hxc_l_tmp_class_field_load_result_n1830;
                  struct hxc_caxecraft_app_StagedPlayableLevel *hxc_l_preview_h50e3545ddd98 = hxc_l_tmp_class_field_load_result_n1830;
                  if (hxc_l_self == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_app_TerrainRenderer *hxc_l_tmp_owned_class_field_address_n1831 = &(*hxc_l_self).hxc_portalTerrainRenderer;
                  struct hxc_caxecraft_app_StagedPlayableLevel *hxc_l_tmp_load_result_n1832 = hxc_l_preview_h50e3545ddd98;
                  hxc_l_gc_roots[601] = (const void *)hxc_l_tmp_load_result_n1832;
                  if (hxc_l_tmp_load_result_n1832 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_class_field_load_result_n1833 = (*hxc_l_tmp_load_result_n1832).hxc_stagedView;
                  hxc_l_gc_roots[602] = (const void *)hxc_l_tmp_class_field_load_result_n1833;
                  if (hxc_l_tmp_class_field_load_result_n1833 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_LoadedContentGeneration *hxc_l_tmp_class_field_load_result_n1834 = (*hxc_l_tmp_class_field_load_result_n1833).hxc_loadedGeneration;
                  hxc_l_gc_roots[603] = (const void *)hxc_l_tmp_class_field_load_result_n1834;
                  if (hxc_l_tmp_class_field_load_result_n1834 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_class_field_load_result_n1835 = (*hxc_l_tmp_class_field_load_result_n1834).hxc_ownedSession;
                  hxc_l_gc_roots[604] = (const void *)hxc_l_tmp_class_field_load_result_n1835;
                  if (hxc_l_tmp_class_field_load_result_n1835 == NULL)
                  {
                    abort();
                  }
                  size_t hxc_l_tmp_length_n1837;
                  const uint8_t *hxc_l_tmp_instance_call_result_n1836 = hxc_caxecraft_domain_GameSession_worldView(hxc_l_tmp_class_field_load_result_n1835, &hxc_l_tmp_length_n1837);
                  struct Texture hxc_l_tmp_load_result_n1838 = hxc_l_terrainTexture;
                  bool hxc_l_tmp_load_result_n1839 = hxc_l_terrainTextureReady;
                  struct Texture hxc_l_tmp_load_result_n1840 = hxc_l_adventureTerrainTexture;
                  bool hxc_l_tmp_load_result_n1841 = hxc_l_adventureTerrainTextureReady;
                  double hxc_l_tmp_record_field_load_result_n1842 = hxc_l_renderPosition.hxc_x;
                  double hxc_l_tmp_record_field_load_result_n1843 = hxc_l_renderPosition.hxc_z;
                  hxc_l_gc_roots[605] = (const void *)hxc_l_portal_ha6857d884a16;
                  double hxc_l_tmp_class_field_load_result_n1845 = (*hxc_l_portal_ha6857d884a16).hxc_offsetXValue;
                  hxc_l_gc_roots[606] = (const void *)hxc_l_portal_ha6857d884a16;
                  double hxc_l_tmp_class_field_load_result_n1847 = (*hxc_l_portal_ha6857d884a16).hxc_offsetYValue;
                  hxc_l_gc_roots[607] = (const void *)hxc_l_portal_ha6857d884a16;
                  double hxc_l_tmp_class_field_load_result_n1849 = (*hxc_l_portal_ha6857d884a16).hxc_offsetZValue;
                  hxc_caxecraft_app_TerrainRenderer_drawTranslated(hxc_l_tmp_owned_class_field_address_n1831, hxc_l_tmp_instance_call_result_n1836, hxc_l_tmp_length_n1837, hxc_l_tmp_load_result_n1838, hxc_l_tmp_load_result_n1839, hxc_l_tmp_load_result_n1840, hxc_l_tmp_load_result_n1841, hxc_l_tmp_record_field_load_result_n1842, hxc_l_tmp_record_field_load_result_n1843, hxc_l_tmp_class_field_load_result_n1845, hxc_l_tmp_class_field_load_result_n1847, hxc_l_tmp_class_field_load_result_n1849);
                }
                if (hxc_l_self == NULL)
                {
                  abort();
                }
                struct hxc_caxecraft_app_TerrainRenderer *hxc_l_tmp_owned_class_field_address_n1850 = &(*hxc_l_self).hxc_terrainRenderer;
                struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1851 = hxc_l_session;
                hxc_l_gc_roots[608] = (const void *)hxc_l_tmp_load_result_n1851;
                if (hxc_l_tmp_load_result_n1851 == NULL)
                {
                  abort();
                }
                size_t hxc_l_tmp_length_n1853;
                const uint8_t *hxc_l_tmp_instance_call_result_n1852 = hxc_caxecraft_domain_GameSession_worldView(hxc_l_tmp_load_result_n1851, &hxc_l_tmp_length_n1853);
                struct Texture hxc_l_tmp_load_result_n1854 = hxc_l_terrainTexture;
                bool hxc_l_tmp_load_result_n1855 = hxc_l_terrainTextureReady;
                struct Texture hxc_l_tmp_load_result_n1856 = hxc_l_adventureTerrainTexture;
                bool hxc_l_tmp_load_result_n1857 = hxc_l_adventureTerrainTextureReady;
                double hxc_l_tmp_record_field_load_result_n1858 = hxc_l_renderPosition.hxc_x;
                struct hxc_caxecraft_app_TerrainRenderCounters hxc_l_tmp_instance_call_result_n1860 = hxc_caxecraft_app_TerrainRenderer_draw(hxc_l_tmp_owned_class_field_address_n1850, hxc_l_tmp_instance_call_result_n1852, hxc_l_tmp_length_n1853, hxc_l_tmp_load_result_n1854, hxc_l_tmp_load_result_n1855, hxc_l_tmp_load_result_n1856, hxc_l_tmp_load_result_n1857, hxc_l_tmp_record_field_load_result_n1858, hxc_l_renderPosition.hxc_z);
                struct hxc_caxecraft_app_TerrainRenderCounters hxc_l_renderCounters = hxc_l_tmp_instance_call_result_n1860;
                if (hxc_l_portalVisible)
                {
                  hxc_l_gc_roots[609] = (const void *)hxc_l_portal_ha6857d884a16;
                  struct hxc_caxecraft_app_StagedPlayableLevel *hxc_l_tmp_class_field_load_result_n1863 = (*hxc_l_portal_ha6857d884a16).hxc_stagedValue;
                  hxc_l_gc_roots[610] = (const void *)hxc_l_tmp_class_field_load_result_n1863;
                  struct hxc_caxecraft_app_StagedPlayableLevel *hxc_l_preview_hb1d807b77e0d = hxc_l_tmp_class_field_load_result_n1863;
                  if (hxc_l_self == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_app_WaterRenderer *hxc_l_tmp_owned_class_field_address_n1864 = &(*hxc_l_self).hxc_portalWaterRenderer;
                  struct hxc_caxecraft_app_StagedPlayableLevel *hxc_l_tmp_load_result_n1865 = hxc_l_preview_hb1d807b77e0d;
                  hxc_l_gc_roots[611] = (const void *)hxc_l_tmp_load_result_n1865;
                  if (hxc_l_tmp_load_result_n1865 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_class_field_load_result_n1866 = (*hxc_l_tmp_load_result_n1865).hxc_stagedView;
                  hxc_l_gc_roots[612] = (const void *)hxc_l_tmp_class_field_load_result_n1866;
                  if (hxc_l_tmp_class_field_load_result_n1866 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_LoadedContentGeneration *hxc_l_tmp_class_field_load_result_n1867 = (*hxc_l_tmp_class_field_load_result_n1866).hxc_loadedGeneration;
                  hxc_l_gc_roots[613] = (const void *)hxc_l_tmp_class_field_load_result_n1867;
                  if (hxc_l_tmp_class_field_load_result_n1867 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_class_field_load_result_n1868 = (*hxc_l_tmp_class_field_load_result_n1867).hxc_ownedSession;
                  hxc_l_gc_roots[614] = (const void *)hxc_l_tmp_class_field_load_result_n1868;
                  if (hxc_l_tmp_class_field_load_result_n1868 == NULL)
                  {
                    abort();
                  }
                  size_t hxc_l_tmp_length_n1870;
                  const uint8_t *hxc_l_tmp_instance_call_result_n1869 = hxc_caxecraft_domain_GameSession_worldView(hxc_l_tmp_class_field_load_result_n1868, &hxc_l_tmp_length_n1870);
                  struct Texture hxc_l_tmp_load_result_n1871 = hxc_l_terrainTexture;
                  bool hxc_l_tmp_load_result_n1872 = hxc_l_terrainTextureReady;
                  struct hxc_caxecraft_app_StagedPlayableLevel *hxc_l_tmp_load_result_n1873 = hxc_l_preview_hb1d807b77e0d;
                  hxc_l_gc_roots[615] = (const void *)hxc_l_tmp_load_result_n1873;
                  if (hxc_l_tmp_load_result_n1873 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_class_field_load_result_n1874 = (*hxc_l_tmp_load_result_n1873).hxc_stagedView;
                  hxc_l_gc_roots[616] = (const void *)hxc_l_tmp_class_field_load_result_n1874;
                  if (hxc_l_tmp_class_field_load_result_n1874 == NULL)
                  {
                    abort();
                  }
                  int32_t hxc_l_tmp_class_field_load_result_n1875 = (*hxc_l_tmp_class_field_load_result_n1874).hxc_waterCell;
                  double hxc_l_tmp_load_result_n1876 = hxc_l_eyeX;
                  double hxc_l_tmp_load_result_n1877 = hxc_l_eyeY;
                  double hxc_l_tmp_load_result_n1878 = hxc_l_eyeZ;
                  hxc_l_gc_roots[617] = (const void *)hxc_l_portal_ha6857d884a16;
                  double hxc_l_tmp_class_field_load_result_n1880 = (*hxc_l_portal_ha6857d884a16).hxc_offsetXValue;
                  hxc_l_gc_roots[618] = (const void *)hxc_l_portal_ha6857d884a16;
                  double hxc_l_tmp_class_field_load_result_n1882 = (*hxc_l_portal_ha6857d884a16).hxc_offsetYValue;
                  hxc_l_gc_roots[619] = (const void *)hxc_l_portal_ha6857d884a16;
                  double hxc_l_tmp_class_field_load_result_n1884 = (*hxc_l_portal_ha6857d884a16).hxc_offsetZValue;
                  hxc_caxecraft_app_WaterRenderer_drawTranslated(hxc_l_tmp_owned_class_field_address_n1864, hxc_l_tmp_instance_call_result_n1869, hxc_l_tmp_length_n1870, hxc_l_tmp_load_result_n1871, hxc_l_tmp_load_result_n1872, hxc_l_tmp_class_field_load_result_n1875, hxc_l_tmp_load_result_n1876, hxc_l_tmp_load_result_n1877, hxc_l_tmp_load_result_n1878, hxc_l_tmp_class_field_load_result_n1880, hxc_l_tmp_class_field_load_result_n1882, hxc_l_tmp_class_field_load_result_n1884);
                }
                if (hxc_l_self == NULL)
                {
                  abort();
                }
                struct hxc_caxecraft_app_WaterRenderer *hxc_l_tmp_owned_class_field_address_n1885 = &(*hxc_l_self).hxc_waterRenderer;
                struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1886 = hxc_l_session;
                hxc_l_gc_roots[620] = (const void *)hxc_l_tmp_load_result_n1886;
                if (hxc_l_tmp_load_result_n1886 == NULL)
                {
                  abort();
                }
                size_t hxc_l_tmp_length_n1888;
                const uint8_t *hxc_l_tmp_instance_call_result_n1887 = hxc_caxecraft_domain_GameSession_worldView(hxc_l_tmp_load_result_n1886, &hxc_l_tmp_length_n1888);
                struct Texture hxc_l_tmp_load_result_n1889 = hxc_l_terrainTexture;
                bool hxc_l_tmp_load_result_n1890 = hxc_l_terrainTextureReady;
                struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1891 = hxc_l_levelView_h37960af8bef4;
                hxc_l_gc_roots[621] = (const void *)hxc_l_tmp_load_result_n1891;
                if (hxc_l_tmp_load_result_n1891 == NULL)
                {
                  abort();
                }
                int32_t hxc_l_tmp_class_field_load_result_n1892 = (*hxc_l_tmp_load_result_n1891).hxc_waterCell;
                double hxc_l_tmp_load_result_n1893 = hxc_l_eyeX;
                double hxc_l_tmp_load_result_n1894 = hxc_l_eyeY;
                struct hxc_caxecraft_app_WaterRenderCounters hxc_l_tmp_instance_call_result_n1896 = hxc_caxecraft_app_WaterRenderer_draw(hxc_l_tmp_owned_class_field_address_n1885, hxc_l_tmp_instance_call_result_n1887, hxc_l_tmp_length_n1888, hxc_l_tmp_load_result_n1889, hxc_l_tmp_load_result_n1890, hxc_l_tmp_class_field_load_result_n1892, hxc_l_tmp_load_result_n1893, hxc_l_tmp_load_result_n1894, hxc_l_eyeZ);
                struct hxc_caxecraft_app_WaterRenderCounters hxc_l_waterCounters = hxc_l_tmp_instance_call_result_n1896;
                int32_t hxc_l_tmp_record_field_load_result_n1897 = hxc_l_renderCounters.hxc_visible;
                int32_t hxc_l_totalVisible = hxc_i32_add_wrapping(hxc_l_tmp_record_field_load_result_n1897, hxc_l_waterCounters.hxc_visible);
                int32_t hxc_l_tmp_record_field_load_result_n1899 = hxc_l_renderCounters.hxc_drawCalls;
                int32_t hxc_l_totalDrawCalls = hxc_i32_add_wrapping(hxc_l_tmp_record_field_load_result_n1899, hxc_l_waterCounters.hxc_drawCalls);
                struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n1901 = hxc_l_contentRegistry;
                hxc_l_gc_roots[622] = (const void *)hxc_l_tmp_load_result_n1901;
                struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1902 = hxc_l_session;
                hxc_l_gc_roots[623] = (const void *)hxc_l_tmp_load_result_n1902;
                struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1903 = hxc_l_levelView_h37960af8bef4;
                hxc_l_gc_roots[624] = (const void *)hxc_l_tmp_load_result_n1903;
                struct Texture hxc_l_tmp_load_result_n1904 = hxc_l_entityTexture;
                bool hxc_l_tmp_load_result_n1905 = hxc_l_entityTextureReady;
                struct Texture hxc_l_tmp_load_result_n1906 = hxc_l_itemTexture;
                bool hxc_l_tmp_load_result_n1907 = hxc_l_itemTextureReady;
                struct Texture hxc_l_tmp_load_result_n1908 = hxc_l_adventureItemTexture;
                bool hxc_l_tmp_load_result_n1909 = hxc_l_adventureItemTextureReady;
                struct Texture hxc_l_tmp_load_result_n1910 = hxc_l_terrainTexture;
                bool hxc_l_tmp_load_result_n1911 = hxc_l_terrainTextureReady;
                struct hxc_caxecraft_app_RuntimeTextureAtlasCatalog *hxc_l_tmp_load_result_n1912 = hxc_l_runtimeTextures;
                hxc_l_gc_roots[625] = (const void *)hxc_l_tmp_load_result_n1912;
                struct hxc_caxecraft_app_RuntimeVoxelModelCatalog *hxc_l_tmp_load_result_n1913 = hxc_l_runtimeModels;
                hxc_l_gc_roots[626] = (const void *)hxc_l_tmp_load_result_n1913;
                struct hxc_caxecraft_app_VoxelFrameAnimationPlayer *hxc_l_tmp_load_result_n1914 = hxc_l_modelAnimations;
                struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_load_result_n1915 = hxc_l_frameLevelOwner;
                hxc_l_gc_roots[627] = (const void *)hxc_l_tmp_load_result_n1915;
                if (hxc_l_tmp_load_result_n1915 == NULL)
                {
                  abort();
                }
                struct hxc_caxecraft_content_ActiveContent *hxc_l_tmp_class_field_load_result_n1916 = (*hxc_l_tmp_load_result_n1915).hxc_content;
                hxc_l_gc_roots[628] = (const void *)hxc_l_tmp_class_field_load_result_n1916;
                if (hxc_l_tmp_class_field_load_result_n1916 == NULL)
                {
                  abort();
                }
                struct hxc_caxecraft_content_LoadedContentGeneration *hxc_l_tmp_class_field_load_result_n1917 = (*hxc_l_tmp_class_field_load_result_n1916).hxc_active;
                hxc_l_gc_roots[629] = (const void *)hxc_l_tmp_class_field_load_result_n1917;
                if (hxc_l_tmp_class_field_load_result_n1917 == NULL)
                {
                  abort();
                }
                int32_t hxc_l_tmp_class_field_load_result_n1918 = (*hxc_l_tmp_class_field_load_result_n1917).hxc_generationIdValue;
                hxc_caxecraft_app_StatefulObjectRenderer_drawStatefulObjects(hxc_l_tmp_load_result_n1901, hxc_l_tmp_load_result_n1902, hxc_l_tmp_load_result_n1903, hxc_l_tmp_load_result_n1904, hxc_l_tmp_load_result_n1905, hxc_l_tmp_load_result_n1906, hxc_l_tmp_load_result_n1907, hxc_l_tmp_load_result_n1908, hxc_l_tmp_load_result_n1909, hxc_l_tmp_load_result_n1910, hxc_l_tmp_load_result_n1911, hxc_l_tmp_load_result_n1912, hxc_l_tmp_load_result_n1913, hxc_l_tmp_load_result_n1914, hxc_l_tmp_class_field_load_result_n1918, hxc_l_completedTicks);
                if (hxc_l_cameraView.hxc_avatarVisible)
                {
                  struct Camera3D hxc_l_tmp_load_result_n1921 = hxc_l_camera;
                  struct hxc_caxecraft_app_RuntimeTextureAtlasCatalog *hxc_l_tmp_load_result_n1922 = hxc_l_runtimeTextures;
                  hxc_l_gc_roots[630] = (const void *)hxc_l_tmp_load_result_n1922;
                  double hxc_l_tmp_record_field_load_result_n1923 = hxc_l_renderPosition.hxc_x;
                  double hxc_l_tmp_record_field_load_result_n1924 = hxc_l_renderPosition.hxc_y;
                  hxc_caxecraft_app_CaxecraftApp_drawPlayerAvatar(hxc_l_tmp_load_result_n1921, hxc_l_tmp_load_result_n1922, hxc_l_tmp_record_field_load_result_n1923, hxc_l_tmp_record_field_load_result_n1924, hxc_l_renderPosition.hxc_z);
                }
                struct Camera3D hxc_l_tmp_load_result_n1926 = hxc_l_camera;
                struct Texture hxc_l_tmp_load_result_n1927 = hxc_l_entityTexture;
                bool hxc_l_tmp_load_result_n1928 = hxc_l_entityTextureReady;
                struct hxc_caxecraft_app_RuntimeTextureAtlasCatalog *hxc_l_tmp_load_result_n1929 = hxc_l_runtimeTextures;
                hxc_l_gc_roots[631] = (const void *)hxc_l_tmp_load_result_n1929;
                struct hxc_array_ref *hxc_l_tmp_load_result_n1930 = hxc_l_dialogueActors;
                struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1931 = hxc_l_levelView_h37960af8bef4;
                hxc_l_gc_roots[632] = (const void *)hxc_l_tmp_load_result_n1931;
                struct hxc_array_ref *hxc_l_tmp_load_result_n1932 = hxc_l_enemies;
                hxc_caxecraft_app_CaxecraftApp_drawActors(hxc_l_tmp_load_result_n1926, hxc_l_tmp_load_result_n1927, hxc_l_tmp_load_result_n1928, hxc_l_tmp_load_result_n1929, hxc_l_tmp_load_result_n1930, hxc_l_tmp_load_result_n1931, hxc_l_tmp_load_result_n1932, hxc_l_berryDrops);
                struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n1934 = hxc_l_contentRegistry;
                hxc_l_gc_roots[633] = (const void *)hxc_l_tmp_load_result_n1934;
                struct Camera3D hxc_l_tmp_load_result_n1935 = hxc_l_camera;
                struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n1936 = hxc_l_session;
                hxc_l_gc_roots[634] = (const void *)hxc_l_tmp_load_result_n1936;
                if (hxc_l_tmp_load_result_n1936 == NULL)
                {
                  abort();
                }
                size_t hxc_l_tmp_length_n1938;
                const int32_t *hxc_l_tmp_instance_call_result_n1937 = hxc_caxecraft_domain_GameSession_authoredItemsView(hxc_l_tmp_load_result_n1936, &hxc_l_tmp_length_n1938);
                struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1939 = hxc_l_levelView_h37960af8bef4;
                hxc_l_gc_roots[635] = (const void *)hxc_l_tmp_load_result_n1939;
                struct Texture hxc_l_tmp_load_result_n1940 = hxc_l_itemTexture;
                bool hxc_l_tmp_load_result_n1941 = hxc_l_itemTextureReady;
                struct Texture hxc_l_tmp_load_result_n1942 = hxc_l_adventureItemTexture;
                hxc_caxecraft_app_AuthoredItemRenderer_drawWorldItems(hxc_l_tmp_load_result_n1934, hxc_l_tmp_load_result_n1935, hxc_l_tmp_instance_call_result_n1937, hxc_l_tmp_length_n1938, hxc_l_tmp_load_result_n1939, hxc_l_tmp_load_result_n1940, hxc_l_tmp_load_result_n1941, hxc_l_tmp_load_result_n1942, hxc_l_adventureItemTextureReady);
                if (hxc_l_hit.hxc_hit)
                {
                  double hxc_l_y_hfe6b1de31551 = (double)hxc_l_hit.hxc_cellY + 0.5;
                  double hxc_l_z_ha238221f9f97 = (double)hxc_l_hit.hxc_cellZ + 0.5;
                  int32_t hxc_l_tmp_record_field_load_result_n1947 = hxc_l_hit.hxc_cellX;
                  double hxc_l_tmp_load_result_n1948 = hxc_l_y_hfe6b1de31551;
                  DrawCubeWires((struct Vector3){ .x = (float)((double)hxc_l_tmp_record_field_load_result_n1947 + 0.5), .y = (float)hxc_l_tmp_load_result_n1948, .z = (float)hxc_l_z_ha238221f9f97 }, (float)1.04, (float)1.04, (float)1.04, (struct Color){ .r = 255, .g = 132, .b = 47, .a = 255 });
                }
                EndMode3D();
                if (hxc_l_cameraWaterBlend > 0.0)
                {
                  int32_t hxc_l_overlayAlpha = hxc_f64_to_i32_saturating(105.0 * hxc_l_cameraWaterBlend);
                  int32_t hxc_l_tmp_native_call_result_n1954 = GetScreenWidth();
                  int32_t hxc_l_width_h08e12a0943c2 = (int32_t)hxc_l_tmp_native_call_result_n1954;
                  int32_t hxc_l_tmp_native_call_result_n1955 = GetScreenHeight();
                  int32_t hxc_l_height_h858f8dd60f89 = (int32_t)hxc_l_tmp_native_call_result_n1955;
                  uint8_t hxc_l_red_hde986bcee62f = (uint8_t)31;
                  uint8_t hxc_l_green_h54deec10ba58 = (uint8_t)115;
                  uint8_t hxc_l_blue_hcf5035089107 = (uint8_t)154;
                  int32_t hxc_l_tmp_load_result_n1956 = hxc_l_overlayAlpha;
                  int32_t hxc_l_tmp_conditional_result_n550 = 0;
                  if (hxc_l_tmp_load_result_n1956 < 0)
                  {
                    hxc_l_tmp_conditional_result_n550 = 0;
                  }
                  else
                  {
                    int32_t hxc_l_tmp_load_result_n1957 = hxc_l_overlayAlpha;
                    int32_t hxc_l_tmp_conditional_result_n551 = 0;
                    if (hxc_l_tmp_load_result_n1957 > 255)
                    {
                      hxc_l_tmp_conditional_result_n551 = 255;
                    }
                    else
                    {
                      hxc_l_tmp_conditional_result_n551 = hxc_l_overlayAlpha;
                    }
                    hxc_l_tmp_conditional_result_n550 = hxc_l_tmp_conditional_result_n551;
                  }
                  uint8_t hxc_l_alpha_hf6837649cf86 = (uint8_t)hxc_l_tmp_conditional_result_n550;
                  uint8_t hxc_l_tmp_load_result_n1961 = hxc_l_red_hde986bcee62f;
                  uint8_t hxc_l_tmp_load_result_n1962 = hxc_l_green_h54deec10ba58;
                  uint8_t hxc_l_tmp_load_result_n1963 = hxc_l_blue_hcf5035089107;
                  struct Color hxc_l_this1_h4ae0b3814a33 = (struct Color){ .r = hxc_l_tmp_load_result_n1961, .g = hxc_l_tmp_load_result_n1962, .b = hxc_l_tmp_load_result_n1963, .a = hxc_l_alpha_hf6837649cf86 };
                  int32_t hxc_l_tmp_load_result_n1966 = hxc_l_width_h08e12a0943c2;
                  int32_t hxc_l_tmp_load_result_n1967 = hxc_l_height_h858f8dd60f89;
                  DrawRectangle((int32_t)0, (int32_t)0, (int32_t)hxc_l_tmp_load_result_n1966, (int32_t)hxc_l_tmp_load_result_n1967, hxc_l_this1_h4ae0b3814a33);
                }
                struct hxc_optional_caxecraft_app_ConversationState hxc_l_tmp_load_result_n1969 = hxc_l_conversation;
                bool hxc_l_tmp_short_circuit_result_n554 = !hxc_l_tmp_load_result_n1969.hxc_has_value;
                if (!!hxc_l_tmp_load_result_n1969.hxc_has_value)
                {
                  bool hxc_l_tmp_string_null_equality_result_n555 = hxc_l_activeDialogue.data == NULL;
                  hxc_l_tmp_short_circuit_result_n554 = hxc_l_tmp_string_null_equality_result_n555;
                }
                bool hxc_l_tmp_short_circuit_load_result_n1972 = hxc_l_tmp_short_circuit_result_n554;
                hxc_string hxc_l_tmp_conditional_managed_result_n556 = { 0 };
                if (hxc_l_tmp_short_circuit_load_result_n1972)
                {
                  hxc_l_tmp_conditional_managed_result_n556 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                  if (hxc_string_retain(hxc_l_tmp_conditional_managed_result_n556) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                }
                else
                {
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1973 = hxc_l_levelView_h37960af8bef4;
                  hxc_l_gc_roots[636] = (const void *)hxc_l_tmp_load_result_n1973;
                  if (hxc_l_tmp_load_result_n1973 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n1974 = (*hxc_l_tmp_load_result_n1973).hxc_levelPresentation;
                  hxc_l_gc_roots[637] = (const void *)hxc_l_tmp_class_field_load_result_n1974;
                  if (hxc_l_tmp_class_field_load_result_n1974 == NULL)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_load_result_n1975 = hxc_l_activeDialogue;
                  struct hxc_optional_caxecraft_app_ConversationState hxc_l_tmp_load_result_n1976 = hxc_l_conversation;
                  if (!hxc_l_tmp_load_result_n1976.hxc_has_value)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_instance_call_result_n1979 = hxc_caxecraft_content_RuntimeLevelPresentation_dialogueSpeaker(hxc_l_tmp_class_field_load_result_n1974, hxc_l_tmp_load_result_n1975, hxc_l_tmp_load_result_n1976.hxc_value.hxc_lineIndex);
                  hxc_l_tmp_conditional_managed_result_n556 = hxc_l_tmp_instance_call_result_n1979;
                }
                hxc_string hxc_l_tmp_conditional_managed_move_result_n1980 = hxc_l_tmp_conditional_managed_result_n556;
                hxc_l_conversationSpeaker = hxc_l_tmp_conditional_managed_move_result_n1980;
                double hxc_l_tmp_record_field_load_result_n1981 = hxc_l_character.hxc_body.hxc_x;
                double hxc_l_tmp_record_field_load_result_n1982 = hxc_l_character.hxc_body.hxc_z;
                struct hxc_caxecraft_domain_VitalsState hxc_l_tmp_record_field_load_result_n1983 = hxc_l_character.hxc_vitals;
                int32_t hxc_l_tmp_load_result_n1984 = hxc_l_aquaticEquipmentCode;
                int32_t hxc_l_tmp_load_result_n1985 = hxc_l_aquaticEquipmentFrames;
                bool hxc_l_tmp_record_field_load_result_n1986 = hxc_l_character.hxc_aquatic.hxc_headSubmerged;
                int32_t hxc_l_tmp_record_field_load_result_n1987 = hxc_l_character.hxc_aquatic.hxc_breathTicks;
                struct hxc_caxecraft_app_HudCharacterView hxc_l_hudView_h7ca4eebcc83a = (struct hxc_caxecraft_app_HudCharacterView){ .hxc_aquaticEquipmentCode = hxc_l_tmp_load_result_n1984, .hxc_aquaticEquipmentVisible = hxc_l_tmp_load_result_n1985 > 0, .hxc_breathTicks = hxc_l_tmp_record_field_load_result_n1987, .hxc_headSubmerged = hxc_l_tmp_record_field_load_result_n1986, .hxc_maximumBreathTicks = hxc_l_character.hxc_aquaticProfile.hxc_maximumBreathTicks, .hxc_vitals = hxc_l_tmp_record_field_load_result_n1983, .hxc_x = hxc_l_tmp_record_field_load_result_n1981, .hxc_z = hxc_l_tmp_record_field_load_result_n1982 };
                bool hxc_l_hudView1 = hxc_l_placementBlockedFrames > 0;
                bool hxc_l_hudView2 = hxc_l_strikeHitFrames > 0;
                bool hxc_l_hudView3 = hxc_l_enemyDefeatedFrames > 0;
                bool hxc_l_hudView4 = hxc_l_enemyAttackFrames > 0;
                bool hxc_l_hudView5 = hxc_l_pickupFrames > 0;
                bool hxc_l_hudView6 = hxc_l_recoveryFeedbackFrames > 0;
                struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n1996 = hxc_l_levelView_h37960af8bef4;
                hxc_l_gc_roots[638] = (const void *)hxc_l_tmp_load_result_n1996;
                if (hxc_l_tmp_load_result_n1996 == NULL)
                {
                  abort();
                }
                struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n1997 = (*hxc_l_tmp_load_result_n1996).hxc_levelPresentation;
                hxc_l_gc_roots[639] = (const void *)hxc_l_tmp_class_field_load_result_n1997;
                struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_levelView1_h35f2f1c5da40 = hxc_l_tmp_class_field_load_result_n1997;
                hxc_string hxc_l_hudView7_h9af8f1bb996f = { 0 };
                switch (hxc_l_locale) {
                  case 0:
                    {
                      hxc_l_hudView7_h9af8f1bb996f = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                      if (hxc_string_retain(hxc_l_hudView7_h9af8f1bb996f) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      break;
                    }
                  case 1:
                    {
                      hxc_l_hudView7_h9af8f1bb996f = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                      if (hxc_string_retain(hxc_l_hudView7_h9af8f1bb996f) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      break;
                    }
                  default:
                    {
                      hxc_l_hudView7_h9af8f1bb996f = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                      if (hxc_string_retain(hxc_l_hudView7_h9af8f1bb996f) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      break;
                    }
                }
                hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n1999 = hxc_l_hudView7_h9af8f1bb996f;
                hxc_l_tmp_managed_flow_owner_n566 = hxc_l_tmp_managed_flow_carrier_move_result_n1999;
                struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n2000 = hxc_l_levelView1_h35f2f1c5da40;
                hxc_l_gc_roots[640] = (const void *)hxc_l_tmp_load_result_n2000;
                if (hxc_l_tmp_load_result_n2000 == NULL)
                {
                  abort();
                }
                hxc_string hxc_l_tmp_load_result_n2001 = hxc_l_conversationSpeaker;
                hxc_string hxc_l_tmp_instance_call_result_n2003 = hxc_caxecraft_content_RuntimeLevelPresentation_speakerName(hxc_l_tmp_load_result_n2000, hxc_l_tmp_load_result_n2001, hxc_l_tmp_managed_flow_owner_n566);
                hxc_l_hudView7_h0b3c385bdb39 = hxc_l_tmp_instance_call_result_n2003;
                struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2004 = hxc_l_levelView_h37960af8bef4;
                hxc_l_gc_roots[641] = (const void *)hxc_l_tmp_load_result_n2004;
                if (hxc_l_tmp_load_result_n2004 == NULL)
                {
                  abort();
                }
                hxc_string hxc_l_tmp_instance_call_result_n2006 = hxc_caxecraft_app_PlayableLevelView_dialogueActorPresentationAsset(hxc_l_tmp_load_result_n2004, hxc_l_conversationSpeaker);
                hxc_l_hudView8 = hxc_l_tmp_instance_call_result_n2006;
                struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2007 = hxc_l_levelView_h37960af8bef4;
                hxc_l_gc_roots[642] = (const void *)hxc_l_tmp_load_result_n2007;
                if (hxc_l_tmp_load_result_n2007 == NULL)
                {
                  abort();
                }
                int32_t hxc_l_tmp_instance_call_result_n2009 = hxc_caxecraft_app_PlayableLevelView_dialogueActorPresentationCell(hxc_l_tmp_load_result_n2007, hxc_l_conversationSpeaker);
                int32_t hxc_l_hudView9 = hxc_l_tmp_instance_call_result_n2009;
                struct hxc_array_ref *hxc_l_tmp_load_result_n2010 = hxc_l_enemies;
                double hxc_l_tmp_record_field_load_result_n2011 = hxc_l_character.hxc_body.hxc_x;
                enum hxc_caxecraft_app_EnemyAlert hxc_l_tmp_call_result_n2013 = hxc_caxecraft_app_EnemyRoster_alertEnemy(hxc_l_tmp_load_result_n2010, hxc_l_tmp_record_field_load_result_n2011, hxc_l_character.hxc_body.hxc_z);
                enum hxc_caxecraft_app_EnemyAlert hxc_l_hudView10 = hxc_l_tmp_call_result_n2013;
                hxc_string hxc_l_locale1_he4d406d90cb3 = { 0 };
                switch (hxc_l_locale) {
                  case 0:
                    {
                      hxc_l_locale1_he4d406d90cb3 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                      if (hxc_string_retain(hxc_l_locale1_he4d406d90cb3) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      break;
                    }
                  case 1:
                    {
                      hxc_l_locale1_he4d406d90cb3 = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                      if (hxc_string_retain(hxc_l_locale1_he4d406d90cb3) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      break;
                    }
                  default:
                    {
                      hxc_l_locale1_he4d406d90cb3 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                      if (hxc_string_retain(hxc_l_locale1_he4d406d90cb3) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      break;
                    }
                }
                hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n2015 = hxc_l_locale1_he4d406d90cb3;
                hxc_l_tmp_managed_flow_owner_n572 = hxc_l_tmp_managed_flow_carrier_move_result_n2015;
                struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2016 = hxc_l_levelView_h37960af8bef4;
                hxc_l_gc_roots[643] = (const void *)hxc_l_tmp_load_result_n2016;
                if (hxc_l_tmp_load_result_n2016 == NULL)
                {
                  abort();
                }
                struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2017 = (*hxc_l_tmp_load_result_n2016).hxc_levelPresentation;
                hxc_l_gc_roots[644] = (const void *)hxc_l_tmp_class_field_load_result_n2017;
                struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_this_he220b848f49e = hxc_l_tmp_class_field_load_result_n2017;
                struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n2018 = hxc_l_this_he220b848f49e;
                hxc_l_gc_roots[645] = (const void *)hxc_l_tmp_load_result_n2018;
                if (hxc_l_tmp_load_result_n2018 == NULL)
                {
                  abort();
                }
                struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n2019 = hxc_l_this_he220b848f49e;
                hxc_l_gc_roots[646] = (const void *)hxc_l_tmp_load_result_n2019;
                if (hxc_l_tmp_load_result_n2019 == NULL)
                {
                  abort();
                }
                struct hxc_caxecraft_scenario_ScenarioText hxc_l_tmp_class_field_load_result_n2020 = (*hxc_l_tmp_load_result_n2019).hxc_title;
                hxc_string hxc_l_tmp_instance_call_result_n2022 = hxc_caxecraft_content_RuntimeLevelPresentation_resolve(hxc_l_tmp_load_result_n2018, hxc_l_tmp_class_field_load_result_n2020, hxc_l_tmp_managed_flow_owner_n572);
                hxc_l_hudView11 = hxc_l_tmp_instance_call_result_n2022;
                hxc_string hxc_l_locale1_h66c6e0603841 = { 0 };
                switch (hxc_l_locale) {
                  case 0:
                    {
                      hxc_l_locale1_h66c6e0603841 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                      if (hxc_string_retain(hxc_l_locale1_h66c6e0603841) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      break;
                    }
                  case 1:
                    {
                      hxc_l_locale1_h66c6e0603841 = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                      if (hxc_string_retain(hxc_l_locale1_h66c6e0603841) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      break;
                    }
                  default:
                    {
                      hxc_l_locale1_h66c6e0603841 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                      if (hxc_string_retain(hxc_l_locale1_h66c6e0603841) != HXC_STATUS_OK)
                      {
                        abort();
                      }
                      break;
                    }
                }
                hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n2024 = hxc_l_locale1_h66c6e0603841;
                hxc_l_tmp_managed_flow_owner_n576 = hxc_l_tmp_managed_flow_carrier_move_result_n2024;
                struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2025 = hxc_l_levelView_h37960af8bef4;
                hxc_l_gc_roots[647] = (const void *)hxc_l_tmp_load_result_n2025;
                if (hxc_l_tmp_load_result_n2025 == NULL)
                {
                  abort();
                }
                struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2026 = (*hxc_l_tmp_load_result_n2025).hxc_levelPresentation;
                hxc_l_gc_roots[648] = (const void *)hxc_l_tmp_class_field_load_result_n2026;
                if (hxc_l_tmp_class_field_load_result_n2026 == NULL)
                {
                  abort();
                }
                hxc_string hxc_l_tmp_load_result_n2027 = hxc_l_currentObjectiveId;
                hxc_string hxc_l_tmp_instance_call_result_n2029 = hxc_caxecraft_content_RuntimeLevelPresentation_objectiveTitle(hxc_l_tmp_class_field_load_result_n2026, hxc_l_tmp_load_result_n2027, hxc_l_tmp_managed_flow_owner_n576);
                hxc_l_hudView12 = hxc_l_tmp_instance_call_result_n2029;
                hxc_string hxc_l_hudView13 = { 0 };
                bool hxc_l_tmp_string_null_equality_result_n579 = hxc_l_latestJournalId.data == NULL;
                if (hxc_l_tmp_string_null_equality_result_n579)
                {
                  hxc_l_hudView13 = (hxc_string){ (const uint8_t *)"", 0, true, NULL };
                  if (hxc_string_retain(hxc_l_hudView13) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                }
                else
                {
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2032 = hxc_l_levelView_h37960af8bef4;
                  hxc_l_gc_roots[649] = (const void *)hxc_l_tmp_load_result_n2032;
                  if (hxc_l_tmp_load_result_n2032 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2033 = (*hxc_l_tmp_load_result_n2032).hxc_levelPresentation;
                  hxc_l_gc_roots[650] = (const void *)hxc_l_tmp_class_field_load_result_n2033;
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_levelView_h36476b14169a = hxc_l_tmp_class_field_load_result_n2033;
                  hxc_string hxc_l_hudView_hb68918287768 = { 0 };
                  switch (hxc_l_locale) {
                    case 0:
                      {
                        hxc_l_hudView_hb68918287768 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                        if (hxc_string_retain(hxc_l_hudView_hb68918287768) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        break;
                      }
                    case 1:
                      {
                        hxc_l_hudView_hb68918287768 = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                        if (hxc_string_retain(hxc_l_hudView_hb68918287768) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        break;
                      }
                    default:
                      {
                        hxc_l_hudView_hb68918287768 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                        if (hxc_string_retain(hxc_l_hudView_hb68918287768) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        break;
                      }
                  }
                  hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n2035 = hxc_l_hudView_hb68918287768;
                  hxc_l_tmp_managed_flow_owner_n582 = hxc_l_tmp_managed_flow_carrier_move_result_n2035;
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n2036 = hxc_l_levelView_h36476b14169a;
                  hxc_l_gc_roots[651] = (const void *)hxc_l_tmp_load_result_n2036;
                  if (hxc_l_tmp_load_result_n2036 == NULL)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_load_result_n2037 = hxc_l_latestJournalId;
                  hxc_string hxc_l_tmp_instance_call_result_n2039 = hxc_caxecraft_content_RuntimeLevelPresentation_journalTitle(hxc_l_tmp_load_result_n2036, hxc_l_tmp_load_result_n2037, hxc_l_tmp_managed_flow_owner_n582);
                  hxc_l_hudView13 = hxc_l_tmp_instance_call_result_n2039;
                  if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n582) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                }
                hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n2040 = hxc_l_hudView13;
                hxc_l_tmp_managed_flow_owner_n583 = hxc_l_tmp_managed_flow_carrier_move_result_n2040;
                hxc_string hxc_l_hudView14 = { 0 };
                bool hxc_l_tmp_string_null_equality_result_n585 = hxc_l_latestJournalId.data == NULL;
                if (hxc_l_tmp_string_null_equality_result_n585)
                {
                  hxc_l_hudView14 = (hxc_string){ (const uint8_t *)"", 0, true, NULL };
                  if (hxc_string_retain(hxc_l_hudView14) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                }
                else
                {
                  struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2043 = hxc_l_levelView_h37960af8bef4;
                  hxc_l_gc_roots[652] = (const void *)hxc_l_tmp_load_result_n2043;
                  if (hxc_l_tmp_load_result_n2043 == NULL)
                  {
                    abort();
                  }
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2044 = (*hxc_l_tmp_load_result_n2043).hxc_levelPresentation;
                  hxc_l_gc_roots[653] = (const void *)hxc_l_tmp_class_field_load_result_n2044;
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_levelView_h822bbc410697 = hxc_l_tmp_class_field_load_result_n2044;
                  hxc_string hxc_l_hudView_h32a7fe570f99 = { 0 };
                  switch (hxc_l_locale) {
                    case 0:
                      {
                        hxc_l_hudView_h32a7fe570f99 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                        if (hxc_string_retain(hxc_l_hudView_h32a7fe570f99) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        break;
                      }
                    case 1:
                      {
                        hxc_l_hudView_h32a7fe570f99 = (hxc_string){ (const uint8_t *)"es-mx", 5, true, NULL };
                        if (hxc_string_retain(hxc_l_hudView_h32a7fe570f99) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        break;
                      }
                    default:
                      {
                        hxc_l_hudView_h32a7fe570f99 = (hxc_string){ (const uint8_t *)"en", 2, true, NULL };
                        if (hxc_string_retain(hxc_l_hudView_h32a7fe570f99) != HXC_STATUS_OK)
                        {
                          abort();
                        }
                        break;
                      }
                  }
                  hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n2046 = hxc_l_hudView_h32a7fe570f99;
                  hxc_l_tmp_managed_flow_owner_n588 = hxc_l_tmp_managed_flow_carrier_move_result_n2046;
                  struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_load_result_n2047 = hxc_l_levelView_h822bbc410697;
                  hxc_l_gc_roots[654] = (const void *)hxc_l_tmp_load_result_n2047;
                  if (hxc_l_tmp_load_result_n2047 == NULL)
                  {
                    abort();
                  }
                  hxc_string hxc_l_tmp_load_result_n2048 = hxc_l_latestJournalId;
                  hxc_string hxc_l_tmp_instance_call_result_n2050 = hxc_caxecraft_content_RuntimeLevelPresentation_journalBody(hxc_l_tmp_load_result_n2047, hxc_l_tmp_load_result_n2048, hxc_l_tmp_managed_flow_owner_n588);
                  hxc_l_hudView14 = hxc_l_tmp_instance_call_result_n2050;
                  if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n588) != HXC_STATUS_OK)
                  {
                    abort();
                  }
                }
                hxc_string hxc_l_tmp_managed_flow_carrier_move_result_n2051 = hxc_l_hudView14;
                hxc_l_tmp_managed_flow_owner_n589 = hxc_l_tmp_managed_flow_carrier_move_result_n2051;
                bool hxc_l_tmp_load_result_n2052 = hxc_l_debugHudVisible;
                int32_t hxc_l_tmp_load_result_n2053 = hxc_l_totalVisible;
                int32_t hxc_l_tmp_load_result_n2054 = hxc_l_totalDrawCalls;
                int32_t hxc_l_tmp_load_result_n2055 = hxc_l_frameCount;
                int32_t hxc_l_tmp_load_result_n2056 = hxc_l_completedTicks;
                struct hxc_caxecraft_app_HudCharacterView hxc_l_tmp_load_result_n2058 = hxc_l_hudView_h7ca4eebcc83a;
                bool hxc_l_tmp_load_result_n2059 = hxc_l_hudView1;
                bool hxc_l_tmp_load_result_n2060 = hxc_l_hudView2;
                bool hxc_l_tmp_load_result_n2061 = hxc_l_hudView3;
                bool hxc_l_tmp_load_result_n2062 = hxc_l_hudView4;
                bool hxc_l_tmp_load_result_n2063 = hxc_l_hudView5;
                int32_t hxc_l_tmp_load_result_n2064 = hxc_l_pickupAmount;
                int32_t hxc_l_tmp_load_result_n2065 = hxc_l_inventoryFullReason;
                int32_t hxc_l_tmp_load_result_n2066 = hxc_l_recoveryFeedback;
                bool hxc_l_tmp_load_result_n2067 = hxc_l_hudView6;
                bool hxc_l_tmp_load_result_n2069 = hxc_l_paused;
                bool hxc_l_tmp_load_result_n2070 = hxc_l_captured;
                int32_t hxc_l_tmp_load_result_n2071 = hxc_l_promptDevice;
                struct hxc_caxecraft_domain_RaycastHit hxc_l_tmp_load_result_n2072 = hxc_l_hit;
                int32_t hxc_l_tmp_load_result_n2073 = hxc_l_selectedMode;
                int32_t hxc_l_tmp_load_result_n2074 = hxc_l_locale;
                struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_load_result_n2075 = hxc_l_inventory;
                struct hxc_optional_caxecraft_app_ConversationState hxc_l_tmp_load_result_n2076 = hxc_l_conversation;
                hxc_string hxc_l_tmp_record_field_activeDialogue_owner_n591 = hxc_l_activeDialogue;
                if (hxc_string_retain(hxc_l_tmp_record_field_activeDialogue_owner_n591) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_string hxc_l_tmp_record_field_activeDialogue_owned_load_result_n2078 = hxc_l_tmp_record_field_activeDialogue_owner_n591;
                hxc_string hxc_l_tmp_record_field_conversationSpeaker_owner_n592 = hxc_l_conversationSpeaker;
                if (hxc_string_retain(hxc_l_tmp_record_field_conversationSpeaker_owner_n592) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_string hxc_l_tmp_record_field_conversationSpeaker_owned_load_result_n2080 = hxc_l_tmp_record_field_conversationSpeaker_owner_n592;
                hxc_string hxc_l_tmp_record_field_conversationSpeakerName_owner_n593 = hxc_l_hudView7_h0b3c385bdb39;
                if (hxc_string_retain(hxc_l_tmp_record_field_conversationSpeakerName_owner_n593) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_string hxc_l_tmp_record_field_conversationSpeakerName_owned_load_result_n2082 = hxc_l_tmp_record_field_conversationSpeakerName_owner_n593;
                hxc_string hxc_l_tmp_record_field_conversationPortraitAsset_owner_n594 = hxc_l_hudView8;
                if (hxc_string_retain(hxc_l_tmp_record_field_conversationPortraitAsset_owner_n594) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_string hxc_l_tmp_record_field_conversationPortraitAsset_owned_load_result_n2084 = hxc_l_tmp_record_field_conversationPortraitAsset_owner_n594;
                int32_t hxc_l_tmp_load_result_n2085 = hxc_l_hudView9;
                enum hxc_caxecraft_app_InteractionPrompt hxc_l_tmp_load_result_n2086 = hxc_l_availableInteractionPrompt;
                enum hxc_caxecraft_app_EnemyAlert hxc_l_tmp_load_result_n2087 = hxc_l_hudView10;
                hxc_string hxc_l_tmp_record_field_levelTitle_owner_n595 = hxc_l_hudView11;
                if (hxc_string_retain(hxc_l_tmp_record_field_levelTitle_owner_n595) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_string hxc_l_tmp_record_field_levelTitle_owned_load_result_n2089 = hxc_l_tmp_record_field_levelTitle_owner_n595;
                hxc_string hxc_l_tmp_record_field_objectiveTitle_owner_n596 = hxc_l_hudView12;
                if (hxc_string_retain(hxc_l_tmp_record_field_objectiveTitle_owner_n596) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_string hxc_l_tmp_record_field_objectiveTitle_owned_load_result_n2091 = hxc_l_tmp_record_field_objectiveTitle_owner_n596;
                hxc_string hxc_l_tmp_record_field_journalTitle_owner_n597 = hxc_l_tmp_managed_flow_owner_n583;
                if (hxc_string_retain(hxc_l_tmp_record_field_journalTitle_owner_n597) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_string hxc_l_tmp_record_field_journalTitle_owned_load_result_n2093 = hxc_l_tmp_record_field_journalTitle_owner_n597;
                hxc_string hxc_l_tmp_record_field_journalBody_owner_n598 = hxc_l_tmp_managed_flow_owner_n589;
                if (hxc_string_retain(hxc_l_tmp_record_field_journalBody_owner_n598) != HXC_STATUS_OK)
                {
                  abort();
                }
                hxc_string hxc_l_tmp_record_field_journalBody_owned_load_result_n2095 = hxc_l_tmp_record_field_journalBody_owner_n598;
                struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2096 = hxc_l_levelView_h37960af8bef4;
                hxc_l_gc_roots[655] = (const void *)hxc_l_tmp_load_result_n2096;
                if (hxc_l_tmp_load_result_n2096 == NULL)
                {
                  abort();
                }
                struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2097 = (*hxc_l_tmp_load_result_n2096).hxc_levelPresentation;
                hxc_l_gc_roots[656] = (const void *)hxc_l_tmp_class_field_load_result_n2097;
                hxc_l_gc_roots[657] = (const void *)(struct hxc_caxecraft_app_HudView){ .hxc_activeDialogue = hxc_l_tmp_record_field_activeDialogue_owned_load_result_n2078, .hxc_character = hxc_l_tmp_load_result_n2058, .hxc_conversation = hxc_l_tmp_load_result_n2076, .hxc_conversationPortraitAsset = hxc_l_tmp_record_field_conversationPortraitAsset_owned_load_result_n2084, .hxc_conversationPortraitCell = hxc_l_tmp_load_result_n2085, .hxc_conversationSpeaker = hxc_l_tmp_record_field_conversationSpeaker_owned_load_result_n2080, .hxc_conversationSpeakerName = hxc_l_tmp_record_field_conversationSpeakerName_owned_load_result_n2082, .hxc_debugMetricsVisible = hxc_l_tmp_load_result_n2052, .hxc_enemyAlert = hxc_l_tmp_load_result_n2087, .hxc_feedback = (struct hxc_caxecraft_app_HudFeedbackView){ .hxc_enemyAttacked = hxc_l_tmp_load_result_n2062, .hxc_enemyDefeated = hxc_l_tmp_load_result_n2061, .hxc_inventoryFullReason = hxc_l_tmp_load_result_n2065, .hxc_pickedUp = hxc_l_tmp_load_result_n2063, .hxc_pickupAmount = hxc_l_tmp_load_result_n2064, .hxc_placementBlocked = hxc_l_tmp_load_result_n2059, .hxc_recoveryDecision = hxc_l_tmp_load_result_n2066, .hxc_recoveryVisible = hxc_l_tmp_load_result_n2067, .hxc_strikeHit = hxc_l_tmp_load_result_n2060 }, .hxc_hit = hxc_l_tmp_load_result_n2072, .hxc_interactionPrompt = hxc_l_tmp_load_result_n2086, .hxc_inventory = hxc_l_tmp_load_result_n2075, .hxc_journalBody = hxc_l_tmp_record_field_journalBody_owned_load_result_n2095, .hxc_journalTitle = hxc_l_tmp_record_field_journalTitle_owned_load_result_n2093, .hxc_levelTitle = hxc_l_tmp_record_field_levelTitle_owned_load_result_n2089, .hxc_locale = hxc_l_tmp_load_result_n2074, .hxc_metrics = (struct hxc_caxecraft_app_HudMetricsView){ .hxc_completedTicks = hxc_l_tmp_load_result_n2056, .hxc_drawCalls = hxc_l_tmp_load_result_n2054, .hxc_renderedFrames = hxc_l_tmp_load_result_n2055, .hxc_visibleBlocks = hxc_l_tmp_load_result_n2053 }, .hxc_mode = hxc_l_tmp_load_result_n2073, .hxc_objectiveTitle = hxc_l_tmp_record_field_objectiveTitle_owned_load_result_n2091, .hxc_paused = hxc_l_tmp_load_result_n2069, .hxc_pointerCaptured = hxc_l_tmp_load_result_n2070, .hxc_presentation = hxc_l_tmp_class_field_load_result_n2097, .hxc_promptDevice = hxc_l_tmp_load_result_n2071 }.hxc_presentation;
                hxc_l_hudView_hb9a1ac151415 = (struct hxc_caxecraft_app_HudView){ .hxc_activeDialogue = hxc_l_tmp_record_field_activeDialogue_owned_load_result_n2078, .hxc_character = hxc_l_tmp_load_result_n2058, .hxc_conversation = hxc_l_tmp_load_result_n2076, .hxc_conversationPortraitAsset = hxc_l_tmp_record_field_conversationPortraitAsset_owned_load_result_n2084, .hxc_conversationPortraitCell = hxc_l_tmp_load_result_n2085, .hxc_conversationSpeaker = hxc_l_tmp_record_field_conversationSpeaker_owned_load_result_n2080, .hxc_conversationSpeakerName = hxc_l_tmp_record_field_conversationSpeakerName_owned_load_result_n2082, .hxc_debugMetricsVisible = hxc_l_tmp_load_result_n2052, .hxc_enemyAlert = hxc_l_tmp_load_result_n2087, .hxc_feedback = (struct hxc_caxecraft_app_HudFeedbackView){ .hxc_enemyAttacked = hxc_l_tmp_load_result_n2062, .hxc_enemyDefeated = hxc_l_tmp_load_result_n2061, .hxc_inventoryFullReason = hxc_l_tmp_load_result_n2065, .hxc_pickedUp = hxc_l_tmp_load_result_n2063, .hxc_pickupAmount = hxc_l_tmp_load_result_n2064, .hxc_placementBlocked = hxc_l_tmp_load_result_n2059, .hxc_recoveryDecision = hxc_l_tmp_load_result_n2066, .hxc_recoveryVisible = hxc_l_tmp_load_result_n2067, .hxc_strikeHit = hxc_l_tmp_load_result_n2060 }, .hxc_hit = hxc_l_tmp_load_result_n2072, .hxc_interactionPrompt = hxc_l_tmp_load_result_n2086, .hxc_inventory = hxc_l_tmp_load_result_n2075, .hxc_journalBody = hxc_l_tmp_record_field_journalBody_owned_load_result_n2095, .hxc_journalTitle = hxc_l_tmp_record_field_journalTitle_owned_load_result_n2093, .hxc_levelTitle = hxc_l_tmp_record_field_levelTitle_owned_load_result_n2089, .hxc_locale = hxc_l_tmp_load_result_n2074, .hxc_metrics = (struct hxc_caxecraft_app_HudMetricsView){ .hxc_completedTicks = hxc_l_tmp_load_result_n2056, .hxc_drawCalls = hxc_l_tmp_load_result_n2054, .hxc_renderedFrames = hxc_l_tmp_load_result_n2055, .hxc_visibleBlocks = hxc_l_tmp_load_result_n2053 }, .hxc_mode = hxc_l_tmp_load_result_n2073, .hxc_objectiveTitle = hxc_l_tmp_record_field_objectiveTitle_owned_load_result_n2091, .hxc_paused = hxc_l_tmp_load_result_n2069, .hxc_pointerCaptured = hxc_l_tmp_load_result_n2070, .hxc_presentation = hxc_l_tmp_class_field_load_result_n2097, .hxc_promptDevice = hxc_l_tmp_load_result_n2071 };
                struct hxc_caxecraft_app_HudView hxc_l_tmp_load_result_n2099 = hxc_l_hudView_hb9a1ac151415;
                hxc_l_gc_roots[658] = (const void *)hxc_l_tmp_load_result_n2099.hxc_presentation;
                struct hxc_caxecraft_app_HudResources hxc_l_tmp_load_result_n2100 = hxc_l_hudResources;
                struct hxc_caxecraft_app_RuntimeTextureAtlasCatalog *hxc_l_tmp_load_result_n2101 = hxc_l_runtimeTextures;
                hxc_l_gc_roots[659] = (const void *)hxc_l_tmp_load_result_n2101;
                struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n2102 = hxc_l_contentRegistry;
                hxc_l_gc_roots[660] = (const void *)hxc_l_tmp_load_result_n2102;
                hxc_l_gc_roots[661] = (const void *)hxc_l_uiCatalog;
                hxc_caxecraft_app_CaxecraftApp_drawHud(hxc_l_tmp_load_result_n2099, hxc_l_tmp_load_result_n2100, hxc_l_tmp_load_result_n2101, hxc_l_tmp_load_result_n2102, hxc_l_uiCatalog);
                hxc_record_5b96a10b_destroy(&hxc_l_hudView_hb9a1ac151415);
                if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n589) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n583) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_string_release(&hxc_l_hudView12) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n576) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_string_release(&hxc_l_hudView11) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n572) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_string_release(&hxc_l_hudView8) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_string_release(&hxc_l_hudView7_h0b3c385bdb39) != HXC_STATUS_OK)
                {
                  abort();
                }
                if (hxc_string_release(&hxc_l_tmp_managed_flow_owner_n566) != HXC_STATUS_OK)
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
              enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n2106 = hxc_caxecraft_app_AppScreen_closeEditor(hxc_l_screen);
              hxc_l_screen = hxc_l_tmp_call_result_n2106;
              break;
            }
          case hxc_caxecraft_app_EditorScreenAction_StartTestPlay:
            {
              if (hxc_l_editorActionForFrame.hxc_tag != hxc_caxecraft_app_EditorScreenAction_StartTestPlay)
              {
                abort();
              }
              struct hxc_bytes_ref *hxc_l_tmp_enum_payload_project_n2108 = hxc_l_editorActionForFrame.hxc_payload.hxc_StartTestPlay.hxc_canonical;
              struct hxc_bytes_ref *hxc_l_canonical = hxc_l_tmp_enum_payload_project_n2108;
              struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_load_result_n2109 = hxc_l_activeLevel;
              hxc_l_gc_roots[662] = (const void *)hxc_l_tmp_load_result_n2109;
              if (hxc_l_tmp_load_result_n2109 == NULL)
              {
                abort();
              }
              struct hxc_caxecraft_content_ActiveContent *hxc_l_tmp_class_field_load_result_n2110 = (*hxc_l_tmp_load_result_n2109).hxc_content;
              hxc_l_gc_roots[663] = (const void *)hxc_l_tmp_class_field_load_result_n2110;
              if (hxc_l_tmp_class_field_load_result_n2110 == NULL)
              {
                abort();
              }
              struct hxc_caxecraft_content_LoadedContentGeneration *hxc_l_tmp_class_field_load_result_n2111 = (*hxc_l_tmp_class_field_load_result_n2110).hxc_active;
              hxc_l_gc_roots[664] = (const void *)hxc_l_tmp_class_field_load_result_n2111;
              if (hxc_l_tmp_class_field_load_result_n2111 == NULL)
              {
                abort();
              }
              struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_class_field_load_result_n2112 = (*hxc_l_tmp_class_field_load_result_n2111).hxc_ownedSession;
              hxc_l_gc_roots[665] = (const void *)hxc_l_tmp_class_field_load_result_n2112;
              if (hxc_l_tmp_class_field_load_result_n2112 == NULL)
              {
                abort();
              }
              struct hxc_caxecraft_domain_GameView hxc_l_tmp_instance_call_result_n2113 = hxc_caxecraft_domain_GameSession_view(hxc_l_tmp_class_field_load_result_n2112);
              struct hxc_caxecraft_domain_Character hxc_l_ordinaryPlayer = hxc_l_tmp_instance_call_result_n2113.hxc_localPlayer;
              struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n2115 = hxc_l_contentRegistry;
              hxc_l_gc_roots[666] = (const void *)hxc_l_tmp_load_result_n2115;
              if (hxc_l_tmp_load_result_n2115 == NULL)
              {
                abort();
              }
              struct hxc_compiler_interface_dispatch_caxecraft_scenario_ScenarioContentRegistry_value hxc_l_tmp_interface_value_n2116 = (struct hxc_compiler_interface_dispatch_caxecraft_scenario_ScenarioContentRegistry_value){ .object = hxc_l_tmp_load_result_n2115, .table = &hxc_itable_compiler_interface_dispatch_caxecraft_content_RuntimeContentRegistry_itable_layout_caxecraf_hb3f384641e1a61bf };
              struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_tmp_load_result_n2117 = hxc_l_contentRegistry;
              hxc_l_gc_roots[667] = (const void *)hxc_l_tmp_load_result_n2117;
              if (hxc_l_tmp_load_result_n2117 == NULL)
              {
                abort();
              }
              struct hxc_compiler_interface_dispatch_caxecraft_content_LevelContentResolver_value hxc_l_tmp_interface_value_n2118 = (struct hxc_compiler_interface_dispatch_caxecraft_content_LevelContentResolver_value){ .object = hxc_l_tmp_load_result_n2117, .table = &hxc_itable_compiler_interface_dispatch_caxecraft_content_RuntimeContentRegistry_itable_layout_caxecraf_h82ca4f24ca7a7b5a };
              struct hxc_caxecraft_content_ContentGenerationSequence *hxc_l_tmp_load_result_n2119 = hxc_l_generationSequence;
              hxc_l_gc_roots[668] = (const void *)hxc_l_tmp_load_result_n2119;
              struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_managed_class_result_n2120 = NULL;
              if (hxc_gc_allocate(&hxc_program_gc, &hxc_caxecraft_app_EditorTestPlayRuntime_descriptor, (void **)&hxc_l_tmp_managed_class_result_n2120) != HXC_STATUS_OK)
              {
                abort();
              }
              hxc_l_gc_roots[669] = (const void *)hxc_l_tmp_managed_class_result_n2120;
              hxc_compiler_constructor_caxecraft_app_EditorTestPlayRuntime(hxc_l_tmp_managed_class_result_n2120, hxc_l_tmp_interface_value_n2116, hxc_l_tmp_interface_value_n2118, hxc_l_tmp_load_result_n2119);
              hxc_l_gc_roots[670] = (const void *)hxc_l_tmp_managed_class_result_n2120;
              struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_proposedRuntime = hxc_l_tmp_managed_class_result_n2120;
              struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_load_result_n2121 = hxc_l_proposedRuntime;
              hxc_l_gc_roots[671] = (const void *)hxc_l_tmp_load_result_n2121;
              if (hxc_l_tmp_load_result_n2121 == NULL)
              {
                abort();
              }
              struct hxc_bytes_ref *hxc_l_tmp_record_field_canonical_owner_n602 = hxc_l_canonical;
              if (hxc_bytes_ref_retain(hxc_l_tmp_record_field_canonical_owner_n602) != HXC_STATUS_OK)
              {
                abort();
              }
              struct hxc_bytes_ref *hxc_l_tmp_record_field_canonical_owned_load_result_n2123 = hxc_l_tmp_record_field_canonical_owner_n602;
              int32_t hxc_l_tmp_record_field_load_result_n2124 = hxc_l_ordinaryPlayer.hxc_id;
              int32_t hxc_l_tmp_record_field_load_result_n2125 = hxc_l_ordinaryPlayer.hxc_vitals.hxc_health;
              hxc_l_tmp_instance_call_argument_0_owner_n603 = (struct hxc_caxecraft_app_EditorTestPlayRequest){ .hxc_canonical = hxc_l_tmp_record_field_canonical_owned_load_result_n2123, .hxc_playerOptions = (struct hxc_caxecraft_content_LevelPlayerOptions){ .hxc_aquaticProfile = hxc_l_ordinaryPlayer.hxc_aquaticProfile, .hxc_entityId = hxc_l_tmp_record_field_load_result_n2124, .hxc_initialHealth = hxc_l_tmp_record_field_load_result_n2125 } };
              struct hxc_caxecraft_app_EditorTestPlayStartResult hxc_l_tmp_instance_call_result_n2130 = hxc_caxecraft_app_EditorTestPlayRuntime_start(hxc_l_tmp_load_result_n2121, hxc_l_tmp_instance_call_argument_0_owner_n603);
              hxc_l_tmp_enum_switch_subject_owner_n604 = hxc_l_tmp_instance_call_result_n2130;
              switch (hxc_l_tmp_enum_switch_subject_owner_n604.hxc_tag) {
                case hxc_caxecraft_app_EditorTestPlayStartResult_EditorTestPlayStarted:
                  {
                    struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_load_result_n2132 = hxc_l_proposedRuntime;
                    hxc_l_gc_roots[672] = (const void *)hxc_l_tmp_load_result_n2132;
                    if (hxc_l_tmp_load_result_n2132 == NULL)
                    {
                      abort();
                    }
                    struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_class_field_load_result_n2133 = (*hxc_l_tmp_load_result_n2132).hxc_active;
                    hxc_l_gc_roots[673] = (const void *)hxc_l_tmp_class_field_load_result_n2133;
                    struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_testOwner = hxc_l_tmp_class_field_load_result_n2133;
                    hxc_l_gc_roots[674] = (const void *)hxc_l_testOwner;
                    hxc_l_gc_roots[675] = (const void *)NULL;
                    if (hxc_l_testOwner == NULL)
                    {
                      struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n2135 = hxc_l_editorScreen;
                      hxc_l_gc_roots[678] = (const void *)hxc_l_tmp_load_result_n2135;
                      if (hxc_l_tmp_load_result_n2135 == NULL)
                      {
                        abort();
                      }
                      hxc_caxecraft_app_CaxecraftEditorScreen_finishTestPlay(hxc_l_tmp_load_result_n2135, false);
                    }
                    else
                    {
                      struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_load_result_n2136 = hxc_l_testOwner;
                      hxc_l_gc_roots[679] = (const void *)hxc_l_tmp_load_result_n2136;
                      if (hxc_l_tmp_load_result_n2136 == NULL)
                      {
                        abort();
                      }
                      struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_class_field_load_result_n2137 = (*hxc_l_tmp_load_result_n2136).hxc_activeView;
                      hxc_l_gc_roots[680] = (const void *)hxc_l_tmp_class_field_load_result_n2137;
                      struct hxc_caxecraft_app_PlayableLevelView *hxc_l_testLevel_h7214d3a3d167 = hxc_l_tmp_class_field_load_result_n2137;
                      struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_load_result_n2138 = hxc_l_testOwner;
                      hxc_l_gc_roots[681] = (const void *)hxc_l_tmp_load_result_n2138;
                      if (hxc_l_tmp_load_result_n2138 == NULL)
                      {
                        abort();
                      }
                      struct hxc_caxecraft_content_ActiveContent *hxc_l_tmp_class_field_load_result_n2139 = (*hxc_l_tmp_load_result_n2138).hxc_content;
                      hxc_l_gc_roots[682] = (const void *)hxc_l_tmp_class_field_load_result_n2139;
                      if (hxc_l_tmp_class_field_load_result_n2139 == NULL)
                      {
                        abort();
                      }
                      struct hxc_caxecraft_content_LoadedContentGeneration *hxc_l_tmp_class_field_load_result_n2140 = (*hxc_l_tmp_class_field_load_result_n2139).hxc_active;
                      hxc_l_gc_roots[683] = (const void *)hxc_l_tmp_class_field_load_result_n2140;
                      if (hxc_l_tmp_class_field_load_result_n2140 == NULL)
                      {
                        abort();
                      }
                      struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_class_field_load_result_n2141 = (*hxc_l_tmp_class_field_load_result_n2140).hxc_ownedSession;
                      hxc_l_gc_roots[684] = (const void *)hxc_l_tmp_class_field_load_result_n2141;
                      struct hxc_caxecraft_domain_GameSession *hxc_l_testSession = hxc_l_tmp_class_field_load_result_n2141;
                      struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n2142 = hxc_l_testSession;
                      hxc_l_gc_roots[685] = (const void *)hxc_l_tmp_load_result_n2142;
                      if (hxc_l_tmp_load_result_n2142 == NULL)
                      {
                        abort();
                      }
                      struct hxc_caxecraft_domain_GameView hxc_l_tmp_instance_call_result_n2143 = hxc_caxecraft_domain_GameSession_view(hxc_l_tmp_load_result_n2142);
                      struct hxc_caxecraft_domain_GameView hxc_l_testView = hxc_l_tmp_instance_call_result_n2143;
                      struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n2144 = hxc_l_testSession;
                      hxc_l_gc_roots[686] = (const void *)hxc_l_tmp_load_result_n2144;
                      if (hxc_l_tmp_load_result_n2144 == NULL)
                      {
                        abort();
                      }
                      struct hxc_array_ref *hxc_l_tmp_instance_call_result_n2145 = hxc_caxecraft_domain_GameSession_actorControllerStateSnapshots(hxc_l_tmp_load_result_n2144);
                      hxc_l_testPhases = hxc_l_tmp_instance_call_result_n2145;
                      struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n2146 = hxc_l_testSession;
                      hxc_l_gc_roots[687] = (const void *)hxc_l_tmp_load_result_n2146;
                      struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2147 = hxc_l_testLevel_h7214d3a3d167;
                      hxc_l_gc_roots[688] = (const void *)hxc_l_tmp_load_result_n2147;
                      struct hxc_array_ref *hxc_l_tmp_call_result_n2149 = hxc_caxecraft_app_EnemyRoster_observeEnemies(hxc_l_tmp_load_result_n2146, hxc_l_tmp_load_result_n2147, hxc_l_testPhases);
                      hxc_l_testEnemies = hxc_l_tmp_call_result_n2149;
                      bool hxc_l_tmp_record_field_load_result_n2150 = hxc_l_testView.hxc_valid;
                      bool hxc_l_tmp_short_circuit_result_n611 = !hxc_l_tmp_record_field_load_result_n2150;
                      if (!!hxc_l_tmp_record_field_load_result_n2150)
                      {
                        bool hxc_l_tmp_array_reference_equality_result_n612 = hxc_l_testEnemies == NULL;
                        hxc_l_tmp_short_circuit_result_n611 = hxc_l_tmp_array_reference_equality_result_n612;
                      }
                      bool hxc_l_tmp_short_circuit_load_result_n2153 = hxc_l_tmp_short_circuit_result_n611;
                      bool hxc_l_tmp_short_circuit_result_n613 = hxc_l_tmp_short_circuit_load_result_n2153;
                      if (!hxc_l_tmp_short_circuit_load_result_n2153)
                      {
                        struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n2154 = hxc_l_testSession;
                        hxc_l_gc_roots[689] = (const void *)hxc_l_tmp_load_result_n2154;
                        struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2155 = hxc_l_testLevel_h7214d3a3d167;
                        hxc_l_gc_roots[690] = (const void *)hxc_l_tmp_load_result_n2155;
                        bool hxc_l_tmp_call_result_n2157 = hxc_caxecraft_app_CaxecraftApp_dialogueActorsAreValid(hxc_l_tmp_load_result_n2154, hxc_l_tmp_load_result_n2155, hxc_l_testPhases);
                        hxc_l_tmp_short_circuit_result_n613 = !hxc_l_tmp_call_result_n2157;
                      }
                      if (hxc_l_tmp_short_circuit_result_n613)
                      {
                        struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_load_result_n2159 = hxc_l_proposedRuntime;
                        hxc_l_gc_roots[691] = (const void *)hxc_l_tmp_load_result_n2159;
                        if (hxc_l_tmp_load_result_n2159 == NULL)
                        {
                          abort();
                        }
                        hxc_caxecraft_app_EditorTestPlayRuntime_stop(hxc_l_tmp_load_result_n2159);
                        struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n2160 = hxc_l_editorScreen;
                        hxc_l_gc_roots[692] = (const void *)hxc_l_tmp_load_result_n2160;
                        if (hxc_l_tmp_load_result_n2160 == NULL)
                        {
                          abort();
                        }
                        hxc_caxecraft_app_CaxecraftEditorScreen_finishTestPlay(hxc_l_tmp_load_result_n2160, false);
                      }
                      else
                      {
                        struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n2161 = hxc_l_editorScreen;
                        hxc_l_gc_roots[693] = (const void *)hxc_l_tmp_load_result_n2161;
                        if (hxc_l_tmp_load_result_n2161 == NULL)
                        {
                          abort();
                        }
                        bool hxc_l_tmp_instance_call_result_n2162 = hxc_caxecraft_app_CaxecraftEditorScreen_beginTestPlay(hxc_l_tmp_load_result_n2161);
                        if (!hxc_l_tmp_instance_call_result_n2162)
                        {
                          struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_load_result_n2163 = hxc_l_proposedRuntime;
                          hxc_l_gc_roots[694] = (const void *)hxc_l_tmp_load_result_n2163;
                          if (hxc_l_tmp_load_result_n2163 == NULL)
                          {
                            abort();
                          }
                          hxc_caxecraft_app_EditorTestPlayRuntime_stop(hxc_l_tmp_load_result_n2163);
                          struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n2164 = hxc_l_editorScreen;
                          hxc_l_gc_roots[695] = (const void *)hxc_l_tmp_load_result_n2164;
                          if (hxc_l_tmp_load_result_n2164 == NULL)
                          {
                            abort();
                          }
                          hxc_caxecraft_app_CaxecraftEditorScreen_finishTestPlay(hxc_l_tmp_load_result_n2164, false);
                        }
                        else
                        {
                          struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_load_result_n2165 = hxc_l_inventory;
                          struct hxc_optional_caxecraft_app_ConversationState hxc_l_tmp_load_result_n2166 = hxc_l_conversation;
                          hxc_string hxc_l_tmp_record_field_activeDialogue_owner_n615 = hxc_l_activeDialogue;
                          if (hxc_string_retain(hxc_l_tmp_record_field_activeDialogue_owner_n615) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_record_field_activeDialogue_owned_load_result_n2168 = hxc_l_tmp_record_field_activeDialogue_owner_n615;
                          hxc_string hxc_l_tmp_record_field_latestJournalId_owner_n616 = hxc_l_latestJournalId;
                          if (hxc_string_retain(hxc_l_tmp_record_field_latestJournalId_owner_n616) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_record_field_latestJournalId_owned_load_result_n2170 = hxc_l_tmp_record_field_latestJournalId_owner_n616;
                          hxc_string hxc_l_tmp_record_field_currentObjectiveId_owner_n617 = hxc_l_currentObjectiveId;
                          if (hxc_string_retain(hxc_l_tmp_record_field_currentObjectiveId_owner_n617) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_record_field_currentObjectiveId_owned_load_result_n2172 = hxc_l_tmp_record_field_currentObjectiveId_owner_n617;
                          enum hxc_caxecraft_app_InteractionPrompt hxc_l_tmp_load_result_n2173 = hxc_l_availableInteractionPrompt;
                          struct hxc_array_ref *hxc_l_tmp_record_field_enemies_owner_n618 = hxc_l_enemies;
                          if (hxc_array_ref_retain(hxc_l_tmp_record_field_enemies_owner_n618) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          struct hxc_array_ref *hxc_l_tmp_record_field_enemies_owned_load_result_n2175 = hxc_l_tmp_record_field_enemies_owner_n618;
                          struct hxc_caxecraft_gameplay_SwordCombatState hxc_l_tmp_load_result_n2176 = hxc_l_swordCombat;
                          struct hxc_array_ref *hxc_l_tmp_record_field_berryDrops_owner_n619 = hxc_l_berryDrops;
                          if (hxc_array_ref_retain(hxc_l_tmp_record_field_berryDrops_owner_n619) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          struct hxc_array_ref *hxc_l_tmp_record_field_berryDrops_owned_load_result_n2178 = hxc_l_tmp_record_field_berryDrops_owner_n619;
                          double hxc_l_tmp_load_result_n2179 = hxc_l_cameraWaterBlend;
                          enum hxc_caxecraft_domain_PlayerCameraMode hxc_l_tmp_load_result_n2180 = hxc_l_cameraMode;
                          double hxc_l_tmp_load_result_n2181 = hxc_l_lookX;
                          double hxc_l_tmp_load_result_n2182 = hxc_l_lookY;
                          double hxc_l_tmp_load_result_n2183 = hxc_l_lookZ;
                          double hxc_l_tmp_load_result_n2184 = hxc_l_accumulator;
                          struct hxc_caxecraft_app_MotionHistory hxc_l_tmp_load_result_n2185 = hxc_l_motionHistory;
                          bool hxc_l_tmp_load_result_n2186 = hxc_l_jumpQueued;
                          bool hxc_l_tmp_load_result_n2187 = hxc_l_swordQueued;
                          int32_t hxc_l_tmp_load_result_n2188 = hxc_l_placementBlockedFrames;
                          int32_t hxc_l_tmp_load_result_n2189 = hxc_l_strikeHitFrames;
                          int32_t hxc_l_tmp_load_result_n2190 = hxc_l_enemyDefeatedFrames;
                          int32_t hxc_l_tmp_load_result_n2191 = hxc_l_enemyAttackFrames;
                          int32_t hxc_l_tmp_load_result_n2192 = hxc_l_pickupFrames;
                          int32_t hxc_l_tmp_load_result_n2193 = hxc_l_pickupAmount;
                          int32_t hxc_l_tmp_load_result_n2194 = hxc_l_inventoryFullFrames;
                          int32_t hxc_l_tmp_load_result_n2195 = hxc_l_inventoryFullReason;
                          int32_t hxc_l_tmp_load_result_n2196 = hxc_l_recoveryFeedback;
                          int32_t hxc_l_tmp_load_result_n2197 = hxc_l_recoveryFeedbackFrames;
                          int32_t hxc_l_tmp_load_result_n2198 = hxc_l_aquaticEquipmentCode;
                          int32_t hxc_l_tmp_load_result_n2199 = hxc_l_aquaticEquipmentFrames;
                          struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n2200 = hxc_l_campaignLevel;
                          hxc_l_gc_roots[696] = (const void *)hxc_l_tmp_load_result_n2200;
                          struct hxc_caxecraft_content_CampaignLevel *hxc_l_tmp_load_result_n2201 = hxc_l_pendingCampaignLevel;
                          hxc_l_gc_roots[697] = (const void *)hxc_l_tmp_load_result_n2201;
                          struct hxc_caxecraft_app_PreparedCampaignPortal *hxc_l_tmp_load_result_n2202 = hxc_l_pendingCampaignPortal;
                          hxc_l_gc_roots[698] = (const void *)hxc_l_tmp_load_result_n2202;
                          hxc_string hxc_l_tmp_record_field_pendingCampaignLabel_owner_n620 = hxc_l_pendingCampaignLabel;
                          if (hxc_string_retain(hxc_l_tmp_record_field_pendingCampaignLabel_owner_n620) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_record_field_pendingCampaignLabel_owned_load_result_n2204 = hxc_l_tmp_record_field_pendingCampaignLabel_owner_n620;
                          bool hxc_l_tmp_load_result_n2205 = hxc_l_loadingFramePresented;
                          hxc_string hxc_l_tmp_record_field_levelLabel_owner_n621 = hxc_l_levelLabel;
                          if (hxc_string_retain(hxc_l_tmp_record_field_levelLabel_owner_n621) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_record_field_levelLabel_owned_load_result_n2207 = hxc_l_tmp_record_field_levelLabel_owner_n621;
                          int32_t hxc_l_tmp_load_result_n2208 = hxc_l_selectedCampaignLevelIndex;
                          hxc_l_gc_roots[699] = (const void *)hxc_l_preparedPortal;
                          hxc_l_gc_roots[700] = (const void *)(struct hxc_caxecraft_app_CaxecraftApp_EditorTestPlayShellSnapshot){ .hxc_accumulator = hxc_l_tmp_load_result_n2184, .hxc_activeDialogue = hxc_l_tmp_record_field_activeDialogue_owned_load_result_n2168, .hxc_aquaticEquipmentCode = hxc_l_tmp_load_result_n2198, .hxc_aquaticEquipmentFrames = hxc_l_tmp_load_result_n2199, .hxc_availableInteractionPrompt = hxc_l_tmp_load_result_n2173, .hxc_berryDrops = hxc_l_tmp_record_field_berryDrops_owned_load_result_n2178, .hxc_cameraMode = hxc_l_tmp_load_result_n2180, .hxc_cameraWaterBlend = hxc_l_tmp_load_result_n2179, .hxc_campaignLevel = hxc_l_tmp_load_result_n2200, .hxc_conversation = hxc_l_tmp_load_result_n2166, .hxc_currentObjectiveId = hxc_l_tmp_record_field_currentObjectiveId_owned_load_result_n2172, .hxc_enemies = hxc_l_tmp_record_field_enemies_owned_load_result_n2175, .hxc_enemyAttackFrames = hxc_l_tmp_load_result_n2191, .hxc_enemyDefeatedFrames = hxc_l_tmp_load_result_n2190, .hxc_inventory = hxc_l_tmp_load_result_n2165, .hxc_inventoryFullFrames = hxc_l_tmp_load_result_n2194, .hxc_inventoryFullReason = hxc_l_tmp_load_result_n2195, .hxc_jumpQueued = hxc_l_tmp_load_result_n2186, .hxc_latestJournalId = hxc_l_tmp_record_field_latestJournalId_owned_load_result_n2170, .hxc_levelLabel = hxc_l_tmp_record_field_levelLabel_owned_load_result_n2207, .hxc_loadingFramePresented = hxc_l_tmp_load_result_n2205, .hxc_lookX = hxc_l_tmp_load_result_n2181, .hxc_lookY = hxc_l_tmp_load_result_n2182, .hxc_lookZ = hxc_l_tmp_load_result_n2183, .hxc_motionHistory = hxc_l_tmp_load_result_n2185, .hxc_pendingCampaignLabel = hxc_l_tmp_record_field_pendingCampaignLabel_owned_load_result_n2204, .hxc_pendingCampaignLevel = hxc_l_tmp_load_result_n2201, .hxc_pendingCampaignPortal = hxc_l_tmp_load_result_n2202, .hxc_pickupAmount = hxc_l_tmp_load_result_n2193, .hxc_pickupFrames = hxc_l_tmp_load_result_n2192, .hxc_placementBlockedFrames = hxc_l_tmp_load_result_n2188, .hxc_preparedPortal = hxc_l_preparedPortal, .hxc_recoveryFeedback = hxc_l_tmp_load_result_n2196, .hxc_recoveryFeedbackFrames = hxc_l_tmp_load_result_n2197, .hxc_selectedCampaignLevelIndex = hxc_l_tmp_load_result_n2208, .hxc_strikeHitFrames = hxc_l_tmp_load_result_n2189, .hxc_swordCombat = hxc_l_tmp_load_result_n2176, .hxc_swordQueued = hxc_l_tmp_load_result_n2187 }.hxc_campaignLevel;
                          hxc_l_gc_roots[701] = (const void *)(struct hxc_caxecraft_app_CaxecraftApp_EditorTestPlayShellSnapshot){ .hxc_accumulator = hxc_l_tmp_load_result_n2184, .hxc_activeDialogue = hxc_l_tmp_record_field_activeDialogue_owned_load_result_n2168, .hxc_aquaticEquipmentCode = hxc_l_tmp_load_result_n2198, .hxc_aquaticEquipmentFrames = hxc_l_tmp_load_result_n2199, .hxc_availableInteractionPrompt = hxc_l_tmp_load_result_n2173, .hxc_berryDrops = hxc_l_tmp_record_field_berryDrops_owned_load_result_n2178, .hxc_cameraMode = hxc_l_tmp_load_result_n2180, .hxc_cameraWaterBlend = hxc_l_tmp_load_result_n2179, .hxc_campaignLevel = hxc_l_tmp_load_result_n2200, .hxc_conversation = hxc_l_tmp_load_result_n2166, .hxc_currentObjectiveId = hxc_l_tmp_record_field_currentObjectiveId_owned_load_result_n2172, .hxc_enemies = hxc_l_tmp_record_field_enemies_owned_load_result_n2175, .hxc_enemyAttackFrames = hxc_l_tmp_load_result_n2191, .hxc_enemyDefeatedFrames = hxc_l_tmp_load_result_n2190, .hxc_inventory = hxc_l_tmp_load_result_n2165, .hxc_inventoryFullFrames = hxc_l_tmp_load_result_n2194, .hxc_inventoryFullReason = hxc_l_tmp_load_result_n2195, .hxc_jumpQueued = hxc_l_tmp_load_result_n2186, .hxc_latestJournalId = hxc_l_tmp_record_field_latestJournalId_owned_load_result_n2170, .hxc_levelLabel = hxc_l_tmp_record_field_levelLabel_owned_load_result_n2207, .hxc_loadingFramePresented = hxc_l_tmp_load_result_n2205, .hxc_lookX = hxc_l_tmp_load_result_n2181, .hxc_lookY = hxc_l_tmp_load_result_n2182, .hxc_lookZ = hxc_l_tmp_load_result_n2183, .hxc_motionHistory = hxc_l_tmp_load_result_n2185, .hxc_pendingCampaignLabel = hxc_l_tmp_record_field_pendingCampaignLabel_owned_load_result_n2204, .hxc_pendingCampaignLevel = hxc_l_tmp_load_result_n2201, .hxc_pendingCampaignPortal = hxc_l_tmp_load_result_n2202, .hxc_pickupAmount = hxc_l_tmp_load_result_n2193, .hxc_pickupFrames = hxc_l_tmp_load_result_n2192, .hxc_placementBlockedFrames = hxc_l_tmp_load_result_n2188, .hxc_preparedPortal = hxc_l_preparedPortal, .hxc_recoveryFeedback = hxc_l_tmp_load_result_n2196, .hxc_recoveryFeedbackFrames = hxc_l_tmp_load_result_n2197, .hxc_selectedCampaignLevelIndex = hxc_l_tmp_load_result_n2208, .hxc_strikeHitFrames = hxc_l_tmp_load_result_n2189, .hxc_swordCombat = hxc_l_tmp_load_result_n2176, .hxc_swordQueued = hxc_l_tmp_load_result_n2187 }.hxc_pendingCampaignLevel;
                          hxc_l_gc_roots[702] = (const void *)(struct hxc_caxecraft_app_CaxecraftApp_EditorTestPlayShellSnapshot){ .hxc_accumulator = hxc_l_tmp_load_result_n2184, .hxc_activeDialogue = hxc_l_tmp_record_field_activeDialogue_owned_load_result_n2168, .hxc_aquaticEquipmentCode = hxc_l_tmp_load_result_n2198, .hxc_aquaticEquipmentFrames = hxc_l_tmp_load_result_n2199, .hxc_availableInteractionPrompt = hxc_l_tmp_load_result_n2173, .hxc_berryDrops = hxc_l_tmp_record_field_berryDrops_owned_load_result_n2178, .hxc_cameraMode = hxc_l_tmp_load_result_n2180, .hxc_cameraWaterBlend = hxc_l_tmp_load_result_n2179, .hxc_campaignLevel = hxc_l_tmp_load_result_n2200, .hxc_conversation = hxc_l_tmp_load_result_n2166, .hxc_currentObjectiveId = hxc_l_tmp_record_field_currentObjectiveId_owned_load_result_n2172, .hxc_enemies = hxc_l_tmp_record_field_enemies_owned_load_result_n2175, .hxc_enemyAttackFrames = hxc_l_tmp_load_result_n2191, .hxc_enemyDefeatedFrames = hxc_l_tmp_load_result_n2190, .hxc_inventory = hxc_l_tmp_load_result_n2165, .hxc_inventoryFullFrames = hxc_l_tmp_load_result_n2194, .hxc_inventoryFullReason = hxc_l_tmp_load_result_n2195, .hxc_jumpQueued = hxc_l_tmp_load_result_n2186, .hxc_latestJournalId = hxc_l_tmp_record_field_latestJournalId_owned_load_result_n2170, .hxc_levelLabel = hxc_l_tmp_record_field_levelLabel_owned_load_result_n2207, .hxc_loadingFramePresented = hxc_l_tmp_load_result_n2205, .hxc_lookX = hxc_l_tmp_load_result_n2181, .hxc_lookY = hxc_l_tmp_load_result_n2182, .hxc_lookZ = hxc_l_tmp_load_result_n2183, .hxc_motionHistory = hxc_l_tmp_load_result_n2185, .hxc_pendingCampaignLabel = hxc_l_tmp_record_field_pendingCampaignLabel_owned_load_result_n2204, .hxc_pendingCampaignLevel = hxc_l_tmp_load_result_n2201, .hxc_pendingCampaignPortal = hxc_l_tmp_load_result_n2202, .hxc_pickupAmount = hxc_l_tmp_load_result_n2193, .hxc_pickupFrames = hxc_l_tmp_load_result_n2192, .hxc_placementBlockedFrames = hxc_l_tmp_load_result_n2188, .hxc_preparedPortal = hxc_l_preparedPortal, .hxc_recoveryFeedback = hxc_l_tmp_load_result_n2196, .hxc_recoveryFeedbackFrames = hxc_l_tmp_load_result_n2197, .hxc_selectedCampaignLevelIndex = hxc_l_tmp_load_result_n2208, .hxc_strikeHitFrames = hxc_l_tmp_load_result_n2189, .hxc_swordCombat = hxc_l_tmp_load_result_n2176, .hxc_swordQueued = hxc_l_tmp_load_result_n2187 }.hxc_pendingCampaignPortal;
                          hxc_l_gc_roots[703] = (const void *)(struct hxc_caxecraft_app_CaxecraftApp_EditorTestPlayShellSnapshot){ .hxc_accumulator = hxc_l_tmp_load_result_n2184, .hxc_activeDialogue = hxc_l_tmp_record_field_activeDialogue_owned_load_result_n2168, .hxc_aquaticEquipmentCode = hxc_l_tmp_load_result_n2198, .hxc_aquaticEquipmentFrames = hxc_l_tmp_load_result_n2199, .hxc_availableInteractionPrompt = hxc_l_tmp_load_result_n2173, .hxc_berryDrops = hxc_l_tmp_record_field_berryDrops_owned_load_result_n2178, .hxc_cameraMode = hxc_l_tmp_load_result_n2180, .hxc_cameraWaterBlend = hxc_l_tmp_load_result_n2179, .hxc_campaignLevel = hxc_l_tmp_load_result_n2200, .hxc_conversation = hxc_l_tmp_load_result_n2166, .hxc_currentObjectiveId = hxc_l_tmp_record_field_currentObjectiveId_owned_load_result_n2172, .hxc_enemies = hxc_l_tmp_record_field_enemies_owned_load_result_n2175, .hxc_enemyAttackFrames = hxc_l_tmp_load_result_n2191, .hxc_enemyDefeatedFrames = hxc_l_tmp_load_result_n2190, .hxc_inventory = hxc_l_tmp_load_result_n2165, .hxc_inventoryFullFrames = hxc_l_tmp_load_result_n2194, .hxc_inventoryFullReason = hxc_l_tmp_load_result_n2195, .hxc_jumpQueued = hxc_l_tmp_load_result_n2186, .hxc_latestJournalId = hxc_l_tmp_record_field_latestJournalId_owned_load_result_n2170, .hxc_levelLabel = hxc_l_tmp_record_field_levelLabel_owned_load_result_n2207, .hxc_loadingFramePresented = hxc_l_tmp_load_result_n2205, .hxc_lookX = hxc_l_tmp_load_result_n2181, .hxc_lookY = hxc_l_tmp_load_result_n2182, .hxc_lookZ = hxc_l_tmp_load_result_n2183, .hxc_motionHistory = hxc_l_tmp_load_result_n2185, .hxc_pendingCampaignLabel = hxc_l_tmp_record_field_pendingCampaignLabel_owned_load_result_n2204, .hxc_pendingCampaignLevel = hxc_l_tmp_load_result_n2201, .hxc_pendingCampaignPortal = hxc_l_tmp_load_result_n2202, .hxc_pickupAmount = hxc_l_tmp_load_result_n2193, .hxc_pickupFrames = hxc_l_tmp_load_result_n2192, .hxc_placementBlockedFrames = hxc_l_tmp_load_result_n2188, .hxc_preparedPortal = hxc_l_preparedPortal, .hxc_recoveryFeedback = hxc_l_tmp_load_result_n2196, .hxc_recoveryFeedbackFrames = hxc_l_tmp_load_result_n2197, .hxc_selectedCampaignLevelIndex = hxc_l_tmp_load_result_n2208, .hxc_strikeHitFrames = hxc_l_tmp_load_result_n2189, .hxc_swordCombat = hxc_l_tmp_load_result_n2176, .hxc_swordQueued = hxc_l_tmp_load_result_n2187 }.hxc_preparedPortal;
                          hxc_l_snapshot = (struct hxc_caxecraft_app_CaxecraftApp_EditorTestPlayShellSnapshot){ .hxc_accumulator = hxc_l_tmp_load_result_n2184, .hxc_activeDialogue = hxc_l_tmp_record_field_activeDialogue_owned_load_result_n2168, .hxc_aquaticEquipmentCode = hxc_l_tmp_load_result_n2198, .hxc_aquaticEquipmentFrames = hxc_l_tmp_load_result_n2199, .hxc_availableInteractionPrompt = hxc_l_tmp_load_result_n2173, .hxc_berryDrops = hxc_l_tmp_record_field_berryDrops_owned_load_result_n2178, .hxc_cameraMode = hxc_l_tmp_load_result_n2180, .hxc_cameraWaterBlend = hxc_l_tmp_load_result_n2179, .hxc_campaignLevel = hxc_l_tmp_load_result_n2200, .hxc_conversation = hxc_l_tmp_load_result_n2166, .hxc_currentObjectiveId = hxc_l_tmp_record_field_currentObjectiveId_owned_load_result_n2172, .hxc_enemies = hxc_l_tmp_record_field_enemies_owned_load_result_n2175, .hxc_enemyAttackFrames = hxc_l_tmp_load_result_n2191, .hxc_enemyDefeatedFrames = hxc_l_tmp_load_result_n2190, .hxc_inventory = hxc_l_tmp_load_result_n2165, .hxc_inventoryFullFrames = hxc_l_tmp_load_result_n2194, .hxc_inventoryFullReason = hxc_l_tmp_load_result_n2195, .hxc_jumpQueued = hxc_l_tmp_load_result_n2186, .hxc_latestJournalId = hxc_l_tmp_record_field_latestJournalId_owned_load_result_n2170, .hxc_levelLabel = hxc_l_tmp_record_field_levelLabel_owned_load_result_n2207, .hxc_loadingFramePresented = hxc_l_tmp_load_result_n2205, .hxc_lookX = hxc_l_tmp_load_result_n2181, .hxc_lookY = hxc_l_tmp_load_result_n2182, .hxc_lookZ = hxc_l_tmp_load_result_n2183, .hxc_motionHistory = hxc_l_tmp_load_result_n2185, .hxc_pendingCampaignLabel = hxc_l_tmp_record_field_pendingCampaignLabel_owned_load_result_n2204, .hxc_pendingCampaignLevel = hxc_l_tmp_load_result_n2201, .hxc_pendingCampaignPortal = hxc_l_tmp_load_result_n2202, .hxc_pickupAmount = hxc_l_tmp_load_result_n2193, .hxc_pickupFrames = hxc_l_tmp_load_result_n2192, .hxc_placementBlockedFrames = hxc_l_tmp_load_result_n2188, .hxc_preparedPortal = hxc_l_preparedPortal, .hxc_recoveryFeedback = hxc_l_tmp_load_result_n2196, .hxc_recoveryFeedbackFrames = hxc_l_tmp_load_result_n2197, .hxc_selectedCampaignLevelIndex = hxc_l_tmp_load_result_n2208, .hxc_strikeHitFrames = hxc_l_tmp_load_result_n2189, .hxc_swordCombat = hxc_l_tmp_load_result_n2176, .hxc_swordQueued = hxc_l_tmp_load_result_n2187 };
                          struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_load_result_n2211 = hxc_l_proposedRuntime;
                          hxc_l_gc_roots[704] = (const void *)hxc_l_tmp_load_result_n2211;
                          hxc_l_gc_roots[705] = (const void *)hxc_l_snapshot.hxc_campaignLevel;
                          hxc_l_gc_roots[706] = (const void *)hxc_l_snapshot.hxc_pendingCampaignLevel;
                          hxc_l_gc_roots[707] = (const void *)hxc_l_snapshot.hxc_pendingCampaignPortal;
                          hxc_l_gc_roots[708] = (const void *)hxc_l_snapshot.hxc_preparedPortal;
                          struct hxc_caxecraft_app_CaxecraftApp_EditorTestPlayShellSnapshot hxc_l_tmp_record_field_snapshot_owner_n622 = hxc_l_snapshot;
                          if (hxc_record_c7f2eeef_retain(&hxc_l_tmp_record_field_snapshot_owner_n622) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          struct hxc_caxecraft_app_CaxecraftApp_EditorTestPlayShellSnapshot hxc_l_tmp_record_field_snapshot_owned_load_result_n2213 = hxc_l_tmp_record_field_snapshot_owner_n622;
                          hxc_l_gc_roots[709] = (const void *)hxc_l_tmp_record_field_snapshot_owned_load_result_n2213.hxc_campaignLevel;
                          hxc_l_gc_roots[710] = (const void *)hxc_l_tmp_record_field_snapshot_owned_load_result_n2213.hxc_pendingCampaignLevel;
                          hxc_l_gc_roots[711] = (const void *)hxc_l_tmp_record_field_snapshot_owned_load_result_n2213.hxc_pendingCampaignPortal;
                          hxc_l_gc_roots[712] = (const void *)hxc_l_tmp_record_field_snapshot_owned_load_result_n2213.hxc_preparedPortal;
                          struct hxc_caxecraft_app_ActivePlayableLevel *hxc_l_tmp_load_result_n2214 = hxc_l_testOwner;
                          hxc_l_gc_roots[713] = (const void *)hxc_l_tmp_load_result_n2214;
                          if (hxc_l_tmp_load_result_n2214 == NULL)
                          {
                            abort();
                          }
                          struct hxc_caxecraft_content_ActiveContent *hxc_l_tmp_class_field_load_result_n2215 = (*hxc_l_tmp_load_result_n2214).hxc_content;
                          hxc_l_gc_roots[714] = (const void *)hxc_l_tmp_class_field_load_result_n2215;
                          if (hxc_l_tmp_class_field_load_result_n2215 == NULL)
                          {
                            abort();
                          }
                          struct hxc_caxecraft_content_LoadedContentGeneration *hxc_l_tmp_class_field_load_result_n2216 = (*hxc_l_tmp_class_field_load_result_n2215).hxc_active;
                          hxc_l_gc_roots[715] = (const void *)hxc_l_tmp_class_field_load_result_n2216;
                          if (hxc_l_tmp_class_field_load_result_n2216 == NULL)
                          {
                            abort();
                          }
                          int32_t hxc_l_tmp_class_field_load_result_n2217 = (*hxc_l_tmp_class_field_load_result_n2216).hxc_generationIdValue;
                          hxc_l_gc_roots[716] = (const void *)(struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2217, .hxc_runtime = hxc_l_tmp_load_result_n2211, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2213 }.hxc_runtime;
                          hxc_l_gc_roots[717] = (const void *)(struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2217, .hxc_runtime = hxc_l_tmp_load_result_n2211, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2213 }.hxc_snapshot.hxc_campaignLevel;
                          hxc_l_gc_roots[718] = (const void *)(struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2217, .hxc_runtime = hxc_l_tmp_load_result_n2211, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2213 }.hxc_snapshot.hxc_pendingCampaignLevel;
                          hxc_l_gc_roots[719] = (const void *)(struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2217, .hxc_runtime = hxc_l_tmp_load_result_n2211, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2213 }.hxc_snapshot.hxc_pendingCampaignPortal;
                          hxc_l_gc_roots[720] = (const void *)(struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2217, .hxc_runtime = hxc_l_tmp_load_result_n2211, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2213 }.hxc_snapshot.hxc_preparedPortal;
                          hxc_l_gc_roots[721] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = true, .hxc_value = (struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2217, .hxc_runtime = hxc_l_tmp_load_result_n2211, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2213 } }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = true, .hxc_value = (struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2217, .hxc_runtime = hxc_l_tmp_load_result_n2211, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2213 } }.hxc_value.hxc_runtime : NULL;
                          hxc_l_gc_roots[722] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = true, .hxc_value = (struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2217, .hxc_runtime = hxc_l_tmp_load_result_n2211, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2213 } }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = true, .hxc_value = (struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2217, .hxc_runtime = hxc_l_tmp_load_result_n2211, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2213 } }.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
                          hxc_l_gc_roots[723] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = true, .hxc_value = (struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2217, .hxc_runtime = hxc_l_tmp_load_result_n2211, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2213 } }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = true, .hxc_value = (struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2217, .hxc_runtime = hxc_l_tmp_load_result_n2211, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2213 } }.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
                          hxc_l_gc_roots[724] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = true, .hxc_value = (struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2217, .hxc_runtime = hxc_l_tmp_load_result_n2211, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2213 } }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = true, .hxc_value = (struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2217, .hxc_runtime = hxc_l_tmp_load_result_n2211, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2213 } }.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
                          hxc_l_gc_roots[725] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = true, .hxc_value = (struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2217, .hxc_runtime = hxc_l_tmp_load_result_n2211, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2213 } }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = true, .hxc_value = (struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2217, .hxc_runtime = hxc_l_tmp_load_result_n2211, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2213 } }.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
                          hxc_optional_f3c6a518_destroy(&hxc_l_activeEditorTestPlay);
                          hxc_l_activeEditorTestPlay = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = true, .hxc_value = (struct hxc_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_generationId = hxc_l_tmp_class_field_load_result_n2217, .hxc_runtime = hxc_l_tmp_load_result_n2211, .hxc_snapshot = hxc_l_tmp_record_field_snapshot_owned_load_result_n2213 } };
                          struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_call_result_n2220 = hxc_caxecraft_gameplay_Inventory_starter();
                          hxc_l_inventory = hxc_l_tmp_call_result_n2220;
                          hxc_l_conversation = (struct hxc_optional_caxecraft_app_ConversationState){ .hxc_has_value = false };
                          hxc_string hxc_l_tmp_string_assignment_replacement_owner_n623 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                          if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n623) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n2221 = hxc_l_tmp_string_assignment_replacement_owner_n623;
                          if (hxc_string_release(&hxc_l_activeDialogue) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_l_activeDialogue = hxc_l_tmp_string_assignment_replacement_owned_load_result_n2221;
                          hxc_string hxc_l_tmp_string_assignment_replacement_owner_n624 = (hxc_string){ .data = NULL, .byte_length = 0U, .has_trailing_nul = false, .owner = NULL };
                          if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n624) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n2222 = hxc_l_tmp_string_assignment_replacement_owner_n624;
                          if (hxc_string_release(&hxc_l_latestJournalId) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_l_latestJournalId = hxc_l_tmp_string_assignment_replacement_owned_load_result_n2222;
                          struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2223 = hxc_l_testLevel_h7214d3a3d167;
                          hxc_l_gc_roots[726] = (const void *)hxc_l_tmp_load_result_n2223;
                          if (hxc_l_tmp_load_result_n2223 == NULL)
                          {
                            abort();
                          }
                          struct hxc_caxecraft_content_RuntimeLevelPresentation *hxc_l_tmp_class_field_load_result_n2224 = (*hxc_l_tmp_load_result_n2223).hxc_levelPresentation;
                          hxc_l_gc_roots[727] = (const void *)hxc_l_tmp_class_field_load_result_n2224;
                          if (hxc_l_tmp_class_field_load_result_n2224 == NULL)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_class_field_load_result_n2225 = (*hxc_l_tmp_class_field_load_result_n2224).hxc_startingObjective;
                          hxc_string hxc_l_tmp_string_assignment_replacement_owner_n625 = hxc_l_tmp_class_field_load_result_n2225;
                          if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n625) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n2226 = hxc_l_tmp_string_assignment_replacement_owner_n625;
                          if (hxc_string_release(&hxc_l_currentObjectiveId) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_l_currentObjectiveId = hxc_l_tmp_string_assignment_replacement_owned_load_result_n2226;
                          struct hxc_caxecraft_domain_GameSession *hxc_l_tmp_load_result_n2227 = hxc_l_testSession;
                          hxc_l_gc_roots[728] = (const void *)hxc_l_tmp_load_result_n2227;
                          hxc_l_gc_roots[729] = (const void *)hxc_l_testLevel_h7214d3a3d167;
                          struct hxc_caxecraft_app_CaxecraftApp_AvailableInteractionTarget hxc_l_tmp_call_result_n2229 = hxc_caxecraft_app_CaxecraftApp_nearestAvailableInteraction(hxc_l_tmp_load_result_n2227, hxc_l_testLevel_h7214d3a3d167);
                          hxc_l_tmp_static_call_argument_0_owner_n626 = hxc_l_tmp_call_result_n2229;
                          enum hxc_caxecraft_app_InteractionPrompt hxc_l_tmp_call_result_n2231 = hxc_caxecraft_app_CaxecraftApp_promptForAvailableInteraction(hxc_l_tmp_static_call_argument_0_owner_n626);
                          hxc_l_availableInteractionPrompt = hxc_l_tmp_call_result_n2231;
                          struct hxc_array_ref *hxc_l_tmp_array_local_assignment_replacement_owner_n627 = hxc_l_testEnemies;
                          if (hxc_array_ref_retain(hxc_l_tmp_array_local_assignment_replacement_owner_n627) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          struct hxc_array_ref *hxc_l_tmp_array_local_assignment_replacement_owned_load_result_n2233 = hxc_l_tmp_array_local_assignment_replacement_owner_n627;
                          if (hxc_array_ref_release(hxc_l_enemies) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_l_enemies = hxc_l_tmp_array_local_assignment_replacement_owned_load_result_n2233;
                          hxc_l_swordCombat = (struct hxc_caxecraft_gameplay_SwordCombatState){ .hxc_cooldownTicks = 0 };
                          struct hxc_array_ref *hxc_l_tmp_array_create_result_n2235 = NULL;
                          if (hxc_array_ref_create_trivial(hxc_default_allocator(), sizeof(struct hxc_caxecraft_gameplay_BerryDropState), _Alignof(struct hxc_caxecraft_gameplay_BerryDropState), &hxc_l_tmp_array_create_result_n2235) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          if (hxc_array_ref_release(hxc_l_berryDrops) != HXC_STATUS_OK)
                          {
                            abort();
                          }
                          hxc_l_berryDrops = hxc_l_tmp_array_create_result_n2235;
                          hxc_l_cameraWaterBlend = 0.0;
                          hxc_l_cameraMode = hxc_caxecraft_domain_PlayerCameraMode_FirstPerson;
                          struct hxc_caxecraft_app_PlayableLevelView *hxc_l_tmp_load_result_n2237 = hxc_l_testLevel_h7214d3a3d167;
                          hxc_l_gc_roots[730] = (const void *)hxc_l_tmp_load_result_n2237;
                          if (hxc_l_tmp_load_result_n2237 == NULL)
                          {
                            abort();
                          }
                          struct hxc_caxecraft_scenario_ScenarioTransform hxc_l_tmp_class_field_load_result_n2238 = (*hxc_l_tmp_load_result_n2237).hxc_playerSpawn;
                          struct hxc_caxecraft_app_RenderPosition hxc_l_tmp_call_result_n2239 = hxc_caxecraft_app_SpawnCameraHeading_headingForSpawn(hxc_l_tmp_class_field_load_result_n2238);
                          struct hxc_caxecraft_app_RenderPosition hxc_l_testHeading = hxc_l_tmp_call_result_n2239;
                          hxc_l_lookX = hxc_l_testHeading.hxc_x;
                          hxc_l_lookY = hxc_l_testHeading.hxc_y;
                          hxc_l_lookZ = hxc_l_testHeading.hxc_z;
                          hxc_l_accumulator = 0.0;
                          struct hxc_caxecraft_app_MotionHistory hxc_l_tmp_call_result_n2244 = hxc_caxecraft_app_MotionInterpolation_start(hxc_l_testView.hxc_localPlayer.hxc_body);
                          hxc_l_motionHistory = hxc_l_tmp_call_result_n2244;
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
                          hxc_l_aquaticEquipmentCode = -1;
                          hxc_l_aquaticEquipmentFrames = 0;
                          if (hxc_l_self == NULL)
                          {
                            abort();
                          }
                          struct hxc_caxecraft_app_TerrainRenderer *hxc_l_tmp_owned_class_field_address_n2245 = &(*hxc_l_self).hxc_terrainRenderer;
                          struct hxc_caxecraft_app_TerrainChunkCache *hxc_l_tmp_owned_class_field_address_n2246 = &(*hxc_l_tmp_owned_class_field_address_n2245).hxc_cache;
                          if (hxc_l_tmp_owned_class_field_address_n2246 == NULL)
                          {
                            abort();
                          }
                          hxc_caxecraft_app_TerrainChunkCache_invalidateAll(hxc_l_tmp_owned_class_field_address_n2246);
                          if (hxc_l_self == NULL)
                          {
                            abort();
                          }
                          struct hxc_caxecraft_input_NavigationRepeater *hxc_l_tmp_owned_class_field_address_n2247 = &(*hxc_l_self).hxc_editorNavigation;
                          hxc_caxecraft_input_NavigationRepeater_release(hxc_l_tmp_owned_class_field_address_n2247);
                          enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n2249 = hxc_caxecraft_app_AppScreen_beginEditorTestPlay(hxc_l_screen);
                          hxc_l_screen = hxc_l_tmp_call_result_n2249;
                          DisableCursor();
                          hxc_enum_2c0e695d_destroy(&hxc_l_tmp_static_call_argument_0_owner_n626);
                          hxc_record_c7f2eeef_destroy(&hxc_l_snapshot);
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
                    }
                    break;
                  }
                case hxc_caxecraft_app_EditorTestPlayStartResult_EditorTestPlayRejected:
                  {
                    struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_load_result_n2250 = hxc_l_proposedRuntime;
                    hxc_l_gc_roots[676] = (const void *)hxc_l_tmp_load_result_n2250;
                    if (hxc_l_tmp_load_result_n2250 == NULL)
                    {
                      abort();
                    }
                    hxc_caxecraft_app_EditorTestPlayRuntime_stop(hxc_l_tmp_load_result_n2250);
                    struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n2251 = hxc_l_editorScreen;
                    hxc_l_gc_roots[677] = (const void *)hxc_l_tmp_load_result_n2251;
                    if (hxc_l_tmp_load_result_n2251 == NULL)
                    {
                      abort();
                    }
                    hxc_caxecraft_app_CaxecraftEditorScreen_finishTestPlay(hxc_l_tmp_load_result_n2251, false);
                    break;
                  }
                default:
                  {
                    abort();
                  }
              }
              hxc_enum_447e0e6e_destroy(&hxc_l_tmp_enum_switch_subject_owner_n604);
              hxc_record_79135587_destroy(&hxc_l_tmp_instance_call_argument_0_owner_n603);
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
        hxc_enum_2c0e695d_destroy(&hxc_l_tmp_static_call_argument_0_owner_n428);
        hxc_enum_59188943_destroy(&hxc_l_editorActionForFrame);
        continue;
      }
      hxc_l_gc_roots[269] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_runtime : NULL;
      hxc_l_gc_roots[270] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
      hxc_l_gc_roots[271] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
      hxc_l_gc_roots[272] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
      hxc_l_gc_roots[273] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
      hxc_l_run_hab9bcd6c1cb0 = hxc_l_activeEditorTestPlay;
      if (hxc_optional_f3c6a518_retain(&hxc_l_run_hab9bcd6c1cb0) != HXC_STATUS_OK)
      {
        abort();
      }
      hxc_l_gc_roots[274] = hxc_l_run_hab9bcd6c1cb0.hxc_has_value ? (const void *)hxc_l_run_hab9bcd6c1cb0.hxc_value.hxc_runtime : NULL;
      hxc_l_gc_roots[275] = hxc_l_run_hab9bcd6c1cb0.hxc_has_value ? (const void *)hxc_l_run_hab9bcd6c1cb0.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
      hxc_l_gc_roots[276] = hxc_l_run_hab9bcd6c1cb0.hxc_has_value ? (const void *)hxc_l_run_hab9bcd6c1cb0.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
      hxc_l_gc_roots[277] = hxc_l_run_hab9bcd6c1cb0.hxc_has_value ? (const void *)hxc_l_run_hab9bcd6c1cb0.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
      hxc_l_gc_roots[278] = hxc_l_run_hab9bcd6c1cb0.hxc_has_value ? (const void *)hxc_l_run_hab9bcd6c1cb0.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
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
        struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_tmp_load_result_n376 = hxc_l_run_hab9bcd6c1cb0;
        hxc_l_gc_roots[281] = hxc_l_tmp_load_result_n376.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n376.hxc_value.hxc_runtime : NULL;
        hxc_l_gc_roots[282] = hxc_l_tmp_load_result_n376.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n376.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
        hxc_l_gc_roots[283] = hxc_l_tmp_load_result_n376.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n376.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
        hxc_l_gc_roots[284] = hxc_l_tmp_load_result_n376.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n376.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
        hxc_l_gc_roots[285] = hxc_l_tmp_load_result_n376.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n376.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
        if (!hxc_l_tmp_load_result_n376.hxc_has_value)
        {
          abort();
        }
        hxc_l_gc_roots[286] = (const void *)hxc_l_tmp_load_result_n376.hxc_value.hxc_runtime;
        hxc_l_gc_roots[287] = (const void *)hxc_l_tmp_load_result_n376.hxc_value.hxc_snapshot.hxc_campaignLevel;
        hxc_l_gc_roots[288] = (const void *)hxc_l_tmp_load_result_n376.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel;
        hxc_l_gc_roots[289] = (const void *)hxc_l_tmp_load_result_n376.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal;
        hxc_l_gc_roots[290] = (const void *)hxc_l_tmp_load_result_n376.hxc_value.hxc_snapshot.hxc_preparedPortal;
        struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_optional_record_field_project_n378 = hxc_l_tmp_load_result_n376.hxc_value.hxc_runtime;
        hxc_l_gc_roots[291] = (const void *)hxc_l_tmp_optional_record_field_project_n378;
        if (hxc_l_tmp_optional_record_field_project_n378 == NULL)
        {
          abort();
        }
        hxc_caxecraft_app_EditorTestPlayRuntime_stop(hxc_l_tmp_optional_record_field_project_n378);
        hxc_l_gc_roots[292] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_runtime : NULL;
        hxc_l_gc_roots[293] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
        hxc_l_gc_roots[294] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
        hxc_l_gc_roots[295] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
        hxc_l_gc_roots[296] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
        hxc_optional_f3c6a518_destroy(&hxc_l_activeEditorTestPlay);
        hxc_l_activeEditorTestPlay = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false };
        struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n379 = hxc_l_editorScreen;
        hxc_l_gc_roots[297] = (const void *)hxc_l_tmp_load_result_n379;
        if (hxc_l_tmp_load_result_n379 == NULL)
        {
          abort();
        }
        hxc_caxecraft_app_CaxecraftEditorScreen_finishTestPlay(hxc_l_tmp_load_result_n379, true);
        enum hxc_caxecraft_app_AppScreen hxc_l_tmp_call_result_n381 = hxc_caxecraft_app_AppScreen_finishEditorTestPlay(hxc_l_screen);
        hxc_l_screen = hxc_l_tmp_call_result_n381;
        struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_tmp_load_result_n382 = hxc_l_run_hab9bcd6c1cb0;
        hxc_l_gc_roots[298] = hxc_l_tmp_load_result_n382.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n382.hxc_value.hxc_runtime : NULL;
        hxc_l_gc_roots[299] = hxc_l_tmp_load_result_n382.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n382.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
        hxc_l_gc_roots[300] = hxc_l_tmp_load_result_n382.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n382.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
        hxc_l_gc_roots[301] = hxc_l_tmp_load_result_n382.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n382.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
        hxc_l_gc_roots[302] = hxc_l_tmp_load_result_n382.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n382.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
        if (!hxc_l_tmp_load_result_n382.hxc_has_value)
        {
          abort();
        }
        hxc_l_gc_roots[303] = (const void *)hxc_l_tmp_load_result_n382.hxc_value.hxc_runtime;
        hxc_l_gc_roots[304] = (const void *)hxc_l_tmp_load_result_n382.hxc_value.hxc_snapshot.hxc_campaignLevel;
        hxc_l_gc_roots[305] = (const void *)hxc_l_tmp_load_result_n382.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel;
        hxc_l_gc_roots[306] = (const void *)hxc_l_tmp_load_result_n382.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal;
        hxc_l_gc_roots[307] = (const void *)hxc_l_tmp_load_result_n382.hxc_value.hxc_snapshot.hxc_preparedPortal;
        hxc_l_gc_roots[308] = (const void *)hxc_l_tmp_load_result_n382.hxc_value.hxc_snapshot.hxc_campaignLevel;
        hxc_l_gc_roots[309] = (const void *)hxc_l_tmp_load_result_n382.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel;
        hxc_l_gc_roots[310] = (const void *)hxc_l_tmp_load_result_n382.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal;
        hxc_l_gc_roots[311] = (const void *)hxc_l_tmp_load_result_n382.hxc_value.hxc_snapshot.hxc_preparedPortal;
        hxc_l_saved = hxc_l_tmp_load_result_n382.hxc_value.hxc_snapshot;
        if (hxc_record_c7f2eeef_retain(&hxc_l_saved) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_inventory = hxc_l_saved.hxc_inventory;
        hxc_l_conversation = hxc_l_saved.hxc_conversation;
        hxc_string hxc_l_tmp_string_assignment_replacement_owner_n184 = hxc_l_saved.hxc_activeDialogue;
        if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n184) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n388 = hxc_l_tmp_string_assignment_replacement_owner_n184;
        if (hxc_string_release(&hxc_l_activeDialogue) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_activeDialogue = hxc_l_tmp_string_assignment_replacement_owned_load_result_n388;
        hxc_string hxc_l_tmp_string_assignment_replacement_owner_n185 = hxc_l_saved.hxc_latestJournalId;
        if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n185) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n390 = hxc_l_tmp_string_assignment_replacement_owner_n185;
        if (hxc_string_release(&hxc_l_latestJournalId) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_latestJournalId = hxc_l_tmp_string_assignment_replacement_owned_load_result_n390;
        hxc_string hxc_l_tmp_string_assignment_replacement_owner_n186 = hxc_l_saved.hxc_currentObjectiveId;
        if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n186) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n392 = hxc_l_tmp_string_assignment_replacement_owner_n186;
        if (hxc_string_release(&hxc_l_currentObjectiveId) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_currentObjectiveId = hxc_l_tmp_string_assignment_replacement_owned_load_result_n392;
        hxc_l_availableInteractionPrompt = hxc_l_saved.hxc_availableInteractionPrompt;
        struct hxc_array_ref *hxc_l_tmp_array_local_assignment_replacement_owner_n187 = hxc_l_saved.hxc_enemies;
        if (hxc_array_ref_retain(hxc_l_tmp_array_local_assignment_replacement_owner_n187) != HXC_STATUS_OK)
        {
          abort();
        }
        struct hxc_array_ref *hxc_l_tmp_array_local_assignment_replacement_owned_load_result_n395 = hxc_l_tmp_array_local_assignment_replacement_owner_n187;
        if (hxc_array_ref_release(hxc_l_enemies) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_enemies = hxc_l_tmp_array_local_assignment_replacement_owned_load_result_n395;
        hxc_l_swordCombat = hxc_l_saved.hxc_swordCombat;
        struct hxc_array_ref *hxc_l_tmp_array_local_assignment_replacement_owner_n188 = hxc_l_saved.hxc_berryDrops;
        if (hxc_array_ref_retain(hxc_l_tmp_array_local_assignment_replacement_owner_n188) != HXC_STATUS_OK)
        {
          abort();
        }
        struct hxc_array_ref *hxc_l_tmp_array_local_assignment_replacement_owned_load_result_n398 = hxc_l_tmp_array_local_assignment_replacement_owner_n188;
        if (hxc_array_ref_release(hxc_l_berryDrops) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_berryDrops = hxc_l_tmp_array_local_assignment_replacement_owned_load_result_n398;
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
        hxc_l_aquaticEquipmentCode = hxc_l_saved.hxc_aquaticEquipmentCode;
        hxc_l_aquaticEquipmentFrames = hxc_l_saved.hxc_aquaticEquipmentFrames;
        hxc_l_gc_roots[312] = (const void *)hxc_l_saved.hxc_campaignLevel;
        hxc_l_campaignLevel = hxc_l_saved.hxc_campaignLevel;
        hxc_l_gc_roots[313] = (const void *)hxc_l_saved.hxc_pendingCampaignLevel;
        hxc_l_pendingCampaignLevel = hxc_l_saved.hxc_pendingCampaignLevel;
        hxc_l_gc_roots[314] = (const void *)hxc_l_saved.hxc_pendingCampaignPortal;
        hxc_l_pendingCampaignPortal = hxc_l_saved.hxc_pendingCampaignPortal;
        hxc_string hxc_l_tmp_string_assignment_replacement_owner_n189 = hxc_l_saved.hxc_pendingCampaignLabel;
        if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n189) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n424 = hxc_l_tmp_string_assignment_replacement_owner_n189;
        if (hxc_string_release(&hxc_l_pendingCampaignLabel) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_pendingCampaignLabel = hxc_l_tmp_string_assignment_replacement_owned_load_result_n424;
        hxc_l_loadingFramePresented = hxc_l_saved.hxc_loadingFramePresented;
        hxc_string hxc_l_tmp_string_assignment_replacement_owner_n190 = hxc_l_saved.hxc_levelLabel;
        if (hxc_string_retain(hxc_l_tmp_string_assignment_replacement_owner_n190) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_string hxc_l_tmp_string_assignment_replacement_owned_load_result_n427 = hxc_l_tmp_string_assignment_replacement_owner_n190;
        if (hxc_string_release(&hxc_l_levelLabel) != HXC_STATUS_OK)
        {
          abort();
        }
        hxc_l_levelLabel = hxc_l_tmp_string_assignment_replacement_owned_load_result_n427;
        hxc_l_selectedCampaignLevelIndex = hxc_l_saved.hxc_selectedCampaignLevelIndex;
        hxc_l_gc_roots[315] = (const void *)hxc_l_saved.hxc_preparedPortal;
        hxc_l_preparedPortal = hxc_l_saved.hxc_preparedPortal;
        if (hxc_l_self == NULL)
        {
          abort();
        }
        struct hxc_caxecraft_app_TerrainRenderer *hxc_l_tmp_owned_class_field_address_n430 = &(*hxc_l_self).hxc_terrainRenderer;
        struct hxc_caxecraft_app_TerrainChunkCache *hxc_l_tmp_owned_class_field_address_n431 = &(*hxc_l_tmp_owned_class_field_address_n430).hxc_cache;
        if (hxc_l_tmp_owned_class_field_address_n431 == NULL)
        {
          abort();
        }
        hxc_caxecraft_app_TerrainChunkCache_invalidateAll(hxc_l_tmp_owned_class_field_address_n431);
        if (hxc_l_self == NULL)
        {
          abort();
        }
        struct hxc_caxecraft_input_NavigationRepeater *hxc_l_tmp_owned_class_field_address_n432 = &(*hxc_l_self).hxc_editorNavigation;
        hxc_caxecraft_input_NavigationRepeater_release(hxc_l_tmp_owned_class_field_address_n432);
        EnableCursor();
        hxc_record_c7f2eeef_destroy(&hxc_l_saved);
      }
      hxc_l_frameCount = hxc_i32_add_wrapping(hxc_l_frameCount, 1);
      hxc_optional_f3c6a518_destroy(&hxc_l_run_hab9bcd6c1cb0);
    }
    hxc_l_gc_roots[159] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_runtime : NULL;
    hxc_l_gc_roots[160] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
    hxc_l_gc_roots[161] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
    hxc_l_gc_roots[162] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
    hxc_l_gc_roots[163] = hxc_l_activeEditorTestPlay.hxc_has_value ? (const void *)hxc_l_activeEditorTestPlay.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
    hxc_l_unfinishedEditorTestPlay = hxc_l_activeEditorTestPlay;
    if (hxc_optional_f3c6a518_retain(&hxc_l_unfinishedEditorTestPlay) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_gc_roots[164] = hxc_l_unfinishedEditorTestPlay.hxc_has_value ? (const void *)hxc_l_unfinishedEditorTestPlay.hxc_value.hxc_runtime : NULL;
    hxc_l_gc_roots[165] = hxc_l_unfinishedEditorTestPlay.hxc_has_value ? (const void *)hxc_l_unfinishedEditorTestPlay.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
    hxc_l_gc_roots[166] = hxc_l_unfinishedEditorTestPlay.hxc_has_value ? (const void *)hxc_l_unfinishedEditorTestPlay.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
    hxc_l_gc_roots[167] = hxc_l_unfinishedEditorTestPlay.hxc_has_value ? (const void *)hxc_l_unfinishedEditorTestPlay.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
    hxc_l_gc_roots[168] = hxc_l_unfinishedEditorTestPlay.hxc_has_value ? (const void *)hxc_l_unfinishedEditorTestPlay.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
    if (hxc_l_unfinishedEditorTestPlay.hxc_has_value)
    {
      struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun hxc_l_tmp_load_result_n2256 = hxc_l_unfinishedEditorTestPlay;
      hxc_l_gc_roots[731] = hxc_l_tmp_load_result_n2256.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n2256.hxc_value.hxc_runtime : NULL;
      hxc_l_gc_roots[732] = hxc_l_tmp_load_result_n2256.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n2256.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
      hxc_l_gc_roots[733] = hxc_l_tmp_load_result_n2256.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n2256.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
      hxc_l_gc_roots[734] = hxc_l_tmp_load_result_n2256.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n2256.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
      hxc_l_gc_roots[735] = hxc_l_tmp_load_result_n2256.hxc_has_value ? (const void *)hxc_l_tmp_load_result_n2256.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
      if (!hxc_l_tmp_load_result_n2256.hxc_has_value)
      {
        abort();
      }
      hxc_l_gc_roots[736] = (const void *)hxc_l_tmp_load_result_n2256.hxc_value.hxc_runtime;
      hxc_l_gc_roots[737] = (const void *)hxc_l_tmp_load_result_n2256.hxc_value.hxc_snapshot.hxc_campaignLevel;
      hxc_l_gc_roots[738] = (const void *)hxc_l_tmp_load_result_n2256.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel;
      hxc_l_gc_roots[739] = (const void *)hxc_l_tmp_load_result_n2256.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal;
      hxc_l_gc_roots[740] = (const void *)hxc_l_tmp_load_result_n2256.hxc_value.hxc_snapshot.hxc_preparedPortal;
      struct hxc_caxecraft_app_EditorTestPlayRuntime *hxc_l_tmp_optional_record_field_project_n2258 = hxc_l_tmp_load_result_n2256.hxc_value.hxc_runtime;
      hxc_l_gc_roots[741] = (const void *)hxc_l_tmp_optional_record_field_project_n2258;
      if (hxc_l_tmp_optional_record_field_project_n2258 == NULL)
      {
        abort();
      }
      hxc_caxecraft_app_EditorTestPlayRuntime_stop(hxc_l_tmp_optional_record_field_project_n2258);
      hxc_l_gc_roots[742] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_runtime : NULL;
      hxc_l_gc_roots[743] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_campaignLevel : NULL;
      hxc_l_gc_roots[744] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_pendingCampaignLevel : NULL;
      hxc_l_gc_roots[745] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_pendingCampaignPortal : NULL;
      hxc_l_gc_roots[746] = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_has_value ? (const void *)(struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false }.hxc_value.hxc_snapshot.hxc_preparedPortal : NULL;
      hxc_optional_f3c6a518_destroy(&hxc_l_activeEditorTestPlay);
      hxc_l_activeEditorTestPlay = (struct hxc_optional_caxecraft_app_CaxecraftApp_ActiveEditorTestPlayRun){ .hxc_has_value = false };
      struct hxc_caxecraft_app_CaxecraftEditorScreen *hxc_l_tmp_load_result_n2259 = hxc_l_editorScreen;
      hxc_l_gc_roots[747] = (const void *)hxc_l_tmp_load_result_n2259;
      if (hxc_l_tmp_load_result_n2259 == NULL)
      {
        abort();
      }
      hxc_caxecraft_app_CaxecraftEditorScreen_finishTestPlay(hxc_l_tmp_load_result_n2259, false);
    }
    EnableCursor();
    struct hxc_caxecraft_app_RuntimeVoxelModelCatalog *hxc_l_tmp_load_result_n2260 = hxc_l_runtimeModels;
    hxc_l_gc_roots[748] = (const void *)hxc_l_tmp_load_result_n2260;
    if (hxc_l_tmp_load_result_n2260 == NULL)
    {
      abort();
    }
    hxc_caxecraft_app_RuntimeVoxelModelCatalog_unload(hxc_l_tmp_load_result_n2260);
    struct hxc_caxecraft_app_RuntimeTextureAtlasCatalog *hxc_l_tmp_load_result_n2261 = hxc_l_runtimeTextures;
    hxc_l_gc_roots[749] = (const void *)hxc_l_tmp_load_result_n2261;
    if (hxc_l_tmp_load_result_n2261 == NULL)
    {
      abort();
    }
    hxc_caxecraft_app_RuntimeTextureAtlasCatalog_unload(hxc_l_tmp_load_result_n2261);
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
    hxc_optional_f3c6a518_destroy(&hxc_l_unfinishedEditorTestPlay);
    if (hxc_array_ref_release(hxc_l_berryDrops) != HXC_STATUS_OK)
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
    hxc_optional_f3c6a518_destroy(&hxc_l_activeEditorTestPlay);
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
  hxc_optional_f3c6a518_destroy(&hxc_l_activeEditorTestPlay);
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
