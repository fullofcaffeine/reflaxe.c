#include "hxc/program.h"

int32_t hxc_caxecraft_gameplay_Inventory_acceptedAmount(struct hxc_caxecraft_gameplay_InventoryState hxc_l_state, struct hxc_caxecraft_gameplay_ItemDefinition hxc_l_item, int32_t hxc_l_offered)
{
  if (hxc_l_offered <= 0)
  {
    return 0;
  }
  int32_t hxc_l_tmp_call_result_n1 = hxc_caxecraft_gameplay_Inventory_slotOf(hxc_l_state, hxc_l_item.hxc_id);
  int32_t hxc_l_slot = hxc_l_tmp_call_result_n1;
  int32_t hxc_l_tmp_load_result_n2 = hxc_l_slot;
  bool hxc_l_tmp_short_circuit_result_n4 = hxc_l_tmp_load_result_n2 < 0;
  if (hxc_l_tmp_load_result_n2 < 0)
  {
    int32_t hxc_l_tmp_call_result_n3 = hxc_caxecraft_gameplay_Inventory_freeSlot(hxc_l_state);
    hxc_l_tmp_short_circuit_result_n4 = hxc_l_tmp_call_result_n3 < 0;
  }
  if (hxc_l_tmp_short_circuit_result_n4)
  {
    return 0;
  }
  int32_t hxc_l_tmp_call_result_n7 = hxc_caxecraft_gameplay_Inventory_countAt(hxc_l_state, hxc_l_slot);
  int32_t hxc_l_space = hxc_i32_subtract_wrapping(hxc_l_item.hxc_maximumStack, hxc_l_tmp_call_result_n7);
  if (hxc_l_space <= 0)
  {
    return 0;
  }
  if (!(hxc_l_offered < hxc_l_space))
  {
    return hxc_l_space;
  }
  return hxc_l_offered;
}

int32_t hxc_caxecraft_gameplay_Inventory_boundedQuantity(struct hxc_caxecraft_gameplay_ItemDefinition hxc_l_item, int32_t hxc_l_quantity)
{
  if (hxc_l_quantity < 0)
  {
    return 0;
  }
  if (!(hxc_l_quantity > hxc_l_item.hxc_maximumStack))
  {
    return hxc_l_quantity;
  }
  return hxc_l_item.hxc_maximumStack;
}

struct hxc_caxecraft_gameplay_InventoryState hxc_caxecraft_gameplay_Inventory_collectItem(struct hxc_caxecraft_gameplay_InventoryState hxc_l_state, struct hxc_caxecraft_gameplay_ItemDefinition hxc_l_item, int32_t hxc_l_amount)
{
  struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_returned_record_owner_n4 = { 0 };
  struct hxc_optional_caxecraft_gameplay_InventoryState hxc_l_replacement = { 0 };
  struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_returned_record_owner_n7 = { 0 };
  int32_t hxc_l_tmp_call_result_n0 = hxc_caxecraft_gameplay_Inventory_acceptedAmount(hxc_l_state, hxc_l_item, hxc_l_amount);
  int32_t hxc_l_accepted = hxc_l_tmp_call_result_n0;
  if (hxc_l_accepted <= 0)
  {
    hxc_l_tmp_returned_record_owner_n4 = hxc_l_state;
    if (hxc_record_87f21908_retain(&hxc_l_tmp_returned_record_owner_n4) != HXC_STATUS_OK)
    {
      abort();
    }
    return hxc_l_tmp_returned_record_owner_n4;
  }
  int32_t hxc_l_tmp_call_result_n4 = hxc_caxecraft_gameplay_Inventory_countItem(hxc_l_state, hxc_l_item.hxc_id);
  struct hxc_optional_caxecraft_gameplay_InventoryState hxc_l_tmp_call_result_n6 = hxc_caxecraft_gameplay_Inventory_withQuantity(hxc_l_state, hxc_l_item, hxc_i32_add_wrapping(hxc_l_tmp_call_result_n4, hxc_l_accepted));
  hxc_l_replacement = hxc_l_tmp_call_result_n6;
  if (!!hxc_l_replacement.hxc_has_value)
  {
    struct hxc_optional_caxecraft_gameplay_InventoryState hxc_l_tmp_load_result_n9 = hxc_l_replacement;
    if (!hxc_l_tmp_load_result_n9.hxc_has_value)
    {
      abort();
    }
    hxc_l_tmp_returned_record_owner_n7 = hxc_l_tmp_load_result_n9.hxc_value;
    if (hxc_record_87f21908_retain(&hxc_l_tmp_returned_record_owner_n7) != HXC_STATUS_OK)
    {
      abort();
    }
    struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_returned_record_owned_load_result_n11 = hxc_l_tmp_returned_record_owner_n7;
    hxc_optional_3d0d166e_destroy(&hxc_l_replacement);
    return hxc_l_tmp_returned_record_owned_load_result_n11;
  }
  struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_returned_record_owner_n6 = hxc_l_state;
  if (hxc_record_87f21908_retain(&hxc_l_tmp_returned_record_owner_n6) != HXC_STATUS_OK)
  {
    abort();
  }
  struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_returned_record_owned_load_result_n8 = hxc_l_tmp_returned_record_owner_n6;
  hxc_optional_3d0d166e_destroy(&hxc_l_replacement);
  return hxc_l_tmp_returned_record_owned_load_result_n8;
}

