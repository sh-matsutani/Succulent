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

//----------------------------------------------------------------------------
//  qsimplex Qsmp 
//----------------------------------------------------------------------------
qsimplex::qsimplex(const vectZ2& Ssize,
                   const vectR2& Smax,
                   const vectR2& Smin,
                   const vectR2& dS) {
    setby(Ssize, Smax, Smin, dS);
}

void qsimplex::setby(const vectZ2& Ssize,
                     const vectR2& Smax,
                     const vectR2& Smin,
                     const vectR2& dS) {
    Ssize_   = Ssize;
    Smax_    = Smax;
    Smin_    = Smin;
    dB_      = dS;
    nXs_     = Ssize_.x;
    npoints_ = Ssize_.x * Ssize_.y;
}

vectZ2 qsimplex::ipos(const isequence& ipnt) const {
     int iy =  ipnt() / nXs_;
     int ix =  ipnt() % nXs_;
     return vectZ2(ix, iy);
}

vectR2 qsimplex::dpos(const isequence& ipnt) const {
     int iy =  ipnt() / nXs_;
     int ix =  ipnt() % nXs_;
     double dx = ix * dB_.x + Smin_.x;
     double dy = iy * dB_.y + Smin_.y;
     return vectR2(dx, dy);
}

isequence qsimplex::iserial(const vectZ2& ivct) const {
    vectZ2 jvct = ivct + Ssize_;
    return isequence((jvct.x % Ssize_.x) + (jvct.y % Ssize_.y) * nXs_); 
}

isequence qsimplex::iserial(int ix, int iy) const {
    int jx = ix + Ssize_.x;
    int jy = iy + Ssize_.y;
    return isequence((jx % Ssize_.x) + (jy % Ssize_.y) * nXs_); 
}

void qsimplex::print() const {
    Ssize_.print();
    Smax_.print();
    Smin_.print();
    dB_.print();
    cout << " " << nXs_  << ", ";
    cout << " " << npoints_ << ", " << endl;
}

void qsimplex::print(ofstream& fout) const {
    Ssize_.print(fout);
    Smax_.print(fout);
    Smin_.print(fout);
    dB_.print(fout);
    fout << " " << nXs_  << ", ";
    fout << " " << npoints_ << ", " << endl;
}

void qsimplex::write(ofstream& fout) const {
    Ssize_.write(fout);
    Smax_.write(fout);
    Smin_.write(fout);
    dB_.write(fout);
    fout.write((char*) &nXs_,     sizeof nXs_);
    fout.write((char*) &npoints_, sizeof npoints_);
}

void qsimplex::read(ifstream& fin) {
    Ssize_.read(fin);
    Smax_.read(fin);
    Smin_.read(fin);
    dB_.read(fin);
    fin.read((char*) &nXs_,     sizeof nXs_);
    fin.read((char*) &npoints_, sizeof npoints_);
//  print();
}

//----------------------------------------------------------------------------
//  qsimplexZero QsmpZ 
//----------------------------------------------------------------------------

void qsimplexZero::print() const {
    cout << "qsimplexZero " << endl;
    qsimplex::print();
}

void qsimplexZero::print(ofstream& fout) const {
    fout << "qsimplexZero " << endl;
    qsimplex::print(fout);
}

vectZ2 qsimplexZero::ipos(const isequenceZero& ipnt) const {
    return qsimplex::ipos(ipnt);
}

vectR2 qsimplexZero::dpos(const isequenceZero& ipnt) const {
    return qsimplex::dpos(ipnt);
}

isequenceZero qsimplexZero::iserial(const vectZ2& ivct) const {
    return isequenceZero(qsimplex::iserial(ivct)());
}

isequenceZero qsimplexZero::iserial(int ix, int iy) const {
     return isequenceZero(qsimplex::iserial(ix, iy)());
}

//----------------------------------------------------------------------------
//  qsimplexIx QsmpIx  for x-vector field i.e., (0,1) and Z for x, I for y
//----------------------------------------------------------------------------
void QsmpIx::print() const {
    cout << "qsimplexIx " << endl;
    qsimplex::print();
}

void QsmpIx::print(ofstream& fout) const {
    fout << "QsmplexIx " << endl;
    qsimplex::print(fout);
}

vectZ2 QsmpIx::ipos(const iSqIx& ipnt) const {
    int ix =  ipnt() % nXs_;
    int iy =  ipnt() / nXs_;
    return vectZ2(ix, iy);
}

vectR2 QsmpIx::dpos(const iSqIx& ipnt) const {
    int    ix =  ipnt() % nXs_;
    int    iy =  ipnt() / nXs_;
    double dx =  ix        * dB_.x + Smin_.x;
    double dy = (iy + 0.5) * dB_.y + Smin_.y;
    return vectR2(dx, dy);
}

iSqIx QsmpIx::iserial(const vectZ2& ivct) const {
    return iSqIx(qsimplex::iserial(ivct)());
}

iSqIx QsmpIx::iserial(int ix, int iy) const {
     return iSqIx(qsimplex::iserial(ix, iy)());
}

//----------------------------------------------------------------------------
//  qsimplexIy QsmpIy for y-vector field i.e., (1,0) and Z for y, I for x
//----------------------------------------------------------------------------

void QsmpIy::print() const {
    cout << "qsimplexIy " << endl;
    qsimplex::print();
}

void QsmpIy::print(ofstream& fout) const {
    fout << "QsmplexIy " << endl;
    qsimplex::print(fout);
}

vectZ2 QsmpIy::ipos(const iSqIy& ipnt) const {
    int ix = ipnt() % nXs_;
    int iy = ipnt() / nXs_;
    return vectZ2(ix, iy);
}

vectR2 QsmpIy::dpos(const iSqIy& ipnt) const {
    int ix = ipnt() % nXs_;
    int iy = ipnt() / nXs_;
    double dx = (ix + 0.5) * dB_.x + Smin_.x;
    double dy =  iy        * dB_.y + Smin_.y;
    return vectR2(dx, dy);
}

iSqIy QsmpIy::iserial(const vectZ2& ivct) const {
    return iSqIy(qsimplex::iserial(ivct)());
}

iSqIy QsmpIy::iserial(int ix, int iy) const {
    return iSqIy(qsimplex::iserial(ix, iy)());
}


//----------------------------------------------------------------------------
//  qsimplexII QsmpII 
//----------------------------------------------------------------------------

void QsmpII::print() const {
    cout << "qsimplexII " << endl;
    qsimplex::print();
}

void QsmpII::print(ofstream& fout) const {
    fout << "QsmplexII " << endl;
    qsimplex::print(fout);
}

vectZ2 QsmpII::ipos(const iSqII& ipnt) const {
    return qsimplex::ipos(ipnt);
}

vectZ2 QsmpII::ipos(const vectR2& dpos) const {
    int ix = (int)((dpos.x - Smin_.x) / dB_.x);
    int iy = (int)((dpos.y - Smin_.y) / dB_.y);
    return vectZ2(ix, iy); 
}

vectR2 QsmpII::dpos(const iSqII& ipnt) const {
    int ix = ipnt() % nXs_;
    int iy = ipnt() / nXs_;
    double dx = (ix + 0.5) * dB_.x + Smin_.x;
    double dy = (iy + 0.5) * dB_.y + Smin_.y;
    return vectR2(dx, dy);
}

iSqII QsmpII::iserial(const vectZ2& ivct) const {
    return iSqII(qsimplex::iserial(ivct)());
}

iSqII QsmpII::iserial(int ix, int iy) const {
     return iSqII(qsimplex::iserial(ix, iy)());
}
