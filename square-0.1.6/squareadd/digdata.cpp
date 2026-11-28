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
#include "sheaf.h"
#include "imgdata.h"


digdata::digdata(const square&  S, const string& name) {
    setby(S, name);
}

void digdata::setby(const square&  S, const string& name) {
    dMAX = 250.0;
    dMIN = 0.0;
    S_ = S;
    Img_.setby(S_);
    name_ = name;
    vmax_ = max();
    vmin_ = min();
    normalized256_ = false;
    debug_      = false;
    const double MAX = 250.0;
    const double MIN = 0.0;
}

digdata::digdata(const digfield&  Img,   const string& name) {
    setby(Img, name);
}

void digdata::setby(const digfield&  Img,   const string& name) {
    dMAX = 250.0;
    dMIN = 0.0;
    S_   = Img.S();
    Img_.setby(Img);
    name_ = name;
    vmax_ = 0;
    vmin_ = 0;
    normalized256_ = false;
    debug_      = false;
}

digdata::digdata(const digdata&  Img) {
    setby(Img);
}
void digdata::operator=(const digdata&  Img) {
    setby(Img);
}

void digdata::setby(const digdata&  Img) {
    dMAX = 250.0;
    dMIN = 0.0;
    S_    = Img.S_;
    Img_  = Img.Img_;
    name_ = Img.name_;
    vmax_ = Img.vmax_;
    vmin_ = Img.vmin_;
    normalized256_ = Img.normalized256_;
    debug_      = Img.debug_;
}

void digdata::normalization256() {
    if (normalized256_) return;

    vmax_ = max();
    vmin_ = min();
    if (vmax_ == vmin_) {
        for (iSqII isq = S_.SpII().begin(); isq != S_.SpII().end(); ++isq) {
            Img_(isq) = 0;
        } 
        normalized256_ = true;
        return;
    }
    double rate = (dMAX-dMIN) / (vmax_ - vmin_);
    for (iSqII isq = S_.SpII().begin(); isq != S_.SpII().end(); ++isq) {
        Img_(isq) = (int)((double)(Img_(isq) - vmin_) * rate + 0.5);
        if (Img_(isq) > dMAX) Img_(isq) = dMAX;
    } 
    normalized256_ = true;
    max();
    min();
    return;
}

int digdata::max() const {
    int max = Img_(S_.SpII().begin()); 
    for (iSqII isq = S_.SpII().begin(); isq != S_.SpII().end(); ++isq) {
        if (max < Img_(isq)) max = Img_(isq);
    }
    //cout << "max = " << max << endl;
    return max;
}


int digdata::min() const {
    int min = Img_(S_.SpII().begin()); 
    for (iSqII isq = S_.SpII().begin(); isq != S_.SpII().end(); ++isq) {
        if (min > Img_(isq)) min = Img_(isq);
    }
    //cout << "min = " << min << endl;
    return min;
}

void digdata::From(const  imgdata&  Idata) {
    S_   = Idata.Img().S();
    const imgfield& Ifield = Idata.Img();

    for (iSqII isq = S_.SpII().begin(); isq != S_.SpII().end(); ++isq) {
        Img_(isq) = (int)Ifield(isq);
    }
    dMAX = 250;
    dMIN = 0;
    name_ = Idata.name();
    vmax_ = max();
    vmin_ = min();
    normalized256_ = false;
    debug_         = false;
}

void digdata::To(imgdata&  Imgdata) const {
    imgfield Ifield;
    for (iSqII isq = S_.SpII().begin(); isq != S_.SpII().end(); ++isq) {
        Ifield(isq) = (double)Img_(isq);
    }
    Imgdata.setby(Ifield, name_);
}

void digdata::From(const imgfield& Ifield, const string& name) {
    S_   = Ifield.S();
    for (iSqII isq = S_.SpII().begin(); isq != S_.SpII().end(); ++isq) {
        Img_(isq) = (int)Ifield(isq);
    }
    dMAX = 250;
    dMIN = 0;
    name_ = name;
    vmax_ = max();
    vmin_ = min();
    normalized256_ = false;
    debug_         = false;
}

