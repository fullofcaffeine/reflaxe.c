#include "hxc/program.h"

double hxc_caxecraft_app_WaterSurfaceGeometry_admittedSurface(struct hxc_caxecraft_domain_WaterCellState hxc_l_state, int32_t hxc_l_y)
{
  switch (hxc_l_state.hxc_tag) {
    case hxc_caxecraft_domain_WaterCellState_Empty:
    case hxc_caxecraft_domain_WaterCellState_Blocked:
      {
        break;
      }
    case hxc_caxecraft_domain_WaterCellState_Source:
      {
        double hxc_l_tmp_call_result_n0 = hxc_caxecraft_app_WaterSurfaceGeometry_surfaceTop(hxc_l_state, hxc_l_y);
        return hxc_l_tmp_call_result_n0;
      }
    case hxc_caxecraft_domain_WaterCellState_Flowing:
      {
        double hxc_l_tmp_call_result_n1 = hxc_caxecraft_app_WaterSurfaceGeometry_surfaceTop(hxc_l_state, hxc_l_y);
        return hxc_l_tmp_call_result_n1;
      }
    case hxc_caxecraft_domain_WaterCellState_InvalidStorage:
      {
        return -1.0;
      }
    default:
      {
        abort();
      }
  }
  return -1.0;
}

double hxc_caxecraft_app_WaterSurfaceGeometry_cornerHeight(int32_t hxc_l_y, struct hxc_caxecraft_domain_WaterCellState hxc_l_first, struct hxc_caxecraft_domain_WaterCellState hxc_l_second, struct hxc_caxecraft_domain_WaterCellState hxc_l_third, struct hxc_caxecraft_domain_WaterCellState hxc_l_fourth)
{
  double hxc_l_sum = 0.0;
  int32_t hxc_l_count = 0;
  double hxc_l_tmp_call_result_n0 = hxc_caxecraft_app_WaterSurfaceGeometry_admittedSurface(hxc_l_first, hxc_l_y);
  double hxc_l_firstHeight = hxc_l_tmp_call_result_n0;
  if (hxc_l_firstHeight >= 0.0)
  {
    double hxc_l_tmp_compound_load_result_n2 = hxc_l_sum;
    hxc_l_sum = hxc_l_tmp_compound_load_result_n2 + hxc_l_firstHeight;
    hxc_l_count = hxc_i32_add_wrapping(hxc_l_count, 1);
  }
  double hxc_l_tmp_call_result_n5 = hxc_caxecraft_app_WaterSurfaceGeometry_admittedSurface(hxc_l_second, hxc_l_y);
  double hxc_l_secondHeight = hxc_l_tmp_call_result_n5;
  if (hxc_l_secondHeight >= 0.0)
  {
    double hxc_l_tmp_compound_load_result_n7 = hxc_l_sum;
    hxc_l_sum = hxc_l_tmp_compound_load_result_n7 + hxc_l_secondHeight;
    hxc_l_count = hxc_i32_add_wrapping(hxc_l_count, 1);
  }
  double hxc_l_tmp_call_result_n10 = hxc_caxecraft_app_WaterSurfaceGeometry_admittedSurface(hxc_l_third, hxc_l_y);
  double hxc_l_thirdHeight = hxc_l_tmp_call_result_n10;
  if (hxc_l_thirdHeight >= 0.0)
  {
    double hxc_l_tmp_compound_load_result_n12 = hxc_l_sum;
    hxc_l_sum = hxc_l_tmp_compound_load_result_n12 + hxc_l_thirdHeight;
    hxc_l_count = hxc_i32_add_wrapping(hxc_l_count, 1);
  }
  double hxc_l_tmp_call_result_n15 = hxc_caxecraft_app_WaterSurfaceGeometry_admittedSurface(hxc_l_fourth, hxc_l_y);
  double hxc_l_fourthHeight = hxc_l_tmp_call_result_n15;
  if (hxc_l_fourthHeight >= 0.0)
  {
    double hxc_l_tmp_compound_load_result_n17 = hxc_l_sum;
    hxc_l_sum = hxc_l_tmp_compound_load_result_n17 + hxc_l_fourthHeight;
    hxc_l_count = hxc_i32_add_wrapping(hxc_l_count, 1);
  }
  if (!(hxc_l_count == 0))
  {
    double hxc_l_tmp_load_result_n21 = hxc_l_sum;
    return hxc_f64_divide_zero_safe(hxc_l_tmp_load_result_n21, (double)hxc_l_count);
  }
  return (double)hxc_l_y;
}

