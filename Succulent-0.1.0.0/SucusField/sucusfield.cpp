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

//-------------------------------------------------------------------
//       sucusfield
//-------------------------------------------------------------------
 
sucusfield::sucusfield(const square& Sq) {
   o_.setby(Sq);
}

sucusfield::sucusfield(const sheaf<QsmpII, double>& o) {
   o_ = o;
}

sucusfield::sucusfield(const sucusfield&    Sf) {
   o_ = Sf.o_;
}

void sucusfield::setby(const square& Sq) {
   o_.setby(Sq);
   for (iSqII isq = Sq.SpII().begin(); isq != Sq.SpII().end(); ++isq)
        o_(isq) = 0.0; 
}

void sucusfield::setby(const sheaf<QsmpII, double>& o) {
   o_ = o;
}

void sucusfield::setby(const sucusfield&    Sf) {
   o_ = Sf.o_;
}

void sucusfield::print() const {
   //o_.print();
}

void sucusfield::write(ofstream& fout) const {
   o_.write(fout);
}

void sucusfield::read(ifstream& fin) {
   o_.read(fin);
}

void sucusfield::operator=(const sucusfield&    Sf) {
   o_ = Sf.o_;
}

void sucusfield::maxmin(double& max, double& min) const {
   const square& Sq = o_.S();
   max = o_(Sq.SpII().begin());
   min = o_(Sq.SpII().begin());
   for (iSqII isq = Sq.SpII().begin(); isq != Sq.SpII().end(); ++isq) {
       if (o_(isq) > max)  max = o_(isq);
       if (o_(isq) < min)  min = o_(isq);
   }
}

//-------------------------------------------------------------------
//       sucuscurrent
//-------------------------------------------------------------------

sucuscurrent::sucuscurrent(const square& S) {
    setby(S);
}

sucuscurrent::sucuscurrent(const sheaf<QsmpII, double>& o) {
    setby(o);
}

sucuscurrent::sucuscurrent(const sucuscurrent&    Sc) {
    setby(Sc);
}

void sucuscurrent::setby(const square& S) {
    o_.setby(S);
    for (iSqIx isq = S.SpIx().begin(); isq != S.SpIx().end(); ++isq)
        o_.x(isq) = 0.0; 
    for (iSqIy isq = S.SpIy().begin(); isq != S.SpIy().end(); ++isq)
        o_.y(isq) = 0.0; 
}

void sucuscurrent::setby(const sucuscurrent& Sc) {
    o_ = Sc.o_;
}

void sucuscurrent::setby(const sheafV<double>& o) {
    o_ = o;
}

void sucuscurrent::print() const {
//    o_.print();
}

void sucuscurrent::write(ofstream& fout) const {
    o_.write(fout);
}

void sucuscurrent::read( ifstream& fin) {
    o_.read(fin);
}

void sucuscurrent::operator=(const sucuscurrent& Sc) {
    setby(Sc);
}



