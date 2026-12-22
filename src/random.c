#include "global.h"
#include "random.h"

// IWRAM common
COMMON_DATA u32 gRngValue = 0;

u16 Random(void)
{
    gRngValue = ISO_RANDOMIZE1(gRngValue);
    return gRngValue >> 16;
}

void SeedRng(u16 seed)
{
    gRngValue = seed;
}
