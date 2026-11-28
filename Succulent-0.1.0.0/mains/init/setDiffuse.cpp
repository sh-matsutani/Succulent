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

void setDiffuse::operator()(diffusesucus&             Diff,
                            const square&             Sq,
                            const inputdata::Diffuse& IDF) {
//  cout << "set Diffuse 00" << endl;
    paramsdiff   PD;
    PD.setby(IDF.diff_coef());
    paramssource PS;
//  cout << "set Diffuse 01" << endl;
    PS.setby(IDF.center_radius(), IDF.center_strength(),
             IDF.leaf_init_strength(),
             IDF.leaf_finl_strength(),
             IDF.leaf_age0(),
             IDF.leaf_ageI());
//  cout << "set Diffuse 02" << endl;
    Diff.setby(PD, PS, Sq);
//  cout << "set Diffuse 03" << endl;
}
