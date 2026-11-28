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
#include "sheafv.h"
#include "morphism.h"

gradient     Grad;
divergence   Div;
pairing      Pairing;
maxabsS      MaxabsS;
convert      Convert;
convertSV    ConvertSV;
inverseMatrixPCGM invMatPCGM;
minimum      Min_p;
maximum      Max_p;

void tuned(const oboxZ& obox) {
    Grad.tuned(obox);
    Div.tuned(obox);
    Pairing.tuned(obox);
    MaxabsS.tuned(obox);
    //Convert.tuned(obox);
    ConvertSV.tuned(obox);
    invMatPCGM.tuned(obox);
}

void tunedConvert(const oboxZ& obox, oboxZ& obconv) {
    if (obox.BCtype() == 'P') {
        vectZ2 tuneZ(0, 1);
        vectZ2 cmax(obox.omax());
        vectZ2 cmin(obox.omin() + tuneZ);
        obconv.setby(cmax, cmin, obox.inner(), 'C');
        Convert.tuned(obconv);
        return;
    }
    Convert.tuned(obox);
}

sheafV<double> gradient::operator()(const sheaf<QsmpII, double>& f) {
    const square& S = f.S();
    sheafV<double> fV(S);

    double dx = S.dS().x;
    for (iSqIx isq = S.SpIx().begin(); isq != S.SpIx().end(); ++isq) {
        if (Reg().ok(S.SpIx().ipos(isq))) {
            fV.x(isq) = (f(S.IIpo(isq)) - f(S.IImo(isq))) / dx;
            //if (fV.x(isq) != 0.0) cout << "fV.x " << fV.x(isq) << endl;
        }
    }
    double dy = S.dS().y;
    for (iSqIy isq = S.SpIy().begin(); isq != S.SpIy().end(); ++isq) {
        if (Reg().ok(S.SpIy().ipos(isq))) {
            fV.y(isq) = (f(S.IIop(isq)) - f(S.IIom(isq))) / dy;
            //if (fV.y(isq) != 0.0) cout << "fV.y " << fV.y(isq) << endl;
        }
    }
    return fV;
}

sheaf<QsmpII, double> divergence::operator()(const sheafV<double>& fV) {
    const square& S = fV.x.S();
    sheaf<QsmpII, double> f(S);
    double dx = S.dS().x;
    double dy = S.dS().y;
    for (iSqII isq = S.SpII().begin(); isq != S.SpII().end(); ++isq) {
       if (Reg().ok(S.SpII().ipos(isq))) {
           f(isq) = (fV.x(S.Ixpo(isq)) - fV.x(S.Ixmo(isq))) / dx
                  + (fV.y(S.Iyop(isq)) - fV.y(S.Iyom(isq))) / dy;
       }
    }
    return f;
}

double pairing::operator()(const sheaf<QsmpII, double>& f, 
                           const sheaf<QsmpII, double>& g) {
    const square& S = f.S();

    double sum = 0.0;
    for (iSqII isq = S.SpII().begin(); isq != S.SpII().end(); ++isq) {
        if (Reg().ok(S.SpII().ipos(isq))) {
            sum += f(isq) * g(isq);
        }
    }
    double dx = S.dS().x;
    double dy = S.dS().y;
    sum *= dx * dy;
    return sum;
}

double pairing::predecomposed(const sheaf<QsmpII, double>& f, 
                           const sheaf<QsmpII, double>& g) {
    const square& S = f.S();

    double sum = 0.0;
    for (int iy = 0; iy < S.SpII().Ssize().y; iy++) {
    for (int ix = 0; ix < S.SpII().Ssize().x; ix++) {
        iSqII isq = S.SpII().iserial(ix, iy);
        if (Reg().ok(S.SpII().ipos(isq))) {
            sum += f(isq) * g(isq);
        }
    }
    }
    double dx = S.dS().x;
    double dy = S.dS().y;
    sum *= dx * dy;
    return sum;
}

