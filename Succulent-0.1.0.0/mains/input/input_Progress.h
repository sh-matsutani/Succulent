#ifndef input_Progress_INCLUDE
#define input_Progress_INCLUDE

namespace  Succulent {
namespace  inputdata  {
    class Progress : public jparams {
        string type_;
        int    iterminal_;
        int    ibegin_leaf_;
        int    interval_leaf_;
        double dt_;
        bool   Debug_;
    public:
        Progress() : jparams() {} 
        Progress(const string& file, const bool& debug) : 
               jparams(file, debug){}
        Progress(const string& file, const content& cont,
              const bool& debug  = true) : 
               jparams(file, cont, debug){}
        void setby(const string& file, const bool& debug) { 
            jparams::setby(file, debug);
        }
        void setby(const string& file, const content& cont, const bool& debug){ 
            jparams::setby(file, cont, debug);
        }
        ~Progress() {}
        void set(const bool& debug);
        void set(const string& scopename, const bool& debug);
        void setby(const Progress& Pinp);
        void operator=(const Progress& Pinp);
        const string& type()           const { return type_; }
        const int&    iterminal()      const { return iterminal_; }
        const int&    ibegin_leaf()    const { return ibegin_leaf_; }
        const int&    interval_leaf()  const { return interval_leaf_; }
        const double& dt()             const { return dt_; }
        const bool&   Debug()          const { return Debug_; }
        void print() const;
    };
}
}
#endif
