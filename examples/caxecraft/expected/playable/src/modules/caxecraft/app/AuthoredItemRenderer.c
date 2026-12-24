#include "hxc/program.h"

void hxc_caxecraft_app_AuthoredItemRenderer_drawItemDrops(struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_registry, struct Camera3D hxc_l_camera, struct hxc_array_ref *hxc_l_drops, struct Texture hxc_l_itemTexture, bool hxc_l_itemTextureReady, struct Texture hxc_l_adventureTexture, bool hxc_l_adventureTextureReady, struct hxc_caxecraft_app_RuntimeTextureAtlasCatalog *hxc_l_runtimeTextures)
{
  const void *volatile hxc_l_gc_roots[7] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_registry;
  hxc_l_gc_roots[1] = (const void *)hxc_l_runtimeTextures;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 7, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  struct hxc_caxecraft_gameplay_ItemDropState hxc_l_tmp_array_element_owner_n10 = { 0 };
  struct hxc_caxecraft_gameplay_ItemDropState hxc_l_drop = { 0 };
  int32_t hxc_l_g = 0;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n0 = hxc_l_g;
    int32_t hxc_l_tmp_array_length_result_n1;
    if (hxc_array_ref_length(hxc_l_drops, &hxc_l_tmp_array_length_result_n1) != HXC_STATUS_OK)
    {
      abort();
    }
    if (!(hxc_l_tmp_load_result_n0 < hxc_l_tmp_array_length_result_n1))
    {
      break;
    }
    struct hxc_caxecraft_gameplay_ItemDropState hxc_l_tmp_array_get_result_n3;
    if (hxc_array_ref_get_copy(hxc_l_drops, (size_t)hxc_l_g, &hxc_l_tmp_array_get_result_n3) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_array_element_owner_n10 = hxc_l_tmp_array_get_result_n3;
    hxc_l_drop = hxc_l_tmp_array_element_owner_n10;
    if (hxc_record_aadcc2cb_retain(&hxc_l_drop) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_g = hxc_i32_add_wrapping(hxc_l_g, 1);
    if (hxc_l_registry == NULL)
    {
      abort();
    }
    int32_t hxc_l_tmp_instance_call_result_n7 = hxc_caxecraft_content_RuntimeContentRegistry_itemStorageCode(hxc_l_registry, hxc_l_drop.hxc_item.hxc_id);
    struct hxc_caxecraft_content_RuntimePresentation *hxc_l_tmp_instance_call_result_n8 = hxc_caxecraft_content_RuntimeContentRegistry_itemPresentation(hxc_l_registry, hxc_l_tmp_instance_call_result_n7);
    hxc_l_gc_roots[2] = (const void *)hxc_l_tmp_instance_call_result_n8;
    struct hxc_caxecraft_content_RuntimePresentation *hxc_l_presentation = hxc_l_tmp_instance_call_result_n8;
    bool hxc_l_tmp_record_field_load_result_n9 = hxc_l_drop.hxc_active;
    bool hxc_l_tmp_short_circuit_result_n12 = hxc_l_tmp_record_field_load_result_n9;
    if (hxc_l_tmp_record_field_load_result_n9)
    {
      hxc_l_tmp_short_circuit_result_n12 = hxc_l_drop.hxc_item.hxc_use != hxc_caxecraft_gameplay_ItemUse_ConsumeOneHeart;
    }
    bool hxc_l_tmp_short_circuit_load_result_n12 = hxc_l_tmp_short_circuit_result_n12;
    bool hxc_l_tmp_short_circuit_result_n13 = hxc_l_tmp_short_circuit_load_result_n12;
    if (hxc_l_tmp_short_circuit_load_result_n12)
    {
      hxc_l_gc_roots[3] = (const void *)hxc_l_presentation;
      hxc_l_gc_roots[4] = (const void *)NULL;
      hxc_l_tmp_short_circuit_result_n13 = hxc_l_presentation != NULL;
    }
    if (hxc_l_tmp_short_circuit_result_n13)
    {
      double hxc_l_y = hxc_l_drop.hxc_y + 0.18;
      double hxc_l_z = hxc_l_drop.hxc_z;
      struct hxc_caxecraft_content_RuntimePresentation *hxc_l_tmp_load_result_n17 = hxc_l_presentation;
      hxc_l_gc_roots[5] = (const void *)hxc_l_tmp_load_result_n17;
      if (hxc_l_tmp_load_result_n17 == NULL)
      {
        abort();
      }
      hxc_string hxc_l_tmp_class_field_load_result_n18 = (*hxc_l_tmp_load_result_n17).hxc_asset;
      hxc_l_gc_roots[6] = (const void *)hxc_l_presentation;
      int32_t hxc_l_tmp_class_field_load_result_n20 = (*hxc_l_presentation).hxc_cellIndex;
      double hxc_l_tmp_record_field_load_result_n21 = hxc_l_drop.hxc_x;
      double hxc_l_tmp_load_result_n22 = hxc_l_y;
      hxc_caxecraft_app_AuthoredItemRenderer_drawPresentation(hxc_l_camera, hxc_l_tmp_class_field_load_result_n18, hxc_l_tmp_class_field_load_result_n20, (struct Vector3){ .x = (float)hxc_l_tmp_record_field_load_result_n21, .y = (float)hxc_l_tmp_load_result_n22, .z = (float)hxc_l_z }, hxc_l_itemTexture, hxc_l_itemTextureReady, hxc_l_adventureTexture, hxc_l_adventureTextureReady, hxc_l_runtimeTextures, 0.72, 0.72);
    }
    hxc_record_aadcc2cb_destroy(&hxc_l_drop);
    hxc_array_7ef113d8_element_destroy(NULL, &hxc_l_tmp_array_element_owner_n10);
  }
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return;
}

void hxc_caxecraft_app_AuthoredItemRenderer_drawItemIcon(struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_registry, int32_t hxc_l_code, struct Texture hxc_l_itemTexture, bool hxc_l_itemTextureReady, struct Texture hxc_l_adventureTexture, bool hxc_l_adventureTextureReady, struct hxc_caxecraft_app_RuntimeTextureAtlasCatalog *hxc_l_runtimeTextures, int32_t hxc_l_x, int32_t hxc_l_y, int32_t hxc_l_size)
{
  const void *volatile hxc_l_gc_roots[13] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_registry;
  hxc_l_gc_roots[1] = (const void *)hxc_l_runtimeTextures;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 13, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_l_registry == NULL)
  {
    abort();
  }
  struct hxc_caxecraft_content_RuntimePresentation *hxc_l_tmp_instance_call_result_n0 = hxc_caxecraft_content_RuntimeContentRegistry_itemPresentation(hxc_l_registry, hxc_l_code);
  hxc_l_gc_roots[2] = (const void *)hxc_l_tmp_instance_call_result_n0;
  struct hxc_caxecraft_content_RuntimePresentation *hxc_l_presentation = hxc_l_tmp_instance_call_result_n0;
  hxc_l_gc_roots[3] = (const void *)hxc_l_presentation;
  hxc_l_gc_roots[4] = (const void *)NULL;
  if (hxc_l_presentation == NULL)
  {
    if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
    {
      abort();
    }
    return;
  }
  struct hxc_caxecraft_content_RuntimePresentation *hxc_l_tmp_load_result_n2 = hxc_l_presentation;
  hxc_l_gc_roots[5] = (const void *)hxc_l_tmp_load_result_n2;
  if (hxc_l_tmp_load_result_n2 == NULL)
  {
    abort();
  }
  hxc_string hxc_l_tmp_class_field_load_result_n3 = (*hxc_l_tmp_load_result_n2).hxc_asset;
  bool hxc_l_tmp_string_equality_result_n11 = hxc_l_tmp_class_field_load_result_n3.data != NULL && (hxc_l_tmp_class_field_load_result_n3.byte_length == (hxc_string){ (const uint8_t *)"items", 5, true, NULL }.byte_length && (hxc_l_tmp_class_field_load_result_n3.byte_length == 0 || memcmp(hxc_l_tmp_class_field_load_result_n3.data, (hxc_string){ (const uint8_t *)"items", 5, true, NULL }.data, hxc_l_tmp_class_field_load_result_n3.byte_length) == 0));
  bool hxc_l_tmp_string_equality_result_result_n5 = hxc_l_tmp_string_equality_result_n11;
  bool hxc_l_tmp_short_circuit_result_n12 = hxc_l_tmp_string_equality_result_result_n5;
  if (hxc_l_tmp_string_equality_result_result_n5)
  {
    hxc_l_tmp_short_circuit_result_n12 = hxc_l_itemTextureReady;
  }
  if (hxc_l_tmp_short_circuit_result_n12)
  {
    struct hxc_caxecraft_content_RuntimePresentation *hxc_l_tmp_load_result_n7 = hxc_l_presentation;
    hxc_l_gc_roots[6] = (const void *)hxc_l_tmp_load_result_n7;
    if (hxc_l_tmp_load_result_n7 == NULL)
    {
      abort();
    }
    int32_t hxc_l_tmp_class_field_load_result_n8 = (*hxc_l_tmp_load_result_n7).hxc_cellIndex;
    int32_t hxc_l_column_h71718a12fcac = hxc_i32_modulo_zero_safe(hxc_l_tmp_class_field_load_result_n8, 4);
    hxc_l_gc_roots[7] = (const void *)hxc_l_presentation;
    int32_t hxc_l_tmp_class_field_load_result_n10 = (*hxc_l_presentation).hxc_cellIndex;
    int32_t hxc_l_row_h03962263bb27 = hxc_l_tmp_class_field_load_result_n10 / 4;
    struct Color hxc_l_this1_h6c4faba67338 = (struct Color){ .r = 255, .g = 255, .b = 255, .a = 255 };
    double hxc_l_sourceWidth_h508dd57b6a51 = (double)(int32_t)hxc_l_itemTexture.width / (double)4;
    double hxc_l_sourceHeight_hc53653fe52ba = (double)(int32_t)hxc_l_itemTexture.height / (double)4;
    int32_t hxc_l_tmp_load_result_n14 = hxc_l_column_h71718a12fcac;
    double hxc_l_tmp_load_result_n15 = hxc_l_sourceWidth_h508dd57b6a51;
    int32_t hxc_l_tmp_load_result_n16 = hxc_l_row_h03962263bb27;
    double hxc_l_tmp_load_result_n17 = hxc_l_sourceHeight_hc53653fe52ba;
    double hxc_l_tmp_load_result_n18 = hxc_l_sourceWidth_h508dd57b6a51;
    double hxc_l_tmp_load_result_n19 = hxc_l_sourceHeight_hc53653fe52ba;
    DrawTexturePro(hxc_l_itemTexture, (struct Rectangle){ .x = (float)((double)hxc_l_tmp_load_result_n14 * hxc_l_tmp_load_result_n15), .y = (float)((double)hxc_l_tmp_load_result_n16 * hxc_l_tmp_load_result_n17), .width = (float)hxc_l_tmp_load_result_n18, .height = (float)hxc_l_tmp_load_result_n19 }, (struct Rectangle){ .x = (float)((double)hxc_l_x + 0.0), .y = (float)((double)hxc_l_y + 0.0), .width = (float)((double)hxc_l_size + 0.0), .height = (float)((double)hxc_l_size + 0.0) }, (struct Vector2){ .x = (float)0.0, .y = (float)0.0 }, (float)0.0, hxc_l_this1_h6c4faba67338);
  }
  else
  {
    struct hxc_caxecraft_content_RuntimePresentation *hxc_l_tmp_load_result_n24 = hxc_l_presentation;
    hxc_l_gc_roots[8] = (const void *)hxc_l_tmp_load_result_n24;
    if (hxc_l_tmp_load_result_n24 == NULL)
    {
      abort();
    }
    hxc_string hxc_l_tmp_class_field_load_result_n25 = (*hxc_l_tmp_load_result_n24).hxc_asset;
    bool hxc_l_tmp_string_equality_result_n18 = hxc_l_tmp_class_field_load_result_n25.data != NULL && (hxc_l_tmp_class_field_load_result_n25.byte_length == (hxc_string){ (const uint8_t *)"adventure-items", 15, true, NULL }.byte_length && (hxc_l_tmp_class_field_load_result_n25.byte_length == 0 || memcmp(hxc_l_tmp_class_field_load_result_n25.data, (hxc_string){ (const uint8_t *)"adventure-items", 15, true, NULL }.data, hxc_l_tmp_class_field_load_result_n25.byte_length) == 0));
    bool hxc_l_tmp_string_equality_result_result_n27 = hxc_l_tmp_string_equality_result_n18;
    bool hxc_l_tmp_short_circuit_result_n19 = hxc_l_tmp_string_equality_result_result_n27;
    if (hxc_l_tmp_string_equality_result_result_n27)
    {
      hxc_l_tmp_short_circuit_result_n19 = hxc_l_adventureTextureReady;
    }
    if (hxc_l_tmp_short_circuit_result_n19)
    {
      struct hxc_caxecraft_content_RuntimePresentation *hxc_l_tmp_load_result_n29 = hxc_l_presentation;
      hxc_l_gc_roots[9] = (const void *)hxc_l_tmp_load_result_n29;
      if (hxc_l_tmp_load_result_n29 == NULL)
      {
        abort();
      }
      int32_t hxc_l_tmp_class_field_load_result_n30 = (*hxc_l_tmp_load_result_n29).hxc_cellIndex;
      int32_t hxc_l_column_h1a878888b5e1 = hxc_i32_modulo_zero_safe(hxc_l_tmp_class_field_load_result_n30, 4);
      hxc_l_gc_roots[10] = (const void *)hxc_l_presentation;
      int32_t hxc_l_tmp_class_field_load_result_n32 = (*hxc_l_presentation).hxc_cellIndex;
      int32_t hxc_l_row_h61f4d2dfc6e4 = hxc_l_tmp_class_field_load_result_n32 / 4;
      struct Color hxc_l_this1_hf6afd2ff88ab = (struct Color){ .r = 255, .g = 255, .b = 255, .a = 255 };
      double hxc_l_sourceWidth_hcf2ac5d795ac = (double)(int32_t)hxc_l_adventureTexture.width / (double)4;
      double hxc_l_sourceHeight_h9ca9c425e2a4 = (double)(int32_t)hxc_l_adventureTexture.height / (double)4;
      int32_t hxc_l_tmp_load_result_n36 = hxc_l_column_h1a878888b5e1;
      double hxc_l_tmp_load_result_n37 = hxc_l_sourceWidth_hcf2ac5d795ac;
      int32_t hxc_l_tmp_load_result_n38 = hxc_l_row_h61f4d2dfc6e4;
      double hxc_l_tmp_load_result_n39 = hxc_l_sourceHeight_h9ca9c425e2a4;
      double hxc_l_tmp_load_result_n40 = hxc_l_sourceWidth_hcf2ac5d795ac;
      double hxc_l_tmp_load_result_n41 = hxc_l_sourceHeight_h9ca9c425e2a4;
      DrawTexturePro(hxc_l_adventureTexture, (struct Rectangle){ .x = (float)((double)hxc_l_tmp_load_result_n36 * hxc_l_tmp_load_result_n37), .y = (float)((double)hxc_l_tmp_load_result_n38 * hxc_l_tmp_load_result_n39), .width = (float)hxc_l_tmp_load_result_n40, .height = (float)hxc_l_tmp_load_result_n41 }, (struct Rectangle){ .x = (float)((double)hxc_l_x + 0.0), .y = (float)((double)hxc_l_y + 0.0), .width = (float)((double)hxc_l_size + 0.0), .height = (float)((double)hxc_l_size + 0.0) }, (struct Vector2){ .x = (float)0.0, .y = (float)0.0 }, (float)0.0, hxc_l_this1_hf6afd2ff88ab);
    }
    else
    {
      if (hxc_l_runtimeTextures == NULL)
      {
        abort();
      }
      struct hxc_caxecraft_content_RuntimePresentation *hxc_l_tmp_load_result_n46 = hxc_l_presentation;
      hxc_l_gc_roots[11] = (const void *)hxc_l_tmp_load_result_n46;
      if (hxc_l_tmp_load_result_n46 == NULL)
      {
        abort();
      }
      hxc_string hxc_l_tmp_class_field_load_result_n47 = (*hxc_l_tmp_load_result_n46).hxc_asset;
      hxc_l_gc_roots[12] = (const void *)hxc_l_presentation;
      int32_t hxc_l_tmp_class_field_load_result_n49 = (*hxc_l_presentation).hxc_cellIndex;
      hxc_caxecraft_app_RuntimeTextureAtlasCatalog_drawCell(hxc_l_runtimeTextures, hxc_l_tmp_class_field_load_result_n47, hxc_l_tmp_class_field_load_result_n49, hxc_l_x, hxc_l_y, hxc_l_size, hxc_l_size);
    }
  }
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return;
}