void digdata::From(const imgdata&  Idata, const string& name,
                   const int&      nsteps, 
                   const int&      imax,   const int&      imin) {
    vmax_ = max();
    vmin_ = min();
    From(Idata.Img(), name, Idata.vmax(), Idata.vmin(), nsteps, imax, imin);
    dMAX = 250;
    dMIN = 0;
    name_ = name;
    normalized256_ = true;
    debug_         = false;
}

    
void digdata::From(const imgfield& Ifield, const string& name,
                   const double&   dmax,   const double& dmin,
                   const int&      nsteps, 
                   const int&      imax,   const int&      imin) {
    vector<double> dvalue;
    vector<int>    ivalue;
    double dval = dmin;
    int    ival = imin;
    double dstep  = (dmax - dmin) / (double)(nsteps - 1);
    int    distep = (imax - imin) / (double)(nsteps - 1);
    if (distep < 0) distep = 1;
    for (int istep = 0; istep < nsteps; istep ++) {
        dvalue.push_back(dval);
        ivalue.push_back(ival);
        dval += dstep;
        ival += distep;
    }
    From(Ifield, name, dvalue, ivalue);
}
    
void digdata::From(const imgfield& Ifield, const string& name,
                   const vector<double>&   dvalue,
                   const vector<int>&      ivalue) {

    S_   = Ifield.S();
    unsigned int nsteps = (int)dvalue.size();
    for (iSqII isq = S_.SpII().begin(); isq != S_.SpII().end(); ++isq) {
        if (Ifield(isq) <= dvalue[0]) Img_(isq) = ivalue[0];
        else {
            for (unsigned int istep = 1; istep < nsteps - 1; istep ++) {
                if (dvalue[istep-1] < Ifield(isq) 
                                   && Ifield(isq) <= dvalue[istep]) 
                    Img_(isq) = ivalue[istep];
            }
            if (Ifield(isq) > dvalue[nsteps - 1])
                Img_(isq) = ivalue[nsteps - 1];
         }
    }
}


void digdata::To(        imgfield& Ifield) const {
    for (iSqII isq = S_.SpII().begin(); isq != S_.SpII().end(); ++isq) {
        Ifield(isq) = (double)Img_(isq);
    }
}

void digdata::contor(const imgdata& Idata, const string& name,
                         const int& nlines,
                         const int& imax,   const int& imin) {
    From(Idata.Img(), name, Idata.vmax(), Idata.vmin(), nlines, imax, imin);
    sheaf<QsmpIx, int> dx = diffx();
    sheaf<QsmpIy, int> dy = diffy();
    digfield Dfield = contour(dx, dy, imax, imin);
    for (iSqII isq = S_.SpII().begin(); isq != S_.SpII().end(); ++isq) {
        Img_(isq) = Dfield(isq);
    }
}

void digdata::contor(const imgdata& Idata, const string& name,
                     const vector<double>&   dvalue,
                     const vector<int>&      ivalue) {
    vmax_ = max();
    vmin_ = min();
    From(Idata.Img(), name, dvalue, ivalue);
    sheaf<QsmpIx, int> dx = diffx();
    sheaf<QsmpIy, int> dy = diffy();
    int imax = ivalue[ivalue.size() - 1];
    int imin = ivalue[0];
    digfield Dfield = contour(dx, dy, imax, imin);
    for (iSqII isq = S_.SpII().begin(); isq != S_.SpII().end(); ++isq) {
        Img_(isq) = Dfield(isq);
    }
}

sheaf<QsmpIx, int> digdata::diffx() {
    sheaf<QsmpIx, int> dx(S_);
    for (iSqIx isq = S_.SpIx().begin(); isq != S_.SpIx().end(); ++isq) {
        dx(isq) = (Img_(S_.IIpo(isq)) - Img_(S_.IImo(isq)));
    }
    return dx;
}

sheaf<QsmpIy, int> digdata::diffy() {
    sheaf<QsmpIy, int> dy(S_);
    for (iSqIy isq = S_.SpIy().begin(); isq != S_.SpIy().end(); ++isq) {
        dy(isq) = (Img_(S_.IIop(isq)) - Img_(S_.IIom(isq)));
    }
    return dy;
}

digfield digdata::contour(sheaf<QsmpIx,int>& dx, 
                          sheaf<QsmpIy,int>& dy,
                          const int&         vline,
                          const int&         vbkgnd) {
    digfield df(S_);
    for (iSqII isq = S_.SpII().begin(); isq != S_.SpII().end(); ++isq) {
        if (dx(S_.Ixpo(isq)) != 0 || dy(S_.Ixpo(isq)) != 0) {
            df(isq) = vline;
        } else {
            df(isq) = vbkgnd;
        }
    }
    return df;
}


