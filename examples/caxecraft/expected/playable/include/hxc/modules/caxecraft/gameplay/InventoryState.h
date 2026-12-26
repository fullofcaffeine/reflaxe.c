#ifndef HXC_CAXECRAFT_GAMEPLAY_INVENTORY_STATE_H_INCLUDED
#define HXC_CAXECRAFT_GAMEPLAY_INVENTORY_STATE_H_INCLUDED

#include "hxc/detail/program_types.h"
#include "hxc/modules/caxecraft/gameplay/ItemDefinition.h"

struct hxc_caxecraft_gameplay_InventoryState {
  int32_t hxc_selected;
  struct hxc_array_ref *hxc_stacks;
};

struct hxc_caxecraft_gameplay_InventoryStack {
  struct hxc_caxecraft_gameplay_ItemDefinition hxc_item;
  int32_t hxc_quantity;
};

struct hxc_optional_caxecraft_gameplay_InventoryState {
  bool hxc_has_value;
  struct hxc_caxecraft_gameplay_InventoryState hxc_value;
};

#endif /* HXC_CAXECRAFT_GAMEPLAY_INVENTORY_STATE_H_INCLUDED */
