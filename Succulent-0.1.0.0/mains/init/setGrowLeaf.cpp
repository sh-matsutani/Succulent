
#include <iostream>
#include <stdio.h>
#include <fstream>
#include <strstream>
#include <complex>
#include <vector>
#include <stack>
#include <list>
#include <string>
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
#include "growleaf.h"
#include "diffusesucus.h"
#include "progresssucus.h"
#include "dispsucculent.h"
#include "input_def.h"
#include "input.h"
using namespace std;
using namespace Succulent;
#include "init.h"

void setGrowLeaf::operator()(growleaf&              GLf,
                             const square&          Sq,
                             const inputdata::Leaf& ILf) {
    paramsleaf Plf;
    // typeI (Rule 4 of the paper) unless typeII is specified
    int itype = 1;
    if (ILf.type() == string("typeII")) itype = 2;
    Plf.setby(ILf.init_pos(), ILf.init_rad(),
              ILf.vel_translation(),
              ILf.vel_extension(),
              ILf.vel_enlarge0(),
              ILf.vel_enlargeI(),
              ILf.vel_enlargeII(),
              ILf.alph_translationI(),
              ILf.vel_slow_age(),
              ILf.beta_enlargeI(),
              ILf.ratio_localglobal(),
              ILf.dist_min(),
              ILf.deltat_leaves(),
              ILf.epsratioI_dfrm_cmp(),
              ILf.epsratioII_dfrm_cmp(),
              ILf.init_nvs(), ILf.init_ncpnts(),
	      itype);
    GLf.setby(Plf,  Sq);
}

