#include <iostream>
#include <format>
#include <cstdlib>
#include <fstream>
#include <strstream>
#include <complex>
#include <vector>
#include <stack>
#include <list>
#include <string>
#include <cassert>
#include <iomanip>

using namespace std;

//#include "definition.h"
//#include "basicutils.h"
#include "square_all.h"
#include "squareadd_all.h"
#include "tobmp.h"
#include "leaf.h"
#include "dispsucculent.h"


//-------------------------------------------------------
//   dispparameter
//-------------------------------------------------------
dispparameter::dispparameter(const dispparameter& Dpara) {
    setby(Dpara);
}

dispparameter::dispparameter(const string& filehead,
                             const int& ibegin,   const int& iend,
                             const int& interval, const int& iterminal) {
    setby(filehead, ibegin, iend, interval, iterminal);
}

void dispparameter::setby(const dispparameter& Dpara) {
    filehead_   = Dpara.filehead_;
    ibegin_     = Dpara.ibegin_;
    iend_       = Dpara.iend_;
    interval_   = Dpara.interval_;
    iterminal_  = Dpara.iterminal_;
}

void dispparameter::setby(const string& filehead,
                          const int& ibegin,   const int& iend,
                          const int& interval, const int& iterminal) {
    filehead_   = filehead;
    ibegin_     = ibegin;
    iend_       = iend;
    interval_   = interval;
    iterminal_  = iterminal;
}

void dispparameter::operator=(const dispparameter& Dpara) {
    setby(Dpara);
}

string dispparameter::leafname(const int& it) const {
    ostringstream fname;
    fname << filehead_ << "F" << it << ".bmp";
    return fname.str();
}

string dispparameter::sucusname(const int& it) const {
    ostringstream fname;
    fname << filehead_ << "S" << it << ".bmp";
    return fname.str();
}

string dispparameter::sucusCname(const int& it) const {
    ostringstream fname;
    fname << filehead_ << "C" << it << ".bmp";
    return fname.str();
}


//-------------------------------------------------------
//    dispsucculent
//-------------------------------------------------------

dispsucculent::dispsucculent(const square& Sqr, const string& name) {
    setby(Sqr, name);
}

dispsucculent::dispsucculent(const sheaf<QsmpII, double>& o, 
                             const string& name) {
    setby(o, name);
}

dispsucculent::dispsucculent(const dispsucculent& DispS) {
    setby(DispS);
}

void dispsucculent::setby(const square& Sqr, const string& name) {
    Idata_.setby(Sqr, name);
    Ddata_.setby(Sqr, name);
}

void dispsucculent::setby(const sheaf<QsmpII, double>& o, const string& name) {
    Idata_.setby(o,      name);
    Idata_.normalization();
    Ddata_.setby(o.S(),  name);
}

void dispsucculent::setby(const dispsucculent& DispS) {
    Idata_ = DispS.Idata_;
    Ddata_ = DispS.Ddata_;
    vtx_   = DispS.vtx_; 
    Tobmp_ = DispS.Tobmp_;
}

void dispsucculent::initialize() {
    const square& S = Idata_.S();
    for (iSqII isq  = S.SpII().begin(); 
               isq != S.SpII().end(); isq ++) {
        Idata_(isq) = 0.0;
    }
    Idata_.normalization();
    Ddata_.From(Idata_);
    Ddata_.normalization256();
}

void dispsucculent::initialize(const sheaf<QsmpII, double>& o) {
    Idata_.Img() = o;
    Idata_.normalization();
    Ddata_.From(Idata_);
    Ddata_.normalization256();
}

void dispsucculent::Tobmp() {
    Tobmp_(Ddata_);
}

void dispsucculent::TobmpImg() {
    Idata_.setmaxmin();
    Tobmp_(Idata_);
}

void dispsucculent::Ddata_contour(const int& nlines) {
    Idata_.setmaxmin();
    Ddata_.contor(Idata_, Idata_.name(), nlines, 255, 0);
    Tobmp_.inverseBW(true);
}

void dispsucculent::Ddata_contour(const vector<double>& dvalue) {
    vector<int> ivalue;
    ivalue.resize(2);
    ivalue[0] = 0;
    ivalue[1] = 255;
    Ddata_.contor(Idata_, Idata_.name(), dvalue, ivalue);
    Tobmp_.inverseBW(true);
}

