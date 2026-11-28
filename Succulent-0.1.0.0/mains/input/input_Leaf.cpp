#include <iostream>
#include <stdio.h>
#include <fstream>
#include <strstream>
#include <complex>
#include <vector>
#include <stack>
#include <list>
#include <string>



using namespace std;

#include "definition.h"
#include "basicutils.h"
#include "iparams.h"
#include "square_all.h"
#include "input_def.h"
#include "input_Leaf.h"
using namespace  input;
using namespace  Succulent;
using namespace  Succulent::inputdata;

#define ipin iparams::pin
#define iPin iparams::Pin


void Leaf::set(const bool& debug){
    set("Leaf", debug);
}

void Leaf::set(const string& scopename, const bool& debug){
    if (!iparams::scope(scopename)) {
        cerr << scopename << " cannot be found. " << endl;
        return;
    }
    if(!ipin("type",        type_,        debug)) type_ = string("typeI");
    if(!ipin("init_pos",    init_pos_,    debug)) init_pos_    = 0.0;
    if(!ipin("init_rad",    init_rad_,    debug)) init_rad_    = 0.0;
    if(!ipin("vel_translation", vel_translation_, debug)) 
                                                        vel_translation_ = 0.0;
    if(!ipin("vel_extension",  vel_extension_,  debug)) vel_extension_ = 0.0;
    if(!ipin("vel_enlarge0",   vel_enlarge0_,   debug)) vel_enlarge0_  = 0.0;
    if(!ipin("vel_enlargeI",   vel_enlargeI_,   debug)) vel_enlargeI_  = 0.0;
    if(!ipin("vel_enlargeII",  vel_enlargeII_,  debug)) vel_enlargeII_ = 0.0;
    if(!ipin("alph_translationI", alph_translationI_, debug)) 
                                                      alph_translationI_ = 0.0;
    if(!ipin("vel_slow_age", vel_slow_age_, debug)) 
                                                      vel_slow_age_ = 0.0;
    if(!ipin("beta_enlargeI", beta_enlargeI_, debug)) beta_enlargeI_ = 0.0;
    if(!ipin("ratio_localglobal", ratio_localglobal_, debug)) 
                                                      ratio_localglobal_ = 0.0;
    if(!ipin("dist_min",    dist_min_,    debug)) dist_min_    = 0.0;
    if(!ipin("epsratioI_dfrm_cmp", epsratioI_dfrm_cmp_,    debug)) 
            epsratioI_dfrm_cmp_ = 0.0;
    if(!ipin("epsratioII_dfrm_cmp", epsratioII_dfrm_cmp_,    debug)) 
            epsratioII_dfrm_cmp_ = 0.0;
    if(!ipin("deltat_leaves", deltat_leaves_,    debug)) 
            deltat_leaves_    = 0.0;
    if(!ipin("init_nvs",    init_nvs_,    debug)) init_nvs_    = 1;
    if(!ipin("init_ncpnts", init_ncpnts_, debug)) init_ncpnts_ = 1;
}

void Leaf::print() const {
    cout << "Leaf:  " << endl;
    cout << "type              = " << type_ << endl;
    cout << "init_pos          = " << init_pos_  << endl;
    cout << "init_rad          = " << init_rad_  << endl;
    cout << "vel_translation   = " << vel_translation_ << endl;
    cout << "vel_extension     = " << vel_extension_ << endl;
    cout << "vel_enlarge0      = " << vel_enlarge0_ << endl;
    cout << "vel_enlargeI      = " << vel_enlargeI_ << endl;
    cout << "vel_enlargeII     = " << vel_enlargeII_ << endl;
    cout << "alph_translationI = " << alph_translationI_ << endl;
    cout << "vel_slow_age      = " << vel_slow_age_ << endl;
    cout << "beta_enlargeI     = " << beta_enlargeI_ << endl;
    cout << "ratio_localglobal = " << ratio_localglobal_ << endl;
    cout << "dist_min          = " << dist_min_  << endl;
    cout << "deltat_leaves     = " << deltat_leaves_ << endl;
    cout << "epsratioI_dfrm_cmp  = " << epsratioI_dfrm_cmp_ << endl;
    cout << "epsratioII_dfrm_cmp = " << epsratioII_dfrm_cmp_ << endl;
    cout << "init_nvs_         = " << init_nvs_  << endl;
    cout << "init_ncpnts_      = " << init_ncpnts_ << endl;
}


void Leaf::operator=(const Leaf& Lfinp) {
   setby(Lfinp);
}

void Leaf::setby(const Leaf& Lfinp) {
    file_                = Lfinp.file_;
    debug_               = Lfinp.debug_;
    init_pos_            = Lfinp.init_pos_;
    init_rad_            = Lfinp.init_rad_;
    vel_translation_     = Lfinp.vel_translation_;
    vel_extension_       = Lfinp.vel_extension_;
    vel_enlarge0_        = Lfinp.vel_enlarge0_;
    vel_enlargeI_        = Lfinp.vel_enlargeI_;
    vel_enlargeII_       = Lfinp.vel_enlargeII_;
    alph_translationI_   = Lfinp.alph_translationI_;
    vel_slow_age_        = Lfinp.vel_slow_age_;
    beta_enlargeI_       = Lfinp.beta_enlargeI_;
    ratio_localglobal_   = Lfinp.ratio_localglobal_;
    dist_min_            = Lfinp.dist_min_;
    deltat_leaves_       = Lfinp.deltat_leaves_;
    epsratioI_dfrm_cmp_  = Lfinp.epsratioI_dfrm_cmp_;
    epsratioII_dfrm_cmp_ = Lfinp.epsratioII_dfrm_cmp_;
    init_nvs_            = Lfinp.init_nvs_;
    init_ncpnts_         = Lfinp.init_ncpnts_;
}



