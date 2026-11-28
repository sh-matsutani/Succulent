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
#include "jparams.h"
using namespace std;
using namespace input;

#define ipin iparams::pin
#define iPin iparams::Pin

bool jparams::pin(const string& s, vectZ2& num, const bool& debug) const {
    int  d[3];
    bool flg = iparams::pin(s, d, 2, debug);
    num.x = d[0];
    num.y = d[1];
    return flg;
}

