

// Convert 4-byte sync-safe integer to normal integer
#include "utils.h"

int syncsafe_to_int(unsigned char *s)
{
    return (s[0] << 21) | (s[1] << 14) | (s[2] << 7) | s[3];
}


