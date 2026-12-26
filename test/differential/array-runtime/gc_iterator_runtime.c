/*
 * Independent native contract for live cursors over collector-owned Arrays.
 *
 * The Haxe fixture owns language behavior. This program does not pass through
 * haxe.c, so it can fail each allocation and count exactly when the collector
 * frees an Array. It is test-only evidence and never application code.
 */
#include "hxrt/gc_iterator.h"

#include <stdio.h>
#include <stdlib.h>

#define CHECK(condition) \
  do { \
    if (!(condition)) { \
      (void)fprintf(stderr, "gc-iterator: check failed at line %d\n", __LINE__); \
      return 1; \
    } \
  } while (false)

typedef struct test_allocator_state {
  size_t allocations;
  size_t releases;
  size_t fail_at;
} test_allocator_state;

typedef struct test_pair {
  int32_t key;
  int32_t value;
} test_pair;

static size_t finalized_arrays = 0u;

static hxc_status test_allocate(
  void *context,
  size_t size,
  size_t alignment,
  void **out_memory
) {
  test_allocator_state *state = context;
  void *memory;
  (void)alignment;
  if (state->allocations == state->fail_at) {
    return HXC_STATUS_OUT_OF_MEMORY;
  }
  memory = malloc(size);
  if (memory == NULL) {
    return HXC_STATUS_OUT_OF_MEMORY;
  }
  state->allocations++;
  *out_memory = memory;
  return HXC_STATUS_OK;
}

static void test_release(
  void *context,
  void *memory,
  size_t size,
  size_t alignment
) {
  test_allocator_state *state = context;
  (void)size;
  (void)alignment;
  state->releases++;
  free(memory);
}

static void finalize_array(void *object) {
  (void)hxc_array_ref_dispose_in_place(object);
  finalized_arrays++;
}

static const hxc_type_descriptor ARRAY_DESCRIPTOR = {
  HXC_TYPE_DESCRIPTOR_ABI_VERSION,
  HXC_TYPE_DESCRIPTOR_HAS_FINALIZER,
  sizeof(hxc_array_ref),
  HXC_ALIGNOF(hxc_array_ref),
  NULL,
  finalize_array
};

/** Allocate an unrooted collected Array that holds 1 and 2. */
static int create_array(
  hxc_gc *collector,
  hxc_allocator allocator,
  hxc_array_ref **out_array
) {
  const hxc_array_element_ops elements = {
    sizeof(int32_t), HXC_ALIGNOF(int32_t), NULL, NULL, NULL, NULL
  };
  void *storage = NULL;
  int32_t length = 0;
  int32_t value;
  CHECK(hxc_gc_allocate(collector, &ARRAY_DESCRIPTOR, &storage) == HXC_STATUS_OK);
  CHECK(hxc_array_ref_init_in_place(allocator, elements, storage) == HXC_STATUS_OK);
  *out_array = storage;
  for (value = 1; value <= 2; value++) {
    CHECK(hxc_array_ref_push_copy(*out_array, &value, &length) == HXC_STATUS_OK);
    CHECK(length == value);
  }
  return 0;
}

static int prove_lifetime(hxc_gc *collector, hxc_allocator allocator) {
  hxc_array_ref *array = NULL;
  hxc_iterator_ref *values = NULL;
  hxc_iterator_ref *pairs = NULL;
  test_pair pair = {0, 0};
  int32_t value = 0;
  const size_t before = finalized_arrays;

  CHECK(create_array(collector, allocator, &array) == 0);
  CHECK(hxc_gc_iterator_create_array_values(collector, array, &values)
    == HXC_STATUS_OK);
  CHECK(hxc_gc_iterator_create_array_pairs(
    collector,
    array,
    sizeof(test_pair),
    HXC_ALIGNOF(test_pair),
    offsetof(test_pair, key),
    offsetof(test_pair, value),
    &pairs
  ) == HXC_STATUS_OK);
  array = NULL;
  CHECK(hxc_gc_collect(collector) == HXC_STATUS_OK);
  CHECK(finalized_arrays == before);
  CHECK(hxc_iterator_ref_next_move(values, &value) == HXC_STATUS_OK && value == 1);

  /* An alias keeps the root until the last release. */
  CHECK(hxc_iterator_ref_retain(values) == HXC_STATUS_OK);
  CHECK(hxc_iterator_ref_release(values) == HXC_STATUS_OK);
  CHECK(hxc_iterator_ref_release(pairs) == HXC_STATUS_OK);
  CHECK(hxc_gc_collect(collector) == HXC_STATUS_OK);
  CHECK(finalized_arrays == before);
  CHECK(hxc_iterator_ref_next_move(values, &value) == HXC_STATUS_OK && value == 2);
  CHECK(hxc_iterator_ref_release(values) == HXC_STATUS_OK);
  CHECK(hxc_gc_collect(collector) == HXC_STATUS_OK);
  CHECK(finalized_arrays == before + 1u);

  /* The other cursor alone keeps its Array too. */
  pairs = NULL;
  CHECK(create_array(collector, allocator, &array) == 0);
  CHECK(hxc_gc_iterator_create_array_pairs(
    collector,
    array,
    sizeof(test_pair),
    HXC_ALIGNOF(test_pair),
    offsetof(test_pair, key),
    offsetof(test_pair, value),
    &pairs
  ) == HXC_STATUS_OK);
  CHECK(hxc_gc_collect(collector) == HXC_STATUS_OK);
  CHECK(hxc_iterator_ref_next_move(pairs, &pair) == HXC_STATUS_OK);
  CHECK(hxc_iterator_ref_next_move(pairs, &pair) == HXC_STATUS_OK);
  CHECK(pair.key == 1 && pair.value == 2);
  CHECK(hxc_iterator_ref_release(pairs) == HXC_STATUS_OK);
  CHECK(hxc_gc_collect(collector) == HXC_STATUS_OK);
  CHECK(finalized_arrays == before + 2u);
  return 0;
}

