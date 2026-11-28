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
#include "growleaf.h"


//-------------------------------------------------------------------
//       paramsleaf
//-------------------------------------------------------------------
//
paramsleaf::paramsleaf(const paramsleaf& pl) {
    setby(pl);
}

void paramsleaf::setby(const double& pos,
                       const double& rad,
                       const double& vel_translation,
                       const double& vel_extension,
                       const double& vel_enlarge0,
                       const double& vel_enlargeI,
                       const double& vel_enlargeII,
                       const double& alph_translationI,
                       const double& vel_slow_age,
                       const double& beta_enlargeI,
                       const double& ratio_localglobal,
                       const double& dist_min,
                       const double& deltat_leaves,
                       const double& epsratioI_dfrm_cmp,
                       const double& epsratioII_dfrm_cmp,
                       const int&    nvs,
                       const int&    ncpnts,
                       const int&    type) {
     init_pos_             = pos;
     init_rad_             = rad;
     vel_translation_      = vel_translation;
     vel_extension_        = vel_extension;
     vel_enlarge0_         = vel_enlarge0;
     vel_enlargeI_         = vel_enlargeI;
     vel_enlargeII_        = vel_enlargeII;
     alph_translationI_    = alph_translationI;
     vel_slow_age_         = vel_slow_age;
     beta_enlargeI_        = beta_enlargeI;
     ratio_localglobal_    = ratio_localglobal;
     dist_min_             = dist_min;
     deltat_leaves_        = deltat_leaves;
     epsratioI_dfrm_cmp_   = epsratioI_dfrm_cmp;
     epsratioII_dfrm_cmp_  = epsratioII_dfrm_cmp;
     init_nvs_             = nvs;
     init_ncpnts_          = ncpnts;
     init_ds_              = (2.0 * PI * rad) / nvs;
     type_                 = type;
}


void paramsleaf::setby(const paramsleaf& pl) {
    init_pos_             = pl.init_pos_;
    init_rad_             = pl.init_rad_;
    vel_translation_      = pl.vel_translation_;
    vel_extension_        = pl.vel_extension_;
    vel_enlarge0_         = pl.vel_enlarge0_;
    vel_enlargeI_         = pl.vel_enlargeI_;
    vel_enlargeII_        = pl.vel_enlargeII_;
    alph_translationI_    = pl.alph_translationI_;
    vel_slow_age_         = pl.vel_slow_age_;
    beta_enlargeI_        = pl.beta_enlargeI_;
    ratio_localglobal_    = pl.ratio_localglobal_;
    dist_min_             = pl.dist_min_;
    deltat_leaves_        = pl.deltat_leaves_;
    init_ds_              = pl.init_ds_;
    epsratioI_dfrm_cmp_   = pl.epsratioI_dfrm_cmp_;
    epsratioII_dfrm_cmp_  = pl.epsratioII_dfrm_cmp_;
    init_nvs_             = pl.init_nvs_;
    init_ncpnts_          = pl.init_ncpnts_;
    type_                 = pl.type_;
}

void paramsleaf::operator=(const paramsleaf& pl) {
    setby(pl);
}

//-------------------------------------------------------------------
//       growleaf
//-------------------------------------------------------------------

growleaf::growleaf(const paramsleaf& pleaf, const square& Sq) {
    setby(pleaf, Sq);
}

growleaf::growleaf(const growleaf& Grow) {
    setby(Grow);
}

void growleaf::setby(const paramsleaf& pleaf, const square& Sq) {
    pleaf_ = pleaf;
    Sq_    = &Sq;
    comp_pntinit();
}

void growleaf::setby(const growleaf& Grow) {
    pleaf_    = Grow.pleaf_;
    Sq_       = Grow.Sq_;
    pntinit_  = Grow.pntinit_; 
}

void growleaf::operator=(const growleaf& Grow) {
    setby(Grow);
}

void growleaf::firstleaf(leaves& Lves) const {
    double ipos = pleaf_.init_pos();
    double irad = pleaf_.init_rad();
    int    invs = pleaf_.init_nvs();
    vectR2 c = vectR2(ipos, 0.0);
    leaf L(Sq());
    L.setby(c, invs, irad, Sq());
    Lves.push_back(L);
}

