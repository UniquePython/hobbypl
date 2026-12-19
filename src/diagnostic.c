#include <stdbool.h>

#include "diagnostic.h"
#include "source.h"

typedef struct SourceLoc
{
    size_t line;       // 1-indexed
    size_t column;     // 1-indexed
    size_t line_start; // byte offset where this line begins
    size_t line_end;   // byte offset one-past the last char of this line (excludes the \n itself)

} SourceLoc;

static bool source_loc_at(Source source, size_t offset, SourceLoc *out)
{
    if (offset > source.length || out == NULL)
        return false;

    out->line_start = 0;

    for (size_t i = offset; i > 0; i--)
    {
        if (source.text[i - 1] == '\n')
        {
            out->line_start = i;
            break;
        }
    }

    out->line_end = source.length;

    for (size_t i = offset; i < source.length; i++)
    {
        if (source.text[i] == '\n')
        {
            out->line_end = i;
            break;
        }
    }

    out->line = 1;

    for (size_t i = 0; i < offset; i++)
        if (source.text[i] == '\n')
            out->line++;

    out->column = offset - out->line_start + 1;

    return true;
}
