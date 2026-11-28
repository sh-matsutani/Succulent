#ifndef tobmp_INCLUDED
#define tobmp_INCLUDED

//namespace imgfiledbasic {


class tagBITMAPFILEHEADER{ 
 public:
    unsigned short bfType; 
    unsigned int   bfSize; 
    unsigned short bfReserved1; 
    unsigned short bfReserved2; 
    unsigned int   bf0ffBits; 
}; 

class tagBITMAPINFOHEADER { 
 public:
    unsigned int   biSize; 
    int            biWidth; 
    int            biHeight; 
    unsigned short biPlanes; 
    unsigned short biBitCount; 
    unsigned int   biCompression; 
    unsigned int   biSizeImage; 
    int            biXPixPerMeter; 
    int            biYPixPerMeter; 
    unsigned int   biClrUsed; 
    unsigned int   biClrImportant; 
}; 


class BmpHeader{ 
 public:
    struct tagBITMAPFILEHEADER fhead; 
    struct tagBITMAPINFOHEADER ihead; 
    char   *map; 
    int    nmaps; 
}; 

class tobmp {
    BmpHeader Bheader;
    bool      inverseBW_;
 public:
    tobmp() : inverseBW_(false) {}
    ~tobmp() {}
    void inverseBW(const bool& onoff) { inverseBW_ = onoff; }
    int operator()(const imgdata& Img);
    int operator()(const digdata& Img);
    int generate_BMPheader(const square& S, BmpHeader& Bhead); 
};

//}
#endif
