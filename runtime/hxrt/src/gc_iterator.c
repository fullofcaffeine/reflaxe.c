/*
 * Implementation of feature `gc-iterator`.
 *
 * The plain iterator owns the cursor and the root slot. This file supplies the
 * collector callbacks, so programs without a collector do not link it.
 */
#include "hxrt/gc_iterator.h"

/** One root table and the allocator that must free it. */
typedef struct hxc_gc_iterator_roots {
  hxc_allocator allocator;
  hxc_gc_root_table table;
} hxc_gc_iterator_roots;

typedef struct hxc_gc_iterator_context {
  hxc_gc *collector;
  hxc_allocator allocator;
} hxc_gc_iterator_context;

static hxc_status hxc_gc_iterator_register_roots(
  void *context_value,
  const void **slots,
  size_t slot_count,
  void **out_registration
) {
  hxc_gc_iterator_context *context = context_value;
  hxc_gc_iterator_roots *registration = NULL;
  hxc_status status;
  if (context == NULL || out_registration == NULL || *out_registration != NULL) {
    return HXC_STATUS_INVALID_ARGUMENT;
  }
  status = hxc_alloc(
    &context->allocator,
    sizeof(hxc_gc_iterator_roots),
    HXC_ALIGNOF(hxc_gc_iterator_roots),
    (void **)&registration
  );
  if (status != HXC_STATUS_OK) {
    return status;
  }
  *registration = (hxc_gc_iterator_roots){
    context->allocator,
    HXC_GC_ROOT_TABLE_INITIALIZER
  };
  status = hxc_gc_root_table_register(
    context->collector,
    slots,
    slot_count,
    &registration->table
  );
  if (status != HXC_STATUS_OK) {
    hxc_allocator allocator = registration->allocator;
    (void)hxc_free(
      &allocator,
      registration,
      sizeof(hxc_gc_iterator_roots),
      HXC_ALIGNOF(hxc_gc_iterator_roots)
    );
    return status;
  }
  *out_registration = registration;
  return HXC_STATUS_OK;
}

static hxc_status hxc_gc_iterator_unregister_roots(void *registration_value) {
  hxc_gc_iterator_roots *registration = registration_value;
  hxc_allocator allocator;
  hxc_status status;
  if (registration == NULL) {
    return HXC_STATUS_INVALID_ARGUMENT;
  }
  allocator = registration->allocator;
  status = hxc_gc_root_table_unregister(&registration->table);
  if (status != HXC_STATUS_OK) {
    return status;
  }
  return hxc_free(
    &allocator,
    registration,
    sizeof(hxc_gc_iterator_roots),
    HXC_ALIGNOF(hxc_gc_iterator_roots)
  );
}

/** Root a new unpublished cursor, or release it before reporting the failure. */
static hxc_status hxc_gc_iterator_publish(
  hxc_gc *collector,
  const hxc_array_ref *array,
  hxc_iterator_ref *iterator,
  hxc_iterator_ref **out_iterator
) {
  hxc_gc_iterator_context context = {collector, array->allocator};
  const hxc_status status = hxc_iterator_ref_root_array(
    iterator,
    (hxc_iterator_root_ops){
      &context,
      NULL,
      NULL,
      hxc_gc_iterator_register_roots,
      hxc_gc_iterator_unregister_roots
    }
  );
  if (status != HXC_STATUS_OK) {
    (void)hxc_iterator_ref_release(iterator);
    return status;
  }
  *out_iterator = iterator;
  return HXC_STATUS_OK;
}

hxc_status hxc_gc_iterator_create_array_values(
  hxc_gc *collector,
  hxc_array_ref *array,
  hxc_iterator_ref **out_iterator
) {
  hxc_iterator_ref *iterator = NULL;
  hxc_status status;
  if (collector == NULL || out_iterator == NULL || *out_iterator != NULL) {
    return HXC_STATUS_INVALID_ARGUMENT;
  }
  status = hxc_iterator_ref_create_array_values(array, &iterator);
  return status == HXC_STATUS_OK
    ? hxc_gc_iterator_publish(collector, array, iterator, out_iterator)
    : status;
}

hxc_status hxc_gc_iterator_create_array_pairs(
  hxc_gc *collector,
  hxc_array_ref *array,
  size_t pair_size,
  size_t pair_alignment,
  size_t key_offset,
  size_t value_offset,
  hxc_iterator_ref **out_iterator
) {
  hxc_iterator_ref *iterator = NULL;
  hxc_status status;
  if (collector == NULL || out_iterator == NULL || *out_iterator != NULL) {
    return HXC_STATUS_INVALID_ARGUMENT;
  }
  status = hxc_iterator_ref_create_array_pairs(
    array,
    pair_size,
    pair_alignment,
    key_offset,
    value_offset,
    &iterator
  );
  return status == HXC_STATUS_OK
    ? hxc_gc_iterator_publish(collector, array, iterator, out_iterator)
    : status;
}
