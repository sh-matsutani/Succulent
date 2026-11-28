#include <iostream>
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

#include "definition.h"
#include "square_all.h"

#include "leaf.h"

//-------------------------------------------------------------------
//       leaf
//-------------------------------------------------------------------
leaf::leaf(const square& Sq) {
    setby(Sq);
}

leaf::leaf(const vector<vectR2>& v, const square& Sq) {
    setby(v, Sq);
}

leaf::leaf(const polygon& poly,     const square& Sq) {
    setby(poly, Sq);
}

leaf::leaf(const leaf&    Lf) {
    setby(Lf);
}

void leaf::setby(const square& Sq) {
    Sq_  = &Sq;
    age_ = 0.0;
}

void leaf::setby(const vector<vectR2>& v, const square& Sq) {
    Sq_  = &Sq;
    age_ = 0.0;
    poly_.setby(v);
    comp();
}

void leaf::setby(const polygon& poly,     const square& Sq) {
    Sq_  = &Sq;
    age_ = 0.0;
    poly_.setby(poly);
    comp_iSqin(Sq);
}

void leaf::setby(const leaf&    Lf) {
    poly_   = Lf.poly_;
    iSqin_  = Lf.iSqin_;
    Sq_     = Lf.Sq_;
    age_    = Lf.age_;
    cr_     = Lf.cr_;
    ctheta_ = Lf.ctheta_;
    rmin_   = Lf.rmin_;
}

void leaf::operator=(const leaf& lf) {
    setby(lf);
}

void leaf::setby(const vectR2& cnt, const int& nvs, const double& radius,
                 const square& Sq) {
    vector<vectR2> v(nvs);
    double dtheta = 2.0 * PI / nvs;
    double theta  = 0.0;
    for (int i = 0; i < nvs; i ++) {
	v[i]   = cnt + vectR2(radius * cos(theta), radius * sin(theta));
        theta += dtheta;
    }
    poly_.setby(v);
    Sq_  = &Sq;
    age_ = 0.0;
    comp();
}

void leaf::print() const {
    poly_.print();
}

void leaf::print(ofstream& fout) const {
    poly_.print(fout);
}

void leaf::print_all() const {
    poly_.print_all();
}

void leaf::print_all(ofstream& fout) const {
    poly_.print_all(fout);
}

void leaf::write(ofstream& fout) const {
    poly_.write(fout);
}

void leaf::read(ifstream& fin) { // require setby(Sq), leaf(Sq)
    poly_.read(fin);
    comp();
}


vector<vectR2> leaf::get_grad(const sheafV<double>& grdf) const {
    vector<vectR2> grd(nvs());
    for (int i = 0; i < nvs(); i ++) {
        grd[i].x = grdf.x(u(i));
        grd[i].y = grdf.y(u(i));
    }
    return grd;
}

void leaf::deform(const vector<double>& dv, 
                  const double        & eps,
                  const double        & epsratio) {
    poly_.deform(dv, eps, epsratio);
    comp();
}

void leaf::move(const vectR2& v) {
    poly_.move(v);
    comp();
}

void leaf::deform_move(const vector<double>& dv, const vectR2& v,
                       const double        & eps,
                       const double        & epsratio) {
    poly_.deform(dv, eps, epsratio);
    poly_.move(v);
    comp();
}

void leaf::rotate(const double& theta) {
    poly_.rotate(theta);
    comp();
}
void leaf::comp() {
    comp_iSqin(*Sq_);
    comp_crtheta();
    comp_rmin();
}

void leaf::comp_iSqin(const square& Sq) {
    iSqin_ = iSqIIin(Sq);
}

vector<iSqII> leaf::iSqIIin(const square& Sq) const {
    vectZ2 imax = Sq.SpII().ipos(poly_.max());
    vectZ2 imin = Sq.SpII().ipos(poly_.min());
    imax.x += 1; 
    imax.y += 1; 
    imin.x -= 1; 
    imin.y -= 1; 
    vector<iSqII> iSin(0);
    if (imax == imin) {
        iSin.push_back(Sq.SpII().iserial(imax.x, imax.y));
        return iSin;
    }
    for (int ix = imin.x; ix <= imax.x; ix ++) {
    for (int iy = imin.y; iy <= imax.y; iy ++) {
         iSqII  iSq = Sq.SpII().iserial(ix, iy);
         vectR2 pnt = Sq.SpII().dpos(iSq);
	 if (poly_.isin(pnt))  iSin.push_back(iSq);
    }
    }
    return iSin;
}

