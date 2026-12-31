#include "hxc/program.h"

bool hxc_caxecraft_gameplay_ItemDrop_anyInRange(struct hxc_array_ref *hxc_l_drops, double hxc_l_playerX, double hxc_l_playerY, double hxc_l_playerZ)
{
  struct hxc_caxecraft_gameplay_ItemDropState hxc_l_drop = { 0 };
  struct hxc_caxecraft_gameplay_ItemDropState hxc_l_tmp_array_element_owner_n6 = { 0 };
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
    hxc_l_tmp_array_element_owner_n6 = hxc_l_tmp_array_get_result_n3;
    hxc_l_drop = hxc_l_tmp_array_element_owner_n6;
    if (hxc_record_aadcc2cb_retain(&hxc_l_drop) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_g = hxc_i32_add_wrapping(hxc_l_g, 1);
    bool hxc_l_tmp_call_result_n7 = hxc_caxecraft_gameplay_ItemDrop_isInRange(hxc_l_drop, hxc_l_playerX, hxc_l_playerY, hxc_l_playerZ);
    if (hxc_l_tmp_call_result_n7)
    {
      hxc_record_aadcc2cb_destroy(&hxc_l_drop);
      hxc_array_7ef113d8_element_destroy(NULL, &hxc_l_tmp_array_element_owner_n6);
      return true;
    }
    hxc_record_aadcc2cb_destroy(&hxc_l_drop);
    hxc_array_7ef113d8_element_destroy(NULL, &hxc_l_tmp_array_element_owner_n6);
  }
  return false;
}

struct hxc_caxecraft_gameplay_DropCollection hxc_caxecraft_gameplay_ItemDrop_collectAimed(struct hxc_array_ref *hxc_l_drops, struct hxc_caxecraft_gameplay_InventoryState hxc_l_inventory, int32_t hxc_l_index)
{
  struct hxc_caxecraft_gameplay_DropCollection hxc_l_tmp_call_result_n1 = hxc_caxecraft_gameplay_ItemDrop_collectSelected(hxc_l_drops, hxc_l_inventory, (struct hxc_caxecraft_gameplay_ItemDrop_DropSelection){ .hxc_tag = hxc_caxecraft_gameplay_ItemDrop_DropSelection_AimedAt, .hxc_payload.hxc_AimedAt.hxc_index = hxc_l_index });
  return hxc_l_tmp_call_result_n1;
}

struct hxc_caxecraft_gameplay_ItemDropState hxc_caxecraft_gameplay_ItemDrop_collectAmount(struct hxc_caxecraft_gameplay_ItemDropState hxc_l_state, int32_t hxc_l_amount)
{
  bool hxc_l_tmp_short_circuit_result_n2 = !hxc_l_state.hxc_active;
  if (!!hxc_l_state.hxc_active)
  {
    hxc_l_tmp_short_circuit_result_n2 = hxc_l_amount <= 0;
  }
  if (!hxc_l_tmp_short_circuit_result_n2)
  {
    struct hxc_caxecraft_gameplay_ItemDropState hxc_l_tmp_call_result_n9 = hxc_caxecraft_gameplay_ItemDrop_make(hxc_l_state.hxc_item, hxc_l_state.hxc_x, hxc_l_state.hxc_y, hxc_l_state.hxc_z, hxc_i32_subtract_wrapping(hxc_l_state.hxc_amount, hxc_l_amount), hxc_l_state.hxc_gift);
    return hxc_l_tmp_call_result_n9;
  }
  struct hxc_caxecraft_gameplay_ItemDropState hxc_l_tmp_returned_record_owner_n3 = hxc_l_state;
  if (hxc_record_aadcc2cb_retain(&hxc_l_tmp_returned_record_owner_n3) != HXC_STATUS_OK)
  {
    abort();
  }
  return hxc_l_tmp_returned_record_owner_n3;
}

struct hxc_caxecraft_gameplay_DropCollection hxc_caxecraft_gameplay_ItemDrop_collectInRange(struct hxc_array_ref *hxc_l_drops, struct hxc_caxecraft_gameplay_InventoryState hxc_l_inventory, double hxc_l_playerX, double hxc_l_playerY, double hxc_l_playerZ)
{
  struct hxc_caxecraft_gameplay_DropCollection hxc_l_tmp_call_result_n1 = hxc_caxecraft_gameplay_ItemDrop_collectSelected(hxc_l_drops, hxc_l_inventory, (struct hxc_caxecraft_gameplay_ItemDrop_DropSelection){ .hxc_tag = hxc_caxecraft_gameplay_ItemDrop_DropSelection_WithinReach, .hxc_payload.hxc_WithinReach.hxc_x = hxc_l_playerX, .hxc_payload.hxc_WithinReach.hxc_y = hxc_l_playerY, .hxc_payload.hxc_WithinReach.hxc_z = hxc_l_playerZ });
  return hxc_l_tmp_call_result_n1;
}