void growleaf::generate(leaves& Lf, const sucusfield& Sf) const {
    if (!dist_enough(Lf))     return;
    if (!interval_enough(Lf)) return;

    double irad = pleaf_.init_rad();
    int    invs = pleaf_.init_nvs();
    vectR2 minpnt;
    find_minpnt(minpnt, Sf);
    leaf L(Sq());
    L.setby(minpnt, invs, irad, Sq());
    if (Lf.isdisjoint(L)) Lf.push_back(L);
}

void growleaf::operator()(leaves&  Lf, const sucuscurrent& Sc,
                                       const double& dt) const {
    if (pleaf_.type() == 1) deformmove_typeI( Lf, Sc, dt);
    else                    deformmove_typeII(Lf, Sc, dt);
}

bool growleaf::dist_enough(const leaves& Lf) const {
    int nvs       = Lf.nlves();
    const double& dist  = pleaf_.dist_min();
    const leaf& L = Lf(nvs - 1);
    if (L.rmin() > dist) return true;
    return false;
}

bool growleaf::interval_enough(const leaves& Lf) const {
    int nvs       = Lf.nlves();
    const double& dt  = pleaf_.deltat_leaves();
    const leaf& L = Lf(nvs - 1);
    if (L.age() > dt) return true;
    return false;
}

void growleaf::comp_pntinit() {
    const double& initpos = pleaf_.init_pos();
    const double& initrad = pleaf_.init_rad();
    const int&    ncpnts  = pleaf_.init_ncpnts();
    double dtheta = 2.0 * PI / ncpnts;
    double theta  = 0.0;
    pntinit_.resize(ncpnts); 
    for (int i = 0; i < ncpnts; i ++) {
	 pntinit_[i] = vectR2(initpos * cos(theta), initpos * sin(theta));
	 theta += dtheta;
    }
}

void growleaf::find_minpnt(vectR2& minpnt, const sucusfield& Sf) const {
    const int&    ncpnts   = pleaf_.init_ncpnts();
    minpnt = pntinit_[0];
    double fmin = Sf(minpnt);
    for (int i = 1; i < ncpnts; i ++) {
        double fpnt = Sf(pntinit_[i]);
        if (fmin > fpnt) {
            fmin   = fpnt;
            minpnt = pntinit_[i];
        }
    }
}

void growleaf::deformmove_typeI(leaves&  Lf, const sucuscurrent& Sc,
                                             const double& dt) const {
    const double& vt     = pleaf_.vel_translation();
    const double& ve     = pleaf_.vel_extension();
    const double& alphI  = pleaf_.alph_translationI();
    const double& epsrI  = pleaf_.epsratioI_dfrm_cmp();
    const double& epsrII = pleaf_.epsratioII_dfrm_cmp();
    const double& rlg    = pleaf_.ratio_localglobal();
    for (int ilf = 0; ilf < Lf.nlves(); ilf ++) {
        vector<vectR2> grdf = Lf(ilf).get_grad(Sc());

        vector<vectR2> ngrdf(Lf(ilf).nvs());
        vector<double> dfdt(Lf(ilf).nvs());
        vector<double> dv(Lf(ilf).nvs());
        vectR2 grdSavg(0.0, 0.0);
        double ds_ave   = Lf(ilf).len() / Lf(ilf).nvs();
        double eps_dfrm = epsrI * ds_ave * ds_ave;
        for (int iv = 0; iv < Lf(ilf).nvs(); iv ++) {
            grdSavg += grdf[iv];
        }
	grdSavg = grdSavg / (double)Lf(ilf).nvs();
        double grdSavgabs = Norm(grdSavg);
        for (int iv = 0; iv < Lf(ilf).nvs(); iv ++) {
            const vectR2& df = grdf[iv];
            vectR2 ngrdf = df      * rlg 
                         + grdSavg * (1.0 - rlg); 
            double ngrdft = Iprod(ngrdf, Lf(ilf).t(iv));
            dfdt[iv]      = fabsf(ngrdft);
        }
        for (int iv = 0; iv < Lf(ilf).nvs(); iv ++) {
            dv[iv] = dt * growratio_t(dfdt[iv], grdSavgabs);
        }
        const vectR2& cp = Lf(ilf).c();
        double r   = Norm(cp);
        vectR2 vel;
  
        // Rule (3): translation slowed down with the age of the leaf,
        //   v_c,0 / (1 + vel_slow_age * age)   (vel_slow_age = 0: no slowdown)
        double sfa = slowfactor_age(Lf(ilf).age());
	if (r != 0.0) {
            vectR2 dir_fromO =  cp / r;
            vel = (dt * vt * sfa * (1.0 + alphI * grdSavgabs)) * grdSavg 
                + (dt * ve) * dir_fromO; 
        } else {
            vel = (dt * vt * sfa * (1.0 + alphI * grdSavgabs)) * grdSavg; 
        }
        Lf(ilf).deform_move(dv, vel, eps_dfrm, epsrII);
	int nvs = Lf(ilf).len() / pleaf_.init_ds();
	Lf(ilf).reform(nvs);
    }
    Lf.age(dt);
    Lf.exist_redefined();
}

