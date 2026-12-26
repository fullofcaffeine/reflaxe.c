#ifndef HXC_CAXECRAFT_GAMEPLAY_ITEM_DEFINITION_H_INCLUDED
#define HXC_CAXECRAFT_GAMEPLAY_ITEM_DEFINITION_H_INCLUDED

#include "hxc/detail/program_types.h"

struct hxc_caxecraft_gameplay_ItemDefinition {
  hxc_string hxc_id;
  int32_t hxc_maximumStack;
  enum hxc_caxecraft_domain_BlockKind hxc_placedBlock;
  enum hxc_caxecraft_gameplay_ItemUse hxc_use;
};

struct hxc_optional_caxecraft_gameplay_ItemDefinition {
  bool hxc_has_value;
  struct hxc_caxecraft_gameplay_ItemDefinition hxc_value;
};

#endif /* HXC_CAXECRAFT_GAMEPLAY_ITEM_DEFINITION_H_INCLUDED */
