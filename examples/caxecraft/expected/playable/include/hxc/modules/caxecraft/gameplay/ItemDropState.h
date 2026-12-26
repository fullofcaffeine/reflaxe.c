#ifndef HXC_CAXECRAFT_GAMEPLAY_ITEM_DROP_STATE_H_INCLUDED
#define HXC_CAXECRAFT_GAMEPLAY_ITEM_DROP_STATE_H_INCLUDED

#include "hxc/detail/program_types.h"
#include "hxc/modules/caxecraft/gameplay/ItemDefinition.h"

struct hxc_caxecraft_gameplay_ItemDropState {
  bool hxc_active;
  int32_t hxc_amount;
  bool hxc_gift;
  struct hxc_caxecraft_gameplay_ItemDefinition hxc_item;
  double hxc_x;
  double hxc_y;
  double hxc_z;
};

#endif /* HXC_CAXECRAFT_GAMEPLAY_ITEM_DROP_STATE_H_INCLUDED */
