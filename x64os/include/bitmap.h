#ifndef TB_X64OS_INCLUDE_BITMAP_H
#define TB_X64OS_INCLUDE_BITMAP_H

#include "linux/types.h"

typedef struct{
    char* bits;
    u32 length;
    u32 offset;
} bitmap_t;

void bitmap_make(bitmap_t *map, char *bits, u32 length, u32 offset);
void bitmap_init(bitmap_t *map, char *bits, u32 length, u32 start);
bool bitmap_test(bitmap_t *map, idx_t index);
void bitmap_set(bitmap_t *map, idx_t index, bool value);
int bitmap_scan(bitmap_t *map, u32 count);

#endif