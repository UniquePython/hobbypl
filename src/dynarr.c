#include <string.h>

#include "checkedmath.h"
#include "dynarr.h"
#include "memory.h"

bool dynarr_new(Item item, size_t capacity, DynArr *out)
{
    if (item.size == 0 || out == NULL)
        return false;

    capacity = capacity == 0 ? 1 : capacity;

    size_t size;
    if (!checked_mul_size(item.size, capacity, &size))
        return false;

    unsigned char *data;
    if (!allocate(size, &data))
        return false;

    *out = (DynArr){
        .data = data,
        .item = item,
        .length = 0,
        .capacity = capacity,
    };

    return true;
}

void dynarr_destroy(DynArr *dynarr)
{
    if (dynarr == NULL)
        return;

    ItemDestroyFn destroy = dynarr->item.destroy;
    if (destroy != NULL)
        for (size_t index = 0; index < dynarr->length; index++)
            destroy(dynarr_get(dynarr, index));

    deallocate(&dynarr->data);
    *dynarr = (DynArr){0};
}

bool dynarr_reserve(DynArr *dynarr, size_t capacity)
{
    if (dynarr == NULL)
        return false;

    if (capacity <= dynarr->capacity)
        return true;

    size_t size;
    if (!checked_mul_size(dynarr->item.size, capacity, &size))
        return false;

    if (!reallocate(size, &dynarr->data))
        return false;

    dynarr->capacity = capacity;

    return true;
}

bool dynarr_push(DynArr *dynarr, const void *item)
{
    if (dynarr == NULL || item == NULL)
        return false;

    if (dynarr->length == dynarr->capacity)
    {
        size_t new;
        if (!checked_mul_size(dynarr->capacity, 2, &new))
            return false;

        if (!dynarr_reserve(dynarr, new))
            return false;
    }

    unsigned char *dst = dynarr->data + dynarr->length * dynarr->item.size;

    ItemCloneFn clone = dynarr->item.clone;
    if (clone != NULL)
    {
        if (!clone(item, dst))
            return false;
    }
    else
    {
        memcpy(dst, item, dynarr->item.size);
    }

    dynarr->length++;

    return true;
}

bool dynarr_push_many(DynArr *dynarr, const void *items, size_t count)
{
    if (dynarr == NULL)
        return false;

    if (count == 0)
        return true;

    if (items == NULL)
        return false;

    size_t _;
    if (!checked_mul_size(count - 1, dynarr->item.size, &_))
        return false;

    const unsigned char *bytes = items;

    for (size_t index = 0; index < count; index++)
        if (!dynarr_push(dynarr, bytes + index * dynarr->item.size))
            return false;

    return true;
}

void *dynarr_get(DynArr *dynarr, size_t index)
{
    if (dynarr == NULL || index >= dynarr->length)
        return NULL;

    return dynarr->data + dynarr->item.size * index;
}
