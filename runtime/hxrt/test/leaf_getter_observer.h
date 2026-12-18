#ifndef HXC_TEST_LEAF_GETTER_OBSERVER_H
#define HXC_TEST_LEAF_GETTER_OBSERVER_H

#include <stdbool.h>

/* Test-only observation of the generated program's collector. */
void leaf_getter_begin_observation(void);
bool leaf_getter_pressure_occurred(void);

#endif