struct hxc_caxecraft_gameplay_InventoryState hxc_caxecraft_gameplay_Inventory_consumeSelected(struct hxc_caxecraft_gameplay_InventoryState hxc_l_state)
{
  struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_returned_record_owner_n4 = { 0 };
  struct hxc_optional_caxecraft_gameplay_InventoryState hxc_l_replacement = { 0 };
  struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_returned_record_owner_n7 = { 0 };
  struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_tmp_call_result_n0 = hxc_caxecraft_gameplay_Inventory_selectedItem(hxc_l_state);
  struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_item = hxc_l_tmp_call_result_n0;
  int32_t hxc_l_tmp_call_result_n2 = hxc_caxecraft_gameplay_Inventory_countAt(hxc_l_state, hxc_l_state.hxc_selected);
  int32_t hxc_l_count = hxc_l_tmp_call_result_n2;
  struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_tmp_load_result_n3 = hxc_l_item;
  bool hxc_l_tmp_short_circuit_result_n3 = !hxc_l_tmp_load_result_n3.hxc_has_value;
  if (!!hxc_l_tmp_load_result_n3.hxc_has_value)
  {
    hxc_l_tmp_short_circuit_result_n3 = hxc_l_count <= 0;
  }
  if (hxc_l_tmp_short_circuit_result_n3)
  {
    hxc_l_tmp_returned_record_owner_n4 = hxc_l_state;
    if (hxc_record_87f21908_retain(&hxc_l_tmp_returned_record_owner_n4) != HXC_STATUS_OK)
    {
      abort();
    }
    struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_returned_record_owned_load_result_n6 = hxc_l_tmp_returned_record_owner_n4;
    hxc_optional_455d283d_destroy(&hxc_l_item);
    return hxc_l_tmp_returned_record_owned_load_result_n6;
  }
  struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_tmp_load_result_n7 = hxc_l_item;
  if (!hxc_l_tmp_load_result_n7.hxc_has_value)
  {
    abort();
  }
  struct hxc_optional_caxecraft_gameplay_InventoryState hxc_l_tmp_call_result_n10 = hxc_caxecraft_gameplay_Inventory_withQuantity(hxc_l_state, hxc_l_tmp_load_result_n7.hxc_value, hxc_i32_subtract_wrapping(hxc_l_count, 1));
  hxc_l_replacement = hxc_l_tmp_call_result_n10;
  if (!!hxc_l_replacement.hxc_has_value)
  {
    struct hxc_optional_caxecraft_gameplay_InventoryState hxc_l_tmp_load_result_n13 = hxc_l_replacement;
    if (!hxc_l_tmp_load_result_n13.hxc_has_value)
    {
      abort();
    }
    hxc_l_tmp_returned_record_owner_n7 = hxc_l_tmp_load_result_n13.hxc_value;
    if (hxc_record_87f21908_retain(&hxc_l_tmp_returned_record_owner_n7) != HXC_STATUS_OK)
    {
      abort();
    }
    struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_returned_record_owned_load_result_n15 = hxc_l_tmp_returned_record_owner_n7;
    hxc_optional_3d0d166e_destroy(&hxc_l_replacement);
    hxc_optional_455d283d_destroy(&hxc_l_item);
    return hxc_l_tmp_returned_record_owned_load_result_n15;
  }
  struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_returned_record_owner_n6 = hxc_l_state;
  if (hxc_record_87f21908_retain(&hxc_l_tmp_returned_record_owner_n6) != HXC_STATUS_OK)
  {
    abort();
  }
  struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_returned_record_owned_load_result_n12 = hxc_l_tmp_returned_record_owner_n6;
  hxc_optional_3d0d166e_destroy(&hxc_l_replacement);
  hxc_optional_455d283d_destroy(&hxc_l_item);
  return hxc_l_tmp_returned_record_owned_load_result_n12;
}

