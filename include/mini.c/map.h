#ifndef MINI_C_MAP_H
#define MINI_C_MAP_H

#include "mini.c/mini_def.h"
#include "mini.c/allocator.h"

#define MINI_MAP(K, V) void*

#ifndef MINI_MAP_CAPACITY
# define MINI_MAP_CAPACITY 64
#endif

#define __mini_map_bucket(K, V)\
    struct {\
        K key;\
        V value;\
        void *next;\
        bool is_active;\
    }

#if defined(__cplusplus)
extern "C" {
#endif

typedef uint64 (*__mini_map_hash_fn)(void *object);
typedef bool   (*__mini_map_equals_fn)(void *one, void *two);
typedef void   (*__mini_map_dtor_hook)(void *key, void *value);

typedef struct __mini_map_header {
    uint8 magic[4];
    usize key_offset;
    usize value_offset;
    usize next_offset;
    usize bucket_size;
    __mini_map_hash_fn hash_fn;
    __mini_map_equals_fn equals_fn;
    __mini_map_dtor_hook dtor_hook;
    Mini_Allocator allocator;
    void *buckets;
} __mini_map_header;

#define mini_map_hdr(map) ((__mini_map_header*)map)
#define mini_map_init(k, v, h, e, a)\
    __mini_map_init(\
        offsetof(__mini_map_bucket(k, v), key),\
        offsetof(__mini_map_bucket(k, v), value),\
        offsetof(__mini_map_bucket(k, v), next),\
        h, e, a)

#define mini_map_put(_map, _key, _value) do {\
        typeof(_map) __map = _map;\
        typeof(_key) __key = _key;\
        typeof(_value) __value = _value;\
        __mini_map_bucket(typeof(__key), typeof(__value)) bkt = {0};\
        struct __mini_map_header *hdr = __map;\
        MINI_ASSERT(hdr, "Invalid map header");\
        __mini_map_equals_fn equals_fn = hdr->equals_fn;\
        __mini_map_hash_fn hash_fn = hdr->hash_fn;\
        uint64 index = hash_fn((void*)&__key)%MINI_MAP_CAPACITY;\
        typeof(bkt) **buckets = ((typeof(bkt)**)hdr->buckets);\
        typeof(bkt) *head = buckets[index];\
        typeof(bkt) *previous = nullptr;\
        bool found_and_inserted = false;\
        while (head) {\
            if (equals_fn((void*)&head->key, &__key)) {\
                head->value = __value;\
                found_and_inserted = true;\
                break;\
            }\
            previous = head;\
            head = head->next;\
       }\
       if (!found_and_inserted) {\
           typeof(bkt) *new_bucket = MINI_ALLOC(allocator, typeof(bkt));\
           new_bucket->key = __key;\
           new_bucket->value = __value;\
           new_bucket->next = nullptr;\
           new_bucket->is_active = true;\
           if (previous) {\
               previous->next = new_bucket;\
           } else {\
               buckets[index] = new_bucket;\
           }\
       }\
    }  while (0)

#define mini_map_get(_map, T, _key) ({\
        typeof(_map) __map = _map;\
        typeof(_key) __key = _key;\
        __mini_map_bucket(typeof(__key), T) bkt = {0};\
        struct __mini_map_header *hdr = __map;\
        MINI_ASSERT(hdr, "Invalid map header");\
        __mini_map_equals_fn equals_fn = hdr->equals_fn;\
        __mini_map_hash_fn hash_fn = hdr->hash_fn;\
        uint64 index = hash_fn((void*)&__key)%MINI_MAP_CAPACITY;\
        typeof(bkt) **buckets = ((typeof(bkt)**)hdr->buckets);\
        typeof(bkt) *head = buckets[index];\
        T *value = nullptr;\
        while (head) {\
            if (equals_fn((void*)&head->key, &__key)) {\
                value = &head->value;\
                break;\
            }\
            head = head->next;\
       }\
       value;\
    })

#define mini_map_put_and_get(_map, _key, _value) ({\
        typeof(_map) __map = _map;\
        typeof(_key) __key = _key;\
        typeof(_value) __value = _value;\
        __mini_map_bucket(typeof(__key), typeof(__value)) bkt = {0};\
        struct __mini_map_header *hdr = __map;\
        MINI_ASSERT(hdr, "Invalid map header");\
        __mini_map_equals_fn equals_fn = hdr->equals_fn;\
        __mini_map_hash_fn hash_fn = hdr->hash_fn;\
        uint64 index = hash_fn((void*)&__key)%MINI_MAP_CAPACITY;\
        typeof(bkt) **buckets = ((typeof(bkt)**)hdr->buckets);\
        typeof(bkt) *head = buckets[index];\
        typeof(bkt) *previous = nullptr;\
        bool found_and_inserted = false;\
        typeof(__value) *value = nullptr;\
        while (head) {\
            if (equals_fn((void*)&head->key, &__key)) {\
                head->value = __value;\
                value = &head->value;\
                found_and_inserted = true;\
                break;\
            }\
            head = head->next;\
       }\
       if (!found_and_inserted) {\
           typeof(bkt) *new_bucket = MINI_ALLOC(allocator, typeof(bkt));\
           new_bucket->key = __key;\
           new_bucket->value = __value;\
           new_bucket->next = nullptr;\
           new_bucket->is_active = true;\
           if (previous) {\
               previous->next = new_bucket;\
           } else {\
               buckets[index] = new_bucket;\
           }\
           value = &new_bucket->value;\
       }\
       value;\
    })

