#include <iostream>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <strstream>
#include <complex>
#include <vector>
#include <stack>
#include <list>
#include <string>
#include <cassert>

using namespace std;

#include "cmplex.h"
#include "vectII.h"
#include "qsimplex.h"
#include "square.h"
#include "sheaf.h"
#include "imgdata.h"
#include "tobmp.h"


int tobmp::operator()(const imgdata& Img) {

    FILE       *fp;
    BmpHeader  Bhead;

    const square& S = Img.S();
    generate_BMPheader(S, Bhead); 
    const tagBITMAPFILEHEADER &fhead = Bhead.fhead;
    const tagBITMAPINFOHEADER &ihead = Bhead.ihead;
    const string& fname = Img.name();
    const vectZ2& size  = Img.S().Ssize();

    bool dflg = false;   // true: messages of putbitmap
    //cout << "test01" << endl;

    if (dflg) printf("putbitmap()\n");
    //cout << "test02" << endl;

    if ((fp = fopen(fname.c_str(), "wb")) == NULL) {
        fprintf(stderr, "FILE OPEN ERROR %s \n",  fname.c_str());
        return(0);
    }
    //cout << "test03" << endl;
    if (dflg) printf("FILE NAME %s \n",   fname.c_str());

    fwrite(&fhead.bfType,      2, 1, fp);
    fwrite(&fhead.bfSize,      4, 1, fp); 
    fwrite(&fhead.bfReserved1, 2, 1, fp); 
    fwrite(&fhead.bfReserved2, 2, 1, fp);
    fwrite(&fhead.bf0ffBits,   4, 1, fp); 
    fwrite(&ihead, 40, 1, fp);
    //cout << "test04" << endl;

    if (size.y != (int)ihead.biHeight) { 
        fprintf(stderr, "size.y different %d %d\n", size.x,(int)ihead.biHeight); 
        return(0); 
    } 
    if (dflg) printf("size.x size.y %d %d \n", size.x, size.y); 

    int nbits  = fhead.bf0ffBits;
        nbits -= (14 + 40);
    if (Bhead.nmaps != nbits) {
        fprintf(stderr, "ERROR\n"); 
    }
    //cout << "test05" << endl;
    fwrite(Bhead.map, 1, nbits, fp); 

    //cout << "test06" << endl;
    for (int iy = size.y - 1; iy >= 0; iy --) {
        int position = fhead.bf0ffBits + size.x * (size.y - (iy + 1));
        fseek(fp, position, SEEK_SET);
        for (int ix = 0; ix < size.x; ix ++) {
            unsigned char Dp = (unsigned char)(Img(ix, iy));
            fwrite(&Dp, 1, 1, fp);
        }
    }
    fclose(fp);
    if (dflg) printf("size.x size.y %d %d \n", size.x, size.y); 
    return(1);
}


int tobmp::operator()(const digdata& Img) {

    FILE       *fp;
    BmpHeader  Bhead;
    //cout << "test00" << endl;

    const square& S = Img.S();
    generate_BMPheader(S, Bhead); 
    const tagBITMAPFILEHEADER &fhead = Bhead.fhead;
    const tagBITMAPINFOHEADER &ihead = Bhead.ihead;
    const string& fname = Img.name();
    const vectZ2& size  = Img.S().Ssize();

    bool dflg = false;   // true: messages of putbitmap
    //cout << "test01" << endl;

    if (dflg) printf("putbitmap()\n");
    //cout << "test02" << endl;

    if ((fp = fopen(fname.c_str(), "wb")) == NULL) {
        fprintf(stderr, "FILE OPEN ERROR %s \n",  fname.c_str());
        return(0);
    }
    //cout << "test03" << endl;
    if (dflg) printf("FILE NAME %s \n",   fname.c_str());

    fwrite(&fhead.bfType,      2, 1, fp);
    fwrite(&fhead.bfSize,      4, 1, fp); 
    fwrite(&fhead.bfReserved1, 2, 1, fp); 
    fwrite(&fhead.bfReserved2, 2, 1, fp);
    fwrite(&fhead.bf0ffBits,   4, 1, fp); 
    fwrite(&ihead, 40, 1, fp);
    //cout << "test04" << endl;

    if (size.y != (int)ihead.biHeight) { 
        fprintf(stderr, "size.y different %d %d\n", size.x,(int)ihead.biHeight); 
        return(0); 
    } 
    if (dflg) printf("size.x size.y %d %d \n", size.x, size.y); 

    int nbits  = fhead.bf0ffBits;
        nbits -= (14 + 40);
    if (Bhead.nmaps != nbits) {
        fprintf(stderr, "ERROR\n"); 
    }
    //cout << "test05" << endl;
    fwrite(Bhead.map, 1, nbits, fp); 

    //cout << "test06" << endl;
    for (int iy = size.y - 1; iy >= 0; iy --) {
        int position = fhead.bf0ffBits + size.x * (size.y - (iy + 1));
        fseek(fp, position, SEEK_SET);
        for (int ix = 0; ix < size.x; ix ++) {
            unsigned char Dp = (unsigned char)(Img(ix, iy));
            if (inverseBW_) Dp = (unsigned char)(255-Img(ix, iy));
            fwrite(&Dp, 1, 1, fp);
        }
    }
    fclose(fp);
    if (dflg) printf("size.x size.y %d %d \n", size.x, size.y); 
    return(1);
}



int tobmp::generate_BMPheader(const square& S, BmpHeader& Bhead) {

    const vectZ2& size  = S.Ssize();
    int width  = size.x;
    int height = size.y;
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