int32_t hxc_caxecraft_gameplay_Inventory_countAt(struct hxc_caxecraft_gameplay_InventoryState hxc_l_state, int32_t hxc_l_slot)
{
  struct hxc_caxecraft_gameplay_InventoryStack hxc_l_tmp_array_element_owner_n3 = { 0 };
  bool hxc_l_tmp_short_circuit_result_n2 = hxc_l_slot < 0;
  if (!(hxc_l_slot < 0))
  {
    int32_t hxc_l_tmp_array_length_result_n1;
    if (hxc_array_ref_length(hxc_l_state.hxc_stacks, &hxc_l_tmp_array_length_result_n1) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_short_circuit_result_n2 = hxc_l_slot >= hxc_l_tmp_array_length_result_n1;
  }
  if (!hxc_l_tmp_short_circuit_result_n2)
  {
    struct hxc_caxecraft_gameplay_InventoryStack hxc_l_tmp_array_get_result_n4;
    if (hxc_array_ref_get_copy(hxc_l_state.hxc_stacks, (size_t)hxc_l_slot, &hxc_l_tmp_array_get_result_n4) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_array_element_owner_n3 = hxc_l_tmp_array_get_result_n4;
    struct hxc_caxecraft_gameplay_InventoryStack hxc_l_tmp_array_element_borrow_result_n5 = hxc_l_tmp_array_element_owner_n3;
    hxc_array_ba93e36d_element_destroy(NULL, &hxc_l_tmp_array_element_owner_n3);
    return hxc_l_tmp_array_element_borrow_result_n5.hxc_quantity;
  }
  return 0;
}

int32_t hxc_caxecraft_gameplay_Inventory_countItem(struct hxc_caxecraft_gameplay_InventoryState hxc_l_state, hxc_string hxc_l_id)
{
  int32_t hxc_l_tmp_call_result_n0 = hxc_caxecraft_gameplay_Inventory_slotOf(hxc_l_state, hxc_l_id);
  int32_t hxc_l_tmp_call_result_n1 = hxc_caxecraft_gameplay_Inventory_countAt(hxc_l_state, hxc_l_tmp_call_result_n0);
  return hxc_l_tmp_call_result_n1;
}

struct hxc_caxecraft_gameplay_InventoryState hxc_caxecraft_gameplay_Inventory_cycle(struct hxc_caxecraft_gameplay_InventoryState hxc_l_state, int32_t hxc_l_delta)
{
  struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_returned_record_owner_n2 = { 0 };
  if (hxc_l_delta == 0)
  {
    hxc_l_tmp_returned_record_owner_n2 = hxc_l_state;
    if (hxc_record_87f21908_retain(&hxc_l_tmp_returned_record_owner_n2) != HXC_STATUS_OK)
    {
      abort();
    }
    return hxc_l_tmp_returned_record_owner_n2;
  }
  int32_t hxc_l_next = hxc_i32_add_wrapping(hxc_l_state.hxc_selected, hxc_l_delta);
  while (1)
  {
    if (!(hxc_l_next < 0))
    {
      break;
    }
    hxc_l_next = hxc_i32_add_wrapping(hxc_l_next, 9);
  }
  while (1)
  {
    if (!(hxc_l_next >= 9))
    {
      break;
    }
    hxc_l_next = hxc_i32_subtract_wrapping(hxc_l_next, 9);
  }
  struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_call_result_n7 = hxc_caxecraft_gameplay_Inventory_select(hxc_l_state, hxc_l_next);
  return hxc_l_tmp_call_result_n7;
}

struct hxc_caxecraft_gameplay_InventoryState hxc_caxecraft_gameplay_Inventory_empty(void)
{
  struct hxc_array_ref *hxc_l_tmp_array_create_result_n0 = NULL;
  if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(struct hxc_caxecraft_gameplay_InventoryStack), _Alignof(struct hxc_caxecraft_gameplay_InventoryStack), NULL, hxc_array_ba93e36d_element_copy, hxc_array_ba93e36d_element_assign, hxc_array_ba93e36d_element_destroy }, &hxc_l_tmp_array_create_result_n0) != HXC_STATUS_OK)
  {
    abort();
  }
  return (struct hxc_caxecraft_gameplay_InventoryState){ .hxc_selected = 0, .hxc_stacks = hxc_l_tmp_array_create_result_n0 };
}