struct hxc_caxecraft_gameplay_DropCollection hxc_caxecraft_gameplay_ItemDrop_collectSelected(struct hxc_array_ref *hxc_l_drops, struct hxc_caxecraft_gameplay_InventoryState hxc_l_inventory, struct hxc_caxecraft_gameplay_ItemDrop_DropSelection hxc_l_selection)
{
  struct hxc_caxecraft_gameplay_ItemDropState hxc_l_drop = { 0 };
  struct hxc_caxecraft_gameplay_ItemDropState hxc_l_tmp_array_element_owner_n12 = { 0 };
  struct hxc_caxecraft_gameplay_ItemDropState hxc_l_kept = { 0 };
  struct hxc_caxecraft_gameplay_InventoryState hxc_l_held = hxc_l_inventory;
  if (hxc_record_87f21908_retain(&hxc_l_held) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_collected = 0;
  int32_t hxc_l_healing = 0;
  int32_t hxc_l_refused = 0;
  struct hxc_array_ref *hxc_l_tmp_array_create_result_n0 = NULL;
  if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(struct hxc_caxecraft_gameplay_ItemDropState), _Alignof(struct hxc_caxecraft_gameplay_ItemDropState), NULL, hxc_array_7ef113d8_element_copy, hxc_array_7ef113d8_element_assign, hxc_array_7ef113d8_element_destroy }, &hxc_l_tmp_array_create_result_n0) != HXC_STATUS_OK)
  {
    abort();
  }
  struct hxc_array_ref *hxc_l_remaining = hxc_l_tmp_array_create_result_n0;
  int32_t hxc_l_g = 0;
  int32_t hxc_l_tmp_array_length_result_n1;
  if (hxc_array_ref_length(hxc_l_drops, &hxc_l_tmp_array_length_result_n1) != HXC_STATUS_OK)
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
    struct hxc_caxecraft_gameplay_ItemDropState hxc_l_tmp_array_get_result_n6;
    if (hxc_array_ref_get_copy(hxc_l_drops, (size_t)hxc_l_index, &hxc_l_tmp_array_get_result_n6) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_array_element_owner_n12 = hxc_l_tmp_array_get_result_n6;
    hxc_l_drop = hxc_l_tmp_array_element_owner_n12;
    if (hxc_record_aadcc2cb_retain(&hxc_l_drop) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_kept = hxc_l_drop;
    if (hxc_record_aadcc2cb_retain(&hxc_l_kept) != HXC_STATUS_OK)
    {
      abort();
    }
    bool hxc_l_selected = { 0 };
    switch (hxc_l_selection.hxc_tag) {
      case hxc_caxecraft_gameplay_ItemDrop_DropSelection_WithinReach:
        {
          if (hxc_l_selection.hxc_tag != hxc_caxecraft_gameplay_ItemDrop_DropSelection_WithinReach)
          {
            abort();
          }
          double hxc_l_tmp_enum_payload_project_n9 = hxc_l_selection.hxc_payload.hxc_WithinReach.hxc_x;
          double hxc_l_x = hxc_l_tmp_enum_payload_project_n9;
          if (hxc_l_selection.hxc_tag != hxc_caxecraft_gameplay_ItemDrop_DropSelection_WithinReach)
          {
            abort();
          }
          double hxc_l_tmp_enum_payload_project_n10 = hxc_l_selection.hxc_payload.hxc_WithinReach.hxc_y;
          double hxc_l_y = hxc_l_tmp_enum_payload_project_n10;
          if (hxc_l_selection.hxc_tag != hxc_caxecraft_gameplay_ItemDrop_DropSelection_WithinReach)
          {
            abort();
          }
          double hxc_l_tmp_enum_payload_project_n11 = hxc_l_selection.hxc_payload.hxc_WithinReach.hxc_z;
          double hxc_l_z = hxc_l_tmp_enum_payload_project_n11;
          struct hxc_caxecraft_gameplay_ItemDropState hxc_l_tmp_load_result_n12 = hxc_l_drop;
          double hxc_l_tmp_load_result_n13 = hxc_l_x;
          double hxc_l_tmp_load_result_n14 = hxc_l_y;
          bool hxc_l_tmp_call_result_n16 = hxc_caxecraft_gameplay_ItemDrop_isInRange(hxc_l_tmp_load_result_n12, hxc_l_tmp_load_result_n13, hxc_l_tmp_load_result_n14, hxc_l_z);
          hxc_l_selected = hxc_l_tmp_call_result_n16;
          break;
        }
      case hxc_caxecraft_gameplay_ItemDrop_DropSelection_AimedAt:
        {
          if (hxc_l_selection.hxc_tag != hxc_caxecraft_gameplay_ItemDrop_DropSelection_AimedAt)
          {
            abort();
          }
          int32_t hxc_l_tmp_enum_payload_project_n17 = hxc_l_selection.hxc_payload.hxc_AimedAt.hxc_index;
          int32_t hxc_l_target = hxc_l_tmp_enum_payload_project_n17;
          int32_t hxc_l_tmp_load_result_n18 = hxc_l_index;
          int32_t hxc_l_tmp_load_result_n19 = hxc_l_target;
          bool hxc_l_tmp_short_circuit_result_n19 = hxc_l_tmp_load_result_n18 == hxc_l_tmp_load_result_n19;
          if (hxc_l_tmp_load_result_n18 == hxc_l_tmp_load_result_n19)
          {
            hxc_l_tmp_short_circuit_result_n19 = hxc_l_drop.hxc_active;
          }
          hxc_l_selected = hxc_l_tmp_short_circuit_result_n19;
          break;
        }
      default:
        {
          abort();
        }
    }
    if (hxc_l_selected)
    {
      struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_load_result_n23 = hxc_l_held;
      struct hxc_caxecraft_gameplay_ItemDefinition hxc_l_tmp_record_field_load_result_n24 = hxc_l_drop.hxc_item;
      int32_t hxc_l_tmp_call_result_n26 = hxc_caxecraft_gameplay_Inventory_acceptedAmount(hxc_l_tmp_load_result_n23, hxc_l_tmp_record_field_load_result_n24, hxc_l_drop.hxc_amount);
      int32_t hxc_l_accepted = hxc_l_tmp_call_result_n26;
      struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_load_result_n27 = hxc_l_held;
      struct hxc_caxecraft_gameplay_ItemDefinition hxc_l_tmp_record_field_load_result_n28 = hxc_l_drop.hxc_item;
      struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_call_result_n30 = hxc_caxecraft_gameplay_Inventory_collectItem(hxc_l_tmp_load_result_n27, hxc_l_tmp_record_field_load_result_n28, hxc_l_accepted);
      hxc_record_87f21908_destroy(&hxc_l_held);
      hxc_l_held = hxc_l_tmp_call_result_n30;
      int32_t hxc_l_tmp_compound_load_result_n31 = hxc_l_collected;
      hxc_l_collected = hxc_i32_add_wrapping(hxc_l_tmp_compound_load_result_n31, hxc_l_accepted);
      struct hxc_caxecraft_gameplay_ItemDropState hxc_l_tmp_load_result_n33 = hxc_l_drop;
      struct hxc_caxecraft_gameplay_ItemDropState hxc_l_tmp_call_result_n35 = hxc_caxecraft_gameplay_ItemDrop_collectAmount(hxc_l_tmp_load_result_n33, hxc_l_accepted);
      hxc_record_aadcc2cb_destroy(&hxc_l_kept);
      hxc_l_kept = hxc_l_tmp_call_result_n35;
      bool hxc_l_heals = hxc_l_drop.hxc_item.hxc_use == hxc_caxecraft_gameplay_ItemUse_ConsumeOneHeart;
      if (hxc_l_heals)
      {
        int32_t hxc_l_tmp_compound_load_result_n39 = hxc_l_healing;
        hxc_l_healing = hxc_i32_add_wrapping(hxc_l_tmp_compound_load_result_n39, hxc_l_accepted);
      }
      if (hxc_l_kept.hxc_active)
      {
        bool hxc_l_tmp_load_result_n42 = hxc_l_heals;
        int32_t hxc_l_tmp_conditional_result_n22 = 0;
        if (hxc_l_tmp_load_result_n42)
        {
          hxc_l_tmp_conditional_result_n22 = 1;
        }
        else
        {
          hxc_l_tmp_conditional_result_n22 = 3;
        }
        hxc_l_refused = hxc_l_tmp_conditional_result_n22;
      }
    }
    if (hxc_l_kept.hxc_active)
    {
      struct hxc_array_ref *hxc_l_tmp_load_result_n45 = hxc_l_remaining;
      int32_t hxc_l_tmp_array_push_result_n47;
      if (hxc_array_ref_push_copy(hxc_l_tmp_load_result_n45, &hxc_l_kept, &hxc_l_tmp_array_push_result_n47) != HXC_STATUS_OK)
      {
        abort();
      }
      (void)hxc_l_tmp_array_push_result_n47;
    }
    hxc_record_aadcc2cb_destroy(&hxc_l_kept);
    hxc_record_aadcc2cb_destroy(&hxc_l_drop);
    hxc_array_7ef113d8_element_destroy(NULL, &hxc_l_tmp_array_element_owner_n12);
  }
  struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_field_inventory_owner_n23 = hxc_l_held;
  if (hxc_record_87f21908_retain(&hxc_l_tmp_record_field_inventory_owner_n23) != HXC_STATUS_OK)
  {
    abort();
  }
  struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_field_inventory_owned_load_result_n49 = hxc_l_tmp_record_field_inventory_owner_n23;
  struct hxc_array_ref *hxc_l_tmp_record_field_remaining_owner_n24 = hxc_l_remaining;
  if (hxc_array_ref_retain(hxc_l_tmp_record_field_remaining_owner_n24) != HXC_STATUS_OK)
  {
    abort();
  }
  struct hxc_array_ref *hxc_l_tmp_record_field_remaining_owned_load_result_n51 = hxc_l_tmp_record_field_remaining_owner_n24;
  int32_t hxc_l_tmp_load_result_n52 = hxc_l_collected;
  int32_t hxc_l_tmp_load_result_n53 = hxc_l_healing;
  int32_t hxc_l_tmp_load_result_n54 = hxc_l_refused;
  if (hxc_array_ref_release(hxc_l_remaining) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_record_87f21908_destroy(&hxc_l_held);
  return (struct hxc_caxecraft_gameplay_DropCollection){ .hxc_collected = hxc_l_tmp_load_result_n52, .hxc_healingCollected = hxc_l_tmp_load_result_n53, .hxc_inventory = hxc_l_tmp_record_field_inventory_owned_load_result_n49, .hxc_refused = hxc_l_tmp_load_result_n54, .hxc_remaining = hxc_l_tmp_record_field_remaining_owned_load_result_n51 };
}

double hxc_caxecraft_gameplay_ItemDrop_distanceSquared(struct hxc_caxecraft_gameplay_ItemDropState hxc_l_state, double hxc_l_x, double hxc_l_y, double hxc_l_z)
{
  double hxc_l_dx = hxc_l_state.hxc_x - hxc_l_x;
  double hxc_l_dy = hxc_l_state.hxc_y - hxc_l_y;
  double hxc_l_dz = hxc_l_state.hxc_z - hxc_l_z;
  double hxc_l_tmp_load_result_n3 = hxc_l_dx;
  double hxc_l_tmp_load_result_n4 = hxc_l_dx;
  double hxc_l_tmp_load_result_n5 = hxc_l_dy;
  double hxc_l_tmp_load_result_n6 = hxc_l_dy;
  double hxc_l_tmp_load_result_n7 = hxc_l_dz;
  return hxc_l_tmp_load_result_n3 * hxc_l_tmp_load_result_n4 + hxc_l_tmp_load_result_n5 * hxc_l_tmp_load_result_n6 + hxc_l_tmp_load_result_n7 * hxc_l_dz;
}

struct hxc_caxecraft_gameplay_ItemDropState hxc_caxecraft_gameplay_ItemDrop_fallenTo(struct hxc_caxecraft_gameplay_ItemDropState hxc_l_drop, double hxc_l_groundY)
{
  struct hxc_caxecraft_gameplay_ItemDropState hxc_l_tmp_returned_record_owner_n3 = { 0 };
  double hxc_l_y = hxc_l_groundY + 0.24;
  if (!(hxc_l_y < hxc_l_drop.hxc_y - 0.001))
  {
    hxc_l_tmp_returned_record_owner_n3 = hxc_l_drop;
    if (hxc_record_aadcc2cb_retain(&hxc_l_tmp_returned_record_owner_n3) != HXC_STATUS_OK)
    {
      abort();
    }
    return hxc_l_tmp_returned_record_owner_n3;
  }
  struct hxc_caxecraft_gameplay_ItemDropState hxc_l_tmp_call_result_n8 = hxc_caxecraft_gameplay_ItemDrop_make(hxc_l_drop.hxc_item, hxc_l_drop.hxc_x, hxc_l_y, hxc_l_drop.hxc_z, hxc_l_drop.hxc_amount, hxc_l_drop.hxc_gift);
  return hxc_l_tmp_call_result_n8;
}

struct hxc_caxecraft_gameplay_ItemDropState hxc_caxecraft_gameplay_ItemDrop_fromDefeatedCharacter(struct hxc_caxecraft_domain_Character hxc_l_character, struct hxc_caxecraft_gameplay_ItemDefinition hxc_l_item, int32_t hxc_l_amount)
{
  bool hxc_l_tmp_short_circuit_result_n3 = hxc_l_character.hxc_id <= 0;
  if (!(hxc_l_character.hxc_id <= 0))
  {
    hxc_l_tmp_short_circuit_result_n3 = hxc_l_character.hxc_vitals.hxc_health > 0;
  }
  if (!hxc_l_tmp_short_circuit_result_n3)
  {
    struct hxc_caxecraft_gameplay_ItemDropState hxc_l_tmp_call_result_n17 = hxc_caxecraft_gameplay_ItemDrop_make(hxc_l_item, hxc_l_character.hxc_body.hxc_x, hxc_l_character.hxc_body.hxc_y + 0.24, hxc_l_character.hxc_body.hxc_z, hxc_l_amount, false);
    return hxc_l_tmp_call_result_n17;
  }
  struct hxc_caxecraft_gameplay_ItemDropState hxc_l_tmp_call_result_n10 = hxc_caxecraft_gameplay_ItemDrop_make(hxc_l_item, hxc_l_character.hxc_body.hxc_x, hxc_l_character.hxc_body.hxc_y + 0.24, hxc_l_character.hxc_body.hxc_z, 0, false);
  return hxc_l_tmp_call_result_n10;
}

struct hxc_caxecraft_gameplay_ItemDropState hxc_caxecraft_gameplay_ItemDrop_fromGift(struct hxc_caxecraft_domain_CharacterBody hxc_l_body, double hxc_l_groundY, struct hxc_caxecraft_gameplay_InventoryStack hxc_l_rest)
{
  struct hxc_caxecraft_gameplay_ItemDropState hxc_l_tmp_call_result_n4 = hxc_caxecraft_gameplay_ItemDrop_make(hxc_l_rest.hxc_item, hxc_l_body.hxc_x, hxc_l_groundY + 0.24, hxc_l_body.hxc_z, hxc_l_rest.hxc_quantity, true);
  return hxc_l_tmp_call_result_n4;
}

bool hxc_caxecraft_gameplay_ItemDrop_isInRange(struct hxc_caxecraft_gameplay_ItemDropState hxc_l_state, double hxc_l_playerX, double hxc_l_playerY, double hxc_l_playerZ)
{
  bool hxc_l_tmp_record_field_project_n0 = hxc_l_state.hxc_active;
  bool hxc_l_tmp_short_circuit_result_n4 = hxc_l_tmp_record_field_project_n0;
  if (hxc_l_tmp_record_field_project_n0)
  {
    double hxc_l_tmp_call_result_n1 = hxc_caxecraft_gameplay_ItemDrop_distanceSquared(hxc_l_state, hxc_l_playerX, hxc_l_playerY, hxc_l_playerZ);
    hxc_l_tmp_short_circuit_result_n4 = hxc_l_tmp_call_result_n1 <= 2.25;
  }
  return hxc_l_tmp_short_circuit_result_n4;
}

struct hxc_caxecraft_gameplay_ItemDropState hxc_caxecraft_gameplay_ItemDrop_make(struct hxc_caxecraft_gameplay_ItemDefinition hxc_l_item, double hxc_l_x, double hxc_l_y, double hxc_l_z, int32_t hxc_l_amount, bool hxc_l_gift)
{
  struct hxc_caxecraft_gameplay_ItemDefinition hxc_l_tmp_record_field_item_owner_n6 = hxc_l_item;
  if (hxc_record_3670a052_retain(&hxc_l_tmp_record_field_item_owner_n6) != HXC_STATUS_OK)
  {
    abort();
  }
  struct hxc_caxecraft_gameplay_ItemDefinition hxc_l_tmp_record_field_item_n7 = hxc_l_tmp_record_field_item_owner_n6;
  double hxc_l_tmp_record_field_x_n8 = hxc_l_x;
  double hxc_l_tmp_record_field_y_n9 = hxc_l_y;
  double hxc_l_tmp_record_field_z_n10 = hxc_l_z;
  int32_t hxc_l_tmp_conditional_result_n11 = 0;
  if (hxc_l_amount > 0)
  {
    hxc_l_tmp_conditional_result_n11 = hxc_l_amount;
  }
  else
  {
    hxc_l_tmp_conditional_result_n11 = 0;
  }
  int32_t hxc_l_tmp_conditional_load_result_n1 = hxc_l_tmp_conditional_result_n11;
  struct hxc_caxecraft_gameplay_ItemDefinition hxc_l_tmp_record_field_item_load_result_n2 = hxc_l_tmp_record_field_item_n7;
  double hxc_l_tmp_record_field_x_load_result_n3 = hxc_l_tmp_record_field_x_n8;
  double hxc_l_tmp_record_field_y_load_result_n4 = hxc_l_tmp_record_field_y_n9;
  return (struct hxc_caxecraft_gameplay_ItemDropState){ .hxc_active = hxc_l_amount > 0, .hxc_amount = hxc_l_tmp_conditional_load_result_n1, .hxc_gift = hxc_l_gift, .hxc_item = hxc_l_tmp_record_field_item_load_result_n2, .hxc_x = hxc_l_tmp_record_field_x_load_result_n3, .hxc_y = hxc_l_tmp_record_field_y_load_result_n4, .hxc_z = hxc_l_tmp_record_field_z_n10 };
}

struct hxc_caxecraft_domain_CharacterBody hxc_caxecraft_gameplay_ItemDrop_restingBody(struct hxc_caxecraft_gameplay_ItemDropState hxc_l_drop)
{
  struct hxc_caxecraft_domain_CharacterBody hxc_l_tmp_call_result_n3 = hxc_caxecraft_domain_CharacterPhysics_body(hxc_l_drop.hxc_x, hxc_l_drop.hxc_y - 0.24, hxc_l_drop.hxc_z);
  return hxc_l_tmp_call_result_n3;
}

struct hxc_array_ref *hxc_caxecraft_gameplay_ItemDrop_undeliveredGifts(struct hxc_array_ref *hxc_l_drops)
{
  struct hxc_caxecraft_gameplay_ItemDropState hxc_l_drop = { 0 };
  struct hxc_caxecraft_gameplay_ItemDropState hxc_l_tmp_array_element_owner_n4 = { 0 };
  struct hxc_caxecraft_gameplay_InventoryStack hxc_l_tmp_array_push_element_owner_n7 = { 0 };
  struct hxc_array_ref *hxc_l_tmp_array_create_result_n0 = NULL;
  if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(struct hxc_caxecraft_gameplay_InventoryStack), _Alignof(struct hxc_caxecraft_gameplay_InventoryStack), NULL, hxc_array_ba93e36d_element_copy, hxc_array_ba93e36d_element_assign, hxc_array_ba93e36d_element_destroy }, &hxc_l_tmp_array_create_result_n0) != HXC_STATUS_OK)
  {
    abort();
  }
  struct hxc_array_ref *hxc_l_result = hxc_l_tmp_array_create_result_n0;
  int32_t hxc_l_g = 0;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n1 = hxc_l_g;
    int32_t hxc_l_tmp_array_length_result_n2;
    if (hxc_array_ref_length(hxc_l_drops, &hxc_l_tmp_array_length_result_n2) != HXC_STATUS_OK)
    {
      abort();
    }
    if (!(hxc_l_tmp_load_result_n1 < hxc_l_tmp_array_length_result_n2))
    {
      break;
    }
    struct hxc_caxecraft_gameplay_ItemDropState hxc_l_tmp_array_get_result_n4;
    if (hxc_array_ref_get_copy(hxc_l_drops, (size_t)hxc_l_g, &hxc_l_tmp_array_get_result_n4) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_array_element_owner_n4 = hxc_l_tmp_array_get_result_n4;
    hxc_l_drop = hxc_l_tmp_array_element_owner_n4;
    if (hxc_record_aadcc2cb_retain(&hxc_l_drop) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_g = hxc_i32_add_wrapping(hxc_l_g, 1);
    bool hxc_l_tmp_record_field_load_result_n7 = hxc_l_drop.hxc_gift;
    bool hxc_l_tmp_short_circuit_result_n5 = hxc_l_tmp_record_field_load_result_n7;
    if (hxc_l_tmp_record_field_load_result_n7)
    {
      hxc_l_tmp_short_circuit_result_n5 = hxc_l_drop.hxc_active;
    }
    if (hxc_l_tmp_short_circuit_result_n5)
    {
      struct hxc_array_ref *hxc_l_tmp_load_result_n10 = hxc_l_result;
      struct hxc_caxecraft_gameplay_ItemDefinition hxc_l_tmp_record_field_item_owner_n6 = hxc_l_drop.hxc_item;
      if (hxc_record_3670a052_retain(&hxc_l_tmp_record_field_item_owner_n6) != HXC_STATUS_OK)
      {
        abort();
      }
      struct hxc_caxecraft_gameplay_ItemDefinition hxc_l_tmp_record_field_item_owned_load_result_n12 = hxc_l_tmp_record_field_item_owner_n6;
      hxc_l_tmp_array_push_element_owner_n7 = (struct hxc_caxecraft_gameplay_InventoryStack){ .hxc_item = hxc_l_tmp_record_field_item_owned_load_result_n12, .hxc_quantity = hxc_l_drop.hxc_amount };
      int32_t hxc_l_tmp_array_push_result_n16;
      if (hxc_array_ref_push_copy(hxc_l_tmp_load_result_n10, &hxc_l_tmp_array_push_element_owner_n7, &hxc_l_tmp_array_push_result_n16) != HXC_STATUS_OK)
      {
        abort();
      }
      (void)hxc_l_tmp_array_push_result_n16;
      hxc_record_1e3b3b31_destroy(&hxc_l_tmp_array_push_element_owner_n7);
    }
    hxc_record_aadcc2cb_destroy(&hxc_l_drop);
    hxc_array_7ef113d8_element_destroy(NULL, &hxc_l_tmp_array_element_owner_n4);
  }
  return hxc_l_result;
}