void dispsucculent::Ddata_leaves(const leaves&  Lvs) {
    const int& nlves = Lvs.nlves();
    for (int il = 0; il < nlves; il ++) { 
        Ddata_polygon(Lvs(il).poly());
    }
}

void dispsucculent::Ddata_polygon(const polygon&  poly) {
    const square& S   = Idata_.S();
    const int&    nvs = poly.nvs();
    const double& dx  = S.dB().x;
    const double& dy  = S.dB().y;
    double dr = dx;
    if (dx > dy) dr = dy;
    const QsmpII& SpII = S.SpII();
    int Dot = 250;

    for (int iv = 0; iv < nvs; iv ++) { 
	int ns = (poly.l(iv) / dr) + 3;
	double ds = poly.l(iv) / (ns - 1); 
	double s  = 0.0; 
        for (int is = 0; is < ns; is ++) { 
	    vectR2 pnt  = s * poly.t(iv) + poly.v(iv);
	    vectZ2 ipnt = SpII.ipos(pnt);
	    iSqII  isq  = SpII.iserial(ipnt.x, ipnt.y);
	    Ddata_(isq) = Dot;
	    s += ds;
        }
    }
    Tobmp_.inverseBW(true);
}

//-------------------------------------------------------
//    outpsucculent
//-------------------------------------------------------

outpsucculent::outpsucculent(const outpsucculent &OutpS) {
    setby(OutpS);
}

outpsucculent::outpsucculent(const double& x,  const double& y, const string& filehead) {
    setby(x, y, filehead);
}

void outpsucculent::setby(const double& x, const double& y, 
                          const string& filehead) {
    x_       = x;
    y_       = y;
    fnamex_  = fnamex(filehead);
    fnamey_  = fnamey(filehead);
    open();
}

void outpsucculent::setby(const outpsucculent &OutpS) {
    x_       = OutpS.x_;
    y_       = OutpS.y_;
    fnamex_  = OutpS.fnamex_;
    fnamey_  = OutpS.fnamey_;
    close();
    open();
}

void outpsucculent::operator=(const outpsucculent &OutpS) {
    setby(OutpS);
}

void outpsucculent::operator()(const sheaf<QsmpII, double>& o, 
		               const double&       time,
		               const int&          itime) {
     xdir(o, time, itime);
     ydir(o, time, itime);
}

void outpsucculent::xdir(const sheaf<QsmpII, double>& o, const double& time,
                         const int& itime) {
     const square& Sq = o.S();
     vectR2 minp = Sq.SpII().Smin(); 
     vectZ2 spnt = Sq.SpII().ipos(vectR2(minp.x, y_));    
     foutx_ << itime << ", ";
     foutx_ << std::format("{:2.5e}", time) << ", ";
     for (int ix = 0; ix < Sq.SpII().Ssize().x; ix ++) {
         iSqII isq = Sq.SpII().iserial(ix, spnt.y);
         foutx_ << std::format("{:2.25f}", o(isq)) << ", ";
     }
     foutx_ << endl;
}

void outpsucculent::ydir(const sheaf<QsmpII, double>& o, const double& time,
                         const int& itime) {
     const square& Sq = o.S();
     vectR2 minp = Sq.SpII().Smin(); 
     vectZ2 spnt = Sq.SpII().ipos(vectR2(x_, minp.y));    
     fouty_ << itime << ", ";
     fouty_ << std::format("{:2.5e}", time) << ", ";
     for (int iy = 0; iy < Sq.SpII().Ssize().y; iy ++) {
         iSqII isq = Sq.SpII().iserial(spnt.x, iy);
         fouty_ << std::format("{:2.5e}", o(isq)) << ", ";
     }
     fouty_ << endl;
}


void outpsucculent::close() {
     if (foutx_.is_open()) foutx_.close();
     if (fouty_.is_open()) fouty_.close();
}


void outpsucculent::open() {
     if (!foutx_.is_open()) foutx_ = ofstream(fnamex_);
     if (!fouty_.is_open()) fouty_ = ofstream(fnamey_);
}


string outpsucculent::fnamex(const string& filehead) const {
    ostringstream fname;
    fname << filehead << "_x.csv";
    return fname.str();
}

string outpsucculent::fnamey(const string& filehead) const {
    ostringstream fname;
    fname << filehead << "_y.csv";
    return fname.str();
}

