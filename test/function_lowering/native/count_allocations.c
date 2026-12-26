/*
 * Count heap allocations of one generated test program.
 *
 * The test compiles the program with `malloc` and `free` renamed to the two
 * functions below. At exit the program prints both counts, and fails with
 * status 9 when an allocation was never freed. The test requires at least one
 * counted allocation, so a renaming that stopped working is also a failure.
 *
 * This works with every C compiler, while leak detection in AddressSanitizer is
 * not available on macOS.
 */
#undef malloc
#undef free

#include <stdio.h>
#include <stdlib.h>

void *hxc_counted_malloc(size_t size);
void hxc_counted_free(void *memory);

static long all_allocations = 0;
static long live_allocations = 0;
static int is_registered = 0;

static void report_live_allocations(void) {
  (void)fflush(stdout);
  (void)fprintf(stderr, "allocations: %ld, live at exit: %ld\n", all_allocations, live_allocations);
  if (live_allocations != 0) {
    _Exit(9);
  }
}

void *hxc_counted_malloc(size_t size) {
  void *memory = malloc(size);
  if (!is_registered) {
    is_registered = 1;
    if (atexit(report_live_allocations) != 0) {
      abort();
    }
  }
  if (memory != NULL) {
    all_allocations++;
    live_allocations++;
  }
  return memory;
}

void hxc_counted_free(void *memory) {
  if (memory != NULL) {
    live_allocations--;
  }
  free(memory);
}
