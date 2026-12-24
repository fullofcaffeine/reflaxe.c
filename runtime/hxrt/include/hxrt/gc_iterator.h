/*
 * hxrt feature: gc-iterator (compiler-selectable).
 *
 * Live cursors over an Array that the collector owns. The collector does not
 * count references, so an ordinary cursor could outlive its Array. These cursors
 * register the Array as one exact root until their last alias is released.
 */
#ifndef HXRT_GC_ITERATOR_H_INCLUDED
#define HXRT_GC_ITERATOR_H_INCLUDED

#include "hxrt/gc.h"
#include "hxrt/iterator.h"

#if defined(__cplusplus)
extern "C" {
#endif

/**
 * Create a shared cursor over the values of one collector-owned Array.
 *
 * `array` must be the base of an object that `collector` allocated. Its elements
 * stay alive through the Array, so later mutations need no second registration.
 * A failure publishes nothing and leaves the Array unchanged.
 */
HXC_API hxc_status hxc_gc_iterator_create_array_values(
  hxc_gc *collector,
  hxc_array_ref *array,
  hxc_iterator_ref **out_iterator
);

/** Create the key/value variant; see hxc_iterator_ref_create_array_pairs. */
HXC_API hxc_status hxc_gc_iterator_create_array_pairs(
  hxc_gc *collector,
  hxc_array_ref *array,
  size_t pair_size,
  size_t pair_alignment,
  size_t key_offset,
  size_t value_offset,
  hxc_iterator_ref **out_iterator
);

#if defined(__cplusplus)
} /* extern "C" */
#endif

#endif /* HXRT_GC_ITERATOR_H_INCLUDED */