int32_t hxc_caxecraft_gameplay_Inventory_freeSlot(struct hxc_caxecraft_gameplay_InventoryState hxc_l_state)
{
  struct hxc_caxecraft_gameplay_InventoryStack hxc_l_tmp_array_element_owner_n4 = { 0 };
  int32_t hxc_l_tmp_array_length_result_n1;
  if (hxc_array_ref_length(hxc_l_state.hxc_stacks, &hxc_l_tmp_array_length_result_n1) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_l_tmp_array_length_result_n1 < 9)
  {
    int32_t hxc_l_tmp_array_length_result_n3;
    if (hxc_array_ref_length(hxc_l_state.hxc_stacks, &hxc_l_tmp_array_length_result_n3) != HXC_STATUS_OK)
    {
      abort();
    }
    return hxc_l_tmp_array_length_result_n3;
  }
  int32_t hxc_l_g = 0;
  int32_t hxc_l_tmp_array_length_result_n5;
  if (hxc_array_ref_length(hxc_l_state.hxc_stacks, &hxc_l_tmp_array_length_result_n5) != HXC_STATUS_OK)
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
    int32_t hxc_l_slot = hxc_l_tmp_increment_load_result_n8;
    struct hxc_caxecraft_gameplay_InventoryStack hxc_l_tmp_array_get_result_n11;
    if (hxc_array_ref_get_copy(hxc_l_state.hxc_stacks, (size_t)hxc_l_slot, &hxc_l_tmp_array_get_result_n11) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_array_element_owner_n4 = hxc_l_tmp_array_get_result_n11;
    struct hxc_caxecraft_gameplay_InventoryStack hxc_l_tmp_array_element_borrow_result_n12 = hxc_l_tmp_array_element_owner_n4;
    hxc_array_ba93e36d_element_destroy(NULL, &hxc_l_tmp_array_element_owner_n4);
    if (hxc_l_tmp_array_element_borrow_result_n12.hxc_quantity == 0)
    {
      return hxc_l_slot;
    }
  }
  return -1;
}

