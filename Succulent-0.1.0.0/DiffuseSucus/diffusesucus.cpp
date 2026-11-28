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

#include "sucusfield.h"
#include "sucussource.h"
#include "leaf.h"
#include "diffusesucus.h"

//-------------------------------------------------------------------
//       paramsdiff
//-------------------------------------------------------------------

paramsdiff::paramsdiff(const paramsdiff& pd) {
     setby(pd);
}

paramsdiff::paramsdiff(const double&     coef) {
     setby(coef);
}

void paramsdiff::setby(const paramsdiff& pd) {
     coef_ = pd.coef_;
}

void paramsdiff::setby(const double&     coef) {
     coef_ = coef;
}

void paramsdiff::operator=(const paramsdiff& pd) {
     setby(pd);
}

//-------------------------------------------------------------------
//       paramssource
//-------------------------------------------------------------------
paramssource::paramssource(const double& rad,  const double& str,
                           const double& init, const double& finl,
                           const double& age0, const double& ageI) {
   setby(rad, str, init, finl, age0, ageI);
}




paramssource::paramssource(const paramssource& psc) {
    setby(psc);
}

void paramssource::setby(const double& rad,  const double& str,
                         const double& init, const double& finl,
                         const double& age0, const double& ageI) {
    center_radius_      = rad;
    center_strength_    = str;
    leaf_init_strength_ = init;
    leaf_finl_strength_ = finl;
    leaf_age0_          = age0;
    leaf_ageI_          = ageI;
}

void paramssource::setby(const paramssource& psc) {
    center_radius_      = psc.center_radius_;
    center_strength_    = psc.center_strength_;
    leaf_init_strength_ = psc.leaf_init_strength_;
    leaf_finl_strength_ = psc.leaf_finl_strength_;
    leaf_age0_          = psc.leaf_age0_;
    leaf_ageI_          = psc.leaf_ageI_;
}

void paramssource::operator=(const paramssource& psc) {
    setby(psc);
}



//-------------------------------------------------------------------
//       diffusesucus
//-------------------------------------------------------------------

diffusesucus::diffusesucus(const paramsdiff& pdiff,
                           const paramssource& psource,
                           const square& Sq) {
    setby(pdiff, psource, Sq);
}

diffusesucus::diffusesucus(const diffusesucus& Diff)  {
    setby(Diff);
}

void diffusesucus::setby(const paramsdiff& pdiff, const paramssource& psource,
                         const square& Sq) {
    pdiff_    = pdiff;
    psource_  = psource;
    Sq_       = &Sq;
    comp_iSqcntr(Sq);
}

void diffusesucus::setby(const diffusesucus& Diff)  {
    pdiff_    = Diff.pdiff_;
    psource_  = Diff.psource_;
    iSqcntr_  = Diff.iSqcntr_;
    Sq_       = Diff.Sq_;
}
void diffusesucus::operator=(const diffusesucus& Diff) {
    setby(Diff);
}


void diffusesucus::operator()(const leaves&   Lf, sucussource& Ss) const {
    const square& S = *Sq_;
    for (iSqII isq = S.SpII().begin(); isq != S.SpII().end(); ++isq)
        Ss(isq) = 0.0; 
    for (int iq = 0; iq < iSqcntr_.size(); iq ++) {
         Ss(iSqcntr_[iq]) = psource_.center_strength();
    }
    for (int il = 0; il < Lf.nlves(); il ++) {
        double str = strength(Lf(il).age());
//      cout << il << ", " << " str " << str << " ncells" 
//           << Lf(il).ncells() << endl;
        for (int iq = 0; iq < Lf(il).ncells(); iq ++) {
            Ss(Lf(il).iSqin(iq)) += str;
            //cout << il << ", " << iq << " str " << str << endl;
        }
    }
}

void diffusesucus::operator()(const sucuscurrent& Sc,
                              const sucussource&  Ss,
                              const double&       dt,
                                    sucusfield&   Sf) const {
    const sheaf<QsmpII, double>& Sso = Ss();
    const sheafV<double>&        Sco = Sc();
          sheaf<QsmpII, double>& Sfo = Sf();

    Sfo = Sfo + Div(Sco) * (pdiff_.coef() * dt) + Sso * dt;
}
 
void diffusesucus::operator()(const sucusfield&   Sf, sucuscurrent& Sc) const {
    const sheaf<QsmpII, double>& Sfo = Sf();
          sheafV<double>&        Sco = Sc();
    Sco = Grad(Sfo);
}

//-------------------------------------------------------------------
//       diffusesucus private
//-------------------------------------------------------------------
void diffusesucus::comp_iSqcntr(const square& Sq) {
    double rad = psource_.center_radius();
    vectZ2 imax = Sq.SpII().ipos(vectR2( rad,  rad));
    vectZ2 imin = Sq.SpII().ipos(vectR2(-rad, -rad));
    imax.x += 1;
    imax.y += 1;
    imin.x -= 1;
    imin.y -= 1;
    double rad2 = rad * rad;
    iSqcntr_.resize(0);
    for (int ix = imin.x; ix <= imax.x; ix ++) {
    for (int iy = imin.y; iy <= imax.y; iy ++) {
         iSqII  iSq = Sq.SpII().iserial(ix, iy);
         vectR2 pnt = Sq.SpII().dpos(iSq);
	 if (Iprod(pnt, pnt) <= rad2)  iSqcntr_.push_back(iSq);
    }
    }
}



double diffusesucus::strength(const double& age) const {
    // q_l(age):  q_init  (= leaf_init_strength) for age <= t0 (= leaf_age0),
    //            q_final (= leaf_finl_strength) for age >= t1 (= leaf_ageI),
    //            q_init - (q_init - q_final) s,  s = (age - t0)/(t1 - t0)
    //            in between (linear).
    const double& qinit = psource_.leaf_init_strength();
    const double& qfinl = psource_.leaf_finl_strength();
    const double& t0    = psource_.leaf_age0();
    const double& t1    = psource_.leaf_ageI();
    if (age <= t0) return qinit;
    if (age >= t1) return qfinl;
    double s = (age - t0) / (t1 - t0);
    return qinit - (qinit - qfinl) * s;
}
