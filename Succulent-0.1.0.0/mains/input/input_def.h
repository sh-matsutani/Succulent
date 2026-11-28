#ifndef input_def_INCLUDE
#define input_def_INCLUDE

#include <string>
#include <iostream>
#include <cctype>
#include "iparams.h"
#include "jparams.h"
namespace  Succulent {
namespace  inputdata {
    typedef input::iparams  iparams;
    typedef input::content  content;
    typedef input::jparams  jparams;

    // bool value in an input file: true/false, ON/OFF, yes/no, 1/0
    inline bool str2bool(const std::string& s, const bool& dflt,
                         const std::string& name) {
        std::string t;
        for (char c : s) if (c != ' ' && c != '\t') t += (char) std::tolower((unsigned char) c);
        if (t == "true" || t == "on"  || t == "yes" || t == "1") return true;
        if (t == "false"|| t == "off" || t == "no"  || t == "0") return false;
        std::cerr << "Warning: " << name << " = " << s
                  << " is not a bool value; " << (dflt ? "true" : "false")
                  << " is used." << std::endl;
        return dflt;
    }
}
}
#endif
