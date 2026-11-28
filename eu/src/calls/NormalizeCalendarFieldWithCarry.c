#include "src/runtime/CalendarFields.h"

typedef struct FloorDivResult {
    int quot;
    int rem;
} FloorDivResult;

extern FloorDivResult FloorDiv(int value, int divisor);
extern int TryAddInt32A(int *field, int addend);

int NormalizeCalendarFieldWithCarry(int *field, int divisor, int *carry)
{
    FloorDivResult out;

    out = FloorDiv(*field, divisor);
    *field = out.rem;
    return TryAddInt32A(carry, out.quot);
}
