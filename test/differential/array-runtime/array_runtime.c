#include "hxrt/array.h"
#include "hxrt/iterator.h"

#include <inttypes.h>
#include <stddef.h>
#include <stdio.h>

#define HXC_TEST_CHECK(condition) \
  do { \
    if (!(condition)) { \
      (void)fprintf(stderr, "array-runtime: check failed at line %d\n", __LINE__); \
      return 1; \
    } \
  } while (0)

#define HXC_TEST_BANK_SIZE 4096u
#define HXC_TEST_BANK_COUNT 8u

typedef union hxc_test_bank {
  max_align_t alignment;
  unsigned char bytes[HXC_TEST_BANK_SIZE];
} hxc_test_bank;

typedef struct hxc_test_arena {
  hxc_test_bank banks[HXC_TEST_BANK_COUNT];
  bool used[HXC_TEST_BANK_COUNT];
  size_t sizes[HXC_TEST_BANK_COUNT];
  size_t alignments[HXC_TEST_BANK_COUNT];
  bool force_failure;
  bool invalid_release;
  size_t allocation_count;
  size_t reallocation_count;
  size_t release_count;
} hxc_test_arena;

typedef struct hxc_test_object {
  int identifier;
  size_t references;
} hxc_test_object;

typedef struct hxc_test_lifecycle {
  bool copy_failure_armed;
  size_t copies_before_failure;
  bool assign_failure;
  bool invalid_release;
  size_t copies;
  size_t assignments;
  size_t destructions;
} hxc_test_lifecycle;

/** Exact unboxed result layout for one ArrayKeyValueIterator element. */
typedef struct hxc_test_array_pair {
  int32_t key;
  int32_t value;
} hxc_test_array_pair;

typedef struct hxc_test_sort_context {
  bool descending;
  size_t comparisons;
} hxc_test_sort_context;

static hxc_status hxc_test_allocate(
  void *context,
  size_t size,
  size_t alignment,
  void **out_memory
) {
  hxc_test_arena *arena = (hxc_test_arena *)context;
  size_t index;
  if (arena->force_failure) {
    return HXC_STATUS_OUT_OF_MEMORY;
  }
  if (size == 0u || size > HXC_TEST_BANK_SIZE || out_memory == NULL) {
    return HXC_STATUS_OUT_OF_MEMORY;
  }
  if (alignment > HXC_ALIGNOF(max_align_t)) {
    return HXC_STATUS_UNSUPPORTED_ALIGNMENT;
  }
  for (index = 0u; index < HXC_TEST_BANK_COUNT; index++) {
    if (!arena->used[index]) {
      arena->used[index] = true;
      arena->sizes[index] = size;
      arena->alignments[index] = alignment;
      arena->allocation_count++;
      *out_memory = arena->banks[index].bytes;
      return HXC_STATUS_OK;
    }
  }
  return HXC_STATUS_OUT_OF_MEMORY;
}

static void hxc_test_release(
  void *context,
  void *memory,
  size_t size,
  size_t alignment
) {
  hxc_test_arena *arena = (hxc_test_arena *)context;
  size_t index;
  for (index = 0u; index < HXC_TEST_BANK_COUNT; index++) {
    if (memory == arena->banks[index].bytes) {
      if (!arena->used[index]
        || arena->sizes[index] != size
        || arena->alignments[index] != alignment) {
        arena->invalid_release = true;
        return;
      }
      arena->used[index] = false;
      arena->sizes[index] = 0u;
      arena->alignments[index] = 0u;
      arena->release_count++;
      return;
    }
  }
  arena->invalid_release = true;
}

static hxc_status hxc_test_reallocate(
  void *context,
  void *memory,
  size_t old_size,
  size_t new_size,
  size_t alignment,
  void **out_memory
) {
  hxc_test_arena *arena = (hxc_test_arena *)context;
  void *replacement = NULL;
  size_t copy_size;
  size_t index;
  hxc_status status;
  if (arena->force_failure) {
    return HXC_STATUS_OUT_OF_MEMORY;
  }
  status = hxc_test_allocate(
    context,
    new_size,
    alignment,
    &replacement
  );
  if (status != HXC_STATUS_OK) {
    return status;
  }
  copy_size = old_size < new_size ? old_size : new_size;
  for (index = 0u; index < copy_size; index++) {
    ((unsigned char *)replacement)[index] =
      ((const unsigned char *)memory)[index];
  }
  hxc_test_release(context, memory, old_size, alignment);
  if (arena->invalid_release) {
    hxc_test_release(context, replacement, new_size, alignment);
    return HXC_STATUS_INTERNAL_ERROR;
  }
  /* Make stale source-slot reads fail even though the arena retains its banks. */
  for (index = 0u; index < old_size; index++) {
    ((unsigned char *)memory)[index] = 0u;
  }
  arena->reallocation_count++;
  *out_memory = replacement;
  return HXC_STATUS_OK;
}

static hxc_allocator hxc_test_allocator(hxc_test_arena *arena) {
  hxc_allocator allocator;
  allocator.context = arena;
  allocator.allocate = hxc_test_allocate;
  allocator.reallocate = hxc_test_reallocate;
  allocator.release = hxc_test_release;
  return allocator;
}

static hxc_array_element_ops hxc_test_i32_ops(void) {
  hxc_array_element_ops elements;
  elements.size = sizeof(int32_t);
  elements.alignment = HXC_ALIGNOF(int32_t);
  elements.context = NULL;
  elements.copy = NULL;
  elements.assign = NULL;
  elements.destroy = NULL;
  return elements;
}

static void hxc_test_retain(hxc_test_object *object) {
  if (object != NULL) {
    object->references++;
  }
}

static void hxc_test_drop(
  hxc_test_lifecycle *lifecycle,
  hxc_test_object *object
) {
  if (object != NULL) {
    if (object->references == 0u) {
      lifecycle->invalid_release = true;
    } else {
      object->references--;
    }
  }
}

static hxc_status hxc_test_ref_copy(
  void *context,
  void *destination,
  const void *source
) {
  hxc_test_lifecycle *lifecycle = (hxc_test_lifecycle *)context;
  hxc_test_object *value = *(hxc_test_object *const *)source;
  if (lifecycle->copy_failure_armed) {
    if (lifecycle->copies_before_failure == 0u) {
      return HXC_STATUS_OUT_OF_MEMORY;
    }
    lifecycle->copies_before_failure--;
  }
  hxc_test_retain(value);
  *(hxc_test_object **)destination = value;
  lifecycle->copies++;
  return HXC_STATUS_OK;
}

static hxc_status hxc_test_ref_assign(
  void *context,
  void *destination,
  const void *source
) {
  hxc_test_lifecycle *lifecycle = (hxc_test_lifecycle *)context;
  hxc_test_object *replacement = *(hxc_test_object *const *)source;
  hxc_test_object *previous = *(hxc_test_object **)destination;
  if (lifecycle->assign_failure) {
    return HXC_STATUS_OUT_OF_MEMORY;
  }
  hxc_test_retain(replacement);
  hxc_test_drop(lifecycle, previous);
  *(hxc_test_object **)destination = replacement;
  lifecycle->assignments++;
  return HXC_STATUS_OK;
}

static void hxc_test_ref_destroy(void *context, void *element) {
  hxc_test_lifecycle *lifecycle = (hxc_test_lifecycle *)context;
  hxc_test_object *value = *(hxc_test_object **)element;
  hxc_test_drop(lifecycle, value);
  *(hxc_test_object **)element = NULL;
  lifecycle->destructions++;
}

static hxc_array_element_ops hxc_test_ref_ops(
  hxc_test_lifecycle *lifecycle
) {
  hxc_array_element_ops elements;
  elements.size = sizeof(hxc_test_object *);
  elements.alignment = HXC_ALIGNOF(hxc_test_object *);
  elements.context = lifecycle;
  elements.copy = hxc_test_ref_copy;
  elements.assign = hxc_test_ref_assign;
  elements.destroy = hxc_test_ref_destroy;
  return elements;
}

/**
 * Compare signed 32-bit slots without subtraction overflow.
 *
 * The runtime deliberately receives erased slot pointers, while a generated
 * adapter normally restores the concrete Haxe element type before invoking
 * its comparator. This independent C fixture performs that same final typed
 * read directly so it can test the runtime without testing haxe.c against
 * another artifact generated by haxe.c.
 */
static int32_t hxc_test_compare_i32(
  void *context,
  const void *left,
  const void *right
) {
  hxc_test_sort_context *sort = (hxc_test_sort_context *)context;
  int32_t left_value = *(const int32_t *)left;
  int32_t right_value = *(const int32_t *)right;
  int32_t order = left_value < right_value
    ? -1
    : left_value > right_value
    ? 1
    : 0;
  sort->comparisons++;
  return sort->descending ? -order : order;
}

