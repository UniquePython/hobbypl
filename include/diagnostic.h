#ifndef DIAGNOSTIC_H_
#define DIAGNOSTIC_H_

#include "dcode.h"
#include "ddata.h"

typedef struct Diagnostic
{
    DCode code;
    DData as;

} Diagnostic;

#endif