double pairing::decomposed(const sheaf<QsmpII, double>& f, 
                           const sheaf<QsmpII, double>& g) {
    const square& S = f.S();
    vector<int>    Sy(ndecomps_ + 1);
    vector<double> sum(ndecomps_);
    double         totalsum = 0.0;

    int  Ssize_y = S.SpII().Ssize().y;
    int dSsize_y = Ssize_y / ndecomps_;
    int idecomp;
    for (idecomp = 0; idecomp < ndecomps_ + 1; idecomp++) {
        if (idecomp == 0) {
            Sy[idecomp] = 0;
        } else if (idecomp == ndecomps_) {
            Sy[idecomp] = Ssize_y;
        } else {
            Sy[idecomp] = Sy[idecomp - 1] + dSsize_y;
        }
        if (idecomp != ndecomps_ ) {
            sum[idecomp] = 0.0;
        }
    }
    for (idecomp = 0; idecomp < ndecomps_; idecomp ++) {
        for (int iy = Sy[idecomp]; iy < Sy[idecomp + 1]; iy++) {
        for (int ix = 0; ix < S.SpII().Ssize().x; ix++) {
            iSqII isq = S.SpII().iserial(ix, iy);
            if (Reg().ok(S.SpII().ipos(isq))) {
                sum[idecomp] += f(isq) * g(isq);
            }
        }
        }
        totalsum += sum[idecomp];
    }
    double dx = S.dS().x;
    double dy = S.dS().y;
    totalsum *= dx * dy;
    return totalsum;
}

double maxabsS::operator()(const sheaf<QsmpII, double>& f) {
    const square& S = f.S();
    double valf;
    double maxf = f(S.SpII().begin());
    for (iSqII isq = S.SpII().begin(); isq != S.SpII().end(); ++isq) {
        if (Reg().ok(S.SpII().ipos(isq))) {
            valf = f(isq);
            if (maxf < valf) maxf = valf;
        }
    }
    return maxf;
}

sheaf<QsmpZ, double> convert::operator()(const sheaf<QsmpII, int>& f) {
    const square& S = f.S();
    sheaf<QsmpZ, double> fZ(S);

    for (iSqZ isq = S.SpZ().begin(); isq != S.SpZ().end(); ++isq) {
        if (Reg().ok(S.SpZ().ipos(isq)))
            fZ(isq) = (double)( f(S.IIpp(isq)) + f(S.IImp(isq))
                             +  f(S.IIpm(isq)) + f(S.IImm(isq)) ) / 4.0;
    }
    return fZ;
}

sheaf<QsmpZ, double> convert::operator()(const sheaf<QsmpII, double>& f) {
    const square& S = f.S();
    sheaf<QsmpZ, double> fZ(S);

    for (iSqZ isq = S.SpZ().begin(); isq != S.SpZ().end(); ++isq) {
        if (Reg().ok(S.SpZ().ipos(isq)))
            fZ(isq) = ( f(S.IIpp(isq)) + f(S.IImp(isq))
                     +  f(S.IIpm(isq)) + f(S.IImm(isq)) ) / 4.0;
    }
    return fZ;
}

sheaf<QsmpZ, vectR2> convert::operator()(const sheafV<double>& fV) {
    const square& S = fV.x.S();
    sheaf<QsmpZ, vectR2> fZ(S);

    for (iSqZ isq = S.SpZ().begin(); isq != S.SpZ().end(); ++isq) {
        if (Reg().ok(S.SpZ().ipos(isq))) {
            fZ(isq).x = (fV.x(S.Ixop(isq)) + fV.x(S.Ixom(isq))) / 2.0;
            fZ(isq).y = (fV.y(S.Iypo(isq)) + fV.y(S.Iymo(isq))) / 2.0;
        }
    }
    return fZ;
}

