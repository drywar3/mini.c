#include "mini.c/map.h"

void *__mini_map_init(
    usize ko, usize vo, usize no,
    __mini_map_hash_fn hash,
    __mini_map_equals_fn eq,
    Mini_Allocator allocator
) {
    __mini_map_header *hdr = MINI_ALLOC(allocator, __mini_map_header);
    hdr->key_offset = ko;
    hdr->value_offset = vo;
    hdr->next_offset = no;
    hdr->hash_fn = hash;
    hdr->equals_fn = eq;
    hdr->dtor_hook = NULL;
    hdr->allocator = allocator;
    hdr->buckets = (void*)MINI_ALLOC_MANY(allocator, uint8, sizeof(void*)*MINI_MAP_CAPACITY);
    memset(hdr->buckets, 0, sizeof(void*)*MINI_MAP_CAPACITY);
    memcpy(hdr->magic, "mini", 4);
    return (void*)hdr;
}

void mini_map_attach_dtor(void *map, __mini_map_dtor_hook fn)
{
    __mini_map_header *hdr = map;
    hdr->dtor_hook = fn;
}