void growleaf::deformmove_typeII(leaves&  Lf, const sucuscurrent& Sc,
                                             const double& dt) const {
    const double& vt     = pleaf_.vel_translation();
    const double& ve     = pleaf_.vel_extension();
    const double& alphI  = pleaf_.alph_translationI();
    const double& epsrI  = pleaf_.epsratioI_dfrm_cmp();
    const double& epsrII = pleaf_.epsratioII_dfrm_cmp();
    const double& rlg    = pleaf_.ratio_localglobal();
    for (int ilf = 0; ilf < Lf.nlves(); ilf ++) {
        vector<vectR2> grdf = Lf(ilf).get_grad(Sc());

        vector<vectR2> ngrdf(Lf(ilf).nvs());
        vector<double> dfdt(Lf(ilf).nvs());
        vector<double> dv(Lf(ilf).nvs());
        vectR2 grdSavg(0.0, 0.0);
        double ds_ave   = Lf(ilf).len() / Lf(ilf).nvs();
        double eps_dfrm = epsrI * ds_ave * ds_ave;
        for (int iv = 0; iv < Lf(ilf).nvs(); iv ++) {
            grdSavg += grdf[iv];
        }
	grdSavg = grdSavg / (double)Lf(ilf).nvs();
        double grdSavgabs = Norm(grdSavg);

        for (int iv = 0; iv < Lf(ilf).nvs(); iv ++) {
             const vectR2& df = grdf[iv];
             double df_abs       = Norm(df);
             double grdSavgabs0 = grdSavgabs;
             if (df_abs      == 0.0) df_abs       = 1.0;
             if (grdSavgabs0 == 0.0) grdSavgabs0 = 1.0;
             vectR2 ngrdf = df      * ( rlg        / df_abs) 
                          + grdSavg * ((1.0 - rlg) / grdSavgabs0);
             double ngrdft = Iprod(ngrdf, Lf(ilf).t(iv));
             dfdt[iv]      = fabsf(ngrdft);
        }

        for (int iv = 0; iv < Lf(ilf).nvs(); iv ++) {
            dv[iv] = dt * growratio_t(dfdt[iv], grdSavgabs);
        }
        const vectR2& cp = Lf(ilf).c();
        double r   = Norm(cp);
        vectR2 vel;
  
        // Rule (3): translation slowed down with the age of the leaf,
        //   v_c,0 / (1 + vel_slow_age * age)   (vel_slow_age = 0: no slowdown)
        double sfa = slowfactor_age(Lf(ilf).age());
	if (r != 0.0) {
            vectR2 dir_fromO =  cp / r;
            vel = (dt * vt * sfa * (1.0 + alphI * grdSavgabs)) * grdSavg 
                + (dt * ve) * dir_fromO; 
        } else {
            vel = (dt * vt * sfa * (1.0 + alphI * grdSavgabs)) * grdSavg; 
        }
        Lf(ilf).deform_move(dv, vel, eps_dfrm, epsrII);
	int nvs = Lf(ilf).len() / pleaf_.init_ds();
	Lf(ilf).reform(nvs);
    }
    Lf.age(dt);
    Lf.exist_redefined();
}

double growleaf::slowfactor_age(const double& age) const {
    const double& vsa = pleaf_.vel_slow_age();
    if (vsa <= 0.0) return 1.0;
    return 1.0 / (1.0 + vsa * age);
}

double growleaf::growratio_t(const double& dfdt,
                             const double& grdSavgabs) const {
    const double& ve0   = pleaf_.vel_enlarge0();
    const double& veI   = pleaf_.vel_enlargeI();
    const double& veII  = pleaf_.vel_enlargeII();
    const double& bI    = pleaf_.beta_enlargeI();
    double gr = (ve0 + veI * dfdt + veII * dfdt * dfdt) 
              * (1.0 + bI * grdSavgabs); 
    return gr;
}



