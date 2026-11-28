#include <iostream>
#include <fstream>
#include <strstream>
#include <complex>
#include <vector>
#include <stack>
#include <list>
#include <type_traits>
#include <string>
#include <cassert>

using namespace std;

#include "cmplex.h"
#include "vectII.h"
#include "qsimplex.h"
#include "square.h"
#include "sheaf.h"

template<>
  void sheaf<QsmpZ, double>::setby(const square& S) {
      Sq_    = &S;
      Spq_   = &S.SpZ();
      ndata_ = Spq_->npoints();
      oq_ = new double[ ndata_ ];
      valinit();
  }

template<>
  void sheaf<QsmpZ, int>::setby(const square& S) {
      Sq_    = &S;
      Spq_   = &S.SpZ();
      ndata_ = Spq_->npoints();
      oq_ = new int[ ndata_ ];
      valinit();
  }

template<>
  void sheaf<QsmpIx, int>::setby(const square& S) {
      Sq_    = &S;
      Spq_   = &S.SpIx();
      ndata_ = Spq_->npoints();
      oq_ = new int[ ndata_ ];
      valinit();
  }

template<>
  void sheaf<QsmpIx, double>::setby(const square& S) {
      Sq_    = &S;
      Spq_   = &S.SpIx();
      ndata_ = Spq_->npoints();
      oq_ = new double[ ndata_ ];
      valinit();
  }

template<>
  void sheaf<QsmpIy, int>::setby(const square& S) {
      Sq_    = &S;
      Spq_   = &S.SpIy();
      ndata_ = Spq_->npoints();
      oq_ = new int[ ndata_ ];
      valinit();
  }

template<>
  void sheaf<QsmpIy, double>::setby(const square& S) {
      Sq_    = &S;
      Spq_   = &S.SpIy();
      ndata_ = Spq_->npoints();
      oq_ = new double[ ndata_ ];
      valinit();
  }


template<>
  void sheaf<QsmpII, int>::setby(const square& S) {
      Sq_    = &S;
      Spq_   = &S.SpII();
      ndata_ = Spq_->npoints();
      oq_ = new int[ ndata_ ];
      valinit();
  }

template<>
  void sheaf<QsmpII, double>::setby(const square& S) {
      Sq_    = &S;
      Spq_   = &S.SpII();
      ndata_ = Spq_->npoints();
      oq_ = new double[ ndata_ ];
      valinit();
  }

template<>
  void sheaf<QsmpZ, vectR2>::setby(const square& S) {
      Sq_    = &S;
      Spq_   = &S.SpZ();
      ndata_ = Spq_->npoints();
      oq_ = new vectR2[ ndata_ ];
      valinit();
  }

template<>
vectR2 sheaf<QsmpZ, vectR2>::operator()(const vectR2& pnt) const{
    const sheaf<QsmpZ, vectR2>& This = *this;

    double dix = (pnt.x - Spq_->Smin().x) / Spq_->dS().x;
    double diy = (pnt.y - Spq_->Smin().y) / Spq_->dS().y;
    int ix = (int) dix;
    int iy = (int) diy;

    double perx = dix - ix;
    double pery = diy - iy;
    vectR2 rtnv
     = ((1.0 - perx) * (1.0 - pery)) * This(ix,     iy)
     + (perx         * (1.0 - pery)) * This(ix + 1, iy)
     + ((1.0 - perx) * pery        ) * This(ix,     iy + 1)
     + (perx         * pery        ) * This(ix + 1, iy + 1);
    return rtnv;
}

