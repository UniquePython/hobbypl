#ifndef DYNARR_H_
#define DYNARR_H_

#include <stdbool.h>
#include <stddef.h>

// === ITEM ===

typedef bool (*ItemCloneFn)(const void *src, void *dst);
typedef void (*ItemDestroyFn)(void *item);

typedef struct Item
{
    size_t size;
    ItemCloneFn clone;
    ItemDestroyFn destroy;

} Item;

#define ITEM_BY_VALUE(type) \
    ((Item){.size = (sizeof(type)), .clone = NULL, .destroy = NULL})

// === DYNARR ===

typedef struct DynArr
{
    unsigned char *data;

    Item item;
    size_t length;
    size_t capacity;

} DynArr;

bool dynarr_new(Item item, size_t capacity, DynArr *out);
void dynarr_destroy(DynArr *dynarr);

bool dynarr_reserve(DynArr *dynarr, size_t capacity);

bool dynarr_push(DynArr *dynarr, const void *item);
bool dynarr_push_many(DynArr *dynarr, const void *items, size_t count);

void *dynarr_get(DynArr *dynarr, size_t index);

#endif