void hxc_caxecraft_app_AuthoredItemRenderer_drawPresentation(struct Camera3D hxc_l_camera, hxc_string hxc_l_asset, int32_t hxc_l_cellIndex, struct Vector3 hxc_l_position, struct Texture hxc_l_itemTexture, bool hxc_l_itemTextureReady, struct Texture hxc_l_adventureTexture, bool hxc_l_adventureTextureReady, struct hxc_caxecraft_app_RuntimeTextureAtlasCatalog *hxc_l_runtimeTextures, double hxc_l_width, double hxc_l_height)
{
  const void *volatile hxc_l_gc_roots[1] = { NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_runtimeTextures;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 1, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  bool hxc_l_tmp_string_equality_result_n11 = hxc_l_asset.data != NULL && (hxc_l_asset.byte_length == (hxc_string){ (const uint8_t *)"items", 5, true, NULL }.byte_length && (hxc_l_asset.byte_length == 0 || memcmp(hxc_l_asset.data, (hxc_string){ (const uint8_t *)"items", 5, true, NULL }.data, hxc_l_asset.byte_length) == 0));
  bool hxc_l_tmp_string_equality_result_result_n1 = hxc_l_tmp_string_equality_result_n11;
  bool hxc_l_tmp_short_circuit_result_n12 = hxc_l_tmp_string_equality_result_result_n1;
  if (hxc_l_tmp_string_equality_result_result_n1)
  {
    hxc_l_tmp_short_circuit_result_n12 = hxc_l_itemTextureReady;
  }
  if (hxc_l_tmp_short_circuit_result_n12)
  {
    int32_t hxc_l_column_hc4381144337c = hxc_i32_modulo_zero_safe(hxc_l_cellIndex, 4);
    int32_t hxc_l_row_h84368ad0387e = hxc_l_cellIndex / 4;
    struct Color hxc_l_this1_hc0368da4444f = (struct Color){ .r = 255, .g = 255, .b = 255, .a = 255 };
    bool hxc_l_mirrored_h90db1aa0902a = false;
    double hxc_l_sourceWidth_hb450d60a7a39 = (double)(int32_t)hxc_l_itemTexture.width / (double)4;
    double hxc_l_sourceHeight_h7c62607aee7a = (double)(int32_t)hxc_l_itemTexture.height / (double)4;
    bool hxc_l_tmp_load_result_n6 = hxc_l_mirrored_h90db1aa0902a;
    int32_t hxc_l_tmp_conditional_result_n20 = 0;
    if (hxc_l_tmp_load_result_n6)
    {
      hxc_l_tmp_conditional_result_n20 = hxc_i32_add_wrapping(hxc_l_column_hc4381144337c, 1);
    }
    else
    {
      hxc_l_tmp_conditional_result_n20 = hxc_l_column_hc4381144337c;
    }
    int32_t hxc_l_tmp_conditional_load_result_n9 = hxc_l_tmp_conditional_result_n20;
    double hxc_l_left_h6220525091c8 = (double)hxc_l_tmp_conditional_load_result_n9 * hxc_l_sourceWidth_hb450d60a7a39;
    rlDrawRenderBatchActive();
    rlDisableDepthMask();
    struct Camera3D hxc_l_tmp_native_call_argument_0_n21 = hxc_l_camera;
    struct Texture hxc_l_tmp_native_call_argument_1_n22 = hxc_l_itemTexture;
    float hxc_l_tmp_imported_struct_field_x_n23 = (float)hxc_l_left_h6220525091c8;
    int32_t hxc_l_tmp_load_result_n12 = hxc_l_row_h84368ad0387e;
    float hxc_l_tmp_imported_struct_field_y_n24 = (float)((double)hxc_l_tmp_load_result_n12 * hxc_l_sourceHeight_h7c62607aee7a);
    bool hxc_l_tmp_load_result_n14 = hxc_l_mirrored_h90db1aa0902a;
    double hxc_l_tmp_conditional_result_n25 = 0.0;
    if (hxc_l_tmp_load_result_n14)
    {
      hxc_l_tmp_conditional_result_n25 = -hxc_l_sourceWidth_hb450d60a7a39;
    }
    else
    {
      hxc_l_tmp_conditional_result_n25 = hxc_l_sourceWidth_hb450d60a7a39;
    }
    double hxc_l_tmp_conditional_load_result_n17 = hxc_l_tmp_conditional_result_n25;
    double hxc_l_tmp_load_result_n18 = hxc_l_sourceHeight_h7c62607aee7a;
    float hxc_l_tmp_imported_struct_field_x_load_result_n19 = hxc_l_tmp_imported_struct_field_x_n23;
    float hxc_l_tmp_imported_struct_field_y_load_result_n20 = hxc_l_tmp_imported_struct_field_y_n24;
    struct Color hxc_l_tmp_load_result_n23 = hxc_l_this1_hc0368da4444f;
    struct Camera3D hxc_l_tmp_native_call_argument_0_load_result_n24 = hxc_l_tmp_native_call_argument_0_n21;
    DrawBillboardRec(hxc_l_tmp_native_call_argument_0_load_result_n24, hxc_l_tmp_native_call_argument_1_n22, (struct Rectangle){ .x = hxc_l_tmp_imported_struct_field_x_load_result_n19, .y = hxc_l_tmp_imported_struct_field_y_load_result_n20, .width = (float)hxc_l_tmp_conditional_load_result_n17, .height = (float)hxc_l_tmp_load_result_n18 }, hxc_l_position, (struct Vector2){ .x = (float)hxc_l_width, .y = (float)hxc_l_height }, hxc_l_tmp_load_result_n23);
    rlDrawRenderBatchActive();
    rlEnableDepthMask();
  }
  else
  {
    bool hxc_l_tmp_string_equality_result_n27 = hxc_l_asset.data != NULL && (hxc_l_asset.byte_length == (hxc_string){ (const uint8_t *)"adventure-items", 15, true, NULL }.byte_length && (hxc_l_asset.byte_length == 0 || memcmp(hxc_l_asset.data, (hxc_string){ (const uint8_t *)"adventure-items", 15, true, NULL }.data, hxc_l_asset.byte_length) == 0));
    bool hxc_l_tmp_string_equality_result_result_n27 = hxc_l_tmp_string_equality_result_n27;
    bool hxc_l_tmp_short_circuit_result_n28 = hxc_l_tmp_string_equality_result_result_n27;
    if (hxc_l_tmp_string_equality_result_result_n27)
    {
      hxc_l_tmp_short_circuit_result_n28 = hxc_l_adventureTextureReady;
    }
    if (hxc_l_tmp_short_circuit_result_n28)
    {
      int32_t hxc_l_column_hfe197a32978c = hxc_i32_modulo_zero_safe(hxc_l_cellIndex, 4);
      int32_t hxc_l_row_h5cada314cc08 = hxc_l_cellIndex / 4;
      struct Color hxc_l_this1_h98bb38a1f1b2 = (struct Color){ .r = 255, .g = 255, .b = 255, .a = 255 };
      bool hxc_l_mirrored_hf6b830cc3eaa = false;
      double hxc_l_sourceWidth_h849af7b3d8c0 = (double)(int32_t)hxc_l_adventureTexture.width / (double)4;
      double hxc_l_sourceHeight_h427ca6fbeb63 = (double)(int32_t)hxc_l_adventureTexture.height / (double)4;
      bool hxc_l_tmp_load_result_n32 = hxc_l_mirrored_hf6b830cc3eaa;
      int32_t hxc_l_tmp_conditional_result_n36 = 0;
      if (hxc_l_tmp_load_result_n32)
      {
        hxc_l_tmp_conditional_result_n36 = hxc_i32_add_wrapping(hxc_l_column_hfe197a32978c, 1);
      }
      else
      {
        hxc_l_tmp_conditional_result_n36 = hxc_l_column_hfe197a32978c;
      }
      int32_t hxc_l_tmp_conditional_load_result_n35 = hxc_l_tmp_conditional_result_n36;
      double hxc_l_left_h6f71fd0926dd = (double)hxc_l_tmp_conditional_load_result_n35 * hxc_l_sourceWidth_h849af7b3d8c0;
      rlDrawRenderBatchActive();
      rlDisableDepthMask();
      struct Camera3D hxc_l_tmp_native_call_argument_0_n37 = hxc_l_camera;
      struct Texture hxc_l_tmp_native_call_argument_1_n38 = hxc_l_adventureTexture;
      float hxc_l_tmp_imported_struct_field_x_n39 = (float)hxc_l_left_h6f71fd0926dd;
      int32_t hxc_l_tmp_load_result_n38 = hxc_l_row_h5cada314cc08;
      float hxc_l_tmp_imported_struct_field_y_n40 = (float)((double)hxc_l_tmp_load_result_n38 * hxc_l_sourceHeight_h427ca6fbeb63);
      bool hxc_l_tmp_load_result_n40 = hxc_l_mirrored_hf6b830cc3eaa;
      double hxc_l_tmp_conditional_result_n41 = 0.0;
      if (hxc_l_tmp_load_result_n40)
      {
        hxc_l_tmp_conditional_result_n41 = -hxc_l_sourceWidth_h849af7b3d8c0;
      }
      else
      {
        hxc_l_tmp_conditional_result_n41 = hxc_l_sourceWidth_h849af7b3d8c0;
      }
      double hxc_l_tmp_conditional_load_result_n43 = hxc_l_tmp_conditional_result_n41;
      double hxc_l_tmp_load_result_n44 = hxc_l_sourceHeight_h427ca6fbeb63;
      float hxc_l_tmp_imported_struct_field_x_load_result_n45 = hxc_l_tmp_imported_struct_field_x_n39;
      float hxc_l_tmp_imported_struct_field_y_load_result_n46 = hxc_l_tmp_imported_struct_field_y_n40;
      struct Color hxc_l_tmp_load_result_n49 = hxc_l_this1_h98bb38a1f1b2;
      struct Camera3D hxc_l_tmp_native_call_argument_0_load_result_n50 = hxc_l_tmp_native_call_argument_0_n37;
      DrawBillboardRec(hxc_l_tmp_native_call_argument_0_load_result_n50, hxc_l_tmp_native_call_argument_1_n38, (struct Rectangle){ .x = hxc_l_tmp_imported_struct_field_x_load_result_n45, .y = hxc_l_tmp_imported_struct_field_y_load_result_n46, .width = (float)hxc_l_tmp_conditional_load_result_n43, .height = (float)hxc_l_tmp_load_result_n44 }, hxc_l_position, (struct Vector2){ .x = (float)hxc_l_width, .y = (float)hxc_l_height }, hxc_l_tmp_load_result_n49);
      rlDrawRenderBatchActive();
      rlEnableDepthMask();
    }
    else
    {
      if (hxc_l_runtimeTextures == NULL)
      {
        abort();
      }
      hxc_caxecraft_app_RuntimeTextureAtlasCatalog_drawSprite(hxc_l_runtimeTextures, hxc_l_camera, hxc_l_asset, hxc_l_cellIndex, hxc_l_position, hxc_l_width, hxc_l_height, false);
    }
  }
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return;
}

void hxc_caxecraft_app_AuthoredItemRenderer_drawWorldItems(struct hxc_caxecraft_content_RuntimeContentRegistry *hxc_l_registry, struct Camera3D hxc_l_camera, const int32_t *hxc_l_active, size_t hxc_l_length, struct hxc_caxecraft_app_PlayableLevelView *hxc_l_level, struct Texture hxc_l_itemTexture, bool hxc_l_itemTextureReady, struct Texture hxc_l_adventureTexture, bool hxc_l_adventureTextureReady, struct hxc_caxecraft_app_RuntimeTextureAtlasCatalog *hxc_l_runtimeTextures)
{
  const void *volatile hxc_l_gc_roots[8] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };
  hxc_l_gc_roots[0] = (const void *)hxc_l_registry;
  hxc_l_gc_roots[1] = (const void *)hxc_l_level;
  hxc_l_gc_roots[2] = (const void *)hxc_l_runtimeTextures;
  struct hxc_gc_root_frame hxc_l_gc_frame = HXC_GC_ROOT_FRAME_INITIALIZER;
  if (hxc_gc_root_frame_push(&hxc_program_gc_thread, hxc_l_gc_roots, 8, &hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  const int32_t *hxc_l_borrow = hxc_l_active;
  size_t hxc_l_tmp_length_n9 = hxc_l_length;
  int32_t hxc_l_inactive = 0;
  int32_t hxc_l_index = 0;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n0 = hxc_l_index;
    if (hxc_l_level == NULL)
    {
      abort();
    }
    struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n1 = (*hxc_l_level).hxc_items;
    int32_t hxc_l_tmp_array_length_result_n2;
    if (hxc_array_ref_length(hxc_l_tmp_class_field_load_result_n1, &hxc_l_tmp_array_length_result_n2) != HXC_STATUS_OK)
    {
      abort();
    }
    if (!(hxc_l_tmp_load_result_n0 < hxc_l_tmp_array_length_result_n2))
    {
      break;
    }
    int32_t hxc_l_tmp_load_result_n3 = hxc_l_index;
    if (hxc_l_tmp_load_result_n3 < 0 || (size_t)hxc_l_tmp_load_result_n3 >= hxc_l_tmp_length_n9)
    {
      abort();
    }
    int32_t hxc_l_tmp_collection_index_load_result_n4 = hxc_l_borrow[(size_t)hxc_l_tmp_load_result_n3];
    if (hxc_l_tmp_collection_index_load_result_n4 != hxc_l_inactive)
    {
      struct hxc_array_ref *hxc_l_tmp_class_field_load_result_n6 = (*hxc_l_level).hxc_items;
      struct hxc_caxecraft_app_LoadedWorldItem hxc_l_tmp_array_get_result_n8;
      if (hxc_array_ref_get_copy(hxc_l_tmp_class_field_load_result_n6, (size_t)hxc_l_index, &hxc_l_tmp_array_get_result_n8) != HXC_STATUS_OK)
      {
        abort();
      }
      struct hxc_caxecraft_app_LoadedWorldItem hxc_l_loaded = hxc_l_tmp_array_get_result_n8;
      int32_t hxc_l_code = hxc_l_loaded.hxc_storageCode;
      if (hxc_l_registry == NULL)
      {
        abort();
      }
      struct hxc_caxecraft_content_RuntimePresentation *hxc_l_tmp_instance_call_result_n11 = hxc_caxecraft_content_RuntimeContentRegistry_itemPresentation(hxc_l_registry, hxc_l_code);
      hxc_l_gc_roots[3] = (const void *)hxc_l_tmp_instance_call_result_n11;
      struct hxc_caxecraft_content_RuntimePresentation *hxc_l_presentation = hxc_l_tmp_instance_call_result_n11;
      hxc_l_gc_roots[4] = (const void *)hxc_l_presentation;
      hxc_l_gc_roots[5] = (const void *)NULL;
      if (hxc_l_presentation != NULL)
      {
        double hxc_l_y = (double)hxc_l_loaded.hxc_yMilli / 1000.0 + 0.42;
        double hxc_l_z = (double)hxc_l_loaded.hxc_zMilli / 1000.0;
        int32_t hxc_l_tmp_record_field_load_result_n15 = hxc_l_loaded.hxc_xMilli;
        double hxc_l_tmp_load_result_n16 = hxc_l_y;
        struct Vector3 hxc_l_position = (struct Vector3){ .x = (float)((double)hxc_l_tmp_record_field_load_result_n15 / 1000.0), .y = (float)hxc_l_tmp_load_result_n16, .z = (float)hxc_l_z };
        struct hxc_caxecraft_content_RuntimePresentation *hxc_l_tmp_load_result_n19 = hxc_l_presentation;
        hxc_l_gc_roots[6] = (const void *)hxc_l_tmp_load_result_n19;
        if (hxc_l_tmp_load_result_n19 == NULL)
        {
          abort();
        }
        hxc_string hxc_l_tmp_class_field_load_result_n20 = (*hxc_l_tmp_load_result_n19).hxc_asset;
        hxc_l_gc_roots[7] = (const void *)hxc_l_presentation;
        int32_t hxc_l_tmp_class_field_load_result_n22 = (*hxc_l_presentation).hxc_cellIndex;
        hxc_caxecraft_app_AuthoredItemRenderer_drawPresentation(hxc_l_camera, hxc_l_tmp_class_field_load_result_n20, hxc_l_tmp_class_field_load_result_n22, hxc_l_position, hxc_l_itemTexture, hxc_l_itemTextureReady, hxc_l_adventureTexture, hxc_l_adventureTextureReady, hxc_l_runtimeTextures, 0.72, 0.72);
      }
    }
    hxc_l_index = hxc_i32_add_wrapping(hxc_l_index, 1);
  }
  if (hxc_gc_root_frame_pop(&hxc_l_gc_frame) != HXC_STATUS_OK)
  {
    abort();
  }
  return;
}