struct hxc_array_ref *hxc_caxecraft_gameplay_ItemDrop_withDrop(struct hxc_array_ref *hxc_l_drops, struct hxc_caxecraft_gameplay_ItemDropState hxc_l_drop)
{
  struct hxc_caxecraft_gameplay_ItemDropState hxc_l_tmp_array_set_element_owner_n12 = { 0 };
  struct hxc_array_ref *hxc_l_tmp_returned_array_owner_n2 = { 0 };
  struct hxc_array_ref *hxc_l_result = { 0 };
  struct hxc_caxecraft_gameplay_ItemDropState hxc_l_present = { 0 };
  struct hxc_caxecraft_gameplay_ItemDropState hxc_l_tmp_array_element_owner_n8 = { 0 };
  if (!hxc_l_drop.hxc_active)
  {
    hxc_l_tmp_returned_array_owner_n2 = hxc_l_drops;
    if (hxc_array_ref_retain(hxc_l_tmp_returned_array_owner_n2) != HXC_STATUS_OK)
    {
      abort();
    }
    return hxc_l_tmp_returned_array_owner_n2;
  }
  struct hxc_array_ref *hxc_l_tmp_array_copy_result_n2 = NULL;
  if (hxc_array_ref_copy(hxc_l_drops, &hxc_l_tmp_array_copy_result_n2) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_result = hxc_l_tmp_array_copy_result_n2;
  int32_t hxc_l_g = 0;
  int32_t hxc_l_tmp_array_length_result_n4;
  if (hxc_array_ref_length(hxc_l_result, &hxc_l_tmp_array_length_result_n4) != HXC_STATUS_OK)
  {
    abort();
  }
  int32_t hxc_l_g1 = hxc_l_tmp_array_length_result_n4;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n5 = hxc_l_g;
    if (!(hxc_l_tmp_load_result_n5 < hxc_l_g1))
    {
      break;
    }
    int32_t hxc_l_tmp_increment_load_result_n7 = hxc_l_g;
    hxc_l_g = hxc_i32_add_wrapping(hxc_l_tmp_increment_load_result_n7, 1);
    int32_t hxc_l_index = hxc_l_tmp_increment_load_result_n7;
    struct hxc_array_ref *hxc_l_tmp_load_result_n8 = hxc_l_result;
    struct hxc_caxecraft_gameplay_ItemDropState hxc_l_tmp_array_get_result_n10;
    if (hxc_array_ref_get_copy(hxc_l_tmp_load_result_n8, (size_t)hxc_l_index, &hxc_l_tmp_array_get_result_n10) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_array_element_owner_n8 = hxc_l_tmp_array_get_result_n10;
    hxc_l_present = hxc_l_tmp_array_element_owner_n8;
    if (hxc_record_aadcc2cb_retain(&hxc_l_present) != HXC_STATUS_OK)
    {
      abort();
    }
    bool hxc_l_tmp_record_field_load_result_n12 = hxc_l_present.hxc_gift;
    bool hxc_l_tmp_short_circuit_result_n9 = hxc_l_tmp_record_field_load_result_n12 == hxc_l_drop.hxc_gift;
    if (hxc_l_tmp_record_field_load_result_n12 == hxc_l_drop.hxc_gift)
    {
      bool hxc_l_tmp_string_equality_result_n10 = hxc_l_present.hxc_item.hxc_id.data == NULL || hxc_l_drop.hxc_item.hxc_id.data == NULL ? hxc_l_present.hxc_item.hxc_id.data == hxc_l_drop.hxc_item.hxc_id.data : hxc_l_present.hxc_item.hxc_id.byte_length == hxc_l_drop.hxc_item.hxc_id.byte_length && (hxc_l_present.hxc_item.hxc_id.byte_length == 0 || memcmp(hxc_l_present.hxc_item.hxc_id.data, hxc_l_drop.hxc_item.hxc_id.data, hxc_l_present.hxc_item.hxc_id.byte_length) == 0);
      hxc_l_tmp_short_circuit_result_n9 = hxc_l_tmp_string_equality_result_n10;
    }
    bool hxc_l_tmp_short_circuit_load_result_n19 = hxc_l_tmp_short_circuit_result_n9;
    bool hxc_l_tmp_short_circuit_result_n11 = hxc_l_tmp_short_circuit_load_result_n19;
    if (hxc_l_tmp_short_circuit_load_result_n19)
    {
      double hxc_l_tmp_call_result_n24 = hxc_caxecraft_gameplay_ItemDrop_distanceSquared(hxc_l_present, hxc_l_drop.hxc_x, hxc_l_drop.hxc_y, hxc_l_drop.hxc_z);
      hxc_l_tmp_short_circuit_result_n11 = hxc_l_tmp_call_result_n24 <= 0.0625;
    }
    if (hxc_l_tmp_short_circuit_result_n11)
    {
      struct hxc_array_ref *hxc_l_tmp_load_result_n26 = hxc_l_result;
      int32_t hxc_l_tmp_load_result_n27 = hxc_l_index;
      struct hxc_caxecraft_gameplay_ItemDefinition hxc_l_tmp_record_field_load_result_n28 = hxc_l_present.hxc_item;
      double hxc_l_tmp_record_field_load_result_n29 = hxc_l_present.hxc_x;
      double hxc_l_tmp_record_field_load_result_n30 = hxc_l_present.hxc_y;
      double hxc_l_tmp_record_field_load_result_n31 = hxc_l_present.hxc_z;
      int32_t hxc_l_tmp_record_field_load_result_n32 = hxc_l_present.hxc_amount;
      struct hxc_caxecraft_gameplay_ItemDropState hxc_l_tmp_call_result_n35 = hxc_caxecraft_gameplay_ItemDrop_make(hxc_l_tmp_record_field_load_result_n28, hxc_l_tmp_record_field_load_result_n29, hxc_l_tmp_record_field_load_result_n30, hxc_l_tmp_record_field_load_result_n31, hxc_i32_add_wrapping(hxc_l_tmp_record_field_load_result_n32, hxc_l_drop.hxc_amount), hxc_l_present.hxc_gift);
      hxc_l_tmp_array_set_element_owner_n12 = hxc_l_tmp_call_result_n35;
      if (hxc_array_ref_set_copy(hxc_l_tmp_load_result_n26, (size_t)hxc_l_tmp_load_result_n27, &hxc_l_tmp_array_set_element_owner_n12) != HXC_STATUS_OK)
      {
        abort();
      }
      (void)hxc_l_tmp_array_set_element_owner_n12;
      struct hxc_array_ref *hxc_l_tmp_load_result_n38 = hxc_l_result;
      hxc_record_aadcc2cb_destroy(&hxc_l_tmp_array_set_element_owner_n12);
      hxc_record_aadcc2cb_destroy(&hxc_l_present);
      hxc_array_7ef113d8_element_destroy(NULL, &hxc_l_tmp_array_element_owner_n8);
      return hxc_l_tmp_load_result_n38;
    }
    hxc_record_aadcc2cb_destroy(&hxc_l_present);
    hxc_array_7ef113d8_element_destroy(NULL, &hxc_l_tmp_array_element_owner_n8);
  }
  int32_t hxc_l_tmp_array_push_result_n40;
  if (hxc_array_ref_push_copy(hxc_l_result, &hxc_l_drop, &hxc_l_tmp_array_push_result_n40) != HXC_STATUS_OK)
  {
    abort();
  }
  (void)hxc_l_tmp_array_push_result_n40;
  return hxc_l_result;
}
