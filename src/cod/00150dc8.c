/* sn-2.95.3-136: append a texture upload to the double-buffered DMA packet list and queue it. The
 * BITBLTBUF/TRXPOS/TRXREG quadwords come prebuilt from the block's data; only DBP is patched (added
 * for even modes, set with bit 16 for odd ones). Sibling of func_00151168. */
#include "godhand/gameWork.h"

typedef unsigned long u64;
typedef int u_long128 __attribute__((mode(TI)));
#include "godhand/tim2.h"

extern int D_007476B0;
extern char D_00754C80[];
extern void func_0031A650(void *queue, int kind, int id, void *start, void *end);

#define IMAGEUP_MAX  0x280

/* The image upload list: a count, then one slot per upload holding a packet for each frame buffer. */
typedef struct ImageUpList {
    char unk00[0x3C];
    int num;                            /* 0x3C uploads queued */
    char slot[IMAGEUP_MAX][2][0xC0];    /* 0x40 */
} ImageUpList;

__attribute__((section(".text.func_00150DC8")))
int func_00150DC8(ImageUpList *list, TexUpBlock *blk, int dbp, int mode, int kind)
{
    int n;
    char *p;
    char *d;

    if (mode >= 0 && (D_00747A2C.unk00 & 0x800))
        return -1;
    n = list->num;
    if (n == IMAGEUP_MAX)
        return -1;
    p = list->slot[n][D_007476B0 & 1];
    list->num = n + 1;
    d = blk->data;
    *(u64 *)p = ((u64)((int)(p + 0x70) & 0x0FFFFFFF) << 32) | 0x20000005;
    *(int *)(p + 0xC) = 0x50000005;
    *(u_long128 *)(p + 0x20) = *(u_long128 *)(d + 0x10);
    if ((mode ^ 1) & 1)
        *(int *)(p + 0x24) += dbp;
    else
        *(int *)(p + 0x24) = dbp | 0x10000;
    *(u_long128 *)(p + 0x40) = *(u_long128 *)(d + 0x30);
    *(u64 *)(p + 0x70) = (u64)(unsigned int)(((*(int *)(d + 0x50) & 0x7FFF) + 1) | 0x30000000)
                              | ((u64)((int)(d + 0x50) & 0x0FFFFFFF) << 32);
    *(int *)(p + 0x7C) = ((*(int *)(d + 0x50) & 0x7FFF) + 1) | 0x50000000;
    if (kind == 0 || kind == 3)
        func_0031A650(D_00754C80, 1, 0xE, p, p + 0x80);
    else if (kind == 2)
        func_0031A650(D_00754C80, 6, 8, p, p + 0x80);
    else if (kind == 1)
        func_0031A650(D_00754C80, 1, 2, p, p + 0x80);
    return 0;
}
