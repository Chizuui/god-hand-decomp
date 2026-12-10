/* Queue TIM2 picture and palette uploads and advance their VRAM bases. */
#include "godhand/tim2.h"
#include "godhand/gameWork.h"

typedef struct TextureWork {
    char pad[0x3dc88];
    unsigned long tex[0x1c2][2];
    unsigned short num;
    unsigned char imgs;
    unsigned char cluts;
} TextureWork;

extern int D_0041ED68[];
extern int func_00150F68(void *, void *, int, int, int, int, int, int, int);

__attribute__((section(".text.func_00151990")))
void func_00151990(char *const work, Tim2FileHdr *file, int *tbp, int *cbp, int type)
{
    Tim2PicHdr *pic;
    unsigned int count = file->pictures;
    unsigned int i;
    int oldtbp;
    int oldcbp;
    TextureWork *const tw = (TextureWork *)work;

    {
        int f = file->format;
        Tim2PicHdr *p = (Tim2PicHdr *)(file + 1);
        pic = (Tim2PicHdr *)((char *)file + 0x80);
        if (!f)
            pic = p;
    }
    oldtbp = *tbp;
    oldcbp = *cbp;
    for (i = 0; i < count; i++) {
        int psm = D_0041ED68[pic->imageType - 1];
        int w = pic->width;
        int h = pic->height;
        char *const image = (char *)pic + pic->headerSize;
        char *clut;
        GsTex0 tex;
        int tbw;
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
        tw->tex[tw->num][D_007474A0.frame & 1] = *(unsigned long *)&tex;
        tw->num++;
        func_00150F68(work, image, psm, oldtbp, tbw, w, h, 0, type);
        tw->imgs++;
        if (pic->imageType == 5)
            func_00150F68(work, clut, 0, oldcbp, 1, 16, 16, 0, type);
        else if (pic->clutSize != 0x40)
            func_00150F68(work, clut, 0, oldcbp, 1, 16, 16, 0, type);
        else
            func_00150F68(work, clut, 0, oldcbp, 1, 8, 2, 0, type);
        oldcbp += 4;
        tw->cluts++;
        oldtbp += pic->imageSize >> 8;
        pic = (Tim2PicHdr *)((char *)pic + 0x30);
    }
    *tbp = oldtbp;
    *cbp = oldcbp;
}