struct hxc_caxecraft_gameplay_InventoryState hxc_caxecraft_gameplay_Inventory_fromStacks(int32_t hxc_l_selected, struct hxc_array_ref *hxc_l_source)
{
  struct hxc_caxecraft_gameplay_InventoryStack hxc_l_stack = { 0 };
  struct hxc_caxecraft_gameplay_InventoryStack hxc_l_tmp_array_element_owner_n5 = { 0 };
  struct hxc_caxecraft_gameplay_InventoryStack hxc_l_tmp_array_push_element_owner_n7 = { 0 };
  struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_static_call_argument_0_owner_n9 = { 0 };
  struct hxc_array_ref *hxc_l_tmp_array_create_result_n0 = NULL;
  if (hxc_array_ref_create(hxc_default_allocator(), (hxc_array_element_ops){ sizeof(struct hxc_caxecraft_gameplay_InventoryStack), _Alignof(struct hxc_caxecraft_gameplay_InventoryStack), NULL, hxc_array_ba93e36d_element_copy, hxc_array_ba93e36d_element_assign, hxc_array_ba93e36d_element_destroy }, &hxc_l_tmp_array_create_result_n0) != HXC_STATUS_OK)
  {
    abort();
  }
  struct hxc_array_ref *hxc_l_stacks = hxc_l_tmp_array_create_result_n0;
  int32_t hxc_l_g = 0;
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n1 = hxc_l_g;
    int32_t hxc_l_tmp_array_length_result_n2;
    if (hxc_array_ref_length(hxc_l_source, &hxc_l_tmp_array_length_result_n2) != HXC_STATUS_OK)
    {
      abort();
    }
    if (!(hxc_l_tmp_load_result_n1 < hxc_l_tmp_array_length_result_n2))
    {
      break;
    }
    struct hxc_caxecraft_gameplay_InventoryStack hxc_l_tmp_array_get_result_n4;
    if (hxc_array_ref_get_copy(hxc_l_source, (size_t)hxc_l_g, &hxc_l_tmp_array_get_result_n4) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_array_element_owner_n5 = hxc_l_tmp_array_get_result_n4;
    hxc_l_stack = hxc_l_tmp_array_element_owner_n5;
    if (hxc_record_1e3b3b31_retain(&hxc_l_stack) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_g = hxc_i32_add_wrapping(hxc_l_g, 1);
    int32_t hxc_l_tmp_array_length_result_n8;
    if (hxc_array_ref_length(hxc_l_stacks, &hxc_l_tmp_array_length_result_n8) != HXC_STATUS_OK)
    {
      abort();
    }
    if (hxc_l_tmp_array_length_result_n8 < 9)
    {
      struct hxc_array_ref *hxc_l_tmp_load_result_n9 = hxc_l_stacks;
      struct hxc_caxecraft_gameplay_ItemDefinition hxc_l_tmp_record_field_item_owner_n6 = hxc_l_stack.hxc_item;
      if (hxc_record_3670a052_retain(&hxc_l_tmp_record_field_item_owner_n6) != HXC_STATUS_OK)
      {
        abort();
      }
      struct hxc_caxecraft_gameplay_ItemDefinition hxc_l_tmp_record_field_item_owned_load_result_n11 = hxc_l_tmp_record_field_item_owner_n6;
      struct hxc_caxecraft_gameplay_ItemDefinition hxc_l_tmp_record_field_load_result_n12 = hxc_l_stack.hxc_item;
      int32_t hxc_l_tmp_call_result_n14 = hxc_caxecraft_gameplay_Inventory_boundedQuantity(hxc_l_tmp_record_field_load_result_n12, hxc_l_stack.hxc_quantity);
      hxc_l_tmp_array_push_element_owner_n7 = (struct hxc_caxecraft_gameplay_InventoryStack){ .hxc_item = hxc_l_tmp_record_field_item_owned_load_result_n11, .hxc_quantity = hxc_l_tmp_call_result_n14 };
      int32_t hxc_l_tmp_array_push_result_n17;
      if (hxc_array_ref_push_copy(hxc_l_tmp_load_result_n9, &hxc_l_tmp_array_push_element_owner_n7, &hxc_l_tmp_array_push_result_n17) != HXC_STATUS_OK)
      {
        abort();
      }
      (void)hxc_l_tmp_array_push_result_n17;
      hxc_record_1e3b3b31_destroy(&hxc_l_tmp_array_push_element_owner_n7);
    }
    hxc_record_1e3b3b31_destroy(&hxc_l_stack);
    hxc_array_ba93e36d_element_destroy(NULL, &hxc_l_tmp_array_element_owner_n5);
  }
  struct hxc_array_ref *hxc_l_tmp_record_field_stacks_owner_n8 = hxc_l_stacks;
  if (hxc_array_ref_retain(hxc_l_tmp_record_field_stacks_owner_n8) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_tmp_static_call_argument_0_owner_n9 = (struct hxc_caxecraft_gameplay_InventoryState){ .hxc_selected = 0, .hxc_stacks = hxc_l_tmp_record_field_stacks_owner_n8 };
  struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_call_result_n22 = hxc_caxecraft_gameplay_Inventory_select(hxc_l_tmp_static_call_argument_0_owner_n9, hxc_l_selected);
  hxc_record_87f21908_destroy(&hxc_l_tmp_static_call_argument_0_owner_n9);
  if (hxc_array_ref_release(hxc_l_stacks) != HXC_STATUS_OK)
  {
    abort();
  }
  return hxc_l_tmp_call_result_n22;
}

struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_caxecraft_gameplay_Inventory_itemAt(struct hxc_caxecraft_gameplay_InventoryState hxc_l_state, int32_t hxc_l_slot)
{
  struct hxc_caxecraft_gameplay_InventoryStack hxc_l_tmp_array_element_owner_n3 = { 0 };
  struct hxc_caxecraft_gameplay_ItemDefinition hxc_l_tmp_optional_payload_owner_n4 = { 0 };
  bool hxc_l_tmp_short_circuit_result_n2 = hxc_l_slot < 0;
  if (!(hxc_l_slot < 0))
  {
    int32_t hxc_l_tmp_array_length_result_n1;
    if (hxc_array_ref_length(hxc_l_state.hxc_stacks, &hxc_l_tmp_array_length_result_n1) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_short_circuit_result_n2 = hxc_l_slot >= hxc_l_tmp_array_length_result_n1;
  }
  if (!hxc_l_tmp_short_circuit_result_n2)
  {
    struct hxc_caxecraft_gameplay_InventoryStack hxc_l_tmp_array_get_result_n4;
    if (hxc_array_ref_get_copy(hxc_l_state.hxc_stacks, (size_t)hxc_l_slot, &hxc_l_tmp_array_get_result_n4) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_array_element_owner_n3 = hxc_l_tmp_array_get_result_n4;
    hxc_l_tmp_optional_payload_owner_n4 = hxc_l_tmp_array_element_owner_n3.hxc_item;
    if (hxc_record_3670a052_retain(&hxc_l_tmp_optional_payload_owner_n4) != HXC_STATUS_OK)
    {
      abort();
    }
    struct hxc_caxecraft_gameplay_ItemDefinition hxc_l_tmp_optional_payload_owned_load_result_n7 = hxc_l_tmp_optional_payload_owner_n4;
    hxc_array_ba93e36d_element_destroy(NULL, &hxc_l_tmp_array_element_owner_n3);
    return (struct hxc_optional_caxecraft_gameplay_ItemDefinition){ .hxc_has_value = true, .hxc_value = hxc_l_tmp_optional_payload_owned_load_result_n7 };
  }
  return (struct hxc_optional_caxecraft_gameplay_ItemDefinition){ .hxc_has_value = false };
}

struct hxc_caxecraft_gameplay_InventoryState hxc_caxecraft_gameplay_Inventory_replaceSlot(struct hxc_caxecraft_gameplay_InventoryState hxc_l_state, int32_t hxc_l_slot, struct hxc_caxecraft_gameplay_InventoryStack hxc_l_stack)
{
  struct hxc_array_ref *hxc_l_tmp_array_copy_result_n1 = NULL;
  if (hxc_array_ref_copy(hxc_l_state.hxc_stacks, &hxc_l_tmp_array_copy_result_n1) != HXC_STATUS_OK)
  {
    abort();
  }
  struct hxc_array_ref *hxc_l_stacks = hxc_l_tmp_array_copy_result_n1;
  int32_t hxc_l_tmp_array_length_result_n3;
  if (hxc_array_ref_length(hxc_l_stacks, &hxc_l_tmp_array_length_result_n3) != HXC_STATUS_OK)
  {
    abort();
  }
  if (hxc_l_slot == hxc_l_tmp_array_length_result_n3)
  {
    int32_t hxc_l_tmp_array_push_result_n5;
    if (hxc_array_ref_push_copy(hxc_l_stacks, &hxc_l_stack, &hxc_l_tmp_array_push_result_n5) != HXC_STATUS_OK)
    {
      abort();
    }
    (void)hxc_l_tmp_array_push_result_n5;
  }
  else
  {
    if (hxc_array_ref_set_copy(hxc_l_stacks, (size_t)hxc_l_slot, &hxc_l_stack) != HXC_STATUS_OK)
    {
      abort();
    }
    (void)hxc_l_stack;
  }
  struct hxc_array_ref *hxc_l_tmp_record_field_stacks_owner_n4 = hxc_l_stacks;
  if (hxc_array_ref_retain(hxc_l_tmp_record_field_stacks_owner_n4) != HXC_STATUS_OK)
  {
    abort();
  }
  struct hxc_array_ref *hxc_l_tmp_record_field_stacks_owned_load_result_n10 = hxc_l_tmp_record_field_stacks_owner_n4;
  if (hxc_array_ref_release(hxc_l_stacks) != HXC_STATUS_OK)
  {
    abort();
  }
  return (struct hxc_caxecraft_gameplay_InventoryState){ .hxc_selected = hxc_l_state.hxc_selected, .hxc_stacks = hxc_l_tmp_record_field_stacks_owned_load_result_n10 };
}

struct hxc_caxecraft_gameplay_InventoryState hxc_caxecraft_gameplay_Inventory_select(struct hxc_caxecraft_gameplay_InventoryState hxc_l_state, int32_t hxc_l_slot)
{
  struct hxc_array_ref *hxc_l_tmp_record_field_stacks_owner_n5 = { 0 };
  bool hxc_l_tmp_short_circuit_result_n2 = hxc_l_slot < 0;
  if (!(hxc_l_slot < 0))
  {
    hxc_l_tmp_short_circuit_result_n2 = hxc_l_slot >= 9;
  }
  bool hxc_l_tmp_short_circuit_load_result_n0 = hxc_l_tmp_short_circuit_result_n2;
  bool hxc_l_tmp_short_circuit_result_n3 = hxc_l_tmp_short_circuit_load_result_n0;
  if (!hxc_l_tmp_short_circuit_load_result_n0)
  {
    hxc_l_tmp_short_circuit_result_n3 = hxc_l_slot == hxc_l_state.hxc_selected;
  }
  if (!hxc_l_tmp_short_circuit_result_n3)
  {
    hxc_l_tmp_record_field_stacks_owner_n5 = hxc_l_state.hxc_stacks;
    if (hxc_array_ref_retain(hxc_l_tmp_record_field_stacks_owner_n5) != HXC_STATUS_OK)
    {
      abort();
    }
    return (struct hxc_caxecraft_gameplay_InventoryState){ .hxc_selected = hxc_l_slot, .hxc_stacks = hxc_l_tmp_record_field_stacks_owner_n5 };
  }
  struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_returned_record_owner_n4 = hxc_l_state;
  if (hxc_record_87f21908_retain(&hxc_l_tmp_returned_record_owner_n4) != HXC_STATUS_OK)
  {
    abort();
  }
  return hxc_l_tmp_returned_record_owner_n4;
}

enum hxc_caxecraft_domain_BlockKind hxc_caxecraft_gameplay_Inventory_selectedBlock(struct hxc_caxecraft_gameplay_InventoryState hxc_l_state)
{
  struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_tmp_call_result_n0 = hxc_caxecraft_gameplay_Inventory_selectedItem(hxc_l_state);
  struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_item = hxc_l_tmp_call_result_n0;
  if (!!hxc_l_item.hxc_has_value)
  {
    struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_tmp_load_result_n3 = hxc_l_item;
    if (!hxc_l_tmp_load_result_n3.hxc_has_value)
    {
      abort();
    }
    hxc_optional_455d283d_destroy(&hxc_l_item);
    return hxc_l_tmp_load_result_n3.hxc_value.hxc_placedBlock;
  }
  hxc_optional_455d283d_destroy(&hxc_l_item);
  return hxc_caxecraft_domain_BlockKind_Air;
}

struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_caxecraft_gameplay_Inventory_selectedItem(struct hxc_caxecraft_gameplay_InventoryState hxc_l_state)
{
  struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_tmp_call_result_n1 = hxc_caxecraft_gameplay_Inventory_itemAt(hxc_l_state, hxc_l_state.hxc_selected);
  return hxc_l_tmp_call_result_n1;
}

enum hxc_caxecraft_gameplay_ItemUse hxc_caxecraft_gameplay_Inventory_selectedUse(struct hxc_caxecraft_gameplay_InventoryState hxc_l_state)
{
  struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_tmp_call_result_n0 = hxc_caxecraft_gameplay_Inventory_selectedItem(hxc_l_state);
  struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_item = hxc_l_tmp_call_result_n0;
  if (!!hxc_l_item.hxc_has_value)
  {
    struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_tmp_load_result_n3 = hxc_l_item;
    if (!hxc_l_tmp_load_result_n3.hxc_has_value)
    {
      abort();
    }
    hxc_optional_455d283d_destroy(&hxc_l_item);
    return hxc_l_tmp_load_result_n3.hxc_value.hxc_use;
  }
  hxc_optional_455d283d_destroy(&hxc_l_item);
  return hxc_caxecraft_gameplay_ItemUse_NoItemUse;
}

int32_t hxc_caxecraft_gameplay_Inventory_slotOf(struct hxc_caxecraft_gameplay_InventoryState hxc_l_state, hxc_string hxc_l_id)
{
  struct hxc_caxecraft_gameplay_InventoryStack hxc_l_tmp_array_element_owner_n5 = { 0 };
  int32_t hxc_l_g = 0;
  int32_t hxc_l_tmp_array_length_result_n1;
  if (hxc_array_ref_length(hxc_l_state.hxc_stacks, &hxc_l_tmp_array_length_result_n1) != HXC_STATUS_OK)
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
    int32_t hxc_l_slot = hxc_l_tmp_increment_load_result_n4;
    struct hxc_caxecraft_gameplay_InventoryStack hxc_l_tmp_array_get_result_n7;
    if (hxc_array_ref_get_copy(hxc_l_state.hxc_stacks, (size_t)hxc_l_slot, &hxc_l_tmp_array_get_result_n7) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_tmp_array_element_owner_n5 = hxc_l_tmp_array_get_result_n7;
    bool hxc_l_tmp_string_equality_result_n6 = hxc_l_tmp_array_element_owner_n5.hxc_item.hxc_id.data == NULL || hxc_l_id.data == NULL ? hxc_l_tmp_array_element_owner_n5.hxc_item.hxc_id.data == hxc_l_id.data : hxc_l_tmp_array_element_owner_n5.hxc_item.hxc_id.byte_length == hxc_l_id.byte_length && (hxc_l_tmp_array_element_owner_n5.hxc_item.hxc_id.byte_length == 0 || memcmp(hxc_l_tmp_array_element_owner_n5.hxc_item.hxc_id.data, hxc_l_id.data, hxc_l_tmp_array_element_owner_n5.hxc_item.hxc_id.byte_length) == 0);
    bool hxc_l_tmp_string_equality_result_result_n12 = hxc_l_tmp_string_equality_result_n6;
    hxc_array_ba93e36d_element_destroy(NULL, &hxc_l_tmp_array_element_owner_n5);
    if (hxc_l_tmp_string_equality_result_result_n12)
    {
      return hxc_l_slot;
    }
  }
  return -1;
}

struct hxc_optional_caxecraft_gameplay_InventoryState hxc_caxecraft_gameplay_Inventory_withQuantity(struct hxc_caxecraft_gameplay_InventoryState hxc_l_state, struct hxc_caxecraft_gameplay_ItemDefinition hxc_l_item, int32_t hxc_l_quantity)
{
  struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_optional_payload_owner_n5 = { 0 };
  struct hxc_caxecraft_gameplay_InventoryStack hxc_l_tmp_static_call_argument_2_owner_n7 = { 0 };
  bool hxc_l_tmp_short_circuit_result_n3 = hxc_l_quantity < 0;
  if (!(hxc_l_quantity < 0))
  {
    hxc_l_tmp_short_circuit_result_n3 = hxc_l_quantity > hxc_l_item.hxc_maximumStack;
  }
  if (hxc_l_tmp_short_circuit_result_n3)
  {
    return (struct hxc_optional_caxecraft_gameplay_InventoryState){ .hxc_has_value = false };
  }
  int32_t hxc_l_tmp_call_result_n3 = hxc_caxecraft_gameplay_Inventory_slotOf(hxc_l_state, hxc_l_item.hxc_id);
  int32_t hxc_l_slot = hxc_l_tmp_call_result_n3;
  if (hxc_l_slot < 0)
  {
    if (hxc_l_quantity == 0)
    {
      hxc_l_tmp_optional_payload_owner_n5 = hxc_l_state;
      if (hxc_record_87f21908_retain(&hxc_l_tmp_optional_payload_owner_n5) != HXC_STATUS_OK)
      {
        abort();
      }
      return (struct hxc_optional_caxecraft_gameplay_InventoryState){ .hxc_has_value = true, .hxc_value = hxc_l_tmp_optional_payload_owner_n5 };
    }
    else
    {
      int32_t hxc_l_tmp_call_result_n7 = hxc_caxecraft_gameplay_Inventory_freeSlot(hxc_l_state);
      hxc_l_slot = hxc_l_tmp_call_result_n7;
      if (hxc_l_slot < 0)
      {
        return (struct hxc_optional_caxecraft_gameplay_InventoryState){ .hxc_has_value = false };
      }
    }
  }
  int32_t hxc_l_tmp_load_result_n9 = hxc_l_slot;
  struct hxc_caxecraft_gameplay_ItemDefinition hxc_l_tmp_record_field_item_owner_n6 = hxc_l_item;
  if (hxc_record_3670a052_retain(&hxc_l_tmp_record_field_item_owner_n6) != HXC_STATUS_OK)
  {
    abort();
  }
  hxc_l_tmp_static_call_argument_2_owner_n7 = (struct hxc_caxecraft_gameplay_InventoryStack){ .hxc_item = hxc_l_tmp_record_field_item_owner_n6, .hxc_quantity = hxc_l_quantity };
  struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_call_result_n13 = hxc_caxecraft_gameplay_Inventory_replaceSlot(hxc_l_state, hxc_l_tmp_load_result_n9, hxc_l_tmp_static_call_argument_2_owner_n7);
  hxc_record_1e3b3b31_destroy(&hxc_l_tmp_static_call_argument_2_owner_n7);
  return (struct hxc_optional_caxecraft_gameplay_InventoryState){ .hxc_has_value = true, .hxc_value = hxc_l_tmp_call_result_n13 };
}
