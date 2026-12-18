#ifndef DIAGNOSTIC_H_
#define DIAGNOSTIC_H_

#include "dcode.h"
#include "span.h"

typedef struct Diagnostic
{
    DCode code;
    Span span;

} Diagnostic;

#endif
