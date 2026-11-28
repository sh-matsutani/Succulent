#include <iostream>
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

square::square(const vectZ2& Ssize,
           const vectR2& Smax,
           const vectR2& Smin) {
    setby(Ssize, Smax, Smin);
}

void square::setby(const vectZ2& Ssize,
                      const vectR2& Smax,
                      const vectR2& Smin) {
    Ssize_ = Ssize;
    Smax_  = Smax;
    Smin_  = Smin;
    dB_    = (Smax_ -  Smin_);
    dB_.x /= Ssize_.x;
    dB_.y /= Ssize_.y;

    SpZ_.setby(  Ssize_, 
                 Smax_ - dB_ / 2.0, 
                 Smin_ + dB_ / 2.0, 
                 dB_);
    SpIx_.setby(Ssize_, 
                 Smax_ - dB_ / 2.0, 
                 Smin_ + dB_ / 2.0, 
    //           Smax_ - vectR2(0.0, dB_.y / 2.0),  fixed by 2026.10
    //           Smin_ + vectR2(0.0, dB_.y / 2.0),  fixed by 2026.10
                 dB_);
    SpIy_.setby(Ssize_, 
                 Smax_ - dB_ / 2.0, 
                 Smin_ + dB_ / 2.0, 
    //           Smax_ - vectR2(dB_.x / 2.0, 0.0),  fixed by 2026.10
    //           Smin_ + vectR2(dB_.x / 2.0, 0.0),  fixed by 2026.10
                 dB_);
    SpII_.setby(Ssize_, 
                 Smax_ - dB_ / 2.0, 
                 Smin_ + dB_ / 2.0, 
                 dB_);
/*
    SpZ_.setby( Ssize_, Smax_, Smin_, dB_);
    SpIx_.setby(Ssize_, Smax_, Smin_, dB_);
    SpIy_.setby(Ssize_, Smax_, Smin_, dB_);
    SpII_.setby(Ssize_, Smax_, Smin_, dB_);
*/
}

void square::print() const {
    cout << "square : ";
    Ssize_.print();
    Smax_.print();
    Smin_.print();
    dB_.print();
    SpZ_.print();
    cout << endl;
}

void square::print(ofstream& fout) const {
    fout << "square : ";
    Ssize_.print(fout);
    Smax_.print(fout);
    Smin_.print(fout);
    dB_.print(fout);
    SpZ_.print(fout);
    fout << endl; 
}

void square::write(ofstream& fout) const {
    Ssize_.write(fout);
    Smax_.write(fout);
    Smin_.write(fout);
    dB_.write(fout);
    SpZ_.write(fout);
    SpIx_.write(fout);
    SpIy_.write(fout);
    SpII_.write(fout);
}

void square::read(ifstream& fin) {
    Ssize_.read(fin);
    Smax_.read(fin);
    Smin_.read(fin);
    dB_.read(fin);
    SpZ_.read(fin);
    SpIx_.read(fin);
    SpIy_.read(fin);
    SpII_.read(fin);
}

// I -> I (gradient(), convertSV())
iSqII square::IIpo(const iSqIx& iIx) const {
    return SpII_.iserial(SpIx_.ipos(iIx) + vectZ2(  0, 0 ));
}

iSqII square::IImo(const iSqIx& iIx) const{
    return SpII_.iserial(SpIx_.ipos(iIx) + vectZ2( -1, 0));
}

iSqII square::IIop(const iSqIy& iIy) const{
    return SpII_.iserial(SpIy_.ipos(iIy) + vectZ2(  0, 0));
}

iSqII square::IIom(const iSqIy& iIy) const{
    return SpII_.iserial(SpIy_.ipos(iIy) + vectZ2(  0, -1));
}


// II -> I (divergence(), convertSV(), inverseMatrixPCGM())
iSqIx square::Ixpo(const iSqII& iII) const {
    return SpIx_.iserial(SpII_.ipos(iII) + vectZ2(  1, 0));
}

iSqIx square::Ixmo(const iSqII& iII) const {
    return SpIx_.iserial(SpII_.ipos(iII) + vectZ2(  0, 0));
}

iSqIy square::Iyop(const iSqII& iII) const {
    return SpIy_.iserial(SpII_.ipos(iII) + vectZ2(  0, 1));
}

iSqIy square::Iyom(const iSqII& iII) const {
    return SpIy_.iserial(SpII_.ipos(iII) + vectZ2( 0, 0));
}



// Zero -> II (for sheaf<Z,V> convert)
iSqII square::IIpp(const iSqZ& iZ) const {
    return SpII_.iserial(SpZ_.ipos(iZ) + vectZ2( 0, 0 ));
}

iSqII square::IImp(const iSqZ& iZ) const {
    return SpII_.iserial(SpZ_.ipos(iZ) + vectZ2( -1, 0 ));
}

iSqII square::IIpm(const iSqZ& iZ) const {
    return SpII_.iserial(SpZ_.ipos(iZ) + vectZ2( 0, -1));
}

iSqII square::IImm(const iSqZ& iZ) const {
    return SpII_.iserial(SpZ_.ipos(iZ) + vectZ2( -1, -1));
}


