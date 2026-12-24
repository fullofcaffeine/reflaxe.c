#include "hxc/program.h"

struct hxc_caxecraft_gameplay_MiningResult hxc_caxecraft_gameplay_Mining_attempt(uint8_t *hxc_l_cells, size_t hxc_l_length, struct hxc_caxecraft_scenario_VoxelPoint hxc_l_coordinate, struct hxc_caxecraft_gameplay_InventoryState hxc_l_inventory, struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_drop)
{
  struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_field_inventory_owner_n6 = { 0 };
  struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_field_inventory_owner_n7 = { 0 };
  uint8_t *hxc_l_borrow = hxc_l_cells;
  size_t hxc_l_tmp_length_n4 = hxc_l_length;
  (void)hxc_l_borrow;
  (void)hxc_l_tmp_length_n4;
  bool hxc_l_tmp_short_circuit_result_n5 = !hxc_l_drop.hxc_has_value;
  if (!!hxc_l_drop.hxc_has_value)
  {
    enum hxc_caxecraft_domain_BlockKind hxc_l_tmp_call_result_n0 = hxc_caxecraft_domain_World_query(hxc_l_cells, hxc_l_length, hxc_l_coordinate);
    hxc_l_tmp_short_circuit_result_n5 = hxc_l_tmp_call_result_n0 == hxc_caxecraft_domain_BlockKind_Air;
  }
  if (hxc_l_tmp_short_circuit_result_n5)
  {
    hxc_l_tmp_record_field_inventory_owner_n6 = hxc_l_inventory;
    if (hxc_record_87f21908_retain(&hxc_l_tmp_record_field_inventory_owner_n6) != HXC_STATUS_OK)
    {
      abort();
    }
    return (struct hxc_caxecraft_gameplay_MiningResult){ .hxc_inventory = hxc_l_tmp_record_field_inventory_owner_n6, .hxc_outcome = 0 };
  }
  if (!hxc_l_drop.hxc_has_value)
  {
    abort();
  }
  int32_t hxc_l_tmp_call_result_n6 = hxc_caxecraft_gameplay_Inventory_acceptedAmount(hxc_l_inventory, hxc_l_drop.hxc_value, 1);
  if (hxc_l_tmp_call_result_n6 != 1)
  {
    hxc_l_tmp_record_field_inventory_owner_n7 = hxc_l_inventory;
    if (hxc_record_87f21908_retain(&hxc_l_tmp_record_field_inventory_owner_n7) != HXC_STATUS_OK)
    {
      abort();
    }
    return (struct hxc_caxecraft_gameplay_MiningResult){ .hxc_inventory = hxc_l_tmp_record_field_inventory_owner_n7, .hxc_outcome = 1 };
  }
  bool hxc_l_tmp_call_result_n9 = hxc_caxecraft_domain_World_remove(hxc_l_cells, hxc_l_length, hxc_l_coordinate);
  if (!!hxc_l_tmp_call_result_n9)
  {
    struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_call_result_n13 = hxc_caxecraft_gameplay_Inventory_collectItem(hxc_l_inventory, hxc_l_drop.hxc_value, 1);
    return (struct hxc_caxecraft_gameplay_MiningResult){ .hxc_inventory = hxc_l_tmp_call_result_n13, .hxc_outcome = 2 };
  }
  struct hxc_caxecraft_gameplay_InventoryState hxc_l_tmp_record_field_inventory_owner_n8 = hxc_l_inventory;
  if (hxc_record_87f21908_retain(&hxc_l_tmp_record_field_inventory_owner_n8) != HXC_STATUS_OK)
  {
    abort();
  }
  return (struct hxc_caxecraft_gameplay_MiningResult){ .hxc_inventory = hxc_l_tmp_record_field_inventory_owner_n8, .hxc_outcome = 0 };
}
