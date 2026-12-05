#ifndef MINI_ARRAY_H
#define MINI_ARRAY_H

#include <string.h>

#include "mini.c/allocator.h"
#include "mini_def.h"

#if defined(__cplusplus)
extern "C" {
#endif

#define MINI_ARRAY(T) T *
#define MINI_ARRAY_INIT(allocator, T)                                           \
    (T *)__mini_array_init(allocator, sizeof(T), MINI_ARRAY_DEFAULT_CAPACITY,   \
                           MINI_SOURCE_LOCATION)
#define MINI_ARRAY_INIT_CAP(allocator, capacity, T)                             \
    (T *)__mini_array_init(allocator, sizeof(T), capacity, MINI_SOURCE_LOCATION)

#ifndef MINI_ARRAY_DEFAULT_CAPACITY
#define MINI_ARRAY_DEFAULT_CAPACITY 8
#endif

#define MINI_ARRAY_HDR(array) (((Mini_ArrayHeader_ *)(array)) - 1)

typedef void (*Mini_ArrayElementDtor)(void *element);

typedef struct {
    char magic[3];
    Mini_Allocator allocator;
    usize element_size;
    usize count;
    usize capacity;
    Mini_ArrayElementDtor dtor;
} Mini_ArrayHeader_;

void *__mini_array_init(Mini_Allocator allocator, usize element_size,
                        usize initial_capacity, Mini_SourceLocation);
Mini_ArrayHeader_ *__mini_array_resize_if_needed(void **array, usize units);

void mini_array_set_dtor(void *array, Mini_ArrayElementDtor dtor);
void mini_array_destroy(void *array);
usize mini_array_count(const void *array);
void mini_array_clear(void *array);

#define mini_array_append(array, item)                                          \
    do {                                                                        \
        Mini_ArrayHeader_ *header_ =                                            \
            __mini_array_resize_if_needed((void **)&(array), 1);                \
        (array)[header_->count] = (item);                                       \
        header_->count += 1;                                                    \
    } while (0)

#define mini_array_remove(array, index)                                         \
    do {                                                                        \
        Mini_ArrayHeader_ *header = MINI_ARRAY_HDR(array);                      \
        usize idx_ = (index);                                                   \
        if (idx_ < header->count) {                                             \
            if (idx_ + 1 < header->count) {                                     \
                memmove(&(array)[idx_], &(array)[idx_ + 1],                     \
                        (header->count - idx_ - 1) * sizeof(*(array)));         \
            }                                                                   \
            header->count -= 1;                                                 \
        }                                                                       \
    } while (0)

#define mini_array_insert(array, index, item)                                   \
    do {                                                                        \
        Mini_ArrayHeader_ *header_ =                                            \
            __mini_array_resize_if_needed((void **)&(array), 1);                \
        usize idx_ = (index);                                                   \
        if (idx_ < header_->count) {                                            \
            memmove(&(array)[idx_ + 1], &(array)[idx_],                         \
                    (header_->count - idx_) * sizeof(*(array)));                \
        }                                                                       \
        (array)[idx_] = (item);                                                 \
        header_->count += 1;                                                    \
    } while (0)

#define mini_array_insert_range(array, index, items, item_count)                \
    do {                                                                        \
        usize count_ = (usize)(item_count);                                     \
        if (count_ > 0) {                                                       \
            Mini_ArrayHeader_ *header_ =                                        \
                __mini_array_resize_if_needed((void **)&(array), count_);       \
            usize idx_ = (usize)(index);                                        \
            if (idx_ < header_->count) {                                        \
                memmove(&(array)[idx_ + count_], &(array)[idx_],                \
                        (header_->count - idx_) * sizeof(*(array)));            \
            }                                                                   \
            memcpy(&(array)[idx_], (items), count_ * sizeof(*(array)));         \
            header_->count += count_;                                           \
        }                                                                       \
    } while (0)

#define mini_array_last(arr) ((arr)[mini_array_count(arr) - 1])

#define mini_array_copy(dst, src)                                               \
    do {                                                                        \
        if ((src) != NULL) {                                                    \
            Mini_ArrayHeader_ *src_hdr_ = MINI_ARRAY_HDR(src);                  \
            usize src_count_ = src_hdr_->count;                                 \
            if (src_count_ > 0) {                                               \
                mini_array_insert_range((dst), 0, (src), src_count_);           \
            }                                                                   \
        }                                                                       \
    } while (0)

#define mini_array_end(arr) ((arr) + mini_array_count(arr))

#define mini_foreach(arr, it_name)\
    for (usize _i = 0, __i = 1; _i < mini_array_count(arr); _i++, __i = 1)\
        for (typeof(*arr) it_name = arr[_i]; __i != 0; __i--)

#define mini_foreach_ref(arr, it_name)\
    for (usize _i = 0, __i = 1; _i < mini_array_count(arr); _i++, __i = 1)\
        for (typeof(*arr) *it_name = &arr[_i]; __i != 0; __i--)

#if defined(__cplusplus)
}
#endif

#endif // MINI_ARRAY_H
