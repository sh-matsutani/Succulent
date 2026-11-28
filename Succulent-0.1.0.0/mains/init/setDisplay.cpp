#include <iostream>
#include <format>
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

void setDisplay::operator()(dispparameter&           Dpara,
                            outpsucculent&           OutS,
                           const inputdata::Output& IO) {
    Dpara.setby(IO.filehead(), IO.ibegin(), IO.iend(), 
                IO.interval(), IO.iterminal());
    OutS.setby(IO.x(), IO.y(), IO.filehead());
}
