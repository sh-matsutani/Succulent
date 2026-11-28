#include <iostream>
#include <format>
#include <cstdio>
#include <fstream>
#include <strstream>
#include <complex>
#include <vector>
#include <stack>
#include <list>
#include <string>
#include <cassert>
#include <iomanip>
#include <deque>

using namespace std;

#include "definition.h"
#include "basicutils.h"
#include "iparams.h"
#include "square_all.h"
#include "squareadd_all.h"
#include "leaf.h"
#include "sucusfield.h"
#include "sucussource.h"
#include "diffusesucus.h"
#include "growleaf.h"
#include "progresssucus.h"
#include "dispsucculent.h"
#include "input_def.h"
#include "input.h"
using namespace std;
using namespace Succulent;
#include "init.h"

int main(int argc, char** argv)
{

    cout.setf(ios::scientific);
    if (argc < 2) {
        cerr << "usage: Sucus.exe data.inp" << endl;
        return 0;
    }

    // Mesh.Debug     (default true ): echo of the input data
    // Progress.Debug (default false): detailed messages of the time steps
    // Output.Dinterval (default 0)  : one line of progress every Dinterval
    //                                 steps (0: none)
    {
        ifstream test(argv[1]);
        if (!test.is_open()) {
            cerr << "Error: cannot open the input file " << argv[1] << endl;
            return 1;
        }
    }
    inputdata::params IPs;
    IPs.setby(*(++argv));
    IPs.set();
    if (IPs.Debug()) IPs.print();
    const inputdata::mesh&          IMesh = IPs.Mesh();
    const inputdata::Leaf&          ILf   = IPs.Lf();
    const inputdata::Diffuse&       IDff  = IPs.Dff();
    const inputdata::Progress&      IPrg  = IPs.Prg();
    const inputdata::Output&        IOut  = IPs.Out();
    const bool Debug_prog = IPrg.Debug();
    const int  Dint       = IOut.Dinterval();

    if (Debug_prog) cout << "inputdata finished  " << endl;

    srand(3);

    init INIT;

    
    square Sq;
    INIT(Sq, IMesh);
    //oboxZ Reg(vectZ2(200,200), vectZ2(0,0));
    oboxZ Reg(Sq.Ssize(), vectZ2(0, 0));
    Grad.tuned(Reg);
    Div.tuned(Reg);

    if (Debug_prog) cout << "Square initialized  " << endl;
    growleaf  Grow;
    INIT(Grow, Sq, ILf);
    if (Debug_prog) cout << "Grow initialized  " << endl;
    diffusesucus   Diff;
    INIT(Diff, Sq, IDff);
    if (Debug_prog) cout << "Diff initialized  " << endl;
    progresssucus  Prog;
    INIT(Prog, IPrg);
    if (Debug_prog) cout << "Prog initialized  " << endl;
    
    dispparameter  Dpara;
    outpsucculent  OutS;
    INIT(Dpara, OutS, IOut);
    if (Debug_prog) cout << "Disp parameter initialized  " << endl;


    leaves   Lf(Sq);

    sucusfield    Sf(Sq);
    sucuscurrent  Sc(Sq);
    sucussource   Ss(Sq);
    double dt  = Prog.dt();
    double dtL = Prog.dtL();
    double t   = 0.0;
    Diff(Lf, Ss);
    Sf() = Ss();
    double fmax, fmin;
    Sf.maxmin(fmax, fmin);
    if (Debug_prog) cout << " : Maxmin : " << fmax << ", " << fmin << endl;
    {
     string sucusname = Dpara.sucusname(0);	
     dispsucculent DSC(Sf(), sucusname);	
     //DSC.Ddata_contour(5);
     DSC.TobmpImg();
    }

    for (int itime = 1; !Prog.doesfinish(itime); itime ++){
        if (Debug_prog) cout << itime << " :  " << endl;
        Diff(Sf, Sc);
        Diff(Lf, Ss);
        Diff(Sc, Ss, dt, Sf);
        Sf.maxmin(fmax, fmin);
        if (Debug_prog)
            cout << itime << " : maxmin : " << fmax << ", " << fmin << endl;
        if (Prog.willputaleaf(itime)) {
            if (Debug_prog) cout << itime << " : firstleaf :" << endl;
            Grow.firstleaf(Lf);
	}
        if (Prog.willgrowleaf(itime)) {
            if (Debug_prog) cout << itime << " : growleaf :" << endl;
            Grow(Lf, Sc, dtL);
            Grow.generate(Lf, Sf);
        }
        if (Dpara.willoutput(itime)) {
            string leafname = Dpara.leafname(itime);	
                   dispsucculent DSL(Sq, leafname);	
            DSL.initialize();
            leaves   Lf0(Sq);
            Lf0 = Lf;
            DSL.Ddata_leaves(Lf0);
            DSL.Tobmp();

            string sucusname = Dpara.sucusname(itime);	
            dispsucculent DSC(Sf(), sucusname);	
            DSC.TobmpImg();
            string sucusCname = Dpara.sucusCname(itime);	
            dispsucculent DSCC(Sf(), sucusCname);	
            DSCC.Ddata_contour(10);
            DSCC.Tobmp();
            OutS(Sf(), t, itime);
        }
        if (Dint > 0 && itime % Dint == 0) {
            cout << "itime " << setw(7) << itime
                 << "  t = " << fixed << setprecision(2) << itime * dt
                 << "  leaves " << Lf.nlves()
                 << "  psi max/min " << scientific << setprecision(2)
                 << fmax << " / " << fmin << endl;
            cout << setprecision(6);
        }
        t += dt;
    }
    exit(0);
    return 0;
}
