#ifndef MEMORY_H_
#define MEMORY_H_

#include <stdbool.h>
#include <stddef.h>

bool allocate_impl(size_t size, void **out);
bool reallocate_impl(size_t size, void **ptr);
void deallocate_impl(void **ptr);

#define allocate(size, out) allocate_impl((size), (void **)(out))
#define reallocate(size, ptr) reallocate_impl((size), (void **)(ptr))
#define deallocate(ptr) deallocate_impl((void **)(ptr))

#endif