/** Compare managed test objects by value while borrowing both live slots. */
static int32_t hxc_test_compare_ref(
  void *context,
  const void *left,
  const void *right
) {
  hxc_test_sort_context *sort = (hxc_test_sort_context *)context;
  hxc_test_object *left_value = *(hxc_test_object *const *)left;
  hxc_test_object *right_value = *(hxc_test_object *const *)right;
  int32_t order = left_value->identifier < right_value->identifier
    ? -1
    : left_value->identifier > right_value->identifier
    ? 1
    : 0;
  sort->comparisons++;
  return sort->descending ? -order : order;
}

static int hxc_test_expect_i32(
  const hxc_array *array,
  const int32_t *expected,
  size_t length
) {
  size_t index;
  if (!hxc_array_is_valid(array) || array->length != length) {
    return 1;
  }
  for (index = 0u; index < length; index++) {
    const void *element = NULL;
    if (hxc_array_at_const(array, index, &element) != HXC_STATUS_OK
      || *(const int32_t *)element != expected[index]) {
      return 1;
    }
  }
  return 0;
}

static int hxc_test_expect_refs(
  const hxc_array *array,
  const int *expected,
  size_t length
) {
  size_t index;
  if (!hxc_array_is_valid(array) || array->length != length) {
    return 1;
  }
  for (index = 0u; index < length; index++) {
    const void *element = NULL;
    hxc_test_object *value;
    if (hxc_array_at_const(array, index, &element) != HXC_STATUS_OK) {
      return 1;
    }
    value = *(hxc_test_object *const *)element;
    if ((expected[index] == 0 && value != NULL)
      || (expected[index] != 0
        && (value == NULL || value->identifier != expected[index]))) {
      return 1;
    }
  }
  return 0;
}

static int hxc_test_invalid_contract(const hxc_allocator *allocator) {
  hxc_array array = HXC_ARRAY_INITIALIZER;
  hxc_array_element_ops elements = hxc_test_i32_ops();

  elements.size = 0u;
  HXC_TEST_CHECK(!hxc_array_element_ops_is_valid(&elements));
  HXC_TEST_CHECK(
    hxc_array_init(allocator, elements, &array)
      == HXC_STATUS_INVALID_ARGUMENT
  );
  HXC_TEST_CHECK(hxc_array_dispose(&array) == HXC_STATUS_OK);

  elements = hxc_test_i32_ops();
  elements.copy = hxc_test_ref_copy;
  HXC_TEST_CHECK(!hxc_array_element_ops_is_valid(&elements));
  HXC_TEST_CHECK(
    hxc_array_init(allocator, elements, &array)
      == HXC_STATUS_INVALID_ARGUMENT
  );
  return 0;
}

