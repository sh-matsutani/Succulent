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

void setSquare::operator()(square& Sq, 
                           const inputdata::mesh& IMesh) {
    vectZ2 Ssize(IMesh.nx(),   IMesh.ny());
    vectR2 Smax( IMesh.xmax(), IMesh.ymax());
    vectR2 Smin( IMesh.xmin(), IMesh.ymin());
    Sq.setby(Ssize, Smax, Smin);
}
