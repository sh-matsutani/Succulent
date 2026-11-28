#ifndef square_def_included
#define square_def_included

const double EPS_DOUBLE = 1.0e-12;

#define  SAFE_DELETE(x)        if(x != NULL) { delete    x; }
#define  SAFE_DELETE_ARRAY(x)  if(x != NULL) { delete [] x; }

#endif
