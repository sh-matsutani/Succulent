#ifndef square_included
#define square_included

#include "square_def.h"

class square {
    vectZ2   Ssize_;
    vectR2   Smin_;
    vectR2   Smax_;
    vectR2   dB_;
    QsmpZ    SpZ_;
    QsmpIx   SpIx_;
    QsmpIy   SpIy_;
    QsmpII   SpII_;

public:
    square(){}
    square(const vectZ2& Lsize,
           const vectR2& Lmax,
           const vectR2& Lmin);
    ~square(){}
    void  setby(const vectZ2& Ssize,
                const vectR2& Smax,
                const vectR2& Smin);
    const vectZ2& Ssize()    const { return Ssize_; }
    const vectZ2& nBrickes() const { return Ssize_; }
    const vectR2& dBricke()  const { return dB_;    }
    const vectR2& dB()       const { return dB_;    }
    const vectR2& dS()       const { return dB_;    }
    const vectR2& Smin()     const { return Smin_;  }
    const vectR2& Smax()     const { return Smax_;  }
    QsmpZ& SpZ()     { return SpZ_;   }
    QsmpIx& SpIx() { return SpIx_; }
    QsmpIy& SpIy() { return SpIy_; }
    QsmpII& SpII() { return SpII_; }
    const QsmpZ&  SpZ()  const { return SpZ_;   }
    const QsmpIx& SpIx() const { return SpIx_; }
    const QsmpIy& SpIy() const { return SpIy_; }
    const QsmpII& SpII() const { return SpII_; }

    void print() const;
    void print(ofstream& fout) const;
    void write(ofstream& fout) const;
    void read(ifstream& fin);

    // I -> I (divergence(), convertSV(), inverseMatrixPCGM())
    //iSqIx Ixop(const iSqIx& iI) const;
    //iSqIx Ixom(const iSqIx& iI) const;
    iSqIx Ixpo(const iSqIx& iI) const;
    iSqIx Ixmo(const iSqIx& iI) const;
    //iSqIy Iypo(const iSqIy& iI) const;
    //iSqIy Iymo(const iSqIy& iI) const;
    iSqIy Iyop(const iSqIy& iI) const;
    iSqIy Iyom(const iSqIy& iI) const;

    // I -> II (gradient(), convertSV())
    iSqII IIpo(const iSqIx& iIx) const;
    iSqII IImo(const iSqIx& iIx) const;
    iSqII IIop(const iSqIy& iIy) const;
    iSqII IIom(const iSqIy& iIy) const;

    // Zero -> II (convert)
    iSqII IIpp(const iSqZ& iZ) const;
    iSqII IImp(const iSqZ& iZ) const;
    iSqII IIpm(const iSqZ& iZ) const;
    iSqII IImm(const iSqZ& iZ) const;

    //Zero --> Ix (convert)
    iSqIx Ixop(const iSqZ& iZ) const;
    iSqIx Ixom(const iSqZ& iZ) const;

    //Zero --> Iy (convert)
    iSqIy Iypo(const iSqZ& iZ) const;
    iSqIy Iymo(const iSqZ& iZ) const;
        

// Use it.

    // Zero -> Zero (not used)
    iSqZ Zpo(const iSqZ& iZ) const;
    iSqZ Zop(const iSqZ& iZ) const;
    iSqZ Zoo(const iSqZ& iZ) const;
    iSqZ Zmo(const iSqZ& iZ) const;
    iSqZ Zom(const iSqZ& iZ) const;

    // II -> II
    iSqII IIpo(const iSqII& iII) const;
    iSqII IIop(const iSqII& iII) const;
    iSqII IIoo(const iSqII& iII) const;
    iSqII IImo(const iSqII& iII) const;
    iSqII IIom(const iSqII& iII) const;
    iSqII IIpp(const iSqII& iII) const;
    iSqII IImm(const iSqII& iII) const;
    iSqII IImp(const iSqII& iII) const;
    iSqII IIpm(const iSqII& iII) const;

    //II --> Ix (convert)
    //iSqIx Ixop(const iSqII& iII) const;
    //iSqIx Ixom(const iSqII& iII) const;
    iSqIx Ixpo(const iSqII& iII) const;
    iSqIx Ixmo(const iSqII& iII) const;

    //Zero --> Iy (convert)
    //iSqIy Iypo(const iSqII& iII) const;
    //iSqIy Iymo(const iSqII& iII) const;
    iSqIy Iyop(const iSqII& iII) const;
    iSqIy Iyom(const iSqII& iII) const;

    // I -> Zero
    iSqZ Zpo(const iSqIx& iIx) const;
    iSqZ Zmo(const iSqIx& iIx) const;
    iSqZ Zop(const iSqIy& iIy) const;
    iSqZ Zom(const iSqIy& iIy) const;

    // II -> Zero
    iSqZ Zpp(const iSqII& iII) const;
    iSqZ Zmp(const iSqII& iII) const;
    iSqZ Zpm(const iSqII& iII) const;
    iSqZ Zmm(const iSqII& iII) const;

};

#endif