bool hxc_caxecraft_app_WaterSurfaceGeometry_isOpenTop(struct hxc_caxecraft_domain_WaterCellState hxc_l_state)
{
  switch (hxc_l_state.hxc_tag) {
    case hxc_caxecraft_domain_WaterCellState_Empty:
      {
        break;
      }
    case hxc_caxecraft_domain_WaterCellState_Blocked:
    case hxc_caxecraft_domain_WaterCellState_Source:
      {
        return false;
      }
    case hxc_caxecraft_domain_WaterCellState_Flowing:
      {
        return false;
      }
    case hxc_caxecraft_domain_WaterCellState_InvalidStorage:
      {
        return false;
      }
    default:
      {
        abort();
      }
  }
  return true;
}

bool hxc_caxecraft_app_WaterSurfaceGeometry_isWater(struct hxc_caxecraft_domain_WaterCellState hxc_l_state)
{
  switch (hxc_l_state.hxc_tag) {
    case hxc_caxecraft_domain_WaterCellState_Empty:
    case hxc_caxecraft_domain_WaterCellState_Blocked:
      {
        break;
      }
    case hxc_caxecraft_domain_WaterCellState_Source:
      {
        return true;
      }
    case hxc_caxecraft_domain_WaterCellState_Flowing:
      {
        return true;
      }
    case hxc_caxecraft_domain_WaterCellState_InvalidStorage:
      {
        return false;
      }
    default:
      {
        abort();
      }
  }
  return false;
}

int32_t hxc_caxecraft_app_WaterSurfaceGeometry_sideAlpha(struct hxc_caxecraft_domain_WaterCellState hxc_l_state)
{
  switch (hxc_l_state.hxc_tag) {
    case hxc_caxecraft_domain_WaterCellState_Empty:
    case hxc_caxecraft_domain_WaterCellState_Blocked:
      {
        return 0;
      }
    case hxc_caxecraft_domain_WaterCellState_Source:
      {
        return 112;
      }
    case hxc_caxecraft_domain_WaterCellState_Flowing:
      {
        break;
      }
    case hxc_caxecraft_domain_WaterCellState_InvalidStorage:
      {
        return 0;
      }
    default:
      {
        abort();
      }
  }
  if (hxc_l_state.hxc_tag != hxc_caxecraft_domain_WaterCellState_Flowing)
  {
    abort();
  }
  bool hxc_l_tmp_enum_payload_project_n0 = hxc_l_state.hxc_payload.hxc_Flowing.hxc_falling;
  if (!hxc_l_tmp_enum_payload_project_n0)
  {
    return 112;
  }
  return 68;
}

bool hxc_caxecraft_app_WaterSurfaceGeometry_sideIsExposed(struct hxc_caxecraft_domain_WaterCellState hxc_l_state)
{
  switch (hxc_l_state.hxc_tag) {
    case hxc_caxecraft_domain_WaterCellState_Empty:
      {
        break;
      }
    case hxc_caxecraft_domain_WaterCellState_Blocked:
    case hxc_caxecraft_domain_WaterCellState_Source:
      {
        return false;
      }
    case hxc_caxecraft_domain_WaterCellState_Flowing:
      {
        return false;
      }
    case hxc_caxecraft_domain_WaterCellState_InvalidStorage:
      {
        return false;
      }
    default:
      {
        abort();
      }
  }
  return true;
}