static int hxc_test_reference_array(
  hxc_test_arena *arena,
  const hxc_allocator *allocator
) {
  static const int after_insert[] = {1, 1, 2, 1, 2, 1};
  static const int after_assign[] = {1, 1, 1, 1, 2, 1};
  static const int after_set_append[] = {1, 1, 1, 1, 2, 1, 1};
  static const int after_shrink[] = {1, 1, 1};
  static const int after_remove[] = {1, 1};
  static const int with_null_defaults[] = {1, 1, 0, 0};
  hxc_test_lifecycle lifecycle = {0};
  hxc_test_object first = {1, 1u};
  hxc_test_object second = {2, 1u};
  hxc_test_object *first_value = &first;
  hxc_test_object *second_value = &second;
  hxc_test_object *null_value = NULL;
  hxc_array array = HXC_ARRAY_INITIALIZER;
  hxc_array_element_ops elements = hxc_test_ref_ops(&lifecycle);
  const void *source = NULL;
  size_t length_before;
  size_t capacity_before;
  size_t reallocations_before;
  void *memory_before;

  HXC_TEST_CHECK(hxc_array_element_ops_is_valid(&elements));
  HXC_TEST_CHECK(
    hxc_array_init(allocator, elements, &array) == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(array.length == 0u && array.capacity == 0u);
  HXC_TEST_CHECK(hxc_array_push_copy(&array, &first_value) == HXC_STATUS_OK);
  HXC_TEST_CHECK(hxc_array_push_copy(&array, &second_value) == HXC_STATUS_OK);
  HXC_TEST_CHECK(hxc_array_push_copy(&array, &first_value) == HXC_STATUS_OK);
  HXC_TEST_CHECK(hxc_array_push_copy(&array, &second_value) == HXC_STATUS_OK);
  HXC_TEST_CHECK(
    hxc_array_at_const(&array, 0u, &source) == HXC_STATUS_OK
  );
  memory_before = array.storage.memory;
  capacity_before = array.capacity;
  arena->force_failure = true;
  HXC_TEST_CHECK(hxc_array_push_copy(&array, source) == HXC_STATUS_OUT_OF_MEMORY);
  arena->force_failure = false;
  HXC_TEST_CHECK(array.length == 4u && array.capacity == capacity_before);
  HXC_TEST_CHECK(array.storage.memory == memory_before);
  HXC_TEST_CHECK(first.references == 3u && second.references == 3u);
  lifecycle.copy_failure_armed = true;
  lifecycle.copies_before_failure = 0u;
  HXC_TEST_CHECK(hxc_array_push_copy(&array, source) == HXC_STATUS_OUT_OF_MEMORY);
  lifecycle.copy_failure_armed = false;
  HXC_TEST_CHECK(array.length == 4u && array.capacity > capacity_before);
  HXC_TEST_CHECK(array.storage.memory != memory_before);
  HXC_TEST_CHECK(first.references == 3u && second.references == 3u);
  /* Exercise successful managed self-aliasing at growth after the failed copy. */
  HXC_TEST_CHECK(hxc_array_resize(&array, array.capacity, &null_value) == HXC_STATUS_OK);
  HXC_TEST_CHECK(hxc_array_at_const(&array, 0u, &source) == HXC_STATUS_OK);
  memory_before = array.storage.memory;
  length_before = array.length;
  HXC_TEST_CHECK(hxc_array_push_copy(&array, source) == HXC_STATUS_OK);
  HXC_TEST_CHECK(array.storage.memory != memory_before);
  HXC_TEST_CHECK(array.length == length_before + 1u);
  HXC_TEST_CHECK(first.references == 4u && second.references == 3u);
  HXC_TEST_CHECK(hxc_array_at_const(&array, length_before, &source) == HXC_STATUS_OK);
  HXC_TEST_CHECK(*(hxc_test_object *const *)source == &first);
  HXC_TEST_CHECK(hxc_array_resize(&array, 4u, NULL) == HXC_STATUS_OK);
  HXC_TEST_CHECK(first.references == 3u && second.references == 3u);
  HXC_TEST_CHECK(hxc_array_at_const(&array, 0u, &source) == HXC_STATUS_OK);
  HXC_TEST_CHECK(hxc_array_push_copy(&array, source) == HXC_STATUS_OK);
  HXC_TEST_CHECK(arena->reallocation_count != 0u);
  HXC_TEST_CHECK(
    hxc_array_at_const(&array, array.length - 1u, &source) == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(
    hxc_array_insert_copy(&array, 1u, source) == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(
    hxc_test_expect_refs(&array, after_insert, 6u) == 0
  );
  HXC_TEST_CHECK(first.references == 5u && second.references == 3u);

  HXC_TEST_CHECK(
    hxc_array_at_const(&array, 0u, &source) == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(hxc_array_set_copy(&array, 2u, source) == HXC_STATUS_OK);
  HXC_TEST_CHECK(hxc_test_expect_refs(&array, after_assign, 6u) == 0);
  HXC_TEST_CHECK(first.references == 6u && second.references == 2u);
  HXC_TEST_CHECK(hxc_array_set_copy(&array, 0u, source) == HXC_STATUS_OK);

  /* A borrowed source stays valid when append has no reason to move storage. */
  memory_before = array.storage.memory;
  reallocations_before = arena->reallocation_count;
  HXC_TEST_CHECK(array.length < array.capacity);
  HXC_TEST_CHECK(hxc_array_push_copy(&array, source) == HXC_STATUS_OK);
  HXC_TEST_CHECK(array.storage.memory == memory_before);
  HXC_TEST_CHECK(arena->reallocation_count == reallocations_before);
  HXC_TEST_CHECK(hxc_test_expect_refs(&array, after_set_append, 7u) == 0);
  HXC_TEST_CHECK(first.references == 7u && second.references == 2u);
  HXC_TEST_CHECK(hxc_array_remove_at(&array, 6u) == HXC_STATUS_OK);
  HXC_TEST_CHECK(first.references == 6u && second.references == 2u);

  /* Haxe assignment at exactly `length` appends through the same typed copy. */
  length_before = array.length;
  HXC_TEST_CHECK(
    hxc_array_set_copy(&array, length_before, source) == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(hxc_test_expect_refs(&array, after_set_append, 7u) == 0);
  HXC_TEST_CHECK(first.references == 7u && second.references == 2u);
  HXC_TEST_CHECK(
    hxc_array_set_copy(&array, array.length + 1u, source)
      == HXC_STATUS_OUT_OF_RANGE
  );
  HXC_TEST_CHECK(hxc_array_remove_at(&array, length_before) == HXC_STATUS_OK);
  HXC_TEST_CHECK(hxc_test_expect_refs(&array, after_assign, 6u) == 0);
  HXC_TEST_CHECK(first.references == 6u && second.references == 2u);
  HXC_TEST_CHECK(
    hxc_array_at_const(&array, 0u, &source) == HXC_STATUS_OK
  );

  lifecycle.copy_failure_armed = true;
  lifecycle.copies_before_failure = 0u;
  HXC_TEST_CHECK(
    hxc_array_set_copy(&array, array.length, source)
      == HXC_STATUS_OUT_OF_MEMORY
  );
  lifecycle.copy_failure_armed = false;
  HXC_TEST_CHECK(hxc_test_expect_refs(&array, after_assign, 6u) == 0);
  HXC_TEST_CHECK(first.references == 6u && second.references == 2u);

  lifecycle.assign_failure = true;
  HXC_TEST_CHECK(
    hxc_array_set_copy(&array, 4u, source) == HXC_STATUS_OUT_OF_MEMORY
  );
  lifecycle.assign_failure = false;
  HXC_TEST_CHECK(hxc_test_expect_refs(&array, after_assign, 6u) == 0);
  HXC_TEST_CHECK(first.references == 6u && second.references == 2u);

  length_before = array.length;
  lifecycle.copy_failure_armed = true;
  lifecycle.copies_before_failure = 0u;
  HXC_TEST_CHECK(
    hxc_array_insert_copy(&array, 2u, source) == HXC_STATUS_OUT_OF_MEMORY
  );
  lifecycle.copy_failure_armed = false;
  HXC_TEST_CHECK(array.length == length_before);
  HXC_TEST_CHECK(hxc_test_expect_refs(&array, after_assign, 6u) == 0);
  HXC_TEST_CHECK(first.references == 6u && second.references == 2u);

  lifecycle.copy_failure_armed = true;
  lifecycle.copies_before_failure = 1u;
  capacity_before = array.capacity;
  HXC_TEST_CHECK(
    hxc_array_resize(&array, 8u, &second_value)
      == HXC_STATUS_OUT_OF_MEMORY
  );
  lifecycle.copy_failure_armed = false;
  HXC_TEST_CHECK(array.length == 6u && array.capacity >= capacity_before);
  HXC_TEST_CHECK(hxc_test_expect_refs(&array, after_assign, 6u) == 0);
  HXC_TEST_CHECK(first.references == 6u && second.references == 2u);

  HXC_TEST_CHECK(
    hxc_array_resize(&array, 8u, &second_value) == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(first.references == 6u && second.references == 4u);
  HXC_TEST_CHECK(hxc_array_resize(&array, 3u, NULL) == HXC_STATUS_OK);
  HXC_TEST_CHECK(hxc_test_expect_refs(&array, after_shrink, 3u) == 0);
  HXC_TEST_CHECK(first.references == 4u && second.references == 1u);
  HXC_TEST_CHECK(hxc_array_remove_at(&array, 1u) == HXC_STATUS_OK);
  HXC_TEST_CHECK(hxc_test_expect_refs(&array, after_remove, 2u) == 0);
  HXC_TEST_CHECK(first.references == 3u && second.references == 1u);

  HXC_TEST_CHECK(
    hxc_array_resize(&array, 4u, &null_value) == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(
    hxc_test_expect_refs(&array, with_null_defaults, 4u) == 0
  );
  HXC_TEST_CHECK(first.references == 3u && second.references == 1u);
  HXC_TEST_CHECK(hxc_array_resize(&array, 2u, NULL) == HXC_STATUS_OK);

  HXC_TEST_CHECK(hxc_array_dispose(&array) == HXC_STATUS_OK);
  HXC_TEST_CHECK(first.references == 1u && second.references == 1u);
  HXC_TEST_CHECK(!lifecycle.invalid_release && !arena->invalid_release);
  hxc_test_drop(&lifecycle, &first);
  hxc_test_drop(&lifecycle, &second);
  HXC_TEST_CHECK(first.references == 0u && second.references == 0u);
  HXC_TEST_CHECK(!lifecycle.invalid_release);
  return 0;
}

static int hxc_test_primitive_array(
  hxc_test_arena *arena,
  const hxc_allocator *allocator,
  hxc_array *out_array
) {
  static const int32_t initial[] = {1, 2, 3, 4};
  static const int32_t after_push[] = {1, 2, 3, 4, 1};
  static const int32_t after_insert[] = {1, 3, 2, 3, 4, 1};
  static const int32_t after_set[] = {1, 3, 1, 3, 4, 1};
  static const int32_t after_remove_four[] = {1, 3, 1, 3, 1};
  static const int32_t before_resize[] = {1, 3, 1, 1};
  static const int32_t final_values[] = {1, 3, 1, 1, 0};
  hxc_array array = HXC_ARRAY_INITIALIZER;
  hxc_array_element_ops elements = hxc_test_i32_ops();
  void *mutable_element = &array;
  const void *source = NULL;
  int32_t zero = 0;
  size_t index;
  size_t length_before;
  size_t capacity_before;
  void *memory_before;

  HXC_TEST_CHECK(
    hxc_array_init(allocator, elements, &array) == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(hxc_array_is_valid(&array));
  HXC_TEST_CHECK(
    hxc_array_at(&array, 0u, &mutable_element) == HXC_STATUS_OUT_OF_RANGE
  );
  HXC_TEST_CHECK(mutable_element == &array);
  for (index = 0u; index < sizeof(initial) / sizeof(initial[0]); index++) {
    HXC_TEST_CHECK(
      hxc_array_push_copy(&array, &initial[index]) == HXC_STATUS_OK
    );
  }
  HXC_TEST_CHECK(hxc_test_expect_i32(&array, initial, 4u) == 0);
  HXC_TEST_CHECK(
    hxc_array_at_const(&array, 0u, &source) == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(hxc_array_push_copy(&array, source) == HXC_STATUS_OK);
  HXC_TEST_CHECK(hxc_test_expect_i32(&array, after_push, 5u) == 0);

  HXC_TEST_CHECK(
    hxc_array_at_const(&array, 2u, &source) == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(
    hxc_array_insert_copy(&array, 1u, source) == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(hxc_test_expect_i32(&array, after_insert, 6u) == 0);
  HXC_TEST_CHECK(
    hxc_array_at_const(&array, array.length - 1u, &source) == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(hxc_array_set_copy(&array, 2u, source) == HXC_STATUS_OK);
  HXC_TEST_CHECK(hxc_test_expect_i32(&array, after_set, 6u) == 0);
  HXC_TEST_CHECK(hxc_array_remove_at(&array, 4u) == HXC_STATUS_OK);
  HXC_TEST_CHECK(
    hxc_test_expect_i32(&array, after_remove_four, 5u) == 0
  );
  HXC_TEST_CHECK(hxc_array_remove_at(&array, 3u) == HXC_STATUS_OK);
  HXC_TEST_CHECK(hxc_test_expect_i32(&array, before_resize, 4u) == 0);

  HXC_TEST_CHECK(hxc_array_resize(&array, 6u, &zero) == HXC_STATUS_OK);
  HXC_TEST_CHECK(hxc_array_resize(&array, 5u, NULL) == HXC_STATUS_OK);
  HXC_TEST_CHECK(hxc_test_expect_i32(&array, final_values, 5u) == 0);

  length_before = array.length;
  capacity_before = array.capacity;
  memory_before = array.storage.memory;
  arena->force_failure = true;
  HXC_TEST_CHECK(
    hxc_array_reserve(&array, capacity_before + 1u)
      == HXC_STATUS_OUT_OF_MEMORY
  );
  arena->force_failure = false;
  HXC_TEST_CHECK(
    array.length == length_before
    && array.capacity == capacity_before
    && array.storage.memory == memory_before
  );
  HXC_TEST_CHECK(hxc_test_expect_i32(&array, final_values, 5u) == 0);
  HXC_TEST_CHECK(
    hxc_array_reserve(&array, (SIZE_MAX / sizeof(int32_t)) + 1u)
      == HXC_STATUS_SIZE_OVERFLOW
  );
  HXC_TEST_CHECK(hxc_test_expect_i32(&array, final_values, 5u) == 0);
  HXC_TEST_CHECK(hxc_array_remove_at(&array, 5u) == HXC_STATUS_OUT_OF_RANGE);
  HXC_TEST_CHECK(hxc_array_move(&array, out_array) == HXC_STATUS_OK);
  HXC_TEST_CHECK(hxc_array_dispose(&array) == HXC_STATUS_OK);
  return 0;
}

/** Prove sparse indexed assignment defaults, alias safety, and rollback. */
static int hxc_test_sparse_set(
  hxc_test_arena *arena,
  const hxc_allocator *allocator
) {
  static const int32_t sparse_values[] = {7, 5, 0, 0, 9};
  static const int sparse_references[] = {1, 0, 0, 2, 0, 1};
  hxc_array primitive = HXC_ARRAY_INITIALIZER;
  hxc_array managed = HXC_ARRAY_INITIALIZER;
  hxc_array failed = HXC_ARRAY_INITIALIZER;
  hxc_test_lifecycle lifecycle = {0};
  hxc_test_object first = {1, 1u};
  hxc_test_object second = {2, 1u};
  hxc_test_object *first_value = &first;
  hxc_test_object *second_value = &second;
  hxc_test_object *null_value = NULL;
  hxc_array_element_ops managed_elements = hxc_test_ref_ops(&lifecycle);
  const void *borrowed_first = NULL;
  int32_t zero = 0;
  int32_t five = 5;
  int32_t seven = 7;
  int32_t nine = 9;

  HXC_TEST_CHECK(
    hxc_array_init(allocator, hxc_test_i32_ops(), &primitive) == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(hxc_array_push_copy(&primitive, &seven) == HXC_STATUS_OK);
  HXC_TEST_CHECK(
    hxc_array_set_grow_copy(&primitive, 4, &nine, &zero) == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(
    hxc_array_set_grow_copy(&primitive, 1, &five, &zero) == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(
    hxc_array_set_grow_copy(&primitive, -1, &nine, &zero)
      == HXC_STATUS_INVALID_ARGUMENT
  );
  HXC_TEST_CHECK(hxc_test_expect_i32(&primitive, sparse_values, 5u) == 0);

  HXC_TEST_CHECK(
    hxc_array_init(allocator, hxc_test_i32_ops(), &failed) == HXC_STATUS_OK
  );
  arena->force_failure = true;
  HXC_TEST_CHECK(
    hxc_array_set_grow_copy(&failed, 4, &nine, &zero)
      == HXC_STATUS_OUT_OF_MEMORY
  );
  arena->force_failure = false;
  HXC_TEST_CHECK(failed.length == 0u);

  HXC_TEST_CHECK(
    hxc_array_init(allocator, managed_elements, &managed) == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(hxc_array_push_copy(&managed, &first_value) == HXC_STATUS_OK);
  HXC_TEST_CHECK(
    hxc_array_set_grow_copy(&managed, 3, &second_value, &null_value)
      == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(
    hxc_array_at_const(&managed, 0u, &borrowed_first) == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(
    hxc_array_set_grow_copy(&managed, 5, borrowed_first, &null_value)
      == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(
    hxc_test_expect_refs(&managed, sparse_references, 6u) == 0
  );
  HXC_TEST_CHECK(first.references == 3u && second.references == 2u);

  lifecycle.copy_failure_armed = true;
  lifecycle.copies_before_failure = 2u;
  HXC_TEST_CHECK(
    hxc_array_set_grow_copy(&managed, 8, &second_value, &null_value)
      == HXC_STATUS_OUT_OF_MEMORY
  );
  lifecycle.copy_failure_armed = false;
  HXC_TEST_CHECK(
    hxc_test_expect_refs(&managed, sparse_references, 6u) == 0
  );
  HXC_TEST_CHECK(first.references == 3u && second.references == 2u);

  HXC_TEST_CHECK(hxc_array_dispose(&managed) == HXC_STATUS_OK);
  HXC_TEST_CHECK(hxc_array_dispose(&failed) == HXC_STATUS_OK);
  HXC_TEST_CHECK(hxc_array_dispose(&primitive) == HXC_STATUS_OK);
  HXC_TEST_CHECK(first.references == 1u && second.references == 1u);
  hxc_test_drop(&lifecycle, &first);
  hxc_test_drop(&lifecycle, &second);
  HXC_TEST_CHECK(first.references == 0u && second.references == 0u);
  HXC_TEST_CHECK(!lifecycle.invalid_release && !arena->invalid_release);
  return 0;
}

/**
 * Prove Array.sort mutation, aliasing, custom order, and ownership behavior.
 *
 * Heap sort swaps the bytes of already-live slots. The managed case records
 * every lifecycle callback and allocation before sorting, then proves none ran:
 * moving an owner is not a logical Haxe copy or destruction.
 */
static int hxc_test_sort(
  hxc_test_arena *arena,
  const hxc_allocator *allocator
) {
  static const int32_t input[] = {5, 1, 3, 1, 4};
  static const int32_t ascending[] = {1, 1, 3, 4, 5};
  static const int32_t descending[] = {5, 4, 3, 1, 1};
  static const int managed_ascending[] = {2, 7, 11};
  hxc_array_ref *values = NULL;
  hxc_array_ref *alias = NULL;
  hxc_array_ref *managed = NULL;
  hxc_test_sort_context sort = {0};
  hxc_test_lifecycle lifecycle = {0};
  hxc_test_object first = {7, 1u};
  hxc_test_object second = {2, 1u};
  hxc_test_object third = {11, 1u};
  hxc_test_object *first_value = &first;
  hxc_test_object *second_value = &second;
  hxc_test_object *third_value = &third;
  hxc_array_element_ops managed_elements = hxc_test_ref_ops(&lifecycle);
  size_t allocation_count;
  size_t copies;
  size_t assignments;
  size_t destructions;
  size_t index;
  int32_t pushed_length = -1;

  HXC_TEST_CHECK(
    hxc_array_ref_create_trivial(
      *allocator,
      sizeof(int32_t),
      HXC_ALIGNOF(int32_t),
      &values
    ) == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(
    hxc_array_ref_sort(values, NULL, &sort) == HXC_STATUS_INVALID_ARGUMENT
  );
  HXC_TEST_CHECK(
    hxc_array_ref_sort(values, hxc_test_compare_i32, &sort) == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(sort.comparisons == 0u);
  HXC_TEST_CHECK(
    hxc_array_ref_push_copy(values, &input[0], &pushed_length)
      == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(
    hxc_array_ref_sort(values, hxc_test_compare_i32, &sort) == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(sort.comparisons == 0u);
  for (index = 1u; index < sizeof(input) / sizeof(input[0]); index++) {
    HXC_TEST_CHECK(
      hxc_array_ref_push_copy(values, &input[index], &pushed_length)
        == HXC_STATUS_OK
    );
  }
  alias = values;
  sort.descending = false;
  sort.comparisons = 0u;
  HXC_TEST_CHECK(
    hxc_array_ref_sort(values, hxc_test_compare_i32, &sort) == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(sort.comparisons != 0u);
  HXC_TEST_CHECK(alias == values);
  HXC_TEST_CHECK(
    hxc_test_expect_i32(&alias->value, ascending, 5u) == 0
  );
  sort.descending = true;
  sort.comparisons = 0u;
  HXC_TEST_CHECK(
    hxc_array_ref_sort(alias, hxc_test_compare_i32, &sort) == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(
    sort.comparisons != 0u
    && hxc_test_expect_i32(&values->value, descending, 5u) == 0
  );
  HXC_TEST_CHECK(hxc_array_ref_release(values) == HXC_STATUS_OK);
  values = NULL;
  alias = NULL;

  HXC_TEST_CHECK(
    hxc_array_ref_create(*allocator, managed_elements, &managed)
      == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(
    hxc_array_ref_push_copy(managed, &first_value, &pushed_length)
      == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(
    hxc_array_ref_push_copy(managed, &second_value, &pushed_length)
      == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(
    hxc_array_ref_push_copy(managed, &third_value, &pushed_length)
      == HXC_STATUS_OK
  );
  allocation_count = arena->allocation_count;
  copies = lifecycle.copies;
  assignments = lifecycle.assignments;
  destructions = lifecycle.destructions;
  sort.descending = false;
  sort.comparisons = 0u;
  HXC_TEST_CHECK(
    hxc_array_ref_sort(managed, hxc_test_compare_ref, &sort)
      == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(
    sort.comparisons != 0u
    && hxc_test_expect_refs(&managed->value, managed_ascending, 3u) == 0
  );
  HXC_TEST_CHECK(
    arena->allocation_count == allocation_count
    && lifecycle.copies == copies
    && lifecycle.assignments == assignments
    && lifecycle.destructions == destructions
    && first.references == 2u
    && second.references == 2u
    && third.references == 2u
  );
  HXC_TEST_CHECK(hxc_array_ref_release(managed) == HXC_STATUS_OK);
  managed = NULL;
  HXC_TEST_CHECK(
    first.references == 1u
    && second.references == 1u
    && third.references == 1u
  );
  hxc_test_drop(&lifecycle, &first);
  hxc_test_drop(&lifecycle, &second);
  hxc_test_drop(&lifecycle, &third);
  HXC_TEST_CHECK(
    first.references == 0u
    && second.references == 0u
    && third.references == 0u
    && !lifecycle.invalid_release
    && !arena->invalid_release
  );
  return 0;
}

/**
 * Prove that Array.pop transfers one existing element owner.
 *
 * The primitive case checks empty results and shared identity. The managed
 * case records every lifecycle callback around the pop: removing the final
 * element must not copy, retain, assign, or destroy it. The caller receives
 * that exact owner and destroys it once after use.
 */
static int hxc_test_pop(
  hxc_test_arena *arena,
  const hxc_allocator *allocator
) {
  hxc_array_ref *values = NULL;
  hxc_array_ref *alias = NULL;
  hxc_array_ref *managed = NULL;
  hxc_test_lifecycle lifecycle = {0};
  hxc_test_object first = {17, 1u};
  hxc_test_object second = {23, 1u};
  hxc_test_object *first_value = &first;
  hxc_test_object *second_value = &second;
  hxc_test_object *managed_output = NULL;
  hxc_array_element_ops managed_elements = hxc_test_ref_ops(&lifecycle);
  int32_t seven = 7;
  int32_t eleven = 11;
  int32_t output = -1;
  int32_t pushed_length = -1;
  bool present = true;
  size_t copies;
  size_t assignments;
  size_t destructions;
  void *live_slot = NULL;

  HXC_TEST_CHECK(
    hxc_array_ref_pop_move(NULL, &output, &present)
      == HXC_STATUS_INVALID_ARGUMENT
  );
  HXC_TEST_CHECK(output == -1 && present);
  HXC_TEST_CHECK(
    hxc_array_ref_create_trivial(
      *allocator,
      sizeof(int32_t),
      HXC_ALIGNOF(int32_t),
      &values
    ) == HXC_STATUS_OK
  );
  alias = values;
  HXC_TEST_CHECK(
    hxc_array_ref_pop_move(values, &output, &present) == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(output == -1 && !present && alias->value.length == 0u);
  HXC_TEST_CHECK(
    hxc_array_ref_push_copy(values, &seven, &pushed_length)
      == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(
    hxc_array_ref_push_copy(values, &eleven, &pushed_length)
      == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(
    hxc_array_at(&values->value, 1u, &live_slot) == HXC_STATUS_OK
  );
  present = false;
  HXC_TEST_CHECK(
    hxc_array_ref_pop_move(values, live_slot, &present)
      == HXC_STATUS_INVALID_ARGUMENT
  );
  HXC_TEST_CHECK(!present && alias->value.length == 2u);
  HXC_TEST_CHECK(
    hxc_array_ref_pop_move(values, &output, &present) == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(output == 11 && present && alias->value.length == 1u);
  output = -1;
  present = false;
  HXC_TEST_CHECK(
    hxc_array_ref_pop_move(alias, &output, &present) == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(output == 7 && present && values->value.length == 0u);
  output = -1;
  present = true;
  HXC_TEST_CHECK(
    hxc_array_ref_pop_move(alias, &output, &present) == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(output == -1 && !present);
  HXC_TEST_CHECK(hxc_array_ref_release(values) == HXC_STATUS_OK);
  values = NULL;
  alias = NULL;

  HXC_TEST_CHECK(
    hxc_array_ref_create(*allocator, managed_elements, &managed)
      == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(
    hxc_array_ref_push_copy(managed, &first_value, &pushed_length)
      == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(
    hxc_array_ref_push_copy(managed, &second_value, &pushed_length)
      == HXC_STATUS_OK
  );
  copies = lifecycle.copies;
  assignments = lifecycle.assignments;
  destructions = lifecycle.destructions;
  /*
   * A pointer element carries its own absent value, so generated code may omit
   * a separate presence output. It initializes managed_output to NULL; a
   * successful non-empty pop replaces it with the moved owner.
   */
  HXC_TEST_CHECK(
    hxc_array_ref_pop_move(managed, &managed_output, NULL)
      == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(
    managed_output == &second
    && managed->value.length == 1u
    && lifecycle.copies == copies
    && lifecycle.assignments == assignments
    && lifecycle.destructions == destructions
    && first.references == 2u
    && second.references == 2u
  );
  HXC_TEST_CHECK(hxc_array_ref_release(managed) == HXC_STATUS_OK);
  managed = NULL;
  HXC_TEST_CHECK(
    first.references == 1u
    && second.references == 2u
    && lifecycle.destructions == destructions + 1u
  );
  managed_elements.destroy(managed_elements.context, &managed_output);
  HXC_TEST_CHECK(
    managed_output == NULL
    && second.references == 1u
    && lifecycle.destructions == destructions + 2u
  );
  hxc_test_drop(&lifecycle, &first);
  hxc_test_drop(&lifecycle, &second);
  HXC_TEST_CHECK(
    first.references == 0u
    && second.references == 0u
    && !lifecycle.invalid_release
    && !arena->invalid_release
  );
  return 0;
}

/**
 * Prove that Array.shift transfers the first owner and preserves suffix order.
 *
 * The primitive case also observes the mutation through an alias. The managed
 * case freezes allocation and lifecycle counters around the operation:
 * relocating the suffix must move representation bytes, not retain, copy,
 * assign, destroy, or allocate logical elements.
 */
static int hxc_test_shift(
  hxc_test_arena *arena,
  const hxc_allocator *allocator
) {
  hxc_array_ref *values = NULL;
  hxc_array_ref *alias = NULL;
  hxc_array_ref *managed = NULL;
  hxc_test_lifecycle lifecycle = {0};
  hxc_test_object first = {31, 1u};
  hxc_test_object second = {37, 1u};
  hxc_test_object *first_value = &first;
  hxc_test_object *second_value = &second;
  hxc_test_object *managed_output = NULL;
  hxc_array_element_ops managed_elements = hxc_test_ref_ops(&lifecycle);
  const void *remaining = NULL;
  int32_t seven = 7;
  int32_t eleven = 11;
  int32_t thirteen = 13;
  int32_t output = -1;
  int32_t pushed_length = -1;
  bool present = true;
  size_t allocations;
  size_t reallocations;
  size_t copies;
  size_t assignments;
  size_t destructions;
  void *live_slot = NULL;

  HXC_TEST_CHECK(
    hxc_array_shift_move(NULL, &output, &present)
      == HXC_STATUS_INVALID_ARGUMENT
  );
  HXC_TEST_CHECK(
    hxc_array_ref_shift_move(NULL, &output, &present)
      == HXC_STATUS_INVALID_ARGUMENT
  );
  HXC_TEST_CHECK(output == -1 && present);
  HXC_TEST_CHECK(
    hxc_array_ref_create_trivial(
      *allocator,
      sizeof(int32_t),
      HXC_ALIGNOF(int32_t),
      &values
    ) == HXC_STATUS_OK
  );
  alias = values;
  HXC_TEST_CHECK(
    hxc_array_ref_shift_move(values, &output, &present) == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(output == -1 && !present && alias->value.length == 0u);
  HXC_TEST_CHECK(
    hxc_array_ref_push_copy(values, &seven, &pushed_length)
      == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(
    hxc_array_ref_push_copy(values, &eleven, &pushed_length)
      == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(
    hxc_array_ref_push_copy(values, &thirteen, &pushed_length)
      == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(
    hxc_array_at(&values->value, 0u, &live_slot) == HXC_STATUS_OK
  );
  present = false;
  HXC_TEST_CHECK(
    hxc_array_ref_shift_move(values, live_slot, &present)
      == HXC_STATUS_INVALID_ARGUMENT
  );
  HXC_TEST_CHECK(!present && alias->value.length == 3u);
  HXC_TEST_CHECK(
    hxc_array_ref_shift_move(values, &output, &present) == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(output == 7 && present && alias->value.length == 2u);
  HXC_TEST_CHECK(
    hxc_array_at_const(&alias->value, 0u, &remaining) == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(*(const int32_t *)remaining == 11);
  output = -1;
  HXC_TEST_CHECK(
    hxc_array_ref_shift_move(alias, &output, &present) == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(output == 11 && present && values->value.length == 1u);
  output = -1;
  HXC_TEST_CHECK(
    hxc_array_ref_shift_move(alias, &output, &present) == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(output == 13 && present && values->value.length == 0u);
  output = -1;
  present = true;
  HXC_TEST_CHECK(
    hxc_array_ref_shift_move(alias, &output, &present) == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(output == -1 && !present);
  HXC_TEST_CHECK(hxc_array_ref_release(values) == HXC_STATUS_OK);
  values = NULL;
  alias = NULL;

  HXC_TEST_CHECK(
    hxc_array_ref_create(*allocator, managed_elements, &managed)
      == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(
    hxc_array_ref_push_copy(managed, &first_value, &pushed_length)
      == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(
    hxc_array_ref_push_copy(managed, &second_value, &pushed_length)
      == HXC_STATUS_OK
  );
  allocations = arena->allocation_count;
  reallocations = arena->reallocation_count;
  copies = lifecycle.copies;
  assignments = lifecycle.assignments;
  destructions = lifecycle.destructions;
  HXC_TEST_CHECK(
    hxc_array_ref_shift_move(managed, &managed_output, NULL)
      == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(
    managed_output == &first
    && managed->value.length == 1u
    && lifecycle.copies == copies
    && lifecycle.assignments == assignments
    && lifecycle.destructions == destructions
    && arena->allocation_count == allocations
    && arena->reallocation_count == reallocations
    && first.references == 2u
    && second.references == 2u
  );
  HXC_TEST_CHECK(
    hxc_array_at_const(&managed->value, 0u, &remaining) == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(*(hxc_test_object *const *)remaining == &second);
  HXC_TEST_CHECK(hxc_array_ref_release(managed) == HXC_STATUS_OK);
  managed = NULL;
  HXC_TEST_CHECK(
    first.references == 2u
    && second.references == 1u
    && lifecycle.destructions == destructions + 1u
  );
  managed_elements.destroy(managed_elements.context, &managed_output);
  HXC_TEST_CHECK(
    managed_output == NULL
    && first.references == 1u
    && lifecycle.destructions == destructions + 2u
  );
  hxc_test_drop(&lifecycle, &first);
  hxc_test_drop(&lifecycle, &second);
  HXC_TEST_CHECK(
    first.references == 0u
    && second.references == 0u
    && !lifecycle.invalid_release
    && !arena->invalid_release
  );
  return 0;
}

/** Exercise the shared identity wrapper selected by generated Haxe Array<T>. */
static int hxc_test_shared_array(
  hxc_test_arena *arena,
  const hxc_allocator *allocator
) {
  hxc_array_ref *array = NULL;
  hxc_array_ref *array_copy = NULL;
  hxc_array_ref *managed = NULL;
  hxc_array_ref *managed_copy = NULL;
  hxc_array_ref embedded = {0};
  hxc_test_lifecycle lifecycle = {0};
  hxc_test_object first_object = {7, 1u};
  hxc_test_object second_object = {11, 1u};
  hxc_test_object *first_object_value = &first_object;
  hxc_test_object *second_object_value = &second_object;
  hxc_test_object *managed_output = NULL;
  hxc_array_element_ops managed_elements = hxc_test_ref_ops(&lifecycle);
  hxc_array_element_ops trivial_elements = {
    sizeof(int32_t), HXC_ALIGNOF(int32_t), NULL, NULL, NULL, NULL
  };
  int32_t first = 7;
  int32_t second = 11;
  int32_t output = -1;
  int32_t copy_output = -1;
  int32_t length = -1;
  int32_t pushed_length = -1;

  /*
   * A collector owns the outer object, so its finalizer must release only the
   * backing allocation. The same operation is safe on a zeroed object, which
   * covers collection after allocation but before initialization completes.
   */
  HXC_TEST_CHECK(
    hxc_array_ref_dispose_in_place(&embedded) == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(
    hxc_array_ref_init_in_place(*allocator, trivial_elements, &embedded)
      == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(hxc_array_ref_is_valid(&embedded));
  HXC_TEST_CHECK(
    hxc_array_ref_init_in_place(*allocator, trivial_elements, &embedded)
      == HXC_STATUS_INVALID_ARGUMENT
  );
  HXC_TEST_CHECK(
    hxc_array_ref_push_copy(&embedded, &first, &pushed_length)
      == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(pushed_length == 1);
  HXC_TEST_CHECK(
    hxc_array_ref_dispose_in_place(&embedded) == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(
    hxc_array_ref_dispose_in_place(&embedded) == HXC_STATUS_OK
  );

  /*
   * Explicit Haxe Null<Array<T>> reuses the Array pointer carrier. Lifecycle
   * calls therefore accept NULL as an absent owner and leave it unchanged;
   * malformed non-null pointers remain errors.
   */
  HXC_TEST_CHECK(hxc_array_ref_retain(NULL) == HXC_STATUS_OK);
  HXC_TEST_CHECK(hxc_array_ref_release(NULL) == HXC_STATUS_OK);

  HXC_TEST_CHECK(
    hxc_array_ref_create_trivial(
      *allocator,
      sizeof(int32_t),
      HXC_ALIGNOF(int32_t),
      &array
    ) == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(array != NULL && hxc_array_ref_is_valid(array));
  HXC_TEST_CHECK(array->references == 1u);
  HXC_TEST_CHECK(
    hxc_array_ref_push_copy(array, &first, &pushed_length) == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(pushed_length == 1);
  HXC_TEST_CHECK(hxc_array_ref_retain(array) == HXC_STATUS_OK);
  HXC_TEST_CHECK(array->references == 2u);
  HXC_TEST_CHECK(hxc_array_ref_length(array, &length) == HXC_STATUS_OK);
  HXC_TEST_CHECK(length == 1);
  HXC_TEST_CHECK(hxc_array_ref_get_copy(array, 0u, &output) == HXC_STATUS_OK);
  HXC_TEST_CHECK(output == first);
  HXC_TEST_CHECK(hxc_array_ref_set_copy(array, 0u, &second) == HXC_STATUS_OK);
  HXC_TEST_CHECK(hxc_array_ref_get_copy(array, 0u, &output) == HXC_STATUS_OK);
  HXC_TEST_CHECK(output == second);
  HXC_TEST_CHECK(
    hxc_array_ref_copy_in_place(array, &embedded) == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(hxc_array_ref_copy(array, &array_copy) == HXC_STATUS_OK);
  HXC_TEST_CHECK(
    array_copy != NULL
    && array_copy != array
    && array_copy->value.storage.memory != array->value.storage.memory
  );
  HXC_TEST_CHECK(
    hxc_array_ref_set_copy(array_copy, 0u, &first) == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(
    hxc_array_ref_get_copy(array, 0u, &output) == HXC_STATUS_OK
    && output == second
  );
  HXC_TEST_CHECK(
    hxc_array_ref_get_copy(array_copy, 0u, &copy_output) == HXC_STATUS_OK
    && copy_output == first
  );
  HXC_TEST_CHECK(
    hxc_array_ref_get_copy(&embedded, 0u, &copy_output) == HXC_STATUS_OK
    && copy_output == second
  );
  HXC_TEST_CHECK(hxc_array_ref_dispose_in_place(&embedded) == HXC_STATUS_OK);
  HXC_TEST_CHECK(hxc_array_ref_release(array_copy) == HXC_STATUS_OK);
  array_copy = NULL;
  output = -1;
  HXC_TEST_CHECK(
    hxc_array_ref_get_copy(array, 1u, &output) == HXC_STATUS_OUT_OF_RANGE
  );
  HXC_TEST_CHECK(output == -1);
  HXC_TEST_CHECK(hxc_array_ref_release(array) == HXC_STATUS_OK);
  HXC_TEST_CHECK(array->references == 1u && hxc_array_ref_is_valid(array));
  HXC_TEST_CHECK(hxc_array_ref_release(array) == HXC_STATUS_OK);
  HXC_TEST_CHECK(!arena->invalid_release);

  /*
   * The shared wrapper must use the same typed lifecycle as the low-level
   * owner. In particular, get_copy constructs a new live value for its caller;
   * the caller destroys that copy after use instead of borrowing array storage.
   */
  HXC_TEST_CHECK(
    hxc_array_ref_create(*allocator, managed_elements, &managed)
      == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(
    hxc_array_ref_push_copy(managed, &first_object_value, &pushed_length)
      == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(first_object.references == 2u && pushed_length == 1);
  HXC_TEST_CHECK(
    hxc_array_ref_push_copy(managed, &second_object_value, &pushed_length)
      == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(
    first_object.references == 2u
    && second_object.references == 2u
    && pushed_length == 2
  );
  HXC_TEST_CHECK(
    hxc_array_ref_copy(managed, &managed_copy) == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(
    managed_copy != NULL
    && managed_copy != managed
    && first_object.references == 3u
    && second_object.references == 3u
  );
  HXC_TEST_CHECK(hxc_array_ref_release(managed_copy) == HXC_STATUS_OK);
  managed_copy = NULL;
  HXC_TEST_CHECK(
    first_object.references == 2u && second_object.references == 2u
  );

  /*
   * Fail on the second element copy. The first destination retain must be
   * rolled back, all clone allocations must be released, and the source must
   * remain unchanged.
   */
  lifecycle.copy_failure_armed = true;
  lifecycle.copies_before_failure = 1u;
  HXC_TEST_CHECK(
    hxc_array_ref_copy(managed, &managed_copy) == HXC_STATUS_OUT_OF_MEMORY
  );
  lifecycle.copy_failure_armed = false;
  HXC_TEST_CHECK(
    managed_copy == NULL
    && first_object.references == 2u
    && second_object.references == 2u
    && managed->value.length == 2u
  );

  /* An outer-allocation failure must likewise leave no partial result. */
  arena->force_failure = true;
  HXC_TEST_CHECK(
    hxc_array_ref_copy(managed, &managed_copy) == HXC_STATUS_OUT_OF_MEMORY
  );
  arena->force_failure = false;
  HXC_TEST_CHECK(managed_copy == NULL && managed->value.length == 2u);

  /* Returned splice copies before mutation, so copy failure is source-atomic. */
  HXC_TEST_CHECK(
    hxc_array_ref_create(*allocator, managed_elements, &managed_copy)
      == HXC_STATUS_OK
  );
  lifecycle.copy_failure_armed = true;
  lifecycle.copies_before_failure = 0u;
  HXC_TEST_CHECK(
    hxc_array_ref_splice_one_copy(managed, 0, managed_copy)
      == HXC_STATUS_OUT_OF_MEMORY
  );
  lifecycle.copy_failure_armed = false;
  HXC_TEST_CHECK(
    managed->value.length == 2u
    && managed_copy->value.length == 0u
    && first_object.references == 2u
    && second_object.references == 2u
  );
  HXC_TEST_CHECK(hxc_array_ref_release(managed_copy) == HXC_STATUS_OK);
  managed_copy = NULL;

  HXC_TEST_CHECK(
    hxc_array_ref_get_copy(managed, 0u, &managed_output) == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(
    managed_output == &first_object && first_object.references == 3u
  );
  managed_elements.destroy(managed_elements.context, &managed_output);
  HXC_TEST_CHECK(first_object.references == 2u);
  HXC_TEST_CHECK(
    hxc_array_ref_set_copy(managed, 0u, &second_object_value)
      == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(
    first_object.references == 1u && second_object.references == 3u
  );
  HXC_TEST_CHECK(hxc_array_ref_release(managed) == HXC_STATUS_OK);
  HXC_TEST_CHECK(
    first_object.references == 1u && second_object.references == 1u
  );
  hxc_test_drop(&lifecycle, &first_object);
  hxc_test_drop(&lifecycle, &second_object);
  HXC_TEST_CHECK(
    first_object.references == 0u && second_object.references == 0u
  );
  HXC_TEST_CHECK(!lifecycle.invalid_release && !arena->invalid_release);
  return 0;
}

/**
 * Prove live Array cursor mutation, aliasing, pair layout, and ownership.
 *
 * Value and key/value cursors retain the source Array instead of snapshotting
 * it. Managed next() calls copy one exact owner and advance only after that
 * copy succeeds, so an allocation-style lifecycle failure is retryable.
 */
static int hxc_test_array_iterators(
  hxc_test_arena *arena,
  const hxc_allocator *allocator
) {
  hxc_array_ref *values = NULL;
  hxc_array_ref *managed = NULL;
  hxc_iterator_ref *iterator = NULL;
  hxc_iterator_ref *alias = NULL;
  hxc_iterator_ref *pairs = NULL;
  hxc_iterator_ref *failed = NULL;
  hxc_test_lifecycle lifecycle = {0};
  hxc_test_object first = {41, 1u};
  hxc_test_object second = {43, 1u};
  hxc_test_object *first_value = &first;
  hxc_test_object *second_value = &second;
  hxc_test_object *first_output = NULL;
  hxc_test_object *second_output = NULL;
  hxc_array_element_ops managed_elements = hxc_test_ref_ops(&lifecycle);
  hxc_test_array_pair pair = {0};
  int32_t two = 2;
  int32_t three = 3;
  int32_t five = 5;
  int32_t output = -1;
  int32_t pushed_length = -1;
  bool has_next = true;
  size_t references_before;

  HXC_TEST_CHECK(
    hxc_array_ref_create_trivial(
      *allocator,
      sizeof(int32_t),
      HXC_ALIGNOF(int32_t),
      &values
    ) == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(
    hxc_iterator_ref_create_array_values(values, &iterator) == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(values->references == 2u);
  alias = iterator;
  HXC_TEST_CHECK(hxc_iterator_ref_retain(alias) == HXC_STATUS_OK);
  HXC_TEST_CHECK(
    hxc_iterator_ref_has_next(iterator, &has_next) == HXC_STATUS_OK
    && !has_next
  );

  /* Appends after construction remain visible through either alias. */
  HXC_TEST_CHECK(
    hxc_array_ref_push_copy(values, &two, &pushed_length) == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(
    hxc_iterator_ref_has_next(alias, &has_next) == HXC_STATUS_OK && has_next
  );
  HXC_TEST_CHECK(
    hxc_iterator_ref_next_move(alias, &output) == HXC_STATUS_OK && output == 2
  );
  HXC_TEST_CHECK(
    hxc_array_ref_push_copy(values, &three, &pushed_length) == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(
    hxc_array_ref_push_copy(values, &five, &pushed_length) == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(
    hxc_iterator_ref_next_move(iterator, &output) == HXC_STATUS_OK
    && output == 3
  );

  /* Shrinking below the shared cursor stops both aliases immediately. */
  HXC_TEST_CHECK(
    hxc_array_resize(&values->value, 2u, NULL) == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(
    hxc_iterator_ref_has_next(alias, &has_next) == HXC_STATUS_OK
    && !has_next
  );
  HXC_TEST_CHECK(
    hxc_iterator_ref_next_move(iterator, &output)
      == HXC_STATUS_INVALID_ARGUMENT
  );
  HXC_TEST_CHECK(hxc_iterator_ref_release(alias) == HXC_STATUS_OK);
  /* The exception runtime passes the address of the variable. */
  HXC_TEST_CHECK(hxc_iterator_ref_release_slot(NULL) == HXC_STATUS_INVALID_ARGUMENT);
  HXC_TEST_CHECK(hxc_iterator_ref_release_slot(&iterator) == HXC_STATUS_OK && iterator == NULL);
  HXC_TEST_CHECK(hxc_iterator_ref_release_slot(&iterator) == HXC_STATUS_OK);
  iterator = NULL;
  alias = NULL;
  HXC_TEST_CHECK(values->references == 1u);

  HXC_TEST_CHECK(
    hxc_iterator_ref_create_array_pairs(
      values,
      sizeof(hxc_test_array_pair),
      HXC_ALIGNOF(hxc_test_array_pair),
      offsetof(hxc_test_array_pair, key),
      offsetof(hxc_test_array_pair, value),
      &pairs
    ) == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(
    hxc_iterator_ref_next_move(pairs, &pair) == HXC_STATUS_OK
    && pair.key == 0
    && pair.value == 2
  );
  HXC_TEST_CHECK(hxc_iterator_ref_release(pairs) == HXC_STATUS_OK);
  pairs = NULL;

  /* Overlapping fields are rejected before an element can be copied. */
  HXC_TEST_CHECK(
    hxc_iterator_ref_create_array_pairs(
      values,
      sizeof(int32_t),
      HXC_ALIGNOF(int32_t),
      0u,
      0u,
      &pairs
    ) == HXC_STATUS_INVALID_ARGUMENT
    && pairs == NULL
  );

  /* A failed iterator allocation neither publishes nor retains the Array. */
  references_before = values->references;
  arena->force_failure = true;
  HXC_TEST_CHECK(
    hxc_iterator_ref_create_array_values(values, &failed)
      == HXC_STATUS_OUT_OF_MEMORY
  );
  arena->force_failure = false;
  HXC_TEST_CHECK(failed == NULL && values->references == references_before);
  HXC_TEST_CHECK(hxc_array_ref_release(values) == HXC_STATUS_OK);
  values = NULL;

  HXC_TEST_CHECK(
    hxc_array_ref_create(*allocator, managed_elements, &managed)
      == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(
    hxc_array_ref_push_copy(managed, &first_value, &pushed_length)
      == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(
    hxc_array_ref_push_copy(managed, &second_value, &pushed_length)
      == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(
    hxc_iterator_ref_create_array_values(managed, &iterator) == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(
    hxc_iterator_ref_next_move(iterator, &first_output) == HXC_STATUS_OK
    && first_output == &first
    && first.references == 3u
  );
  lifecycle.copy_failure_armed = true;
  lifecycle.copies_before_failure = 0u;
  HXC_TEST_CHECK(
    hxc_iterator_ref_next_move(iterator, &second_output)
      == HXC_STATUS_OUT_OF_MEMORY
    && second_output == NULL
  );
  lifecycle.copy_failure_armed = false;
  HXC_TEST_CHECK(
    hxc_iterator_ref_next_move(iterator, &second_output) == HXC_STATUS_OK
    && second_output == &second
    && second.references == 3u
  );
  HXC_TEST_CHECK(hxc_iterator_ref_release(iterator) == HXC_STATUS_OK);
  iterator = NULL;
  HXC_TEST_CHECK(hxc_array_ref_release(managed) == HXC_STATUS_OK);
  managed = NULL;
  managed_elements.destroy(managed_elements.context, &second_output);
  managed_elements.destroy(managed_elements.context, &first_output);
  hxc_test_drop(&lifecycle, &first);
  hxc_test_drop(&lifecycle, &second);
  HXC_TEST_CHECK(
    first.references == 0u
    && second.references == 0u
    && !lifecycle.invalid_release
    && !arena->invalid_release
  );
  return 0;
}

/** Prove arbitrary splice ranges and exact static-target resize defaults. */
static int hxc_test_array_ranges(
  hxc_test_arena *arena,
  const hxc_allocator *allocator
) {
  static const int32_t initial[] = {1, 2, 3, 4, 5};
  static const int32_t removed_expected[] = {2, 3, 4};
  static const int32_t source_expected[] = {1, 5};
  static const int32_t resized_expected[] = {1, 5, 0, 0};
  static const int managed_source_expected[] = {51, 53, 55};
  static const int managed_removed_expected[] = {53, 55};
  hxc_array_ref *values = NULL;
  hxc_array_ref *removed = NULL;
  hxc_array_ref *managed = NULL;
  hxc_array_ref *managed_removed = NULL;
  hxc_test_lifecycle lifecycle = {0};
  hxc_test_object first = {51, 1u};
  hxc_test_object second = {53, 1u};
  hxc_test_object third = {55, 1u};
  hxc_test_object *first_value = &first;
  hxc_test_object *second_value = &second;
  hxc_test_object *third_value = &third;
  hxc_test_object *null_value = NULL;
  hxc_array_element_ops managed_elements = hxc_test_ref_ops(&lifecycle);
  int32_t zero = 0;
  int32_t pushed_length = -1;
  size_t index;

  HXC_TEST_CHECK(
    hxc_array_ref_create_trivial(
      *allocator,
      sizeof(int32_t),
      HXC_ALIGNOF(int32_t),
      &values
    ) == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(
    hxc_array_ref_create_trivial(
      *allocator,
      sizeof(int32_t),
      HXC_ALIGNOF(int32_t),
      &removed
    ) == HXC_STATUS_OK
  );
  for (index = 0u; index < sizeof(initial) / sizeof(initial[0]); index++) {
    HXC_TEST_CHECK(
      hxc_array_ref_push_copy(values, &initial[index], &pushed_length)
        == HXC_STATUS_OK
    );
  }
  HXC_TEST_CHECK(
    hxc_array_ref_splice_copy(values, -4, 3, removed) == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(
    hxc_test_expect_i32(&removed->value, removed_expected, 3u) == 0
    && hxc_test_expect_i32(&values->value, source_expected, 2u) == 0
  );
  HXC_TEST_CHECK(
    hxc_array_ref_resize_default(values, 4, &zero) == HXC_STATUS_OK
    && hxc_test_expect_i32(&values->value, resized_expected, 4u) == 0
  );
  HXC_TEST_CHECK(
    hxc_array_ref_resize_default(values, -1, &zero)
      == HXC_STATUS_INVALID_ARGUMENT
  );
  HXC_TEST_CHECK(
    hxc_array_ref_splice_discard(values, 1, 99) == HXC_STATUS_OK
    && values->value.length == 1u
  );
  HXC_TEST_CHECK(hxc_array_ref_release(removed) == HXC_STATUS_OK);
  HXC_TEST_CHECK(hxc_array_ref_release(values) == HXC_STATUS_OK);
  removed = NULL;
  values = NULL;

  HXC_TEST_CHECK(
    hxc_array_ref_create(*allocator, managed_elements, &managed)
      == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(
    hxc_array_ref_create(*allocator, managed_elements, &managed_removed)
      == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(
    hxc_array_ref_push_copy(managed, &first_value, &pushed_length)
      == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(
    hxc_array_ref_push_copy(managed, &second_value, &pushed_length)
      == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(
    hxc_array_ref_push_copy(managed, &third_value, &pushed_length)
      == HXC_STATUS_OK
  );
  lifecycle.copy_failure_armed = true;
  lifecycle.copies_before_failure = 1u;
  HXC_TEST_CHECK(
    hxc_array_ref_splice_copy(managed, 0, 3, managed_removed)
      == HXC_STATUS_OUT_OF_MEMORY
  );
  lifecycle.copy_failure_armed = false;
  HXC_TEST_CHECK(
    managed_removed->value.length == 0u
    && hxc_test_expect_refs(&managed->value, managed_source_expected, 3u) == 0
    && first.references == 2u
    && second.references == 2u
    && third.references == 2u
  );
  HXC_TEST_CHECK(
    hxc_array_ref_splice_copy(managed, 1, 2, managed_removed)
      == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(
    managed->value.length == 1u
    && hxc_test_expect_refs(
      &managed_removed->value,
      managed_removed_expected,
      2u
    ) == 0
    && first.references == 2u
    && second.references == 2u
    && third.references == 2u
  );
  HXC_TEST_CHECK(
    hxc_array_ref_resize_default(managed, 3, &null_value) == HXC_STATUS_OK
    && managed->value.length == 3u
    && first.references == 2u
  );
  HXC_TEST_CHECK(
    hxc_array_ref_resize_default(managed, 1, NULL) == HXC_STATUS_OK
  );
  HXC_TEST_CHECK(hxc_array_ref_release(managed) == HXC_STATUS_OK);
  HXC_TEST_CHECK(hxc_array_ref_release(managed_removed) == HXC_STATUS_OK);
  managed = NULL;
  managed_removed = NULL;
  hxc_test_drop(&lifecycle, &first);
  hxc_test_drop(&lifecycle, &second);
  hxc_test_drop(&lifecycle, &third);
  HXC_TEST_CHECK(
    first.references == 0u
    && second.references == 0u
    && third.references == 0u
    && !lifecycle.invalid_release
    && !arena->invalid_release
  );
  return 0;
}

int main(void) {
  hxc_test_arena arena = {0};
  hxc_allocator allocator = hxc_test_allocator(&arena);
  hxc_array values = HXC_ARRAY_INITIALIZER;
  const void *element = NULL;
  size_t index;

  HXC_TEST_CHECK(hxc_allocator_is_valid(&allocator));
  HXC_TEST_CHECK(hxc_test_invalid_contract(&allocator) == 0);
  HXC_TEST_CHECK(hxc_test_reference_array(&arena, &allocator) == 0);
  HXC_TEST_CHECK(hxc_test_primitive_array(&arena, &allocator, &values) == 0);
  HXC_TEST_CHECK(hxc_test_sparse_set(&arena, &allocator) == 0);
  HXC_TEST_CHECK(hxc_array_is_valid(&values));
  HXC_TEST_CHECK(!arena.invalid_release);

  (void)printf("%zu:", values.length);
  for (index = 0u; index < values.length; index++) {
    HXC_TEST_CHECK(
      hxc_array_at_const(&values, index, &element) == HXC_STATUS_OK
    );
    if (index != 0u) {
      (void)putchar(',');
    }
    (void)printf("%" PRId32, *(const int32_t *)element);
  }
  (void)putchar('\n');
  HXC_TEST_CHECK(hxc_array_dispose(&values) == HXC_STATUS_OK);

  HXC_TEST_CHECK(hxc_test_sort(&arena, &allocator) == 0);
  HXC_TEST_CHECK(hxc_test_pop(&arena, &allocator) == 0);
  HXC_TEST_CHECK(hxc_test_shift(&arena, &allocator) == 0);
  HXC_TEST_CHECK(hxc_test_shared_array(&arena, &allocator) == 0);
  HXC_TEST_CHECK(hxc_test_array_iterators(&arena, &allocator) == 0);
  HXC_TEST_CHECK(hxc_test_array_ranges(&arena, &allocator) == 0);
  HXC_TEST_CHECK(!arena.invalid_release);
  HXC_TEST_CHECK(arena.allocation_count == arena.release_count);
  for (index = 0u; index < HXC_TEST_BANK_COUNT; index++) {
    HXC_TEST_CHECK(!arena.used[index]);
  }
  return 0;
}
