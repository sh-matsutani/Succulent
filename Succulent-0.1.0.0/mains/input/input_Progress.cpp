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
#include "input_Progress.h"
using namespace  input;
using namespace  Succulent;
using namespace  Succulent::inputdata;

#define ipin iparams::pin
#define iPin iparams::Pin


void Progress::set(const bool& debug){
    set("Progress", debug);
}

void Progress::set(const string& scopename, const bool& debug){
    if (!iparams::scope(scopename)) {
        cerr << scopename << " cannot be found. " << endl;
        return;
    }
    if(!ipin("type",      type_,      debug)) type_     =  string("ordinary");
    if(!ipin("iterminal", iterminal_, debug))         iterminal_ = 10;
    if(!ipin("ibegin_leaf", ibegin_leaf_, debug)) ibegin_leaf_ = 10;
    if(!ipin("interval_leaf", interval_leaf_, debug)) interval_leaf_ = 10;
    if(!ipin("dt", dt_, debug))                       dt_ = 1.0e-3;
    string s;
    Debug_ = false;
    if (ipin("Debug", s, debug)) Debug_ = str2bool(s, false, "Progress.Debug");
}

void Progress::print() const {
    cout << "Progress:  " << endl;
    cout << "type          = " << type_ << endl;
    cout << "iterminal     = " << iterminal_ << endl;
    cout << "interval_leaf = " << interval_leaf_ << endl;
    cout << "ibegin_leaf   = " << ibegin_leaf_ << endl;
    cout << "dt            = " << dt_ << endl;
    cout << "Debug         = " << (Debug_ ? "true" : "false") << endl;
}



void Progress::operator=(const Progress& PGinp) {
   setby(PGinp);
}

void Progress::setby(const Progress& PGinp) {
    file_           = PGinp.file_;
    debug_          = PGinp.debug_;
    iterminal_      = PGinp.iterminal_;
    ibegin_leaf_    = PGinp.ibegin_leaf_;
    interval_leaf_  = PGinp.interval_leaf_;
    dt_             = PGinp.dt_;
    Debug_          = PGinp.Debug_;
}