/** Callbacks that must not run, because the cursor already has its root. */
static size_t unexpected_calls = 0u;

static hxc_status unexpected_register(
  void *context,
  const void **slots,
  size_t slot_count,
  void **out_registration
) {
  (void)context;
  (void)slots;
  (void)slot_count;
  (void)out_registration;
  unexpected_calls++;
  return HXC_STATUS_INTERNAL_ERROR;
}

static hxc_status unexpected_unregister(void *registration) {
  (void)registration;
  unexpected_calls++;
  return HXC_STATUS_INTERNAL_ERROR;
}

/** Fail the cursor, its root slot, and its registration in turn. */
static int prove_allocation_failures(
  hxc_gc *collector,
  hxc_allocator allocator,
  test_allocator_state *state
) {
  size_t step;
  for (step = 0u; step < 3u; step++) {
    const size_t before = finalized_arrays;
    hxc_array_ref *array = NULL;
    hxc_iterator_ref *iterator = NULL;
    size_t live;
    CHECK(create_array(collector, allocator, &array) == 0);
    live = state->allocations - state->releases;
    state->fail_at = state->allocations + step;
    CHECK(hxc_gc_iterator_create_array_values(collector, array, &iterator)
      == HXC_STATUS_OUT_OF_MEMORY);
    state->fail_at = SIZE_MAX;
    CHECK(iterator == NULL);
    CHECK(array->references == 1u);
    CHECK(state->allocations - state->releases == live);
    CHECK(hxc_gc_collect(collector) == HXC_STATUS_OK);
    CHECK(finalized_arrays == before + 1u);
  }
  return 0;
}

int main(void) {
  test_allocator_state state = {0u, 0u, SIZE_MAX};
  const hxc_allocator allocator = {&state, test_allocate, NULL, test_release};
  const hxc_gc_config config = {hxc_default_allocator(), SIZE_MAX, NULL, NULL};
  hxc_gc collector = HXC_GC_INITIALIZER;
  hxc_array_ref *array = NULL;
  hxc_iterator_ref *iterator = NULL;

  CHECK(hxc_gc_init(&config, &collector) == HXC_STATUS_OK);
  CHECK(prove_lifetime(&collector, allocator) == 0);
  CHECK(prove_allocation_failures(&collector, allocator, &state) == 0);

  CHECK(create_array(&collector, allocator, &array) == 0);
  CHECK(hxc_gc_iterator_create_array_values(NULL, array, &iterator)
    == HXC_STATUS_INVALID_ARGUMENT);
  CHECK(hxc_gc_iterator_create_array_values(&collector, NULL, &iterator)
    == HXC_STATUS_INVALID_ARGUMENT);
  CHECK(iterator == NULL);
  /* A cursor accepts one root, so a second registration changes nothing. */
  CHECK(hxc_gc_iterator_create_array_values(&collector, array, &iterator)
    == HXC_STATUS_OK);
  CHECK(hxc_iterator_ref_root_array(iterator, (hxc_iterator_root_ops){
    NULL, NULL, NULL, unexpected_register, unexpected_unregister
  }) == HXC_STATUS_INVALID_ARGUMENT);
  CHECK(unexpected_calls == 0u);
  CHECK(hxc_iterator_ref_release(iterator) == HXC_STATUS_OK);
  CHECK(hxc_gc_dispose(&collector) == HXC_STATUS_OK);
  CHECK(state.allocations == state.releases);
  return 0;
}
