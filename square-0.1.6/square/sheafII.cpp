#include <iostream>
#include <fstream>
#include <strstream>
#include <complex>
#include <vector>
#include <stack>
#include <list>
#include <string>
#include <cassert>

using namespace std;

#include "cmplex.h"
#include "vectII.h"
#include "qsimplex.h"
#include "square.h"
#include "sheaf.h"


///friend define

/*
template<class Qsmplex, class Value> 
 friend
  sheaf<Qsmplex, Value> 
  sheaf<Qsmplex, Value>::operator*(const Value& a,
                                 const sheaf<Qsmplex, Value>& b) {
    sheaf<Qsmplex, Value> rtnsf(b.S());
    for(isequence iq = b.begin(); iq != b.end(); ++iq ) {
        rtnsf(iq) = a * b(iq);
    }
    return rtnsf;
}

template<> 
  sheaf<QsmpIx, int> operator*(const int& a,
                                 const sheaf<QsmpIx, int>& b) {
    sheaf<QsmpIx, int> rtnsf(b.S());
    for(isequence iq = b.begin(); iq != b.end(); ++iq ) {
        rtnsf(iq) = a * b(iq);
    }
    return rtnsf;
}

template<> 
  sheaf<QsmpIy, int> operator*(const int& a,
                                 const sheaf<QsmpIy, int>& b) {
    sheaf<QsmpIy, int> rtnsf(b.S());
    for(isequence iq = b.begin(); iq != b.end(); ++iq ) {
        rtnsf(iq) = a * b(iq);
    }
    return rtnsf;
}


template<> 
  sheaf<QsmpII, int> operator*(const int& a,
                                 const sheaf<QsmpII, int>& b) {
    sheaf<QsmpII, int> rtnsf(b.S());
    for(isequence iq = b.begin(); iq != b.end(); ++iq ) {
        rtnsf(iq) = a * b(iq);
    }
    return rtnsf;
}

template<> 
  sheaf<QsmpIx, double> operator*(const double& a,
                                 const sheaf<QsmpIx, double>& b) {
    sheaf<QsmpIx, double> rtnsf(b.S());
    for(isequence iq = b.begin(); iq != b.end(); ++iq ) {
        rtnsf(iq) = a * b(iq);
    }
    return rtnsf;
}

template<> 
  sheaf<QsmpIy, double> operator*(const double& a,
                                 const sheaf<QsmpIy, double>& b) {
    sheaf<QsmpIy, double> rtnsf(b.S());
    for(isequence iq = b.begin(); iq != b.end(); ++iq ) {
        rtnsf(iq) = a * b(iq);
    }
    return rtnsf;
}


template<> 
  sheaf<QsmpII, double> operator*(const double& a,
                                 const sheaf<QsmpII, double>& b) {
    sheaf<QsmpII, double> rtnsf(b.S());
    for(isequence iq = b.begin(); iq != b.end(); ++iq ) {
        rtnsf(iq) = a * b(iq);
    }
    return rtnsf;
}
*/


/* 
template  sheaf<QsmpIx, int> operator*(const sheaf<QsmpIx, int>& f,
                                            const sheaf<QsmpIx, int>& g);
template  sheaf<QsmpIy, int> operator*(const sheaf<QsmpIy, int>& f,
                                            const sheaf<QsmpIy, int>& g);
template  sheaf<QsmpII, int> operator*(const sheaf<QsmpII, int>& f,
                                            const sheaf<QsmpII, int>& g);
template  sheaf<QsmpIx, double> operator*(const sheaf<QsmpIx, double>& f,
                                               const sheaf<QsmpIx, double>& g);
template  sheaf<QsmpIy, double> operator*(const sheaf<QsmpIy, double>& f,
                                               const sheaf<QsmpIy, double>& g);
template  sheaf<QsmpII, double> operator*(const sheaf<QsmpII, double>& f,
                                               const sheaf<QsmpII, double>& g);

*/

template  sheaf<QsmpIx, int> operator*(const int& a,
                                            const sheaf<QsmpIx, int>& b);
template  sheaf<QsmpIy, int> operator*(const int& a,
                                            const sheaf<QsmpIy, int>& b);
template  sheaf<QsmpII, int> operator*(const int& a,
                                            const sheaf<QsmpII, int>& b);
template  sheaf<QsmpIx, double> operator*(const double& a,
                                               const sheaf<QsmpIx, double>& b);
template  sheaf<QsmpIy, double> operator*(const double& a,
                                               const sheaf<QsmpIy, double>& b);
template  sheaf<QsmpII, double> operator*(const double& a,
                                               const sheaf<QsmpII, double>& b);
/* */
