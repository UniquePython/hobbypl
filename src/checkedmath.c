#include <stdint.h>

#include "checkedmath.h"

bool checked_mul_size(size_t lhs, size_t rhs, size_t *result)
{
    if (result == NULL)
        return false;

    if (rhs != 0 && lhs > SIZE_MAX / rhs)
        return false;

    *result = lhs * rhs;
    return true;
}