void leaf::comp_crtheta() {
    const vectR2& c = poly_.c();
    cr_     = sqrt(Iprod(c, c));
    ctheta_ = atan2(c.y, c.x);
}


void leaf::comp_rmin() {
    const vectR2& v = poly_.v(0);
    rmin_ = sqrt(Iprod(v, v));
    for (int iv = 1; iv < poly_.nvs(); iv ++) {
        const vectR2& v = poly_.v(iv);
        double r = sqrt(Iprod(v, v));
        if (rmin_ > r) rmin_ = r;
    } 
}


//-------------------------------------------------------------------
//       leaves
//-------------------------------------------------------------------
leaves::leaves(const square& Sq) {
    setby(Sq);
}

leaves::leaves(const square& Sq, const vector<leaf>& Lf) {
    setby(Sq, Lf);
}

leaves::leaves(const leaves& Lvs) {
    setby(Lvs);
}

void leaves::operator=(const leaves& Lvs) {
    setby(Lvs);
}

void leaves::setby(const leaves& Lvs) {
    Lf_    = Lvs.Lf_;
    exist_ = Lvs.exist_;
    Sq_    = Lvs.Sq_;
    nlves_ = Lvs.nlves_;
}

void leaves::setby(const square& Sq) {
    Lf_.resize(0);
    exist_.setby(Sq);
    Sq_    = &Sq;
    nlves_ = 0;
}

void leaves::setby(const square& Sq, const vector<leaf>& Lf) {
    Lf_    = Lf;
    exist_.setby(Sq);
    Sq_    = &Sq;
    nlves_ = Lf.size();
    regist_exist();
}

void leaves::print() const {
    for (int i = 0; i < nlves_; i ++) 
        Lf_[i].print();
}

void leaves::print(ofstream& fout) const {
    for (int i = 0; i < nlves_; i ++) 
        Lf_[i].print(fout);
}

void leaves::print_all() const {
    for (int i = 0; i < nlves_; i ++) 
        Lf_[i].print_all();
}

void leaves::print_all(ofstream& fout) const {
    for (int i = 0; i < nlves_; i ++) 
        Lf_[i].print_all(fout);
}

void leaves::write(ofstream& fout) const {
    fout.write((char*) &nlves_, sizeof nlves_);
    for (int i = 0; i < nlves_; i ++) 
        Lf_[i].write(fout);
}

void leaves::read(ifstream& fin)  {
    fin.read((char*) &nlves_, sizeof nlves_);
    Lf_.resize(nlves_);
    for (int i = 0; i < nlves_; i ++) 
        Lf_[i].read(fin);
    regist_exist();
}

void leaves::push_back(const leaf& Lf) {
    Lf_.push_back(Lf);
    nlves_ ++;
    regist_exist(Lf);
}

void leaves::regist_exist() {
    const square& Sq = *Sq_;
    for (iSqII isq = Sq.SpII().begin(); isq != Sq.SpII().end(); ++ isq) {
        exist_(isq) = 0;
    }
    for (int il = 0; il < nlves_; il ++) {
        for (int icell = 0; icell < Lf_[il].ncells(); icell ++) {
            exist_(Lf_[il].iSqin(icell)) += 1;
	}
    }
}

void leaves::regist_exist(const leaf& Lf) {
    const square& Sq = *Sq_;
    for (int icell = 0; icell < Lf.ncells(); icell ++) {
        exist_(Lf.iSqin(icell)) += 1;
    }
}

void leaves::age(const double& dt) {
    for (int i = 0; i < nlves_; i ++) 
        Lf_[i].age(dt);
}

bool leaves::isdisjoint() const {
    const square& Sq = *Sq_;
    for (iSqII isq = Sq.SpII().begin(); isq != Sq.SpII().end(); ++ isq) {
        if (exist_(isq) > 1) return false;
    }
    return true;
}

bool leaves::isdisjoint(const leaf& Lf) const {
    const square& Sq = *Sq_;
    for (int icell = 0; icell < Lf.ncells(); icell ++) {
        if (exist_(Lf.iSqin(icell)) != 0) return false;
    }
    return true;
}



