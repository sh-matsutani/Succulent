
/*------------------------------------------------------------------
  This file is a modul e of PIC2LAP 
    witten  by S. Matsu tani 2003.2.16
    modi fied by Yh. Wang    2003.6.27
------------------------------------------------------------------*/
#include "pic2lap.h"
#define bitd( i, j)  (*(bitdp +(i) +(j) *size.x)) 

int tobmp(const imagdat& Img) {

    FILE       *fp;
    int        nbits;
    BmpHeader  Bhead;

    generate_defaultBMPheader(Bhead); 
    const tagBITMAPFILEHEADER &fhead = Bhead.fhead;
    const tagBITMAPINFOHEADER &ihead = Bhead.ihead;
    string& fname = Img.name();

    bool dflg = true;

    if (dflg) printf("putbitmap()\n");

    if ((fp = fopen(fname.c_str(), "wb")) == NULL) {
        printf("FILE OPEN ERROR %s \n",  fname.c_str());
        return(ERROR);
    }
    if (dflg) printf("FILE NAME %s \n",   fname.c_str());

    fwrite(&fhead.bfType,      2, 1, fp);
    fwrite(&fhead.bfSize,      4, 1, fp); 
    fwrite(&fhead.bfReserved1, 2, 1, fp); 
    fwrite(&fhead.bfReserved2, 2, 1, fp);
    fwrite(&fhead.bf0ffBits,   4, 1, fp); 
    fwrite(&ihead, 40, 1, fp);

    if (size.y != (int)ihead.biHeight) { 
        printf("size.y different %d %d\n", size.x,(int)ihead.biHeight); 
        return(ERROR); 
    } 
    if (dflg) printf("size.x size.y %d %d \n", size.x, size.y); 

    int nbits  = fhead.bf0ffBits;
        nbits -= (14 + 40);
    if (Bhead.nmaps != nbits) {
        printf("ERROR"); 
    }
    fwrite(Bhead.map, 1, nbits, fp); 

    for (int iy = size.y - 1; iy >= 0; iy --) {
        int position = fhead.bf0ffBits + size.x * (size.y - (iy + 1));
        fseek(fp, position, SEEK_SET);
        for (int ix = 0; ix < size.x; ix ++) {
            unsingned char Dp = (unsigned char)(imgdat(ix, iy));
            fwrite(&Dp, 1, 1, fp);
        }
    }
    fclose(fp);
    if (dflg) printf("size.x size.y %d %d \n", size.x, size.y); 
    return(NORMAL);
}


int generate_defaultBMPheader(BmpHeader& Bhead) {

    int width  = contlinp.imgsize.width;
    int height = contlinp.imgsize.height;
    const int outbmpbits = 8;
    int line_byte = width * outbmpbits / 8;
    if ((line_byte % 4) != 0) line_byte += 4-(line_byte % 4);

    Bhead.fhead.bfType = 19778; 
    Bhead.fhead.bfSize = sizeof(tagBITMAPFILEHEADER) 
                        + sizeof(tagBITMAPINFOHEADER)
                        + line_byte * height + (256*4);
    Bhead.fhead.bfReserved1    = 0;
    Bhead.fhead.bfReserved2    = 0;
    Bhead.fhead.bf0ffBits      = 1078;
    Bhead.ihead.biSize         = sizeof(tagBITMAPINFOHEADER); 
    Bhead.ihead.biWidth        = width; 
    Bhead.ihead.biHeight       = height; 
    Bhead.ihead.biPlanes       = 1; 
    Bhead.ihead.biBitCount     = outbmpbits; 
    Bhead.ihead.biCompression  = 0; 
    Bhead.ihead.biSizeImage    = line_byte * height; 
    Bhead.ihead.biXPixPerMeter = 0; 
    Bhead.ihead.biYPixPerMeter = 0; 
    Bhead.ihead.biClrUsed      = 0; 
    Bhead.ihead.biClrImportant = 0; 

    int nbytes   = Bhead.fhead.bf0ffBits - (14 + 40); 
    Bhead.map   = (char *)malloc( nbytes ); 
    Bhead.nmaps = nbytes;

   /* set Bbit-grayscale palette */ 
    for (int i = 0; i < nbytes; i += 4) { 
        Bhead.map[i]     = (int) (i/4); /* R */
        Bhead.map[i + 1] = (int) (i/4); /* G */
        Bhead.map[i + 2] = (int) (i/4); /* B */
        Bhead.map[i + 3] = 0;
    }
    return 1;
}