sheafV<double> convertSV::max(const sheaf<QsmpII, double>& f) {
    const square& S = f.S();
    sheafV<double> fV(S);
    for (iSqIx isq = S.SpIx().begin(); isq != S.SpIx().end(); ++isq) {
        if (Reg().ok(S.SpIx().ipos(isq))) {
            if (f(S.IIpo(isq)) < f(S.IImo(isq))) 
                fV.x(isq) = f(S.IImo(isq));
            else 
                fV.x(isq) = f(S.IIpo(isq));
        }
    }
    for (iSqIy isq = S.SpIy().begin(); isq != S.SpIy().end(); ++isq) {
        if (Reg().ok(S.SpIy().ipos(isq))) {
            if (f(S.IIop(isq)) < f(S.IIom(isq))) 
                fV.x(isq) = f(S.IIom(isq));
            else
                fV.x(isq) = f(S.IIop(isq));
        }
    }
    return fV;
}

sheafV<double> convertSV::operator()(const sheaf<QsmpII, double>& f) {
    const square& S = f.S();
    sheafV<double> fV(S);
    for (iSqIx isq = S.SpIx().begin(); isq != S.SpIx().end(); ++isq) {
        if (Reg().ok(S.SpIx().ipos(isq))) {
            fV.x(isq) = (f(S.IIpo(isq)) + f(S.IImo(isq))) / 2.0;
        }
    }
    for (iSqIy isq = S.SpIy().begin(); isq != S.SpIy().end(); ++isq) {
        if (Reg().ok(S.SpIy().ipos(isq))) {
            fV.y(isq) = (f(S.IIop(isq)) + f(S.IIom(isq))) / 2.0;
        }
    }
    return fV;
}

sheaf<QsmpII, double> convertSV::operator()(const sheafV<double>& fV) {
    const square& S = fV.x.S();
    sheaf<QsmpII, double> f(S);

    double dx = S.dS().x;
    double dy = S.dS().y;

    for (iSqII isq = S.SpII().begin(); isq != S.SpII().end(); ++isq) {
        if (Reg().ok(S.SpII().ipos(isq))) {
            f(isq) = (fV.x(S.Ixpo(isq)) + fV.x(S.Ixmo(isq))) * dx / 2.0
                   + (fV.y(S.Iyop(isq)) + fV.y(S.Iyom(isq))) * dy / 2.0;
        }
    }
    return f;
}

sheaf<QsmpII, double> inverseMatrixPCGM::operator()(const sheafV<double>& fV) {
    const square& S = fV.x.S();
    sheaf<QsmpII, double> invf(S);

    double dx = S.dS().x;
    double dy = S.dS().y;

    for (iSqII isq = S.SpII().begin(); isq != S.SpII().end(); ++isq) {
        if (Reg().ok(S.SpII().ipos(isq))) {
            double f = (fV.x(S.Ixpo(isq)) + fV.x(S.Ixmo(isq))) / 2.0 * dx
                     + (fV.y(S.Iyop(isq)) + fV.y(S.Iyom(isq))) / 2.0 * dy;
            if (fabs(f) > EPS_DOUBLE) invf(isq) = 1.0 / f;
            else                      invf(isq) = 1.0 / EPS_DOUBLE;
        }
    }
    return invf;
}

//--------------------------------------
//          minimum
//--------------------------------------
sheaf<QsmpII, double> minimum::operator()(const sheaf<QsmpII, double>& f,
                                          const sheaf<QsmpII, double>& g) {
    const square& S = f.S();
    sheaf<QsmpII, double> h(S);

    for (iSqII isq = S.SpII().begin(); isq != S.SpII().end(); ++isq) {
        if (f(isq) < g(isq)) h(isq) = f(isq);
        else                 h(isq) = g(isq);
    }
    return h;
}

