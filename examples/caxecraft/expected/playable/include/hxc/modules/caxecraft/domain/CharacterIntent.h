#ifndef HXC_CAXECRAFT_DOMAIN_CHARACTER_INTENT_H_INCLUDED
#define HXC_CAXECRAFT_DOMAIN_CHARACTER_INTENT_H_INCLUDED

#include "hxc/detail/program_types.h"

struct hxc_caxecraft_domain_CharacterIntent {
  bool hxc_descend;
  bool hxc_jump;
  double hxc_moveX;
  double hxc_moveZ;
  bool hxc_run;
};

#endif /* HXC_CAXECRAFT_DOMAIN_CHARACTER_INTENT_H_INCLUDED */
