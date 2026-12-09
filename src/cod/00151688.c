/* Relocate texture blocks, build the frame's TEX0 list, and queue image and CLUT uploads. */
#include "godhand/tim2.h"

typedef struct TextureEntry {
    char pad[8];
    GsTex0 tex0;
    char tail[8];
} TextureEntry;

typedef struct TextureWork {
    char pad[0x3dc88];
    unsigned long tex[0x1c2][2];
    unsigned short num;
    unsigned char imgs;
    unsigned char cluts;
} TextureWork;

extern int D_007476B0;
extern unsigned long func_0031DE10(unsigned long, int);
extern int func_00150DC8(void *, TexUpBlock *, int, int, int);

__attribute__((section(".text.func_00151688")))
void func_00151688(char *work, TexUpFile *file, int *tbp, int *cbp, int type)
{
    int oldtbp = *tbp;
    int oldcbp = *cbp;
    TextureEntry *entry = (TextureEntry *) (((char *) file) + 0x18);
    TexUpBlock *images = (TexUpBlock *) (((char *) file) + file->images);
    TexUpBlock *cluts = (TexUpBlock *) (((char *) file) + file->cluts);
    unsigned short *dimensions;
    unsigned int i, j;
    int saved_cbp;
    unsigned int k;
    unsigned int count = file->flags & 0x7fffffff;
    unsigned int m;
    int clut_stride;
    int upload_type;
    TextureWork *tex_work;
    unsigned int n;
    int frame;
    dimensions = (unsigned short *) (&file->unk4);
    *tbp += (((unsigned short *) (&file->unk4))[0] * dimensions[1]) / 64;
    clut_stride = 4;
    *cbp += count * 4;
    frame = D_007476B0 & 1;
    saved_cbp = oldcbp;
    {
        for (i = 0; i < count; i++)
        {
            unsigned long addtbp = (unsigned int) oldtbp;
            unsigned long addcbp = (unsigned int) saved_cbp;
            unsigned long tex = *((unsigned long *) (&entry->tex0));
            tex = (tex & (~0x3fffUL)) | (((tex & 0x3fffUL) + addtbp) & 0x3fffUL);
            ((GsTex0 *) (&tex))->CBP = func_0031DE10(((GsTex0 *) (&tex))->CBP, clut_stride) + addcbp;
            ((GsTex0 *) (&tex))->TCC = 1;
            tex_work = (TextureWork *) work;
            ((TextureWork *) work)->tex[tex_work->num][frame] = tex;
            ((TextureWork *) work)->num++;
            entry++;
        }
    }
    if (file->flags >= 0)
    {
        TexUpBlock *base = images;
        for (j = 0; j < file->imageNum; j++, images++)
        {
            images->data += (int) base;
        }

        base = cluts;
        for (k = 0; k < file->clutNum; k++, cluts++)
        {
            cluts->data += (int) base;
        }

        file->flags |= 0x80000000;
    }
    images = (TexUpBlock *) (((char *) file) + file->images);
    cluts = (TexUpBlock *) (((char *) file) + file->cluts);
    for (m = 0; m < file->imageNum; m++, images++)
    {
        upload_type = type;
        func_00150DC8(work, images, oldtbp, 0, upload_type);
        ((TextureWork *) work)->imgs++;
    }

    for (n = 0; n < file->clutNum; n++, cluts++)
    {
        func_00150DC8(work, cluts, oldcbp, 1, type);
        oldcbp = oldcbp + 4;
        ((TextureWork *) work)->cluts++;
    }
}