sheafV<double> minimum::operator()(const sheafV<double>& f,
                                   const sheafV<double>& g) {
    const square& S = f.x.S();
    sheafV<double> h(S);

    for (iSqIx isq = S.SpIx().begin(); isq != S.SpIx().end(); ++isq) {
        if (f.x(isq) < g.x(isq)) h.x(isq) = f.x(isq);
        else                     h.x(isq) = g.x(isq);
    }
    for (iSqIy isq = S.SpIy().begin(); isq != S.SpIy().end(); ++isq) {
        if (f.y(isq) < g.y(isq)) h.y(isq) = f.y(isq);
        else                     h.y(isq) = g.y(isq);
    }
    return h;
}

sheaf<QsmpII, int> minimum::operator()(const sheaf<QsmpII, int>& f,
                                       const sheaf<QsmpII, int>& g) {
    const square& S = f.S();
    sheaf<QsmpII, int> h(S);

    for (iSqII isq = S.SpII().begin(); isq != S.SpII().end(); ++isq) {
        if (f(isq) < g(isq)) h(isq) = f(isq);
        else                 h(isq) = g(isq);
    }
    return h;
}

sheafV<int> minimum::operator()(const sheafV<int>& f,
                                const sheafV<int>& g) {
    const square& S = f.x.S();
    sheafV<int> h(S);

    for (iSqIx isq = S.SpIx().begin(); isq != S.SpIx().end(); ++isq) {
        if (f.x(isq) < g.x(isq)) h.x(isq) = f.x(isq);
        else                     h.x(isq) = g.x(isq);
    }
    for (iSqIy isq = S.SpIy().begin(); isq != S.SpIy().end(); ++isq) {
        if (f.y(isq) < g.y(isq)) h.y(isq) = f.y(isq);
        else                     h.y(isq) = g.y(isq);
    }
    return h;
}

//--------------------------------------
//          maximum
//--------------------------------------
sheaf<QsmpII, double> maximum::operator()(const sheaf<QsmpII, double>& f,
                                          const sheaf<QsmpII, double>& g) {
    const square& S = f.S();
    sheaf<QsmpII, double> h(S);

    for (iSqII isq = S.SpII().begin(); isq != S.SpII().end(); ++isq) {
        if (f(isq) > g(isq)) h(isq) = f(isq);
        else                 h(isq) = g(isq);
    }
    return h;
}

sheafV<double> maximum::operator()(const sheafV<double>& f,
                                   const sheafV<double>& g) {
    const square& S = f.x.S();
    sheafV<double> h(S);

    for (iSqIx isq = S.SpIx().begin(); isq != S.SpIx().end(); ++isq) {
        if (f.x(isq) > g.x(isq)) h.x(isq) = f.x(isq);
        else                     h.x(isq) = g.x(isq);
    }
    for (iSqIy isq = S.SpIy().begin(); isq != S.SpIy().end(); ++isq) {
        if (f.y(isq) > g.y(isq)) h.y(isq) = f.y(isq);
        else                     h.y(isq) = g.y(isq);
    }
    return h;
}

sheaf<QsmpII, int> maximum::operator()(const sheaf<QsmpII, int>& f,
                                       const sheaf<QsmpII, int>& g) {
    const square& S = f.S();
    sheaf<QsmpII, int> h(S);

    for (iSqII isq = S.SpII().begin(); isq != S.SpII().end(); ++isq) {
        if (f(isq) > g(isq)) h(isq) = f(isq);
        else                 h(isq) = g(isq);
    }
    return h;
}


sheafV<int> maximum::operator()(const sheafV<int>& f,
                                const sheafV<int>& g) {
    const square& S = f.x.S();
    sheafV<int> h(S);

    for (iSqIx isq = S.SpIx().begin(); isq != S.SpIx().end(); ++isq) {
        if (f.x(isq) > g.x(isq)) h.x(isq) = f.x(isq);
        else                     h.x(isq) = g.x(isq);
    }
    for (iSqIy isq = S.SpIy().begin(); isq != S.SpIy().end(); ++isq) {
        if (f.y(isq) > g.y(isq)) h.y(isq) = f.y(isq);
        else                     h.y(isq) = g.y(isq);
    }
    return h;
}
