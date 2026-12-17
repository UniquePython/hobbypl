#ifndef CHECKEDMATH_H_
#define CHECKEDMATH_H_

#include <stdbool.h>
#include <stddef.h>

bool checked_add_size(size_t lhs, size_t rhs, size_t *result);
bool checked_mul_size(size_t lhs, size_t rhs, size_t *result);

#endif
