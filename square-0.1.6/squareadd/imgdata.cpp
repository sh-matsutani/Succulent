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


imgdata::imgdata(const square&  S, const string& name) {
    setby(S, name);
}

void imgdata::setby(const square&  S, const string& name) {
    dMAX = 255.0;
    dMIN = 0.0;
    S_ = S;
    Img_.setby(S_);
    name_ = name;
    vmax_ = 0.0;
    vmin_ = 0.0;
    normalized_ = false;
    debug_      = false;
    const double MAX = 255.0;
    const double MIN = 0.0;
}

imgdata::imgdata(const imgfield&  Img,   const string& name) {
    setby(Img, name);
}

void imgdata::setby(const imgfield&  Img,   const string& name) {
    dMAX = 255.0;
    dMIN = 0.0;
    S_   = Img.S();
    Img_.setby(Img);
    name_ = name;
    vmax_ = max();
    vmin_ = min();
    normalized_ = false;
    debug_      = false;
}

void imgdata::setmaxmin() {
    vmax_ = max();
    vmin_ = min();
}

imgdata::imgdata(const imgdata&  Img) {
    setby(Img);
}

void imgdata::operator=(const imgdata&  Img) {
    setby(Img);
}

void imgdata::setby(const imgdata&  Img) {
    dMAX = 255.0;
    dMIN = 0.0;
    S_    = Img.S_;
    Img_  = Img.Img_;
    name_ = Img.name_;
    vmax_ = Img.vmax_;
    vmin_ = Img.vmin_;
    normalized_ = Img.normalized_;
    debug_      = Img.debug_;
}

void imgdata::normalization() {
    if (normalized_) return;

    if (vmax_ == vmin_) {
        for (iSqII isq = S_.SpII().begin(); isq != S_.SpII().end(); ++isq) {
            Img_(isq) = 0.0;
        } 
        normalized_ = true;
        return;
    }
    double rate = (dMAX-dMIN) / (vmax_ - vmin_);
    for (iSqII isq = S_.SpII().begin(); isq != S_.SpII().end(); ++isq) {
        Img_(isq) = (Img_(isq) - vmin_) * rate;
    } 
    normalized_ = true;
    return;
}

double imgdata::max() const {
    double max = Img_(S_.SpII().begin()); 
    for (iSqII isq = S_.SpII().begin(); isq != S_.SpII().end(); ++isq) {
        if (max < Img_(isq)) max = Img_(isq);
    }
    //cout << "max = " << max << endl;
    return max;
}


double imgdata::min() const {
    double min = Img_(S_.SpII().begin()); 
    for (iSqII isq = S_.SpII().begin(); isq != S_.SpII().end(); ++isq) {
        if (min > Img_(isq)) min = Img_(isq);
    }
    //cout << "min = " << min << endl;
    return min;
}


void imgdata::recoverdata() {
    if (!normalized_) return;

    vmax_ = max();
    vmin_ = min();
    if (vmax_ == vmin_) {
        for (iSqII isq = S_.SpII().begin(); isq != S_.SpII().end(); ++isq) {
            Img_(isq) = vmin_;
        } 
        normalized_ = false;
        return;
    }
    double rate = (vmax_ - vmin_) / (dMAX-dMIN);
    for (iSqII isq = S_.SpII().begin(); isq != S_.SpII().end(); ++isq) {
        Img_(isq) = Img_(isq) * rate + vmin_;
    } 
    normalized_ = false;
    return;
}

