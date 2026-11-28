#ifndef input_Diffuse_INCLUDE
#define input_Diffuse_INCLUDE

namespace  Succulent {
namespace  inputdata  {
    class Diffuse : public jparams {
        string type_;
        double diff_coef_;
        double center_radius_;
        double center_strength_;
        double leaf_init_strength_;
        double leaf_finl_strength_;
        double leaf_age0_;
        double leaf_ageI_;
    public:
        Diffuse() : jparams() {} 
        Diffuse(const string& file, const bool& debug) : 
               jparams(file, debug){}
        Diffuse(const string& file, const content& cont,
              const bool& debug = true) : 
               jparams(file, cont, debug){}
        void setby(const string& file, const bool& debug) { 
            jparams::setby(file, debug);
        }
        void setby(const string& file, const content& cont, const bool& debug){ 
            jparams::setby(file, cont, debug);
        }
        ~Diffuse() {}
        void set(const bool& debug);
        void set(const string& scopename, const bool& debug);
        void setby(const Diffuse& Diff);
        void operator=(const Diffuse& Diff);
        const string& type()        const { return type_;        }
        const double& diff_coef()   const { return diff_coef_;   }
        const double& center_radius() 
                                const { return center_radius_; }
        const double& center_strength() 
                                const { return center_strength_; }
        const double& leaf_init_strength() 
                                const { return leaf_init_strength_; }
        const double& leaf_finl_strength() 
                                const { return leaf_finl_strength_; }
        const double& leaf_age0() 
                                const { return leaf_age0_; }
        const double& leaf_ageI() 
                                const { return leaf_ageI_; }
        void print() const;
    };
}
}
#endif
