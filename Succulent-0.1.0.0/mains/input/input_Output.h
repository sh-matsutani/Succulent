#ifndef input_Output_INCLUDE
#define input_Output_INCLUDE

namespace  Succulent {
namespace  inputdata  {
    class Output : public jparams {
        string filehead_;
        int    ibegin_;
        int    iend_;
        int    interval_;
        int    iterminal_;
        int    Dinterval_;
        double x_;
        double y_;
    public:
        Output() : jparams() {} 
        Output(const string& file, const bool& debug) : 
               jparams(file, debug) {}
        Output(const string& file, const content& cont,
              const bool& debug = true) : 
               jparams(file, cont, debug) {}
        void setby(const string& file, const bool& debug) { 
            jparams::setby(file, debug);
        }
        void setby(const string& file, const content& cont, const bool& debug){ 
            jparams::setby(file, cont, debug);
        }
        ~Output() {}
        void set(const bool& debug);
        void set(const string& scopename, const bool& debug);
        void setby(const Output& Oinp);
        void operator=(const Output& Oinp);
        const string& filehead() const { return filehead_; }
        const int& iterminal()   const { return iterminal_; }
        const int& interval()    const { return interval_; }
        const int& ibegin()      const { return ibegin_; }
        const int& iend()        const { return iend_; }
        const int& Dinterval()   const { return Dinterval_; }
        const double& x()        const { return x_; }
        const double& y()        const { return y_; }
        void print() const;
    };
}
}
#endif