/*
template<>
double sheaf<QsmpZ, double>::operator()(const vectR2& pnt) const{
    const sheaf<QsmpZ, double>& This = *this;

    double dix = (pnt.x - Spq_->Smin().x) / Spq_->dS().x;
    double diy = (pnt.y - Spq_->Smin().y) / Spq_->dS().y;
    int ix = (int) dix;
    int iy = (int) diy;

    double perx = dix - ix;
    double pery = diy - iy;
    double rtnd 
     = ((1.0 - perx) * (1.0 - pery)) * This(ix,     iy)
     + ( perx        * (1.0 - pery)) * This(ix + 1, iy)
     + ((1.0 - perx) * pery        ) * This(ix,     iy + 1)
     + ( perx        * pery        ) * This(ix + 1, iy + 1);
    return rtnd;
}

template<>
vectR2 sheaf<QsmpZ, vectR2>::operator()
             (const double& dx, const double& dy) const{
    const sheaf<QsmpZ, vectR2>& This = *this;

    double dix = (dx - Spq_->Smin().x) / Spq_->dS().x;
    double diy = (dy - Spq_->Smin().y) / Spq_->dS().y;
    int ix = (int) dix;
    int iy = (int) diy;

    double perx = dix - ix;
    double pery = diy - iy;
    vectR2 rtnv;
    rtnv
     = ((1.0 - perx) * (1.0 - pery)) * This(ix,     iy    )
     + ( perx        * (1.0 - pery)) * This(ix + 1, iy    )
     + ((1.0 - perx) * pery        ) * This(ix,     iy + 1)
     + (perx         * pery        ) * This(ix + 1, iy + 1);
    return rtnv;
}

template<>
double sheaf<QsmpZ, double>::operator()
            (const double& dx, const double& dy) const{
    const sheaf<QsmpZ, double>& This = *this;

    double dix = (dx - Spq_->Smin().x) / Spq_->dS().x;
    double diy = (dy - Spq_->Smin().y) / Spq_->dS().y;
    int ix = (int) dix;
    int iy = (int) diy;

    double perx = dix - ix;
    double pery = diy - iy;
    double rtnd 
  = (1.0 - perx) * (1.0 - pery) * This(ix,     iy)
  + perx         * (1.0 - pery) * This(ix + 1, iy)
  + (1.0 - perx) * pery         * This(ix,     iy + 1)
  +  perx        * pery         * This(ix + 1, iy + 1);
    return rtnd;
}
*/

template<> 
  sheaf<QsmpZ, vectR2>::sheaf(const square& S) {
      setby(S);
  }

template<> 
  sheaf<QsmpZ, vectR2>::sheaf(const sheaf<QsmpZ, vectR2>& f){
      setby(f);
  }

template<> 
  vectR2& sheaf<QsmpZ, vectR2>::operator()(const isequence& i) {
      return *(oq_ + i() );
  }
/*
template<> 
  const vectR2& sheaf<QsmpZ, vectR2>::operator()(const isequence& i) const {
      return *(oq_ + i() );
  }
*/

template<class Qsmplex, class Value> 
  Value  sheaf<Qsmplex, Value>::operator()(const double& dx, 
                                           const double& dy) const {
     vectR2 pnt(dx, dy);
     return sheaf<Qsmplex, Value>::operator()(pnt);
  }

