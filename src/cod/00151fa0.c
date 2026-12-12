/* Queue texture-bank image and palette uploads and advance their VRAM bases. */
#include "godhand/tim2.h"
#include "godhand/gameWork.h"

typedef struct TextureWork {
    char pad[0x3dc88];
    unsigned long tex[0x1c2][2];
    unsigned short num;
    unsigned char imgs;
    unsigned char cluts;
} TextureWork;

typedef struct TextureBank {
    unsigned int unknown;
    unsigned int count;
    unsigned int unknown8;
    unsigned int image_size;
} TextureBank;

typedef struct ImageUpList ImageUpList;
extern const int D_0041ED98[];
extern int func_00150F68(char *, int, int, int, int, int, int, int, int);
extern int func_00151168(ImageUpList *, int, int, int, int, int, int, int, int);

__attribute__((section(".text.func_00151FA0")))
void func_00151FA0(char *work, unsigned int name, char *pa, char *pb, int type)
{
    TextureBank *bank = (TextureBank *)name;
    int *tbp = (int *)pa;
    int *cbp = (int *)pb;
    unsigned int count = bank->count;
    unsigned int *offsets = (unsigned int *)(bank + 1);
    unsigned char left;
    unsigned char index;
    unsigned int entry;
    char *image = (char *)((entry = offsets[0] + (unsigned int)bank) + (count << 6));
    char *clut;
    int oldtbp = *tbp;
    int oldcbp = *cbp;
    TextureWork *tw = (TextureWork *)work;

    func_00151168((ImageUpList *)work, (int)image, 0x14, oldtbp, 2, 0x80,
                  (bank->image_size >> 13) << 7, 0, type);
    left = count;
    index = 0;
    tw->imgs++;
    clut = image;
    clut += bank->image_size;
    do {
        Tim2PicHdr *pic = (Tim2PicHdr *)(0x10 + (entry = offsets[index] + (unsigned int)bank));
        int psm = D_0041ED98[pic->imageType - 1];
        GsTex0 tex;
        int tbw;
        char *current;
        pic->tex0.PSM = psm;
        tex = pic->tex0;
        tbw = Tim2CalcBufWidth(psm, pic->width);
        tex.TBP0 = oldtbp;
        tex.TBW = tbw;
        tex.TCC = 1;
        tex.CPSM = 0;
        tex.CSM = 0;
        tex.CSA = 0;
        tex.CLD = 1;
        tex.CBP = oldcbp;
        current = clut;
        clut += pic->clutSize;
        if (pic->imageType == 5)
            func_00150F68(work, (int)current, 0, oldcbp, 1, 16, 16, 0, type);
        else
            func_00150F68(work, (int)current, 0, oldcbp, 1, 8, 8, 0, type);
        tw->cluts++;
        index++;
        oldcbp += 4;
        left--;
        tw->tex[tw->num][D_007474A0.frame & 1] = *(unsigned long *)&tex;
        tw->num++;
        oldtbp += pic->imageSize >> 8;
    } while (left != 0);
    *tbp = oldtbp;
    *cbp = oldcbp;
}
