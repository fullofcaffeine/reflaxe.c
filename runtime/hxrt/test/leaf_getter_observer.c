/*
 * Independently observe actual collection while Haxe consumes a borrowed view.
 * This test-only C boundary reads collector statistics; it owns no allocation,
 * roots, or product behavior. The generated program owns the collector symbol.
 */
#include "leaf_getter_observer.h"
#include "hxc/program.h"
#include "hxrt/gc.h"

#include <stdint.h>
#include <stdlib.h>

static uint64_t pressure_before;

void leaf_getter_begin_observation(void) {
  hxc_gc_stats stats;
  if (hxc_gc_get_stats(&hxc_program_gc, &stats) != HXC_STATUS_OK) {
    abort();
  }
  pressure_before = stats.pressure_collection_count;
}

bool leaf_getter_pressure_occurred(void) {
  hxc_gc_stats stats;
  if (hxc_gc_get_stats(&hxc_program_gc, &stats) != HXC_STATUS_OK) {
    abort();
  }
  return stats.pressure_collection_count > pressure_before;
}
