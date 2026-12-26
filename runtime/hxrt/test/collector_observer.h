#ifndef HXC_TEST_COLLECTOR_OBSERVER_H
#define HXC_TEST_COLLECTOR_OBSERVER_H

#include <stdbool.h>

/* Test-only observation of the generated program's collector. */
void collector_begin_observation(void);
bool collector_pressure_occurred(void);

#endif
