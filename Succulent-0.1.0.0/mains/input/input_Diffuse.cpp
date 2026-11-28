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
#include "input_Diffuse.h"
using namespace  input;
using namespace  Succulent;
using namespace  Succulent::inputdata;

#define ipin iparams::pin
#define iPin iparams::Pin


void Diffuse::set(const bool& debug){
    set("Diffuse", debug);
}

void Diffuse::set(const string& scopename, const bool& debug){
    if (!iparams::scope(scopename)) {
        cerr << scopename << " cannot be found. " << endl;
        return;
    }
    if(!ipin("diff_coef",        diff_coef_,   debug))
           diff_coef_   = 0.0;
    if(!ipin("center_radius",    center_radius_,    debug))
           center_radius_    = 0.0;
    if(!ipin("center_strength",  center_strength_,  debug))
           center_strength_    = 0.0;
    if(!ipin("leaf_init_strength",leaf_init_strength_,debug))
          leaf_init_strength_  = 0.0;
    if(!ipin("leaf_finl_strength",leaf_finl_strength_,debug))
          leaf_finl_strength_  = 0.0;
    if(!ipin("leaf_age0",        leaf_age0_,        debug))
          leaf_age0_    = 0.0;
    if(!ipin("leaf_ageI",        leaf_ageI_,        debug))
          leaf_ageI_    = 0.0;
}

void Diffuse::print() const {
    cout << "Diffuse:  " << endl;
    cout << "diff_coef         = " << diff_coef_      << endl;
    cout << "center_radius     = " << center_radius_  << endl;
    cout << "center_strength   = " << center_strength_  << endl;
    cout << "leaf_init_strength = " << leaf_init_strength_ << endl;
    cout << "leaf_finl_strength = " << leaf_finl_strength_ << endl;
    cout << "leaf_age0         = " << leaf_age0_  << endl;
    cout << "leaf_ageI         = " << leaf_ageI_  << endl;
}

void Diffuse::operator=(const Diffuse& DFinp) {
   setby(DFinp);
}

void Diffuse::setby(const Diffuse& DFinp) {
    file_              = DFinp.file_;
    debug_             = DFinp.debug_;
    diff_coef_         = DFinp.diff_coef_;
    center_radius_     = DFinp.center_radius_;
    center_strength_   = DFinp.center_strength_;
    leaf_init_strength_ = DFinp.leaf_init_strength_;
    leaf_finl_strength_ = DFinp.leaf_finl_strength_;
    leaf_age0_          = DFinp.leaf_age0_;
    leaf_ageI_         = DFinp.leaf_ageI_;
}



