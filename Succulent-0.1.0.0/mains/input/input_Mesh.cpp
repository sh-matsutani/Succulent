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
#include "input_Mesh.h"
using namespace  input;
using namespace  Succulent;
using namespace  Succulent::inputdata;

#define ipin iparams::pin
#define iPin iparams::Pin

void mesh::set(const bool& debug){
    set("Mesh", debug);
}

// Debug in class Mesh controls the echo of all the input data
// (default: true, since errors in the input are the most frequent).
void mesh::readDebug(){
    Debug_ = true;
    if (!iparams::scope("Mesh")) return;
    string s;
    if (ipin("Debug", s, false)) Debug_ = str2bool(s, true, "Mesh.Debug");
}

void mesh::set(const string& scopename, const bool& debug){
    if (debug) COUT << "On mesh ::" << scopename << endl;
    if (!iparams::scope(scopename)) {
        cerr << scopename << " cannot be found. " << endl;
        return;
    }
    string s;
    Debug_ = true;
    if (ipin("Debug", s, false)) Debug_ = str2bool(s, true, "Mesh.Debug");
    if(!ipin("xmax", xmax_, debug)) xmax_ =  2.0e-1;
    if(!ipin("xmin", xmin_, debug)) xmin_ = -2.0e-1;
    if(!ipin("ymax", ymax_, debug)) ymax_ =  2.0e-1;
    if(!ipin("ymin", ymin_, debug)) ymin_ = -2.0e-1;
    if(!ipin("nx", nx_, debug)) nx_ = 10;
    if(!ipin("ny", ny_, debug)) ny_ = 10;
}

void mesh::print() const {
    COUT << "Mesh:  " << endl;
    COUT << "Debug = " << (Debug_ ? "true" : "false") << endl;
    COUT << "xmax  = " << xmax_   << endl;
    COUT << "xmin  = " << xmin_   << endl;
    COUT << "nx    = " << nx_   << endl;
    COUT << "ymax  = " << ymax_   << endl;
    COUT << "ymin  = " << ymin_   << endl;
    COUT << "ny    = " << ny_   << endl;
}

mesh::mesh(const mesh& Mesh) : jparams(Mesh) {
    Debug_ = Mesh.Debug_;
    xmax_  = Mesh.xmax_;
    xmin_  = Mesh.xmin_;
    nx_    = Mesh.nx_;
    ymax_  = Mesh.ymax_;
    ymin_  = Mesh.ymin_;
    ny_    = Mesh.ny_;
}

void mesh::operator=(const mesh& Mesh) {
    this->jparams::operator=(Mesh);
    Debug_ = Mesh.Debug_;
    xmax_  = Mesh.xmax_;
    xmin_  = Mesh.xmin_;
    nx_    = Mesh.nx_;
    ymax_  = Mesh.ymax_;
    ymin_  = Mesh.ymin_;
    ny_    = Mesh.ny_;
}