template<class Qsmplex, class Value> 
  Value sheaf<Qsmplex, Value>::operator()(const vectR2& pnt) const{
    const sheaf<Qsmplex, Value>& This = *this;
    double dix = (pnt.x - Spq_->Smin().x) / Spq_->dS().x;
    double diy = (pnt.y - Spq_->Smin().y) / Spq_->dS().y;
    int ix = (int) dix;
    int iy = (int) diy;
    double perx = dix - ix;
    double pery = diy - iy;

    if constexpr (std::is_same_v<Qsmplex, QsmpZ>) {
      Value rtnd 
         = ((1.0 - perx) * (1.0 - pery)) * This(ix,     iy)
         + ( perx        * (1.0 - pery)) * This(ix + 1, iy)
         + ((1.0 - perx) * pery        ) * This(ix,     iy + 1)
         + ( perx        * pery        ) * This(ix + 1, iy + 1);
      return rtnd;
    } else if constexpr (std::is_same_v<Qsmplex, QsmpIx>) {
      if (pery > 0.5) {
        pery -= 0.5; 
        Value rtnd 
         = ((1.0 - perx) * (1.0 - pery)) * This(ix,     iy)
         + ( perx        * (1.0 - pery)) * This(ix + 1, iy)
         + ((1.0 - perx) * pery        ) * This(ix,     iy + 1)
         + ( perx        * pery        ) * This(ix + 1, iy + 1);
        return rtnd;
      } else {
        pery += 0.5; 
        Value rtnd 
         = ((1.0 - perx) * (1.0 - pery)) * This(ix,     iy - 1)
         + ( perx        * (1.0 - pery)) * This(ix + 1, iy - 1)
         + ((1.0 - perx) * pery        ) * This(ix,     iy)
         + ( perx        * pery        ) * This(ix + 1, iy);
        return rtnd;
      }
    } else if constexpr (std::is_same_v<Qsmplex, QsmpIy>) {
      if (perx > 0.5) {
        perx -= 0.5; 
        Value rtnd 
         = ((1.0 - perx) * (1.0 - pery)) * This(ix,     iy)
         + ( perx        * (1.0 - pery)) * This(ix + 1, iy)
         + ((1.0 - perx) * pery        ) * This(ix,     iy + 1)
         + ( perx        * pery        ) * This(ix + 1, iy + 1);
        return rtnd;
      } else {
        perx += 0.5; 
        Value rtnd 
         = ((1.0 - perx) * (1.0 - pery)) * This(ix - 1, iy)
         + ( perx        * (1.0 - pery)) * This(ix,     iy)
         + ((1.0 - perx) * pery        ) * This(ix - 1, iy + 1)
         + ( perx        * pery        ) * This(ix,     iy + 1);
        return rtnd;
      }
    } else if constexpr (std::is_same_v<Qsmplex, QsmpII>) {
      if (perx > 0.5 && pery > 0.5) {
        perx -= 0.5; 
        pery -= 0.5; 
        Value rtnd 
         = ((1.0 - perx) * (1.0 - pery)) * This(ix,     iy)
         + ( perx        * (1.0 - pery)) * This(ix + 1, iy)
         + ((1.0 - perx) * pery        ) * This(ix,     iy + 1)
         + ( perx        * pery        ) * This(ix + 1, iy + 1);
        return rtnd;
      } else if (perx > 0.5 && pery <= 0.5) {
        perx -= 0.5; 
        pery += 0.5; 
        Value rtnd 
         = ((1.0 - perx) * (1.0 - pery)) * This(ix,     iy - 1)
         + ( perx        * (1.0 - pery)) * This(ix + 1, iy - 1)
         + ((1.0 - perx) * pery        ) * This(ix,     iy)
         + ( perx        * pery        ) * This(ix + 1, iy);
        return rtnd;
      } else if (perx <= 0.5 && pery > 0.5) {
        perx += 0.5; 
        pery -= 0.5; 
        Value rtnd 
         = ((1.0 - perx) * (1.0 - pery)) * This(ix - 1, iy)
         + ( perx        * (1.0 - pery)) * This(ix,     iy)
         + ((1.0 - perx) * pery        ) * This(ix - 1, iy + 1)
         + ( perx        * pery        ) * This(ix,     iy + 1);
        return rtnd;
      } else {
        perx += 0.5; 
        pery += 0.5; 
        Value rtnd 
         = ((1.0 - perx) * (1.0 - pery)) * This(ix - 1, iy - 1)
         + ( perx        * (1.0 - pery)) * This(ix,     iy - 1)
         + ((1.0 - perx) * pery        ) * This(ix - 1, iy)
         + ( perx        * pery        ) * This(ix,     iy);
        return rtnd;
      }
    }
  }

////////////////////////////////////////////////////////////////////////////

