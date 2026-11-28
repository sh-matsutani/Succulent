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

#include "sucussource.h"

//-------------------------------------------------------------------
//       sucussource
//-------------------------------------------------------------------
 
sucussource::sucussource(const square& Sq) {
   o_.setby(Sq);
}

sucussource::sucussource(const sheaf<QsmpII, double>& o) {
   o_ = o;
}

sucussource::sucussource(const sucussource&    Sf) {
   o_ = Sf.o_;
}

void sucussource::setby(const square& Sq) {
    o_.setby(Sq);
    for (iSqII isq = Sq.SpII().begin(); isq != Sq.SpII().end(); ++isq)
        o_(isq) = 0.0; 
}

void sucussource::setby(const sheaf<QsmpII, double>& o) {
   o_ = o;
}

void sucussource::setby(const sucussource&    Sf) {
   o_ = Sf.o_;
}

void sucussource::print() const {
   //o_.print();
}

void sucussource::write(ofstream& fout) const {
   o_.write(fout);
}

void sucussource::read(ifstream& fin) {
   o_.read(fin);
}

void sucussource::operator=(const sucussource&    Sf) {
   o_ = Sf.o_;
}


