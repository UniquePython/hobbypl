#include "dmsg.h"

const char *dmsg[DC_COUNT] = {
    [DC_001] = "unexpected character: '%.*s'",
    [DC_002] = "malformed number: '%.*s'",
};
