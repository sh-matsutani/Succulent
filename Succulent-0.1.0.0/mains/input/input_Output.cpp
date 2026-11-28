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
#include "input_Output.h"
using namespace  input;
using namespace  Succulent;
using namespace  Succulent::inputdata;

#define ipin iparams::pin
#define iPin iparams::Pin


void Output::set(const bool& debug){
    set("Output", debug);
}

void Output::set(const string& scopename, const bool& debug){
    if (!iparams::scope(scopename)) {
        cerr << scopename << " cannot be found. " << endl;
        return;
    }
    if(!ipin("filehead",  filehead_,  debug)) filehead_  = string("data.csv");
    if(!ipin("iterminal", iterminal_, debug)) iterminal_ = 10;
    if(!ipin("interval",  interval_,  debug)) interval_  = 1;
    if(!ipin("ibegin",    ibegin_,    debug)) ibegin_    = 1;
    if(!ipin("iend",      iend_,      debug)) iend_      = 1;
    if(!ipin("x",         x_,         debug)) x_         = 0.0;
    if(!ipin("y",         y_,         debug)) y_         = 0.0;
    if(!ipin("Dinterval", Dinterval_, debug)) Dinterval_ = 0;
}

void Output::setby(const Output& Out) {
    file_       = Out.file_;
    debug_      = Out.debug_;
    filehead_   = Out.filehead_;
    iterminal_  = Out.iterminal_;
    interval_   = Out.interval_;
    ibegin_     = Out.ibegin_;
    iend_       = Out.iend_;
    x_          = Out.x_;
    y_          = Out.y_;
    Dinterval_  = Out.Dinterval_;
}

void Output::operator=(const Output& Out) { 
    setby(Out);
}


void Output::print() const {
    cout << "Output:  " << endl;
    cout << "filehead     = " << filehead_ << endl;
    cout << "iterminal    = " << iterminal_ << endl;
    cout << "interval     = " << interval_ << endl;
    cout << "ibegin       = " << ibegin_ << endl;
    cout << "iend         = " << iend_ << endl;
    cout << "x            = " << x_ << endl;
    cout << "y            = " << y_ << endl;
    cout << "Dinterval    = " << Dinterval_ << endl;
}