double hxc_caxecraft_app_WaterSurfaceGeometry_submergedHeight(const uint8_t *hxc_l_cells, size_t hxc_l_length, double hxc_l_x, double hxc_l_bottom, double hxc_l_z, double hxc_l_height)
{
  const uint8_t *hxc_l_borrow = hxc_l_cells;
  size_t hxc_l_tmp_length_n5 = hxc_l_length;
  (void)hxc_l_borrow;
  (void)hxc_l_tmp_length_n5;
  bool hxc_l_tmp_short_circuit_result_n6 = hxc_l_x < (double)0;
  if (!(hxc_l_x < (double)0))
  {
    hxc_l_tmp_short_circuit_result_n6 = hxc_l_z < (double)0;
  }
  bool hxc_l_tmp_short_circuit_load_result_n0 = hxc_l_tmp_short_circuit_result_n6;
  bool hxc_l_tmp_short_circuit_result_n7 = hxc_l_tmp_short_circuit_load_result_n0;
  if (!hxc_l_tmp_short_circuit_load_result_n0)
  {
    hxc_l_tmp_short_circuit_result_n7 = hxc_l_x >= (double)64;
  }
  bool hxc_l_tmp_short_circuit_load_result_n1 = hxc_l_tmp_short_circuit_result_n7;
  bool hxc_l_tmp_short_circuit_result_n8 = hxc_l_tmp_short_circuit_load_result_n1;
  if (!hxc_l_tmp_short_circuit_load_result_n1)
  {
    hxc_l_tmp_short_circuit_result_n8 = hxc_l_z >= (double)32;
  }
  bool hxc_l_tmp_short_circuit_load_result_n2 = hxc_l_tmp_short_circuit_result_n8;
  bool hxc_l_tmp_short_circuit_result_n9 = hxc_l_tmp_short_circuit_load_result_n2;
  if (!hxc_l_tmp_short_circuit_load_result_n2)
  {
    hxc_l_tmp_short_circuit_result_n9 = hxc_l_bottom >= (double)16;
  }
  bool hxc_l_tmp_short_circuit_load_result_n3 = hxc_l_tmp_short_circuit_result_n9;
  bool hxc_l_tmp_short_circuit_result_n10 = hxc_l_tmp_short_circuit_load_result_n3;
  if (!hxc_l_tmp_short_circuit_load_result_n3)
  {
    hxc_l_tmp_short_circuit_result_n10 = hxc_l_bottom < -0.0001;
  }
  if (hxc_l_tmp_short_circuit_result_n10)
  {
    return 0.0;
  }
  int32_t hxc_l_column = hxc_f64_to_i32_saturating(hxc_l_x);
  int32_t hxc_l_row = hxc_f64_to_i32_saturating(hxc_l_z);
  int32_t hxc_l_y = hxc_f64_to_i32_saturating(hxc_l_bottom);
  int32_t hxc_l_tmp_load_result_n5 = hxc_l_column;
  int32_t hxc_l_tmp_load_result_n6 = hxc_l_y;
  struct hxc_caxecraft_scenario_VoxelPoint hxc_l_tmp_call_result_n8 = hxc_caxecraft_domain_World_coord(hxc_l_tmp_load_result_n5, hxc_l_tmp_load_result_n6, hxc_l_row);
  struct hxc_caxecraft_domain_WaterCellState hxc_l_tmp_call_result_n9 = hxc_caxecraft_domain_WaterCellCodec_stateInView(hxc_l_cells, hxc_l_length, hxc_l_tmp_call_result_n8);
  bool hxc_l_tmp_call_result_n10 = hxc_caxecraft_app_WaterSurfaceGeometry_isWater(hxc_l_tmp_call_result_n9);
  if (!hxc_l_tmp_call_result_n10)
  {
    return 0.0;
  }
  while (1)
  {
    int32_t hxc_l_tmp_load_result_n11 = hxc_l_column;
    int32_t hxc_l_tmp_load_result_n12 = hxc_l_y;
    struct hxc_caxecraft_scenario_VoxelPoint hxc_l_tmp_call_result_n14 = hxc_caxecraft_domain_World_coord(hxc_l_tmp_load_result_n11, hxc_i32_add_wrapping(hxc_l_tmp_load_result_n12, 1), hxc_l_row);
    struct hxc_caxecraft_domain_WaterCellState hxc_l_tmp_call_result_n15 = hxc_caxecraft_domain_WaterCellCodec_stateInView(hxc_l_cells, hxc_l_length, hxc_l_tmp_call_result_n14);
    bool hxc_l_tmp_call_result_n16 = hxc_caxecraft_app_WaterSurfaceGeometry_isWater(hxc_l_tmp_call_result_n15);
    if (!hxc_l_tmp_call_result_n16)
    {
      break;
    }
    hxc_l_y = hxc_i32_add_wrapping(hxc_l_y, 1);
    if ((double)hxc_l_y >= hxc_l_bottom + hxc_l_height)
    {
      return hxc_l_height;
    }
  }
  int32_t hxc_l_tmp_load_result_n19 = hxc_l_column;
  int32_t hxc_l_tmp_load_result_n20 = hxc_l_y;
  struct hxc_caxecraft_app_WaterSurfaceCorners hxc_l_tmp_call_result_n22 = hxc_caxecraft_app_WaterSurfaceGeometry_surfaceCorners(hxc_l_cells, hxc_l_length, hxc_l_tmp_load_result_n19, hxc_l_tmp_load_result_n20, hxc_l_row);
  struct hxc_caxecraft_app_WaterSurfaceCorners hxc_l_corners = hxc_l_tmp_call_result_n22;
  double hxc_l_u = hxc_l_x - (double)hxc_l_column;
  double hxc_l_v = hxc_l_z - (double)hxc_l_row;
  double hxc_l_tmp_load_result_n25 = hxc_l_u;
  double hxc_l_tmp_load_result_n26 = hxc_l_v;
  double hxc_l_tmp_conditional_result_n18 = 0.0;
  if (hxc_l_tmp_load_result_n25 > hxc_l_tmp_load_result_n26)
  {
    double hxc_l_tmp_load_result_n27 = hxc_l_u;
    double hxc_l_tmp_record_field_load_result_n28 = hxc_l_corners.hxc_northWest;
    double hxc_l_tmp_load_result_n29 = hxc_l_u;
    double hxc_l_tmp_load_result_n30 = hxc_l_v;
    double hxc_l_tmp_record_field_load_result_n31 = hxc_l_corners.hxc_northEast;
    double hxc_l_tmp_load_result_n32 = hxc_l_v;
    hxc_l_tmp_conditional_result_n18 = ((double)1 - hxc_l_tmp_load_result_n27) * hxc_l_tmp_record_field_load_result_n28 + (hxc_l_tmp_load_result_n29 - hxc_l_tmp_load_result_n30) * hxc_l_tmp_record_field_load_result_n31 + hxc_l_tmp_load_result_n32 * hxc_l_corners.hxc_southEast;
  }
  else
  {
    double hxc_l_tmp_load_result_n34 = hxc_l_v;
    double hxc_l_tmp_record_field_load_result_n35 = hxc_l_corners.hxc_northWest;
    double hxc_l_tmp_load_result_n36 = hxc_l_v;
    double hxc_l_tmp_load_result_n37 = hxc_l_u;
    double hxc_l_tmp_record_field_load_result_n38 = hxc_l_corners.hxc_southWest;
    double hxc_l_tmp_load_result_n39 = hxc_l_u;
    hxc_l_tmp_conditional_result_n18 = ((double)1 - hxc_l_tmp_load_result_n34) * hxc_l_tmp_record_field_load_result_n35 + (hxc_l_tmp_load_result_n36 - hxc_l_tmp_load_result_n37) * hxc_l_tmp_record_field_load_result_n38 + hxc_l_tmp_load_result_n39 * hxc_l_corners.hxc_southEast;
  }
  double hxc_l_surface = hxc_l_tmp_conditional_result_n18;
  double hxc_l_wet = hxc_l_surface - hxc_l_bottom;
  if (hxc_l_wet <= 0.0)
  {
    return 0.0;
  }
  if (!(hxc_l_wet >= hxc_l_height))
  {
    return hxc_l_wet;
  }
  return hxc_l_height;
}

