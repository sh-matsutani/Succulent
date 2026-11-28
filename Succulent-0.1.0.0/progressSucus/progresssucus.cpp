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

#include "progresssucus.h"



//------------------------------------------------------------------
//     PSparameter
//------------------------------------------------------------------
PSparameter::PSparameter(const int&    iterminal,
                         const int&    ibegin_leaf,
                         const int&    interval_leaf,
                         const double& dt) {
    setby(iterminal, ibegin_leaf, interval_leaf, dt);
};

PSparameter::PSparameter(const PSparameter& PSP) {
    setby(PSP);
};

void PSparameter::setby(const int&    iterminal,
                        const int&    ibegin_leaf,
                        const int&    interval_leaf,
                        const double& dt) {
    iterminal_     = iterminal;
    ibegin_leaf_   = ibegin_leaf;
    interval_leaf_ = interval_leaf;
    dt_            = dt;
}

void PSparameter::setby(const PSparameter& PSP) {
    iterminal_     = PSP.iterminal_;
    ibegin_leaf_   = PSP.ibegin_leaf_;
    interval_leaf_ = PSP.interval_leaf_;
    dt_            = PSP.dt_;
}

void  PSparameter:: operator=(const PSparameter& PSP) {
    setby(PSP);
};

//------------------------------------------------------------------
//     progresssucus
//------------------------------------------------------------------
progresssucus::progresssucus(const PSparameter& params) {
    setby(params);
}

progresssucus::progresssucus(const progresssucus& Psucus) {
    setby(Psucus);
}

void progresssucus::setby(const PSparameter& params) {
    params_  = params;
}

void progresssucus::setby(const progresssucus& Psucus) {
    params_  = Psucus.params_;
}

void progresssucus::operator=(const progresssucus& Psucus) {
    setby(Psucus);
}


