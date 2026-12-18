#include "span.h"

Span span_new(size_t start, size_t end)
{
    return (Span){
        .start = start,
        .end = end,
    };
}

Span span_at(size_t at)
{
    return span_new(at, at + 1);
}

Span span_zero(size_t at)
{
    return span_new(at, at);
}
