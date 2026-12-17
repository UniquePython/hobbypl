#include <stdlib.h>

#include "memory.h"

bool allocate_impl(size_t size, void **out)
{
    if (size == 0 || out == NULL)
        return false;

    void *ptr = malloc(size);
    if (ptr == NULL)
        return false;

    *out = ptr;

    return true;
}

bool reallocate_impl(size_t size, void **ptr)
{
    if (size == 0 || ptr == NULL || *ptr == NULL)
        return false;

    void *result = realloc(*ptr, size);
    if (result == NULL)
        return false;

    *ptr = result;

    return true;
}

void deallocate_impl(void **ptr)
{
    if (ptr == NULL || *ptr == NULL)
        return;

    free(*ptr);
    *ptr = NULL;
}
