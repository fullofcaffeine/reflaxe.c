#include "hxc/program.h"

bool hxc_caxecraft_gameplay_BerryDrop_anyInRange(struct hxc_array_ref *hxc_l_drops, double hxc_l_playerX, double hxc_l_playerY, double hxc_l_playerZ)
{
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
    struct hxc_caxecraft_gameplay_BerryDropState hxc_l_tmp_array_get_result_n3;
    if (hxc_array_ref_get_copy(hxc_l_drops, (size_t)hxc_l_g, &hxc_l_tmp_array_get_result_n3) != HXC_STATUS_OK)
    {
      abort();
    }
    struct hxc_caxecraft_gameplay_BerryDropState hxc_l_drop = hxc_l_tmp_array_get_result_n3;
    hxc_l_g = hxc_i32_add_wrapping(hxc_l_g, 1);
    bool hxc_l_tmp_call_result_n6 = hxc_caxecraft_gameplay_BerryDrop_isInRange(hxc_l_drop, hxc_l_playerX, hxc_l_playerY, hxc_l_playerZ);
    if (hxc_l_tmp_call_result_n6)
    {
      return true;
    }
  }
  return false;
}

struct hxc_caxecraft_gameplay_BerryDropState hxc_caxecraft_gameplay_BerryDrop_collectAmount(struct hxc_caxecraft_gameplay_BerryDropState hxc_l_state, int32_t hxc_l_amount)
{
  bool hxc_l_tmp_short_circuit_result_n2 = !hxc_l_state.hxc_active;
  if (!!hxc_l_state.hxc_active)
  {
    hxc_l_tmp_short_circuit_result_n2 = hxc_l_amount <= 0;
  }
  if (hxc_l_tmp_short_circuit_result_n2)
  {
    return hxc_l_state;
  }
  int32_t hxc_l_remaining = hxc_i32_subtract_wrapping(hxc_l_state.hxc_amount, hxc_l_amount);
  if (!(hxc_l_remaining <= 0))
  {
    return (struct hxc_caxecraft_gameplay_BerryDropState){ .hxc_active = true, .hxc_amount = hxc_l_remaining, .hxc_x = hxc_l_state.hxc_x, .hxc_y = hxc_l_state.hxc_y, .hxc_z = hxc_l_state.hxc_z };
  }
  return (struct hxc_caxecraft_gameplay_BerryDropState){ .hxc_active = false, .hxc_amount = 0, .hxc_x = hxc_l_state.hxc_x, .hxc_y = hxc_l_state.hxc_y, .hxc_z = hxc_l_state.hxc_z };
}

struct hxc_caxecraft_gameplay_BerryDropState hxc_caxecraft_gameplay_BerryDrop_fromDefeatedCharacter(struct hxc_caxecraft_domain_Character hxc_l_character, int32_t hxc_l_amount)
{
  bool hxc_l_tmp_short_circuit_result_n2 = hxc_l_character.hxc_id <= 0;
  if (!(hxc_l_character.hxc_id <= 0))
  {
    hxc_l_tmp_short_circuit_result_n2 = hxc_l_character.hxc_vitals.hxc_health > 0;
  }
  bool hxc_l_tmp_short_circuit_load_result_n3 = hxc_l_tmp_short_circuit_result_n2;
  bool hxc_l_tmp_short_circuit_result_n3 = hxc_l_tmp_short_circuit_load_result_n3;
  if (!hxc_l_tmp_short_circuit_load_result_n3)
  {
    hxc_l_tmp_short_circuit_result_n3 = hxc_l_amount <= 0;
  }
  if (!hxc_l_tmp_short_circuit_result_n3)
  {
    return (struct hxc_caxecraft_gameplay_BerryDropState){ .hxc_active = true, .hxc_amount = hxc_l_amount, .hxc_x = hxc_l_character.hxc_body.hxc_x, .hxc_y = hxc_l_character.hxc_body.hxc_y + 0.24, .hxc_z = hxc_l_character.hxc_body.hxc_z };
  }
  return (struct hxc_caxecraft_gameplay_BerryDropState){ .hxc_active = false, .hxc_amount = 0, .hxc_x = 0.0, .hxc_y = 0.0, .hxc_z = 0.0 };
}

bool hxc_caxecraft_gameplay_BerryDrop_isInRange(struct hxc_caxecraft_gameplay_BerryDropState hxc_l_state, double hxc_l_playerX, double hxc_l_playerY, double hxc_l_playerZ)
{
  double hxc_l_dx = { 0 };
  double hxc_l_dy = { 0 };
  double hxc_l_dz = { 0 };
  if (!!hxc_l_state.hxc_active)
  {
    hxc_l_dx = hxc_l_state.hxc_x - hxc_l_playerX;
    hxc_l_dy = hxc_l_state.hxc_y - hxc_l_playerY;
    hxc_l_dz = hxc_l_state.hxc_z - hxc_l_playerZ;
    double hxc_l_tmp_load_result_n4 = hxc_l_dx;
    double hxc_l_tmp_load_result_n5 = hxc_l_dx;
    double hxc_l_tmp_load_result_n6 = hxc_l_dy;
    double hxc_l_tmp_load_result_n7 = hxc_l_dy;
    double hxc_l_tmp_load_result_n8 = hxc_l_dz;
    return hxc_l_tmp_load_result_n4 * hxc_l_tmp_load_result_n5 + hxc_l_tmp_load_result_n6 * hxc_l_tmp_load_result_n7 + hxc_l_tmp_load_result_n8 * hxc_l_dz <= 2.25;
  }
  return false;
}

struct hxc_array_ref *hxc_caxecraft_gameplay_BerryDrop_withDrop(struct hxc_array_ref *hxc_l_drops, struct hxc_caxecraft_gameplay_BerryDropState hxc_l_drop)
{
  struct hxc_array_ref *hxc_l_result = { 0 };
  if (!!hxc_l_drop.hxc_active)
  {
    struct hxc_array_ref *hxc_l_tmp_array_copy_result_n2 = NULL;
    if (hxc_array_ref_copy(hxc_l_drops, &hxc_l_tmp_array_copy_result_n2) != HXC_STATUS_OK)
    {
      abort();
    }
    hxc_l_result = hxc_l_tmp_array_copy_result_n2;
    int32_t hxc_l_tmp_array_push_result_n4;
    if (hxc_array_ref_push_copy(hxc_l_result, &hxc_l_drop, &hxc_l_tmp_array_push_result_n4) != HXC_STATUS_OK)
    {
      abort();
    }
    (void)hxc_l_tmp_array_push_result_n4;
    return hxc_l_result;
  }
  struct hxc_array_ref *hxc_l_tmp_returned_array_owner_n2 = hxc_l_drops;
  if (hxc_array_ref_retain(hxc_l_tmp_returned_array_owner_n2) != HXC_STATUS_OK)
  {
    abort();
  }
  return hxc_l_tmp_returned_array_owner_n2;
}
