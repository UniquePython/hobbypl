#ifndef SPAN_H_
#define SPAN_H_

#include <stddef.h>

typedef struct Span
{
    size_t start;
    size_t end;

} Span;

Span span_new(size_t start, size_t end);
Span span_at(size_t at);
Span span_zero(size_t at);

#endif
