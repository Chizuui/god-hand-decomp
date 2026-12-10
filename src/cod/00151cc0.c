/* Queue the first TIM2 picture and palette using the scaled image uploader. */
#include "godhand/tim2.h"

typedef struct TextureWork {
    char pad[0x3dc88];
    unsigned long tex[0x1c2][2];
    unsigned short num;
    unsigned char imgs;
    unsigned char cluts;
} TextureWork;

typedef struct ImageUpList ImageUpList;

extern int D_007476B0;
extern int func_00150F68(char *, int, int, int, int, int, int, int, int);
extern int func_00151168(ImageUpList *, int, int, int, int, int, int, int, int);

__attribute__((section(".text.func_00151CC0")))
void func_00151CC0(char *work, Tim2FileHdr *file, int *tbp, int *cbp, int type)
{
    Tim2PicHdr *pic = (Tim2PicHdr *)((char *)file + 0x10);
    int oldtbp = *tbp;
    int oldcbp = *cbp;
    int psm = D_0041ED80[pic->imageType - 1];
    int w = pic->width;
    int h = pic->height;
    char *image = (char *)pic + pic->headerSize;
    char *clut;
    GsTex0 tex;
    int tbw;
    TextureWork *tw = (TextureWork *)work;

    pic->tex0.PSM = psm;
    tex = pic->tex0;
    tbw = Tim2CalcBufWidth(psm, w);
    tex.TBP0 = oldtbp;
    tex.TBW = tbw;
    tex.TCC = 1;
    tex.CPSM = 0;
    tex.CSM = 0;
    tex.CSA = 0;
    tex.CLD = 1;
    tex.CBP = oldcbp;
    clut = (char *)pic + pic->headerSize + pic->imageSize;
    tw->tex[tw->num][D_007476B0 & 1] = *(unsigned long *)&tex;
    tw->num++;
    func_00151168((ImageUpList *)work, (int)image, psm, oldtbp, tbw, w, h, 0, type);
    tw->imgs++;
    if (pic->imageType == 5)
        func_00150F68(work, (int)clut, 0, oldcbp, 1, 16, 16, 0, type);
    else if (pic->clutSize != 0x40)
        func_00150F68(work, (int)clut, 0, oldcbp, 1, 16, 16, 0, type);
    else
        func_00150F68(work, (int)clut, 0, oldcbp, 1, 8, 2, 0, type);
    oldcbp += 4;
    tw->cluts++;
    oldtbp += pic->imageSize >> 8;
    *tbp = oldtbp;
    *cbp = oldcbp;
}