#define mini_map_contains(_map, T, _key) ({\
        typeof(_map) __map = _map;\
        typeof(_key) __key = _key;\
        __mini_map_bucket(typeof(__key), T) bkt = {0};\
        struct __mini_map_header *hdr = __map;\
        MINI_ASSERT(hdr, "Invalid map header");\
        __mini_map_equals_fn equals_fn = hdr->equals_fn;\
        __mini_map_hash_fn hash_fn = hdr->hash_fn;\
        uint64 index = hash_fn((void*)&__key)%MINI_MAP_CAPACITY;\
        typeof(bkt) **buckets = ((typeof(bkt)**)hdr->buckets);\
        typeof(bkt) *head = buckets[index];\
        bool found = false;\
        while (head) {\
            if (equals_fn((void*)&head->key, &__key) && head->is_active) {\
                found = true;\
                break;\
            }\
            head = head->next;\
       }\
       found;\
    })

#define mini_map_foreach(_map, k, it_key, v, it_value, code) do {\
        typeof(_map) __map = _map;\
        __mini_map_bucket(k, v) bkt = {0};\
        struct __mini_map_header *hdr = __map;\
        MINI_ASSERT(hdr, "Invalid map header");\
        typeof(bkt) **buckets = ((typeof(bkt)**)hdr->buckets);\
        for (usize n = 0; n < MINI_MAP_CAPACITY; n++) {\
            typeof(bkt) *bucket = buckets[n];\
            while (bucket) {\
                typeof(bkt) *next = bucket->next;\
                if (!bucket->is_active) {\
                    bucket = next;\
                    continue;\
                }\
                k *it_key = &bucket->key;\
                v *it_value = &bucket->value;\
                code;\
                bucket = next;\
            }\
         }\
     } while (0)

// !Experimental
#if 0
    #define mini_map_foreach_(_map, it_key, it_value, code) do {\
            auto __map = _map;\
            struct __mini_map_header *hdr = __map;\
            MINI_ASSERT(hdr, "Invalid map header");\
            void **buckets = hdr->buckets;\
            for (usize n = 0; n < MINI_MAP_CAPACITY; n++) {\
                uint8 *bucket = (uint8*)buckets[sizeof(void*)*n];\
                while (bucket) {\
                    void *next = *(void**)(bucket + hdr->next_offset);\
                    it_key = (void*)(bucket + hdr->key_offset);\
                    it_value = (void*)(bucket + hdr->value_offset);\
                    code;\
                    bucket = next;\
                }\
             }\
         } while (0)
#endif

#define mini_map_remove(_map, T, _key) do {\
        typeof(_map) __map = _map;\
        typeof(_key) __key = _key;\
        __mini_map_bucket(typeof(__key), T)  bkt = {0};\
        struct __mini_map_header *hdr = __map;\
        MINI_ASSERT(hdr, "Invalid map header");\
        __mini_map_equals_fn equals_fn = hdr->equals_fn;\
        __mini_map_hash_fn hash_fn = hdr->hash_fn;\
        uint64 index = hash_fn((void*)&__key)%MINI_MAP_CAPACITY;\
        typeof(bkt) **buckets = ((typeof(bkt)**)hdr->buckets);\
        typeof(bkt) *head = buckets[index];\
        bool found_and_inserted = false;\
        while (head) {\
            if (equals_fn((void*)&head->key, &__key)) {\
                head->is_active = false;\
            }\
            head = head->next;\
        }\
    }  while (0)

#define mini_map_destroy(_map, k, v) do {\
        typeof(_map) __map = _map;\
        __mini_map_bucket(k, v) bkt = {0};\
        struct __mini_map_header *hdr = __map;\
        MINI_ASSERT(hdr, "Invalid map header");\
        typeof(bkt) **buckets = ((typeof(bkt)**)hdr->buckets);\
        for (usize n = 0; n < MINI_MAP_CAPACITY; n++) {\
            typeof(bkt) *bucket = buckets[n];\
            while (bucket) {\
                typeof(bkt) *next = bucket->next;\
                if (hdr->dtor_hook) hdr->dtor_hook((void*)&bucket->key, (void*)&bucket->value);\
                MINI_FREE(hdr->allocator, bucket);\
                bucket = next;\
            }\
         }\
        MINI_FREE(hdr->allocator, buckets);\
        MINI_FREE(hdr->allocator, map);\
     } while (0)

void *__mini_map_init(
    usize key_offset, usize value_offset, usize next_offset,
    __mini_map_hash_fn hash, __mini_map_equals_fn eq, Mini_Allocator allocator);
void mini_map_attach_dtor(void *map, __mini_map_dtor_hook fn);

#if defined(MINI_SHORT_NAMES)
    #define MAP MINI_MAP
    #define map_init mini_map_init
    #define map_remove mini_map_remove
    #define map_contains mini_map_contains
    #define map_get mini_map_get
    #define map_put mini_map_put
    #define map_put_and_get mini_map_put_and_get
    #define map_foreach mini_map_foreach
    #define map_destroy mini_map_destroy
    #define map_attach_dtor mini_map_attach_dtor
    #define map_hdr mini_map_hdr
#endif

#if defined(__cplusplus)
}
#endif

#endif // MINI_C_MAP_H