template<class Qsmplex, class Value> 
  void sheaf<Qsmplex, Value>::valinit(){
      for (int id = 0; id < ndata_; id ++) {
          ///*(oq_ + id) = 0;
          eachvalinit((oq_ + id));
      }
  }

template<class Qsmplex, class Value> 
  sheaf<Qsmplex, Value>::sheaf(const square& S) {
      setby(S);
  }

template<class Qsmplex, class Value> 
  sheaf<Qsmplex, Value>::sheaf(const sheaf<Qsmplex, Value>& f){
      setby(f);
  }

template<class Qsmplex, class Value> 
  void sheaf<Qsmplex, Value>::setby(const sheaf<Qsmplex, Value>& f){
      Sq_    = f.Sq_;    ///add
      Spq_   = f.Spq_;
      ndata_ = f.ndata_;
      oq_    = f.oq_;
      oq_    = new Value[ ndata_ ];
      for (int id = 0; id < ndata_; id ++) {
          *(oq_ + id) = *(f.oq_ + id);
      }
  }

template<class Qsmplex, class Value> 
  Value& sheaf<Qsmplex, Value>::operator()(const isequence& i) {
      return *(oq_ + i() );
  }

template<class Qsmplex, class Value> 
  const Value& sheaf<Qsmplex, Value>::operator()(const isequence& i) const {
      return *(oq_ + i() );
  }

template<class Qsmplex, class Value> 
  Value& sheaf<Qsmplex, Value>::operator()(const int& ix, 
                                           const int& iy) { 
     return *(oq_ + Spq_->iserial(vectZ2(ix, iy))());
  }

template<class Qsmplex, class Value> 
  const Value& sheaf<Qsmplex, Value>::operator()(const int& ix, 
                                                 const int& iy) const {
      return *(oq_ + Spq_->iserial(vectZ2(ix, iy))());
  }

template<class Qsmplex, class Value> 
  Value& sheaf<Qsmplex, Value>::operator()(const vectZ2& ivec) {
      return *(oq_ + Spq_->iserial(ivec)());
  }

template<class Qsmplex, class Value> 
  const Value& sheaf<Qsmplex, Value>::operator()(const vectZ2& ivec) const {
     return *(oq_ + Spq_->iserial(ivec)());
  }

/*just for compiler
template<class Qsmplex, class Value> 
  Value  sheaf<Qsmplex, Value>::operator()(const vectR2& pnt) const {
     return static_cast<Value>(0);
  }
template<class Qsmplex, class Value> 
  Value  sheaf<Qsmplex, Value>::operator()(const double& dx, 
                                           const double& dy) const {
     return static_cast<Value>(0);
  }
*/

template<class Qsmplex, class Value> 
  void sheaf<Qsmplex, Value>::operator=(const sheaf<Qsmplex, Value>& f) {
      for( int i = 0; i< ndata_ ; i++ ){
          *( oq_ + i ) = *( f.oq_ + i );
      }
  }

template<class Qsmplex, class Value> 
  void sheaf<Qsmplex, Value>::operator+=(const sheaf<Qsmplex, Value>& f) {
      for( int i = 0; i< ndata_ ; i++ ){
          *( oq_ + i ) += *( f.oq_ + i );
      }
  }

///void operator-=(const sheaf<Qsmplex, Value>& f);
template<class Qsmplex, class Value> 
  void sheaf<Qsmplex, Value>::operator-=(const sheaf<Qsmplex, Value>& f) {
      for( int i = 0; i< ndata_ ; i++ ){
          *( oq_ + i ) -= *( f.oq_ + i );
      }
  }

 ///void operator+=(const Value& c);
template<class Qsmplex, class Value> 
  void sheaf<Qsmplex, Value>::operator+=(const Value& c) {
      for( int i = 0; i< ndata_ ; i++ ){
          *( oq_ + i ) += c;
      }
  }

template<class Qsmplex, class Value> 
  void sheaf<Qsmplex, Value>::operator-=(const Value& c) {
      for( int i = 0; i< ndata_ ; i++ ){
          *( oq_ + i ) -= c;
      }
  }

