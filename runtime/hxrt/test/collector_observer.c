/*
 * Let the Haxe collector fixtures see whether a collection really happened.
 * This test-only C boundary reads collector statistics; it owns no allocation,
 * roots, or product behavior. The generated program owns the collector symbol.
 */
#include "collector_observer.h"
#include "hxc/program.h"
#include "hxrt/gc.h"

#include <stdint.h>
#include <stdlib.h>

static uint64_t pressure_before;

void collector_begin_observation(void) {
  hxc_gc_stats stats;
  if (hxc_gc_get_stats(&hxc_program_gc, &stats) != HXC_STATUS_OK) {
    abort();
  }
  pressure_before = stats.pressure_collection_count;
}

bool collector_pressure_occurred(void) {
  hxc_gc_stats stats;
  if (hxc_gc_get_stats(&hxc_program_gc, &stats) != HXC_STATUS_OK) {
    abort();
  }
  return stats.pressure_collection_count > pressure_before;
}