//Zero --> Ix
iSqIx square::Ixop(const iSqZ& iZ) const {
    return SpIx_.iserial(SpZ_.ipos(iZ) + vectZ2(0, 0));
}
iSqIx square::Ixom(const iSqZ& iZ) const {
    return SpIx_.iserial(SpZ_.ipos(iZ) + vectZ2(0, -1));
}

//Zero --> Iy
iSqIy square::Iypo(const iSqZ& iZ) const {
    return SpIy_.iserial(SpZ_.ipos(iZ) + vectZ2(0, 0));
}

iSqIy square::Iymo(const iSqZ& iZ) const {
    return SpIy_.iserial(SpZ_.ipos(iZ) + vectZ2(-1, 0));
}


// Zero -> Zero
iSqZ square::Zpo(const iSqZ& iZ) const { 
    return SpZ_.iserial(SpZ_.ipos(iZ) + vectZ2( 1,  0));
}

iSqZ square::Zop(const iSqZ& iZ) const {
    return SpZ_.iserial(SpZ_.ipos(iZ) + vectZ2( 0,  1));
}

iSqZ square::Zoo(const iSqZ& iZ) const {
    return SpZ_.iserial(SpZ_.ipos(iZ) + vectZ2( 0,  0));
}

iSqZ square::Zmo(const iSqZ& iZ) const {
    return SpZ_.iserial(SpZ_.ipos(iZ) + vectZ2(-1,  0));
}

iSqZ square::Zom(const iSqZ& iZ) const {
    return SpZ_.iserial(SpZ_.ipos(iZ) + vectZ2( 0, -1));
}


// I -> I
iSqIx square::Ixpo(const iSqIx& iIx) const {
    return SpIx_.iserial(SpIx_.ipos(iIx) + vectZ2( 1, 0 ));
}

iSqIx square::Ixmo(const iSqIx& iIx) const {
    return SpIx_.iserial(SpIx_.ipos(iIx) + vectZ2( -1, 0));
}

iSqIy square::Iyop(const iSqIy& iIy) const {
    return SpIy_.iserial(SpIy_.ipos(iIy) + vectZ2( 0, 1 ));
}

iSqIy square::Iyom(const iSqIy& iIy) const {
    return SpIy_.iserial(SpIy_.ipos(iIy) + vectZ2( 0, -1));
}



// II -> II
iSqII square::IIpo(const iSqII& iII) const {
    return SpII_.iserial(SpII_.ipos(iII) + vectZ2( 1, 0));
}

iSqII square::IIop(const iSqII& iII) const {
    return SpII_.iserial(SpII_.ipos(iII) + vectZ2( 0, 1));
}

iSqII square::IIoo(const iSqII& iII) const {
    return SpII_.iserial(SpII_.ipos(iII) + vectZ2( 0, 0));
}

iSqII square::IImo(const iSqII& iII) const {
    return SpII_.iserial(SpII_.ipos(iII) + vectZ2( -1, 0));
}

iSqII square::IIom(const iSqII& iII) const {
    return SpII_.iserial(SpII_.ipos(iII) + vectZ2( 0, -1));
}

//
iSqII square::IIpp(const iSqII& iII) const {
    return SpII_.iserial(SpII_.ipos(iII) + vectZ2( 1, 1));
}

iSqII square::IImm(const iSqII& iII) const {
    return SpII_.iserial(SpII_.ipos(iII) + vectZ2(-1,-1));
}

iSqII square::IIpm(const iSqII& iII) const {
    return SpII_.iserial(SpII_.ipos(iII) + vectZ2( 1,-1));
}

iSqII square::IImp(const iSqII& iII) const {
    return SpII_.iserial(SpII_.ipos(iII) + vectZ2( -1, 1));
}


// I -> Zero
iSqZ square::Zpo(const iSqIx& iIx) const {
    return SpZ_.iserial(SpIx_.ipos(iIx) + vectZ2( 1, 0));
}

iSqZ square::Zmo(const iSqIx& iIx) const {
    return SpZ_.iserial(SpIx_.ipos(iIx) + vectZ2( 0, 0));
}

iSqZ square::Zop(const iSqIy& iIy) const {
    return SpZ_.iserial(SpIy_.ipos(iIy) + vectZ2( 0, 1));
}

iSqZ square::Zom(const iSqIy& iIy) const {
    return SpZ_.iserial(SpIy_.ipos(iIy) + vectZ2( 0, 0));
}


// II -> Zero (m:0, p:1?)

iSqZ square::Zpp(const iSqII& iII) const {
    return SpZ_.iserial(SpII_.ipos(iII) + vectZ2( 1, 1));
}

iSqZ square::Zmp(const iSqII& iII) const {
    return SpZ_.iserial(SpII_.ipos(iII) + vectZ2( 0, 1));
}

iSqZ square::Zpm(const iSqII& iII) const {
    return SpZ_.iserial(SpII_.ipos(iII) + vectZ2( 1, 0));
}

iSqZ square::Zmm(const iSqII& iII) const {
    return SpZ_.iserial(SpII_.ipos(iII) + vectZ2( 0, 0));
}