struct hxc_caxecraft_app_WaterSurfaceCorners hxc_caxecraft_app_WaterSurfaceGeometry_surfaceCorners(const uint8_t *hxc_l_cells, size_t hxc_l_length, int32_t hxc_l_x, int32_t hxc_l_y, int32_t hxc_l_z)
{
  const uint8_t *hxc_l_borrow = hxc_l_cells;
  size_t hxc_l_tmp_length_n4 = hxc_l_length;
  (void)hxc_l_borrow;
  (void)hxc_l_tmp_length_n4;
  struct hxc_caxecraft_scenario_VoxelPoint hxc_l_tmp_call_result_n0 = hxc_caxecraft_domain_World_coord(hxc_l_x, hxc_l_y, hxc_l_z);
  struct hxc_caxecraft_domain_WaterCellState hxc_l_tmp_call_result_n1 = hxc_caxecraft_domain_WaterCellCodec_stateInView(hxc_l_cells, hxc_l_length, hxc_l_tmp_call_result_n0);
  struct hxc_caxecraft_scenario_VoxelPoint hxc_l_tmp_call_result_n2 = hxc_caxecraft_domain_World_coord(hxc_i32_subtract_wrapping(hxc_l_x, 1), hxc_l_y, hxc_l_z);
  struct hxc_caxecraft_domain_WaterCellState hxc_l_tmp_call_result_n3 = hxc_caxecraft_domain_WaterCellCodec_stateInView(hxc_l_cells, hxc_l_length, hxc_l_tmp_call_result_n2);
  struct hxc_caxecraft_scenario_VoxelPoint hxc_l_tmp_call_result_n4 = hxc_caxecraft_domain_World_coord(hxc_l_x, hxc_l_y, hxc_i32_subtract_wrapping(hxc_l_z, 1));
  struct hxc_caxecraft_domain_WaterCellState hxc_l_tmp_call_result_n5 = hxc_caxecraft_domain_WaterCellCodec_stateInView(hxc_l_cells, hxc_l_length, hxc_l_tmp_call_result_n4);
  struct hxc_caxecraft_scenario_VoxelPoint hxc_l_tmp_call_result_n6 = hxc_caxecraft_domain_World_coord(hxc_i32_subtract_wrapping(hxc_l_x, 1), hxc_l_y, hxc_i32_subtract_wrapping(hxc_l_z, 1));
  struct hxc_caxecraft_domain_WaterCellState hxc_l_tmp_call_result_n7 = hxc_caxecraft_domain_WaterCellCodec_stateInView(hxc_l_cells, hxc_l_length, hxc_l_tmp_call_result_n6);
  double hxc_l_tmp_call_result_n8 = hxc_caxecraft_app_WaterSurfaceGeometry_cornerHeight(hxc_l_y, hxc_l_tmp_call_result_n1, hxc_l_tmp_call_result_n3, hxc_l_tmp_call_result_n5, hxc_l_tmp_call_result_n7);
  struct hxc_caxecraft_scenario_VoxelPoint hxc_l_tmp_call_result_n9 = hxc_caxecraft_domain_World_coord(hxc_l_x, hxc_l_y, hxc_l_z);
  struct hxc_caxecraft_domain_WaterCellState hxc_l_tmp_call_result_n10 = hxc_caxecraft_domain_WaterCellCodec_stateInView(hxc_l_cells, hxc_l_length, hxc_l_tmp_call_result_n9);
  struct hxc_caxecraft_scenario_VoxelPoint hxc_l_tmp_call_result_n11 = hxc_caxecraft_domain_World_coord(hxc_i32_add_wrapping(hxc_l_x, 1), hxc_l_y, hxc_l_z);
  struct hxc_caxecraft_domain_WaterCellState hxc_l_tmp_call_result_n12 = hxc_caxecraft_domain_WaterCellCodec_stateInView(hxc_l_cells, hxc_l_length, hxc_l_tmp_call_result_n11);
  struct hxc_caxecraft_scenario_VoxelPoint hxc_l_tmp_call_result_n13 = hxc_caxecraft_domain_World_coord(hxc_l_x, hxc_l_y, hxc_i32_subtract_wrapping(hxc_l_z, 1));
  struct hxc_caxecraft_domain_WaterCellState hxc_l_tmp_call_result_n14 = hxc_caxecraft_domain_WaterCellCodec_stateInView(hxc_l_cells, hxc_l_length, hxc_l_tmp_call_result_n13);
  struct hxc_caxecraft_scenario_VoxelPoint hxc_l_tmp_call_result_n15 = hxc_caxecraft_domain_World_coord(hxc_i32_add_wrapping(hxc_l_x, 1), hxc_l_y, hxc_i32_subtract_wrapping(hxc_l_z, 1));
  struct hxc_caxecraft_domain_WaterCellState hxc_l_tmp_call_result_n16 = hxc_caxecraft_domain_WaterCellCodec_stateInView(hxc_l_cells, hxc_l_length, hxc_l_tmp_call_result_n15);
  double hxc_l_tmp_call_result_n17 = hxc_caxecraft_app_WaterSurfaceGeometry_cornerHeight(hxc_l_y, hxc_l_tmp_call_result_n10, hxc_l_tmp_call_result_n12, hxc_l_tmp_call_result_n14, hxc_l_tmp_call_result_n16);
  struct hxc_caxecraft_scenario_VoxelPoint hxc_l_tmp_call_result_n18 = hxc_caxecraft_domain_World_coord(hxc_l_x, hxc_l_y, hxc_l_z);
  struct hxc_caxecraft_domain_WaterCellState hxc_l_tmp_call_result_n19 = hxc_caxecraft_domain_WaterCellCodec_stateInView(hxc_l_cells, hxc_l_length, hxc_l_tmp_call_result_n18);
  struct hxc_caxecraft_scenario_VoxelPoint hxc_l_tmp_call_result_n20 = hxc_caxecraft_domain_World_coord(hxc_i32_add_wrapping(hxc_l_x, 1), hxc_l_y, hxc_l_z);
  struct hxc_caxecraft_domain_WaterCellState hxc_l_tmp_call_result_n21 = hxc_caxecraft_domain_WaterCellCodec_stateInView(hxc_l_cells, hxc_l_length, hxc_l_tmp_call_result_n20);
  struct hxc_caxecraft_scenario_VoxelPoint hxc_l_tmp_call_result_n22 = hxc_caxecraft_domain_World_coord(hxc_l_x, hxc_l_y, hxc_i32_add_wrapping(hxc_l_z, 1));
  struct hxc_caxecraft_domain_WaterCellState hxc_l_tmp_call_result_n23 = hxc_caxecraft_domain_WaterCellCodec_stateInView(hxc_l_cells, hxc_l_length, hxc_l_tmp_call_result_n22);
  struct hxc_caxecraft_scenario_VoxelPoint hxc_l_tmp_call_result_n24 = hxc_caxecraft_domain_World_coord(hxc_i32_add_wrapping(hxc_l_x, 1), hxc_l_y, hxc_i32_add_wrapping(hxc_l_z, 1));
  struct hxc_caxecraft_domain_WaterCellState hxc_l_tmp_call_result_n25 = hxc_caxecraft_domain_WaterCellCodec_stateInView(hxc_l_cells, hxc_l_length, hxc_l_tmp_call_result_n24);
  double hxc_l_tmp_call_result_n26 = hxc_caxecraft_app_WaterSurfaceGeometry_cornerHeight(hxc_l_y, hxc_l_tmp_call_result_n19, hxc_l_tmp_call_result_n21, hxc_l_tmp_call_result_n23, hxc_l_tmp_call_result_n25);
  struct hxc_caxecraft_scenario_VoxelPoint hxc_l_tmp_call_result_n27 = hxc_caxecraft_domain_World_coord(hxc_l_x, hxc_l_y, hxc_l_z);
  struct hxc_caxecraft_domain_WaterCellState hxc_l_tmp_call_result_n28 = hxc_caxecraft_domain_WaterCellCodec_stateInView(hxc_l_cells, hxc_l_length, hxc_l_tmp_call_result_n27);
  struct hxc_caxecraft_scenario_VoxelPoint hxc_l_tmp_call_result_n29 = hxc_caxecraft_domain_World_coord(hxc_i32_subtract_wrapping(hxc_l_x, 1), hxc_l_y, hxc_l_z);
  struct hxc_caxecraft_domain_WaterCellState hxc_l_tmp_call_result_n30 = hxc_caxecraft_domain_WaterCellCodec_stateInView(hxc_l_cells, hxc_l_length, hxc_l_tmp_call_result_n29);
  struct hxc_caxecraft_scenario_VoxelPoint hxc_l_tmp_call_result_n31 = hxc_caxecraft_domain_World_coord(hxc_l_x, hxc_l_y, hxc_i32_add_wrapping(hxc_l_z, 1));
  struct hxc_caxecraft_domain_WaterCellState hxc_l_tmp_call_result_n32 = hxc_caxecraft_domain_WaterCellCodec_stateInView(hxc_l_cells, hxc_l_length, hxc_l_tmp_call_result_n31);
  struct hxc_caxecraft_scenario_VoxelPoint hxc_l_tmp_call_result_n33 = hxc_caxecraft_domain_World_coord(hxc_i32_subtract_wrapping(hxc_l_x, 1), hxc_l_y, hxc_i32_add_wrapping(hxc_l_z, 1));
  struct hxc_caxecraft_domain_WaterCellState hxc_l_tmp_call_result_n34 = hxc_caxecraft_domain_WaterCellCodec_stateInView(hxc_l_cells, hxc_l_length, hxc_l_tmp_call_result_n33);
  double hxc_l_tmp_call_result_n35 = hxc_caxecraft_app_WaterSurfaceGeometry_cornerHeight(hxc_l_y, hxc_l_tmp_call_result_n28, hxc_l_tmp_call_result_n30, hxc_l_tmp_call_result_n32, hxc_l_tmp_call_result_n34);
  return (struct hxc_caxecraft_app_WaterSurfaceCorners){ .hxc_northEast = hxc_l_tmp_call_result_n17, .hxc_northWest = hxc_l_tmp_call_result_n8, .hxc_southEast = hxc_l_tmp_call_result_n26, .hxc_southWest = hxc_l_tmp_call_result_n35 };
}