template<class Qsmplex, class Value> 
  sheaf<Qsmplex, Value> sheaf<Qsmplex, Value>::operator-() {
      for( int i = 0; i< ndata_ ; i++ ){
          *( oq_ + i ) = -(*( oq_ + i ));
      }
      return *this;
  }

template<class Qsmplex, class Value> 
  sheaf<Qsmplex, Value> sheaf<Qsmplex, Value>::multiS(
                  const sheaf<Qsmplex, Value>& f) {
      sheaf<Qsmplex, Value> rtnsf(f.S());
      for(isequence iq = f.begin(); iq != f.end(); ++iq ) {
          rtnsf(iq) = this->operator()(iq) * f(iq);
      }
      return rtnsf;
  }

template<class Qsmplex, class Value> 
  sheaf<Qsmplex, Value> sheaf<Qsmplex, Value>::operator+(
                  const sheaf<Qsmplex, Value>& f) {
      sheaf<Qsmplex, Value> rtnsf(f.S());
      for(isequence iq = f.begin(); iq != f.end(); ++iq ) {
         rtnsf(iq) = this->operator()(iq) + f(iq);
      }
      return rtnsf;
  }

template<class Qsmplex, class Value> 
  sheaf<Qsmplex, Value> sheaf<Qsmplex, Value>::operator-(
                  const sheaf<Qsmplex, Value>& f) {
      sheaf<Qsmplex, Value> rtnsf(f.S());
      for(isequence iq = f.begin(); iq != f.end(); ++iq ) {
         rtnsf(iq) = this->operator()(iq) - f(iq);
      }
      return rtnsf;
  }

template<class Qsmplex, class Value> 
  void sheaf<Qsmplex, Value>::write(ofstream& fout) const {
      fout.write((char*) &ndata_, sizeof ndata_);
      for( int id  = 0; id < ndata_ ; id ++ ){
          Value r = *(oq_ + id);
          fout.write((char*) &r, sizeof r);
      }
  }

template<class Qsmplex, class Value> 
  bool sheaf<Qsmplex, Value>::read(ifstream& fin) {
      int ndata;
      fin.read((char*) &ndata, sizeof ndata);
      if (ndata_ != ndata) {
          cerr << "error in sheaf::read()" << endl; 
          return false;
      }
      for( int id  = 0; id < ndata_ ; id ++ ){
          Value r;
          fin.read((char*) &r, sizeof r);
          *(oq_ + id) = r;
      }
      return true;
  }

template<class Qsmplex, class Value> 
  sheaf<Qsmplex, Value> sheaf<Qsmplex, Value>::operator*(const Value& a) const {
    const square& S = this->S();
    const sheaf<Qsmplex, Value>& This = *this;
    sheaf<Qsmplex, Value> rtnsf(S);
    for(isequence iq = This.begin(); iq != This.end(); ++iq ) {
        rtnsf(iq) = This(iq) * a;
    }
    return rtnsf;
}

template<class Qsmplex, class Value> 
  sheaf<Qsmplex, Value> sheaf<Qsmplex, Value>::operator*(
                                         const sheaf<Qsmplex, Value>& g) const {
    const square& S = this->S();
    const sheaf<Qsmplex, Value>& This = *this;
    sheaf<Qsmplex, Value> rtnsf(S);
    for(isequence iq = This.begin(); iq != This.end(); ++iq ) {
        rtnsf(iq) = This(iq) * g(iq);
    }
    return rtnsf;
}



template class sheaf<QsmpZ, double>;
template class sheaf<QsmpZ, int>;
template class sheaf<QsmpIx, int>;
template class sheaf<QsmpIx, double>;
template class sheaf<QsmpIy, int>;
template class sheaf<QsmpIy, double>;
template class sheaf<QsmpII, int>;
template class sheaf<QsmpII, double>;

