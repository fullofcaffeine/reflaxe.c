#ifndef HXC_CAXECRAFT_GAMEPLAY_MINING_H_INCLUDED
#define HXC_CAXECRAFT_GAMEPLAY_MINING_H_INCLUDED

#include "hxc/detail/program_types.h"
#include "hxc/modules/caxecraft/gameplay/ItemDefinition.h"

struct hxc_caxecraft_gameplay_MiningResult hxc_caxecraft_gameplay_Mining_attempt(uint8_t *hxc_l_cells, size_t hxc_l_length, struct hxc_caxecraft_scenario_VoxelPoint hxc_l_coordinate, struct hxc_caxecraft_gameplay_InventoryState hxc_l_inventory, struct hxc_optional_caxecraft_gameplay_ItemDefinition hxc_l_drop);

#endif /* HXC_CAXECRAFT_GAMEPLAY_MINING_H_INCLUDED */