double hxc_caxecraft_app_WaterSurfaceGeometry_surfaceTop(struct hxc_caxecraft_domain_WaterCellState hxc_l_state, int32_t hxc_l_y)
{
  int32_t hxc_l_distance = { 0 };
  switch (hxc_l_state.hxc_tag) {
    case hxc_caxecraft_domain_WaterCellState_Empty:
    case hxc_caxecraft_domain_WaterCellState_Blocked:
      {
        return (double)hxc_l_y;
      }
    case hxc_caxecraft_domain_WaterCellState_Source:
      {
        return (double)hxc_l_y + 1.0;
      }
    case hxc_caxecraft_domain_WaterCellState_Flowing:
      {
        break;
      }
    case hxc_caxecraft_domain_WaterCellState_InvalidStorage:
      {
        return (double)hxc_l_y;
      }
    default:
      {
        abort();
      }
  }
  if (hxc_l_state.hxc_tag != hxc_caxecraft_domain_WaterCellState_Flowing)
  {
    abort();
  }
  int32_t hxc_l_tmp_enum_payload_project_n0 = hxc_l_state.hxc_payload.hxc_Flowing.hxc_level;
  int32_t hxc_l_level = hxc_l_tmp_enum_payload_project_n0;
  if (hxc_l_state.hxc_tag != hxc_caxecraft_domain_WaterCellState_Flowing)
  {
    abort();
  }
  bool hxc_l_tmp_enum_payload_project_n1 = hxc_l_state.hxc_payload.hxc_Flowing.hxc_falling;
  bool hxc_l_falling = hxc_l_tmp_enum_payload_project_n1;
  if (!hxc_l_falling)
  {
    hxc_l_distance = hxc_l_level;
    return (double)hxc_l_y + (8.0 - (double)hxc_l_distance) / 8.0;
  }
  return (double)hxc_l_y + 1.0;
}
